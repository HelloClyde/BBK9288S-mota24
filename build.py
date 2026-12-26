"""Build 魔塔 as a 9288S D300 download application on Windows."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
TITLE = '魔塔'
SDK = ROOT / 'sdk'
ICON = ROOT / 'assets/mota24.ico.bin'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--toolchain', type=Path, default=Path(os.environ.get(
        'BBK9288S_TOOLCHAIN', SDK / '.deps/toolchain')))
    tc = parser.parse_args().toolchain.resolve()
    if not (SDK / '.git').exists() or not (SDK / 'tools/build.py').is_file():
        raise SystemExit('Run git submodule update --init sdk')
    if not (tc / 'bin/clang.exe').is_file():
        raise SystemExit('Run python sdk/tools/bootstrap.py or use --toolchain PATH')
    upstream = json.loads((ROOT / 'upstream.json').read_text(encoding='utf8'))
    git = ['git', '-C', str(SDK)]
    head = subprocess.check_output([*git, 'rev-parse', 'HEAD'], text=True).strip()
    if head != upstream['sdk_commit']:
        raise SystemExit('Unexpected SDK revision. Run git submodule update --init sdk')
    if subprocess.check_output([*git, 'status', '--porcelain', '--', 'include', 'runtime', 'tools', 'vendor']):
        raise SystemExit('SDK build inputs have local changes. Use a clean submodule.')

    out = ROOT / 'build/native'
    out.mkdir(exist_ok=True, parents=True)
    # This SDK release reads vendor/apmk/ico.bin at a fixed relative path.
    # Stage just its build inputs so the submodule always stays pristine.
    with tempfile.TemporaryDirectory(prefix='mota-', dir=out.parent) as tmp:
        stage = Path(tmp)
        for folder in ('include', 'runtime', 'tools', 'vendor'):
            shutil.copytree(SDK / folder, stage / folder, ignore=shutil.ignore_patterns('__pycache__'))
        shutil.copyfile(ICON, stage / 'vendor/apmk/ico.bin')
        subprocess.run([sys.executable, str(stage / 'tools/build.py'),
                        '--source', str(ROOT / 'src/mota24.c'), '--title', TITLE,
                        '--toolchain', str(tc), '--output', str(out)], check=True)

    app = (out / 'Hello9288S.exe').read_bytes()
    report = json.loads((out / 'build-report.json').read_text(encoding='utf8'))
    digest = hashlib.sha256(app).hexdigest()
    if (app[0xb0:0x100].split(b'\0', 1)[0].decode('gbk') != TITLE
            or app[0x100:0x310] != ICON.read_bytes() or report['d300_sha256'] != digest):
        raise SystemExit('D300 title, icon or digest mismatch')
    report.update(upstream=upstream, display={'width': 160, 'height': 240, 'bits_per_pixel': 4})
    (out / 'build-report.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf8')
    target = ROOT / 'dist' / (TITLE + '.exe')
    target.parent.mkdir(exist_ok=True)
    target.write_bytes(app)
    print(f'{target.name} ({len(app)} bytes) SHA-256 {digest}')


if __name__ == '__main__':
    main()

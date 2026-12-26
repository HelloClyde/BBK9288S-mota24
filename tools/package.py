"""Package and verify the 9288S application, with stable ZIP metadata."""
import argparse
import hashlib
import json
from pathlib import Path
import re
from zipfile import ZipFile, ZipInfo

ROOT = Path(__file__).resolve().parents[1]
DIST = ROOT / 'dist'
VERSION = (ROOT / 'VERSION').read_text(encoding='ascii').strip()
DOCUMENTS = ('README.md', 'SOURCES.md', 'LICENSE', 'NOTICE', 'VERSION',
             'docs/VERIFICATION.md', 'upstream.json')
SCREENS = ('launcher', 'title', 'opening', 'game', 'floor1', 'battle',
           'dialogue', 'menu', 'save-slots', 'returned', 'materials')


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tag', help='Enforce version and emulator-tested application hash')
    parser.add_argument('--verify', type=Path, help='Check downloaded files against this build')
    args = parser.parse_args()
    if not re.fullmatch(r'\d+\.\d+\.\d+(?:-(?:alpha|beta|rc)\.\d+)?', VERSION):
        raise SystemExit('Invalid VERSION')
    app = (DIST / '魔塔.exe').read_bytes()
    report = json.loads((ROOT / 'build/native/build-report.json').read_text(encoding='utf8'))
    if sha(app) != report['d300_sha256']:
        raise SystemExit('Application differs from validated D300 output')
    if args.tag is not None:
        expected = (ROOT / 'docs/verified.sha256').read_text(encoding='ascii').strip()
        if args.tag != 'v' + VERSION or sha(app) != expected:
            raise SystemExit('Tag or tested D300 digest mismatch')

    files = {'魔塔.exe': app}
    for filename in DOCUMENTS:
        files[filename] = (ROOT / filename).read_text(encoding='utf8').encode('utf8')
    for name in SCREENS:
        filename = f'docs/screenshots/{name}.png'
        files[filename] = (ROOT / filename).read_bytes()

    out = args.verify or DIST / 'release'
    exe = out / 'mota.exe'
    archive = out / f'BBK9288S-mota-{VERSION}.zip'
    manifest = out / 'SHA256SUMS.txt'
    if args.verify is None:
        out.mkdir(parents=True, exist_ok=True)
        exe.write_bytes(app)
        with ZipFile(archive, 'w') as z:
            for name, data in files.items():
                info = ZipInfo(name, (2026, 1, 1, 0, 0, 0))
                info.create_system = 3
                info.external_attr = 0o100644 << 16
                z.writestr(info, data)

    if exe.read_bytes() != app:
        raise SystemExit('Standalone executable mismatch')
    with ZipFile(archive) as z:
        if z.namelist() != list(files) or any(z.read(k) != v for k, v in files.items()):
            raise SystemExit('ZIP contents differ from the build')
    sums = ''.join(f'{sha(p.read_bytes())}  {p.name}\n' for p in (exe, archive))
    if args.verify is None:
        manifest.write_bytes(sums.encode('ascii'))
    if manifest.read_bytes() != sums.encode('ascii'):
        raise SystemExit('SHA256SUMS.txt mismatch')
    print(sums, end='')


if __name__ == '__main__':
    main()

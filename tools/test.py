"""Run portable regression and export actual 160x240 rendered frames."""
from pathlib import Path
import subprocess
from PIL import Image, ImageDraw

root = Path(__file__).resolve().parents[1]
(root / 'build/screenshots').mkdir(parents=True, exist_ok=True)
(root / 'build/saves').mkdir(exist_ok=True)
for test in ('core', 'storage', 'battle', 'story', 'port'):
    exe = Path(f'build/test_{test}.exe')
    subprocess.run(['gcc', '-O2', '-g', '-DMOTA_HOST',
                    f'src/test_{test}.c', '-o', str(exe)],
                   check=True, cwd=root)
    subprocess.run([str(exe)], check=True, cwd=root)
shots = sorted((root / 'build/screenshots').glob('*.pgm'))
sheet = Image.new('RGB', (len(shots[:7])*164, 2*265), '#dddddd')
draw = ImageDraw.Draw(sheet)
for i, shot in enumerate(shots):
    im = Image.open(shot)
    im.save(shot.with_suffix('.png'))
    x,y = (i % 7)*164, (i//7)*265
    sheet.paste(im, (x,y+20));draw.text((x+2,y+3),shot.stem,fill='black')
sheet.save(root / 'build/screenshots/overview.png')
print('Screenshots: build/screenshots/overview.png')

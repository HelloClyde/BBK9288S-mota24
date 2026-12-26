"""Regenerate the original Song 12 px subset for the portrait UI."""
import os
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

root = Path(__file__).resolve().parents[1] / 'src'
source = ''.join(p.read_text(encoding='utf8') for p in root.iterdir()
                 if p.suffix in ('.c', '.h') and p.name != 'font.h')
chars = sorted(set(chr(i) for i in range(32, 127)) | {c for c in source if ord(c) > 127})
font = ImageFont.truetype(os.environ.get('MOTA_FONT', 'simsun.ttc'), 12)
out = ['typedef struct { unsigned int code; unsigned short rows[12]; } Glyph;',
       'static const Glyph glyphs[] = {']
for c in chars:
    im = Image.new('1', (12, 12))
    ImageDraw.Draw(im).text((0, -1), c, font=font, fill=1)
    rows = [sum(1 << (11-x) for x in range(12) if im.getpixel((x, y))) for y in range(12)]
    out.append('{%d,{%s}},' % (ord(c), ','.join(map(str, rows))))
(root / 'font.h').write_text('\n'.join(out + ['};\n']), encoding='utf8')
print(f'Generated {len(chars)} glyphs')

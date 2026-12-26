"""Compile the 32x32 launcher artwork into the native 9288S Apmk LICON."""
from pathlib import Path
import sys

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'sdk' / 'tools'))
from d300 import APMK_ICON_HEADER, APMK_ICON_FRAME_COUNT, validate_apmk_icon_bytes

# The launcher uses the full four-tone range, with white as the paper color.
PALETTE = '#*+.'
ROWS = """
...............#####..##........
.....+.........#*++####.........
.....*.........###**##..........
....+#+........#..###...........
...*#.#*.......##...............
....+#+........##.........+.....
.....*........#*##.......+#+....
.....+........#+##........+.....
.............#+**##.............
.....#.......#+**##.......#.....
.....#......#.+**###......#.....
....#*#....#.+**#####....#*#....
....#+#...#+***#######...#+#....
...#+**#.##############.#+**#...
...#+*##..#....++++**#..#+*##...
..#.+*###..#++++****#..#.+*###..
..#+**###..#..+##+**#..#+**###..
.#########.#..+##+**#.#########.
..#..++*#..#..+##+**#..#..++*#..
..#++***####++####**####++***#..
..#..++*#..####..####+*#..++*#..
..#.+#**#...+++++++****#.+#**#..
..#.+#**################.+#**#..
..#.+#**##...+####+***##.+#**#..
..#..++*##..##....##**##..++*#..
..#+++**##.+#......#**##+++**#..
..#*++**##+*#......#**##*++**#..
.##*****#++*########*+*#*****##.
.#+++**+#++#........#**#+++***#.
################################
.........#............#.........
........################........
""".split()


def main():
    if len(ROWS) != 32 or any(len(row) != 32 for row in ROWS):
        raise ValueError('The launcher icon must contain 32 rows of 32 pixels')
    pixels = bytes(PALETTE.index(p) for row in ROWS for p in row)
    frame = bytearray()
    for i in range(0, len(pixels), 4):
        a, b, c, d = pixels[i:i+4]
        frame.append(a << 6 | b << 4 | c << 2 | d)
    # Keep the same silhouette in both launcher states.
    icon = APMK_ICON_HEADER + bytes(frame) * APMK_ICON_FRAME_COUNT
    validate_apmk_icon_bytes(icon, 'mota24')
    assets = ROOT / 'assets'
    (assets / 'mota24.ico.bin').write_bytes(icon)
    preview = Image.frombytes('L', (32, 32), bytes(p * 85 for p in pixels))
    preview.save(assets / 'mota24-9288s.png')


if __name__ == '__main__':
    main()

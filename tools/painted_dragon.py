"""Magic dragon. Each pair holds the left and centre strips of a 42px pose."""

# The wings sweep down as the tail lifts and the foreclaws curl.
# The bottom centre is always the isolated face tile for battle portraits
# and for the alternate encounter, where 258 takes the place of 257.
#     Raised wing, tail       Lowered wing, tail
_POSES = """
    ......0....... ..............    .............. ..............
    .....00....... ..............    .............. ......00000...
    ....0f0....... .....00000....    .....0........ .....0faaaa00.
    ...0fa000..... ....0faaaa00..    ....00........ ....0fa5000000
    ..0ffa5fa00... ...0fa5000000.    ...0f00....... ...0fa50......
    .0fa0500ffa0.. ..0fa50.......    ..0ffaa00..... ...0a5500.....
    .0a05a050afa0. ..0a5500......    .0fa0a5fa00... ....0a5550....
    0f005a0550afa0 ...0a55500....    .0a05500ffa0.. .....0a5550...
    0a05a505550aa0 ....00a5550...    0f05a0550afa0. ......0fa550..
    0a05a5055550fa 0....00fa550..    0a05a05550afa0 ......0aa550..
    050aa5050550aa 50...0aaa550.0    0505a005550aa0 0....0aaa550..
    050aa05505550a a50.0aaa550.0a    050aa5055500fa 50..0aaa550..0
    055a505550550a aa50afaa5500aa    055aa5055550aa a500afaa55000a
    055a505a505550 faa0fa55550aaf    055a005a05550a faa0fa55550aaf

    055a05aa5500f0 aa0faa555550aa    055a005a5500f0 aa0faa555550aa
    05a505a5550fa0 00a55affaa5a00    05a505a5550fa0 00aa5affa5aa00
    05a505a5500f50 0aa50055005aa0    05a505a5500f50 0aaa005500aaa0
    05a05aa5500a50 0a0555005550a0    05a05aa5500a50 0aa55500555aa0
    05a050a5050a50 050aaffffaa050    05a05aa5050a50 0a0affffffa0a0
    05a000a0500a00 05500aaaa00550    05a05aa5500a00 05500ffff00550
    0550.0a00fa05a 50555000055505    05a000a00fa05a 50555000055505
    050..050fa5005 500affffff5005    05a0.050fa5005 500affffff5005
    050..00aa50ffa 50a50aaaa05a05    0550.00aa50ffa 50a50aaaa05a05
    00...0aa50faaa 00555000055500    050..0aa50faaa 00555000055500
    0....0550faa55 .00aaffffaa00.    050..0550faa55 .00aaffffaa00.
    ....0000faa550 ...05aaaa50...    00..0000faa550 ...05aaaa50...
    .....0faa5500. ...00555500...    0....0faa5500. ...00555500...
    ....0aaa500... ....05aa50....    ....0aaa500... ....05aa50....

    ....0aa550.... 0....0000....0    ....0aa550.... 0....0000....0
    ...0faa500.... 00..0a55a0..00    ...0faaa500... 00..0a55a0..00
    ..0ffffa50.... 0f00aa55aa00f0    ..0fffa5550... 0f00aa55aa00f0
    .0affaa550.... 0afaaaaaaaafa0    ..0afa55550... 0afaaaaaaaafa0
    .0a50aa5550... .0aa055550aa0.    .0a50aa50550.. .0aa055550aa0.
    05505550550... 0.0005005000.0    .0505a500a50.. 0.0005005000.0
    0a00aa00050... 000ff0000ff000    .0a0fa0.0f0... 00055000055000
    0f00ff0.0a0... .050ff00ff050.    .0f0fa0.0f0... .050ff00ff050.
    0f00fa0.0f0... .05500aa00550.    .000a0..00.... .05500aa00550.
    00.0fa0.0f0... ..00affffa00..    ..000...0..... ..00affffa00..
    0..0a0...00... ..0aa0aa0aa0..    ...0.......... ..0aa0aa0aa0..
    ...00.....0... ...0f0000f0...    .............. ...0f0000f0...
    ...0.......... ...00f00f00...    .............. ...0f0000f0...
    .............. ....000000....    .............. ....000000....
"""


def dragon_tiles(flicker):
    """Mirror the wing and claw, keeping the curling tail asymmetric."""
    left, centre = (2, 3) if flicker else (0, 1)
    rows = [line.split() for line in _POSES.splitlines() if line.strip()]
    tiles = {}
    for y, (west, middle, east) in enumerate(((189, 190, 191), (192, 193, 194), (195, 257, 196))):
        band = rows[14 * y:14 * (y + 1)]
        tiles[west] = tuple(row[left] for row in band)
        tiles[middle] = tuple(row[centre] for row in band)
        tiles[east] = tuple(line[::-1] for line in tiles[west])
    return tiles

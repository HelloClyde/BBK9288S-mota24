"""Four-tone residents at 14 pixels. Dots mark the transparent background."""


def _pair(still, *edits):
    first = tuple(still.split())
    second = list(first)
    for y, x, line in edits:
        second[y] = second[y][:x] + line + second[y][x + len(line):]
    return first, tuple(second)


# A walking stick and a white beard.
ELDER = _pair("""
    .....0000.....
    ....0fffa0....
    ...0fffffa0...
    ...0aaffaa0...
    ..0ff0ff0fa0..
    ..0af0aa0fa0..
    ...0ff55ff0.00
    ..05affff50fa0
    .0fa0fff05000.
    .0aa50fa05af0.
    .055550505000.
    ..0aa555550.0.
    .05fa5aaa50.0.
    .0000000000.0.
""", (4, 4, '00ff00'), (6, 6, '00'), (7, 6, '55'))

# Broad-brimmed hat and a purse carried at the waist.
MERCHANT = _pair("""
    ....0000......
    ...0afaa0.....
    ...055550.....
    .00ffffff00...
    0a5555555aa0..
    .00faffaa00...
    ..0f0ff0a0....
    ...0fffa0.0.0.
    ..05000050000.
    .0fa0fa50ffa50
    .0aa0aa50f0050
    ..0050550a0050
    ..0a0.0a05aa50
    ..000.0000000.
""", (7, 10, '.00'), (9, 9, 'aaff'), (10, 9, 'a'), (12, 9, 'af'))

# Mask, loose scarf, and low stance.
THIEF = _pair("""
    .....0000.....
    ...00aa550....
    ..0aa555550...
    ..00aaaaa50...
    ..00f0ff0a0...
    ...0a0ff0a0.00
    ...00000000a50
    ..05aaa550000.
    .0fa5000a050..
    .0f05aa05af0..
    ..005555000...
    ...0500a50....
    ..0a0..0500...
    ..00....000...
""", (4, 12, '00'), (5, 11, '0a0'), (6, 11, '50.'), (7, 11, '0..'))

FAIRY = _pair("""
    .....0000.....
    00..0ffaa0..00
    0f00faa5a500f0
    0ff0affffa0ff0
    0af0f0ff0f0fa0
    .0fa0affa0af0.
    ..0f500005f0..
    .0f00afaa00f0.
    0ff0f0fa0f0ff0
    0a0.0ffaa0.0a0
    00..0aff50..00
    ...0faffaa0...
    ...00000000...
    .....0..0.....
""", (1, 0, '..'), (1, 12, '..'), (2, 0, '00.'), (2, 11, '.00'),
    (3, 0, '0af'), (3, 11, 'fa0'), (9, 0, '.0a0'), (9, 10, '0a0.'),
    (10, 0, '.00'), (10, 11, '00.'))

# The crowned face also appears on its own as the shopkeeper's portrait.
SHOP = _pair("""
    0000.0000.0000
    0ffa0affa0aff0
    .0ff5affa5ff0.
    ..0aaaaaaaa0..
    00000000000000
    fa0fff00fff0af
    aa0ffa55aff0aa
    550aaaaaaaa055
    fa0f000000f0af
    aa0afa00afa0aa
    5550affffa0555
    fa5500000055af
    aa5aa5aa5aa5aa
    00000000000000
""", (5, 3, 'aaa55aaa'), (6, 3, '000aa000'),
    (8, 4, '555555'), (9, 6, '55'))

PRINCESS = _pair("""
    ...0..00..0...
    ...000ff000...
    ...0ff55af0...
    ...05555550...
    ...0aa55aa0...
    ...0f0ff0f0...
    ..0af0ff0fa0..
    ..0a0ffff0a0..
    .0fa500005af0.
    .0a0af55fa0a0.
    ..00ff55aa00..
    ..0faf55afa0..
    .0ffaaaaaafa0.
    .000000000000.
""", (2, 6, 'ff'), (5, 5, 'affa'), (6, 5, '5ff5'), (11, 5, 'faa'))

_RESIDENTS = {121: ELDER, 122: MERCHANT, 123: THIEF, 124: FAIRY,
              131: SHOP, 132: PRINCESS}
CHARACTERS = {i: frames[0] for i, frames in _RESIDENTS.items()}
ANIMATED_CHARACTERS = {i: frames[1] for i, frames in _RESIDENTS.items()}

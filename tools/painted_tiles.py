"""Native 14×14 grayscale terrain, equipment, treasures, and doors."""

SIZE = 14


def grid(drawing):
    return tuple(drawing.split())


def tint(rows, source, shades):
    palette = str.maketrans(source, shades)
    return tuple(row.translate(palette) for row in rows)


# Staggered masonry wraps at both edges of the 14-pixel cell.
WALL = grid('''
    aaaaa5aaaaaaa5
    a5555055555550
    55555055555550
    00000000000000
    aa5aaaaaaaaa5a
    550a5555555505
    55055555555505
    55055555555505
    00000000000000
    aaaaaaaa5aaaaa
    555555550a5555
    55555555055555
    55555555055555
    00000000000000
''')

STONE = grid('''
    aaaaaaaaaaaaa5
    afffaaaaaaaa55
    aaaaaaaaaaaa55
    aaaaaaaaaaaa55
    aaaaaaaaaaaa55
    a5555555555555
    00000000000000
    aaaaaa5aaaaaaa
    aaaaa55afffaaa
    aaaaa55aaaaaaa
    aaaaa55aaaaaaa
    aaaaa55aaaaaaa
    5555555a555555
    00000000000000
''')

SKY = grid('''
    00000000000000
    00000000000000
    000a0000000000
    00afa000000050
    000a0000000000
    00000000000000
    00000000000000
    00000000000000
    00000000000000
    000000000a0000
    00000000000000
    05000000000000
    00000000000000
    00000000000000
''')

SKY_GLINT = grid('''
    00000000000000
    00000000000000
    00000000000000
    000f0000000050
    00000000000000
    00000000000000
    00000000000000
    00000000000000
    000000000a0000
    00000000afa000
    000000000a0000
    0a000000000000
    00000000000000
    00000000000000
''')

LAVA = grid('''
    55555555555555
    55555555555550
    50555555500000
    00055555afa550
    55555aaaa55555
    faaaaa55555555
    55555555555555
    55555555555555
    55500005555555
    55005000055555
    555aa555555555
    aaaaffaa5555aa
    5555555aaaaaa5
    55555555555555
''')

LAVA_FLOW = grid('''
    55555555555555
    55555555550055
    55555555500000
    00555555500000
    5555555aaaa555
    aa5555aff5555a
    5aaaaaa55555aa
    55555555555555
    55550555555555
    55550005555555
    50555000055555
    55aa5555555555
    aaaafaa555555a
    555555aaaaaaa5
''')

IRON_GRILLE = grid('''
    00000000000000
    0faaa5aa5aaaf0
    00000000000000
    0a..0a..0a..a0
    0a..0a..0a..a0
    0a..0a..0a..a0
    05..05..05..50
    05..05..05..50
    0a..0a..0a..a0
    0a..0a..0a..a0
    0a..0a..0a..a0
    00000000000000
    0faaa5aa5aaaf0
    00000000000000
''')

# Stone wing and three claws, mirrored to the right of the shop idol (#131).
SHOP_LEFT = grid("""
    ..............
    ..............
    ..............
    ..........0000
    .........0ffa5
    0000000000faa5
    0ffffffa505fa5
    .0affffaa05fa5
    ..0aaaaaaa05a5
    ...055555550a5
    ..0ffffffffa05
    ..0aa5aa5aaa05
    ..0a05aa50aa05
    ..00.0000.00.0
""")

# Four LCD tones. The same metal shades identify a key and its door.
KEY = grid('''
    ..........0...
    .........0h0..
    ........0hm00.
    .......0hm0h0.
    ......0hm0.00.
    ...000hm0h0...
    ..0lhmm0.00...
    .0hmmmms0.....
    .0hm..ms0.....
    .0mm..ms0.....
    .0mmmmms0.....
    ..0msss0......
    ...0000.......
    ..............
''')

# Three keys hang from a shared ring.
KEYRING = grid('''
    ..............
    .....0000.....
    ....0affa0....
    ...0af..fa0...
    ...05a..a50...
    ...00a00a00...
    ..0a00000050..
    ..050.0a0050..
    .0a0..0a0.050.
    .050..0a0.0a0.
    .0a00.0a00050.
    .000..0aa0000.
    ......0000....
    ..............
''')

# A pointed attack crystal and a broad, table-cut defense stone.
RUBY = grid('''
    ..............
    ......00......
    .....0fa0.....
    ....0ffa50....
    ...0afa5500...
    ..0afa555050..
    ..0faa555050..
    ..0aaa555050..
    ..05aa550050..
    ...05555000...
    ....055500....
    .....0500.....
    ......00......
    ..............
''')

SAPPHIRE = grid('''
    ..............
    ..............
    ...00000000...
    ..0aa0ffa0a0..
    .0af0ffff0fa0.
    .055555555550.
    ..0fa0aa0aa0..
    ...0f0aa050...
    ....0faf50....
    .....0a50.....
    ......00......
    ..............
    ..............
    ..............
''')

# The stronger potion has a higher, darker fill.
RED_POTION = grid('''
    ..............
    .....0000.....
    .....0a50.....
    ....00ff00....
    .....0fa0.....
    .....0fa0.....
    ....0fffa0....
    ...0fffffa0...
    ..0fa5555aa0..
    ..0faaaaaa50..
    ..0aaaaaa550..
    ...0aaaa550...
    ....000000....
    ..............
''')

BLUE_POTION = grid('''
    ..............
    .....0000.....
    .....0550.....
    ....00ff00....
    .....0fa0.....
    .....0fa0.....
    ....0fffa0....
    ...0a5555a0...
    ..0af5555550..
    ..0f55555500..
    ..0a55555500..
    ...05555500...
    ....000000....
    ..............
''')

HOLY_WATER = grid('''
    .....0000.....
    .....0a50.....
    ....00ff00....
    .....0fa0.....
    ....00ff00....
    .0.0fa55af0.0.
    .005500005500.
    .0f500ff005f0.
    ..050ffff050..
    ..0500ff0050..
    ...05000050...
    ....055550....
    .....0000.....
    ..............
''')

IRON_SWORD = grid('''
    ..............
    ..........000.
    .........00f0.
    ........00fa0.
    .......00fa0..
    ......00fa0...
    .....00fa0....
    ..0.00fa0.....
    ..050fa0......
    ...0500.......
    ..0a0500......
    .0a0..00......
    .00...........
    ..............
''')

# A dark, broad blade and a bright gem in the grip.
KNIGHT_SWORD = grid('''
    ..............
    .........0000.
    ........00aa0.
    .......00a550.
    ......00a5500.
    .....00a5500..
    .00.00a5500...
    .0a00a5500....
    ..0a05500.....
    ...0a000......
    ..0f05a00.....
    .050..0a0.....
    .00....00.....
    ..............
''')

# A gleaming blade with a winged guard and a pommel stone.
HOLY_SWORD = grid('''
    ..............
    ....0......00.
    ...0a0....0f0.
    ....0....0af0.
    ........0af50.
    .000...0af50..
    .0a0..0af50...
    .0fa00af50....
    ..0fa0f50.....
    ...0afa0......
    ..0500fa00....
    .0a0..0fa0....
    .0f0...000....
    .00...........
''')

IRON_SHIELD = grid('''
    ..............
    ..0000000000..
    .0fffffffffa0.
    .0faaaaaaaa50.
    .0faa5555aa50.
    .0fa50fa05a50.
    .0fa50a505a50.
    .0faa5555aa50.
    ..0faaaaaa50..
    ..0afaaaa550..
    ...0afaa550...
    ....00aa00....
    ......00......
    ..............
''')

KNIGHT_SHIELD = grid('''
    ..............
    .00...00...00.
    .0a000ff000a0.
    .0faa5555aaf0.
    .05ffa55aff50.
    .055ffaaff550.
    ..055ffff550..
    ..0555aa5550..
    ..05a5555a50..
    ...0fa55af0...
    ...05faaf50...
    ....05ff50....
    .....0000.....
    ..............
''')

HOLY_SHIELD = grid('''
    ......00......
    ..0..0ff0..0..
    .0a00faaf00a0.
    .0fa500005af0.
    .0a500ff005a0.
    .05000ff00050.
    .050ffffff050.
    .05000ff00050.
    ..0500ff0050..
    ..0a50ff05a0..
    ...0a5ff5a0...
    ....0a55a0....
    .....0aa0.....
    ......00......
''')

# The monster manual badge has a winged cross and a dark center.
BADGE = grid('''
    ..............
    .....0000.....
    .00..0fa0..00.
    .0f000fa000f0.
    .0afa0aa0afa0.
    ..0f0f5550f0..
    ..0a0a5550a0..
    ...000aa000...
    .....0fa0.....
    .....0fa0.....
    .....0a50.....
    ......00......
    ..............
    ..............
''')

COMPASS = grid('''
    ..............
    ......00......
    .....0fa0.....
    ....000000....
    ..00affffa00..
    ..0fffaaf050..
    .0affff000fa0.
    .0ffff0a05ff0.
    .0faa050afff0.
    .0af000ffffa0.
    ..050ffafff0..
    ..00affffa00..
    ....000000....
    ..............
''')

PICKAXE = grid('''
    ..............
    ..000000......
    ...05ffa00....
    .....05ffa0...
    ......005a50..
    ......0a0050..
    .....0a50.0a0.
    ....0a50..050.
    ...0a50....00.
    ..0a50.....00.
    .0a50.......0.
    .050..........
    ..0...........
    ..............
''')

FEATHER = grid('''
    ..............
    ..............
    ..............
    ......0000000.
    ....00ffffff0.
    ...0ffaaaa00..
    ..0ff00000....
    ..0fafaa00....
    ..0fa0000.....
    .0fafaa0......
    .0fa000.......
    .0a0..........
    .00...........
    ..............
''')

CROSS = grid('''
    ..............
    .....0000.....
    .....0fa0.....
    .....0fa0.....
    .00000fa00000.
    .0fffffffffa0.
    .0aaaa55aaa50.
    .00000fa00000.
    .....0fa0.....
    .....0fa0.....
    .....0fa0.....
    .....0a50.....
    .....0000.....
    ..............
''')

COIN = grid('''
    ..............
    .....0000.....
    ...00fffa00...
    ..0ffaaaa5a0..
    ..0faaaaaa50..
    .0faa0000aa50.
    .0faa0ff0aa50.
    .0faa0ff0aa50.
    .0faa0000aa50.
    ..0faaaaaa50..
    ..0afaaaa550..
    ...00555500...
    .....0000.....
    ..............
''')

FIRE_STAFF = grid('''
    .......0......
    ......050.....
    .....0a50.....
    ....0fa50.0...
    ..0.0fa500a0..
    ..050affa550..
    ..05afffa550..
    ...0aaff550...
    ....000000....
    .....0fa0.....
    ......50......
    ......a0......
    ......50......
    ......00......
''')

HEART_STAFF = grid('''
    ..............
    ...000..000...
    ..0afa00aaa0..
    ..0faa55a550..
    ..0a55555550..
    ...05555550...
    ....055550....
    .....0000.....
    .....0ff0.....
    .....0550.....
    ......a0......
    ......50......
    ......a0......
    ......00......
''')

# The vane catches light on the second frame.
GREAT_FEATHER = grid('''
    ...........00.
    ........000f0.
    ......00ffh50.
    .....0fff500..
    ....0ff50fh0..
    ...0ff0ffa0...
    ..0ff5aa00....
    ..0f00ffh0....
    .0ff0faa0.....
    .0fh0500......
    .0fa0fa0......
    .0f5000.......
    .0a0..........
    .00...........
''')

KEYED_DOOR = grid('''
    55000000000055
    00hhhhhhhhhh00
    0hmmmm0smmmmh0
    0hmssm0smssmh0
    0hmslm0smlsmh0
    0hmslm0smlsmh0
    0hmmmm0smmmmh0
    0hmm5f00f5mmh0
    0hmmmm0smmmmh0
    0hmssm0smssmh0
    0hmslm0smlsmh0
    0hmmmm0smmmmh0
    0sssss00sssss0
    00000000000000
''')

MECHANISM_DOOR = grid('''
    50000000000005
    0afaaaaaaaafa0
    0f0000000000f0
    0a0050ff0500a0
    0a05a0ff0a50a0
    0a000affa000a0
    0a0ffffffff0a0
    0a0affffffa0a0
    0a000affa000a0
    0a05a0ff0a50a0
    0a0050aa0500a0
    0a0000000000a0
    05aa555555aa50
    50000000000005
''')

IRON_DOOR = grid('''
    00000000000000
    0faaaaaa55aa50
    0a000000000050
    0a0f05ff05f050
    0a0f05ff05f050
    0a0f000000f050
    00000faaa00000
    0fa505005055a0
    00000aaa500000
    0a0f000000f050
    0a0f05ff05f050
    0a0f05ff05f050
    0aaa555555aa50
    00000000000000
''')

# Matching tread spacing. Dark recesses distinguish the downward flight.
UP_STAIRS = grid('''
    ..............
    ........00000.
    ........0ffa0.
    ......0005550.
    ......0ffffa0.
    ....000555550.
    ....0ffffffa0.
    ..00055555550.
    ..0ffffffffa0.
    .005555555550.
    .0fffffffffa0.
    .055555555550.
    .000000000000.
    ..............
''')

DOWN_STAIRS = grid('''
    50000000000005
    00000000000000
    00afa000000000
    00555000000000
    00afffa0000000
    00555550000000
    00afffffa00000
    00555555500000
    00afffffffa000
    00555555555000
    00affffffffa00
    00555555555500
    00000000000000
    50000000000005
''')

ITEMS_AND_KEYED_DOORS = {
    21: tint(KEY, 'lhms', 'ffa5'),
    22: tint(KEY, 'lhms', 'fa55'),
    23: tint(KEY, 'lhms', 'a500'),
    26: KEYRING,
    27: RUBY,
    28: SAPPHIRE,
    31: RED_POTION,
    32: BLUE_POTION,
    35: IRON_SWORD,
    36: IRON_SHIELD,
    39: KNIGHT_SWORD,
    40: KNIGHT_SHIELD,
    43: HOLY_SWORD,
    44: HOLY_SHIELD,
    45: BADGE,
    46: COMPASS,
    48: PICKAXE,
    50: FEATHER,
    55: CROSS,
    56: HOLY_WATER,
    63: COIN,
    72: FIRE_STAFF,
    73: HEART_STAFF,
    81: tint(KEYED_DOOR, 'lhms', 'ffa5'),
    82: tint(KEYED_DOOR, 'lhms', 'aa50'),
    83: tint(KEYED_DOOR, 'lhms', 'a505'),
    125: tint(GREAT_FEATHER, 'h', 'a'),
}

TILES = {
    0: ('f' * SIZE,) * SIZE,
    1: WALL,
    3: STONE,
    4: SKY,
    5: LAVA,
    6: IRON_GRILLE,
    7: SHOP_LEFT,
    8: tuple(row[::-1] for row in SHOP_LEFT),
    **ITEMS_AND_KEYED_DOORS,
    85: MECHANISM_DOOR,
    86: IRON_DOOR,
    87: UP_STAIRS,
    88: DOWN_STAIRS,
}

ANIMATED_TILES = {
    4: SKY_GLINT,
    5: LAVA_FLOW,
    125: tint(GREAT_FEATHER, 'h', 'f'),
}

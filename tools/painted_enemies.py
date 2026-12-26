"""Four-tone enemy atlas. The dragon shares its map with the shrine."""
from painted_beasts import FRAMES as BEASTS
from painted_mystics import FRAMES as MYSTICS
from painted_warriors import FRAMES as WARRIORS

_frames = {**BEASTS, **MYSTICS, **WARRIORS}
if len(_frames) != len(BEASTS) + len(MYSTICS) + len(WARRIORS):
    raise ValueError("Duplicate monster ID")

ENEMIES = {i: a for i, (a, b) in _frames.items()}
ANIMATED_ENEMIES = {i: b for i, (a, b) in _frames.items() if a != b}

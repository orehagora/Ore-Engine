# Grave stone: an upright slab with a rounded top and a carved cross, leaning a little, on a low base block.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('grave_stone', tex=(64, 32), budget=(30, 170))
s = P.part('stone', 'rock', '#7d7a74', island=(60, 40))
FACE = P.area('stone', (0, 0, .5, 1), 'mark', base='rock', glyph='cross'); PLAIN = (.5, 0, 1, 1)
out = [(-.3, .1), (.3, .1)] + [(.3 * math.cos(math.pi * k / 5), .82 + .3 * math.sin(math.pi * k / 5)) for k in range(6)]
slab(s, [(x + z * .04, -.07 + z * .05, z) for x, z in out], (0, .14, 0), face=FACE, edge=sub(PLAIN, 0, 0, .3, 1), back=PLAIN)
box(s, (-.42, -.2, 0), (.42, .2, .14), side=sub(PLAIN, 0, 0, 1, .2), top=sub(PLAIN, 0, .2, 1, .5))
P.finish(describe='grave stone tombstone, upright slab with a rounded top and a carved cross on a low base block', tags=['grave', 'tombstone', 'headstone', 'graveyard', 'cemetery', 'cross', 'spooky', 'stone'],
         solid=[.85, 1.1, .4], made_for='graveyard and haunted levels')

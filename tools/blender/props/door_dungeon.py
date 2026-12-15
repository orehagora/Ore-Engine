# Dungeon door: a stone frame with a round arch, and a plank door with an arched top (its own part, hinged on the
# left jamb) with painted iron bands and ring handle.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('door_dungeon', tex=(128, 64), budget=(60, 350))
s = P.part('stone', 'blocks', '#77746e', island=(70, 60), rows=7, cols=4)
SP, RI, RO, D = 1.45, .6, .98, .22
def outline(r, n=6):
    return [(-r, 0)] + [(-r * math.cos(math.pi * k / n), SP + r * math.sin(math.pi * k / n)) for k in range(n + 1)] + [(r, 0)]
O, I = outline(RO), outline(RI); B = (-RO, 0, RO, SP + RO); FACE = (0, 0, .8, 1); SIDE = P.area('stone', (.8, 0, 1, 1), 'blocks', rows=8, cols=1)
for y in (-D, D):
    for k in range(len(O) - 1): proj(s, [(O[k][0], y, O[k][1]), (O[k + 1][0], y, O[k + 1][1]), (I[k + 1][0], y, I[k + 1][1]), (I[k][0], y, I[k][1])], FACE, B)
for L in (O, I): skin(s, [[(x, -D, z), (x, D, z)] for x, z in L], SIDE, closed=False)
HX = -RI + .01
d = P.part('door', 'door', '#6b4c2c', pivot=(HX, 0, 0), island=(50, 60), n=5)
slab(d, [(x * .985, -.04, z) for x, z in outline(RI - .01)], (0, .08, 0), edge=sub(FULL, 0, 0, .12, 1))
P.finish(describe='dungeon door, heavy plank door with an arched top, iron bands and a ring handle set in a round arched stone frame, opens on a side hinge', tags=['door', 'dungeon', 'arch', 'gate', 'castle', 'entrance', 'exit', 'locked', 'hinged'],
         solid=[2.0, 2.4, .45], made_for='dungeon and castle levels')

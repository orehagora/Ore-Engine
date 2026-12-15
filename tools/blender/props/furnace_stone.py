# Stone furnace: a squat rounded beehive of fieldstone with a glowing arched fire mouth at the front, a smaller vent
# above it and a short square chimney on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('furnace_stone', 'prop', tex=(64, 64), budget=(90, 170))
s = P.part('stone', 'blocks', '#8a8680', island=(60, 50), rows=5, cols=5)
lathe(s, [(0, .7), (.4, .68), (.8, .52), (1.05, .3), (1.15, .2)], n=8)
ch = P.part('chimney', 'blocks', '#7a7670', island=(20, 20), rows=2, cols=2)
lathe(ch, [(1.0, .18, .18), (1.5, .15, .15)], n=4, sq=.01, phase=.5, cap1=FULL)
g = P.part('glow_fire', 'flame', '#ff7020', island=(24, 24), edge=0)
arch = [(-.25, 0), (.25, 0), (.25, .3), (.15, .45), (0, .5), (-.15, .45), (-.25, .3)]
g.face([Vector((x, -.71 + z * .05, z)) for x, z in arch], [(.5 + x * 2, z * 2) for x, z in arch])
g.face([Vector((x * .5, -.62, .7 + z * .3)) for x, z in arch], [(.5 + x * 2, z * 2) for x, z in arch])
f = P.part('frame', 'metal', '#3a3634', island=(20, 10), streak=.2)
for i in range(1, 6):
    a, b = arch[i], arch[i + 1]; beam(f, (a[0] * 1.1, -.72 + a[1] * .05, a[1] * 1.05 + .02), (b[0] * 1.1, -.72 + b[1] * .05, b[1] * 1.05 + .02), .05, .05, caps=(False, False))
P.finish(describe='stone furnace, squat rounded beehive of fieldstone with a glowing arched fire mouth, a smaller vent above it and a short square chimney on top',
         tags=['furnace', 'kiln', 'smelter', 'oven', 'fire', 'crafting', 'sandbox', 'survival', 'forge'], solid=[1.4, 1.5, 1.45],
         made_for='sandbox and survival bases: smelting ore')

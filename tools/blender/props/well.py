# Well: round stone wall with a flat rim, water inside, two posts carrying a little gable roof, a crossbar with
# rope and bucket.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('well', tex=(128, 64), budget=(60, 350))
s = P.part('stone', 'blocks', '#8a8780', island=(90, 50), rows=5, cols=8, tile=True)
N, RO, RI, HW = 8, .8, .58, .8
ring = lambda r, z: hring((0, 0, z), r, n=N)
skin(s, [ring(RO + .04, 0), ring(RO, HW - .1), ring(RO + .05, HW - .08), ring(RO + .05, HW), ring(RI, HW), ring(RI, .4)])
wa = P.part('water', 'water', '#3c6f9a', island=(30, 30))
flat(wa, ring(RI, .5))
w = P.part('wood', 'planks', '#6b4c2c', island=(40, 60), n=2)
for x in (-.69, .69): beam(w, (x, 0, HW - .02), (x, 0, 2.05), .12, .12, caps=(False, False))
skin(w, [xring(x, (0, 1.55), .05, n=5) for x in (-.69, .69)])                 # winding bar
beam(w, (.1, 0, 1.55), (.1, 0, 1.12), .025, .025, caps=(False, False))        # rope
R = lathe(w, [(.88, .1), (1.12, .13)], n=6, c=(.1, 0), cap0=sub(FULL, 0, 0, .5, .2))      # bucket
r = P.part('roof', 'shingles', '#7a4a32', island=(70, 50), rows=4, cols=5)
for sg in (-1, 1):   # two roof planes meeting at the ridge, each with thickness
    slab(r, [(-.95, sg * .72, 1.95), (.95, sg * .72, 1.95), (.95, 0, 2.5), (-.95, 0, 2.5)], (0, 0, .07), edge=sub(FULL, 0, 0, 1, .1))
P.finish(describe='village water well, round stone wall with a flat rim and water inside, two posts holding a small gable roof, crossbar with rope and bucket', tags=['well', 'water', 'stone', 'village', 'bucket', 'roof', 'town', 'farm', 'garden'],
         solid=[1.7, .8, 1.7], made_for='village and garden levels')

# Torch on a pole: a rough wooden pole stuck in a small mound of earth, an iron basket at the top bound with two hoops,
# a rag-wrapped head burning with a tall flame.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('torch_pole', 'prop', tex=(64, 64), budget=(60, 170))
d = P.part('mound', 'dirt', '#5a4030', island=(20, 14))
lathe(d, [(0, .22), (.08, .14), (.1, 0)], n=6)
p = P.part('pole', 'bark', '#6a4a30', island=(14, 50), round_=.3)
tube(p, [((0, 0, 0), .045), ((.02, 0, .9), .04), ((.03, 0, 1.6), .035)], n=5)
m = P.part('basket', 'metal', '#3a3634', island=(20, 16), streak=.2)
for k in range(5):
    a = 2 * math.pi * k / 5; d_ = Vector((math.cos(a), math.sin(a), 0))
    beam(m, Vector((.03, 0, 1.58)) + d_ * .04, Vector((.03, 0, 1.82)) + d_ * .11, .02, .02, caps=(False, False))
lathe(m, [(1.8, .11), (1.83, .11)], n=6, c=(.03, 0))
r = P.part('rag', 'fabric', '#8a7a60', island=(16, 16))
lathe(r, [(1.62, .05), (1.72, .08), (1.82, .07)], n=5, c=(.03, 0), cap1=FULL)
f = P.part('glow_flame', 'flame', '#ff9020', island=(20, 30), edge=0)
T = [(-.08, 0), (.08, 0), (.1, .14), (.04, .3), (.0, .42), (-.05, .22), (-.1, .12)]
for k in range(3):
    a = math.pi * k / 3; dd = Vector((math.cos(a), math.sin(a), 0))
    f.face([dd * x + Vector((.03, 0, 1.8 + z)) for x, z in T], [(.5 + x * 5, z / .42) for x, z in T])
P.finish(describe='torch on a pole, rough wooden pole in a small earth mound, iron basket at the top with a rag-wrapped head burning with a tall flame',
         tags=['torch', 'light', 'fire', 'pole', 'camp', 'sandbox', 'survival', 'tribal', 'path light'], solid=[.44, 2.2, .44],
         made_for='paths, camps and village edges: a light source')

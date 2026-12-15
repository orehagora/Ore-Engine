# Gnarled tree: a short massive twisted trunk with a dark hollow, arching roots that lift it off the ground, splitting
# into two leaning forks that throw out long crooked branches drooping at the tips like fingers.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('tree_gnarled', 'level_piece', tex=(64, 64), budget=(120, 260))
b = P.part('bark', 'bark', '#4a3e38', island=(40, 64), round_=.4, ops=Sheet().ell(.35, .2, .62, .42, -.7).ell(.4, .24, .58, .38, -.4).ops)
tw = lambda z: Vector((.12 * math.sin(z * 1.7), .1 * math.cos(z * 1.3), z))
tube(b, [(tw(.35), .48, .42), (tw(.9), .42, .38), (tw(1.5), .38, .34), (tw(1.9), .42, .36)], n=7, phase=.2)
for k in range(5):
    a = 2 * math.pi * k / 5 + .3; d = Vector((math.cos(a), math.sin(a), 0))
    tube(b, [(d * .25 + Vector((0, 0, .6)), .16), (d * .65 + Vector((0, 0, .45)), .12), (d * 1.0 + Vector((0, 0, .1)), .08), (d * 1.15 + Vector((0, 0, -.05)), 0)], n=4)
forks = [((-.6, .1, 3.3), (-1.8, .3, 3.0)), ((.55, -.15, 3.6), (1.9, -.4, 3.4))]
for (top, far) in forks:
    tube(b, [(tw(1.85), .3), (Vector(top) * .6 + Vector((0, 0, 1.0)), .22), (top, .16)], n=5)
    tube(b, [(top, .14), ((Vector(top) + Vector(far)) / 2 + Vector((0, 0, .45)), .09), (far, .05), (Vector(far) + Vector((math.copysign(.2, far[0]), 0, -.6)), 0)], n=4)
    for dy, dz in ((.9, .5), (-.8, .3)):
        s = Vector(top) + Vector((0, 0, -.2)); e = s + Vector((math.copysign(.4, far[0]), dy, dz))
        tube(b, [(s, .08), (e, .045), (e + Vector((math.copysign(.3, far[0]), dy * .4, -.5)), 0)], n=3)
tube(b, [(Vector((0, 0, 2.6)), .1), (Vector((.1, .7, 3.6)), .05), (Vector((.15, 1.0, 3.3)), 0)], n=3)
P.finish(describe='gnarled tree, short massive twisted trunk with a dark hollow, arching roots lifting it off the ground, two leaning forks throwing out long crooked branches drooping at the tips like fingers',
         tags=['tree', 'gnarled', 'twisted', 'spooky', 'horror', 'dark fantasy', 'haunted', 'swamp', 'dead', 'halloween'], solid=[1.0, 4.0, 1.0],
         made_for='haunted woods, graveyards and swamps')

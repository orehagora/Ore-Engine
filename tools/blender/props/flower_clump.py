# Flower clump: five flowers on thin stems of different height, each a ring of five separate pointed petals tilted up
# round a domed centre, long leaves at the foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('flower_clump', 'level_piece', tex=(64, 32), budget=(90, 170))
st = P.part('stem', 'blade', '#3f8a3a', island=(20, 30))
pe = P.part('petal', Sheet(grad=-.5, noise=.06).line(.5, 0, .5, .8, -.18, 1).ell(.3, -.2, .7, .2, -.3), '#f0f0f8', island=(22, 30), edge=0)
ce = P.part('centre', Sheet(grad=.4, noise=.1), '#f0c020', island=(10, 10))
rnd = random.Random(2)
for x, y, h, lean in ((0, .1, .5, (.03, -.02)), (-.2, .18, .38, (-.07, .02)), (.2, .15, .42, (.08, .03)), (.08, -.1, .3, (.04, -.08)), (-.12, -.06, .24, (-.06, -.07))):
    top = Vector((x + lean[0], y + lean[1], h)); up = Vector((lean[0] * 2, lean[1] * 2 - .25, 1)).normalized()
    tube(st, [((x, y, 0), .014), (top, .01)], n=3, rect=(0, 0, .3, 1))
    for k in range(2): a = rnd.uniform(0, 6.28); blade(st, (x, y, 0), (x + math.sin(a) * .13, y + math.cos(a) * .13, h * rnd.uniform(.35, .55)), .06, (.3, 0, 1, 1))
    ax = up.cross(Vector((1, 0, 0))).normalized(); ay = up.cross(ax)
    for k in range(5): a = 2 * math.pi * k / 5; d = ax * math.sin(a) + ay * math.cos(a); blade(pe, top, top + d * .1 + up * .035, .075, facing=up, at=.55)
    skin(ce, [[top + (ax * math.sin(a) + ay * math.cos(a)) * .03 + up * .004 for a in (2 * math.pi * k / 5 for k in range(5))], [top + up * .03]])
P.finish(describe='clump of five daisy flowers on thin stems of different height, each a ring of five pointed petals round a domed centre, long leaves at the foot',
         tags=['flower', 'flowers', 'daisy', 'plant', 'meadow', 'garden', 'nature', 'decoration'], solid=None, made_for='meadow, garden and village levels (walk-through decoration)')

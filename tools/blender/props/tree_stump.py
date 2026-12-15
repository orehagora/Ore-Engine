# Tree stump: five spreading root toes, tapering bark sides, a tilted sawn top with growth rings and a standing
# splinter where the trunk broke off, a small side shoot with two leaves.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('tree_stump', 'level_piece', tex=(64, 64), budget=(90, 170))
b = P.part('bark', 'bark', '#6a4a2c', island=(60, 34), round_=.2)
toes = [1.35, .8, 1.25, .78, 1.3, .8, 1.2, .8, 1.3, .78]
R = lathe(b, [(0, .37), (.1, .3), (.3, .27), (.5, .255, .255, (0, 0))], n=10, rect=(0, 0, 1, .8), mul=lambda j: toes if j == 0 else [1 + (q - 1) * .4 for q in toes] if j == 1 else None)
top = [q + Vector((0, 0, .08 * q.x / .25 + .03)) for q in hring((0, 0, .5), .255, n=10)]
skin(b, [R[-1], top], (0, .8, 1, .9))
w = P.part('wood', 'endgrain', '#c9a468', island=(30, 30))
flat(w, top, FULL)
sp = P.part('splinter', Sheet(grad=.4, streak=.3), '#b89058', island=(14, 20))
tri(sp, [(-.22, .1, .46), (-.16, .2, .47), (-.21, .16, .86)]); tri(sp, [(-.16, .2, .47), (-.04, .245, .5), (-.12, .22, .74)]); tri(sp, [(-.25, -.02, .45), (-.22, .1, .46), (-.245, .04, .7)])
lf = P.part('leaf', Sheet(grad=-.3, noise=.1).line(.5, 0, .5, 1, .2, 1), '#4a9a3a', island=(10, 14))
blade(lf, (.25, -.1, .3), (.5, -.2, .52), .16); blade(lf, (.25, -.1, .3), (.42, -.32, .34), .14)
P.finish(describe='tree stump, five spreading root toes, tapering bark sides, tilted sawn top with growth rings, standing splinters on one edge, small leafy side shoot',
         tags=['stump', 'tree stump', 'wood', 'forest', 'seat', 'nature', 'logging'], solid=[.7, .62, .7], made_for='forest and village levels: a seat, a chopping block, cover')

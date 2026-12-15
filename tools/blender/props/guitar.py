# Electric guitar leaning on an A-frame stand: a two-horn body with a waist, a pickguard, two pickups, a bridge and
# two knobs, a long neck with painted frets, a slanted head with six tuning pegs.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('guitar', 'prop', tex=(64, 64), budget=(150, 250))
L = lambda x, y, z: Vector((x, y + .17 * z - .09, z))        # everything on the guitar leans back
OUT = [(-.05, .1), (.05, .1), (.14, .13), (.17, .22), (.13, .31), (.125, .39), (.15, .5), (.09, .46), (.045, .45), (-.045, .45), (-.1, .49), (-.165, .56), (-.135, .4), (-.14, .31), (-.175, .22), (-.14, .13)]
B = (-.18, .1, .18, .56)
b = P.part('body', Sheet(B, grad=.3, noise=.08).ell(-.1, .14, .1, .3, .12).line(-.12, .5, -.15, .3, .2, 1.5), '#c8301c', island=(36, 44)); FA, ED = (0, 0, 1, .88), (0, .88, 1, 1)
P.paint['body'][0][0] = list(FA); P.area('body', ED, Sheet(grad=.4, noise=.06))
F_, K_ = [L(x, -.022, z) for x, z in OUT], [L(x, .022, z) for x, z in OUT]
proj(b, F_, FA, B); proj(b, K_, FA, B); skin(b, [F_, K_], ED, vs=[0, 1])
pg = P.part('plate', Sheet(grad=.2, noise=.06).outline(0, 0, 1, 1, -.2, 1), '#f0ece0', island=(14, 18))
flat(pg, [L(x, -.026, z) for x, z in ((-.03, .15), (.1, .16), (.13, .24), (.085, .43), (.0, .43), (-.02, .3))])
n = P.part('neck', Sheet(grad=.2, noise=.1).grid(0, 0, 1, .78, 1, 12, -.22, 1, .82).rect(0, .78, 1, 1, .1), '#5a3a22', island=(10, 60))
skin(n, [[L(x, y, .43) for x, y in ((-.03, -.03), (.03, -.03), (.03, .0), (-.03, .0))], [L(x, y, .93) for x, y in ((-.022, -.03), (.022, -.03), (.022, -.005), (-.022, -.005))]], (0, 0, 1, .78))
slab(n, [L(x, -.02, z) for x, z in ((-.022, .93), (.022, .93), (.05, .98), (.045, 1.1), (-.01, 1.12), (-.04, 1.0))], (0, .0034 + .016, 0), (0, .78, 1, 1), (0, .78, 1, 1))
m = P.part('metal', Sheet(grad=.4, noise=.06).line(0, .5, 1, .5, -.3, 1), '#c8ccd4', island=(12, 10))
for z in (.3, .38): pbox(m, L(-.045, -.034, z), L(.045, -.034, z) + Vector((0, .012, .035)))
pbox(m, L(-.05, -.036, .19), L(.05, -.036, .19) + Vector((0, .014, .03)))
for x, z in ((.1, .2), (.115, .27)): disc(m, L(x, -.032, z), .016, (0, -1, .17), n=5)
for i in range(6): sg = -1 if i < 3 else 1; z = 1.0 + .035 * (i % 3) + (.015 if sg > 0 else 0); pbox(m, L(sg * .05 - .012 + sg * .0, -.014, z), L(sg * .05 + .012, -.014, z) + Vector((0, .012, .022)))
s = P.part('stand', Sheet(grad=.2, round_=.3, noise=.08), '#2a2c30', island=(10, 40))
for path in ([(0, .0, .62), (-.2, -.1, 0)], [(0, .0, .62), (.2, -.1, 0)], [(0, .0, .62), (0, .26, 0)], [(-.11, -.06, .3), (-.11, -.14, .09), (-.11, -.2, .13)], [(.11, -.06, .3), (.11, -.14, .09), (.11, -.2, .13)], [(-.11, -.06, .3), (.11, -.06, .3)]):
    tube(s, [(q, .012) for q in path], n=3)
P.finish(describe='electric guitar leaning on an A-frame stand, two-horn body with a waist, pickguard, two pickups, bridge and two knobs, long neck with frets, slanted head with six tuning pegs',
         tags=['guitar', 'electric guitar', 'instrument', 'music', 'stand', 'decoration', 'streamer', 'floor'], solid=None, made_for='streamer room template', offcentre=True)

# Crow's nest mast: a tall wooden mast, a yard arm with a furled sail lower down, a round lookout platform near the top
# with a plank floor and a railing of posts and a top rail, a flag at the masthead, and a rope ladder of two side ropes
# with crossed rungs running up to the platform.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('crows_nest', 'level_piece', tex=(64, 64), budget=(90, 260))
ZN = 7.0
m = P.part('mast', 'bark', '#7a5a3a', island=(20, 64), round_=.3)
tube(m, [((0, 0, 0), .16), ((0, 0, 9.0), .1)], n=6)
beam(m, (-2.2, 0, 5.0), (2.2, 0, 5.0), .12, .12)
sl = P.part('sail', 'fabric', '#e8dcc0', island=(40, 14))
tube(sl, [((-2.0, -.12, 4.85), .14), ((0, -.14, 4.8), .2), ((2.0, -.12, 4.85), .14)], n=5, up=(0, 1, 0))
pl = P.part('platform', 'planks', '#8a6040', island=(40, 30), n=6, nails=True)
lathe(pl, [(ZN - .25, .2), (ZN - .05, .95), (ZN, .95)], n=10, cap1=FULL)
r = P.part('railing', 'bark', '#6a4a30', island=(20, 30), round_=.2)
for k in range(10):
    a = 2 * math.pi * (k + .5) / 10; tube(r, [((math.cos(a) * .9, math.sin(a) * .9, ZN), .025), ((math.cos(a) * .9, math.sin(a) * .9, ZN + .8), .025)], n=3)
lathe(r, [(ZN + .76, .93), (ZN + .84, .93), (ZN + .84, .87), (ZN + .76, .87)], n=10)
fl = P.part('flag', Sheet(grad=.2, noise=.08).ell(.35, .3, .6, .7, .4).line(.3, .25, .65, .75, .4, 2).line(.3, .75, .65, .25, .4, 2), '#2a2a2e', island=(20, 14), edge=0)
for y in (-.01, .01): quad(fl, [(0, y, 8.4), (1.0, y, 8.45), (1.0, y, 9.0), (0, y, 8.95)] if y < 0 else [(1.0, y, 8.45), (0, y, 8.4), (0, y, 8.95), (1.0, y, 9.0)])
ro = P.part('rope', 'rope', '#c8a870', island=(20, 50))
B0, B1 = Vector((.9, -1.6, 0)), Vector((.15, -.85, ZN - .2))
sd = Vector((.25, .25, 0))
for s in (-1, 1): tube(ro, [(B0 + sd * s, .025), (B1 + sd * s * .6, .02)], n=3)
for k in range(9):
    t = (k + .6) / 10; c = B0 + (B1 - B0) * t; w = sd * (1 - .4 * t)
    tube(ro, [(c - w, .018), (c + w, .018)], n=3)
P.finish(describe='crows nest mast, tall wooden mast with a yard arm and furled sail, round lookout platform near the top with a post railing and top rail, flag at the masthead, rope ladder with crossed rungs up to the platform',
         tags=['crows nest', 'mast', 'lookout', 'pirate', 'ship', 'sail', 'rigging', 'nautical'], solid=[.5, 9.0, .5], made_for='pirate ship decks and harbour scenes')

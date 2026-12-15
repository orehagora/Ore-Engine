# Checkpoint flag: a round stone base with a ring of studs, a tall pole with a ball top, a swallow-tailed pennant flying
# from it with a big tick mark, and a glowing ring set in the base.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('checkpoint_flag', 'level_piece', tex=(64, 64), budget=(90, 170))
b = P.part('base', 'blocks', '#8a8680', island=(40, 20), rows=1, cols=6)
lathe(b, [(0, .45), (.15, .42), (.2, .3)], n=8, cap1=FULL)
g = P.part('glow_ring', Sheet(grad=0, noise=.05).grid(0, 0, 1, 1, 8, 1, .2, .6, 1), '#60ff80', island=(30, 6), edge=0)
lathe(g, [(.152, .43), (.152, .36)], n=8)
p = P.part('pole', 'metal', '#c8ccd0', island=(10, 50), streak=.1)
tube(p, [((0, 0, .2), .03), ((0, 0, 2.2), .025)], n=5); ball(p, (0, 0, 2.25), .06, n=5, rows=2)
f = P.part('flag', Sheet(grad=.2, noise=.1).line(.2, .5, .35, .3, .45, 3).line(.35, .3, .65, .75, .45, 3), '#3a9a40', island=(40, 30), edge=0)
pts = [(0, 0, 1.45), (.45, -.06, 1.42), (.9, 0, 1.38), (.72, .02, 1.7), (.95, 0, 2.05), (.45, -.06, 2.1), (0, 0, 2.15)]
uv = [(0, 0), (.5, 0), (1, 0), (.75, .5), (1, 1), (.5, 1), (0, 1)]
for i in (0, 1):   # a lazy wave: two panels
    f.face([Vector(pts[j]) for j in (0, 1, 5, 6)] if i == 0 else [Vector(pts[j]) for j in (1, 2, 3, 4, 5)], [uv[j] for j in ((0, 1, 5, 6) if i == 0 else (1, 2, 3, 4, 5))])
P.finish(describe='checkpoint flag, round stone base with a glowing ring, tall pole with a ball top, swallow-tailed pennant with a tick mark',
         tags=['checkpoint', 'flag', 'save point', 'respawn', 'platformer', 'pennant', 'marker'], solid=[.9, 2.3, .9],
         made_for='platformer levels: the respawn point; light the ring when reached')

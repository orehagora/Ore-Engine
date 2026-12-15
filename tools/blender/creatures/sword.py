# Sword: an upright arming sword, point up: a straight double-edged blade with a diamond section and a dark fuller
# down its middle, a crossguard with down-turned ends, a leather-wrapped grip and a round pommel at the bottom.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('sword', 'pickup', tex=(32, 128), budget=(90, 170))
po = P.part('pommel', Sheet(grad=.4, noise=.06, round_=.3).ell(.3, .55, .55, .8, .3), '#c8a040', island=(10, 10))
ball(po, (0, 0, .035), .032, .022, .035, n=6, rows=4)
g = P.part('grip', Sheet(grad=.1, noise=.06).grid(0, 0, 1, 1, 1, 6, -.28, 1, .45), '#4a2e1c', island=(10, 20))
tube(g, [((0, 0, .06), .02, .016), ((0, 0, .12), .023, .018), ((0, 0, .18), .02, .016)], n=6)
gd = P.part('guard', 'metal', '#c8a040', island=(24, 8), streak=.2)
tube(gd, [((-.14, 0, .165), .012, .014), ((-.12, 0, .185), .016, .02), ((-.04, 0, .2), .02, .024), ((.04, 0, .2), .02, .024), ((.12, 0, .185), .016, .02), ((.14, 0, .165), .012, .014)], n=4, up=(0, -1, 0), cap0=FULL, cap1=FULL)
bl = P.part('blade', Sheet(grad=.2, noise=.05, streak=.3).rect(.2, 0, .3, .86, -.3).rect(.7, 0, .8, .86, -.3).rect(.45, 0, .55, 1, .25).rect(.95, 0, 1, 1, .25).rect(0, 0, .05, 1, .25), '#d8dde4', island=(14, 80))
tube(bl, [((0, 0, .2), .042, .009), ((0, 0, .26), .04, .01), ((0, 0, .72), .034, .009), ((0, 0, .85), .022, .007), ((0, 0, .94), 0)], n=4, phase=0, cap0=FULL)
P.finish(describe='upright arming sword, straight double-edged blade with a diamond section and a fuller, crossguard with down-turned ends, wrapped grip, round pommel',
         tags=['sword', 'blade', 'weapon', 'melee', 'knight', 'medieval', 'fantasy', 'collectible'], solid=None, made_for='any game: a melee weapon pickup', rig='rigid_parts')

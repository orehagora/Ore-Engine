# Ammo box: a steel can with rounded corners and a raised rib round the middle, stencilled marks on the sides, a lid
# (part `lid`, origin on the back hinge line) with a folding carry handle on top and a clamp latch on the front.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('ammo_box', 'pickup', tex=(64, 64), budget=(90, 170))
HX, HY, H, LH = .2, .12, .22, .05
# u runs back -> +X -> front (.5) -> -X: stencil marks on the front and back halves, a dark rib band
S = Sheet(grad=.3, noise=.1).rect(0, .5, 1, .58, .12).rect(.34, .7, .66, .82, .3).grid(.36, .2, .64, .36, 4, 1, .3, .7, .8).rect(.84, .7, .98, .82, .3).rect(.02, .7, .16, .82, .3)
b = P.part('box', S, '#556b3a', island=(60, 30))
ring = lambda z, k=1.0: hring((0, 0, z), HX * k, HY * k, 8, .5, .3)
skin(b, [ring(0, .96), ring(.1), ring(.1, 1.04), ring(.125, 1.04), ring(.125), ring(H)], FULL, cap0=(.4, .4, .6, .6))
lid = P.part('lid', Sheet(grad=.2, noise=.1).outline(.1, .1, .9, .9, -.2, 1), '#5e7642', pivot=(0, HY, H), island=(40, 26))
skin(lid, [ring(H, 1.03), ring(H + LH, 1.03), ring(H + LH + .008, .96)], (0, 0, 1, .3), cap1=(0, .3, 1, 1))
hd = P.part('handle', 'metal', '#3a3c40', pivot=(0, HY, H), parent='lid', island=(16, 8), streak=.2)
tube(hd, [((-.09, 0, H + LH), .012, .012), ((-.08, 0, H + LH + .05), .012, .012), ((.08, 0, H + LH + .05), .012, .012), ((.09, 0, H + LH), .012, .012)], n=4)
la = P.part('latch', Sheet(grad=.3, noise=.08).outline(.1, .1, .9, .9, -.3, 1).rect(.35, .3, .65, .7, .2), '#3a3c40', island=(10, 10))
pbox(la, (-.04, -HY * 1.03 - .018, H - .07), (.04, -HY * 1.03, H + .03))
P.finish(describe='ammo box, steel can with rounded corners and a raised rib round the middle, stencilled marks, lid with a folding carry handle, clamp latch on the front',
         tags=['ammo', 'ammo box', 'ammunition', 'crate', 'military', 'supplies', 'shooter', 'collectible'], solid=None, made_for='shooter games: refills ammunition (the lid opens)', rig='rigid_parts')

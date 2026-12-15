# Mouse on a mouse pad: a thin pad with cut corners and a stitched border, an arched mouse with a high back, two
# split buttons and a scroll wheel, its cable snaking off the back edge of the pad.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('mouse_and_pad', 'prop', tex=(64, 64), budget=(90, 170))
oct_ = lambda hx, hy, c, z: [Vector((x, y, z)) for x, y in ((-hx + c, -hy), (hx - c, -hy), (hx, -hy + c), (hx, hy - c), (hx - c, hy), (-hx + c, hy), (-hx, hy - c), (-hx, -hy + c))]
tr = P.part('trim', Sheet(grad=0, noise=.1), '#d82030', island=(20, 16))
A, B_ = oct_(.16, .13, .025, 0), oct_(.16, .13, .025, .005); skin(tr, [A, B_], vs=[0, 1]); flat(tr, B_)
pd = P.part('pad', Sheet(grad=0, noise=.2).outline(.03, .03, .97, .97, -.2, 1), '#26282e', island=(34, 28)); flat(pd, oct_(.15, .12, .022, .0065))
MX, MY = .03, -.01
ms = Sheet(grad=0, round_=.5, noise=.06).line(.5, .55, .5, 1, -.35, 1).line(.2, .55, .8, .55, -.3, 1).ell(.35, .15, .65, .4, .15)
pl = P.part('plastic', ms, '#3a3c44', island=(30, 34))
tube(pl, [((MX, MY + .055, .007), 0), ((MX, MY + .05, .014), .022, .008), ((MX, MY + .025, .022), .03, .016), ((MX, MY - .01, .02), .031, .014), ((MX, MY - .042, .014), .027, .008), ((MX, MY - .052, .008), 0)], n=8)
wl = P.part('wheel', Sheet(grad=.3, noise=.06).grid(0, 0, 1, 1, 1, 4, -.3, 1, .6), '#c8ccd4', island=(8, 10)); pbox(wl, (MX - .005, MY - .034, .026), (MX + .005, MY - .016, .034))
cb = P.part('cable', Sheet(grad=.3, noise=.06), '#18181c', island=(6, 30))
tube(cb, [((MX, MY - .05, .012), .004), ((MX - .01, MY - .09, .008), .004), ((MX + .03, -.135, .008), .004), ((MX + .02, -.19, .004), .004)], n=3)
P.finish(describe='computer mouse on a mouse pad, thin pad with cut corners and a border, arched mouse with a high back, two split buttons and a scroll wheel, cable snaking off the pad',
         tags=['mouse', 'mouse pad', 'computer', 'pc', 'desk', 'gaming', 'streamer', 'surface'], solid=None, made_for='streamer room template', offcentre=True)

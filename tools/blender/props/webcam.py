# Webcam sitting on a monitor top: a wide pill-shaped body with a big round lens ringed in metal, a small glowing
# light beside it, hinged on a folding clip with a flat foot and a front lip.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('webcam', 'prop', tex=(64, 64), budget=(90, 170))
HX, R, Z = .05, .022, .06
b = P.part('plastic', Sheet(grad=.3, noise=.06, round_=.3), '#1e1e24', island=(30, 24))
rings = [xring(x, (0, Z), R * k, R * k * 1.05, 8) for x, k in ((-HX - .01, .6), (-HX, 1.0), (HX, 1.0), (HX + .01, .6))]
skin(b, rings, (0, 0, 1, .8), cap0=(0, .8, .5, 1), cap1=(.5, .8, 1, 1))
cl = P.part('clip', Sheet(grad=.3, noise=.06), '#2c2c32', island=(20, 16))
tube(cl, [((-.012, 0, Z - R + .004), .008), ((.012, 0, Z - R + .004), .008)], n=4, up=(0, 1, 0))           # hinge knuckle
pbox(cl, (-.02, -.012, .012), (.02, .012, Z - R))                                                          # neck
pbox(cl, (-.03, -.03, 0), (.03, .03, .012))                                                                 # clip foot resting on the monitor top
pbox(cl, (-.03, -.034, 0), (.03, -.03, .016))                                                               # front lip
ln = P.part('lens', Sheet(grad=.2, noise=.03).ell(.1, .1, .9, .9, -.35).ell(.3, .55, .45, .72, .6).ell(.55, .3, .62, .4, .3), '#30384a', island=(14, 14), edge=0)
disc(ln, (0, -R * 1.05 - .004, Z), .017, (0, -1, 0), n=8)
rm = P.part('metal', 'metal', '#b8bcc4', island=(14, 6), streak=.2)
skin(rm, [[Vector((.02 * math.sin(a), -R * 1.05 - .002, Z + .02 * math.cos(a))) for a in (2 * math.pi * k / 8 for k in range(8))],
          [Vector((.026 * math.sin(a), -R * 1.05 + .004, Z + .026 * math.cos(a))) for a in (2 * math.pi * k / 8 for k in range(8))]])
g = P.part('glow_led', Sheet(grad=.5, noise=.05).ell(.2, .4, .6, .8, .4), '#40c0ff', island=(6, 6), edge=0)
disc(g, (.036, -R * .95 - .003, Z + .006), .004, (0, -1, 0), n=4)
P.finish(describe='webcam on a monitor top, wide pill-shaped body with a big round lens ringed in metal, small light, folding clip with a flat foot and a front lip',
         tags=['webcam', 'camera', 'web camera', 'facecam', 'streaming', 'streamer', 'monitor', 'desk', 'surface'], solid=None, made_for='streamer room template', offcentre=True)

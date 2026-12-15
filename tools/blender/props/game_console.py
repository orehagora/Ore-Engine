# Game console: a flat home console, a wide lower chassis with a stepped raised top deck, a round disc lid on the
# deck, two controller ports and power and reset buttons on the front, vent slots, a glowing power light.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('game_console', 'prop', tex=(64, 64), budget=(90, 170))
HX, HY, H1, H2 = .16, .12, .045, .07
TOP = Sheet((-HX, -HY, HX, HY), grad=0, noise=.06, round_=0).grid(.06, -.1, .14, .1, 1, 8, -.2, .8, .4)        # vents on the right of the deck
FR = Sheet((-HX, 0, HX, H1), grad=.3, noise=.06).rect(-.13, .012, -.05, .03, -.35).rect(-.04, .012, .04, .03, -.35).line(-HX, .04, HX, .04, -.2, 1)
p = P.part('plastic', Sheet(grad=.3, noise=.06), '#c8c8cc', island=(50, 44))
TR, FT, SD = (0, 0, 1, .6), (0, .6, .6, 1), (.6, .6, 1, 1)
P.paint['plastic'][0][0] = list(SD); P.area('plastic', TR, TOP); P.area('plastic', FT, FR)
lo = [(-HX, -HY, 0), (HX, -HY, 0), (HX, HY, 0), (-HX, HY, 0)]
proj(p, [(-HX, -HY, 0), (HX, -HY, 0), (HX, -HY, H1), (-HX, -HY, H1)], FT, (-HX, 0, HX, H1), (0, 2))
for a, b in (((HX, -HY), (HX, HY)), ((HX, HY), (-HX, HY)), ((-HX, HY), (-HX, -HY))):
    quad(p, [(a[0], a[1], 0), (b[0], b[1], 0), (b[0], b[1], H1), (a[0], a[1], H1)], SD)
proj(p, [(-HX, -HY, H1), (HX, -HY, H1), (HX, -.02, H1), (-HX, -.02, H1)], TR, (-HX, -HY, HX, HY), (0, 1))   # front strip of the lower deck
D0, D1 = -.02, HY - .01                                                                                         # raised deck behind
pbox(p, (-HX + .01, D0, H1), (HX - .01, D1, H2), sides=SD, top=None, skip='t')
proj(p, [(-HX + .01, D0, H2), (HX - .01, D0, H2), (HX - .01, D1, H2), (-HX + .01, D1, H2)], TR, (-HX, -HY, HX, HY), (0, 1))
proj(p, [(-HX, HY, H1), (HX, HY, H1), (HX, D1, H1), (-HX, D1, H1)], TR, (-HX, -HY, HX, HY), (0, 1))
t = P.part('trim', Sheet(grad=.3, noise=.06).ell(.15, .15, .85, .85, -.15).ell(.42, .42, .58, .58, -.25), '#5a5a64', island=(20, 20))
lathe(t, [(H2, .07, .07, (-.05, .045)), (H2 + .005, .068, .068, (-.05, .045))], n=14, cap1=FULL)               # round disc lid
for x in (-.11, -.04):   # controller ports: dark recessed slots on the front
    pbox(t, (x - .025, -HY - .006, .014), (x + .025, -HY, .032), skip='t')
for x in (.07, .12): pbox(t, (x - .015, D0 - .004, H1), (x + .015, D0 + .02, H1 + .008))                   # power and reset buttons
g = P.part('glow_led', Sheet(grad=.5, noise=.05).ell(.2, .4, .6, .8, .4), '#40ff60', island=(6, 6), edge=0)
quad(g, [(.025, -HY - .002, .02), (.035, -HY - .002, .02), (.035, -HY - .002, .028), (.025, -HY - .002, .028)])
P.finish(describe='flat home game console, wide lower chassis with a stepped raised top deck, round disc lid, two controller ports and power and reset buttons on the front, vent slots, power light',
         tags=['game console', 'console', 'video game', 'retro', 'gaming', 'tv', 'streamer', 'desk', 'surface'], solid=None, made_for='streamer room template')

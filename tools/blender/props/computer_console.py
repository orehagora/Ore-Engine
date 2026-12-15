# Sci-fi computer console: a pedestal with a toe recess, a sloped control deck of glowing keys, a tall slanted screen
# hood, side fins with light strips, a cable trunk out of the back into the floor.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('computer_console', 'prop', tex=(64, 64), budget=(90, 170))
HX = .6
PRO = [(-.15, 0), (.3, 0), (.3, 1.05), (.18, 1.6), (-.02, 1.6), (-.08, 1.05), (-.5, .95), (-.5, .82), (-.15, .74)]   # (y, z) round the side
b = P.part('body', Sheet(grad=.3, noise=.05).grid(0, 0, 1, 1, 1, 6, -.1, .9, .08), '#5a6270', island=(60, 50))
for i in range(len(PRO)):
    (y0, z0), (y1, z1) = PRO[i], PRO[(i + 1) % len(PRO)]
    quad(b, [(HX, y0, z0), (-HX, y0, z0), (-HX, y1, z1), (HX, y1, z1)])
f = P.part('fin', Sheet(grad=.3, noise=.05).outline(.05, .05, .95, .95, -.25, 1).line(.1, .2, .1, .8, .2, 1), '#3a404a', island=(40, 40))
for sg in (-1, 1):
    x = sg * HX
    for poly in ([PRO[0], PRO[1], PRO[2], PRO[5], PRO[8]], [PRO[2], PRO[3], PRO[4], PRO[5]], [PRO[5], PRO[6], PRO[7], PRO[8]]):
        pts = [Vector((x + sg * .03, y, z)) for y, z in poly]; flat(f, pts if sg > 0 else pts[::-1])
g = P.part('glow_screen', Sheet(grad=.3, noise=.05).rect(0, 0, 1, 1, -.2).grid(.08, .1, .92, .9, 1, 6, .25, .85, .4).rect(.6, .55, .9, .85, .3), '#40e0c0', island=(30, 30), edge=0)
(y0, z0), (y1, z1) = PRO[5], PRO[4]; nrm = Vector((0, -(z1 - z0), (y1 - y0))).normalized() * .012
quad(g, [Vector((-HX + .08, y0, z0 + .05)) + nrm, Vector((HX - .08, y0, z0 + .05)) + nrm, Vector((HX - .08, y1, z1 - .06)) + nrm, Vector((-HX + .08, y1, z1 - .06)) + nrm])
k = P.part('glow_keys', Sheet(grad=.2, noise=.04).rect(0, 0, 1, 1, -.4).grid(.05, .1, .95, .9, 8, 3, .3, .7, .6), '#ffb040', island=(30, 14), edge=0)
(y0, z0), (y1, z1) = PRO[6], PRO[5]
quad(k, [(-HX + .1, y0 + .04, z0 + .015), (HX - .1, y0 + .04, z0 + .015), (HX - .1, y1 - .04, z1 + .012), (-HX + .1, y1 - .04, z1 + .012)])
c = P.part('cable', 'metal', '#2a2c30', island=(14, 30), streak=.3)
tube(c, [((0, .3, .8), .1), ((0, .45, .6), .1), ((0, .55, .25), .1), ((0, .6, 0), .12)], n=6, cap0=FULL)
for sg in (-1, 1): beam(k, (sg * (HX + .035), -.48, .9), (sg * (HX + .035), -.1, .99), .02, .03)
P.finish(describe='sci-fi computer console, pedestal with a toe recess, sloped control deck of glowing keys, tall slanted screen hood, side fins with light strips, cable trunk into the floor at the back',
         tags=['computer', 'console', 'terminal', 'control panel', 'sci-fi', 'spaceship', 'bridge', 'station', 'screen', 'interact'], solid=True,
         made_for='sci-fi bases and spaceship bridges: a terminal to use')

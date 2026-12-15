# Old television set: a boxy wooden-cased tube TV with a bulging glowing screen, a speaker grille, on four splayed legs,
# a rabbit-ear aerial on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('tv_old', 'prop', tex=(64, 64), budget=(60, 170))
c = P.part('case', 'planks', '#7a5030', island=(40, 40), n=3, dir='h', nails=False)
pbox(c, (-.4, -.25, .35), (.4, .25, .9))
p = P.part('panel', Sheet(grad=.2, noise=.06).grid(.1, .45, .9, .9, 1, 6, -.3, .9, .4).ell(.25, .1, .45, .3, -.3).ell(.55, .1, .75, .3, -.3), '#3a3634', island=(16, 30))
quad(p, [(.18, -.255, .4), (.36, -.255, .4), (.36, -.255, .85), (.18, -.255, .85)])
g = P.part('glow_screen', Sheet(grad=.3, noise=.3).grid(0, 0, 1, 1, 1, 16, .15, 1, .4), '#a8c8b0', island=(30, 30), edge=0)
rg = [Vector((-.1 + .23 * math.cos(a) * .9, -.26, .62 + .22 * math.sin(a) * .9)) for a in (2 * math.pi * k / 8 + math.pi / 8 for k in range(8))]
skin(g, [rg, [Vector((-.1, -.3, .62))]])
l = P.part('legs', 'bark', '#5a3a20', island=(16, 20), round_=.2)
for x in (-.32, .32):
    for y in (-.18, .18): tube(l, [((x * 1.15, y * 1.2, 0), .02), ((x, y, .35), .025)], n=4)
a = P.part('aerial', 'metal', '#c8ccd0', island=(10, 20), streak=.1)
for sg in (-1, 1): tube(a, [((0, .1, .9), .008), ((sg * .25, .15, 1.35), .006)], n=3)
P.finish(describe='old television set, boxy wooden-cased tube TV with a bulging glowing screen and speaker grille, on four splayed legs, rabbit-ear aerial',
         tags=['television', 'tv', 'crt', 'retro', 'horror', 'static', 'living room', 'haunted', 'screen'], solid=[.8, 1.35, .5], made_for='horror and retro living rooms')

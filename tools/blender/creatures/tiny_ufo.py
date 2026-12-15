# Tiny UFO: a small flying saucer, a wide lens-shaped disc hull with a raised rim band of round lights, a clear glass
# dome on top with a small big-eyed pilot silhouette inside, three stubby landing legs folded under, and a glowing beam
# ring underneath (glow part). Floats; the dome, lights and beam ring are separate parts.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('tiny_ufo', 'enemy', tex=(128, 128), budget=(300, 900))
HULL, DARK = '#b8c0c8', '#3a3e46'
Z = .35
b = P.part('hull', Sheet(grad=.35, noise=.06, round_=.1).line(0, .55, 1, .55, -.3, 1).line(0, .3, 1, .3, -.2, 1).grid(0, .7, 1, .9, 12, 1, -.2, .3, .5), HULL, pivot=(0, 0, Z), island=(56, 40))
lathe(b, [(Z - .1, 0), (Z - .09, .16), (Z - .05, .36), (Z - .01, .46), (Z + .02, .47), (Z + .06, .38), (Z + .1, .22), (Z + .11, .18)], n=12)
lt = P.part('glow_lights', Sheet(grad=.2, noise=.04).ell(.2, .2, .8, .8, .3), '#ffd040', parent='hull', pivot=(0, 0, Z), island=(10, 10), edge=0)
for k in range(10):
    a = 2 * math.pi * (k + .5) / 10; disc(lt, (math.sin(a) * .468, -math.cos(a) * .468, Z + .005), .025, (math.sin(a), -math.cos(a), 0), n=5)
dm = P.part('dome', Sheet(grad=.4, noise=.04).poly([(.15, .2), (.3, .2), (.6, .9), (.45, .9)], .25), '#9ad8f0', parent='hull', pivot=(0, 0, Z + .11), island=(30, 24))
ball(dm, (0, 0, Z + .1), .18, n=10, rows=3, a0=0, a1=90)
pl = P.part('pilot', Sheet(grad=.3, noise=.06).ell(.2, .5, .45, .75, -.4).ell(.55, .5, .8, .75, -.4), '#6ac860', parent='dome', pivot=(0, 0, Z + .11), island=(14, 14))
ball(pl, (0, 0, Z + .2), .055, .05, .06, n=7, rows=3)
tube(pl, [((0, 0, Z + .11), .04), ((0, 0, Z + .16), .03)], n=5)
eyes(P, 'pilot', [(sg * .022, -.045, Z + .21) for sg in (-1, 1)], .016, normal=(.3, -1, 0), name='pilot_eyes', tint='#101010', n=5, ry=.022)
bm = P.part('glow_beam', Sheet(grad=-.3, noise=.05).grid(0, .1, 1, .9, 8, 1, .2, .5, .8), '#70ff9a', parent='hull', pivot=(0, 0, Z - .1), island=(36, 14), edge=0)
lathe(bm, [(.0, .24), (Z - .14, .13), (Z - .09, .12)], n=10)
lathe(bm, [(Z - .09, .1), (Z - .14, .11), (.0, .22)], n=10)
lg = P.part('legs', Sheet(grad=.3, noise=.06, round_=.3), DARK, parent='hull', pivot=(0, 0, Z - .06), island=(14, 14))
for k in range(3):
    a = 2 * math.pi * k / 3 + .5; c, s_ = math.sin(a), -math.cos(a)
    tube(lg, [((c * .22, s_ * .22, Z - .06), .02), ((c * .3, s_ * .3, Z - .14), .015), ((c * .31, s_ * .31, Z - .16), .035, .035)], n=4)
P.finish(describe='tiny UFO, small flying saucer with a wide lens-shaped disc hull, a rim band of round lights, a glass dome on top, three stubby landing legs, a glowing beam ring underneath',
         tags=['ufo', 'flying saucer', 'saucer', 'alien', 'spaceship', 'craft', 'flying', 'hovering', 'sci-fi', 'space', 'city', 'monster', 'enemy'], solid=[.95, .55, .95],
         made_for='sci-fi, space and city levels: a small hovering abductor', rig='rigid_parts')

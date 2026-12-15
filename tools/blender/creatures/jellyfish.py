# Floating jellyfish: a big glowing domed bell with a scalloped rim and a hollow underside, four frilly ribbon arms
# hanging from the centre and a ring of long thin wavy tentacles trailing from the rim. Floats with the tentacle tips
# just above the ground. Arms and tentacles pivot under the bell.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('jellyfish', 'enemy', tex=(128, 128), budget=(300, 900))
BELL, INNER, ARMS, TENT = '#78d0ff', '#2e5a8e', '#c890ff', '#9cd8ff'
Z = 1.3; R = .42
g = P.part('glow_bell', Sheet(grad=.25, noise=.06, round_=.2).grid(0, .1, 1, .7, 12, 1, .14, .5, .9).ell(.3, .6, .5, .9, .2), BELL, pivot=(0, 0, Z), island=(56, 36))
ball(g, (0, 0, Z), R, R, .34, n=12, rows=4, a0=-12, a1=90, mul=lambda j: [1.0, 1.0] * 6 if j else [1.07, .97] * 6)
zr = Z - .34 * math.sin(math.radians(12)); rr = R * math.cos(math.radians(12))
inn = P.part('bell_inner', Sheet(grad=-.2, noise=.08, round_=.2).ell(.3, .3, .7, .7, -.25), INNER, parent='glow_bell', pivot=(0, 0, Z), island=(30, 24))
lathe(inn, [(zr + .002, rr * .98, rr * .98), (Z - .02, rr * .7, rr * .7), (Z + .07, rr * .35, rr * .35), (Z + .09, 0)][::-1], n=12, mul=[1.07, .97] * 6)
ar = P.part('arms', Sheet(grad=.3, noise=.1).line(.5, 0, .5, 1, -.2, 1).line(.2, 0, .25, 1, .15, 1).line(.8, 0, .75, 1, .15, 1), ARMS, parent='glow_bell', pivot=(0, 0, Z - .05), island=(30, 50))
for k in range(4):
    a = math.pi / 2 * k + .4; c, s_ = math.cos(a), math.sin(a)
    path = []
    for j in range(6):
        t = j / 5; w = math.sin(t * 5 + k) * .06; r = .06 + .08 * t
        path.append(((c * r - s_ * w, s_ * r + c * w, Z - .02 - t * .75), .075 * (1 - .55 * t), .022))
    tube(ar, path + [((c * .16, s_ * .16, Z - .86), 0)], n=4, up=(c, s_, 0))
te = P.part('tentacles', Sheet(grad=.4, noise=.08).line(.5, 0, .5, 1, .2, 1), TENT, parent='glow_bell', pivot=(0, 0, zr), island=(24, 56))
for k in range(10):
    a = 2 * math.pi * (k + .5) / 10; c, s_ = math.cos(a), math.sin(a); r0 = rr * .92; L = .95 + .25 * ((k * 7) % 3) / 2
    path = [((c * (r0 + .06 * math.sin(t * 6 + k)) - s_ * .05 * math.sin(t * 4 + k), s_ * (r0 + .06 * math.sin(t * 6 + k)) + c * .05 * math.sin(t * 4 + k), zr - t * L), .018 * (1 - .6 * t))
            for t in (0, .25, .5, .75, 1.0)]
    tube(te, path[:-1] + [(path[-1][0], 0)], n=3)
P.finish(describe='floating jellyfish, big domed bell with a scalloped rim and hollow underside, four frilly ribbon arms hanging from the centre, a ring of long thin wavy tentacles trailing from the rim',
         tags=['jellyfish', 'jelly', 'medusa', 'floating', 'glowing', 'sea', 'ocean', 'underwater', 'cave', 'space', 'monster', 'enemy'],
         solid=[.8, 1.5, .8], made_for='underwater, sea-cave and dream levels: a slow drifting stinger', rig='rigid_parts')

# Winners' podium: three blocks side by side, the tallest in the middle (1st), 2nd on the left, 3rd on the right,
# chamfered top edges, the place numbers painted big on the fronts, a carpet top on each block.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('podium', 'prop', tex=(128, 64), budget=(90, 170))
BW, D, C = .9, .9, .06   # block width, depth, chamfer
blocks = [(-BW, .75, 2), (0, 1.1, 1), (BW, .5, 3)]
DIG = {1: [[(.5, .15), (.5, .85), (.36, .72)]], 2: [[(.3, .7), (.45, .84), (.62, .82), (.68, .66), (.3, .16), (.72, .16)]],
       3: [[(.3, .8), (.7, .8), (.5, .54), (.68, .44), (.68, .26), (.52, .14), (.3, .2)]]}
b = P.part('block', 'sheet', '#e8e8ec', island=(120, 50))
for i, (x, h, num) in enumerate(blocks):
    S = Sheet(grad=.3, noise=.06).outline(.04, .06, .96, .94, -.18, 1.2)
    for pl in DIG[num]:
        for (u0, v0), (u1, v1) in zip(pl, pl[1:]): S.line(.3 + .4 * u0, .15 + .7 * v0, .3 + .4 * u1, .15 + .7 * v1, -.5, 3.2)
    R = P.area('block', (i / 3, 0, (i + 1) / 3, 1), S)
    oct_ = lambda k, z: [Vector((x + a * (BW / 2 - k), b_ * (D / 2 - k), z)) for a, b_ in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    lo, mid = oct_(0, 0), oct_(0, h - C)
    for j in range(4):
        f = [lo[j], lo[(j + 1) % 4], mid[(j + 1) % 4], mid[j]]
        quad(b, f, R if j == 0 else sub(R, 0, 0, 1, .12))
t = P.part('carpet', 'fabric', '#c02a2a', island=(60, 24))
for i, (x, h, num) in enumerate(blocks):
    mid = [Vector((x + a * BW / 2, bb * D / 2, h - C)) for a, bb in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    top = [Vector((x + a * (BW / 2 - C), bb * (D / 2 - C), h)) for a, bb in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    skin(t, [mid, top], sub(FULL, i / 3, 0, (i + 1) / 3, .3)); quad(t, top, sub(FULL, i / 3, .3, (i + 1) / 3, 1))
g = P.part('trim', 'metal', '#d8b040', island=(30, 10), streak=.2)
for x, h, num in blocks: beam(g, (x - BW / 2 + .02, -D / 2 - .015, .06), (x + BW / 2 - .02, -D / 2 - .015, .06), .03, .08, caps=(False, False))
P.finish(describe='winners podium, three blocks side by side, tallest in the middle for first, second on the left, third on the right, big place numbers on the fronts, chamfered carpet tops',
         tags=['podium', 'winners', 'ceremony', 'sports', 'arena', 'racing', 'trophy', 'first place', 'stage'], solid=True,
         made_for='sports and racing levels: the prize ceremony')

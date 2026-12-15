# Goal arch: two tall striped pillars on square feet joined by a curved arch beam, a wide cloth banner hanging under the
# arch with a big star mark, ball lights on the pillar tops.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('goal_arch', 'level_piece', tex=(64, 64), budget=(100, 260))
W, H = 1.8, 3.0
p = P.part('pillar', Sheet(grad=.3, noise=.05).check(0, 0, 1, 1, 1, 8, .22), '#e8e8e8', island=(30, 60))
for sg in (-1, 1):
    pbox(p, (sg * W - .3, -.3, 0), (sg * W + .3, .3, .25))
    lathe(p, [(.25, .2), (H, .17)], n=6, c=(sg * W, 0))
a = P.part('arch', 'sheet', '#e02a2a', island=(60, 20), grad=.2)
ring = lambda r, y: [Vector((-math.cos(t) * r, y, H + math.sin(t) * r * .45)) for t in (math.pi * k / 8 for k in range(9))]
for r0, r1 in ((W - .18, W + .18),):
    for y in (-.15, .15): pass
    A, B, C, D = ring(W - .18, -.15), ring(W + .18, -.15), ring(W + .18, .15), ring(W - .18, .15)
    skin(a, [A, B, C, D, A], closed=False)
b = P.part('banner', Sheet(grad=.3, noise=.08).poly([(.5, .9), (.58, .62), (.86, .62), (.63, .45), (.72, .15), (.5, .33), (.28, .15), (.37, .45), (.14, .62), (.42, .62)], .4).rect(0, 0, 1, .08, -.2), '#2a5ac8', island=(40, 30), edge=.1)
quad(b, [(-1.25, -.02, H - .95), (1.25, -.02, H - .95), (1.3, -.02, H + .02), (-1.3, -.02, H + .02)])
quad(b, [(1.25, .02, H - .95), (-1.25, .02, H - .95), (-1.3, .02, H + .02), (1.3, .02, H + .02)])
g = P.part('glow_ball', 'plain', '#ffe060', island=(14, 14), edge=0)
for sg in (-1, 1): ball(g, (sg * W, 0, H + .55 * 0 + .02 if False else H + .05), .14, n=6, rows=3)
P.finish(describe='goal arch, two tall striped pillars on square feet joined by a curved arch beam, wide banner hanging under it with a big star mark, ball lights on top',
         tags=['goal', 'finish', 'arch', 'level end', 'platformer', 'banner', 'finish line', 'exit', 'race'], solid=None,
         made_for='platformer and race levels: the level end to run through')

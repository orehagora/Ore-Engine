# Trophy cup: square stepped plinth with a blank plate, slim stem with a knop, a wide flaring bowl with a rolled rim
# and a dark inside, two looping handles.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('trophy_cup', tex=(64, 64), budget=(90, 170))
b = P.part('base', 'planks', '#3a2418', island=(30, 14), n=1, nails=False)
box(b, (-.12, -.12, 0), (.12, .12, .05), top=FULL); box(b, (-.09, -.09, .05), (.09, .09, .12), top=FULL)
pl = P.part('plate', Sheet(grad=.2).outline(0, 0, 1, 1, -.3, 1).grid(.1, .2, .9, .8, 1, 2, -.25, 1, .4), '#e8d9a0', island=(10, 6))
quad(pl, [(-.06, -.093, .06), (.06, -.093, .06), (.06, -.093, .11), (-.06, -.093, .11)])
g = P.part('gold', Sheet(grad=.3, noise=.06, round_=.0).poly([(.3, .25), (.38, .25), (.42, 1), (.32, 1)], .3).poly([(.6, .3), (.63, .3), (.66, 1), (.62, 1)], .2).line(0, .93, 1, .93, .25, 1), '#e8b828', island=(50, 44))
R = lathe(g, [(.12, .06), (.14, .025), (.22, .02), (.24, .045), (.34, .11), (.46, .15), (.5, .165)], n=8, rect=(0, 0, 1, .85))
skin(g, [R[-1], hring((0, 0, .49), .15, n=8)], (0, .85, 1, 1))
h = P.part('inside', Sheet(grad=.1), '#6a4a10', island=(8, 8)); flat(h, hring((0, 0, .485), .15, n=8))
for sg in (-1, 1):
    pts = [(sg * .13, .44), (sg * .23, .47), (sg * .26, .38), (sg * .2, .3), (sg * .09, .3)]                 # the handle loop (x, z)
    for a, c in zip(pts, pts[1:]): quad(g, [(a[0], -.018, a[1]), (a[0], .018, a[1]), (c[0], .018, c[1]), (c[0], -.018, c[1])], (0, .85, 1, 1))
P.finish(describe='trophy cup, square stepped plinth with a plate, slim stem with a knop, wide flaring bowl with a rolled rim, two looping handles',
         tags=['trophy', 'cup', 'prize', 'award', 'winner', 'racing', 'podium', 'goal', 'pickup', 'championship'], solid=[.3, .5, .3],
         made_for='racing: the prize at the finish, podium scene; goal object in any game')

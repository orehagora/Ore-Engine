# Boost pad: a low bevelled plate on the track with three glowing chevrons pointing forward (+Y), a raised glowing
# rail along each side and four small fins at the corners.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('boost_pad', tex=(64, 64), budget=(40, 170))
p = P.part('pad', Sheet(grad=.1, noise=.12).outline(.03, .03, .97, .97, -.25, 1).grid(0, 0, 1, 1, 1, 8, -.1, 1, .5), '#22242c', island=(40, 60))
skin(p, [hring((0, 0, 0), 1.0, 1.5, n=4, sq=.01), hring((0, 0, .06), .92, 1.42, n=4, sq=.01)], (0, 0, 1, .1))
proj(p, hring((0, 0, .06), .92, 1.42, n=4, sq=.01), (0, .1, 1, 1), (-.92, -1.42, .92, 1.42), (0, 1))
g = P.part('glow_arrows', Sheet(grad=.5, noise=.06).line(0, .5, 1, .5, .2, 1), '#30e0ff', island=(30, 12))
for i in range(3):
    y = -1.05 + i * .75
    for sg in (-1, 1): quad(g, [(0, y + .55, .075), (0, y + .9, .075), (sg * .62, y + .35, .075), (sg * .62, y, .075)])
    r = P.part('glow_rail', Sheet(grad=.4, noise=.06), '#ffd020', island=(30, 6)) if i == 0 else r
for sg in (-1, 1):
    box(r, (sg * .86 - .04, -1.3, .06), (sg * .86 + .04, 1.3, .12), top=FULL)
    for y in (-1.3, 1.3): tri(p, [(sg * .86, y - .12, .06), (sg * .86, y + .12, .06), (sg * .86, y - .1, .32)], (0, .2, .3, .5))   # fins
P.finish(describe='boost pad, low bevelled plate with three forward chevrons, a raised rail along each side and four small corner fins',
         tags=['boost', 'boost pad', 'speed pad', 'dash panel', 'arrow', 'racing', 'kart', 'track', 'pickup', 'turbo'], solid=None,
         made_for='kart racer and arcade racing tracks (drive over it; chevrons point to -Z in the game)')

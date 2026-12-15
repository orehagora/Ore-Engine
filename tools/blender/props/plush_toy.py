# Plush bear sitting up: pear-shaped body, big head, two round ears, a pale muzzle with a dark nose, two bead eyes,
# stubby arms hanging forward, legs stuck straight out with pale foot pads, a scarf round the neck with one end hanging.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('plush_toy', 'prop', tex=(64, 64), budget=(150, 250))
BD, HD, LB = (0, 0, .5, .55), (0, .55, .6, 1), (.5, 0, 1, .55)
f = P.part('fur', 'fur', '#b8824a', island=(60, 60), length=2.0, round_=.3, dense=.7)
ball(f, (0, .01, .15), .13, .12, .15, n=7, rows=4, rect=BD, mul=lambda j: [1.12 if j < 2 else 1] * 7)
ball(f, (0, 0, .375), .125, .115, .11, n=8, rows=4, rect=HD)
for sg in (-1, 1):
    ball(f, (sg * .095, .01, .46), .05, .025, .05, n=5, rows=2, a0=-20, rect=sub(HD, .7, .7, 1, 1))
    tube(f, [((sg * .11, 0, .27), .04), ((sg * .16, -.05, .19), .042), ((sg * .165, -.085, .12), .035), ((sg * .16, -.1, .09), 0)], n=4, rect=LB, up=(0, -1, 0))
    tube(f, [((sg * .07, -.04, .06), .05), ((sg * .1, -.14, .055), .05), ((sg * .11, -.21, .06), .052, .058)], n=5, rect=LB)
mz = P.part('muzzle', Sheet(grad=.3, noise=.1).line(.5, .1, .5, .5, -.3, 1), '#ecd8b0', island=(20, 16))
tube(mz, [((0, -.085, .355), .058, .045), ((0, -.125, .35), .045, .036), ((0, -.142, .35), 0)], n=6)
for sg in (-1, 1): disc(mz, (sg * .11, -.214, .06), .04, (0, -1, 0), n=5, ry=.046)
dk = P.part('nose', Sheet(grad=.4, noise=.04).ell(.25, .55, .5, .85, .4), '#1c1410', island=(8, 8), edge=0)
disc(dk, (0, -.143, .365), .02, (0, -1, .3), n=3, phase=0)
for sg in (-1, 1): disc(dk, (sg * .048, -.107, .405), .014, (sg * .35, -1, .2), n=5)
sc = P.part('scarf', Sheet(grad=.2, noise=.08).grid(0, 0, 1, 1, 6, 1, -.25, .5, 1), '#d83030', island=(30, 12))
lathe(sc, [(.265, .1, .092), (.3, .105, .097)], n=8, rect=(0, .4, 1, 1)); quad(sc, [(.03, -.1, .14), (.085, -.105, .15), (.075, -.098, .28), (.03, -.095, .28)], (0, 0, .4, .4))
P.finish(describe='plush teddy bear sitting up, pear-shaped body, big head with two round ears, pale muzzle with a dark nose, bead eyes, stubby arms, legs stuck straight out with pale foot pads, scarf with one hanging end',
         tags=['plush', 'teddy bear', 'soft toy', 'bear', 'toy', 'cute', 'bedroom', 'surface'], solid=None, made_for='streamer room template', offcentre=True)

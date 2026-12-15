# Sofa (the sitters face -Y): a three-seat couch on short tapered wooden legs, a low base, three plump seat cushions
# and three back cushions leaning back, a tall back frame, two rolled arms with round scrolled fronts.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('sofa', 'prop', tex=(128, 64), budget=(150, 250))
W, D, ARM = 1.0, .44, .16
f = P.part('fabric', Sheet(grad=.25, noise=.1), '#4a6a8a', island=(80, 50))
pbox(f, (-W + ARM, -D + .04, .1), (W - ARM, D, .34), skip='t')                                        # base under the cushions
tube(f, [((0, D - .09, .34), W - ARM, .09), ((0, D - .05, .82), W - ARM, .06)], n=4, phase=.5, sq=.4, cap1=FULL)   # back frame
for sg in (-1, 1):   # rolled arms: a box with a rolled top, the round scroll at the front
    x0, x1 = sg * W, sg * (W - ARM); xm = (x0 + x1) / 2
    rings = [[Vector((xm + (x1 - xm) * s_, y, z)) for s_, z in ((-1, .1), (-1.05, .5), (-.6, .6), (.6, .6), (1.05, .5), (1, .1))] for y in (-D, D)]
    skin(f, rings, (0, 0, 1, .7), cap0=(0, .7, .5, 1), cap1=(.5, .7, 1, 1))
cu = P.part('cushion', Sheet(grad=.3, noise=.08, round_=.25).outline(.03, .03, .97, .97, -.18, 1), '#5a7a9a', island=(60, 40))
cw = (W - ARM) * 2 / 3
for i in range(3):
    cx = -W + ARM + cw * (i + .5)
    sr = lambda z, k=1.0: hring((cx, -.04, z), cw / 2 * .97 * k, (D - .02) * .9 * k, 8, .5, .3)
    skin(cu, [sr(.34, 1.0), sr(.47, .97)], (0, 0, 1, .5), cap1=(0, .5, 1, 1))
    # back cushion: leaning back against the frame
    b0, b1 = Vector((cx, D - .22, .48)), Vector((cx, D - .14, .86))
    tube(cu, [(b0, cw / 2 * .95, .07), ((b0 + b1) / 2 + Vector((0, -.02, 0)), cw / 2 * .98, .09), (b1, cw / 2 * .9, .06)], n=4, phase=.5, sq=.35, rect=(0, 0, 1, .5), cap1=(0, .5, .3, .7))
lg = P.part('legs', 'bark', '#3a2618', island=(10, 10), round_=.3)
for sx in (-1, 1):
    for sy in (-1, 1): lathe(lg, [(0, .025, .025, (sx * (W - .08), sy * (D - .08))), (.1, .035, .035, (sx * (W - .08), sy * (D - .08)))], n=4)
P.finish(describe='three-seat sofa on short tapered wooden legs, low base, three plump seat cushions and three back cushions leaning back, tall back frame, two rolled arms',
         tags=['sofa', 'couch', 'settee', 'seat', 'living room', 'lounge', 'furniture', 'streamer', 'floor'], solid=[2.0, .5, .9], made_for='streamer room template')

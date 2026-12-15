# Scarecrow: a pole with a crossbar, a patched shirt stretched along the arms with straw tufts at the cuffs and the
# waist, a stuffed sack head with a painted stitched face, a floppy wide-brimmed straw hat, two limp trouser legs.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('scarecrow', 'prop', tex=(64, 64), budget=(90, 170))
po = P.part('pole', 'bark', '#6a4a30', island=(14, 50), round_=.3)
tube(po, [((0, .05, 0), .05), ((0, .05, 1.75), .045)], n=4)
sh = P.part('shirt', Sheet(grad=.3, noise=.15).rect(.15, .3, .3, .55, -.15).outline(.15, .3, .3, .55, -.3, 1).line(.5, 0, .5, .8, -.2, 1), '#5a7aa8', island=(50, 40))
tube(sh, [((0, 0, .75), .17, .12), ((0, 0, 1.15), .2, .13), ((0, 0, 1.42), .14, .1)], n=5, cap1=FULL)
for sg in (-1, 1): tube(sh, [((sg * .12, 0, 1.35), .08), ((sg * .45, 0, 1.36), .075), ((sg * .7, 0, 1.33), .085)], n=4, up=(0, -1, 0))
tr = P.part('trousers', Sheet(grad=.3, noise=.15).rect(.6, .5, .8, .7, -.15), '#6a5a40', island=(30, 30))
for sg in (-1, 1): tube(tr, [((sg * .08, -.02, .78), .08), ((sg * .11, -.03, .18), .065)], n=4)
st = P.part('straw', 'blade', '#d8b860', island=(20, 20), edge=0)
for sg in (-1, 1):
    for k in range(3): a = (k - 1) * .5; blade(st, (sg * .7, 0, 1.33), (sg * .86, math.sin(a) * .12, 1.27 + math.cos(a) * .05 - .06), .07, facing=(0, -1, 0))
for k in range(4): x = (k - 1.5) * .09; blade(st, (x, -.02, .76), (x * 1.6, -.06, .6), .07, facing=(0, -1, 0))
for sg in (-1, 1): blade(st, (sg * .11, -.03, .2), (sg * .14, -.05, .05), .07, facing=(0, -1, 0))
hd = P.part('head', Sheet(grad=.3, noise=.18, round_=.2).rect(.33, .5, .43, .62, -.55).rect(.57, .5, .67, .62, -.55).line(.35, .32, .65, .32, -.45, 1.4)
            .line(.4, .28, .4, .36, -.4, 1).line(.5, .28, .5, .36, -.4, 1).line(.6, .28, .6, .36, -.4, 1), '#c8b090', island=(36, 30))
ball(hd, (0, 0, 1.62), .16, .15, .19, n=6, rows=3, phase=.5)
h = P.part('hat', 'thatch', '#c8a050', island=(36, 26), rows=3)
lathe(h, [(1.68, .36, .34, (0, .02)), (1.73, .2, .19), (1.92, .14, .13), (1.95, 0)], n=6, cap0=FULL)
P.finish(describe='scarecrow on a pole with a crossbar, patched shirt stretched along the arms with straw tufts at the cuffs and waist, stuffed sack head with a stitched face, floppy wide-brimmed straw hat, two limp trouser legs',
         tags=['scarecrow', 'farm', 'field', 'crops', 'cosy', 'harvest', 'halloween', 'countryside'], solid=[.4, 1.95, .4],
         made_for='farm fields among the crop rows')

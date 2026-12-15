# Waste bin: a round office bin tapering in towards the foot, a rolled rim at the top, a band of slots round its
# upper wall, the dark inside showing, crumpled paper balls heaped up out of the top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('trash_bin', 'prop', tex=(64, 64), budget=(90, 170))
N = 10
p = P.part('plastic', Sheet(grad=.3, noise=.06).grid(0, .68, 1, .86, N, 1, -.3, .45, .7).rect(0, .9, 1, 1, .15), '#5a6470', island=(50, 30))
lathe(p, [(0, .13), (.36, .17), (.38, .185), (.4, .172)], n=N, cap0=(.4, .02, .6, .1))
ins = P.part('inside', Sheet(grad=-.6, noise=.06), '#2a2e34', island=(30, 16))
lathe(ins, [(.4, .17), (.25, .15)], n=N, cap1=FULL)
pa = P.part('paper', 'facets', '#e8e6e0', island=(24, 24), cells=4, contrast=.25)
rnd = random.Random(3)
for c, r in (((-.05, .03, .38), .085), ((.06, -.04, .39), .08), ((.02, .07, .43), .07)):
    ball(pa, c, r, n=5, rows=3, mul=lambda j: [1 + rnd.uniform(-.22, .22) for _ in range(5)], phase=rnd.uniform(0, 1))
P.finish(describe='round office waste bin tapering towards the foot, rolled rim, band of slots round the upper wall, crumpled paper balls heaped out of the top',
         tags=['trash bin', 'waste bin', 'bin', 'rubbish', 'garbage', 'waste basket', 'office', 'bedroom', 'floor'], solid=None, made_for='streamer room template')

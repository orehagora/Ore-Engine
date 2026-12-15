# Tiki torch: a bamboo pole with node rings, a woven cup at the top holding a glowing flame, stuck in the sand.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('tiki_torch', 'prop', tex=(64, 64), budget=(60, 170))
b = P.part('bamboo', Sheet(grad=.3, noise=.08, round_=.3).grid(0, 0, 1, 1, 1, 6, -.25, 1, .06), '#c8a860', island=(14, 50))
tube(b, [((0, 0, 0), .035), ((0, 0, 1.6), .035)], n=5)
c = P.part('cup', 'rope', '#8a6a40', island=(20, 16))
lathe(c, [(1.55, .05), (1.75, .1), (1.82, .09)], n=6, cap0=FULL)
f = P.part('glow_flame', 'flame', '#ff9020', island=(16, 24), edge=0)
T = [(-.07, 0), (.07, 0), (.09, .12), (.03, .26), (0, .36), (-.04, .2), (-.09, .1)]
for k in range(3):
    a = math.pi * k / 3; d = Vector((math.cos(a), math.sin(a), 0))
    f.face([d * x + Vector((0, 0, 1.78 + z)) for x, z in T], [(.5 + x * 5, z / .36) for x, z in T])
P.finish(describe='tiki torch, bamboo pole with node rings, woven cup at the top holding a glowing flame',
         tags=['tiki torch', 'torch', 'beach', 'jungle', 'island', 'tropical', 'light', 'party'], solid=[.2, 2.15, .2], made_for='jungle, island and beach levels: a light source')

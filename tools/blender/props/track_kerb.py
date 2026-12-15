# Track kerb: 4 m of low sloped rumble strip in four 1 m blocks that alternate two parts (the classic two-colour
# kerb), with a ribbed top. The road is on the -Y side (low edge), the high edge is +Y. Tiles along X.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('track_kerb', tex=(64, 32), budget=(20, 170))
T = lambda: Sheet(grad=.3, noise=.12).grid(0, .25, 1, 1, 1, 5, -.16, 1, .3).rect(0, 0, 1, .22, -.18)
a = P.part('kerb_a', T(), '#d82020', island=(30, 30)); b = P.part('kerb_b', T(), '#f0f0f0', island=(30, 30))
pr = [(-.5, 0), (-.5, .02), (.3, .12), (.5, .1), (.5, 0)]                                                   # (y, z) across the kerb
for i in range(4):
    p = a if i % 2 == 0 else b; x0, x1 = -2 + i, -1 + i
    skin(p, [[(x0, y, z) for y, z in pr], [(x1, y, z) for y, z in pr]], closed=False, vs=[0, 1], us=[0, .05, .8, .95, 1])
for x, p in ((-2, a), (2, b)): proj(p, [(x, y, z) for y, z in pr], (0, 0, 1, .2), (-.5, 0, .5, .12), (1, 2))
P.finish(describe='track kerb strip, low sloped ribbed rumble strip in four blocks of two alternating colours',
         tags=['kerb', 'curb', 'rumble strip', 'track', 'racing', 'circuit', 'corner', 'road edge', 'tiling'], solid=None,
         made_for='racing circuits: corner edges (drive over it)', kind='level_piece', tile=4)

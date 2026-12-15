# Campfire: a ring of six uneven stones, a bed of ash, four split logs leaning together in a cone, and a flame of
# three crossed tongues with a smaller hot core (glow part).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('campfire', 'level_piece', tex=(64, 64), budget=(90, 170))
s = P.part('stone', 'ramp', '#8a8880', island=(50, 26), edge=0); rnd = random.Random(6)
for k in range(6):
    a = 2 * math.pi * (k + rnd.uniform(-.15, .15)) / 6; c = (math.sin(a) * .5, math.cos(a) * .5); r = rnd.uniform(.11, .15); h = rnd.uniform(.13, .2)
    lskin(s, [jring((c[0], c[1], 0), r, r * .8, 5, rnd, .12), jring((c[0], c[1], h * .65), r * .85, r * .7, 5, rnd, .12), [Vector((c[0], c[1], h))]], (c[0], c[1], 0))
ash = P.part('ash', 'dirt', '#3a3430', island=(20, 20)); disc(ash, (0, 0, .01), .4, (0, 0, 1), n=7)
w = P.part('wood', 'bark', '#5a4028', island=(24, 40), round_=.3); EN = (0, .85, 1, 1)
P.area('wood', EN, 'endgrain')
for k in range(4):
    a = 2 * math.pi * (k + .3) / 4; d = Vector((math.sin(a), math.cos(a), 0))
    tube(w, [(d * .4 + Vector((0, 0, .05)), .06), (-d * .06 + Vector((0, 0, .42)), .05)], n=4, rect=(0, 0, 1, .85), cap0=EN, cap1=EN)
f = P.part('glow_flame', 'flame', '#ff8a20', island=(30, 40), edge=0)
T = [(-.16, 0), (.16, 0), (.2, .2), (.1, .42), (.03, .7), (-.08, .4), (-.21, .22)]
for k, (sc, z0) in enumerate(((1, .12), (1, .12), (1, .12), (.55, .1), (.55, .1))):
    a = math.pi * (k / 3 if k < 3 else (k - 3) / 2 + .25); d = Vector((math.cos(a), math.sin(a), 0)); m = -1 if k % 2 else 1
    f.face([d * (x * sc * m) + Vector((0, 0, z0 + z * sc)) for x, z in T], [(.5 + x * 2.3, z / .7) for x, z in T])
P.finish(describe='campfire, ring of six uneven stones round a bed of ash, four split logs leaning together in a cone, flame of three crossed tongues with a smaller core',
         tags=['campfire', 'fire', 'bonfire', 'camp', 'light', 'warmth', 'rest point', 'save point'], solid=[1.2, .3, 1.2], made_for='camp sites: a rest or save point, night light')

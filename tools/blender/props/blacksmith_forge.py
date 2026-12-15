# Blacksmith forge: an open-sided smithy shed of four posts under a lean-to plank roof, a waist-high brick hearth with a
# glowing coal bed and a tapering brick hood and chimney rising through the roof, a water quench barrel beside it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('blacksmith_forge', 'level_piece', tex=(128, 64), budget=(120, 320))
HX, HY = 2.0, 1.6
po = P.part('post', 'bark', '#6a4a30', island=(30, 40), round_=.3)
for sx in (-1, 1):
    for sy in (-1, 1): beam(po, (sx * HX, sy * HY, 0), (sx * HX, sy * HY, 2.6 if sy < 0 else 3.2), .16, .16)
r = P.part('roof', 'planks', '#5a4a3a', island=(60, 50), n=8, nails=False)
quad(r, [(-HX - .3, -HY - .4, 2.55), (HX + .3, -HY - .4, 2.55), (HX + .3, HY + .3, 3.3), (-HX - .3, HY + .3, 3.3)])
quad(r, [(HX + .3, -HY - .4, 2.55), (-HX - .3, -HY - .4, 2.55), (-HX - .3, HY + .3, 3.3), (HX + .3, HY + .3, 3.3)])
b = P.part('brick', 'blocks', '#8a5a48', island=(60, 50), rows=6, cols=4)
pbox(b, (-.4, .2, 0), (1.2, 1.4, .9), skip='t')
lathe(b, [(.9, .8, .6, (.4, .8)), (1.6, .35, .3, (.4, .9)), (4.0, .3, .26, (.4, .9))], n=4, sq=.01, phase=.5, cap1=FULL)
g = P.part('glow_coals', Sheet(grad=0, noise=.2).grid(0, 0, 1, 1, 5, 4, .25, .6, .6), '#ff6a20', island=(24, 20), edge=0)
quad(g, [(-.3, .3, .92), (1.1, .3, .92), (1.1, 1.3, .92), (-.3, 1.3, .92)])
w = P.part('barrel', 'planks', '#7a5a3a', island=(30, 24), n=6, nails=False)
lathe(w, [(0, .3), (.35, .34), (.7, .3)], n=8, c=(-1.2, .9))
wa = P.part('water', 'water', '#4a7a9a', island=(14, 14), edge=0)
disc(wa, (-1.2, .9, .62), .29, (0, 0, 1), n=8)
P.finish(describe='blacksmith forge, open-sided smithy shed of four posts under a lean-to plank roof, brick hearth with a glowing coal bed, tapering brick hood and chimney through the roof, water quench barrel beside it',
         tags=['forge', 'blacksmith', 'smithy', 'hearth', 'chimney', 'town', 'village', 'rpg', 'crafting', 'medieval'], solid=[4.6, 4.0, 3.9],
         made_for='RPG towns: the blacksmith; pair with the anvil prop')

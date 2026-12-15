# Round cottage: a small round house with a low rubble-stone wall, a tall conical thatched roof with a deep overhang
# and a bound peak, a plank door in a porch notch, two small square windows.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cottage_round', 'level_piece', tex=(128, 64), budget=(120, 300))
R, ZW, ZR = 2.4, 2.0, 5.4
w = P.part('wall', 'blocks', '#b0a898', island=(100, 30), rows=4, cols=12,
           ops=Sheet().rect(.21, .35, .27, .7, -.6).rect(.71, .35, .77, .7, -.6).ops)
lathe(w, [(0, R + .05), (ZW, R)], n=12, phase=0)
t = P.part('thatch', 'thatch', '#b89850', island=(110, 50), rows=6)
lathe(t, [(ZW - .2, R + .65), (ZW + .15, R + .5), (ZR - .8, .5), (ZR - .5, .3), (ZR, 0)], n=12, phase=0)
d = P.part('door', 'door', '#6a4a30', island=(24, 30), n=3)
quad(d, [(-.45, -R - .03, 0), (.45, -R - .03, 0), (.45, -R - .03, 1.8), (-.45, -R - .03, 1.8)])
f = P.part('frame', 'bark', '#5a3a28', island=(20, 20), round_=.2)
for x in (-.55, .55): beam(f, (x, -R - .05, 0), (x, -R - .05, 1.9), .12, .1)
beam(f, (-.65, -R - .05, 1.9), (.65, -R - .05, 1.9), .14, .12)
b = P.part('binding', 'rope', '#8a6a40', island=(16, 8))
lathe(b, [(ZR - .85, .55), (ZR - .65, .4)], n=8)
P.finish(describe='round cottage, small round house with a low rubble-stone wall, tall conical thatched roof with a deep overhang and bound peak, plank door in a timber frame, small square windows',
         tags=['cottage', 'hut', 'house', 'roundhouse', 'thatch', 'village', 'town', 'rpg', 'cosy', 'medieval'], solid=[5.0, 5.4, 5.0],
         made_for='RPG villages and cosy farm levels')

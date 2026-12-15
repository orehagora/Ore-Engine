# Temple stair pyramid: a stepped stone pyramid of four tiers, a steep central stairway up the front with low side walls,
# a small shrine room with a dark doorway on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('temple_pyramid', 'level_piece', tex=(128, 64), budget=(100, 320))
s = P.part('stone', 'blocks', '#a89a7a', island=(100, 50), rows=3, cols=8)
for k in range(4):
    r = 5.0 - k * 1.1; z0 = k * 1.2
    pbox(s, (-r, -r, z0), (r, r, z0 + 1.2))
st = P.part('stairs', Sheet(grad=.2, noise=.1).grid(0, 0, 1, 1, 1, 16, .2, 1, .5), '#b8aa8a', island=(30, 60))
quad(st, [(-.9, -5.6, 0), (.9, -5.6, 0), (.9, -1.7, 4.8), (-.9, -1.7, 4.8)])
for x in (-1.1, 1.1): skin(st, [[Vector((x - .2, -5.6, 0)), Vector((x + .2, -5.6, 0))], [Vector((x - .2, -1.7, 5.0)), Vector((x + .2, -1.7, 5.0))]], closed=False)
sh = P.part('shrine', 'blocks', '#9a8a6a', island=(40, 30), rows=3, cols=3, ops=Sheet().rect(.13, 0, .37, .65, -.6).ops)
pbox(sh, (-1.2, -1.2, 4.8), (1.2, 1.2, 6.4))
lathe(sh, [(6.4, 1.4, 1.4), (6.7, 1.2, 1.2), (7.0, .6, .6)], n=4, phase=.5, sq=.01, cap1=FULL)
P.finish(describe='temple stair pyramid, stepped stone pyramid of four tiers with a steep central stairway and side walls, small shrine room with a dark doorway on top',
         tags=['pyramid', 'temple', 'ziggurat', 'jungle', 'ruins', 'ancient', 'stairs', 'landmark', 'aztec-like'], solid=None, made_for='jungle temple levels: the goal at the top')

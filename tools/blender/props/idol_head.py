# Stone idol head: a huge abstract carved stone head, block-shaped with a heavy brow ridge, deep square eye sockets, a
# long flat nose and a wide slot mouth, sunk to the chin in a mound with moss on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('idol_head', 'level_piece', tex=(64, 64), budget=(90, 220))
s = P.part('stone', 'ramp', '#8a8478', island=(50, 26), edge=0)
C = (0, 0, 1.5)
lskin(s, [hring((0, 0, 0), 1.0, .85, 4, sq=.2), hring((0, 0, 2.2), 1.05, .9, 4, sq=.2), hring((0, .05, 2.8), .85, .75, 4, sq=.3)], C, 5, cap1=True)
for pts in ([(-.85, -.85, 2.0), (.85, -.85, 2.0), (.85, -1.15, 2.05), (-.85, -1.15, 2.05)], [(-.85, -.85, 2.2), (.85, -.85, 2.2), (.85, -1.15, 2.05), (-.85, -1.15, 2.05)]): lit(s, pts, C, 5)
lskin(s, [[Vector((-.15, -.86, 1.9)), Vector((.15, -.86, 1.9)), Vector((.18, -1.15, .95)), Vector((-.18, -1.15, .95))]], C, 5) if False else None
for pts in ([(-.12, -.86, 1.95), (-.2, -1.2, 1.0), (.2, -1.2, 1.0), (.12, -.86, 1.95)], [(-.2, -1.2, 1.0), (-.2, -.86, .95), (.2, -.86, .95), (.2, -1.2, 1.0)]): lit(s, pts, C, 5)
d = P.part('carving', Sheet(grad=-.3, noise=.08), '#2a2622', island=(16, 16), edge=0)
for x in (-.5, .5): quad(d, [(x - .25, -.86, 1.45), (x + .25, -.86, 1.45), (x + .25, -.86, 1.85), (x - .25, -.86, 1.85)])
quad(d, [(-.55, -.86, .55), (.55, -.86, .55), (.55, -.86, .72), (-.55, -.86, .72)])
mo = P.part('moss', 'leaf', '#4a7a30', island=(20, 16))
flat(mo, hring((0, .05, 2.81), .7, .6, 6))
P.finish(describe='stone idol head, huge abstract block-shaped carved head with a heavy brow, deep square eye sockets, long flat nose and slot mouth, moss on top',
         tags=['idol', 'stone head', 'statue', 'jungle', 'temple', 'ruins', 'ancient', 'tribal', 'landmark'], solid=[2.1, 2.8, 2.3], made_for='jungle temples and island ruins')

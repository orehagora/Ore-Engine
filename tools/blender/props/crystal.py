# Crystal: a cluster of five pointed prisms leaning apart (glow part) growing from a small lump of rock.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('crystal', tex=(64, 32), budget=(30, 170))
c = P.part('glow_crystal', 'crystal', '#6a8cff', island=(60, 50))
def shard(base, tip, r, n):  # a prism that widens a little, then closes to a point
    b, t = Vector(base), Vector(tip); m = b + (t - b) * .72
    c.tube([(tuple(b), r * .75, r * .75), (tuple(m), r, r), (tuple(t), 0, 0)], n=n, caps=(False, False))
shard((0, 0, .05), (.05, .02, 1.25), .17, 6)
shard((.16, -.08, .05), (.55, -.2, .82), .12, 5); shard((-.16, -.05, .05), (-.5, -.12, .7), .11, 5)
shard((-.05, .15, .05), (-.22, .42, .9), .12, 5); shard((.1, .14, .05), (.38, .4, .55), .09, 5)
r = P.part('rock', 'rock', '#5a5660', island=(40, 24))
lathe(r, [(0, .46, .4), (.1, .42, .36), (.17, .24, .2)], n=6, mul=[1.1, .88, 1.05, .9, 1.12, .92], cap1=sub(FULL, .3, .7, .7, 1))
P.finish(describe='cluster of five pointed crystal prisms leaning apart, growing from a small rock', tags=['crystal', 'gem', 'shard', 'magic', 'mana', 'cave', 'glow', 'pickup', 'mineral'],
         solid=[.7, 1.0, .6], made_for='cave, magic and mine levels')

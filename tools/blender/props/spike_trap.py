# Spike trap: a square stone floor plate with a bevelled edge and nine iron spikes (their own part, so the game can
# push them down into the plate and up again).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('spike_trap', tex=(64, 32), budget=(30, 170))
s = P.part('stone', 'blocks', '#6f6c66', island=(50, 50), rows=3, cols=3)
lathe(s, [(0, .72), (.07, .72), (.1, .66)], n=4, rect=(0, 0, 1, .15), cap1=(0, .15, 1, 1))
k = P.part('spikes', 'metal', '#9aa0a8', island=(30, 50), streak=.35)
for i in range(3):
    for j in range(3):
        x, y = (i - 1) * .32, (j - 1) * .32; h = .5 if (i + j) % 2 == 0 else .42
        skin(k, [hring((x, y, .09), .085, n=4), [(x, y, .09 + h)]])
P.finish(describe='floor spike trap, square stone plate with a grid of nine sharp iron spikes pointing up', tags=['spikes', 'trap', 'hazard', 'floor', 'damage', 'dungeon', 'platformer', 'danger'],
         solid=None, made_for='dungeon and platformer hazards')

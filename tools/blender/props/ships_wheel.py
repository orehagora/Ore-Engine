# Ship's wheel on a stand: a spoked wooden helm wheel with handle pegs round the rim, on a turned pedestal with a
# square foot (the wheel is its own part, spin it about Y).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('ships_wheel', 'prop', tex=(64, 64), budget=(90, 170))
st = P.part('stand', 'planks', '#7a5030', island=(30, 30), n=3, nails=False)
pbox(st, (-.25, -.2, 0), (.25, .2, .1)); lathe(st, [(.1, .1), (.2, .14), (.3, .08), (.85, .08), (.95, .12), (1.0, .1)], n=6)
C = Vector((0, -.15, 1.0))
w = P.part('wheel', 'wheel', '#9a6a3a', pivot=tuple(C), island=(40, 40), spokes=8)
rg = [C + Vector((math.cos(a) * .45, 0, math.sin(a) * .45)) for a in (2 * math.pi * k / 8 for k in range(8))]
tube(w, [(q, .03) for q in rg + rg[:1]], n=3)
for k in range(8):
    a = 2 * math.pi * k / 8; d = Vector((math.cos(a), 0, math.sin(a)))
    tube(w, [(C + d * .05, .018), (C + d * .62, .02), (C + d * .7, 0)], n=3)
ball(w, C + Vector((0, -.04, 0)), .08, n=6, rows=2)
P.finish(describe='ship wheel on a stand, spoked wooden helm wheel with handle pegs round the rim on a turned pedestal with a square foot',
         tags=['ship wheel', 'helm', 'pirate', 'ship', 'sailing', 'boat', 'nautical', 'deck'], solid=[.5, 1.7, .5], made_for='pirate ship decks; spin the wheel part about Y')

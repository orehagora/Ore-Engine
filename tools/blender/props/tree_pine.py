# Pine tree: thin trunk, four stacked cone skirts with jagged lower edges, pointed top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('tree_pine', tex=(128, 64), budget=(100, 350))
t = P.part('trunk', 'bark', '#4f3422', island=(30, 50))
lathe(t, [(0, .26), (.2, .15), (1.3, .11)], n=5, mul=lambda j: [1.2, .85, 1.15, .8, 1.2] if j == 0 else None)
l = P.part('leaf', 'thatch', '#1f5a33', island=(110, 60), rows=3)
UNDER = P.area('leaf', (0, 0, 1, .14), 'dirt', tone=.6)
SK = (0, .14, 1, 1); N = 8
jag = lambda k: [1.0 if i % 2 == 0 else .74 for i in range(N)]
for i, (z0, r0, z1, r1) in enumerate([(.95, 1.25, 2.1, .42), (1.85, 1.02, 2.95, .34), (2.75, .78, 3.75, .24)]):
    rings = [hring((0, 0, z0 + (.12 if k % 2 else 0)), r0, n=N, phase=.5 + i * .5, mul=jag(i)) for k in (0,)]
    rg = hring((0, 0, z0), r0, n=N, phase=.5 + i * .5, mul=jag(i))
    for k, q in enumerate(rg): q.z += .16 if k % 2 else 0          # the short corners sit higher: a jagged hem
    skin(l, [rg, hring((0, 0, z1), r1, n=N, phase=.5 + i * .5)], SK, cap0=UNDER)
rg = hring((0, 0, 3.55), .56, n=N, phase=1.0, mul=jag(0))
skin(l, [rg, [(0, 0, 4.75)]], SK, cap0=UNDER)
P.finish(describe='tall pine fir tree, thin trunk, four stacked cone tiers with jagged edges, pointed tip, conifer christmas tree shape', tags=['tree', 'pine', 'fir', 'conifer', 'forest', 'outdoor', 'nature', 'snow'],
         solid=[.5, 2.0, .5], made_for='forest and mountain levels')

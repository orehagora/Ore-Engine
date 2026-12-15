# Igloo: a dome of stacked snow blocks with a low arched entrance tunnel at the front and a dark doorway.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('igloo', 'level_piece', tex=(64, 64), budget=(100, 260))
s = P.part('snow', 'blocks', '#e8eef4', island=(60, 50), rows=5, cols=8, mortar=.85)
ball(s, (0, 0, 0), 1.6, rz=1.5, n=12, rows=4, a0=0, phase=0)
t = P.part('tunnel', 'blocks', '#e0e8f0', island=(30, 20), rows=2, cols=3, mortar=.85)
arch = [(math.cos(a) * .6, .02 + math.sin(a) * .75) for a in (math.pi * k / 6 for k in range(7))]
skin(t, [[Vector((x, -1.25, z)) for x, z in arch], [Vector((x, -2.1, z)) for x, z in arch]], closed=False)
d = P.part('doorway', Sheet(grad=-.4, noise=.05), '#2a3440', island=(14, 14), edge=0)
d.face([Vector((x * .82, -2.08, z * .85)) for x, z in arch][::-1], [(.5 + x, z) for x, z in arch][::-1])
P.finish(describe='igloo, dome of stacked snow blocks with a low arched entrance tunnel and a dark doorway', tags=['igloo', 'snow', 'ice', 'winter', 'arctic', 'shelter', 'house'],
         solid=[3.2, 1.5, 3.2], made_for='snow and arctic levels')

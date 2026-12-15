# Anchor: a classic ship's anchor standing on its crown, a long shank with a ring at the top, a crossbar stock, two
# curved arms ending in pointed flukes.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('anchor', 'prop', tex=(64, 64), budget=(60, 170))
m = P.part('iron', 'metal', '#3a3c40', island=(40, 40), streak=.3)
tube(m, [((0, 0, .1), .06), ((0, 0, 1.6), .05)], n=6)
arc = [(math.sin(a) * .55, .55 - math.cos(a) * .45) for a in (math.radians(t) for t in (-80, -50, -20, 0, 20, 50, 80))]
tube(m, [((x, 0, z), .055) for x, z in arc], n=5, up=(0, 1, 0))
fl = P.part('flukes', 'metal', '#4a4c50', island=(20, 20), streak=.2)
for sg in (-1, 1):
    x, z = arc[0 if sg < 0 else -1]; t = Vector((sg * .1, 0, .2))
    for y in (-.02, .02): fl.face([Vector((x, y, z - .05)), Vector((x + sg * .2, y, z + .02)), Vector((x + sg * .02, y, z + .35))][::(1 if sg * (1 if y < 0 else -1) > 0 else -1)], [(0, 0), (1, 0), (.5, 1)][::(1 if sg * (1 if y < 0 else -1) > 0 else -1)])
w = P.part('stock', 'bark', '#6a4a30', island=(20, 14), round_=.2)
beam(w, (0, -.45, 1.4), (0, .45, 1.4), .09, .09)
rg = [Vector((0, .18 * math.sin(a), 1.75 + .15 * math.cos(a))) for a in (2 * math.pi * k / 8 for k in range(8))]
tube(m, [(q, .025) for q in rg + rg[:1]], n=3)
P.finish(describe='ship anchor standing on its crown, long shank with a ring at the top, wooden crossbar stock, two curved arms ending in pointed flukes',
         tags=['anchor', 'pirate', 'ship', 'nautical', 'harbour', 'dock', 'sea', 'sailing'], solid=[1.4, 1.95, .9], made_for='harbours, docks and pirate ships')

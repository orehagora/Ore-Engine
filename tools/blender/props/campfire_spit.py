# Cooking fire: three split logs leaning together in a tepee over a flame, two forked sticks driven in either side
# carrying a crossbar, a round cooking pot hanging from it on a hook over the fire.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('campfire_spit', 'prop', tex=(64, 64), budget=(90, 170))
w = P.part('wood', 'bark', '#5a4028', island=(30, 40), round_=.3); EN = (0, .85, 1, 1); P.area('wood', EN, 'endgrain')
for k in range(3):
    a = 2 * math.pi * k / 3 + .3; d = Vector((math.sin(a), math.cos(a), 0))
    tube(w, [(d * .38 + Vector((0, 0, .04)), .055), (-d * .04 + Vector((0, 0, .45)), .045)], n=4, rect=(0, 0, 1, .85), cap0=EN)
st = P.part('stick', 'bark', '#7a5a3a', island=(16, 40), round_=.2)
for sg in (-1, 1):
    tube(st, [((sg * .62, 0, 0), .03), ((sg * .62, 0, .95), .028)], n=4)
    for dx in (-.07, .07): tube(st, [((sg * .62, 0, .92), .02), ((sg * .62 + dx, 0, 1.08), .015)], n=3)
tube(st, [((-.75, 0, 1.0), .025), ((.75, 0, 1.0), .025)], n=4, up=(0, 1, 0))
po = P.part('pot', 'metal', '#3a3634', island=(30, 24), streak=.2)
lathe(po, [(.5, .1), (.53, .17), (.62, .2), (.72, .18), (.74, .19)], n=7, cap0=FULL)
tube(po, [((0, 0, .74), .01), ((0, 0, .98), .01)], n=3)
f = P.part('glow_flame', 'flame', '#ff8a20', island=(20, 30), edge=0)
T = [(-.14, 0), (.14, 0), (.17, .16), (.08, .34), (.02, .5), (-.07, .3), (-.18, .18)]
for k in range(3):
    a = math.pi * k / 3; d = Vector((math.cos(a), math.sin(a), 0))
    f.face([d * x + Vector((0, 0, .04 + z)) for x, z in T], [(.5 + x * 2.8, z / .5) for x, z in T])
P.finish(describe='cooking fire, three split logs leaning together in a tepee over a flame, two forked sticks either side carrying a crossbar with a round cooking pot hanging over the fire',
         tags=['campfire', 'cooking', 'fire', 'pot', 'camp', 'survival', 'wilderness', 'cauldron', 'rest point'], solid=[1.5, 1.1, .8],
         made_for='survival camps: the cooking station')

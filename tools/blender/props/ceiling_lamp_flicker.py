# Flickering ceiling lamp: a long industrial strip light, a metal trough housing hanging from two chains, one long
# glowing tube under a wire guard (flicker the glow part in the game). Bottom at 0; tags: ceiling.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('ceiling_lamp_flicker', 'prop', tex=(64, 64), budget=(40, 170))
h = P.part('housing', 'metal', '#8a8e86', island=(40, 20), streak=.2)
skin(h, [[Vector((-.65, y, z)) for y, z in ((-.12, .05), (-.08, .15), (.08, .15), (.12, .05))], [Vector((.65, y, z)) for y, z in ((-.12, .05), (-.08, .15), (.08, .15), (.12, .05))]], closed=False)
for x in (-.65, .65): flat(h, [(x, -.12, .05), (x, -.08, .15), (x, .08, .15), (x, .12, .05)])
g = P.part('glow_tube', Sheet(grad=.2, noise=.06).rect(0, 0, .08, 1, -.4).rect(.92, 0, 1, 1, -.4), '#e8fff0', island=(40, 8), edge=0)
tube(g, [((-.6, 0, .06), .03), ((.6, 0, .06), .03)], n=5, up=(0, 1, 0))
c = P.part('chain', 'metal', '#4a4a4e', island=(10, 20))
for x in (-.5, .5):
    for k in range(4):
        z = .15 + k * .12; d = Vector((.025, 0, 0)) if k % 2 else Vector((0, .025, 0))
        flat(c, [Vector((x, 0, z)) - d, Vector((x, 0, z)) + d, Vector((x, 0, z + .13)) + d, Vector((x, 0, z + .13)) - d])
P.finish(describe='flickering ceiling strip light, long metal trough housing hanging from two chains with one long glowing tube',
         tags=['lamp', 'ceiling light', 'strip light', 'fluorescent', 'horror', 'hospital', 'flicker', 'industrial', 'ceiling'], solid=None,
         made_for='horror corridors and hospitals: hang from the ceiling by the chain tops, flicker the glow_tube')

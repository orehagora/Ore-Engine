# Anvil on a stump: a classic anvil (flat face, waisted body, long tapering horn at one end, square heel at the other)
# sitting on a thick sawn tree stump with a hammer leaning against it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('anvil', 'prop', tex=(64, 64), budget=(90, 170))
s = P.part('stump', 'bark', '#6a4a30', island=(30, 30), round_=.3); EN = P.area('stump', (0, .8, 1, 1), 'endgrain')
lathe(s, [(0, .33), (.08, .28), (.5, .26)], n=8, rect=(0, 0, 1, .8), cap1=EN)
a = P.part('iron', 'metal', '#4a4c50', island=(50, 40), streak=.3)
Z = .5; y = lambda x: .1
prof = [(-.28, .1, .12), (-.2, .09, .18), (.0, .06, .2), (.2, .09, .18), (.28, .1, .12)]
# body as stations along X: (x, half width, height of the waist); the face on top is .1 wide
sts = [(-.3, .14, .12), (-.3, .14, .2), (-.18, .09, .24), (.18, .09, .24), (.28, .12, .14)]
rg = lambda x, w, wt, z0, z1: [Vector((x, -w, z0)), Vector((x, w, z0)), Vector((x, wt, z1)), Vector((x, -wt, z1))]
foot = rg(-.24, .16, .07, Z, Z + .1); foot2 = rg(.24, .16, .07, Z, Z + .1); waist = rg(0, .06, .06, Z + .1, Z + .1)
body = [rg(-.3, .16, .16, Z, Z + .06), rg(-.24, .07, .1, Z + .1, Z + .2), rg(.24, .07, .1, Z + .1, Z + .2), rg(.3, .16, .16, Z, Z + .06)]
skin(a, body, cap0=FULL, cap1=FULL)
top = [rg(-.34, .1, .1, Z + .2, Z + .3), rg(.3, .1, .1, Z + .2, Z + .3), rg(.38, .07, .07, Z + .22, Z + .3), [Vector((.62, 0, Z + .27))]]
skin(a, top, cap0=FULL)
h = P.part('hammer', 'bark', '#9a7048', island=(14, 30), round_=.2)
tube(h, [((-.2, -.3, 0), .02), ((-.18, -.3, .42), .02)], n=4)
beam(a, (-.18, -.36, .44), (-.18, -.22, .44), .06, .06)
P.finish(describe='anvil on a stump, flat-faced iron anvil with a waisted body, long tapering horn and square heel, on a thick sawn tree stump, hammer leaning against it',
         tags=['anvil', 'blacksmith', 'forge', 'smithy', 'crafting', 'sandbox', 'survival', 'medieval', 'workshop'], solid=[1.0, .8, .7],
         made_for='smithies, forges and crafting areas')

# Crafting bench: a thick plank top on four splayed round legs with stretchers and a lower shelf, a vice block at one
# end, a hammer and a saw lying on the top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('crafting_bench', 'prop', tex=(64, 64), budget=(90, 170))
HX, HY, Z = .8, .38, .85
w = P.part('top', 'planks', '#9a7048', island=(50, 30), n=3, dir='h', nails=True)
pbox(w, (-HX, -HY, Z - .1), (HX, HY, Z))
pbox(w, (-HX + .12, -HY + .08, .22), (HX - .12, HY - .08, .26), skip='')
l = P.part('leg', 'bark', '#6a4a30', island=(24, 40), round_=.3)
for sx in (-1, 1):
    for sy in (-1, 1): tube(l, [((sx * (HX - .02), sy * (HY + .02), 0), .055), ((sx * (HX - .14), sy * (HY - .08), Z - .1), .05)], n=5)
    beam(l, (sx * (HX - .08), -HY + .02, .45), (sx * (HX - .08), HY - .02, .45), .06, .06, caps=(False, False))
v = P.part('vice', 'planks', '#7a5638', island=(16, 16), n=2, nails=False)
pbox(v, (HX - .28, -HY - .1, Z - .2), (HX - .04, -HY, Z + .02))
m = P.part('tool_metal', 'metal', '#9a9ca0', island=(20, 16), streak=.2)
beam(m, (-.35, -.08, Z + .035), (-.35, .12, Z + .035), .05, .06)                                        # hammer head
sw = [(-.05, .05, Z + .005), (.45, -.05, Z + .005), (.45, .12, Z + .005), (-.05, .14, Z + .005)]; flat(m, sw); flat(m, sw[::-1])   # saw blade
hd = P.part('tool_handle', 'bark', '#c89a60', island=(12, 16), round_=.2)
tube(hd, [((-.35, .02, Z + .035), .02), ((-.1, -.18, Z + .03), .02)], n=4, cap1=FULL)
beam(hd, (-.17, .06, Z + .03), (-.04, .1, Z + .03), .06, .05)
P.finish(describe='crafting workbench, thick plank top on four splayed round legs with stretchers and a lower shelf, vice block at one end, hammer and saw lying on top',
         tags=['workbench', 'crafting', 'bench', 'table', 'survival', 'craft', 'workshop', 'tools', 'interact'], solid=True,
         made_for='survival camps and workshops: the crafting station')

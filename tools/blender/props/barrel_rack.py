# Barrel rack: a heavy timber cradle frame holding four barrels on their sides in two rows, the barrel ends with taps.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('barrel_rack', 'prop', tex=(64, 64), budget=(90, 220))
f = P.part('frame', 'bark', '#5a3a28', island=(30, 30), round_=.1)
for x in (-.55, .55):
    for y in (-.35, .35): beam(f, (x, y, 0), (x, y, 1.3), .08, .08, caps=(False, True))
    for z in (.1, .68): beam(f, (x, -.4, z), (x, .4, z), .1, .08, caps=(False, False))
b = P.part('barrel', 'planks', '#8a6040', island=(50, 40), n=8, nails=False)
e = P.part('ends', 'endgrain', '#a87850', island=(20, 20))
hp = P.part('hoops', 'metal', '#3a3634', island=(20, 10), streak=.2)
for z in (.4, .98):
    for x in (-.3, .3):
        rr = lambda y, r: yring(y, (x, z), r, n=6)
        A, B, C = rr(-.45, .24), rr(0, .28), rr(.45, .24)
        skin(b, [A, B, C]); flat(e, A); flat(e, C)
        tap = Vector((x, -.47, z - .12)); flat(hp, [tap + Vector((-.025, 0, 0)), tap + Vector((.025, 0, 0)), tap + Vector((.025, 0, -.08)), tap + Vector((-.025, 0, -.08))])   # flat tap plate
P.finish(describe='barrel rack, heavy timber cradle frame holding four barrels on their sides in two rows, taps on the barrel ends',
         tags=['barrel', 'rack', 'cellar', 'tavern', 'dungeon', 'storage', 'wine', 'ale', 'medieval'], solid=[1.3, 1.3, .9], made_for='cellars, taverns and dungeon storerooms')

# A moss patch for the "forest" room floor (replaces the rug): a low cushion of moss with a ragged outline, a raised
# middle, three grass tufts and two small mushrooms.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    import random
    rnd = random.Random(3); moss = R.part('moss', '#bcbcbc'); grass = R.part('grass', '#bcbcbc'); cap = R.part('cap', '#bcbcbc')
    n = 11; rx, ry = .44, .34
    outer = [(math.cos(2 * math.pi * k / n) * rx * rnd.uniform(.82, 1.12), math.sin(2 * math.pi * k / n) * ry * rnd.uniform(.82, 1.12), 0.004) for k in range(n)]
    mid = [(x * .72, y * .72, .03 + rnd.uniform(0, .012)) for x, y, _ in outer]
    inner = [(x * .35, y * .35, .05 + rnd.uniform(0, .01)) for x, y, _ in outer]
    moss.loft([outer, mid, inner, [(0, 0, .058)]], 'moss', caps=(False, False))
    for (x, y) in ((-.2, .05), (.16, -.1), (.26, .14)):   # grass tufts: three crossed blade cards
        for a in (0, 60, 120):
            d = (math.cos(math.radians(a)) * .05, math.sin(math.radians(a)) * .05)
            grass.poly([(x - d[0], y - d[1], .03), (x + d[0], y + d[1], .03), (x + d[0] * .3, y + d[1] * .3, .15), (x - d[0] * .4, y - d[1] * .4, .13)], 'tuft', uvs=[(0, 0), (1, 0), (.65, 1), (.3, .9)])
    for (x, y, h) in ((.05, .16, .07), (-.3, -.08, .055)):   # small mushrooms: stem and a domed cap
        cap.tube([((x, y, .03), .012, .012), ((x, y, h), .011, .011)], 'stem', n=4, caps=(False, False))
        cap.loft([jring((x, y, h - .006), .035, .035, 6, 1, .05), jring((x, y, h + .012), .026, .026, 6, 2, .05), [(x, y, h + .025)]], 'cap', caps=(True, False))


def paint(T):
    T.lit = 0.75
    for part, pans in T.parts.items():
        for name in pans:
            c = T.cv(part, name)
            if part == 'moss': c.rgb((70, 98, 36)).blotch((100, 132, 48), n=10, r=(.05, .12), seed=7).blotch((52, 76, 28), n=8, r=(.04, .1), seed=8).speckle([(46, 70, 26), (118, 150, 56)], .3, seed=9)
            elif part == 'grass': c.vgrad((130, 160, 56), (60, 90, 30))
            elif name == 'stem': c.rgb((214, 204, 180))
            else: c.rgb((186, 52, 40)).speckle([(236, 226, 210)], .12, seed=10)


run('forest_moss_patch', build, paint, tex=(64, 64), budget=(40, 200),
    describe='moss patch: a low cushion of moss with a ragged outline and a raised middle, three grass tufts and two small mushrooms',
    tags=['moss', 'rug', 'floor', 'patch', 'grass', 'mushroom', 'forest', 'treehouse'], mount='floor')

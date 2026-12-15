# Hanging ivy for the "forest" room (replaces the posters): four vine strands draped down the curved front of the big
# left trunk, each with lobed leaf cards on alternating sides. Drawn where it hangs in Ore room coordinates (the
# trunk centre is at x -1.95, z -2.25), placed by the printed PLACE point.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    import random
    rnd = random.Random(12); vine = R.part('vine', '#bcbcbc'); leaf = R.part('leaf', '#bcbcbc')
    def on_trunk(x, y, out=.035):   # a point on the trunk's front surface (radius tapers with height)
        r = .6 - .05 * (y - .9); dx = max(-r * .95, min(r * .95, x + 1.95)); return O(x, y, -2.25 + math.sqrt(r * r - dx * dx) + out)
    for s_, (x0, y0, y1, sway) in enumerate([(-2.12, 2.05, 1.05, .06), (-1.86, 2.1, 1.25, -.05), (-1.62, 2.0, .9, .07), (-1.42, 1.95, 1.35, -.04)]):
        n = 6; pts = [on_trunk(x0 + sway * math.sin(i * 1.7 + s_), y0 + (y1 - y0) * i / n) for i in range(n + 1)]
        vine.tube([(p, .012, .012) for p in pts], 'vine', n=3, caps=(False, False), grain='v')
        for i in range(1, n + 1):
            side = 1 if (i + s_) % 2 else -1; x = x0 + sway * math.sin(i * 1.7 + s_); y = y0 + (y1 - y0) * i / n
            sz = rnd.uniform(.11, .15); base = Vector(on_trunk(x, y, .045)); tip = Vector(on_trunk(x + side * sz * .8, y - sz * .55, .07))
            leafcard(leaf, base, tip, sz * .95, 'card', out=(0, -1, 0), bend=.015)
    placement(R)


def paint(T):
    T.lit = 0.75
    for part, pans in T.parts.items():
        for name in pans:
            c = T.cv(part, name)
            if part == 'vine': c.rgb((70, 76, 34)).speckle([(48, 54, 24)], .3, seed=2)
            else:
                c.vgrad((150, 182, 62), (70, 118, 36)).speckle([(56, 96, 30), (164, 192, 70)], .15, seed=3)
                c.vline(.5, .62, 0, 1); c.line(.5, .35, .12, .22, .7); c.line(.5, .35, .88, .22, .7); c.line(.5, .62, .25, .55, .74); c.line(.5, .62, .75, .55, .74)
                c.sub(0, 0, 1, .12).rgb((84, 110, 40))


run('forest_ivy', build, paint, tex=(64, 64), budget=(80, 260),
    describe='hanging ivy: four thin vine strands draped down a curved trunk face, lobed pointed leaves on alternating sides along each strand',
    tags=['ivy', 'vine', 'leaves', 'hanging', 'plant', 'forest', 'treehouse', 'wall'], mount='wall')

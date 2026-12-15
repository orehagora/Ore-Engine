# Bridge segment, two metres, tiles end to end along X: a deck of planks laid across on two heavy stringers, a post
# on each side in the middle with a cross brace, a handrail and a lower rail running the full length (open ends).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('bridge_segment', 'level_piece', tex=(64, 64), budget=(60, 200))
L, HW, Z0, Z1 = 1.0, .8, .22, .3
DS = Sheet((-L, -HW, L, HW), grad=0, noise=.12, streak=.2)
rnd = random.Random(2); n = 10
for i in range(n):   # planks across the deck, each its own tone, dark gaps between, nail heads at the stringers
    x0 = -L + 2 * L * i / n; DS.rect(x0, -HW, x0 + 2 * L / n, HW, rnd.uniform(-.1, .1))
    DS.line(x0, -HW, x0, HW, -.35, 1)
    for y in (-.55, .55): DS.rect(x0 + .07, y - .02, x0 + .11, y + .02, -.25)
d = P.part('deck', DS, '#8a6238', island=(60, 50))
proj(d, [(-L, -HW, Z1), (L, -HW, Z1), (L, HW, Z1), (-L, HW, Z1)], (0, 0, 1, .8), (-L, -HW, L, HW), (0, 1))
for y in (-HW, HW): proj(d, [(-L, y, Z0), (L, y, Z0), (L, y, Z1), (-L, y, Z1)], (0, .8, 1, 1), (-L, Z0, L, Z1), (0, 2))
proj(d, [(-L, -HW, Z0), (L, -HW, Z0), (L, HW, Z0), (-L, HW, Z0)], (0, 0, 1, .8), (-L, -HW, L, HW), (0, 1))
r = P.part('rail', Sheet(grad=.2, noise=.12, streak=.3), '#6a4a2a', island=(40, 30))
for y in (-.55, .55): pbox(r, (-L, y - .09, 0), (L, y + .09, Z0), skip='lr')        # stringers, open ends
for sg in (-1, 1):
    y = sg * (HW - .06)
    pbox(r, (-.07, y - .06, Z1), (.07, y + .06, 1.15))                                   # post
    beam(r, (-L, y, 1.08), (L, y, 1.08), .07, .08, caps=(False, False))                # handrail
    beam(r, (-L, y, .66), (L, y, .66), .05, .06, caps=(False, False))                  # lower rail
    beam(r, (-.07, y, .4), (-.75, y, 1.04), .06, .05, caps=(True, True)); beam(r, (.07, y, .4), (.75, y, 1.04), .06, .05, caps=(True, True))   # braces
P.finish(describe='wooden bridge segment, deck of planks laid across on two heavy stringers, a post on each side with two cross braces, handrail and lower rail, two metres, tiles end to end',
         tags=['bridge', 'wooden bridge', 'walkway', 'planks', 'river', 'crossing', 'modular', 'tiling', 'outdoor'], solid=[2, .3, 1.6], made_for='river and chasm crossings: tile along X', tile=2.0)

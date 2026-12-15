# Wild west saloon wall trophy: a horned cattle skull. A long narrow face tapering down to the nose, wide brow with two
# dark eye sockets, horns sweeping out sideways and curling up at the tips. Flat back against the wall; origin =
# footprint centre, bottom (nose tip) at 0: hang it by its bottom edge. Ore coordinates, front = +z.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_skull.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    bone = R.part('bone', '#d8c8a8'); horn = R.part('horn', '#c8b090')
    rows = [(0, .055, .03, .05), (.08, .07, .04, .058), (.2, .08, .045, .06), (.3, .13, .055, .06), (.38, .15, .055, .055), (.45, .1, .04, .04)]
    bone.tube([(O(0, y, z), hw, hd) for y, hw, hd, z in rows] + [(O(0, .47, .03), 0, 0)], 'skull', n=6, caps=(True, False))
    for s in (-1, 1):
        horn.tube([(O(s * .1, .4, .04), .045, .04), (O(s * .28, .43, .055), .034, .03), (O(s * .43, .5, .06), .022, .02), (O(s * .5, .63, .05), 0, 0)],
                  'horn', n=4, caps=(False, False))
    placement(R)


def paint(T):
    c = T('bone', 'skull'); c.grad(1.05, .9); f = c.fu
    for dx in (-.1, .1):   # eye sockets on the brow, a dark nose cleft at the tip
        c.rect(f + dx - .045, .2, f + dx + .045, .36, .32)
    c.rect(f - .03, .55, f + .03, .8, .78)
    for dx in (-.03, .03): c.rect(f + dx - .015, .86, f + dx + .015, .95, .45)
    c.hline(.16, .82, f - .15, f + .15)
    if T.has('bone', 'skull_c'): T('bone', 'skull_c').mul(.9)
    for n in T.parts['horn']:
        h = T('horn', n); np = T.np; h.a[...] *= np.linspace(.55, 1.12, h.h)[:, None] if h.h > 1 else 1  # pale root, dark tip
        h.hline(.3, .85); h.hline(.5, .85)


prop('wild_west_saloon_skull', build, paint, tex=(64, 64), budget=(60, 140),
     describe='horned cattle skull wall trophy: long narrow face tapering to the nose, wide brow with two eye sockets, horns sweeping out sideways and curling up at the tips',
     tags=['skull', 'cattle', 'longhorn', 'horns', 'trophy', 'western', 'saloon', 'wall'], mount='wall')

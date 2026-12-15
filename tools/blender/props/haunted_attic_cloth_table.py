# Haunted attic side table: a small square table under a lace cloth. The cloth lies on the top and hangs down each side
# to a ragged hem of points; four turned-square legs show below it.
#   blender -b --factory-startup --python tools\blender\props\haunted_attic_cloth_table.py
import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    cloth = R.part('cloth', '#a8a098'); wood = R.part('wood', '#3a2a24')
    H, h = .62, .3   # top height, half size of the top
    for sx in (-1, 1):
        for sz in (-1, 1):
            wood.box(O(sx * (h - .07) - .025, 0, sz * (h - .07) - .025), O(sx * (h - .07) + .025, H, sz * (h - .07) + .025), 'leg', faces='lfrb')
    # cloth: the top square, a drop ring just outside the edge, a hem ring of 16 points alternating long and short
    top = [O(-h, H + .02, h), O(h, H + .02, h), O(h, H + .02, -h), O(-h, H + .02, -h)]
    n = 16; ring_ = []; hem = []; rnd = random.Random(3)
    for k in range(n):
        side, f = divmod(k, 4); f = (f + .5) / 4
        x, z = [(-h + 2 * h * f, h), (h, h - 2 * h * f), (h - 2 * h * f, -h), (-h, -h + 2 * h * f)][side]
        ring_.append(O(x * 1.07, H, z * 1.07))
        hem.append(O(x * 1.12, (.2 if k % 2 else .3) + rnd.uniform(-.03, .03), z * 1.12))
    # top as a 16-ring too, so the loft lines up (points on the square edge)
    top16 = []
    for k in range(n):
        side, f = divmod(k, 4); f = (f + .5) / 4
        x, z = [(-h + 2 * h * f, h), (h, h - 2 * h * f), (h - 2 * h * f, -h), (-h, -h + 2 * h * f)][side]
        top16.append(O(x, H + .02, z))
    cloth.loft([hem, ring_, top16], 'drape', caps=(False, 'drape_top'))
    placement(R)


def paint(T):
    np = T.np
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'cloth':   # lace: a grid of small holes and a scalloped border
                c.mul(1.05)
                for i in range(1, 8):
                    for j in range(1, 6): c.dot(i / 8, j / 6, .9, .78)
                if name == 'drape':
                    c.hline(.15, .75); c.hline(.8, .8)
            else: c.grad(1.1, .85)


prop('haunted_attic_cloth_table', build, paint, tex=(64, 64), budget=(40, 160),
     describe='small square side table under a lace tablecloth hanging down every side to a ragged pointed hem, four square legs below',
     tags=['table', 'side table', 'tablecloth', 'lace', 'cloth', 'haunted', 'antique'], mount='floor')

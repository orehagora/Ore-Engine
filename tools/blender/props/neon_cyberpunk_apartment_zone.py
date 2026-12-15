# Neon cyberpunk apartment, cyan kitchen zone: the floor, back wall and left wall of the kitchen alcove as one model so
# they take their own cyan tint (the room's box sheets carry the magenta zone). Worn 0.6 m floor tiles, mottled plaster
# walls with stains. Only the faces the room sees. Drawn in Ore room coordinates; stand it at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\neon_cyberpunk_apartment_zone.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    fl = R.part('floor', '#1e4a56'); wa = R.part('wall', '#1a5a62')
    # (box() sorts its corners; O() turns Ore points into Blender points; front 'f' = +z in Ore, 'r' = +x, 't' = up)
    fl.box(O(-3.0, -.05, -3.6), O(-.6, 0, -.6), 'tiles', faces='t')
    wa.box(O(-2.95, 0, -3.45), O(-.6, 2.7, -3.4), 'back', faces='f')
    wa.box(O(-3.05, 0, -3.4), O(-2.95, 2.7, -2.5), 'side', faces='r')
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'floor' and name.endswith('_c'):
                c.grid(4, 5, .55, 1.1)
                for i in range(4):
                    for j in range(5): c.sub(i / 4, j / 5, (i + 1) / 4, (j + 1) / 5).mul(.88 + .06 * ((i * 7 + j * 3) % 5))
            elif part == 'wall':
                c.grad(1.05, .9)
                for k in range(10): c.dot((k * .37) % 1, (k * .61 + .1) % 1, 1.5, .82)


prop('neon_cyberpunk_apartment_zone', build, paint, tex=(128, 128), budget=(4, 40),
     describe='room corner surfaces: a tiled floor patch, a back wall and a short side wall of plaster, faces seen from inside only',
     tags=['floor', 'wall', 'tiles', 'kitchen', 'alcove', 'apartment', 'cyberpunk'])

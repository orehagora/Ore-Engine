# Neon cyberpunk apartment, the night city seen through the window: a dark sky plane and five plain glowing tower blocks
# (cyan, pink, purple) with rows of lit windows 2 cm proud of their fronts and a red roof light. No signs, no text.
# Only the faces the window shows (fronts and left sides). Drawn in Ore room coordinates; stand it at the PLACE point.
#   blender -b --factory-startup --python tools\blender\props\neon_cyberpunk_apartment_city.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

# (x0, x1, top, z front, depth, body part, rows part, row heights)
TOWERS = [(1.95, 2.45, 2.3, -5.9, .4, 'glow_pink', 'glow_rpink', (1.3, 1.6, 1.9, 2.15)),
          (2.6, 3.2, 3.7, -6.0, .5, 'glow_cyan', 'glow_rcyan', (1.3, 1.6, 1.9, 2.2, 2.5, 2.8)),
          (3.35, 3.8, 2.6, -5.8, .4, 'glow_purple', 'glow_rpurple', (1.4, 1.8, 2.2)),
          (3.7, 4.4, 3.4, -7.6, .5, 'glow_cyan', 'glow_rcyan', (2.4, 2.9)),
          (4.3, 5.5, 2.8, -7.0, .5, 'glow_pink', 'glow_rpink', (1.5, 2.0, 2.4))]


def build(R):
    P = {}
    for n, c in (('glow_sky', '#2a0a48'), ('glow_cyan', '#0a3a78'), ('glow_pink', '#8a1468'), ('glow_purple', '#3a1680'),
                 ('glow_rcyan', '#50f0ff'), ('glow_rpink', '#ff60c8'), ('glow_rpurple', '#b070ff'), ('glow_red', '#ff2030')):
        P[n] = R.part(n, c)
    P['glow_sky'].box(O(-1, -2, -8.6), O(10, 9, -8.5), 'sky', faces='f')
    for x0, x1, top, zf, dep, body, rows, ys in TOWERS:
        P[body].box(O(x0, 0, zf - dep), O(x1, top, zf), 'tower', faces='lf')
        for y in ys: P[rows].box(O(x0 + .05, y, zf), O(x1 - .05, y + .08, zf + .02), 'row', faces='f')
    P['glow_red'].box(O(2.85, 3.7, -6.25), O(2.95, 3.8, -6.15), 'beacon', faces='lf')
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans: T(part, name).grad(1.08, .9)


prop('neon_cyberpunk_apartment_city', build, paint, tex=(64, 64), budget=(20, 90),
     describe='night city backdrop for a window: a dark sky plane and five plain glowing tower blocks with rows of lit windows, a red roof light',
     tags=['city', 'skyline', 'night', 'towers', 'backdrop', 'window view', 'cyberpunk'])

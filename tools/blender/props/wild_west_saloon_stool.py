# Wild west saloon bar stool: a round padded leather seat, four splayed square legs.
# Origin = footprint centre, bottom at 0. Ore coordinates, front = +z.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_stool.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    wood = R.part('wood', '#6a4026'); pad = R.part('leather', '#6a2a26')
    pad.tube([(O(0, .68, 0), .19, .19), (O(0, .78, 0), .19, .19)], 'seat', n=6, caps=(True, True))
    for a in range(4):
        dx, dz = (.12, .12) if a == 0 else (-.12, .12) if a == 1 else (-.12, -.12) if a == 2 else (.12, -.12)
        wood.tube([(O(dx * 1.6, 0, dz * 1.6), .025, .025), (O(dx, .68, dz), .022, .022)], 'leg', n=3, caps=(False, False))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans: T(part, name).grad(1.1, .82)
    for k in range(6): T('leather', 'seat').dot((k + .5) / 6, .3, 1, .6, hi=1.5)


prop('wild_west_saloon_stool', build, paint, tex=(32, 32), budget=(30, 80),
     describe='bar stool: round padded seat, four splayed square legs',
     tags=['stool', 'bar', 'seat', 'saloon', 'western', 'pub'], mount='floor')

# Neon cyberpunk apartment fridge: a tall upright fridge-freezer, body with softened front corners, a freezer door over
# a longer main door (both 2 cm proud with a gap between), tall bar handles on the left edges, a cardboard box on top.
# Blender coordinates, front = -Y.
#   blender -b --factory-startup --python tools\blender\props\neon_cyberpunk_apartment_fridge.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    body = R.part('metal', '#b8b8b0'); hand = R.part('handle', '#4a4a50'); card = R.part('card', '#a07850')
    # body: a six-sided section (front corners chamfered 3 cm) lofted up, top capped
    sec = lambda z: [Vector(q) for q in ((-.4, .34, z), (-.4, -.29, z), (-.37, -.32, z), (.37, -.32, z), (.4, -.29, z), (.4, .34, z))]
    body.loft([sec(0), sec(1.72)], 'body', caps=(False, 'top'))
    body.box((-.36, -.34, .05), (.36, -.32, 1.18), 'door', faces='lfrt')
    body.box((-.36, -.34, 1.22), (.36, -.32, 1.68), 'freezer', faces='lfrtu')
    hand.box((-.31, -.38, .68), (-.28, -.34, 1.08), 'bar', faces='lfrtu')
    hand.box((-.31, -.38, 1.3), (-.28, -.34, 1.56), 'bar', faces='lfrtu')
    card.box((-.2, -.16, 1.72), (.18, .2, 1.94), 'box', faces='lfrbt')


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'metal':
                c.grad(1.08, .88)
                if name in ('door', 'freezer'): c.col('f').frame(m=.82)
            elif part == 'card':
                c.grad(1.05, .9); c.hline(.5, .7)   # tape line across the lid and down the sides
            else: c.grad(1.15, .8)


prop('neon_cyberpunk_apartment_fridge', build, paint, tex=(64, 64), budget=(40, 140),
     describe='tall upright fridge-freezer, box body with chamfered front corners, a short freezer door over a long main door, tall bar handles on the left edges, a cardboard box on top',
     tags=['fridge', 'refrigerator', 'freezer', 'kitchen', 'appliance', 'apartment', 'cyberpunk'])

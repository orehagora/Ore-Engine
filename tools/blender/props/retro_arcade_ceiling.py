# Retro arcade room: ceiling for the room shell (Ore x -2.65..4.05, z -4.65..2.45, at 2.71 m): four glowing panels
# (lit from below they would render black) painted dark grey-purple with a lighter tile grid, and a beam grid under
# them (two beams along z at x 0.5 and 2.05 where the lamps hang, two shallower cross beams at z -2.3 and -4.0, so no
# two faces share a plane). Ore coordinates through O(); stand it at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_ceiling.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

X0, X1, Z0, Z1, Y = -2.65, 4.05, -4.65, 2.45, 2.71


def build(R):
    from mathutils import Vector
    pan = R.part('glow_ceiling', '#3a3248'); bm = R.part('glow_beam', '#5a5070')
    xm, zm = (X0 + X1) / 2, (Z0 + Z1) / 2
    for xa, xb in ((X0, xm), (xm, X1)):
        for za, zb in ((Z0, zm), (zm, Z1)):
            pan.quad([Vector(O(xa, Y, zb)), Vector(O(xb, Y, zb)), Vector(O(xb, Y, za)), Vector(O(xa, Y, za))], 'panel', out=(0, 0, -1))
    for x in (.5, 2.05):
        bm.box(O(x - .15, 2.49, Z0), O(x + .15, Y - .005, Z1), 'beam_z', faces='lfrbu')
    for z in (-2.3, -4.0):
        bm.box(O(X0, 2.53, z - .12), O(X1, Y - .005, z + .12), 'beam_x', faces='lfrbu')
    placement(R)


def paint(T):
    p = T('glow_ceiling', 'panel')
    p.grid(6, 6, 1.3, None)              # lighter tile lines
    for n in ('beam_z', 'beam_x', 'beam_z_c', 'beam_x_c'):
        if T.has('glow_beam', n): T('glow_beam', n).grad(1.1, .9)


prop('retro_arcade_ceiling', build, paint, tex=(128, 128), budget=(20, 60),
     describe='flat room ceiling of four tiled panels with a grid of beams under it, two deep beams one way and two shallower ones across',
     tags=['ceiling', 'beam', 'tiles', 'room', 'shell', 'arcade'], mount='ceiling')

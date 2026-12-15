# Retro arcade room: wall sign of our own design (in place of the reference's invader sprite): a tilted flat ring
# round a blocky pixel joystick (ball top, stick, wide base, two buttons). Flat pieces 1 and 2 cm in front of the wall.
# Blender coordinates, front = -Y; on a side wall turn it with yaw 90 / -90.
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_sign.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    from mathutils import Vector
    ringp = R.part('ring', '#d02840'); spr = R.part('sprite', '#d8d0e8')
    n = 14; tilt = math.radians(-12); cz = .5
    def ell(rx, rz, y):
        out = []
        for k in range(n):
            a = 2 * math.pi * k / n; x, z = rx * math.cos(a), rz * math.sin(a)
            out.append(Vector((x * math.cos(tilt) - z * math.sin(tilt), y, cz + x * math.sin(tilt) + z * math.cos(tilt))))
        return out
    outer, inner = ell(.78, .5, -.01), ell(.64, .38, -.01)
    for k in range(n):
        k2 = (k + 1) % n
        ringp.quad([inner[k], inner[k2], outer[k2], outer[k]], 'ring', out=(0, -1, 0))
    Y = -.02
    def q(x0, z0, x1, z1, name):
        spr.quad([Vector((x0, Y, z0)), Vector((x1, Y, z0)), Vector((x1, Y, z1)), Vector((x0, Y, z1))], name, out=(0, -1, 0))
    # pixel ball: stepped octagon
    b = [(-.06, .70), (.06, .70), (.12, .76), (.12, .88), (.06, .94), (-.06, .94), (-.12, .88), (-.12, .76)]
    spr.poly([Vector((x, Y, z)) for x, z in b], 'ball', out=(0, -1, 0))
    q(-.03, .40, .03, .70, 'stick')
    spr.poly([Vector((x, Y, z)) for x, z in ((-.34, .22), (.34, .22), (.28, .40), (-.28, .40))], 'base', out=(0, -1, 0))
    q(.12, .40, .22, .46, 'btn'); q(-.22, .40, -.12, .46, 'btn2')


def paint(T):
    T('ring', 'ring').grad(1.1, .9)
    for nme in ('ball', 'stick', 'base', 'btn', 'btn2'): T('sprite', nme).grad(1.1, .85)
    T('sprite', 'ball').rect(.2, .15, .4, .35, 1.25)
    T('sprite', 'base').frame(m=.7)


prop('retro_arcade_sign', build, paint, tex=(64, 64), budget=(20, 60),
     describe='flat wall sign, tilted oval ring round a blocky pixel joystick with a ball top, stick, wide base and two buttons',
     tags=['sign', 'wall art', 'joystick', 'arcade', 'pixel', 'ring', 'wall'], mount='wall')

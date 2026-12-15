# Retro arcade room: hanging cone lamp. A cord from the ceiling, a small collar, an eight-sided cone shade wider at
# the bottom and a glowing disc under it. Bottom at 0: hang it by its top (1.2 m above its bottom).
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_lamp.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    from mathutils import Vector
    metal = R.part('metal', '#3a3a44'); glow = R.part('glow_bulb', '#ffe0a0')
    metal.tube([((0, 0, .02), .22, .22), ((0, 0, .2), .09, .09), ((0, 0, .26), .045, .045), ((0, 0, .3), .045, .045)], 'shade', n=8, caps=(False, True))
    metal.tube([((0, 0, .3), .008, .008), ((0, 0, 1.2), .008, .008)], 'cord', n=3, caps=(False, False))
    glow.poly(ring((0, 0, .04), .2, n=8), 'bulb', out=(0, 0, -1))


def paint(T):
    T('metal', 'shade').grad(1.1, .8)
    T('glow_bulb', 'bulb').mul(1.25)


prop('retro_arcade_lamp', build, paint, tex=(64, 64), budget=(20, 60),
     describe='hanging pendant lamp, long cord, eight-sided cone shade wider at the bottom, glowing disc under it',
     tags=['lamp', 'pendant', 'hanging', 'light', 'cone', 'shade', 'ceiling'], mount='ceiling')

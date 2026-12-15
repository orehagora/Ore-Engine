# Iron teapot and cup on a low lacquer tray (front = -Y): a squat round pot with a lid and knob, a short spout rising
# to the right, an arched handle bridging front to back over the lid; a small open cup beside it; the tray a thin
# plank on a plinth.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

PX = -.06  # pot centre x


def build(R):
    t = R.part('wood', '#3a2010')
    t.box((-.27, -.17, 0), (.27, .17, .05), 'tray', faces='lfrbt')
    m = R.part('metal', '#2a2826')
    z0 = .05; prof = [(.055, 0), (.095, .05), (.07, .105), (.045, .115)]
    rings = [ring((PX, 0, z0 + h), r, r, 6, (0, 0, 1)) for r, h in prof]
    m.loft(rings, 'pot', caps=('pot_u', False))
    m.loft([ring((PX, 0, z0 + .115), .045, .045, 6, (0, 0, 1)), [Vector((PX, 0, z0 + .15))]], 'lid', caps=(False, False))
    m.tube([((PX + .085, 0, z0 + .05), .016, .016), ((PX + .15, 0, z0 + .115), .009, .009)], 'spout', n=4, caps=(False, True))
    arch = [(PX, -.075, z0 + .10), (PX, -.05, z0 + .19), (PX, .05, z0 + .19), (PX, .075, z0 + .10)]
    m.tube([(q, .007, .007) for q in arch], 'handle', n=4, caps=(False, False))
    c = R.part('ceramic', '#d8d0bc')
    c.loft([ring((.16, -.02, .05), .025, .025, 5, (0, 0, 1)), ring((.16, -.02, .10), .04, .04, 5, (0, 0, 1))], 'cup', caps=(False, 'tea'))


def paint(T):
    p = T('metal', 'pot'); p.mat('metal', seed=7, level=.9)
    for k in range(6):                            # cast-iron hobnail rows
        for i in range(10): p.dot((i + .5 * (k % 2)) / 10, .15 + k * .14, 1.0, .75)
    T('wood', 'tray').grad(1.08, .85)
    T('ceramic', 'tea').mul(.6)


prop('japanese_tea_room_teaset', build, paint, tex=(64, 64), budget=(50, 130),
     describe='iron teapot and small cup on a low tray, squat round pot with lid knob, short rising spout, arched handle over the top',
     tags=['teapot', 'kettle', 'tea', 'cup', 'tray', 'japanese', 'tea room', 'table top'], mount='surface')
made_for('japanese_tea_room_teaset', 'japanese tea room streaming room')

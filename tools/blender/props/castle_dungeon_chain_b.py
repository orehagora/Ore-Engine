import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

W, H, WIRE, N = .15, .23, .042, 12
PITCH = H - 2 * WIRE
L = .02 + H + (N - 1) * PITCH


def build(R):
    ir = R.part('metal', '#6e5a50')
    ir.loft([rect(-.07, -.07, .07, .07, L - .02), rect(-.07, -.07, .07, .07, L)], 'plate', caps=(True, False))
    for k in range(N):
        top = L - .02 - k * PITCH; c = (0, 0, top - H / 2)
        if k % 2 == 0:
            outer = ring((c[0], .03, c[2]), W / 2, H / 2, n=8, t=(0, 1, 0), phase=.5)
            inner = ring(c, W / 2 - WIRE, H / 2 - WIRE, n=8, t=(0, 1, 0), phase=.5)
            ir.loft([outer, inner], 'link', caps=(False, False))
        else:
            ir.tube([((0, 0, top - WIRE * .4), WIRE * .62, .05), ((0, 0, top - H + WIRE * .4), WIRE * .62, .05)], 'bar', n=4, phase=0, caps=(False, False))


def paint(T):
    T('metal', 'link').grad(1.12, .86)
    T('metal', 'bar').grad(1.1, .88)


prop('castle_dungeon_chain_b', build, paint, tex=(64, 64), budget=(60, 200), mount='ceiling',
     describe='heavy hanging ceiling chain, small square ceiling plate, twelve large open oval links alternating face-on and edge-on',
     tags=['chain', 'hanging', 'heavy', 'links', 'dungeon', 'prison', 'castle', 'iron'])
made_for('castle_dungeon_chain_b', 'castle dungeon streaming room')

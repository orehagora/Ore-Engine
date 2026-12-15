# Castle dungeon passage arch: a round arch of wedge stones with a proud keystone and quoined jambs through a 0.3 m
# wall, flat spandrels squaring it off, and a raised iron portcullis (square bars, riveted cross bars, a row of spikes
# hanging at about two thirds of the opening). Wall face at y = 0 before centring; front -Y.
# Placing: the wall face lands 0.11 m in front of the item point (z_item = wall_z - 0.12); bottom at the floor.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_passage.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

A, S = .66, 1.55     # opening half width, springing height (top of the opening 2.21 m)


def build(R):
    st = R.part('stone', '#8a7f86'); ir = R.part('metal', '#3a3236')
    arch(st, A, S)
    y = .08; low = 1.62   # the portcullis sits in the soffit, raised: its spike tips at `low`
    xs = [-.54 + .18 * k for k in range(7)]
    for x in xs:
        top = S + math.sqrt(max(A * A - x * x, 0)) - .01
        bar(ir, (x, y, low + .1), (x, y, top), .02, 'bar', caps=(False, False))
        ir.loft([ring((x, y, low + .1), .03, .03, 4, phase=0), [Vector((x, y, low))]], 'spike', caps=(False, False))
    for z in (low + .14, 1.95, 2.12):
        hw = math.sqrt(max(A * A - (z - S) ** 2, 0)) - .02 if z > S else A - .02
        ir.box((-hw, y - .035, z - .025), (hw, y + .035, z + .025), 'cross', faces='ftu')


def paint(T):
    for n in ('voussoir', 'jamb'):
        q = T('stone', n); q.grad(1.06, .9)
    s = T('stone', 'spandrel')
    for z in (.33, .66): s.hline(z, .72)
    for x, z0, z1 in ((.2, 0, .33), (.5, .33, .66), (.8, 0, .33), (.35, .66, 1), (.65, .66, 1), (.1, .33, .66), (.9, .33, .66)): s.vline(x, .74, z0, z1)
    T('metal', 'cross').grad(1.1, .85)


prop('castle_dungeon_passage', build, paint, tex=(128, 128), budget=(150, 420), mount='wall',
     describe='stone archway through a thick wall, round arch of wedge stones with a proud keystone, quoined jambs, square spandrels, a raised iron portcullis of square bars with riveted cross bars and a row of spikes',
     tags=['arch', 'archway', 'portcullis', 'gate', 'passage', 'doorway', 'castle', 'dungeon', 'stone', 'wall'])
made_for('castle_dungeon_passage', 'castle dungeon streaming room')

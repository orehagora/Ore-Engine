# Castle dungeon cell front: a round stone arch (wedge stones, keystone, quoined jambs, spandrels) closed by an iron
# bar door that follows the arch: square uprights, three riveted cross bands and a lock plate with a keyhole.
# Wall face at y = 0 before centring; front -Y. Placing: the wall face lands about 0.11 m in front of the item point.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_cell.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

A, S = .55, 1.35     # opening half width, springing height (top of the opening 1.9 m)


def build(R):
    st = R.part('stone', '#8a7f86'); ir = R.part('metal', '#3a3236')
    arch(st, A, S)
    y = .1
    for k in range(7):
        x = -.45 + .15 * k
        top = S + math.sqrt(max(A * A - x * x, 0)) - .01
        bar(ir, (x, y, 0), (x, y, top), .017, 'bar', caps=(False, False))
    for z in (.18, .95, 1.5):
        hw = math.sqrt(max(A * A - (z - S) ** 2, 0)) - .01 if z > S else A - .01
        ir.box((-hw, y - .03, z - .03), (hw, y + .03, z + .03), 'band', faces='ftu')
    ir.box((.2, y - .05, .86), (.36, y - .03, 1.06), 'lock', faces='lfrt')


def paint(T):
    for n in ('voussoir', 'jamb'):
        T('stone', n).grad(1.06, .9)
    s = T('stone', 'spandrel')
    for z in (.33, .66): s.hline(z, .72)
    for x, z0, z1 in ((.2, 0, .33), (.5, .33, .66), (.8, 0, .33), (.35, .66, 1), (.65, .66, 1), (.1, .33, .66), (.9, .33, .66)): s.vline(x, .74, z0, z1)
    T('metal', 'band').grad(1.1, .85)
    k = T('metal', 'lock'); k.frame(m=.7, hi=1.15); k.dot(.5, .4, 2.2, .35); k.rect(.45, .4, .55, .75, .4)


prop('castle_dungeon_cell', build, paint, tex=(128, 128), budget=(150, 420), mount='wall',
     describe='dungeon cell front, round stone arch of wedge stones with a keystone and quoined jambs, closed by an iron bar door following the arch with three cross bands and a lock plate',
     tags=['cell', 'prison', 'jail', 'bars', 'arch', 'gate', 'castle', 'dungeon', 'stone', 'wall'])
made_for('castle_dungeon_cell', 'castle dungeon streaming room')

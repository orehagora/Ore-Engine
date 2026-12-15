# Castle dungeon wall shackles: an iron wall plate with a staple ring, two chains hanging from it in uneven loops,
# each ending in an open hinged cuff (an 8-sided band). Crossed-plate links. Wall piece: bottom at 0, front -Y.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_shackles.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *


def cuff(pt, c, r=.055, h=.035):
    """A shackle cuff: an 8-sided iron band (outside and rim), axis along X, opening down."""
    c = Vector(c); rings = []
    for dx in (-h, h):
        rings.append([c + Vector((dx, math.cos(2 * math.pi * k / 8) * r * .5, math.sin(2 * math.pi * k / 8) * r)) for k in range(8)])
    pt.loft(rings, 'cuff', caps=(False, False))


def build(R):
    ir = R.part('metal', '#4a3e40')
    ir.box((-.07, .0, .72), (.07, .03, .86), 'plate')
    ir.loft([ring((0, -.02, .79), .035, .035, 6, t=(0, 1, 0)), ring((0, -.04, .79), .035, .035, 6, t=(0, 1, 0))], 'staple', caps=(True, False))
    # a long sagging loop to the right, a short drop with a cuff on the left, a second cuff hanging from the loop
    chain(ir, (0, -.03, .78), (.28, -.05, .42), bend=lambda f: Vector((-.06 * math.sin(math.pi * f), 0, -.1 * math.sin(math.pi * f))))
    chain(ir, (.28, -.05, .42), (.34, -.04, .74))
    chain(ir, (.30, -.05, .42), (.36, -.06, .1))
    cuff(ir, (.36, -.06, .06))
    chain(ir, (-.01, -.03, .78), (-.06, -.05, .28))
    cuff(ir, (-.06, -.05, .23))


def paint(T):
    T('metal', 'plate').frame(m=.7, hi=1.15).dot(.2, .2, 1.4, .5).dot(.8, .2, 1.4, .5).dot(.2, .8, 1.4, .5).dot(.8, .8, 1.4, .5)
    T('metal', 'chain').grad(1.1, .85)


prop('castle_dungeon_shackles', build, paint, tex=(64, 64), budget=(40, 220), mount='wall',
     describe='wall shackles, iron wall plate with a staple ring, two hanging chains of links in a sagging loop, two open cuffs at the chain ends',
     tags=['shackles', 'chains', 'manacles', 'cuffs', 'dungeon', 'prison', 'castle', 'wall'])
made_for('castle_dungeon_shackles', 'castle dungeon streaming room')

# Castle dungeon ceiling chain: a ceiling plate with a ring, a 1.4 m run of crossed-plate links and an open hook
# at the foot. Ceiling piece: bottom at 0 (hang it by its top: item y = ceiling - 1.5), front -Y.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_chain.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

L = 1.5


def build(R):
    ir = R.part('metal', '#4a3e40')
    ir.box((-.06, -.06, L - .02), (.06, .06, L), 'plate')
    chain(ir, (0, 0, L - .02), (0, 0, .16), link=.12, w=.06)
    ir.tube([((0, 0, .17), .024, .024), ((0, 0, .08), .024, .024), ((.04, 0, .02), .024, .024), ((.09, 0, .05), .024, .024), ((.1, 0, .11), 0, 0)], 'hook', n=4, caps=(True, False))


def paint(T):
    T('metal', 'chain').grad(1.1, .85)


prop('castle_dungeon_chain', build, paint, tex=(64, 64), budget=(30, 160), mount='ceiling',
     describe='hanging ceiling chain, small ceiling plate, long run of iron links, open hook at the foot',
     tags=['chain', 'hanging', 'hook', 'dungeon', 'prison', 'castle', 'ceiling'])
made_for('castle_dungeon_chain', 'castle dungeon streaming room')

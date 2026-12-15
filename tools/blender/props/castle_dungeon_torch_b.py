import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

AY = -.13


def sq(x, h, z, y=AY):
    return rect(x - h, y - h, x + h, y + h, z)


def build(R):
    m = R.part('metal', '#3a3034'); w = R.part('wood', '#4e3a2c')
    core = R.part('glow_core', '#ffd060'); f = R.part('glow_flame', '#ff7a20')
    w.loft([sq(.02, .034, 0), sq(0, .04, .35)], 'shaft', caps=(True, False))
    m.loft([sq(0, .045, .33), sq(0, .07, .385), sq(0, .082, .415), sq(0, .108, .42), sq(0, .108, .465)], 'cup', caps=(False, True))
    m.loft([sq(.008, .05, .2), sq(.008, .05, .245)], 'collar', caps=(False, False))
    bar(m, (.03, -.09, .225), (.06, -.02, .19), .016, 'arm', caps=(False, False))
    m.box((.03, -.02, .12), (.09, 0, .28), 'plate', faces='lfrtu')
    core.loft([ring((0, AY, .44), .085, .064, 6), ring((0, AY, .52), .1, .075, 6), ring((0, AY, .64), .085, .064, 6), [Vector((-.01, AY, .74))]], 'core', caps=(False, False))
    for c, r, tip in (((-.005, AY, .62), .055, (-.02, AY, .88)), ((-.055, AY, .56), .04, (-.095, AY, .76)),
                      ((.05, AY, .58), .04, (.075, AY, .8)), ((.07, AY, .5), .03, (.115, AY, .64))):
        f.loft([ring(c, r, r * .8, 3), [Vector(tip)]], 'tongue', caps=(False, False))


def paint(T):
    T('glow_core', 'core').grad(1.05, 1.28)
    T('glow_flame', 'tongue').grad(.8, 1.08)
    T('metal', 'cup').hline(.02, 1.25).hline(.12, .7)


prop('castle_dungeon_torch_b', build, paint, tex=(64, 64), budget=(20, 150), mount='wall',
     describe='wall torch, square stepped flared iron cup on a tapered wooden shaft, iron collar and angled arm to a small wall plate, tall jagged glowing flame with tongues',
     tags=['torch', 'wall torch', 'sconce', 'fire', 'flame', 'light', 'castle', 'dungeon', 'wall'])
made_for('castle_dungeon_torch_b', 'castle dungeon streaming room')

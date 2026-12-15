# Castle dungeon wall torch: an iron backplate on the wall (+Y), an iron arm out to a square cup, a wooden handle
# standing in the cup and a big faceted glowing flame (two stacked 4-sided cones). Wall piece: bottom at 0, front -Y.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_torch.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *


def build(R):
    m = R.part('metal', '#3a3236'); w = R.part('wood', '#5a3a20'); f = R.part('glow_flame', '#ffa030')
    m.box((-.05, .1, 0), (.05, .12, .22), 'plate', faces='lfrt')
    bar(m, (0, .1, .1), (0, -.04, .16), .015, 'arm', caps=(False, False))
    m.loft([rect(-.04, -.08, .04, 0, .15), rect(-.055, -.095, .055, .015, .23)], 'cup', caps=(True, False))
    w.loft([ring((0, -.04, .02), .02, .02, 4, phase=0), ring((0, -.04, .3), .03, .03, 4, phase=0)], 'handle', caps=(True, False))
    f.loft([ring((0, -.04, .29), .068, .068, 4, phase=.5), ring((0, -.04, .41), .09, .09, 4, phase=0), [Vector((0, -.055, .70))]], 'flame', caps=(True, False))


def paint(T):
    T('glow_flame', 'flame').grad(1.15, .9)


prop('castle_dungeon_torch', build, paint, tex=(64, 64), budget=(20, 90), mount='wall',
     describe='wall torch, small iron backplate, iron arm to a square cup, wooden handle, big faceted glowing flame',
     tags=['torch', 'wall torch', 'sconce', 'fire', 'flame', 'light', 'castle', 'dungeon', 'wall'])
made_for('castle_dungeon_torch', 'castle dungeon streaming room')

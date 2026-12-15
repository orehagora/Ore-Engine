# Haunted attic skull (about 1.5x real size): a round cranium from rings at even angles, flat cheek front with two big
# dark eye sockets and a nose hole painted, a narrower jaw block with a row of teeth.
#   blender -b --factory-startup --python tools\blender\props\haunted_attic_skull.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    bone = R.part('bone', '#c0b8a0')
    rings = []
    for j, a in enumerate((0, 35, 70, 100, 130)):   # cranium: rings at even angles from the crown down (a dome)
        r = math.sin(math.radians(max(a, 1))) * .13; y = .12 + math.cos(math.radians(a)) * .14
        rings.append([O(0, .26, 0)] if a == 0 else ring((0, 0, y), r, r * 1.1, 8, (0, 0, 1)))
    rings.append(ring((0, -.01, .03), .08, .085, 8, (0, 0, 1)))   # cheekbones down to the upper jaw
    bone.loft(rings, 'skull', caps=(False, 'skull_u'))
    bone.box(O(-.065, 0, .1), O(.065, .045, -.02), 'jaw', faces='lfrb', top=(-.07, -.12, .07, .02))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if name == 'skull':   # the face side: two eye sockets and the nose (u: the front is at about .5)
                c.grad(1.12, .9)
                for x in (.4, .6): c.dot(x, .66, 4.2, .22)
                c.dot(.5, .84, 2.0, .3)
            elif name == 'jaw':
                c.col('f').hline(.3, .55).vline(.25, .6).vline(.5, .6).vline(.75, .6)
            else: c.grad(1.05, .9)


prop('haunted_attic_skull', build, paint, tex=(64, 64), budget=(30, 120),
     describe='human skull: round cranium, two big dark eye sockets and a nose hole, narrower jaw with a row of teeth',
     tags=['skull', 'bone', 'head', 'haunted', 'spooky', 'decoration'], mount='surface')

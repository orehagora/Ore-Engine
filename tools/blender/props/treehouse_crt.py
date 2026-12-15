# Treehouse CRT: a chunky beige CRT monitor. Deep housing tapering to a smaller back, a thick bezel round a narrower
# inset screen (dusk-coloured glow), rows of dark vent slots on both sides, a low foot. Ore coordinates (front = +z).
#   blender -b --factory-startup --python tools\blender\props\treehouse_crt.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, prop


def build(R):
    case = R.part('plastic', '#bcbcbc'); scr = R.part('glow_screen', '#bcbcbc')
    front = [O(-.21, .04, .2), O(.21, .04, .2), O(.21, .44, .2), O(-.21, .44, .2)]
    back = [O(-.15, .09, -.22), O(.15, .09, -.22), O(.15, .38, -.22), O(-.15, .38, -.22)]
    case.loft([front, back], 'case', caps=('bezel', 'back_c'))   # columns: bottom, right, top, left
    # screen: inset well inside the bezel, 1 cm proud of it
    scr.quad([O(-.14, .11, .21), O(.14, .11, .21), O(.14, .37, .21), O(-.14, .37, .21)], 'screen', out=O(0, 0, 1))
    case.box(O(-.12, 0, .14), O(.12, .04, -.12), 'foot', faces='lfrbt')


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'glow_screen':
                c.grad(1.15, .8)
                c.rect(0, .62, 1, 1, .82)   # darker hills band low on the screen
            elif name == 'case':
                for k in (1, 3):            # side vent slots, front half of each side
                    s = c.col(k)
                    for i in range(6): s.hline(.2 + i * .1, .45, .15, .55, px=1)
                c.grad(1.05, .9)
            elif name == 'bezel':
                c.frame(.17, .17, .83, .83, .7, 1.1)


prop('treehouse_crt', build, paint, tex=(64, 64), budget=(16, 80),
     describe='chunky CRT monitor: deep housing tapering to a smaller back, thick bezel round a narrower inset screen, rows of vent slots on both sides, low foot',
     tags=['monitor', 'crt', 'screen', 'computer', 'retro', 'beige', 'surface'], mount='surface')

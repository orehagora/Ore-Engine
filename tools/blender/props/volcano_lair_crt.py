# Volcano lair monitor: a chunky iron-cased CRT, the case tapering to a smaller back, a thick bezel round a recessed
# glass, two riveted iron straps up the front corners and an iron band round the middle, on a low stand.
# Blender coordinates, front = -Y.
#   blender -b --factory-startup --python tools\blender\props\volcano_lair_crt.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

YF, YB = -.2, .2


def sec(y, x, z0, z1):
    """A rectangle across the case at depth y: bottom-left, bottom-right, top-right, top-left seen from the front."""
    return [Vector((-x, y, z0)), Vector((x, y, z0)), Vector((x, y, z1)), Vector((-x, y, z1))]


def build(R):
    case = R.part('metal', '#5a4640'); scr = R.part('glow_screen', '#6a7078')
    lerp = lambda t, a, b: a + (b - a) * t
    size = lambda y, g=0: (lerp((y - YF) / (YB - YF), .22, .15) + g, lerp((y - YF) / (YB - YF), .06, .11) - g, lerp((y - YF) / (YB - YF), .47, .41) + g)
    case.loft([sec(YF, *size(YF)), sec(YB, *size(YB))], 'case', caps=(False, 'back'))
    # band round the middle, 1.5 cm proud
    case.loft([sec(y, *size(y, .015)) for y in (-.03, .03)], 'band', caps=(False, False))
    # bezel: the front face as a frame round the opening, the opening recessed 2.5 cm, the glass at its bottom
    ox, oz0, oz1 = .155, .12, .41; o = sec(YF, ox, oz0, oz1); f = sec(YF, *size(YF))
    for k in range(4): case.poly([f[k], f[(k + 1) % 4], o[(k + 1) % 4], o[k]], 'bezel', out=(0, -1, 0))
    i = sec(YF + .025, ox, oz0, oz1)
    for k in range(4): case.poly([o[k], o[(k + 1) % 4], i[(k + 1) % 4], i[k]], 'recess')
    scr.quad(sec(YF + .024, ox - .006, oz0 + .006, oz1 - .006), 'glass', out=(0, -1, 0))
    # riveted straps up the two front corners
    for s in (-1, 1):
        case.box((s * .2 - .025, YF - .016, .045), (s * .2 + .025, YF + .03, .485), 'strap', faces='lfrbt')
    case.box((-.13, -.14, 0), (.13, .14, .06), 'stand', faces='lfrbt', top=(-.1, -.11, .1, .11))


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'metal':
                c.grad(1.08, .9)
                if name == 'strap':
                    q = c.col('f')
                    for y in (.12, .5, .88): q.dot(.5, y, 1.4, .5, hi=1.6)
                if name == 'bezel': c.frame(m=.75)
                if name == 'recess': c.mul(.7)
            elif part == 'glow_screen':
                c.grad(1.12, .9); c.rect(.1, .1, .45, .3, 1.12)   # a dim glare top-left


prop('volcano_lair_crt', build, paint, tex=(128, 64), budget=(50, 160),
     describe='chunky iron-cased CRT monitor, case tapering to a smaller back, thick bezel round a recessed screen, riveted iron straps up the front corners, an iron band round the middle, low stand',
     tags=['monitor', 'crt', 'screen', 'computer', 'iron', 'rivet', 'lair', 'volcano'], mount='surface')

# Wild west saloon CRT monitor: a chunky beige tube monitor, deep housing tapering to a smaller back, a broad bezel lip
# round a screen set well inside it (a dusk desert picture: purple sky over orange sand), a low foot.
# Origin = footprint centre, bottom at 0. Ore coordinates, front = +z.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_crt.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    case = R.part('plastic', '#c8bca4'); sky = R.part('glow_sky', '#9a70b0'); sand = R.part('glow_sand', '#c07a4a')
    def rr(z, hw, y0, y1): return [O(-hw, y0, z), O(hw, y0, z), O(hw, y1, z), O(-hw, y1, z)]
    case.loft([rr(-.2, .14, .1, .36), rr(.12, .22, .05, .45), rr(.2, .225, .045, .455), rr(.21, .2, .07, .43)], 'case', caps=('back', 'bezel'))
    case.box(O(-.15, 0, -.1), O(.15, .05, .16), 'foot', faces='lfrbt')
    z = .222   # the screen 1.2 cm proud of the bezel, a clear frame round it
    sand.quad([O(-.15, .12, z), O(.15, .12, z), O(.15, .22, z), O(-.15, .22, z)], 'sand', out=O(0, 0, 1))
    sky.quad([O(-.15, .22, z), O(.15, .22, z), O(.15, .37, z), O(-.15, .37, z)], 'sky', out=O(0, 0, 1))
    placement(R)


def paint(T):
    for n in T.parts['plastic']: T('plastic', n).grad(1.08, .86)
    b = T('plastic', 'bezel'); b.frame(.18, .2, .82, .82, .62, 1.12)   # recess line round the screen
    c = T('plastic', 'case')
    for k in range(6): c.hline(.2 + k * .06, .7, .05, .3)               # side vents
    s = T('glow_sky', 'sky'); s.grad(1.15, .85)
    d = T('glow_sand', 'sand'); d.grad(.95, 1.1)
    d.rect(.55, 0, .75, .35, .55); d.rect(.6, 0, .7, .12, .5)            # a mesa standing on the horizon
    s.rect(.55, .8, .75, 1, .6)


prop('wild_west_saloon_crt', build, paint, tex=(64, 64), budget=(20, 60),
     describe='chunky CRT monitor: deep housing tapering to a smaller back, broad bezel lip round a screen set well inside it, low foot',
     tags=['monitor', 'crt', 'computer', 'screen', 'tv', 'desk', 'saloon', 'western'], mount='surface')

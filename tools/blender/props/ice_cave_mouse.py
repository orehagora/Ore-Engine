# Plain two-button computer mouse for the "ice cave" room desk: an arched body higher at the back, a flat foot, two
# buttons split by a raised seam line down the front half plus the cross seam behind them, a short cable out the
# front. Buttons point +z (Ore: away from the streamer). 6.5 x 11 x 3.8 cm.
#   blender -b --factory-startup --python tools\blender\props\ice_cave_mouse.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _ice_cave_common import *


def build(R):
    from mathutils import Vector
    body = R.part('plastic', '#2a2e38'); seam = R.part('seam', '#101216'); cab = R.part('cable', '#14161c')
    # cross-sections along the length (z from back -.055 to front .055): (z, half width, height)
    st = [(-.055, .022, .022), (-.04, .031, .034), (-.01, .033, .038), (.025, .03, .032), (.05, .022, .02), (.056, .012, .01)]
    rings = []
    for z, hw, h in st:   # 7 corners: flat foot, rounded top
        pts = [(-hw, 0), (-hw * 1.02, h * .5), (-hw * .7, h * .92), (0, h), (hw * .7, h * .92), (hw * 1.02, h * .5), (hw, 0)]
        rings.append([Vector(O(x, y, z)) for x, y in pts])
    body.loft(rings, 'body', caps=(True, True))
    # seams 1.5 mm proud of the shell: centre split over the buttons, cross seam behind them
    def strip(a, b, w=.0018):
        a, b = Vector(a), Vector(b); d = (b - a).normalized(); s = d.cross(Vector((0, 0, 1))).normalized() * w
        seam.poly([a - s, a + s, b + s, b - s], 'seam', out=(0, 0, 1))
    strip(O(0, .0395, -.008), O(0, .0335, .045))
    strip(O(-.026, .0345, -.008), O(.026, .0345, -.008))
    cab.tube([(O(0, .006, .055), .003, .003), (O(.003, .004, .09), .003, .003), (O(-.004, .004, .13), .003, .003)], 'cable', n=3, caps=(False, False))


def paint(T):
    b = T('plastic', 'body'); b.grad(1.1, .85)
    T('seam', 'seam').mul(.8)


prop('ice_cave_mouse', build, paint, tex=(64, 64), budget=(30, 120),
     describe='plain two-button computer mouse, arched body higher at the back, flat foot, centre seam splitting the buttons and a cross seam behind them, short cable out the front',
     tags=['mouse', 'computer', 'desk', 'peripheral', 'streamer'], mount='floor')
made_for('ice_cave_mouse')

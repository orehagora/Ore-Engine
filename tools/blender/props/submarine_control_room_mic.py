# Submarine room microphone: a heavy round desk foot at the right-hand end of the desk, a steel strut rising to a
# knuckle joint, a forearm reaching in and down to a fat cylinder mic with a grille head pointing at the seat.
# Ore room coordinates through O() (desk top at y 0.74, seat at the origin); stand it at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\submarine_control_room_mic.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

BASE, ELBOW, MOUNT = (0.96, 0.74, 0.62), (0.8, 1.2, 0.5), (0.65, 0.88, 0.42)


def build(R):
    from mathutils import Vector
    arm = R.part('metal', '#8a8a80'); mic = R.part('mic', '#2a2a2c'); grille = R.part('mesh', '#5a5a5c')
    bx, by, bz = BASE
    arm.tube([(O(bx, by, bz), .09, .09), (O(bx, by + .035, bz), .085, .085), (O(bx, by + .05, bz), .03, .03)], 'foot', n=6, caps=(False, True))
    arm.tube([(O(bx, by + .04, bz), .032, .032), (O(*ELBOW), .032, .032)], 'strut', n=4, rect=True, caps=(False, False))
    ex, ey, ez = ELBOW
    arm.box(O(ex - .06, ey - .06, ez + .06), O(ex + .06, ey + .06, ez - .06), 'knuckle', faces='lfrbt')
    arm.tube([(O(*ELBOW), .03, .03), (O(*MOUNT), .03, .03)], 'forearm', n=4, rect=True, caps=(False, False))
    m = Vector(O(*MOUNT)); d = (Vector(O(0, 0.82, 0)) - m).normalized()
    a = m - d * .04; b = m + d * .14
    mic.tube([(a, .055, .055), (a + d * .03, .07, .07), (b, .07, .07)], 'body', n=6, caps=(True, False))
    grille.tube([(b, .074, .074), (b + d * .1, .07, .07), (b + d * .11, .035, .035)], 'grille', n=6, caps=(False, True))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'mesh': c.grid(6, 3, .55, 1.15)
            elif part == 'mic': c.grad(1.1, .85); c.hline(.25, .6)
            else: c.grad(1.08, .88)


prop('submarine_control_room_mic', build, paint, tex=(64, 64), budget=(40, 140),
     describe='desk microphone on a boom: heavy round desk foot, a steel strut rising to a knuckle joint, a forearm reaching in and down to a fat cylinder mic with a grille head',
     tags=['microphone', 'mic', 'boom', 'arm', 'desk', 'steel', 'submarine'], mount='surface')

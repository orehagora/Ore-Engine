# Volcano lair microphone: an iron boom arm reaching in from the right, sloping down, a knuckle joint and a short
# drop to a cylinder mic with a grille end, pointing at the seat. Ore coordinates through O(); stand it at the printed
# PLACE point (drawn for the right-hand end of volcano_lair_desk, seat at the origin).
#   blender -b --factory-startup --python tools\blender\props\volcano_lair_mic.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    from mathutils import Vector
    arm = R.part('metal', '#4e3c36'); mic = R.part('mic', '#3a3436'); grille = R.part('mesh', '#7a7072')
    # placed with tools/room_fit_camera.py: the boom enters past the picture's upper right edge, the head ends at
    # centre-right at arm-rest height, pointing at the seat
    head = Vector(O(.95, .74, .3)); d = Vector(O(-.95, .4, -.3)).normalized()
    arm.tube([(O(1.36, 1.79, .5), .045, .035), (O(1.15, 1.38, .4), .045, .035)], 'boom', n=4, rect=True, caps=(True, False))
    arm.box(O(1.1, 1.33, .35), O(1.2, 1.43, .45), 'knuckle', faces='lfrbt')
    arm.tube([(O(1.15, 1.38, .4), .032, .032), (O(.99, .82, .32), .032, .032)], 'drop', n=4, rect=True, caps=(False, False))
    a = head - d * .22; b = head + d * .17
    mic.tube([(a, .1, .1), (a + d * .07, .13, .13), (b, .13, .13)], 'body', n=6, caps=(True, False))
    grille.tube([(b, .134, .134), (b + d * .15, .124, .124)], 'grille', n=6, caps=(False, True))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'mesh': c.grid(6, 3, .62, 1.12)
            elif part == 'metal':
                c.grad(1.08, .9)
            else: c.grad(1.1, .85)


prop('volcano_lair_mic', build, paint, tex=(64, 64), budget=(50, 160),
     describe='microphone on an iron boom arm: the arm reaching in from the side and sloping down to a knuckle joint, a short drop to a cylinder mic with a grille end',
     tags=['microphone', 'mic', 'boom', 'arm', 'iron', 'desk', 'lair', 'volcano'], mount='surface')

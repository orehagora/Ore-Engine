# Neon cyberpunk apartment microphone: a boom arm reaching in from past the right edge of the webcam picture, sloping
# gently down to a round elbow joint, a short drop and a fat cylinder mic with a mesh grille end pointing at the seat.
# Drawn in Ore room coordinates (fitted with tools/room_fit_camera.py); stand it at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\neon_cyberpunk_apartment_mic.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    from mathutils import Vector
    arm = R.part('metal', '#3a3440'); mic = R.part('mic', '#1e1a22'); grille = R.part('mesh', '#8a8890')
    head = Vector(O(.5, .88, .28)); back = Vector(O(.74, .83, .32)); d = (head - back).normalized()
    elbow = (.8, .99, .36)
    # boom: twin flat bars as one 4-sided bar, from outside the frame down to the elbow
    arm.tube([(O(1.6, 1.2, .5), .032, .022), (O(*elbow), .03, .02)], 'boom', n=4, rect=True, caps=(True, False))
    arm.tube([(O(elbow[0], elbow[1], elbow[2] - .045), .05, .05), (O(elbow[0], elbow[1], elbow[2] + .045), .05, .05)], 'joint', n=6, caps=(True, True))
    arm.tube([(O(*elbow), .018, .018), (O(.76, .86, .33), .018, .018)], 'drop', n=4, rect=True, caps=(False, False))
    mic.tube([(back + (back - head).normalized() * .035, .063, .063), (back, .084, .084), (head - d * .09, .084, .084)], 'body', n=6, caps=(True, False))
    grille.tube([(head - d * .09, .091, .091), (head, .088, .088), (head + d * .05, .05, .05)], 'grille', n=6, caps=(False, True))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'mesh': c.grid(6, 3, .6, 1.12)
            elif part == 'metal': c.grad(1.1, .88)
            else: c.grad(1.1, .85); c.hline(.3, .75)


prop('neon_cyberpunk_apartment_mic', build, paint, tex=(64, 64), budget=(40, 140),
     describe='microphone on a boom arm reaching in from the side and sloping gently down to a round elbow joint, a short drop to a fat cylinder mic with a mesh grille end',
     tags=['microphone', 'mic', 'boom', 'arm', 'desk', 'apartment', 'cyberpunk'], mount='surface')

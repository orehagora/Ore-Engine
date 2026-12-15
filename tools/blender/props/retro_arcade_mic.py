# Retro arcade room: microphone on a thick dark boom arm that comes in from the right edge of the webcam picture,
# slopes down to a knuckle, drops to a fat dark mic body with a grey grille head pointing left at the seat, at arm-rest
# height. Ore coordinates through O(); stand it at the printed PLACE point (place.json).
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_mic.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    from mathutils import Vector
    arm = R.part('metal', '#2a2a30'); mic = R.part('mic', '#222228'); gr = R.part('mesh', '#6a6a74')
    arm.tube([(O(1.75, 1.12, .3), .035, .035), (O(1.08, .92, .25), .035, .035)], 'boom', n=4, rect=True, caps=(True, False))
    arm.box(O(1.03, .87, .2), O(1.13, .97, .3), 'knuckle', faces='lfrbtu')
    arm.tube([(O(1.06, .9, .25), .025, .025), (O(.98, .76, .22), .025, .025)], 'drop', n=4, rect=True, caps=(False, False))
    head = Vector(O(.86, .73, .2)); d = Vector(O(-1, .12, -.25)).normalized()
    a = head - d * .12; b = head + d * .05
    mic.tube([(a, .05, .05), (a + d * .03, .065, .065), (b, .065, .065)], 'body', n=6, caps=(True, False))
    gr.tube([(b, .07, .07), (b + d * .08, .066, .066), (b + d * .09, .03, .03)], 'grille', n=6, caps=(False, True))
    placement(R)


def paint(T):
    T('mesh', 'grille').grid(6, 3, .6, 1.15)
    T('metal', 'boom').grad(1.1, .85)
    T('mic', 'body').grad(1.1, .85)


prop('retro_arcade_mic', build, paint, tex=(64, 64), budget=(30, 120),
     describe='microphone on a thick boom arm reaching in from the side, sloping down to a knuckle joint, a short drop to a fat mic body with a grille head',
     tags=['microphone', 'mic', 'boom', 'arm', 'desk', 'arcade'], mount='surface')

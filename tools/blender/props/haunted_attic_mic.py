# Haunted attic microphone: a desk boom arm. A square iron base plate at the right of the desk, an upright post, a
# knuckle, the arm reaching in toward the seat (-x) and up, a second knuckle, a short drop to a fat round mic with a
# grille head pointing up and toward the seat. Origin: footprint centre; built so the base is at +x.
#   blender -b --factory-startup --python tools\blender\props\haunted_attic_mic.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    iron = R.part('metal', '#3a3436'); mic = R.part('mic', '#2a2628'); mesh = R.part('mesh', '#7a7072')
    iron.box(O(.24, 0, .08), O(.4, .03, -.08), 'plate', faces='lfrbt')
    iron.tube([(O(.32, .03, 0), .022, .022), (O(.32, .3, 0), .022, .022)], 'post', n=4, rect=True, caps=(False, True))
    iron.box(O(.29, .29, .03), O(.35, .35, -.03), 'knuckle', faces='lfrbt')
    iron.tube([(O(.3, .33, 0), .018, .018), (O(-.05, .5, .02), .018, .018)], 'arm', n=4, rect=True, caps=(True, True))
    iron.box(O(-.08, .47, .05), O(-.02, .53, -.01), 'knuckle', faces='lfrbt')
    # the mic body hangs off the arm end, leaning toward the seat
    mic.tube([(O(-.06, .38, .03), .035, .035), (O(-.08, .5, .02), .035, .035)], 'body', n=6, caps=(True, False))
    mesh.tube([(O(-.08, .5, .02), .04, .04), (O(-.085, .55, .02), .042, .042), (O(-.09, .6, .02), .03, .03), (O(-.09, .61, .02), 0, 0)], 'head', n=6, caps=(False, False))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'mesh': c.grid(6, 5, .6, 1.2)
            elif part == 'mic': c.grad(1.1, .85); c.hline(.15, .6)
            else: c.grad(1.12, .85)


prop('haunted_attic_mic', build, paint, tex=(64, 64), budget=(30, 140),
     describe='desk microphone boom arm: square base plate, upright post, knuckle, arm reaching sideways and up to a second knuckle, fat round mic with a grille head hanging from the arm end',
     tags=['microphone', 'mic', 'boom arm', 'desk', 'streaming', 'attic'], mount='surface')

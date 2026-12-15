# Treehouse microphone: a wooden boom arm clamped to the desk's right back corner. A block clamp, a square wooden
# riser, twin wooden boom bars sloping down toward the seat to a round knuckle, and a fat dark cylinder mic with a
# grille end and a metal ring, angled up at the streamer. Ore coordinates through O(); PLACE is printed.
#   blender -b --factory-startup --python tools\blender\props\treehouse_mic.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    from mathutils import Vector
    wood = R.part('wood', '#bcbcbc'); mic = R.part('mic', '#bcbcbc', mat='rubber'); grille = R.part('mesh', '#bcbcbc', mat='metal')
    ring = R.part('metal', '#bcbcbc')
    base, top, knuckle = (.58, .745, .62), (.58, 1.1, .62), (.48, .99, .5)
    wood.box(O(base[0] - .06, base[1], base[2] + .07), O(base[0] + .06, base[1] + .07, base[2] - .07), 'clamp', faces='lfrbt')
    wood.tube([(O(base[0], base[1] + .07, base[2]), .025, .025), (O(*top), .025, .025)], 'riser', n=4, rect=True, caps=(False, True), grain='v')
    for dy in (.03, -.03):   # twin boom bars
        wood.tube([(O(top[0], top[1] + dy, top[2]), .016, .016), (O(knuckle[0], knuckle[1] + dy, knuckle[2]), .016, .016)], 'boom', n=4, rect=True, caps=(False, False))
    wood.box(O(knuckle[0] - .04, knuckle[1] - .05, knuckle[2] + .04), O(knuckle[0] + .04, knuckle[1] + .05, knuckle[2] - .04), 'knuckle', faces='lfrbt')
    # mic: hangs below the knuckle, grille end pointing up-left at the face
    face = Vector(O(0, 1.2, 0)); back = Vector(O(.46, .86, .44)); d = (face - back).normalized()
    wood.tube([(O(knuckle[0], knuckle[1] - .05, knuckle[2]), .012, .012), (back + d * .06, .012, .012)], 'stem', n=4, caps=(False, False))
    mic.tube([(back, .045, .045), (back + d * .02, .055, .055), (back + d * .14, .055, .055)], 'body', n=6, caps=(True, False))
    ring.tube([(back + d * .14, .058, .058), (back + d * .16, .058, .058)], 'ring', n=6, caps=(False, False))
    grille.tube([(back + d * .16, .056, .056), (back + d * .24, .05, .05), (back + d * .26, .03, .03)], 'grille', n=6, caps=(False, True))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'mesh': c.grid(6, 3, .62, 1.12)
            elif part == 'wood': c.grad(1.08, .86)
            else: c.grad(1.1, .85)


prop('treehouse_mic', build, paint, tex=(64, 64), budget=(40, 160),
     describe='microphone on a wooden boom arm: block desk clamp, square riser, twin boom bars sloping down to a knuckle, fat cylinder mic with a metal ring and grille end',
     tags=['microphone', 'mic', 'boom', 'arm', 'wooden', 'desk', 'treehouse'], mount='surface')

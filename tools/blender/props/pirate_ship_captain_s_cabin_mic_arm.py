# Boom mic arm for the "pirate ship captain's cabin" room, drawn in Ore room coordinates through O(x, y, z): a brass
# desk clamp at the desk's right end, a wooden post rising to a brass elbow, a long wooden upper arm reaching in toward
# the seat, and a chunky studio mic (grille head, brass shock-mount ring) hanging at the end, aimed at the streamer's
# mouth. The item stands at the printed PLACE point so the model lands where it was drawn.
#   blender -b --factory-startup --python tools\blender\props\pirate_ship_captain_s_cabin_mic_arm.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *
from _forest_rough import made_for

NAME = 'pirate_ship_captain_s_cabin_mic_arm'
BASE = (1.3, .74, .72)       # clamp on the desk top, right end
ELBOW = (1.25, 1.32, .7)
MOUNT = (.9, 1.05, .6)
MIC = (.82, .92, .58)        # mic body centre
MOUTH = (0, 1.15, 0)


def build(R):
    w = R.part('wood', '#6a4020'); m = R.part('metal', '#c09040'); k = R.part('mic', '#3a3a3e'); g = R.part('mesh', '#8a8a90')
    from mathutils import Vector
    m.tube([(O(BASE[0], BASE[1], BASE[2]), .06, .06), (O(BASE[0], BASE[1] + .05, BASE[2]), .05, .05)], 'clamp', n=6, caps=(False, True))
    w.tube([(O(*BASE), .022, .022), (O(*ELBOW), .022, .022)], 'post', n=4, caps=(False, False))
    m.tube([(O(ELBOW[0], ELBOW[1], ELBOW[2] + .04), .04, .04), (O(ELBOW[0], ELBOW[1], ELBOW[2] - .04), .04, .04)], 'elbow', n=6, caps=(True, True))
    w.tube([(O(*ELBOW), .024, .02), (O(*MOUNT), .02, .018)], 'arm', n=4, caps=(False, False))
    w.tube([(O(*MOUNT), .012, .012), (O(MIC[0] + .02, MIC[1] + .06, MIC[2]), .012, .012)], 'hanger', n=3, caps=(False, False))
    # mic body along the aim line, grille head toward the mouth
    a = Vector(MIC); d = (Vector(MOUTH) - a).normalized()
    back, mid, head, tip = a - d * .1, a + d * .02, a + d * .1, a + d * .15
    k.tube([(O(*back), .042, .042), (O(*(back + d * .01)), .05, .05), (O(*mid), .05, .05)], 'body', n=6, caps=(True, False))
    g.tube([(O(*mid), .055, .055), (O(*head), .056, .056), (O(*tip), .03, .03)], 'grille', n=6, caps=(False, True))
    m.tube([(O(*(a - d * .03)), .068, .068), (O(*(a + d * .0)), .068, .068)], 'ring', n=6, caps=(False, False))
    placement(R)


def paint(T):
    for n in T.parts['wood']:
        q = T('wood', n)
        for x in (.25, .6, .85): q.vline(x, .85)
    for n in T.parts['metal']: T('metal', n).grad(1.15, .85)
    T('mic', 'body').grad(1.08, .85)
    g = T('mesh', 'grille'); g.grid(6, 3, .7, 1.1)


prop(NAME, build, paint, tex=(64, 64), budget=(50, 200),
     describe='boom microphone arm clamped to a desk: brass clamp, wooden post to a brass elbow, long wooden arm reaching in, chunky studio mic with a grille head in a brass ring',
     tags=['microphone', 'mic', 'boom arm', 'mic arm', 'pirate', 'ship', 'cabin', 'streamer', 'desk', 'surface'], mount='surface')
made_for(NAME, "pirate ship captain's cabin streaming room")

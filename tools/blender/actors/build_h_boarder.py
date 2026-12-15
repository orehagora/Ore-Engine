# h_boarder: skate / extreme-sports lead, an ORIGINAL skater, a teenage girl of about 16 (700-1000 triangles, one
# 256x128 sheet), no reference, no brand logos.
# Shape: a round skate helmet (part 'helmet' = swappable headwear) with two short bunches of hair sticking out below
# it at the back (parts 'bunch_L/R' under 'hair'), an oversized hoodie with the hood down behind the neck, baggy
# cargo shorts below the knee, chunky knee pads and elbow pads, high-top skate shoes, a skateboard carried upright in
# the left hand.
# Proportions: ~1.62 to the crown (helmet ~1.70), head .225, shoulders ~.36 (baggy), shorts hem ~.42, crotch ~.78.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_boarder', out('h_boarder'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, HOODIE, SHORTS, SHOE, HELM, PAD, DECK = '#e0b090', '#c06a3a', '#6a4a8a', '#5a5a48', '#3a3a3e', '#c8b030', '#2a2a2e', '#6a3a2a'

hips = K.part('hips', None, (0, 0, .86), uv='tube', color=SHORTS)
hips.tube([((0, 0, .75), .11, .088), ((0, 0, .83), .146, .104), ((0, 0, .91), .138, .098)], n=8, sq=.85, caps=(False, False))
# the oversized hoodie: wide and boxy, dropping below the hips
torso = K.part('torso', 'hips', (0, 0, .9), uv='frontback', color=HOODIE)
torso.tube([((0, -.006, .8), .17, .124), ((0, -.006, .9), .166, .122), ((0, -.012, 1.1), .172, .124),
            ((0, 0, 1.25), .18, .11), ((0, .012, 1.33), .08, .064)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.32), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.3), .036, .038), ((0, 0, 1.41), .033, .036)], n=6, caps=(False, False))
hd = K.part('hoodie_hood', 'torso', (0, .08, 1.32), uv='tube', color=HOODIE)
hd.tube([((-.09, .05, 1.32), .035, .03), ((0, .105, 1.375), .055, .045), ((.09, .05, 1.32), .035, .03)],
        n=4, caps=(True, True))

# --- head: teen girl, cheeky grin, freckles (paint); copper hair in two short bunches under a round skate helmet
K.head('neck', (0, -.038, 1.4), .225, style='real', woman=True, color=SKIN)
K.hair(front=.72, side=.34, back=.15, fringe=.18, side_len=.1, back_len=.06, thick=.14, lift=.06, clump=2, jitter=.5, sweep=.3, seed=3, color=HAIR)
for s, sx in (('L', 1), ('R', -1)):
    b0 = Vector(K.hair_point(140 * sx, .32, -.01))
    strand(K, 'bunch_' + s, 'hair', [b0, b0 + Vector((.03 * sx, .03, -.02)), b0 + Vector((.06 * sx, .05, -.06)), b0 + Vector((.075 * sx, .055, -.1))],
           [.028, .034, .024, 0], HAIR, n=5, flat=.85)
rr = [hring(K, 1.0, .03, .86), hring(K, .92, .032, 1.02), hring(K, .72, .03, 1.03), hring(K, .52, .026, 1.02), hring(K, .47, .024, 1.0)]
top = Vector(rr[0][0]) + Vector((0, 0, .004))
hm = K.part('helmet', 'head', K.hair_point(0, .9), uv='tube', color=HELM)
hm.tube([(tuple(top), 0, 0)] + rr, n=8, caps=(False, False))
cz = rr[-1][0][2]
for v in hm.verts:   # the rim rides up over the brow at the front
    if v.z < cz + .05:
        f = max(0, -(v.y - rr[-1][0][1]) / rr[-1][2]); v.z += .07 * f * f

# --- legs: baggy shorts below the knee, chunky knee pads, high-top shoes
leg(K, .076, .82, .45, .11, (.08, .086), (.084, .088), (.05, .054), (.044, .048), SHORTS, SKIN, SHOE, foot=(.048, .06, .25), splay=.012)
for v in K.parts['shin_L'].verts:   # the shorts' hem steps in to the bare shin
    if v.z > .4: v.x = .085 + (v.x - .085) * .7; v.y = -.01 + (v.y + .01) * .7
for v in K.parts['shin_L'].verts:   # high-top shoes: the ankle is wide
    if v.z < .16: v.x = .088 + (v.x - .088) * 1.15; v.y = .008 + (v.y - .008) * 1.15
kp = K.part('kneepad_L', 'shin_L', (.086, -.06, .42), uv='front', color=PAD, island=(8, 8))
kp.tube([((.086, -.04, .45), .05, .02), ((.088, -.06, .36), .05, .025)], n=5, caps=(True, True), up=(0, 1, 0))
arm(K, (.15, .01, 1.26), (.2, .016, 1.0), (.208, .006, .78), (.04, .048), (.06, .064), (.05, .052), (.046, .048),
    HOODIE, HOODIE, SKIN, cuff=(.05, .052), hand=1.02)
ep = K.part('elbowpad_L', 'forearm_L', (.2, .04, 1.0), uv='front', color=PAD, island=(8, 8))
ep.tube([((.2, .04, 1.04), .046, .02), ((.204, .055, .95), .046, .024)], n=5, caps=(True, True), up=(0, -1, 0))
mirror_limbs(K); K.mirror('kneepad_L', 'kneepad_R'); K.mirror('elbowpad_L', 'elbowpad_R')
# the skateboard, held upright by its edge in the left fist: a long flat deck with kicked-up ends
w = K.parts['hand_L'].pivot; c = Vector((w.x + .03, w.y - .01, w.z - .08))
dk = K.part('skateboard', 'hand_L', tuple(c), uv='side', color=DECK, island=(10, 30))
dk.tube([(tuple(c + Vector((0, .03, -.6))), .006, .07), (tuple(c + Vector((0, 0, -.5))), .006, .1), (tuple(c + Vector((0, 0, .18))), .006, .1),
         (tuple(c + Vector((0, .03, .26))), .006, .07)], n=4, caps=(True, True))

relaxed_pose(K, head=(2, -4, -8), arm_out=8, elbow=(14, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

# s_biker: FF8-class motorbike-racer streamer, a woman of about 28 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a full-face motorcycle helmet with the visor RAISED (part 'helmet' with children 'chinbar'
# and 'visor'), long hair falling out from under it at the back, one-piece racing leathers with a padded hump
# collar, shoulder and knee armour, racing boots.
# Proportions: ~1.68 to the crown (helmet ~1.76), head .225, shoulders ~.34, waist ~.22, crotch ~.83.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_biker', out('s_biker'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SUIT, HELM, VISOR, BOOT = '#d7a07c', '#4a2a1c', '#2a2a30', '#b02a2a', '#2a2a34', '#1e1e22'

hips = K.part('hips', None, (0, 0, .92), uv='tube', color=SUIT)
hips.tube([((0, 0, .8), .104, .084), ((0, 0, .88), .136, .096), ((0, 0, .965), .126, .09)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .96), uv='frontback', color=SUIT)
torso.tube([((0, -.002, .935), .13, .09), ((0, 0, 1.02), .112, .082), ((0, -.012, 1.18), .142, .104),
            ((0, .006, 1.325), .152, .094), ((0, .01, 1.395), .072, .056)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.385), uv='tube', color=SUIT)
neck.tube([((0, .01, 1.365), .04, .042), ((0, 0, 1.47), .035, .038)], n=6, caps=(False, False))
# the aero hump on the back of the leathers, behind the neck
hp = K.part('hump', 'torso', (0, .09, 1.3), uv='tube', color=SUIT)
hp.tube([((0, .07, 1.2), .05, .02), ((0, .1, 1.3), .07, .04), ((0, .085, 1.39), .05, .03), ((0, .06, 1.43), 0, 0)], n=6, caps=(True, False))

# --- head: young woman; long hair; full-face helmet open at the face, the visor flipped up over the forehead
K.head('neck', (0, -.038, 1.45), .225, style='real', woman=True, ears=False, color=SKIN)
# 26 Nov 2026: the shell stops at the jaw; the long hair is tapering 6-sided tubes (a back mass over the hump and a lock
# from each cheek) behind the shoulders, not the kit's flat curtain (side -.1, back -.35) that hung through them.
K.hair(front=.74, side=.12, back=.1, fringe=.1, side_len=.06, back_len=.06, flare=.0, clump=2, jitter=.5,
       thick=.13, sweep=.4, seed=3, color=HAIR)
hb = K.part('hair_back', 'hair', (0, .1, 1.55), uv='tube', color=HAIR, share='hair')
hb.tube([((0, .08, 1.6), .085, .05), ((0, .13, 1.5), .095, .045), ((0, .18, 1.38), .1, .035), ((0, .19, 1.25), .09, .03),
         ((0, .165, 1.13), 0, 0)], n=5, caps=(True, False))
for sx, side in ((1, 'L'), (-1, 'R')):
    lk = K.part('hair_lock_' + side, 'hair', (sx * .085, 0, 1.54), uv='tube', color=HAIR, share='hair')
    lk.tube([((sx * .09, .01, 1.52), .03, .04), ((sx * .125, .14, 1.31), .03, .028),
             ((sx * .1, .165, 1.2), 0, 0)], n=5, caps=(True, False))
def hring(t, o, k=1.0, dy=0.0):
    L, R, F, B = (Vector(K.hair_point(a, t, o)) for a in (90, -90, 0, 180))
    return ((L.x + R.x) / 2, (F.y + B.y) / 2 + dy, max(L.z, F.z, B.z)), (L.x - R.x) / 2 * k, (B.y - F.y) / 2 * k
hm = K.part('helmet', 'head', K.hair_point(0, .9), uv='tube', color=HELM)
rr = [hring(1.0, .05, .72), hring(.88, .056, 1.0), hring(.65, .06, 1.04), hring(.4, .06, 1.05, .004), hring(.14, .054, 1.0, .01)]
top = Vector(rr[0][0]) + Vector((0, 0, .01))
hm.tube([(tuple(top), 0, 0)] + rr, n=10, caps=(False, False), gap=([3, 4, 5], 3))
# the chin bar: a thick U across the front of the jaw, below the mouth
ch = K.part('chinbar', 'helmet', K.marks['mouth'], uv='tube', color=HELM)
m = Vector(K.marks['mouth']); cz = m.z - .03
L = Vector(K.hair_point(55, .16, .05)); R = Vector(K.hair_point(-55, .16, .05))
ch.tube([(tuple(L), .022, .03), (tuple(Vector((.04, m.y - .03, cz))), .022, .028), (tuple(Vector((0, m.y - .04, cz - .005))), .022, .028),
         (tuple(Vector((-.04, m.y - .03, cz))), .022, .028), (tuple(R), .022, .03)], n=6, caps=(False, False))
# the visor, flipped up: a curved plate lying over the top front of the helmet
vs = K.part('visor', 'helmet', K.hair_point(0, .95, .05), uv='front', color=VISOR)
row0 = [Vector(K.hair_point(a, .86, .068)) for a in (-70, -35, 0, 35, 70)]
row1 = [Vector(K.hair_point(a, .97, .072)) + Vector((0, .015, .01)) for a in (-70, -35, 0, 35, 70)]
for i in range(4): vs.face([row0[i], row0[i + 1], row1[i + 1], row1[i]])

# --- legs: leathers with knee sliders (a bulge at the knee), tall racing boots
leg(K, .074, .88, .48, .11, (.068, .072), (.052, .058), (.05, .054), (.042, .046), SUIT, BOOT, BOOT, foot=(.042, .05, .23), splay=.01)
for v in K.parts['thigh_L'].verts:
    if v.z < .55 and v.y < -.02: v.y -= .014  # knee armour bulge
arm(K, (.152, .01, 1.35), (.195, .016, 1.09), (.203, .006, .87), (.032, .042), (.05, .054), (.04, .042), (.032, .035),
    SUIT, SUIT, '#2a2a2e', cuff=(.04, .042), hand=1.05)
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, -8), arm_out=5, elbow=(16, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

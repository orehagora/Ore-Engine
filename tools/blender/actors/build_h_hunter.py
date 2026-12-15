# h_hunter: sci-fi shooter lead, an ORIGINAL bounty hunter in a sealed suit, a tall lean woman (700-1000 triangles,
# one 256x128 sheet), no reference, no emblem.
# Shape: a sealed egg-shaped helmet (part 'helmet' = swappable headwear) with a big dark oval faceplate (child
# 'faceplate') and two swept-back fins over the ears; a close-fitting armoured suit with a raised collar ring, a
# ragged half-cloak hanging from the left shoulder down to the knee, a gun belt with a holster on the right thigh,
# armoured shins and tall boots. A short hidden hair bob under the helmet and a face for swapping.
# Proportions: ~1.74 to the crown (helmet ~1.82), head .225, shoulders ~.36, crotch ~.88.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_hunter', out('h_hunter'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SUIT, PLATE, HELM, PLATE2, CLOAK, BELT = '#a87050', '#3a2418', '#2a2a30', '#8a4a3a', '#c8bca4', '#1a2a30', '#6a5a48', '#4a3424'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=SUIT)
hips.tube([((0, 0, .85), .108, .088), ((0, 0, .93), .14, .1), ((0, 0, 1.01), .13, .094)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=PLATE)
torso.tube([((0, -.002, .98), .134, .096), ((0, 0, 1.07), .118, .088), ((0, -.016, 1.23), .15, .112),
            ((0, .004, 1.37), .16, .1), ((0, .01, 1.44), .076, .06)], n=8, sq=.82, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.43), uv='tube', color=SUIT)
neck.tube([((0, .01, 1.41), .04, .042), ((0, 0, 1.52), .036, .038)], n=6, caps=(False, False))
cr = K.part('collar', 'torso', (0, .008, 1.43), uv='tube', color=PLATE)
cr.tube([((0, .01, 1.4), .1, .084), ((0, .012, 1.47), .07, .062)], n=8, caps=(False, False))
# gun belt slung low on the hips with a holster on the right thigh
bt = K.part('gunbelt', 'hips', (0, 0, .92), uv='tube', color=BELT)
bt.tube([((0, .004, .96), .142, .104), ((.0, .0, .9), .15, .108)], n=8, caps=(False, False))
# a half-cloak hanging from the left shoulder down the back and left side to the knee
ck = K.part('cloak', 'torso', (.08, .04, 1.42), uv='back', color=CLOAK)
ck.tube([((.06, .02, 1.45), .13, .1), ((.08, .04, 1.36), .2, .14), ((.07, .08, .95), .23, .16, [1.04, 1, 1, 1, 1, 1, 1, 1.04]),
         ((.06, .12, .55), .25, .18, [1.08, 1, .96, 1, 1, 1, .96, 1.08])], n=8, sq=.9, caps=(False, False), gap=([2, 3, 4, 5, 6], 0))
for v in ck.verts:
    if v.z < 1.4: v.y = max(v.y, .03 + (1.4 - v.z) * .05)
    if v.z < .6: v.z += .02 * math.sin(v.x * 50)

# --- head: short bob (hidden) and a sealed egg-shaped helmet with a dark oval faceplate and two swept fins
K.head('neck', (0, -.038, 1.515), .225, style='real', woman=True, ears=False, color=SKIN)
K.hair(front=.7, side=.25, back=.2, fringe=.12, side_len=.03, back_len=0, thick=.13, lift=.05, jitter=0, curl=.3, seed=2, color=HAIR)
rr = [hring(K, 1.0, .035, .5), hring(K, .9, .046, .96), hring(K, .66, .052, 1.04), hring(K, .38, .05, 1.02, -.006),
      hring(K, .08, .04, .9, -.012)]
top = Vector(rr[0][0]) + Vector((0, .01, .04))
low = (rr[-1][0][0], rr[-1][0][1] + .02, rr[-1][0][2] - .06)
hm = K.part('helmet', 'head', K.hair_point(0, .9), uv='tube', color=HELM)
hm.tube([(tuple(top), 0, 0)] + rr + [(low, .085, .09)], n=8, caps=(False, False))
for v in hm.verts:   # the face (nose) sticks out past the hair outline: the helmet's front bulges forward over it
    if v.y < -.06 and v.z < top.z - .06: v.y -= .035
def vpt(a, t, extra=0.0):   # a point just proud of the helmet shell
    ctr = Vector(hring(K, t, .05)[0]); p = Vector(K.hair_point(a, t, .05)); q = ctr + (p - ctr) * (1.2 + extra); q.z = p.z; q.y -= .045 * max(0, -q.y - .02) / .08; return q
fp = K.part('faceplate', 'helmet', K.hair_point(0, .5, .06), uv='front', color=PLATE2)
ring = []
for a in range(8):
    t = 2 * math.pi * a / 8
    ring.append((math.sin(t) * 60, .48 + .3 * math.cos(t)))
pts = [vpt(y, h) for y, h in ring]
c = vpt(0, .48, .03)
for i in range(8): fp.face([c, pts[i], pts[(i + 1) % 8]])
for sx in (1, -1):    # the fins over the ears, swept back
    f0 = Vector(K.hair_point(95 * sx, .55, .045))
    hm.tube([(tuple(f0), .012, .05), (tuple(f0 + Vector((.02 * sx, .07, .03))), .01, .035), (tuple(f0 + Vector((.025 * sx, .13, .06))), 0, 0)], n=4, caps=(True, False))

leg(K, .078, .92, .5, .1, (.07, .076), (.056, .06), (.054, .058), (.046, .05), SUIT, PLATE, PLATE, foot=(.046, .052, .25), splay=.01)
for v in K.parts['shin_L'].verts:   # armoured shin guard: the front stands out
    if v.y < -.02 and v.z > .15: v.y -= .012
arm(K, (.165, .01, 1.4), (.21, .016, 1.13), (.22, .006, .9), (.034, .044), (.052, .056), (.046, .048), (.038, .04),
    SUIT, PLATE, SUIT, cuff=(.05, .052), hand=1.08)
mirror_limbs(K)
hs = K.part('holster', 'thigh_R', (-.12, -.01, .84), uv='side', color=BELT, island=(10, 12))
hs.tube([((-.165, -.01, .9), .022, .04), ((-.172, -.01, .78), .024, .045), ((-.172, -.005, .7), .018, .035)], n=4, sq=.6, caps=(True, True))
hs.tube([((-.168, -.03, .9), .014, .014), ((-.166, -.045, .95), .014, .018)], n=4, caps=(False, True))   # the grip

relaxed_pose(K, head=(2, -4, -8), arm_out=8, elbow=(14, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

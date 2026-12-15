# h_soldier: modern military shooter lead, an ORIGINAL infantry soldier, a woman of about 30 (700-1000 triangles,
# one 256x128 sheet), no reference, no insignia text.
# Shape: a rounded combat helmet with a flared rim (part 'helmet' = swappable headwear) with a ponytail hanging out
# under it at the back (part 'ponytail' under 'hair'), loose camouflage fatigues, a boxy plate-carrier vest with three
# magazine pouches on the front, knee pads, gloves and combat boots.
# Proportions: ~1.68 to the crown (helmet ~1.74), head .225, shoulders ~.36, vest to the belt, crotch ~.84.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_soldier', out('h_soldier'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, CAMO, VEST, HELM, BOOT, GLOVE, PAD = '#c08a62', '#2a2220', '#6a6a4a', '#8a7a5a', '#5a5e44', '#3a3028', '#3a3a34', '#4a4a3a'

hips = K.part('hips', None, (0, 0, .92), uv='tube', color=CAMO)
hips.tube([((0, 0, .8), .108, .088), ((0, 0, .88), .142, .1), ((0, 0, .965), .132, .094)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .96), uv='frontback', color=CAMO)
torso.tube([((0, -.002, .935), .136, .094), ((0, 0, 1.02), .118, .086), ((0, -.012, 1.18), .146, .106),
            ((0, .006, 1.325), .156, .096), ((0, .01, 1.395), .074, .058)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.385), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.365), .038, .04), ((0, 0, 1.47), .034, .037)], n=6, caps=(False, False))
# the plate carrier: a boxy vest from the belt to the chest, open at the neck, three pouches across the front
vs = K.part('vest', 'torso', (0, 0, 1.15), uv='frontback', color=VEST)
vs.tube([((0, -.004, .98), .15, .112), ((0, -.014, 1.15), .16, .124), ((0, 0, 1.33), .155, .108)], n=8, sq=.7, caps=(False, False))
for x in (-.075, 0, .075):
    vs.tube([((x, -.13, 1.07), .033, .045), ((x, -.178, 1.07), .03, .042)], n=4, sq=.6, up=(0, 0, 1), caps=(False, True))

# --- head: woman of about 30, calm and alert; hair pulled back into a ponytail under the helmet
K.head('neck', (0, -.038, 1.45), .225, style='real', woman=True, color=SKIN)
K.hair(front=.84, side=.5, back=.3, fringe=0, side_len=0, back_len=0, thick=.13, lift=.06, seed=2, color=HAIR)
p0 = Vector(K.hair_point(180, .42, -.01))
strand(K, 'ponytail', 'hair', [p0, p0 + Vector((0, .05, -.03)), p0 + Vector((0, .07, -.11)), p0 + Vector((.005, .06, -.2)), p0 + Vector((.008, .05, -.27))],
       [.034, .04, .032, .018, 0], HAIR, n=6, flat=.8)
# a modern combat helmet: a tight dome, the rim hugging the skull (no flare), above the brow at the front,
# cut lower over the ears and the nape
rr = [hring(K, 1.0, .03, .72), hring(K, .92, .032, 1.0), hring(K, .8, .032, 1.03), hring(K, .7, .03, 1.02), hring(K, .63, .026, .99)]
top = Vector(rr[0][0]) + Vector((0, 0, .03))
hm = K.part('helmet', 'head', K.hair_point(0, .9), uv='tube', color=HELM)
hm.tube([(tuple(top), 0, 0)] + rr, n=10, caps=(False, False))
cz = rr[-1][0][2]
for v in hm.verts:   # only the rim ring: front stays above the brow, sides and back drop over the ears and nape
    if v.z < cz + .005:
        f = max(0, -(v.y - rr[-1][0][1]) / rr[-1][2]); v.z -= .045 * (1 - f)

leg(K, .076, .87, .48, .11, (.074, .078), (.058, .062), (.056, .06), (.05, .054), CAMO, CAMO, BOOT, foot=(.046, .054, .24), splay=.01, hem=(.058, .062))
for v in K.parts['shin_L'].verts:   # knee pad at the front
    if v.z > .44 and v.y < -.02: v.y -= .016
arm(K, (.156, .01, 1.35), (.2, .016, 1.09), (.208, .006, .87), (.034, .044), (.054, .058), (.046, .048), (.036, .038),
    CAMO, CAMO, GLOVE, cuff=(.046, .048), hand=1.06)
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, -8), arm_out=8, elbow=(16, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

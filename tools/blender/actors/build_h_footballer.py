# h_footballer: sports-game lead, an ORIGINAL football (soccer) player, an athletic young Black man of about 20
# (700-1000 triangles, one 256x128 sheet), no reference, no club badge or sponsor, a plain number on the back.
# Shape: short twisted hair standing up in small tufts (part 'hair'), a thin elastic hairband (part 'hairband' =
# swappable headwear), a short-sleeved jersey with a V collar, loose shorts, long socks pulled up over shin pads,
# studded boots, a thin wristband.
# Proportions: ~1.80 to the crown, head .235, shoulders ~.44, waist ~.30, shorts hem ~.70, crotch ~.88.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_footballer', out('h_footballer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SHIRT, SHORTS, SOCK, BOOT, BAND = '#5a3824', '#141010', '#2a7a5a', '#e0ddd0', '#2a7a5a', '#1e1e22', '#d8d0c0'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=SHORTS)
hips.tube([((0, 0, .86), .114, .092), ((0, 0, .94), .152, .106), ((0, 0, 1.02), .142, .1)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.01), uv='frontback', color=SHIRT)
torso.tube([((0, -.004, .98), .15, .106), ((0, -.002, 1.07), .138, .1), ((0, -.018, 1.24), .18, .124),
            ((0, -.002, 1.38), .195, .116), ((0, .012, 1.45), .095, .074)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.44), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.42), .046, .046), ((0, 0, 1.53), .042, .045)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .01, 1.44), uv='tube', color=SHIRT)
col.tube([((0, .012, 1.42), .072, .062), ((0, .014, 1.455), .066, .058)], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.03: v.z -= .035 * min(1, (-v.y - .03) / .03)

# --- head: young, keen, smiling; short twists standing up in tufts and a thin hairband
K.head('neck', (0, -.044, 1.53), .235, width=.235 * .72, style='real', nose=1.1, color=SKIN)
K.hair(front=.8, side=.55, back=.25, fringe=.04, side_len=.02, back_len=.04, thick=.2, lift=.12, clump=2, jitter=.5, crop=.8, seed=5, color=HAIR)
for yaw, h in ((0, .92), (40, .9), (-40, .9), (80, .82), (-80, .82), (130, .86), (-130, .86), (180, .84), (0, 1.0), (90, .98), (-90, .98), (180, .98)):
    K.hair_spike(yaw, h, .035, (0, 0, .015))
rr = [hring(K, .76, .02, 1.04), hring(K, .79, .022, 1.04)]
hb = K.part('hairband', 'head', rr[0][0], uv='tube', color=BAND, island=(10, 3))
hb.tube(rr, n=10, caps=(False, False))

leg(K, .088, .94, .53, .1, (.084, .09), (.06, .064), (.062, .068), (.044, .048), SHORTS, SOCK, BOOT, foot=(.044, .048, .26), splay=.014)
th = K.parts['thigh_L']; th.verts.clear(); th.faces.clear(); th._key.clear()   # rebuilt: loose shorts to mid-thigh, bare thigh below
th.tube([((.088, 0, .94), .084, .09), ((.092, -.004, .74), .094, .098), ((.093, -.005, .725), .066, .07), ((.1, -.01, .53), .058, .06)],
        n=6, caps=(False, False))
for v in K.parts['shin_L'].verts:     # the shin pad under the sock pushes the front out
    if v.y < -.02 and .2 < v.z < .48: v.y -= .01
arm(K, (.205, .012, 1.42), (.262, .02, 1.14), (.274, .008, .91), (.04, .052), (.058, .062), (.046, .048), (.036, .038),
    SHIRT, SKIN, SKIN, hand=1.12, sleeve_end=1.24)
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, -8), arm_out=10, elbow=(16, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

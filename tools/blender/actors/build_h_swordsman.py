# h_swordsman: fantasy RPG lead, an ORIGINAL wandering swordsman, a lean dark-skinned man of about 25
# (700-1000 triangles, one 256x128 sheet), no reference.
# Shape: black hair standing up in swept-back spikes, a high standing collar, a long open coat flaring to the knees,
# wrapped forearms, a broad two-handed sword slung diagonally across the back (hilt over the right shoulder),
# loose trousers tucked into tall boots.
# Proportions: ~1.80 to the crown (spikes ~1.88), head .235, shoulders ~.44, coat hem ~.50, crotch ~.88.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_swordsman', out('h_swordsman'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, COAT, SHIRT, PANTS, BOOT, WRAP, STEEL, GRIP = '#8a5a3c', '#221e1e', '#3e5040', '#2e2c30', '#8a7a5a', '#3a2a20', '#b8a888', '#9aa0a8', '#4a3020'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=PANTS, island=(12, 10))
hips.tube([((0, 0, .86), .112, .09), ((0, 0, .97), .146, .1)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=COAT)
torso.tube([((0, -.004, .99), .15, .106), ((0, -.002, 1.08), .142, .1), ((0, -.02, 1.26), .19, .13),
            ((0, -.004, 1.4), .205, .12), ((0, .012, 1.47), .1, .078)], n=8, sq=.84, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.46), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.44), .045, .046), ((0, 0, 1.55), .041, .044)], n=6, caps=(False, False))
# a high standing collar, open at the throat
col = K.part('collar', 'torso', (0, .01, 1.46), uv='tube', color=COAT)
col.tube([((0, .012, 1.44), .082, .074), ((0, .016, 1.53), .078, .07, [1, 1.05, 1.08, .9, .9, 1.08, 1.05, 1])], n=8, caps=(False, False), gap=([3, 4], 0))
# the coat's skirt: from the waist, open at the front, flaring to the knees and swinging out behind
ct = K.part('coat', 'hips', (0, 0, 1.0), uv='tube', color=COAT)
ct.tube([((0, -.002, 1.0), .156, .11), ((0, .004, .86), .19, .13), ((0, .02, .5), .235, .17, [1.05, 1.02, 1, .96, .96, 1, 1.02, 1.05])],
        n=8, sq=.86, caps=(False, False), gap=([3, 4], 0))
for v in ct.verts:
    if v.z < .55: v.z += .015 * math.sin(v.x * 25 + 1)

# --- head: lean young face; black hair swept back into short spikes
K.head('neck', (0, -.044, 1.545), .235, width=.235 * .72, style='real', jaw=1.05, color=SKIN)
K.hair(front=.76, side=.45, back=.18, fringe=.14, side_len=.08, back_len=.12, thick=.2, lift=.1, clump=2, jitter=.6,
       sweep=.25, crop=.6, seed=3, color=HAIR)
for yaw, h, ln in ((180, .72, .065), (150, .8, .06), (210, .8, .06), (125, .68, .045), (235, .68, .045), (180, .92, .05)):
    K.hair_spike(yaw, h, ln, (0, .05, .015 if h > .8 else -.01))

# --- the broad sword on the back: blade from low on the left hip up to a hilt over the right shoulder
sw = K.part('sword', 'torso', (0, .13, 1.2), uv='front', color=STEEL, island=(14, 40))
d = Vector((-.34, 0, .92)).normalized(); s = Vector((d.z, 0, -d.x))  # along the blade, across the blade
g = Vector((-.15, .15, 1.48))                                        # the crossguard's centre
tip = g - d * 1.0
sw.tube([(tuple(g), .058, .009), (tuple(g - d * .75), .056, .009), (tuple(tip + d * .07), .03, .006), (tuple(tip), 0, 0)], n=4, caps=(True, False), up=(0, 1, 0))
hl = K.part('sword_hilt', 'sword', tuple(g), uv='tube', color=GRIP)
hl.tube([(tuple(g - s * .09), .018, .02), (tuple(g + s * .09), .018, .02)], n=4, caps=(True, True), rect=(0, 0, 1, .3))
hl.tube([(tuple(g), .016, .016), (tuple(g + d * .2), .015, .015), (tuple(g + d * .22), .024, .024), (tuple(g + d * .245), 0, 0)], n=5, caps=(False, False), rect=(0, .3, 1, 1))

leg(K, .09, .96, .54, .1, (.084, .09), (.066, .07), (.064, .07), (.054, .058), PANTS, BOOT, BOOT, foot=(.048, .052, .26))
arm(K, (.2, .012, 1.43), (.258, .02, 1.15), (.27, .008, .92), (.04, .052), (.058, .064), (.05, .054), (.04, .043),
    COAT, WRAP, SKIN, cuff=(.046, .048), hand=1.12)
mirror_limbs(K)

relaxed_pose(K, head=(3, -3, -8), arm_out=8, elbow=(12, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

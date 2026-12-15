# h_explorer: action-adventure lead, an ORIGINAL veteran treasure hunter, a weathered man of about 55 with a short
# grey beard (700-1000 triangles, one 256x128 sheet), no reference.
# Shape: a domed sun helmet with a narrow brim all round (K.hat 'brim' = swappable headwear), short grey hair, a
# shirt with the sleeves rolled to the elbow under an open many-pocketed field vest, cargo trousers bloused into tall
# lace-up boots, a fat canvas satchel on the left hip on a cross-body strap (painted), a coiled rope on the right hip.
# Proportions: ~1.76 to the crown (helmet ~1.86), head .24, shoulders ~.44, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_explorer', out('h_explorer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SHIRT, VEST, PANTS, BOOT, HAT, BAG, ROPE = '#b07a50', '#9a948c', '#b8a888', '#6a5a3a', '#7a6a4a', '#4a3020', '#c8b890', '#5a4a30', '#a08a5a'

hips = K.part('hips', None, (0, 0, .95), uv='tube', color=PANTS)
hips.tube([((0, 0, .84), .114, .092), ((0, 0, .92), .154, .108), ((0, 0, 1.0), .148, .104)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .99), uv='frontback', color=VEST)
torso.tube([((0, -.004, .96), .152, .108), ((0, -.006, 1.05), .148, .108), ((0, -.016, 1.21), .182, .126),
            ((0, .002, 1.36), .194, .116), ((0, .012, 1.44), .096, .076)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.43), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.41), .046, .047), ((0, 0, 1.52), .042, .045)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .01, 1.43), uv='tube', color=SHIRT)
col.tube([((0, .012, 1.41), .066, .062), ((0, .016, 1.46), .074, .066, [1, 1.05, 1.08, .8, .8, 1.08, 1.05, 1])], n=8, caps=(False, False), gap=([3, 4], 0))
for v in col.verts:
    if v.y < -.03: v.z -= .025
# the satchel on the left hip and a coiled rope on the right hip
sb = K.part('satchel', 'torso', (.18, -.02, .9), uv='tube', color=BAG)
sb.tube([((.185, -.02, .8), .045, .11), ((.198, -.02, .9), .052, .12), ((.19, -.02, .98), .046, .11)], n=4, sq=.55, caps=(True, True))
rp = K.part('rope', 'hips', (-.17, 0, .88), uv='tube', color=ROPE, island=(12, 6))
ring = [(-.17 - .015 * math.cos(math.radians(a)), .065 * math.sin(math.radians(a)), .86 + .075 * math.cos(math.radians(a)) * .9) for a in range(0, 360, 45)]
rp.loft([[Vector(p) + Vector((dx, 0, dz)) for p in ring] for dx, dz in ((-.012, 0), (.012, .01))], caps=(False, False))

# --- head: weathered old face, deep-set eyes, crow's feet, short grey beard (paint); domed sun helmet
K.head('neck', (0, -.046, 1.52), .24, style='real', jaw=1.1, nose=1.3, color=SKIN)
K.hair(front=.74, side=.45, back=.18, fringe=.08, side_len=.08, back_len=.08, thick=.15, lift=.07, clump=2, jitter=.5,
       crop=1, recede=.4, seed=3, color=HAIR)
K.hat('brim', sit=.74, height=.6, brim=.28, n=10, color=HAT)

leg(K, .088, .92, .52, .1, (.084, .088), (.068, .072), (.06, .064), (.054, .058), PANTS, BOOT, BOOT, foot=(.05, .056, .27))
for v in K.parts['thigh_L'].verts:    # cargo trousers: the knee bunches out a little where they blouse
    if v.z < .6: v.x = .095 + (v.x - .095) * 1.08
arm(K, (.205, .012, 1.41), (.262, .02, 1.13), (.274, .008, .9), (.04, .052), (.058, .064), (.05, .054), (.04, .043),
    SHIRT, SKIN, SKIN, hand=1.14)
for v in K.parts['forearm_L'].verts:  # the rolled sleeve stands out as a roll at the elbow
    if v.z > 1.11: v.x = .262 + (v.x - .262) * 1.25; v.y = .02 + (v.y - .02) * 1.25
mirror_limbs(K)

relaxed_pose(K, head=(4, -3, -8), arm_out=8, elbow=(14, 24))
K.face_yaw = -12; K.face_pitch = -2
K.finish(render=not os.environ.get('S_NORENDER'))

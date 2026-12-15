# s_afro: FF8-class streamer in a tracksuit, a man of about 28 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a big round afro, a bandana tied round it as a headband (headwear part 'bandana' with two
# knot tails at the back), a zip-up track jacket with a stand-up collar and stripes down the sleeves, track pants
# with side stripes, trainers.
# Proportions: ~1.78 to the crown (afro top ~1.88), head .235, shoulders ~.42, jacket hem ~.97 with a ribbed band.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_afro', out('s_afro'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TRACK, BAND, SHOE = '#7a4e34', '#1e1a18', '#2a4a8a', '#a82a2a', '#dcd8d0'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=TRACK)
hips.tube([((0, 0, .85), .11, .09), ((0, 0, .93), .15, .104), ((0, 0, 1.01), .142, .098)], n=8, sq=.85, caps=(False, False))
# track jacket: elastic band at the hem, roomy chest, broad shoulders
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=TRACK)
torso.tube([((0, -.004, .95), .148, .104), ((0, -.004, .985), .154, .108), ((0, -.008, 1.1), .16, .112),
            ((0, -.012, 1.27), .195, .132), ((0, .008, 1.41), .2, .118), ((0, .012, 1.475), .1, .076)], n=8, sq=.86, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.465), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.445), .05, .05), ((0, 0, 1.545), .045, .048)], n=6, caps=(False, False))
# stand-up collar, zipped part way: a short ring standing round the neck, a little open at the front
col = K.part('collar', 'torso', (0, .01, 1.46), uv='tube', color=TRACK)
col.tube([((0, .012, 1.445), .078, .07, [1, 1, 1, .92, .92, 1, 1, 1]), ((0, .012, 1.51), .074, .068, [1, 1, 1, .85, .85, 1, 1, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.04 and v.z > 1.48: v.z -= .025

# --- head: a broad friendly face; a big round afro
K.head('neck', (0, -.044, 1.52), .235, style='real', jaw=1.05, nose=1.15, ears=False, color=SKIN)
# the afro: a big ball of hair built ring by ring round the skull (K.hair's shell hangs straight at the sides, which
# reads as a bob): each column runs from the top of the ball down to the hairline on the skull at that angle
H = .235; C = Vector(K._hp['c']) + Vector((0, .012, .045)); RX, RY, RZ = .165, .172, .158
surf = K._hp['surf']
YAWS = [i * 30 for i in range(12)]
def hairline(yaw):
    c = math.cos(math.radians(yaw)); return .45 + .37 * max(c, 0) - .2 * max(-c, 0)
def ball(yaw, f, k=1.0):
    y = math.radians(yaw); c = math.cos(y)
    pm = math.radians(58 + 55 * (1 - c) / 2 + 20 * max(-c, 0))   # how far down the ball goes: front 58, side ~85, back ~133 degrees
    ph = pm * f
    return C + Vector((math.sin(y) * math.sin(ph) * RX * k, -math.cos(y) * math.sin(ph) * RY * k, math.cos(ph) * RZ * k))
def foot(yaw):
    return Vector(surf(math.pi - math.radians(yaw), hairline(yaw), .004, 0))
hr = K.part('hair', 'head', tuple(C), uv='tube', color=HAIR, density=1.3)
rings = [[ball(a, f) for a in YAWS] for f in (.18, .42, .66, .88)]
rings.append([ball(a, 1.0) * .5 + foot(a) * .5 for a in YAWS])
rings.append([foot(a) for a in YAWS])
hr.loft(rings, caps=(True, False))
# the bandana: a band round the ball just above the hairline, knotted at the back with two short tails
bn = K.part('bandana', 'head', tuple(ball(180, .6)), uv='tube', color=BAND)
bn.loft([[ball(a, .62, 1.025) for a in YAWS], [ball(a, .74, 1.03) for a in YAWS], [ball(a, .86, 1.025) for a in YAWS]], caps=(False, False))
k0 = ball(180, .74, 1.05)
bn.tube([(tuple(k0), .016, .016), (tuple(k0 + Vector((.03, .05, -.06))), .02, .006), (tuple(k0 + Vector((.04, .06, -.11))), 0, 0)], n=4, caps=(True, False))
bn.tube([(tuple(k0), .016, .016), (tuple(k0 + Vector((-.025, .055, -.05))), .02, .006), (tuple(k0 + Vector((-.035, .07, -.09))), 0, 0)], n=4, caps=(True, False))

# --- legs: loose track pants narrowing to an elastic ankle cuff, chunky trainers
leg(K, .088, .94, .53, .11, (.082, .088), (.062, .066), (.062, .068), (.046, .05), TRACK, TRACK, SHOE,
    foot=(.052, .055, .25))
# --- arms: roomy sleeves, elastic cuffs
arm(K, (.2, .012, 1.43), (.262, .02, 1.15), (.274, .008, .92), (.038, .052), (.058, .064), (.054, .058), (.04, .044),
    TRACK, TRACK, SKIN, cuff=(.044, .048), hand=1.12)
mirror_limbs(K)

relaxed_pose(K, head=(3, -4, 8), arm_out=3, elbow=(18, 26))
K.face_yaw = 14
K.finish(render=not os.environ.get('S_NORENDER'))

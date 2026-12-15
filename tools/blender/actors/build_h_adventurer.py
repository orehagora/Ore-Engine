# h_adventurer: fantasy-adventure lead, an ORIGINAL young sword-and-shield hero, a young woman of about 18
# (700-1000 triangles, one 256x128 sheet), no reference.
# Shape: a chin-length bob under a cloth headband (part 'headband' = swappable headwear), a belted knee-length tunic
# that flares over leggings, a round wooden shield slung on the back, a short sword in its scabbard at the left hip,
# leather bracers and turned-down boot cuffs.
# Proportions: ~1.66 to the crown, head .225, shoulders ~.34, tunic hem ~.72, crotch ~.82.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_adventurer', out('h_adventurer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TUNIC, SHIRT, LEGS, BOOT, BAND, WOOD, LEATHER = '#c99470', '#5a3420', '#8a3a2a', '#c8b890', '#4a4440', '#7a5434', '#3a6a5a', '#8a6a40', '#5a3a22'

hips = K.part('hips', None, (0, 0, .9), uv='tube', color=LEGS, island=(12, 10))
hips.tube([((0, 0, .8), .104, .084), ((0, 0, .9), .134, .096)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .96), uv='frontback', color=TUNIC)
torso.tube([((0, -.002, .93), .136, .098), ((0, 0, 1.02), .114, .084), ((0, -.012, 1.18), .142, .104),
            ((0, .006, 1.325), .152, .094), ((0, .01, 1.395), .072, .056)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.385), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.365), .038, .04), ((0, 0, 1.47), .034, .037)], n=6, caps=(False, False))
# tunic skirt: starts just inside the waist, flares over the hips to an uneven hem above the knee
tn = K.part('tunic', 'hips', (0, 0, .96), uv='tube', color=TUNIC)
tn.tube([((0, -.002, .975), .14, .1), ((0, 0, .87), .175, .128), ((0, -.006, .72), .205, .152, [1, 1.03, 1, .97, 1, 1.03, 1, .97])],
        n=8, sq=.85, caps=(False, False), gap=([3, 4], 1))
for v in tn.verts:
    if v.z < .75: v.z += .012 * math.sin(v.x * 30 + v.y * 20)

# --- head: young woman; chin-length bob with a short fringe; a cloth headband over it
K.head('neck', (0, -.038, 1.45), .225, style='real', woman=True, color=SKIN)
K.hair(front=.7, side=.2, back=.1, fringe=.14, side_len=.1, back_len=.08, thick=.15, lift=.07, clump=2, jitter=.25,
       curl=.4, seed=3, color=HAIR)
rr = [hring(K, .73, .004, 1.0), hring(K, .8, .006, 1.0)]
hb = K.part('headband', 'head', rr[0][0], uv='tube', color=BAND)
hb.tube(rr, n=10, caps=(False, False))

# --- round wooden shield slung on the back (a shallow dome facing back), tilted along its strap
sh = K.part('shield', 'torso', (0, .12, 1.16), uv='back', color=WOOD)
sh.tube([((0, .105, 1.16), .19, .19), ((0, .12, 1.16), .2, .2), ((0, .15, 1.16), .14, .14), ((0, .17, 1.16), .05, .05), ((0, .175, 1.16), 0, 0)],
        n=10, up=(0, 0, 1), caps=(True, False))
# --- short sword in its scabbard on the left hip, hilt forward
sw = K.part('sword', 'hips', (.15, 0, .9), uv='side', color=LEATHER, island=(10, 14))
sw.tube([((.165, -.045, .99), .016, .016), ((.168, -.015, .94), .024, .012), ((.18, .06, .74), .022, .01), ((.186, .1, .64), 0, 0)], n=4, caps=(True, False))
sw.tube([((.162, -.075, 1.04), .012, .012), ((.164, -.05, 1.0), .012, .012)], n=4, caps=(True, True))     # grip
sw.tube([((.162, -.05, .995), .05, .012), ((.164, -.04, .99), .05, .012)], n=4, caps=(True, True))       # crossguard

leg(K, .074, .88, .48, .11, (.068, .072), (.052, .058), (.05, .054), (.042, .046), LEGS, BOOT, BOOT, foot=(.042, .05, .23), splay=.01)
for v in K.parts['shin_L'].verts:   # the turned-down boot cuff steps out just below the knee
    if .4 < v.z < .47: v.x = .081 + (v.x - .081) * 1.18; v.y = -.004 + (v.y + .004) * 1.18
arm(K, (.152, .01, 1.35), (.195, .016, 1.09), (.203, .006, .87), (.032, .042), (.05, .054), (.042, .044), (.034, .036),
    SHIRT, LEATHER, LEATHER, cuff=(.042, .044), hand=1.05)
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, -8), arm_out=6, elbow=(16, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

# s_hero: FF8-class superhero streamer, an original caped hero, a strapping man of about 30 (700-1000 triangles,
# one 256x128 sheet), no reference, no emblem.
# New for the library: a big quiff (swept up and forward from the forehead, short sides), a square heroic jaw,
# a superhero-style bodysuit (muscle shapes and panel seams painted, a plain belt, no emblem), a long cape hanging
# from the shoulders to the calves, tall boots and gauntlet gloves.
# Proportions: ~1.85 to the crown (quiff ~1.92), head .24, shoulders ~.50, waist ~.30, crotch ~.90, cape hem ~.38.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_hero', out('s_hero'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SUIT, CAPE, BOOT = '#c99470', '#2a2420', '#2a4a8a', '#a82a2a', '#a82a2a'

hips = K.part('hips', None, (0, 0, 1.0), uv='tube', color=SUIT)
hips.tube([((0, 0, .87), .112, .09), ((0, 0, .96), .152, .104), ((0, 0, 1.05), .146, .1)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.04), uv='frontback', color=SUIT)
torso.tube([((0, -.004, 1.01), .152, .104), ((0, -.002, 1.1), .148, .102), ((0, -.024, 1.28), .22, .144),
            ((0, -.006, 1.40), .228, .134), ((0, .012, 1.48), .15, .1), ((0, .014, 1.535), .085, .07)], n=8, sq=.82, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.51), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.5), .066, .064), ((0, 0, 1.59), .058, .058)], n=6, caps=(False, False))
# the cape: fastened round the shoulders, hanging down the back to the calves, open at the front, flaring out
cp = K.part('cape', 'torso', (0, .06, 1.46), uv='back', color=CAPE)
cp.tube([((0, .02, 1.47), .17, .12, [1, 1, 1, .9, .9, 1, 1, 1]), ((0, .04, 1.4), .25, .15), ((0, .1, .95), .3, .17, [1.05, 1.02, 1, 1, 1, 1, 1.02, 1.05]),
         ((0, .15, .4), .34, .19, [1.08, 1.02, .98, 1, 1, .98, 1.02, 1.08])], n=8, sq=.9, caps=(False, False), gap=([2, 3, 4, 5], 0))
for v in cp.verts:  # the cape hangs behind the arms: its side edges stay at or behind the shoulder line
    if v.z < 1.43: v.y = max(v.y, .03 + (1.43 - v.z) * .06)

# --- head: square heroic jaw, strong nose; a big quiff swept up off the forehead, short sides
K.head('neck', (0, -.046, 1.585), .24, style='real', jaw=1.2, nose=1.1, color=SKIN)
K.hair(front=.84, side=.5, back=.22, fringe=0, side_len=.04, back_len=.06, thick=.2, lift=.12, clump=1, jitter=.2,
       crop=.8, seed=1, color=HAIR)
# the quiff: a broad roll of hair rising off the forehead, curling forward and over, then sweeping back into the top
q0 = Vector(K.hair_point(0, .84, -.012)); qf = K.part('quiff', 'hair', tuple(q0), uv='tube', color=HAIR)
qf.tube([(tuple(q0), .06, .02), (tuple(q0 + Vector((0, -.03, .035))), .074, .03), (tuple(q0 + Vector((0, -.02, .062))), .072, .032),
         (tuple(q0 + Vector((0, .03, .07))), .066, .028), (tuple(q0 + Vector((0, .085, .05))), .055, .02)], n=6, caps=(False, True))

leg(K, .092, .97, .55, .1, (.084, .09), (.06, .064), (.064, .07), (.05, .054), SUIT, BOOT, BOOT, foot=(.05, .054, .26))
for v in K.parts['shin_L'].verts:  # the boot top flares a little below the knee
    if v.z > .52: v.x = .104 + (v.x - .104) * 1.12; v.y *= 1.12
arm(K, (.22, .012, 1.46), (.29, .022, 1.17), (.302, .008, .935), (.044, .058), (.068, .072), (.056, .06), (.042, .046),
    SUIT, SUIT, BOOT, cuff=(.056, .058), hand=1.18)
mirror_limbs(K)

relaxed_pose(K, head=(2, -3, -8), arm_out=8, elbow=(10, 20))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

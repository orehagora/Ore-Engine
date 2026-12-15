# s_farmer: FF8-class farming-game streamer, a lanky young man of about 25 (700-1000 triangles, one 256x128 sheet).
# New for the library: a wide straw sun hat (flat wide brim with a ragged edge, low rounded crown, a cloth band),
# a sun-tanned face, denim bib overalls with straps and a bib pocket (paint) over a checked shirt with the sleeves
# rolled to the elbow, boots.
# Proportions: ~1.82 to the crown, head .235, shoulders ~.42, crotch ~.90 (long legs), overall legs wide.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_farmer', out('s_farmer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, DENIM, SHIRT, BOOT, STRAW = '#b8804e', '#b08a4a', '#3a5070', '#a83a30', '#4a3020', '#c8a860'

hips = K.part('hips', None, (0, 0, 1.0), uv='tube', color=DENIM)
hips.tube([((0, 0, .87), .114, .092), ((0, 0, .95), .156, .108), ((0, 0, 1.04), .148, .102)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.04), uv='frontback', color=SHIRT)
torso.tube([((0, -.006, 1.01), .152, .108), ((0, -.004, 1.1), .144, .102), ((0, -.012, 1.27), .18, .124),
            ((0, .006, 1.42), .19, .114), ((0, .012, 1.49), .096, .074)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.48), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.46), .046, .046), ((0, 0, 1.565), .042, .045)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .01, 1.48), uv='tube', color=SHIRT)
col.tube([((0, .01, 1.46), .062, .06), ((0, .014, 1.51), .07, .064, [1, 1.05, 1, .75, .75, 1, 1.05, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.03: v.z -= .03

# --- head: long friendly face, sun-tanned; sandy hair poking out under the straw hat
K.head('neck', (0, -.044, 1.545), .235, width=.235 * .7, style='real', color=SKIN)
K.hair(front=.7, side=.42, back=.18, fringe=.1, side_len=.08, back_len=.1, thick=.15, lift=.07, clump=2, jitter=.5, seed=5, color=HAIR)
hat = K.hat('brim', sit=.8, height=.34, brim=.9, n=12, color=STRAW)
c = hat.pivot.copy()
for v in hat.verts:  # a ragged, slightly wavy brim edge; the brim droops a little at front and back
    if v.z < c.z - .004:
        a = math.atan2(v.x - c.x, v.y - c.y)
        v.z += .008 * math.sin(a * 5) - .014 * abs(math.cos(a))

leg(K, .09, .97, .55, .1, (.086, .092), (.068, .072), (.068, .074), (.064, .068), DENIM, DENIM, BOOT,
    foot=(.048, .052, .26))
arm(K, (.205, .012, 1.44), (.262, .02, 1.16), (.274, .008, .93), (.036, .05), (.056, .062), (.05, .054), (.038, .042),
    SHIRT, SKIN, SKIN, hand=1.12)
for v in K.parts['forearm_L'].verts:  # the rolled-up sleeve stands out as a roll at the elbow
    if v.z > 1.15: v.x = .262 + (v.x - .262) * 1.28; v.y = .02 + (v.y - .02) * 1.28
mirror_limbs(K)

relaxed_pose(K, head=(4, 4, -8), arm_out=4, elbow=(14, 24))
K.face_yaw = -12; K.face_pitch = -3
K.finish(render=not os.environ.get('S_NORENDER'))

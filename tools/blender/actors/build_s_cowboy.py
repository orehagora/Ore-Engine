# s_cowboy: FF8-class cowboy streamer, a wiry man of about 40 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a wide-brimmed cowboy hat (brim curled up at the sides, pinched crown with a dent on top),
# a big drooping moustache (geometry, part 'moustache' so it stays with the face), a hip-length leather jacket.
# Proportions: ~1.80 to the crown, head .24 (7.4 heads), shoulders ~.42, jacket hem ~.92, crotch ~.88, boots under jeans.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_cowboy', out('s_cowboy'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, LEATHER, SHIRT, JEANS, BOOT, HAT = '#c08a5c', '#4a3220', '#5a3420', '#8a7a62', '#34425a', '#3e2616', '#6a5238'

# --- trunk: lean, a narrow waist, chest deeper than the waist, shoulders sloping to the neck
hips = K.part('hips', None, (0, 0, .97), uv='tube', color=JEANS)
hips.tube([((0, 0, .85), .11, .088), ((0, 0, .93), .152, .104), ((0, 0, 1.02), .142, .098)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=LEATHER)
torso.tube([((0, -.004, .99), .158, .112), ((0, 0, 1.08), .146, .1), ((0, -.01, 1.27), .19, .13),
            ((0, .008, 1.425), .198, .114), ((0, .012, 1.49), .1, .076)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.48), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.46), .05, .05), ((0, 0, 1.56), .045, .048)], n=6, caps=(False, False))
# jacket skirt below the waist, flaring a little over the belt to the hem
jh = K.part('jacket_hem', 'hips', (0, 0, 1.0), uv='frontback', color=LEATHER)
jh.tube([((0, 0, 1.06), .15, .104), ((0, 0, .98), .164, .114), ((0, -.003, .9), .17, .12, [1, 1.02, 1, .97, 1, 1.02, 1, .97])],
        n=8, sq=.86, caps=(False, False))
# wide leather collar lying on the shoulders, standing a little at the back, open at the front
col = K.part('collar', 'torso', (0, .01, 1.47), uv='tube', color=LEATHER)
col.tube([((0, .012, 1.445), .13, .1, [1, 1, 1, .85, .85, 1, 1, 1]), ((0, .02, 1.505), .112, .09, [1, 1.05, 1.03, .7, .7, 1.03, 1.05, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.02: v.z -= .055 * min(1, (-v.y - .02) / .07)

# --- head: weathered, a heavy jaw; short cropped hair under the hat
K.head('neck', (0, -.045, 1.525), .24, style='real', jaw=1.1, nose=1.2, color=SKIN)
K.hair(front=.70, side=.5, back=.18, fringe=.06, side_len=.03, back_len=.06, thick=.15, lift=.08, clump=2, jitter=.5,
       sweep=0, crop=1, seed=3, color=HAIR)
# the cowboy hat: wide brim, tall crown; brim curled up at the sides and dipping front and back, crown pinched with a dent
hat = K.hat('brim', sit=.76, height=.5, brim=.55, n=12, color=HAT)
c = hat.pivot.copy(); H = .24
rmax = max(abs(v.x - c.x) for v in hat.verts)
for v in hat.verts:
    if v.z < c.z - .004:  # the brim's outer ring
        sx = abs(v.x - c.x) / rmax; sy = abs(v.y - c.y) / max(rmax, 1e-6)
        v.z += .045 * sx ** 2.2 - .012 * sy ** 2
top_ring = [v for v in hat.verts if v.z > c.z + .5 * H]
zt = max(v.z for v in top_ring); tip = [v for v in top_ring if abs(v.z - zt) < 1e-6 and abs(v.x - c.x) < 1e-4]
ring9 = [v for v in top_ring if v not in tip]
z9 = max(v.z for v in ring9) if ring9 else zt
for v in tip: v.z = z9 - .012          # the dent down the top of the crown
for v in ring9:
    v.x = c.x + (v.x - c.x) * .86; v.y = c.y + (v.y - c.y) * .9   # the crown narrows to the top
    if v.y < c.y: v.x = c.x + (v.x - c.x) * .75   # the pinch at the front of the crown
# big drooping moustache between the nose and the mouth (stays with the face: part name 'moustache')
m = Vector(K.marks['mouth']); n_ = Vector(K.marks['nose'])
z = n_.z - .006; y = m.y - .008
mo = K.part('moustache', 'head', (0, y, z), uv='front', color=HAIR, density=2)
mo.tube([((-.06, y + .022, z - .024), 0, 0), ((-.046, y + .01, z - .01), .007, .008), ((-.026, y - .001, z - .002), .009, .012),
         ((0, y - .006, z + .001), .009, .013), ((.026, y - .001, z - .002), .009, .012), ((.046, y + .01, z - .01), .007, .008),
         ((.06, y + .022, z - .024), 0, 0)], n=4, caps=(False, False))

# --- legs: jeans flaring a little over the boots; pointed boot feet with a heel
leg(K, .088, .94, .53, .1, (.08, .088), (.06, .066), (.06, .066), (.056, .06), JEANS, JEANS, BOOT,
    foot=(.044, .055, .25), hem=(.064, .066))
# --- arms: leather sleeves, a ring at the elbow, a cuff stepping out at the wrist; bare hands
arm(K, (.2, .012, 1.43), (.26, .02, 1.14), (.272, .008, .915), (.036, .05), (.056, .062), (.05, .054), (.04, .044),
    LEATHER, LEATHER, SKIN, cuff=(.047, .051), hand=1.12)
mirror_limbs(K)

relaxed_pose(K, head=(3, -3, -9), arm_out=2)
K.face_yaw = -12; K.face_pitch = -2
K.finish(render=not os.environ.get('S_NORENDER'))

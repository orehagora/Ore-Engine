# h_survivor: survival-game lead, an ORIGINAL wilderness survivor, a wiry young man of about 20 (700-1000 triangles,
# one 256x128 sheet), no reference, no logos.
# Shape: a slouchy knitted beanie (K.hat 'beanie' = swappable headwear) over messy hair sticking out at the sides,
# a thick wrapped scarf round the neck, a patched and repaired field jacket hanging below the hips, a big framed
# backpack with a rolled bedroll strapped across its top, patched trousers, a bandaged left forearm, worn boots.
# Proportions: ~1.76 to the crown (beanie ~1.82), head .235, shoulders ~.42, jacket hem ~.80, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_survivor', out('h_survivor'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, JACKET, PANTS, BOOT, BEANIE, SCARF, PACK, ROLL = '#b88a62', '#3a2a1e', '#5a5a3e', '#4a4038', '#3e2e22', '#8a3e2e', '#7a6a50', '#4a5a5a', '#6a5a3a'

hips = K.part('hips', None, (0, 0, .95), uv='tube', color=PANTS)
hips.tube([((0, 0, .84), .112, .09), ((0, 0, .92), .15, .104), ((0, 0, 1.0), .144, .1)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .99), uv='frontback', color=JACKET)
torso.tube([((0, -.004, .96), .156, .11), ((0, -.004, 1.05), .152, .108), ((0, -.014, 1.21), .18, .124),
            ((0, .002, 1.35), .19, .114), ((0, .012, 1.43), .094, .074)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.42), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.4), .044, .045), ((0, 0, 1.51), .04, .043)], n=6, caps=(False, False))
# the jacket's hem hanging below the hips, uneven and frayed
jh = K.part('jacket', 'torso', (0, 0, .99), uv='tube', color=JACKET)
jh.tube([((0, -.004, 1.0), .16, .114), ((0, -.002, .9), .172, .122), ((0, 0, .8), .178, .126, [1.03, 1, .97, 1, 1.02, 1, .96, 1])], n=8, sq=.85, caps=(False, False), gap=([3, 4], 0))
for v in jh.verts:
    if v.z < .82: v.z += .012 * math.sin(v.x * 45 + 2)
# a thick scarf wrapped round the neck, one end hanging down the chest
sc = K.part('scarf', 'torso', (0, .01, 1.42), uv='tube', color=SCARF)
sc.tube([((0, .012, 1.39), .1, .088), ((0, .012, 1.44), .09, .08), ((0, .01, 1.48), .07, .066)], n=8, caps=(False, False), rect=(0, 0, 1, .6))
sc.tube([((.04, -.07, 1.4), .028, .012), ((.05, -.105, 1.3), .03, .012), ((.052, -.112, 1.2), .028, .01)], n=4, caps=(False, False), rect=(0, .6, 1, 1))
# the big framed backpack and the bedroll across its top
bp = K.part('backpack', 'torso', (0, .2, 1.2), uv='tube', color=PACK)
bp.tube([((0, .17, .98), .14, .08), ((0, .19, 1.18), .16, .095), ((0, .17, 1.38), .14, .08)], n=4, sq=.5, caps=(True, True))
br = K.part('bedroll', 'backpack', (0, .2, 1.46), uv='tube', color=ROLL)
br.tube([((-.2, .19, 1.42), .055, .05), ((.2, .19, 1.42), .055, .05)], n=6, caps=(True, True), up=(0, 0, 1))

# --- head: young lean face, wary brows, a little dirt; messy hair under a slouchy beanie
K.head('neck', (0, -.044, 1.51), .235, width=.235 * .72, style='real', color=SKIN)
K.hair(front=.7, side=.36, back=.12, fringe=.1, side_len=.14, back_len=.14, thick=.17, lift=.06, clump=2, jitter=.7,
       sweep=0, seed=2, color=HAIR)
bn = K.hat('beanie', sit=.68, height=.36, color=BEANIE, n=8)
c = bn.pivot.copy()
for v in bn.verts:   # slouch: the top sags back
    if v.z > c.z + .05: v.y += .35 * (v.z - c.z - .05); v.z -= .15 * (v.z - c.z - .05)

leg(K, .086, .92, .52, .1, (.08, .086), (.064, .068), (.062, .066), (.054, .058), PANTS, PANTS, BOOT, foot=(.048, .056, .26), hem=(.062, .066))
arm(K, (.198, .012, 1.4), (.254, .02, 1.12), (.266, .008, .89), (.04, .052), (.06, .064), (.052, .056), (.042, .045),
    JACKET, JACKET, SKIN, cuff=(.052, .054), hand=1.12)
mirror_limbs(K); K.own_island('forearm_R')   # the left forearm is bandaged, the right one is not

relaxed_pose(K, head=(3, 4, -8), arm_out=10, elbow=(14, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

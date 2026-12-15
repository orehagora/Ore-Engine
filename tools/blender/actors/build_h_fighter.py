# h_fighter: fighting-game lead, an ORIGINAL martial artist, a broad powerful man of about 30 (700-1000 triangles,
# one 256x128 sheet), no reference, no emblem, no headband.
# Shape: a thick buzz cut with a short squared fringe, a heavy quilted indigo gi: a crossed jacket with wide lapels
# (open over the chest), short sleeves to mid-forearm, a jacket skirt over the hips, a dark belt with two long tails,
# loose trousers to the shin, hand and forearm wraps, BARE feet with ankle wraps.
# Proportions: ~1.80 to the crown, head .24, broad shoulders ~.50, waist ~.34, jacket skirt hem ~.84, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_fighter', out('h_fighter'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, GI, BELT, WRAP = '#c48a5c', '#1e1a18', '#2e3a5a', '#1e1c1a', '#d0c8b0'

hips = K.part('hips', None, (0, 0, .95), uv='tube', color=GI, island=(12, 10))
hips.tube([((0, 0, .85), .12, .094), ((0, 0, .96), .158, .108)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=GI)
torso.tube([((0, -.006, .97), .164, .116), ((0, -.008, 1.06), .16, .116), ((0, -.026, 1.24), .21, .14),
            ((0, -.006, 1.39), .222, .13), ((0, .012, 1.46), .11, .084)], n=8, sq=.84, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.45), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.43), .056, .054), ((0, 0, 1.54), .05, .05)], n=6, caps=(False, False))
# the gi's heavy lapels: a thick collar band lying round the neck and crossing over the chest
lp = K.part('lapels', 'torso', (0, -.02, 1.38), uv='tube', color=GI)
lp.tube([((0, .03, 1.455), .105, .084), ((0, .02, 1.47), .118, .094)], n=8, caps=(False, False), rect=(0, 0, 1, .4))
for sx in (1, -1):
    lp.tube([((.085 * sx, -.085, 1.44), .028, .012), ((.035 * sx, -.18, 1.3), .03, .014), ((-.03 * sx, -.17, 1.12), .028, .012)], n=4, caps=(False, False),
            rect=(0, .4, .5, 1) if sx > 0 else (.5, .4, 1, 1))
# the jacket's skirt over the hips (split at the front where the two sides overlap) and the belt with long tails
sk = K.part('gi_skirt', 'hips', (0, 0, 1.0), uv='tube', color=GI)
sk.tube([((0, -.004, 1.0), .17, .122), ((0, 0, .92), .19, .13), ((0, .004, .83), .2, .136)], n=8, sq=.85, caps=(False, False), gap=([3], 0))
bt = K.part('belt', 'hips', (0, 0, .99), uv='tube', color=BELT)
bt.tube([((0, -.004, .965), .176, .126), ((0, -.004, 1.01), .172, .124)], n=8, sq=.85, caps=(False, False), rect=(0, 0, 1, .4))
for i, (dx, ln) in enumerate(((-.02, .3), (.03, .25))):
    k0 = Vector((dx, -.135, .985))
    bt.tube([(tuple(k0), .022, .008), (tuple(k0 + Vector((dx * .8, -.012, -ln * .5))), .024, .008), (tuple(k0 + Vector((dx * 1.4, -.006, -ln))), .022, .007)],
            n=4, caps=(False, False), rect=(.5 * i, .4, .5 * i + .5, 1))

# --- head: square determined face, heavy brows; a thick buzz cut with a short squared fringe
K.head('neck', (0, -.046, 1.54), .24, style='real', jaw=1.2, nose=1.1, color=SKIN)
K.hair(front=.82, side=.5, back=.18, fringe=0, side_len=0, back_len=0, thick=.15, lift=.09, crop=1, seed=2, color=HAIR)
K.hair_spike(0, .9, .035, (0, -.01, .02), width=2); K.hair_spike(18, .88, .03, (0, 0, .015)); K.hair_spike(-18, .88, .03, (0, 0, .015))

# --- legs: loose gi trousers to mid-shin, then bare calves with ankle wraps, bare feet
leg(K, .095, .93, .52, .09, (.088, .092), (.078, .08), (.056, .06), (.044, .048), GI, SKIN, SKIN, foot=(.046, .04, .25), splay=.016)
for v in K.parts['shin_L'].verts:   # the trouser leg ends in a wide hem just below the knee
    if v.z > .44: v.x = .107 + (v.x - .107) * 1.25; v.y = -.004 + (v.y + .004) * 1.25
# --- arms: short wide gi sleeves to the elbow, wrapped forearms and hands
arm(K, (.215, .012, 1.42), (.275, .02, 1.14), (.286, .008, .91), (.05, .058), (.074, .078), (.072, .074), (.046, .048),
    GI, WRAP, WRAP, cuff=(.05, .052), hand=1.18)
for v in K.parts['uparm_L'].verts:  # the sleeve flares open at the elbow
    if v.z < 1.17: v.x = .275 + (v.x - .275) * 1.18; v.y = .02 + (v.y - .02) * 1.18
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, -8), arm_out=12, elbow=(24, 32))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

# s_gent: FF8-class gentleman streamer, a slim man of about 45 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a tall top hat, neat slicked-back hair with long sideburns, a monocle (painted), a
# business suit: single-breasted jacket with lapels over a shirt and tie, jacket skirt to the hip, pressed trousers,
# polished shoes.
# Proportions: ~1.80 to the crown (hat ~1.98), head .24, shoulders ~.42 square (padded), jacket hem ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_gent', out('s_gent'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SUIT, HAT, SHOE = '#c99470', '#2e2622', '#2e3038', '#1c1c20', '#18161a'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=SUIT)
hips.tube([((0, 0, .85), .108, .088), ((0, 0, .93), .146, .102), ((0, 0, 1.02), .138, .096)], n=8, sq=.85, caps=(False, False))
# the jacket: tailored waist, padded square shoulders
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=SUIT)
torso.tube([((0, -.004, .99), .152, .108), ((0, 0, 1.08), .142, .1), ((0, -.01, 1.26), .182, .124),
            ((0, .006, 1.405), .2, .114), ((0, .012, 1.48), .098, .074)], n=8, sq=.8, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.47), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.45), .046, .047), ((0, 0, 1.55), .042, .045)], n=6, caps=(False, False))
# shirt collar standing round the neck (white), open under the knot; "shirt_" so a jacket colour never reaches it
col = K.part('shirt_collar', 'torso', (0, .008, 1.47), uv='tube', color='#d0ccc4')
col.tube([((0, .01, 1.45), .056, .056), ((0, .008, 1.5), .054, .054, [1, 1, 1, .9, .9, 1, 1, 1])], n=8, caps=(False, False))
# the jacket's skirt over the hips: straight, a little flared, the front edges cut away (paint)
jh = K.part('jacket_hem', 'hips', (0, 0, 1.0), uv='frontback', color=SUIT)
jh.tube([((0, 0, 1.06), .146, .102), ((0, 0, .96), .158, .11), ((0, -.002, .86), .162, .116)], n=8, sq=.82, caps=(False, False))
# lapels: two flat plates lying on the chest, pointed at the top (peak lapels), meeting at the button
lp = K.part('lapels', 'torso', (0, -.11, 1.3), uv='front', color=SUIT)
def lapel(s):
    pts = [(s * .012, -.118, 1.17), (s * .05, -.128, 1.3), (s * .095, -.13, 1.39), (s * .07, -.112, 1.44), (s * .04, -.1, 1.44), (s * .02, -.12, 1.33)]
    lp.face(pts if s > 0 else list(reversed(pts)))
lapel(1); lapel(-1)
# shirt front (the V between the lapels) and the tie on it: own parts, so a suit colour leaves the shirt white and
# "red tie" colours only the tie. Plates just in front of the chest (the torso front is y -.08 at 1.45, -.13 at 1.2).
sf = K.part('shirt_front', 'torso', (0, -.11, 1.33), uv='front', color='#d8d4cc')
sf.face([(0, -.128, 1.19), (.022, -.126, 1.33), (.044, -.088, 1.455), (-.044, -.088, 1.455), (-.022, -.126, 1.33)])
tie = K.part('tie', 'torso', (0, -.115, 1.33), uv='front', color='#7a1f24')
tie.face([(0, -.134, 1.2), (.016, -.133, 1.24), (.014, -.130, 1.33), (.012, -.097, 1.44), (-.012, -.097, 1.44), (-.014, -.130, 1.33),
          (-.016, -.133, 1.24)])  # 4 mm in front of the shirt all the way down

# --- head: lean refined face, long sideburns; slicked back hair under a top hat
K.head('neck', (0, -.044, 1.535), .24, style='real', jaw=1.0, nose=1.15, color=SKIN)
K.hair(front=.82, side=.45, back=.18, fringe=0, side_len=.05, back_len=.05, thick=.14, lift=.07, clump=1, jitter=.1,
       recede=.3, crop=.6, seed=2, color=HAIR)
K.hat('top', sit=.82, height=.62, brim=.17, n=10, color=HAT)

leg(K, .086, .94, .53, .1, (.076, .082), (.058, .062), (.058, .062), (.05, .054), SUIT, SUIT, SHOE,
    foot=(.044, .046, .25), hem=(.058, .062))
arm(K, (.205, .012, 1.43), (.262, .02, 1.15), (.272, .008, .92), (.036, .05), (.056, .062), (.05, .054), (.04, .044),
    SUIT, SUIT, SKIN, cuff=(.042, .046), hand=1.1)
mirror_limbs(K)

relaxed_pose(K, head=(1, -3, -8), arm_out=3, elbow=(12, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

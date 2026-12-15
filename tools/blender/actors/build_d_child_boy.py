# d_child_boy: a small desert village boy (FF8 class, 700-1000 triangles, one 256x128 sheet).
# Reference: $VIDEOHUB_WORK\films\ps1-lol-01-kaisa\refs\d_child_boy.png (Worker, front + side).
# Same child body as d_child_girl (h_trainer's proportions): ~1.40 to the crown, head .23, crotch ~.64, knee .37.
# Five identifying features: 1 a red hood worn up, framing the face, joined to 2 a short flared shoulder cape
# (cowl) to mid-chest with a dipped front point, wider than the shoulders; 3 a straight sleeveless knee-length
# off-white tunic with 4 a thin rope belt tied with two hanging ends; 5 child body, bare arms and shins, sandals,
# a dark fringe under the hood.
# Part names: 'cowl_hood' (on the head; not 'hood*', so the game keeps the fringe visible) and 'cowl_cape'.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
K = Kit('d_child_boy', out('d_child_boy'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TUNIC, COWL, CORD, SANDAL = '#b5764a', '#2a2020', '#d4c8a8', '#9a2a24', '#7a5a3a', '#5a3420'
E = lambda k, d: float(os.environ.get(k, d))

# --- trunk: hips hidden under the tunic skirt; sleeveless top narrowing to bare shoulders
hips = K.part('hips', None, (0, 0, .7), uv='tube', color=TUNIC, island=(8, 6))
hips.tube([((0, 0, .62), .095, .076), ((0, 0, .75), .108, .08)], n=8, sq=.85, caps=(True, False))
torso = K.part('torso', 'hips', (0, 0, .78), uv='frontback', color=TUNIC)
torso.tube([((0, 0, .79), .108, .082), ((0, 0, .86), .104, .08), ((0, -.006, .96), .114, .086),
            ((0, .004, 1.05), .104, .076), ((0, .008, 1.11), .064, .052)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.1), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.08), .032, .034), ((0, 0, 1.19), .03, .032)], n=6, caps=(False, False))
# --- the tunic skirt: straighter than the girl's dress, a little flare, hem just above the knee
sk = K.part('skirt', 'hips', (0, 0, .8), uv='frontback', color=TUNIC)
HEM = [1, 1.03, .98, 1.02, 1, .97, 1.03, 1, .98, 1.02, 1, 1.01]
sk.tube([((0, 0, .84), .104, .081), ((0, .002, .72), .126, .098), ((0, -.004, .56), .145, .114),
         ((0, -.008, E('D_HEM', .41)), .158, .126, HEM)], n=12, sq=.92, caps=(False, False))
for v in sk.verts:
    if v.z < .45: v.z += .008 * math.sin(math.atan2(v.x, -v.y) * 2 + .6)
# --- the rope belt (a thin ring 1 cm over the waist) tied at his front right, two hanging cord ends
cd = K.part('belt_cord', 'hips', (0, 0, .82), uv='tube', color=CORD)
cd.tube([((0, 0, .805), .113, .088), ((0, 0, .83), .111, .087)], n=8, caps=(False, False), rect=(0, 0, 1, .5))
for i, (x0, dx, ln) in enumerate(((-.04, -.006, .17), (-.065, -.016, .13))):
    cd.tube([((x0, -.088, .815), .009, .009), ((x0 + dx * .5, -.094, .815 - ln * .5), .009, .009),
             ((x0 + dx, -.097, .815 - ln), .012, .012)], n=4, caps=(False, True), rect=(i * .5, .5, (i + 1) * .5, 1))

# --- head and a short dark fringe (mostly hidden by the hood)
K.head('neck', (0, -.034, 1.18), .23, style='real', width=.23 * .8, nose=.7, ears=False, color=SKIN)
K.hair(front=.72, side=.42, back=.25, fringe=.1, side_len=.08, back_len=.04, thick=.14, lift=0, clump=2, jitter=.6,
       sweep=0, seed=int(E('D_SEED', 3)), color=HAIR)
# --- the hood: a shell round the hair from a point at the crown down to the neck, open at the face (gap)
O = .045
rings = [hring(K, t, O + d, k, dy) for t, d, k, dy in ((.9, .01, 1.0, .03), (.72, .016, 1.06, .03), (.45, .018, 1.06, .02), (.18, .012, 1.0, 0))]
top = rings[0][0]
path = [((top[0], top[1] + .1, top[2] + .06), 0, 0)]   # the hood's peak falls back
for c, rx, ry in rings:
    path.append(((c[0], c[1] + .01, c[2]), rx, ry))
path.append(((0, .015, 1.15), .1, .09))   # the hood's throat, tucked into the cape's neck
hd = K.part('cowl_hood', 'head', (0, .0, 1.3), uv='frontback', color=COWL)
hd.tube(path, n=8, caps=(False, False), gap=([3, 4], 1))
# --- the short flared cape over the shoulders: neck, shoulder, chest; the hem dips to a point at front and back
cp = K.part('cowl_cape', 'torso', (0, .005, 1.1), uv='frontback', color=COWL)
DIP = [1, 1.02, 1.04, 1.0, 1.0, 1.04, 1.02, 1]
cp.tube([((0, .012, 1.16), .074, .068), ((0, .01, 1.09), .155, .108), ((0, .008, 1.0), .2, .138),
         ((0, .016, .93), .218, .168, DIP)], n=8, caps=(False, False))
for v in cp.verts:   # the hem: a point at the front and back, higher at the sides over the arms
    if v.z < .95: v.z -= .045 * abs(v.y) / .15 - .01

# --- bare legs and sandalled feet, bare arms (same child limbs as d_child_girl)
leg(K, .062, .67, .37, .08, (.068, .07), (.05, .054), (.046, .05), (.034, .038), SKIN, SKIN, SANDAL, foot=(.044, .05, .19), splay=.014)
arm(K, (.12, .008, 1.05), (.16, .014, .86), (.168, .005, .68), (.028, .034), (.042, .044), (.036, .038), (.028, .03),
    SKIN, SKIN, SKIN, hand=.9)
mirror_limbs(K)

relaxed_pose(K, head=(1, 3, -6), arm_out=6, elbow=(16, 24), knee=10)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

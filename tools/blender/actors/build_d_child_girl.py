# d_child_girl: a ten-year-old desert village girl (FF8 class, 700-1000 triangles, one 256x128 sheet).
# Reference: $VIDEOHUB_WORK\films\ps1-lol-01-kaisa\refs\kaisa_kid.png (front + side).
# Body proportions reused from h_trainer (the library's child): ~1.40 to the crown, head .23, crotch ~.64, knee .37.
# Five identifying features (reference): 1 an A-line sleeveless tunic dress flaring to a wide hem just above the knee,
# bare arms and shins; 2 short dark shaggy jaw-length hair over the ears with a jagged fringe to the brows; 3 a wide
# woven striped sash at the waist with two tails hanging at her front left; 4 child proportions, bare tanned skin,
# strappy sandals; 5 tan linen with a painted step-pattern border above the hem and a stitched neckline.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
K = Kit('d_child_girl', out('d_child_girl'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, DRESS, SASH, SANDAL = '#b97a50', '#2a2020', '#c8a878', '#8a3a2a', '#6a3a24'
E = lambda k, d: float(os.environ.get(k, d))

# --- trunk: hips hidden under the skirt; the bodice narrows to bare shoulders, waist under the sash
hips = K.part('hips', None, (0, 0, .7), uv='tube', color=DRESS, island=(8, 6))
hips.tube([((0, 0, .62), .095, .076), ((0, 0, .75), .108, .08)], n=8, sq=.85, caps=(True, False))
torso = K.part('torso', 'hips', (0, 0, .78), uv='frontback', color=DRESS)
torso.tube([((0, 0, .79), .108, .082), ((0, 0, .86), .1, .078), ((0, -.008, .96), .114, .086),
            ((0, .004, 1.05), .104, .076), ((0, .008, 1.11), .064, .052)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.1), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.08), .032, .034), ((0, 0, 1.19), .03, .032)], n=6, caps=(False, False))
# --- the A-line skirt: waist inside the sash, a wide flared, slightly uneven hem just above the knee
sk = K.part('skirt', 'hips', (0, 0, .8), uv='frontback', color=DRESS)
HEM = [1, 1.04, .97, 1.03, 1, .96, 1.04, 1, .97, 1.03, 1, 1.01]
sk.tube([((0, 0, .84), .102, .08), ((0, .002, .72), .132, .102), ((0, -.004, .56), .16, .126),
         ((0, -.01, E('D_HEM', .4)), .18, .146, HEM)], n=12, sq=.92, caps=(False, False))
for v in sk.verts:
    if v.z < .45: v.z += .008 * math.sin(math.atan2(v.x, -v.y) * 2 + .6)
# --- the wide woven sash (1 cm over the waist) and its two tails hanging at her front left
sa = K.part('sash', 'hips', (0, 0, .82), uv='tube', color=SASH)
sa.tube([((0, 0, .785), .118, .092), ((0, -.002, .83), .112, .09), ((0, 0, .875), .108, .086)], n=8, caps=(False, False), rect=(0, 0, 1, .55))
for i, (x0, dx, ln) in enumerate(((.05, .012, .2), (.085, .022, .16))):
    sa.tube([((x0, -.088, .80), .022, .006), ((x0 + dx * .5, -.098, .80 - ln * .5), .024, .006),
             ((x0 + dx, -.1, .80 - ln), .025, .006)], n=4, caps=(False, False), rect=(i * .5, .55, (i + 1) * .5, 1))

# --- head and hair: soft young face; short shaggy dark hair to the jaw, over the ears, jagged fringe to the brows
K.head('neck', (0, -.034, 1.18), .23, style='real', woman=True, width=.23 * .78, nose=.7, color=SKIN)
K.hair(front=.72, side=.14, back=.06, fringe=.2, side_len=.16, back_len=.14, thick=.24, lift=.1, clump=2, jitter=.6,
       sweep=.3, flare=.3, seed=int(E('D_SEED', 4)), color=HAIR)

# --- bare legs and sandalled feet, bare arms (h_trainer's child limbs)
leg(K, .062, .67, .37, .08, (.068, .07), (.05, .054), (.046, .05), (.034, .038), SKIN, SKIN, SANDAL, foot=(.044, .05, .19), splay=.012)
arm(K, (.12, .008, 1.05), (.16, .014, .86), (.168, .005, .68), (.028, .034), (.042, .044), (.036, .038), (.028, .03),
    SKIN, SKIN, SKIN, hand=.9)
mirror_limbs(K)

relaxed_pose(K, head=(1, 4, -8), arm_out=5, elbow=(18, 28), knee=10)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

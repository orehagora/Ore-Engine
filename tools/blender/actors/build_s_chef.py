# s_chef: FF8-class cooking streamer, a stocky cheerful man of about 40 (700-1000 triangles, one 256x128 sheet).
# New for the library: a tall pleated chef's hat (toque) puffing out at the top, a round cheerful face with rosy
# cheeks, a double-breasted chef's jacket with a neckerchief, a long apron over the front of the legs, checked trousers.
# Proportions: ~1.76 to the crown (hat ~2.0), head .24 with full cheeks, shoulders ~.44, belly forward, apron hem ~.55.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_chef', out('s_chef'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, WHITE, CHECK, SHOE, SCARF = '#c98f6a', '#4a3424', '#d0ccc4', '#4a4a50', '#1e1c1e', '#a83030'

hips = K.part('hips', None, (0, 0, .95), uv='tube', color=CHECK)
hips.tube([((0, 0, .83), .112, .09), ((0, 0, .91), .158, .112), ((0, 0, .99), .156, .114)], n=8, sq=.85, caps=(False, False))
# the jacket: a stocky body with the belly pushed forward
torso = K.part('torso', 'hips', (0, 0, .99), uv='frontback', color=WHITE)
torso.tube([((0, -.01, .96), .17, .13), ((0, -.03, 1.08), .182, .15), ((0, -.022, 1.24), .2, .148),
            ((0, .006, 1.385), .206, .122), ((0, .012, 1.455), .1, .078)], n=8, sq=.86, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.445), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.425), .054, .054), ((0, 0, 1.52), .05, .052)], n=6, caps=(False, False))
# the stand-up jacket collar with the neckerchief knotted in front
col = K.part('collar', 'torso', (0, .008, 1.44), uv='tube', color=WHITE)
col.tube([((0, .01, 1.425), .07, .066), ((0, .008, 1.48), .066, .064, [1, 1, 1, .85, .85, 1, 1, 1])], n=8, caps=(False, False))
kn = K.part('neckerchief', 'torso', (0, -.07, 1.43), uv='front', color=SCARF)
kn.tube([((0, -.062, 1.44), .028, .016), ((0, -.072, 1.41), .022, .014), ((0, -.07, 1.38), .012, .008)], n=4, caps=(True, True))
# apron: the front half of a skirt from the waist to below the knees, standing off the legs
ap = K.part('apron', 'hips', (0, -.05, .9), uv='front', color=WHITE)
ap.tube([((0, -.006, .98), .168, .136), ((0, -.01, .8), .2, .15), ((0, -.02, .55), .22, .16)], n=8, sq=.9, caps=(False, False), gap=([0, 1, 6, 7], 0))
# the apron's bib over the chest (shows in the bust shot) with a strap up to the neck; it shares the apron's paint and
# colour ("red apron" takes both). Rows follow the belly 6 mm out; the edges sit 1.5 cm further back.
bib = K.part('apron_bib', 'torso', (0, -.16, 1.15), uv='front', color=WHITE, share='apron')
rows = [(.98, -.153, .115), (1.08, -.186, .12), (1.24, -.176, .105), (1.33, -.142, .085)]
for (z0, y0, w0), (z1, y1, w1) in zip(rows, rows[1:]):
    for s in (1, -1):
        q = [(0, y0, z0), (s * w0, y0 + .015, z0), (s * w1, y1 + .015, z1), (0, y1, z1)]
        bib.face(q if s > 0 else list(reversed(q)))
for s in (1, -1):
    q = [(s * .06, -.142, 1.33), (s * .085, -.142, 1.33), (s * .07, -.078, 1.44), (s * .05, -.078, 1.44)]
    bib.face(q if s > 0 else list(reversed(q)))

# --- head: round full face, small eyes, rosy cheeks; short hair under the toque
K.head('neck', (0, -.046, 1.5), .24, style='real', jaw=1.12, width=.24 * .74, nose=1.2, color=SKIN)
K.hair(front=.72, side=.47, back=.2, fringe=.08, side_len=.06, back_len=.06, thick=.14, lift=.07, clump=2, jitter=.4, crop=1, seed=3, color=HAIR)
hat = K.hat('top', sit=.8, height=.95, brim=0, n=10, color=WHITE)
c = hat.pivot.copy(); H = .24
for v in hat.verts:
    t = (v.z - c.z) / H
    if t > .3: v.x = c.x + (v.x - c.x) * 1.32; v.y = c.y + (v.y - c.y) * 1.32   # the puffed pleated top
    if t > .97: v.z -= .02   # soft dip in the top

leg(K, .09, .92, .52, .1, (.084, .09), (.064, .068), (.062, .068), (.054, .058), CHECK, CHECK, SHOE,
    foot=(.048, .05, .25), hem=(.06, .064))
# sleeves rolled up to the forearm: the cuff is a thick turned-back roll, bare forearms
arm(K, (.205, .012, 1.415), (.266, .02, 1.135), (.278, .008, .91), (.04, .054), (.062, .066), (.058, .06), (.04, .044),
    WHITE, SKIN, SKIN, hand=1.14)
fa = K.parts['forearm_L']
for v in fa.verts:  # the rolled sleeve: the forearm's top ring stands out as a thick roll
    if v.z > 1.1: v.x = .266 + (v.x - .266) * 1.25; v.y = .02 + (v.y - .02) * 1.25
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, -8), arm_out=6, elbow=(14, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

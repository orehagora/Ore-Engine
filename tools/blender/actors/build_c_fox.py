# c_fox: streamer body for "cute fox adventurer", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_fox_adventurer_ref.png (front view only).
# An upright fox kid about 3.5 heads tall to the ear tips: a big round head with two tall pointed ears (dark tips,
# cream inside), a tufted fringe, cream cheek ruffs pointing out sideways, big eyes, small dark nose and an open smile
# (texture mouth); a bulky scarf with a tail hanging off the left shoulder; a short-sleeved tunic with a flared skirt,
# belt and buckle; a satchel strap across the chest to a small bag on the left hip; bare furred arms with cream
# hands; furred legs with chunky boots; a big bushy tail with a cream tip.
# Colours are moved off the picture on purpose: tunic teal-blue (#3f6fa8), scarf mustard (#d9a520).
# Proportions (measured off the picture): chin .775, head .36 tall and .38 wide (own rings, try 4), ear tips 1.25,
# shoulders .68, belt .50, tunic hem .33, knee .25, boot top .20; ruffs .47 wide, ears .38 apart at the tips.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_fox', out('c_fox'), tex=(256, 128), tri_budget=(700, 1000))
FUR, CREAM, TUNIC, SCARF, BOOT = '#d8731f', '#f0d2a0', '#3f6fa8', '#d9a520', '#6a3e22'
BELT, GOLD, BAG, STRAP = '#5a3820', '#c99a34', '#7a4a2a', '#6a4026'

# --- trunk: fur hips (hidden under the skirt), a short tunic top with sloping shoulders, a flared tunic skirt
HIPS_R = [((0, 0, .34), .1, .082), ((0, 0, .5), .112, .086)]
hips = K.part('hips', None, (0, 0, .42), uv='tube', color=FUR)
hips.tube(HIPS_R, n=8, sq=.9, caps=(True, False))
TORSO_R = [((0, 0, .48), .118, .088), ((0, -.004, .55), .124, .094), ((0, -.01, .62), .14, .1),
           ((0, 0, .675), .142, .09), ((0, .012, .715), .062, .054)]
torso = K.part('torso', 'hips', (0, 0, .49), uv='frontback', color=TUNIC)
torso.tube(TORSO_R, n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .015, .70), uv='tube', color=FUR)
neck.tube([((0, .015, .69), .048, .046), ((0, .03, .80), .044, .044)], n=6, caps=(False, False))
sk = K.part('tunic_skirt', 'hips', (0, 0, .5), uv='tube', color=TUNIC)
sk.tube([((0, -.002, .53), .126, .096), ((0, -.006, .43), .142, .108), ((0, -.01, .325), .16, .122)], n=8, sq=.88, caps=(False, False))
for i, v in enumerate(sk.verts):  # an uneven hem
    if v.z < .34: v.z += (.012, -.006, .008, 0, -.01, .006, .014, -.004)[i % 8]
bt = K.part('belt', 'hips', (0, 0, .5), uv='tube', color=BELT)
bt.tube([((0, -.002, .482), .133, .101), ((0, -.002, .522), .132, .1)], n=8, sq=.88, caps=(False, False))
bk = K.part('buckle', 'belt', (0, -.104, .503), uv='front', color=GOLD)
bk.face([(-.024, -.106, .486), (.024, -.106, .486), (.024, -.106, .52), (-.024, -.106, .52)])

def front_y(x, z, rings, off):
    """y of the front surface of a ring stack at (x, z), pushed `off` metres out (for straps lying on the body)."""
    for (c0, w0, d0), (c1, w1, d1) in zip(rings, rings[1:]):
        if c0[2] <= z <= c1[2] or (z < rings[0][0][2] and c0 is rings[0][0]) or (z > rings[-1][0][2] and c1 is rings[-1][0]):
            k = min(max((z - c0[2]) / (c1[2] - c0[2]), 0), 1)
            cy, w, d = c0[1] + (c1[1] - c0[1]) * k, w0 + (w1 - w0) * k, d0 + (d1 - d0) * k
            return cy - d * 1.04 * math.sqrt(max(0, 1 - (x / w) ** 2 * .7)) - off
    return -.1 - off

# --- satchel strap across the chest (right shoulder to the left hip) and the small bag on the left hip
TOR = [(c, w, d) for c, w, d in TORSO_R[:4]]
st = K.part('satchel_strap', 'torso', (-.09, 0, .7), uv='tube', color=STRAP)
fr = [(x, front_y(x, z, TOR, .014), z) for x, z in ((-.06, .64), (.03, .56))]
st.tube([((-.1, .0, .712), .016, .005)] + [(p, .016, .005) for p in fr] + [((.085, -.112, .51), .016, .005)],
        n=4, caps=(False, False), rect=(0, 0, .5, 1))
st.tube([((-.1, .0, .712), .016, .005), ((-.04, .104, .62), .016, .005), ((.14, .06, .47), .016, .005)], n=4, caps=(False, False), rect=(.5, 0, 1, 1))
bag = K.part('satchel', 'torso', (.1, -.1, .45), uv='front', color=BAG)
bag.tube([((.105, -.112, .385), .05, .022), ((.103, -.114, .5), .053, .024)], n=4, sq=.55, caps=(True, True))

# --- bulky rolled scarf and its tail swept off the left shoulder (two hanging ends)
sc = K.part('scarf', 'torso', (0, .012, .72), uv='tube', color=SCARF)
sc.tube([((0, .012, .68), .11, .1), ((0, .01, .725), .158, .142), ((0, .012, .785), .128, .118)], n=8, caps=(False, False))   # a fat ring hiding the neck
fl = K.part('scarf_flap', 'scarf', (.09, .04, .72), uv='tube', color=SCARF)
fl.tube([((.11, .06, .72), .055, .016), ((.17, .11, .665), .056, .016), ((.215, .13, .595), .052, .015),
         ((.245, .14, .525), .044, .013), ((.26, .14, .475), 0, 0)], n=4, caps=(False, False))

# --- the big bushy tail, out behind the left hip, curling up to a cream tip
tl = K.part('tail', 'hips', (0, .08, .4), uv='tube', color=FUR)
tl.tube([((0, .065, .41), .04, .04), ((.08, .16, .35), .075, .07), ((.22, .21, .305), .1, .095), ((.38, .18, .36), .092, .086),
         ((.46, .14, .46), .06, .056), ((.48, .12, .53), 0, 0)], n=6, caps=(False, False))

# --- head (try 4): the fox head from my own rings, not the kit's human head. A wide, slightly flattened head,
# widest at the cheeks below the eyes, a short muzzle bump (front corners pushed out) carrying nose and mouth, a small
# chin. uv 'face' (front projection) plus the kit's texture mouth strip, so the face paints and talks like K.head's.
Y0, HC, HH = .03, .775, .36
def mus(a, b): return [1, 1, 1, 1, b, a, b, 1, 1, 1]
HEAD_R = [((0, Y0 - .055, .775), .045, .045), ((0, Y0 - .03, .81), .12, .115, mus(1.3, 1.12)), ((0, Y0 - .015, .85), .165, .13, mus(1.28, 1.1)),
          ((0, Y0, .895), .19, .145, mus(1.05, 1.0)), ((0, Y0, .95), .186, .15), ((0, Y0 + .005, 1.02), .172, .145),
          ((0, Y0 + .01, 1.08), .148, .125), ((0, Y0 + .015, 1.12), .09, .08), ((0, Y0 + .015, 1.135), 0, 0)]
hp = K.part('head', 'neck', (0, Y0, .80), uv='face', color=FUR, density=2.5)
hp.tube(HEAD_R, n=10, phase=0, caps=(True, False))
def ring_at(z):
    rs = [r for r in HEAD_R if r[1] > 0]
    for a, b in zip(rs, rs[1:]):
        if a[0][2] <= z <= b[0][2]:
            k = (z - a[0][2]) / (b[0][2] - a[0][2]); return a[0][1] + (b[0][1] - a[0][1]) * k, a[1] + (b[1] - a[1]) * k, a[2] + (b[2] - a[2]) * k
    return rs[-1][0][1], rs[-1][1], rs[-1][2]
def head_front(x, z, off=0.0):
    cy, w, d = ring_at(z); return cy - d * math.sqrt(max(0, 1 - (x / w) ** 2)) - off
K.marks = dict(eye_L=(.075, head_front(.075, .923), .923), eye_R=(-.075, head_front(.075, .923), .923), brow=(0, head_front(0, .975), .975),
               nose=(0, head_front(0, .862) - .02, .862), mouth=(0, head_front(0, .82) - .03, .82),
               ear_L=(.17, Y0, .93), ear_R=(-.17, Y0, .93), crown=(0, Y0 + .015, 1.135), forehead=(0, head_front(0, 1.05), 1.05))
K._eye = (.06, .08); K._mouthsz = (.12, .05); K.face_style = 'anime'; K._woman = False
mp = K.part('mouth', 'head', K.marks['mouth'], (96, 14), 'front', FUR); mp.frames = ['closed', 'half', 'open']; mp._texmouth = True

# fringe ('hair'): five flat pointed locks lying over the brow, all sweeping to the model's left
hr = K.part('hair', 'head', (0, Y0, 1.0), uv='tube', color=FUR)
# tips lifted 2-3 cm off the brow; the two outer locks and a crown tuft break the head outline as spikes
for i, (x, tz, dx, off) in enumerate(((-.11, 1.06, -.09, .03), (-.055, .985, .06, .025), (0, .99, .06, .025), (.055, 1.0, .06, .025), (.105, 1.02, .1, .03))):
    pts = [(x, head_front(x, 1.11, .004), 1.115), (x + dx * .33, head_front(x + dx * .33, 1.06, .012), 1.06),
           (x + dx * .66, head_front(x + dx * .66, 1.03, .02), 1.03), (x + dx, head_front(x + dx, tz, off), tz)]
    hr.lock(pts, .078, away=(0, Y0 + .04, .96))
hr.lock([(.0, Y0 - .02, 1.125), (.02, Y0 - .04, 1.16), (.05, Y0 - .06, 1.2)], .07, away=(0, Y0 + .04, .96))

# ears (HEAD_OWN part 'ears'): broad, nearly equilateral ears at the head's upper corners leaning out, and the two broad
# cream cheek ruffs per side that widen the head's silhouette (one part, mirrored)
ea = K.part('ears', 'head', (0, Y0, 1.08), uv='tube', color=FUR, density=1.6)
r0 = Vector((.105, Y0, 1.075)); d = Vector((.3, .05, 1)).normalized()
ea.tube([(tuple(r0 - d * .03), .085, .028), (tuple(r0 + d * .03), .086, .028), (tuple(r0 + d * .085), .05, .02),
         (tuple(r0 + d * .165), 0, 0)], n=4, caps=(False, False), rect=(0, 0, .55, 1))
w9, w84 = ring_at(.9)[1], ring_at(.84)[1]
ea.tube([((w9 - .03, -.02, .9), .075, .03), ((w9 + .03, -.022, .9), .054, .02), ((w9 + .085, -.02, .906), 0, 0)],
        n=4, caps=(False, False), rect=(.55, 0, .8, 1))
ea.tube([((w84 - .03, -.045, .83), .06, .026), ((w84 + .02, -.045, .826), .042, .018), ((w84 + .068, -.04, .815), 0, 0)],
        n=4, caps=(False, False), rect=(.8, 0, 1, 1))
ea.mirror_x()
# the whole head group x1.3 about the head's joint (head, fringe, ears and ruffs, face points, mouth strip sizes)
HJ, HS = Vector((0, Y0, .80)), 1.3
for nm in ('head', 'hair', 'ears', 'mouth'):
    pt = K.parts[nm]
    for v in pt.verts: v.x, v.y, v.z = HJ + (v - HJ) * HS
    pt.pivot = HJ + (Vector(pt.pivot) - HJ) * HS
K.marks = {k: tuple(HJ + (Vector(p) - HJ) * HS) for k, p in K.marks.items()}
K._eye = (K._eye[0] * HS, K._eye[1] * HS); K._mouthsz = (K._mouthsz[0] * HS, K._mouthsz[1] * HS)

# --- legs: furred legs, cream sock band, chunky boots
leg(K, .088, .36, .25, .085, (.052, .054), (.04, .042), (.058, .062), (.054, .058), FUR, BOOT, BOOT,
    foot=(.064, .075, .21), splay=.008)

# --- arms: short teal sleeve (uparm), bare furred forearm coming out of it, big cream paw-hands
SH, EL, WR = Vector((.15, .01, .668)), Vector((.215, .016, .56)), Vector((.25, .006, .455))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=TUNIC)
ua.tube([(tuple(SH + Vector((-.03, 0, -.012))), .05, .056), (tuple(SH + Vector((.012, 0, -.045))), .066, .068),
         (tuple(EL + Vector((-.002, 0, .025))), .082, .08)], n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=FUR)
fa.tube([(tuple(EL + Vector((-.004, 0, .05))), .046, .048), (tuple(WR + Vector((0, 0, .025))), .04, .042)],
        n=6, caps=(False, True))
k = 1.55; W = WR
hd = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=CREAM, density=1.3)
hd.tube([((W.x, W.y, W.z + .01 * k), .017 * k, .026 * k), ((W.x + .002 * k, W.y - .006 * k, W.z - .06 * k), .018 * k, .045 * k),
         ((W.x + .002 * k, W.y - .009 * k, W.z - .10 * k), .015 * k, .042 * k), ((W.x + .001 * k, W.y - .011 * k, W.z - .132 * k), .009 * k, .03 * k)],
        n=5, sq=.7, caps=(False, True))
hd.tube([((W.x - .009 * k, W.y - .034 * k, W.z - .025 * k), .01 * k, .011 * k), ((W.x - .014 * k, W.y - .05 * k, W.z - .06 * k), .007 * k, .007 * k)],
        n=4, caps=(False, True))
mirror_limbs(K)

relaxed_pose(K, head=(3, -3, -8), arm_out=14, elbow=(14, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

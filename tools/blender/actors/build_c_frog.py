# c_frog: streamer body for "cute frog wizard", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_frog_wizard_ref.png (front view only; no side or back view, so depth is guessed).
# A small round upright frog: a very wide head (wider than the body, ~35% of the height) built from its OWN rings (not
# the kit head), a huge open smile (texture mouth, frames on the sheet), cream lower jaw and belly, two big round eye
# bumps on top of the head (part 'ears' = HEAD_OWN, so a hat swap never removes them), an oversized wizard hat with a
# bent tip ('hat') and a wide drooping brim ('hat_brim') sitting between and just under the eyes, a short open robe
# (torso + robe_skirt, cream belly panels in the opening), a hood-collar ('collar'), wide bell sleeves (uparm/forearm)
# with gold trim bands ('trim_*', no garment noun reaches them), three-fingered green hands, short green legs and big
# webbed feet.
# Proportions measured off the picture at 1.45 mm per pixel: hat tip 1.36, eye tops 1.16, chin .70, robe shoulders .645,
# hem .25, feet 0. Head half width .345 at the mouth line, brim half width .52.
import sys, os, math, json; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_frog', out('c_frog'), tex=(256, 128), tri_budget=(700, 1000))
GREEN, CREAM, PURPLE, GOLD = '#6f8a32', '#d5c196', '#6e3a75', '#d4a22b'

# ---------------- trunk: green hips (hidden), the robe's upper body, the robe skirt, the hem trim, cream belly panels
hips = K.part('hips', None, (0, 0, .42), uv='tube', color=GREEN, island=(10, 8))
hips.tube([((0, 0, .3), .17, .14), ((0, 0, .47), .2, .16)], n=4, caps=(False, False))
TOR = [(.42, .232, .19), (.55, .222, .178), (.632, .19, .15), (.685, .11, .1)]
torso = K.part('torso', 'hips', (0, 0, .46), uv='frontback', color=PURPLE)
torso.tube([((0, 0, z), w, d) for z, w, d in TOR], n=8, sq=.9, caps=(False, False))
SK = [(.47, .236, .192), (.37, .268, .214), (.295, .296, .232)]
sk = K.part('robe_skirt', 'hips', (0, 0, .46), uv='tube', color=PURPLE)
sk.tube([((0, -.004 * i, z), w, d) for i, (z, w, d) in enumerate(SK)], n=10, sq=.9, caps=(False, False))
tr = K.part('trim_hem', 'robe_skirt', (0, 0, .3), uv='tube', color=GOLD)
tr.tube([((0, -.009, .302), .299, .235), ((0, -.012, .245), .312, .246)], n=10, sq=.9, caps=(False, False))
for p in (sk, tr):  # an uneven, slightly flaring hem
    for i, v in enumerate(p.verts):
        if v.z < .3: v.z += (.008, -.006, .004, 0, -.008, .006, .01, -.004, .002, -.006)[i % 10]

def front_y(z, rings, x=0.0):
    """front surface (most negative y) of a ring stack at height z: flat front face of an n=8 sq=.9 tube."""
    zs = [r[0] for r in rings]; z = min(max(z, min(zs)), max(zs))   # beyond the ends: the end ring
    for (z0, w0, d0), (z1, w1, d1) in zip(rings, rings[1:]):
        lo, hi = min(z0, z1), max(z0, z1)
        if lo - 1e-6 <= z <= hi + 1e-6:
            k = (z - z0) / (z1 - z0); w = w0 + (w1 - w0) * k; d = d0 + (d1 - d0) * k
            return -d * .93 * math.sqrt(max(0, 1 - (x / w) ** 2 * .6))
    raise ValueError(z)

def panel(part, rings, rows, off):
    """a cream panel lying on the robe's front: rows = [(z, half width)], two columns of quads, curved with the body."""
    for (za, wa), (zb, wb) in zip(rows, rows[1:]):
        A = [(x, front_y(za, rings, x) - off, za) for x in (-wa, 0, wa)]
        B = [(x, front_y(zb, rings, x) - off, zb) for x in (-wb, 0, wb)]
        part.face([A[0], A[1], B[1], B[0]]); part.face([A[1], A[2], B[2], B[1]])

bl = K.part('belly', 'torso', (0, -.17, .5), uv='front', color=CREAM)
panel(bl, TOR[:3], [(.43, .08), (.52, .076), (.595, .06), (.63, .032)], .012)   # top half of a tall cream oval
SKR = [(z, w, d) for z, w, d in SK]
bl2 = K.part('belly_low', 'hips', (0, -.2, .38), uv='front', color=CREAM)
panel(bl2, SKR, [(.25, .05), (.3, .075), (.38, .086), (.46, .082)], .016)   # bottom half of the oval
for v in bl2.verts:  # follow the skirt's slight forward lean and the trim's step
    v.y -= .004 * (.47 - v.z) / .1 + (.012 if v.z < .3 else 0)

neck = K.part('neck', 'torso', (0, 0, .66), uv='tube', color=GREEN, island=(8, 8))
neck.tube([((0, 0, .64), .12, .1), ((0, -.01, .74), .13, .11)], n=4, caps=(False, False))

# hood-collar: a thick purple roll round the neck, open in a V at the front, its back rising as a small hood
col = K.part('collar', 'torso', (0, 0, .66), uv='tube', color=PURPLE)
col.tube([((0, .0, .59), .235, .19), ((0, .0, .64), .232, .188), ((0, .01, .695), .2, .168)], n=8, caps=(False, False), gap=([3], 0))
for v in col.verts:
    if v.y > .02 and v.z > .7: v.z += .06 * min(1, v.y / .12); v.y += .02   # hood rising at the back
    if v.y < -.08 and v.z > .68: v.z += .012; v.y -= .02                                   # the two hood points either side of the V

# ---------------- head: a wide frog head lofted from horizontal rings (12 corners), front view island
HR = [(.7, .16, .125, 0), (.735, .262, .19, 0), (.78, .322, .228, 0), (.835, .342, .24, 0),
      (.9, .346, .245, 0), (.96, .334, .238, 0), (.995, .29, .214, 0), (1.025, .2, .16, 0)]
hd = K.part('head', 'neck', (0, -.01, .71), uv='face', color=GREEN, density=2.3)
hd.tube([((0, yc, z), w, d) for z, w, d, yc in HR] + [((0, 0, 1.045), 0, 0)], n=12, sq=.92, caps=(True, False))
def fade(t): t = min(max(t, 0), 1); return t * t * (3 - 2 * t)
for v in hd.verts:  # the muzzle sits forward; the forehead slopes back under the brim so it never pokes through
    if v.y < 0: v.y += -.02 * fade((1.0 - v.z) / .1) + .07 * fade((v.z - .93) / .08) * min(1, -v.y / .15)
K.marks = dict(eye_L=(.2, -.23, 1.08), eye_R=(-.2, -.23, 1.08), brow=(0, -.22, 1.0), nose=(0, -.235, .935),
               mouth=(0, -.245, .862), crown=(0, 0, 1.072), forehead=(0, -.22, 1.0))
K._eye = (.15, .15); K._mouthsz = (.24, .13); K.face_style = 'anime'; K._woman = False
mp = K.part('mouth', 'head', K.marks['mouth'], (3 * 44, 24), 'front', GREEN)   # no polygon: three mouth pictures
mp.frames = ['closed', 'half', 'open']; mp._texmouth = True

# eye bumps (HEAD_OWN 'ears'): a green lid dome on top of the head, the cream eyeball facing forwards
ey = K.part('ears', 'head', (.2, -.12, 1.06), uv='front', color=GREEN, density=2.3)
cx, cz = .2, 1.08
ey.tube([((cx - .01, -.08, cz - .03), .08, .075), ((cx, -.145, cz), .104, .101), ((cx, -.222, cz), .084, .081),
         ((cx, -.248, cz - .002), 0, 0)], n=8, up=(0, 0, 1), caps=(False, False))
ey.mirror_x()

# ---------------- the wizard hat: crown cone bent over to the right, a wide drooping elliptical brim
hc = Vector((.01, .05, 1.03))
ht = K.part('hat', 'head', tuple(hc), uv='tube', color=PURPLE)
ht.tube([((.01, .05, 1.02), .245, .215), ((.02, .055, 1.12), .195, .175), ((.04, .06, 1.22), .14, .128),
         ((.07, .065, 1.31), .092, .085), ((.1, .07, 1.4), .055, .05),          # first segment: up and a little left
         ((.2, .075, 1.415), .04, .036), ((.28, .075, 1.37), .028, .026),        # kink: over to the model's left
         ((.37, .075, 1.27), 0, 0)], n=8, caps=(False, False))                  # second segment: drooping down
br = K.part('hat_brim', 'hat', tuple(hc), uv='top', color=PURPLE)
N = 16
def brim_pt(a, k):
    """a: angle from the front (0) towards the character's left; k: 0 at the crown base .. 1 at the rim.
    A shallow cone: 15 degrees down at the front, 35 at the sides and back."""
    s, c = math.sin(a), math.cos(a)
    rx = .245 + (.6 - .245) * k; ry_f = .215 + (.36 - .215) * k; ry_b = .215 + (.44 - .215) * k
    x = hc.x + rx * s; y = hc.y - (ry_f if c > 0 else ry_b) * c
    run = math.hypot(x - hc.x - .245 * s, y - hc.y + .215 * c)
    slope = math.tan(math.radians(15 + 20 * min(1, s * s + max(-c, 0) ** 2)))
    return (x, y, hc.z + .01 - run * slope - .025 * k * k * s * s + .01 * k * math.sin(3 * a + .6))
rings = [[brim_pt(2 * math.pi * i / N, k) for i in range(N)] for k in (0, .5, 1)]
rings.append([(x, y, z - .045) for x, y, z in rings[-1]])   # a 4.5 cm vertical turned-down band: reads as a band from the front
br.loft(rings, caps=(False, False))

# ---------------- arms: purple sleeve (uparm), a wide bell sleeve (forearm) with a gold trim band, a green hand
SH, EL, WR = Vector((.16, .005, .625)), Vector((.255, .0, .535)), Vector((.345, -.01, .45))   # ~35-45 degrees out: bells clear of the robe, cuffs at hip height
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=PURPLE)
ua.tube([(tuple(SH + Vector((-.02, 0, .0))), .06, .062), (tuple(EL), .074, .076)], n=6, caps=(False, False))
d = (WR - EL).normalized()
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=PURPLE)
fa.tube([(tuple(EL - d * .015), .072, .074), (tuple(EL + d * .07), .088, .09), (tuple(WR + d * .01), .118, .112)],
        n=8, caps=(False, False))
tc = K.part('trim_cuff_L', 'forearm_L', tuple(WR), uv='tube', color=GOLD)
tc.tube([(tuple(WR - d * .03), .114, .109), (tuple(WR + d * .025), .124, .118)], n=8, caps=(False, False))
# the hand: a chunky mitten palm and three fat fingers with round tips (front view, palm forwards)
W = WR + d * .0
side = Vector((d.z, 0, -d.x)).normalized() * -1   # in the arm's front plane, pointing away from the body side
if side.x < 0: side = -side
hn = K.part('hand_L', 'forearm_L', tuple(W), uv='front', color=GREEN, density=1.6)
HK = 1.3   # chunky hands that read at 320x240
hn.tube([(tuple(W - d * .03), .03 * HK, .02 * HK), (tuple(W + d * .035 * HK), .048 * HK, .024 * HK),
         (tuple(W + d * .075 * HK), .046 * HK, .021 * HK)], n=5, sq=.75, caps=(False, True))
base = W + d * .07 * HK
for k_, (ang, ln) in enumerate(((-32, .07), (0, .082), (32, .072))):
    a = math.radians(ang); fd = (d * math.cos(a) + side * math.sin(a)).normalized(); ln *= HK
    b = base + side * (.028 * math.sin(a) * 1.4 * HK)
    hn.tube([(tuple(b), .015 * HK, .012 * HK), (tuple(b + fd * ln), .018 * HK, .014 * HK), (tuple(b + fd * (ln + .016 * HK)), 0, 0)],
            n=4, caps=(False, False))

# ---------------- legs: short green legs (thigh hidden under the robe), big webbed three-toed feet turned out
X0, KN, AN = .11, Vector((.122, -.005, .27)), Vector((.13, .0, .075))
th = K.part('thigh_L', 'hips', (X0, 0, .4), uv='tube', color=GREEN, island=(8, 8))
th.tube([((X0, 0, .42), .07, .07), (tuple(KN), .062, .062)], n=4, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', tuple(KN), uv='tube', color=GREEN)
sh.tube([(tuple(KN + Vector((0, 0, .02))), .058, .055), (tuple(AN), .044, .042)],
        n=6, caps=(False, False))
ft = K.part('foot_L', 'shin_L', tuple(AN), uv='top', color=GREEN)
fdir = Vector((.42, -1, 0)).normalized(); fs = Vector((-fdir.y, fdir.x, 0))   # toes turned out
A = Vector((AN.x, .025, .03))
ft.tube([(tuple(A), .046, .034), (tuple(A + fdir * .08 + Vector((0, 0, -.004))), .07, .026),
         (tuple(A + fdir * .15 + Vector((0, 0, -.012))), .095, .013)], n=4, sq=.7, up=(0, 0, 1), caps=(True, False))
tip0 = A + fdir * .15 + Vector((0, 0, -.012))
for t in (-1, 0, 1):
    a = math.radians(32 * t); td = (fdir * math.cos(a) + fs * math.sin(a)).normalized()
    r = tip0 + fs * (.072 * t)
    ft.tube([(tuple(r - td * .012), .03, .01), (tuple(r + td * .085), 0, 0)],
            n=4, up=(0, 0, 1), caps=(False, False))

for a_ in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand', 'trim_cuff'): K.mirror(a_ + '_L', a_ + '_R')

# the head group 1.2x about the neck joint, so the head is clearly wider than the robe (paint_texture.py undoes HS)
HS, HP = 1.2, Vector((0, -.01, .71))
for n_ in ('head', 'ears', 'mouth', 'hat', 'hat_brim'):
    p_ = K.parts[n_]; p_.verts = [HP + (v - HP) * HS for v in p_.verts]; p_.pivot = HP + (p_.pivot - HP) * HS
    p_._key = {(round(v.x, 5), round(v.y, 5), round(v.z, 5)): i for i, v in enumerate(p_.verts)}
K.marks = {k_: tuple(HP + (Vector(v_) - HP) * HS) for k_, v_ in K.marks.items()}
K._mouthsz = (K._mouthsz[0] * HS, K._mouthsz[1] * HS); K._eye = (K._eye[0] * HS, K._eye[1] * HS)

# part boxes for the paint script (rest pose, world metres)
json.dump({n: [[min(v[i] for v in p.verts) for i in range(3)], [max(v[i] for v in p.verts) for i in range(3)]]
           for n, p in K.parts.items() if p.verts}, open(os.path.join(K.out, 'boxes.json'), 'w'))

if not os.environ.get('PS1KIT_NOPOSE'):   # review renders only; the game actor is exported unposed
    K.pose_part('head', x=2, y=-2, z=-4)
K.face_yaw = 0
K.finish(render=not os.environ.get('S_NORENDER'))

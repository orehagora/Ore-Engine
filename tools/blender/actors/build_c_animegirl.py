# c_animegirl: streamer body for "cute anime girl", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_anime_girl_ref.png (front view only: depth and the back are guessed).
# A cheerful young woman about 4.5-5 heads tall: long pastel-pink hair in two big HIGH twin tails that leave the top
# corners of the head sideways and fall to the elbows as thick tapering faceted masses (outside the shoulders), each
# tied with a big white ribbon bow; a straight full fringe to the brows, two side locks past the jaw, one ahoge strand;
# an oversized cream cardigan (deep V, three buttons, two pockets, balloon sleeves gathered at ribbed cuffs that half
# cover the hands) over a white blouse collar with a big sky-blue bow; a short navy pleated skirt; white thigh-high
# socks with bare thigh above; brown loafers.
# Measured off the picture (1.53 mm per px, centre x 768, soles y 1005): hair top 1.45, ahoge 1.51, chin 1.155,
# eyes 1.255 at +-.064, face .23 wide, shoulders 1.04 (cardigan .31 wide), cardigan hem .69 (.355 wide),
# skirt hem .615 (.39 wide), socks top .58, knees .44, ankles .13; tails' outer edge .39 out, tips at .83;
# sleeves ~32 degrees out, cuffs at .72, hands .62-.69 at x .35.
# Head = the kit's anime head (round young face), copied from build_s_maid.py / build_s_bunny.py.
# Part names: hair shell `hair`; tails `hair_tail_L/R`, side locks `hair_lock_L/R`, `hair_ahoge` (children of hair,
# share='hair'); tail bows `ribbon_L/R` (children of hair; no GROUPS noun reaches "ribbon", they stay white);
# cardigan = torso, uparm, forearm, `sleeve_cuff_L/R` ("jumper", "top", "jacket" reach them); blouse `shirt_front`,
# `shirt_collar` (stay white); neck bow `bow` (stays blue); skirt `skirt` + hips ("skirt"); socks = thigh_L/R + shin_L/R
# ("boots" reaches shin), bare thigh above the sock = `skin_thigh_L/R` (sidecar "skin"); loafers = foot_L/R ("shoes").
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
from mathutils import Vector, Matrix
K = Kit('c_animegirl', out('c_animegirl'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, CREAM, WHITE, NAVY, BLUE, SOCK, SHOE = '#f0c0a8', '#dc8f9c', '#dfc5ab', '#eeeaf0', '#4a466d', '#83a0de', '#e6dde4', '#65443b'

# --- trunk: hips (under the skirt), the oversized cardigan as the torso, neck
hips = K.part('hips', None, (0, 0, .72), uv='tube', color=NAVY, island=(10, 6))
hips.tube([((0, 0, .63), .11, .085), ((0, 0, .74), .13, .09)], n=4, sq=.85, caps=(False, False))
TORSO = [((0, .0, .655), .195, .128), ((0, 0, .76), .152, .1), ((0, -.004, .86), .136, .094), ((0, -.008, .96), .142, .1),
         ((0, .0, 1.03), .145, .095), ((0, .01, 1.07), .075, .055)]
torso = K.part('torso', 'hips', (0, 0, .72), uv='frontback', color=CREAM)
torso.tube(TORSO[:1] + TORSO[2:], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .015, 1.06), uv='tube', color=SKIN, island=(6, 8))
neck.tube([((0, .015, 1.04), .038, .038), ((0, .025, 1.17), .035, .035)], n=4, caps=(False, False))


def front_y(z, off):
    """y of the cardigan's front face at height z (x = 0), minus off."""
    for (c0, w0, d0), (c1, w1, d1) in zip(TORSO, TORSO[1:]):
        if c0[2] <= z <= c1[2]:
            k = (z - c0[2]) / (c1[2] - c0[2]); return c0[1] + (c1[1] - c0[1]) * k - (d0 + (d1 - d0) * k) * .935 - off
    return -.1 - off


# the white blouse in the cardigan's deep V: a flat V plate just proud of the front
sf = K.part('shirt_front', 'torso', (0, -.1, .96), uv='front', color=WHITE)
V = [(1.07, .058), (1.0, .043), (.93, .024), (.87, 0)]
rows = [[(sx * w, front_y(z, .006), z) for sx in (-1, 0, 1)] for z, w in V]
for a, b in zip(rows, rows[1:]):
    sf.face([a[0], a[1], b[1], b[0]]); sf.face([a[1], a[2], b[2], b[1]])
# blouse collar: a short white stand collar round the neck, its front corners pulled down and out into points
# owner pass 3: a flat folded collar lying on the shoulders (low band round the neck, spreading out and down) with
# its two front corners pulled down into points either side of the bow
sc = K.part('shirt_collar', 'torso', (0, .0, 1.07), uv='tube', color=WHITE)
def _cring(r, z, cy, pts=0.0):
    out_ = []
    for k in range(8):
        a = 2 * math.pi * (k + .5) / 8; f = pts if k in (3, 4) else 0.0
        out_.append((r * (1 + .25 * f) * math.sin(a), cy + r * (1 + .1 * f) * math.cos(a), z - .045 * f))
    return out_
sc.loft([_cring(.046, 1.102, .02), _cring(.088, 1.052, .012, 1.0)], caps=(False, False))
# the big sky-blue neck bow: two broad wings and two hanging tails from a knot under the collar
bw = K.part('bow', 'torso', (0, -.11, 1.035), uv='front', color=BLUE)
KN = Vector((0, -.07, 1.083))   # owner pass 3: right under the chin, on the collar points
bw.tube([(tuple(KN + Vector((0, .004, .016))), .018, .016), (tuple(KN + Vector((0, -.004, -.016))), .018, .016)], n=4, caps=(False, False))
for sx in (1, -1):
    bw.tube([(tuple(KN + Vector((sx * .01, .004, 0))), .016, .012), (tuple(KN + Vector((sx * .045, .008, .008))), .032, .012),
             (tuple(KN + Vector((sx * .082, .012, .014))), .044, .01)], n=3, caps=(False, True))

# short navy pleated skirt: waist inside the cardigan hem, flaring to a pleated hem (12 alternating pleats)
sk = K.part('skirt', 'hips', (0, 0, .72), uv='tube', color=NAVY)
sk.tube([((0, 0, .725), .14, .1), ((0, .0, .61), .2, .15, [1.07, .93] * 5)],
        n=10, sq=.92, caps=(False, False))

# --- head: the kit's anime head (round soft young face), pastel straight fringe, high twin tails
# final pass (Judge 75): head x1.2 and a round wide face (as wide as brow-to-chin is tall), soft small chin
# owner (60, 'the head is too wide'): keep the 1.2x height, face width back to .285 (soft oval), head 2 cm lower on the collar
# owner pass 5 ('face still too wide'): face measured off the picture: visible skin at eye level = .62 x the cardigan
# shoulders and 1.39 x brow-to-chin, jaw (2.5 cm above the chin) .58 x the eye-level width: skull .245 wide, jaw .92,
# the side locks cover the edges so about .21 of skin shows at eye level; the hair stays big round it
K.head('neck', (0, -.02, 1.135), .312, width=.245, jaw=.92, style='anime', ears=False, mouth_w=1.3, color=SKIN)
# the texture mouth window moved to where the projected picture's mouth lands (z 1.176) and made taller for its open smile
K.marks['mouth'] = (0, K.marks['mouth'][1], 1.176); K._mouthsz = (.07, .045)
K.hair(front=.62, side=.42, back=.25, fringe=.12, side_len=.3, back_len=.15, thick=.5, lift=.16, clump=1, jitter=.3, points=1,
       show_brows=True, seed=3, color=HAIR)


def hair_tube(name, path, n=6):
    p = K.part(name, 'hair', tuple(path[0][0]), uv='tube', color=HAIR, share='hair')
    p.tube(path, n=n, caps=(False, False)); return p


# twin tails: from the top corner of the head out sideways, then down and outwards to the elbows, wide and faceted
# pass 5: each tail a wide FLAT faceted blade like the picture (about .20 wide, .07 deep, a flat hexagon = three long
# facets seen from the front), sprung up and out from the top corner, splitting into two pointed tips at the bottom
R0 = Vector(K.hair_point(76, .9, -.02))
TAIL = [(tuple(R0), .03, .03), ((.2, .008, 1.44), .05, .03), ((.258, .016, 1.33), .085, .033), ((.3, .022, 1.19), .1, .035),
        ((.33, .022, 1.05), .095, .033), ((.355, .018, .95), .07, .028)]
tl = K.part('hair_tail_L', 'hair', tuple(R0), uv='tube', color=HAIR, share='hair')
tl.tube(TAIL, n=6, caps=(False, True))
for (x0_, z0_), (x1_, z1_) in (((.33, .955), (.335, .835)), ((.385, .955), (.405, .855))):
    tl.tube([((x0_, .018, z0_), .034, .022), ((x0_ + (x1_ - x0_) * .5, .016, (z0_ + z1_) / 2), .02, .014), ((x1_, .012, z1_), 0, 0)], n=3, caps=(False, False))
# side locks: from the temple down past the jaw, moving in towards the chin and a little back as they fall
L0 = Vector(K.hair_point(68, .55, -.02))
hair_tube('hair_lock_L', [(tuple(L0), .032, .018), ((.135, -.03, 1.23), .03, .016), ((.13, -.025, 1.13), .02, .01), ((.118, -.02, 1.06), 0, 0)], n=4)   # over the cheek edges: ~.21 of skin shows between them   # ~20% of the face wide, outside the cheeks, to the jaw
# owner pass 3: a thick fringe standing 1.5 cm proud of the forehead with 5 pointed tips to the brows (one sheet,
# its top row on the shell, notches and tips just in front of the face)
_surf = K._hp['surf']; _A = lambda yaw: math.pi - math.radians(yaw)
YW = [-62 + 12.4 * i for i in range(11)]
top = [K.hair_point(y_, .74, -.012) for y_ in YW]
low = [tuple(_surf(_A(y_), .505 if i % 2 else .575, .016, 0)) for i, y_ in enumerate(YW)]
fr = K.part('hair_fringe', 'hair', tuple(K._hp['c']), uv='front', color=HAIR)   # its own island: the picture's fringe is projected onto it
for i in range(10):
    fr.face([top[i], top[i + 1], low[i + 1], low[i]])
# the ahoge: one thin strand standing up from the crown and curling forward
A0 = Vector(K.hair_point(10, 1.0, -.01))
hair_tube('hair_ahoge', [(tuple(A0), .012, .008), (tuple(A0 + Vector((.008, -.018, .05))), .008, .005), (tuple(A0 + Vector((.03, -.045, .058))), 0, 0)], n=3)
# the white ribbon bow round each tail's root: a knot and two broad wings fanning out (up-out and down-out)
rb = K.part('ribbon_L', 'hair', (.2, -.03, 1.445), uv='front', color=WHITE)
BK = Vector((.2, -.036, 1.445))
rb.tube([(tuple(BK + Vector((-.014, 0, -.004))), .02, .022), (tuple(BK + Vector((.014, 0, .004))), .02, .022)], n=4, caps=(False, False))
for d, ln, w in (((1, -.25, .95), .125, .068), ((1, .2, -.6), .115, .062)):   # big angled bows
    dv = Vector(d).normalized()
    rb.tube([(tuple(BK + dv * .008), .016, .012), (tuple(BK + dv * ln * .55), w * .8, .013), (tuple(BK + dv * ln), w, .01)], n=3, caps=(False, True))
for a, b in (('hair_tail_L', 'hair_tail_R'), ('hair_lock_L', 'hair_lock_R')):
    K.mirror(a, b, parent='hair').share = 'hair'
K.mirror('ribbon_L', 'ribbon_R', parent='hair')

# --- legs: white thigh-high socks (thigh + shin), bare skin between skirt and sock top, brown loafers
for sx, s in ((1, 'L'),):
    x0, xk, xa = .08, .08, .08   # straight, parallel legs (pass 6)
    th = K.part('thigh_L', 'hips', (x0, 0, .7), uv='tube', color=SOCK, island=(10, 12))
    th.tube([((x0 + .002, 0, .56), .072, .075), ((xk, -.006, .445), .055, .058)], n=4, caps=(False, False))
    st = K.part('skin_thigh_L', 'thigh_L', (x0, 0, .7), uv='tube', color=SKIN, island=(8, 6))
    st.tube([((x0, 0, .73), .082, .085), ((x0 + .002, 0, .556), .074, .077)], n=4, caps=(False, False))
    sh = K.part('shin_L', 'thigh_L', (xk, -.006, .445), uv='tube', color=SOCK, island=(10, 14))
    sh.tube([((xk, -.006, .455), .053, .056), ((xa, .008, .13), .028, .032)], n=4, caps=(False, False))
    ft = K.part('foot_L', 'shin_L', (xa, .008, .12), uv='side', color=SHOE, island=(12, 6))
    ft.tube([((xa, .035, .05), .038, .05), ((xa + .008, -.12, .03), .04, .03)], n=4, sq=.6, up=(0, 0, 1))

# --- arms: big balloon cardigan sleeves ~32 degrees out, gathered at a ribbed cuff that half covers the hand
SH, EL, WR = Vector((.13, .005, 1.03)), Vector((.212, .012, .88)), Vector((.31, .004, .712))   # sleeves 2 cm longer
d = (WR - EL).normalized(); du = (EL - SH).normalized()
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=CREAM)
ua.tube([(tuple(SH + Vector((-.03, 0, -.004))), .058, .056), (tuple(EL), .07, .066)], n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=CREAM)
fa.tube([(tuple(EL - du * .02), .07, .066), (tuple(EL + d * .09), .084, .076), (tuple(WR - d * .035), .068, .062)], n=6, caps=(False, False))
cf = K.part('sleeve_cuff_L', 'forearm_L', tuple(WR), uv='tube', color=CREAM, island=(14, 6))
cf.tube([(tuple(WR - d * .045), .058, .054), (tuple(WR + d * .012), .056, .052)], n=6, caps=(False, False))
W = WR + d * .0
hd = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=SKIN, density=1.3)
hd.tube([((W.x, W.y, W.z + .01), .02, .03), ((W.x + .002, W.y - .004, W.z - .035), .022, .04),
         ((W.x + .002, W.y - .007, W.z - .07), .018, .036), ((W.x + .001, W.y - .008, W.z - .095), .01, .022)], n=4, sq=.7, caps=(False, True))
hd.tube([((W.x - .006, W.y - .026, W.z - .02), .009, .009), ((W.x - .01, W.y - .042, W.z - .055), 0, 0)], n=3, caps=(False, False))   # the thumb
Rh = Matrix.Rotation(-math.atan2(d.x, -d.z) * .8, 3, 'Y')   # the hand follows the forearm's angle (a little less: relaxed wrist)
for v in hd.verts: v.x, v.y, v.z = W + Rh @ (v - W)
for a in ('thigh', 'skin_thigh', 'shin', 'foot', 'uparm', 'forearm', 'sleeve_cuff', 'hand'): K.mirror(a + '_L', a + '_R')

K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

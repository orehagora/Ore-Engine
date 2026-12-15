# c_dragonkid: streamer body for "cute dragon kid", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_dragon_kid_ref.png (front view only: depth, the back row and the tail are guessed).
# A chibi child about 3.3 heads tall in a soft green dragon onesie: a big padded hood up over the head (much wider than
# the face) with a blunt snout brow over the forehead, two sleepy cream eye discs and nostrils on top, three cream horns;
# a row of cream spikes down the back-left that shows past the outline from the front; the round face inside the hood
# with a choppy dark fringe and side locks, big brown eyes, blush and an open smile (texture mouth); baggy sleeves with
# cream cuffs, bare hands, a cream belly oval, baggy legs, padded feet with three cream claws, a short thick spiked tail.
# Measured off the picture (whole figure ~1.0 m to the centre horn tip): chin .61, eyes .716, hood .41 wide at .72
# (1.6x the torso), hood top .91, horn tips .98-1.0, shoulders .53, crotch .23, hands at .31-.39.
# Part names: the hood is headwear `hood` (the engine hides `hair` under any hood*), so the fringe and side locks are
# the head's own part `brows` (HEAD_OWN) and stay visible. Cream pieces use names no garment noun reaches in GROUPS:
# horns, dragon_eyes, crest, back_spikes, belly, cuff_L/R, claws_L/R, tail_spikes.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_dragonkid', out('c_dragonkid'), tex=(256, 128), tri_budget=(700, 1000))
GREEN, CREAM, SKIN, HAIR = '#54694e', '#b4a68a', '#b89076', '#2f241e'


def spike(part, base, d, length, r, n=4, rect=None):
    """A cone from a base point (sunk a little into the surface) along d: one ring and a tip."""
    d = Vector(d).normalized(); b = Vector(base) - d * .01
    part.tube([(tuple(b), r, r * .7), (tuple(b + d * length), 0, 0)], n=n, caps=(False, False), rect=rect,
              up=(0, 0, 1) if abs(d.z) < .9 else None)


# --- trunk: a chubby onesie body, hips to shoulders
hips = K.part('hips', None, (0, 0, .29), uv='tube', color=GREEN)
hips.tube([((0, .005, .2), .115, .1), ((0, 0, .31), .14, .112)], n=8, sq=.9, caps=(False, False))
TORSO = [((0, 0, .29), .142, .114), ((0, -.006, .38), .145, .122), ((0, -.002, .46), .138, .114),
         ((0, .004, .52), .124, .098), ((0, .01, .575), .07, .062)]
torso = K.part('torso', 'hips', (0, 0, .3), uv='frontback', color=GREEN)
torso.tube(TORSO, n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .01, .57), uv='tube', color=SKIN, island=(6, 6))
neck.tube([((0, .01, .55), .045, .045), ((0, .015, .64), .042, .042)], n=4, caps=(False, False))


def front_y(x, z, off):
    for (c0, w0, d0), (c1, w1, d1) in zip(TORSO, TORSO[1:]):
        if c0[2] <= z <= c1[2]:
            k = (z - c0[2]) / (c1[2] - c0[2]); cy, w, d = c0[1] + (c1[1] - c0[1]) * k, w0 + (w1 - w0) * k, d0 + (d1 - d0) * k
            return cy - d * math.sqrt(max(0, 1 - (x / w) ** 2 * .8)) - off
    return -.1 - off


# the cream belly oval, a soft plate 1.2 cm proud of the front (z .25-.57 in the picture; lower edge over the hips)
bl = K.part('belly', 'torso', (0, -.11, .4), uv='front', color=CREAM)
oval = lambda kx, kz, off: [(kx * .085 * math.sin(a), front_y(kx * .085 * math.sin(a), min(max(.415 + kz * .15 * math.cos(a), .295), .565), off),
                             .415 + kz * .15 * math.cos(a)) for a in [2 * math.pi * i / 8 for i in range(8)]]
low = [(x, y - .012 * (1 if z < .3 else 0), z) for x, y, z in oval(1, 1, .008)]  # the part over the hips stands out a little more
bl.loft([low, oval(.62, .62, .02), [(0, front_y(0, .415, .024), .415)]], caps=(False, False))

# --- head: the kit's anime head (big low eyes, round soft chin), fringe and side locks as the head's own 'brows'
K.head('neck', (0, -.025, .605), .26, width=.325, style='anime', nose=.6, mouth_w=1.35, ears=False, color=SKIN)
K.hair(front=.68, side=.4, back=.55, fringe=.3, side_len=.26, back_len=0, thick=.2, lift=.08, sub=2, points=1, jitter=.5,
       clump=2.2, sweep=.2, curl=.3, show_brows=True, face_locks=3, seed=2, color=HAIR)
K._commit_hair(); K._hair = None
hr = K.parts.pop('hair'); hr.name = 'brows'; K.parts['brows'] = hr

# --- the hood: 12 corners, crown to shoulders, open at the face from the brow down. The snout brow: the front corners
# of the two rings over the forehead pushed forward. Path runs top -> bottom so the opening runs to the lower end.
SN = lambda k: [1 + (k - 1) * f for f in (0, 0, 0, .35, .75, 1, 1, .75, .35, 0, 0, 0)]   # a soft rounded brow bulge
WX, WY = 1.15, 1.05   # the hood 1.15x wider than try 3 (clearly wider than the shoulders)
HOOD = [((0, .07, .975), 0, 0), ((0, .07, .958), .1 * WX, .11 * WY), ((0, .068, .918), .16 * WX, .17 * WY, SN(1.04)),
        ((0, .062, .866), .188 * WX, .19 * WY, SN(1.08)), ((0, .06, .812), .2 * WX, .195 * WY, SN(1.07)),
        ((0, .06, .742), .208 * WX, .19 * WY), ((0, .055, .672), .198 * WX, .18 * WY), ((0, .045, .61), .168 * WX, .16 * WY)]
hd = K.part('hood', 'head', (0, .05, .66), uv='frontback', color=GREEN)
hd.tube(HOOD, n=12, sq=1, caps=(False, False), gap=([3, 4, 5, 6, 7], 4))
# the hood's rim closes into a puffy ring that passes just below the chin and sits on the collar, hiding the neck
rim = K.part('hood_rim', 'hood', (0, .035, .58), uv='tube', color=GREEN)
rim.tube([((0, .035, .607), .176, .1), ((0, .035, .575), .195, .135), ((0, .03, .54), .165, .128)], n=10, caps=(False, False))


def hood_pt(yaw, z, off=0.0):
    """A point on the hood's outer surface: yaw 0 = front, 90 = the character's left; z between .565 and .952."""
    rs = HOOD[1:]
    for a, b in zip(rs, rs[1:]):
        if b[0][2] <= z <= a[0][2]:
            k = (z - a[0][2]) / (b[0][2] - a[0][2]); cy = a[0][1] + (b[0][1] - a[0][1]) * k
            rx, ry = a[1] + (b[1] - a[1]) * k, a[2] + (b[2] - a[2]) * k
            t = math.radians(yaw); return Vector((math.sin(t) * (rx + off), cy - math.cos(t) * (ry + off), z))


# sleepy eye discs on the hood's top front (cream, a lid line painted) and three cream horns
ey = K.part('dragon_eyes', 'hood', (0, -.08, .88), uv='front', color=CREAM)
for sx in (1, -1):
    nrm = Vector((sx * .22, -.82, .53)).normalized(); c = hood_pt(sx * 27, .895) + Vector((0, -.012, 0))
    ey.tube([(tuple(c), .053, .05), (tuple(c + nrm * .022), 0, 0)], n=8, caps=(False, False), up=(0, 0, 1))
hn = K.part('horns', 'hood', (0, .05, .93), uv='tube', color=CREAM)
hn.tube([((0, .045, .935), .048, .044), ((0, .05, .985), .03, .028), ((0, .055, 1.035), 0, 0)], n=4, caps=(False, False), rect=(0, 0, .4, 1))
for sx, r0 in ((1, (.4, 0, .7, 1)), (-1, (.7, 0, 1, 1))):
    hn.tube([((sx * .155, .045, .9), .042, .038), ((sx * .182, .04, .95), .027, .025), ((sx * .2, .035, .995), 0, 0)], n=4, caps=(False, False), rect=r0)

# the spike row down the back-left: on the hood, the back of the onesie and the tail (shows past the outline from the front)
cr = K.part('crest', 'hood', (0, .2, .8), uv='tube', color=CREAM)
for i, (z, ln, r) in enumerate(((.91, .065, .03), (.85, .085, .036), (.78, .09, .037), (.71, .085, .035), (.64, .07, .03))):
    p = hood_pt(112, z, -.012); spike(cr, p, (math.sin(math.radians(112)), -math.cos(math.radians(112)), .15), ln, r, rect=(i / 5, 0, (i + 1) / 5, 1))
bs = K.part('back_spikes', 'torso', (.1, .08, .45), uv='tube', color=CREAM)
for i, (z, ln, r) in enumerate(((.53, .085, .036), (.45, .078, .034), (.37, .062, .03))):
    a = math.radians(112); w, dd = .135, .114
    spike(bs, (math.sin(a) * w * .95, -math.cos(a) * dd * .95, z), (math.sin(a), -math.cos(a), .1), ln, r, rect=(i / 3, 0, (i + 1) / 3, 1))

# --- the short thick tail out behind the left hip, and its spikes
TAIL = [((0, .09, .27), .075, .07), ((.08, .17, .25), .068, .062), ((.17, .21, .225), .05, .045), ((.24, .22, .205), .03, .028), ((.29, .215, .19), 0, 0)]
tl = K.part('tail', 'hips', (0, .09, .27), uv='tube', color=GREEN)
tl.tube(TAIL, n=4, caps=(False, False))
ts = K.part('tail_spikes', 'tail', (.12, .2, .3), uv='tube', color=CREAM)
for i, (j, ln, r) in enumerate(((1, .06, .03), (2, .05, .025), (3, .035, .018))):
    c, rx, ry = TAIL[j]; spike(ts, (c[0], c[1], c[2] + ry * .85), (.25, .2, 1), ln, r, rect=(i / 3, 0, (i + 1) / 3, 1))

# --- legs: baggy onesie legs (two cheap rings each), padded feet, three cream claws at the toe
thl = K.part('thigh_L', 'hips', (.09, 0, .24), uv='tube', color=GREEN)
thl.tube([((.085, 0, .27), .075, .075), ((.095, -.005, .15), .072, .07)], n=4, caps=(False, False))
shl = K.part('shin_L', 'thigh_L', (.095, -.005, .15), uv='tube', color=GREEN)
shl.tube([((.095, -.005, .165), .07, .068), ((.1, 0, .075), .066, .066)], n=4, caps=(False, False))
ftl = K.part('foot_L', 'shin_L', (.1, 0, .07), uv='side', color=GREEN)
ftl.tube([((.1, .065, .05), .066, .05), ((.102, -.02, .055), .078, .057), ((.104, -.105, .038), .068, .038)], n=5, sq=.65, up=(0, 0, 1), caps=(False, True))
clw = K.part('claws_L', 'foot_L', (.104, -.13, .03), uv='front', color=CREAM)
for i, dx in enumerate((-.038, 0, .038)):
    spike(clw, (.104 + dx, -.1, .022), (0, -1, -.15), .03, .014, n=4)

# --- arms: baggy sleeves (upper arm, forearm flaring to the wrist), cream cuffs, bare chunky hands
SH, EL, WR = Vector((.13, .005, .51)), Vector((.205, .012, .405)), Vector((.258, .002, .315))   # ~30 degrees out, as the picture
from mathutils import Matrix
d = (WR - EL).normalized()
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=GREEN)
ua.tube([(tuple(SH + Vector((-.03, 0, -.012))), .055, .056), (tuple(SH + Vector((.012, 0, -.045))), .064, .064), (tuple(EL), .066, .064)],
        n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=GREEN)
fa.tube([(tuple(EL - d * .02), .065, .063), (tuple(WR - d * .04), .072, .07)], n=6, caps=(False, False))
cf = K.part('cuff_L', 'forearm_L', tuple(WR - d * .02), uv='tube', color=CREAM)
cf.tube([(tuple(WR - d * .05), .068, .066), (tuple(WR - d * .025), .078, .075), (tuple(WR + d * .005), .07, .068)], n=6, caps=(False, False))
W = WR
hdl = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=SKIN, density=1.3)
hdl.tube([((W.x, W.y, W.z + .01), .022, .032), ((W.x + .002, W.y - .004, W.z - .04), .026, .042),
          ((W.x + .002, W.y - .007, W.z - .075), .022, .038), ((W.x + .001, W.y - .008, W.z - .1), .012, .024)], n=5, sq=.7, caps=(False, True))
hdl.tube([((W.x - .01, W.y - .035, W.z - .02), .012, .013), ((W.x - .015, W.y - .052, W.z - .05), .009, .009)], n=4, caps=(False, True))
Rh = Matrix.Rotation(-math.atan2(d.x, -d.z), 3, 'Y')   # the hand follows the forearm's angle
for v in hdl.verts: v.x, v.y, v.z = W + Rh @ (v - W)
mirror_limbs(K)
K.mirror('cuff_L', 'cuff_R'); K.mirror('claws_L', 'claws_R')

relaxed_pose(K, head=(2, -3, -6), arm_out=0, elbow=(8, 14), knee=8)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))

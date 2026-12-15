# c_axolotl: streamer body for "cute axolotl", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_axolotl_ref.png (front view only; every depth is a guess).
# A chubby upright pink axolotl ~2.6 heads tall: a very wide flat head (1.6x the body's width, widest at the eyes),
# three feathery gill stalks each side (part 'ears', HEAD_OWN), big dark oval eyes set wide, a broad smile, a pale
# belly, a blue sailor collar with a V front (part 'collar') and a yellow neckerchief with a knot (part 'kerchief':
# a name no garment noun and no skin noun reaches, so it keeps its colour; 'neckerchief' would start with 'neck', which
# the skin noun reaches), short chunky arms 35 degrees out with flat four-finger hands, short legs, a flat finned tail
# sweeping out to the character's left (part 'tail').
# Measured off the picture (crown 1.15 m, 1 px = .001316 m, z = (992 - y_px) * .001316, centre x 766):
# crown 1.15, head widest +-.43 at z .91, chin ~.71, eyes x +-.251 z .937 (half .033 x .055), smile z .838 half w .18,
# blush x +-.297 z .838; gills: top root (.35, 1.05) tip (.52, 1.233), mid root (.39, .976) tip (.68, 1.036),
# low root (.396, .884) tip (.626, .819); collar z .69-.63 half w .235; knot z .588, kerchief tip z .443 half w .097;
# body half w .19 at .52, .26 at .29, .224 at .147; hands centre x .376 z .39, finger tips z .345; legs x +-.153 half
# .067, feet x +-.176 half .08; tail tip (.66, z .187), tail half height .1 at x .3, .066 at x .5.
import sys, os, json, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_axolotl', out('c_axolotl'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, GILL, BELLY, BLUE, YEL = '#f2a5b7', '#cf5a7c', '#eec0c4', '#6d90b6', '#e4aa69'
Y = Vector((0, 1, 0))


def flat_ring(c, s, t, w, th, n):
    """n points round centre c: wide (w) along s, thin (th) along t. Corner 0 lies on +s."""
    c, s, t = Vector(c), Vector(s).normalized(), Vector(t).normalized()
    return [c + s * math.cos(2 * math.pi * k / n) * w + t * math.sin(2 * math.pi * k / n) * th for k in range(n)]


# --- hips (inside the body) and the chubby pear-shaped body, widest at the belly
hips = K.part('hips', None, (0, 0, .2), uv='tube', color=SKIN, island=(8, 6))
hips.tube([((0, 0, .11), .17, .13), ((0, 0, .22), .2, .15)], n=6, caps=(True, False))
TORSO = [((0, 0, .14), .19, .15), ((0, -.008, .2), .24, .185), ((0, -.012, .29), .262, .2), ((0, -.012, .38), .242, .195),
         ((0, -.008, .48), .208, .175), ((0, -.002, .58), .178, .15), ((0, .005, .67), .12, .11)]
torso = K.part('torso', 'hips', (0, 0, .2), uv='frontback', color=SKIN, density=1.3)
torso.tube(TORSO, n=10, sq=.95, caps=(True, False))
neck = K.part('neck', 'torso', (0, 0, .64), uv='front', color=SKIN, island=(8, 6))
neck.tube([((0, -.01, .6), .13, .12), ((0, -.01, .75), .15, .13)], n=6, caps=(False, False))

# --- sailor collar: a flared ring over the shoulders with a V at the front down to the knot, a thick turned-down edge,
# longer at the back (the sailor flap)
def collar_ring(z, hw, hd, back_drop, front_z, front_y, n=12):
    pts = []
    for k in range(n):
        a = 2 * math.pi * k / n                       # k = 0 at the front
        x, y = math.sin(a) * hw, -math.cos(a) * hd
        zz = z - back_drop * max(0, -math.cos(a)) ** 1.5
        if k == 0: x, y, zz = 0, front_y, front_z
        pts.append(Vector((x, y, zz)))
    return pts
co = K.part('collar', 'torso', (0, 0, .66), uv='top', color=BLUE, density=1.4)
co.loft([collar_ring(.695, .15, .14, .0, .6, -.19), collar_ring(.62, .275, .23, .08, .58, -.214),
         collar_ring(.594, .27, .225, .08, .57, -.207)], caps=(False, False))

# --- neckerchief: a round knot at the bottom of the V and a triangle hanging from it
kc = K.part('kerchief', 'collar', (0, -.215, .59), uv='front', color=YEL, island=(14, 14))
kc.tube([((0, -.214, .608), .036, .026), ((0, -.228, .568), .038, .026)], n=6, caps=(True, True))
def kring(y, k):  # two flaps hanging from the knot, a notch between their tips
    return [Vector((-.105 * k, y, .56)), Vector((0, y - .01, .585)), Vector((.105 * k, y, .56)), Vector((.065 * k, y, .44)), Vector((0, y, .5)), Vector((-.065 * k, y, .44))]
kc.loft([kring(-.2, 1), kring(-.212, .97)], caps=(True, True))

# --- head: a very wide, flat ball of our own rings, widest at the eyes, face flat at the front
HEAD = [((0, -.01, .705), .2, .15), ((0, -.012, .745), .31, .21), ((0, -.012, .80), .395, .25), ((0, -.012, .87), .43, .265),
        ((0, -.01, .94), .425, .26), ((0, -.006, 1.01), .37, .235), ((0, 0, 1.075), .28, .2), ((0, .006, 1.125), .16, .13)]
hd = K.part('head', 'neck', (0, 0, .72), uv='face', color=SKIN, density=2.2)
HS = 1.06  # try 3: head width x1.06 (head to body width 1.53 -> 1.62 as in the picture)
HEAD = [(c, w * HS, d) for c, w, d in HEAD]
hd.tube(HEAD, n=12, sq=.9, caps=(True, True))
mo = K.part('mouth', 'head', (0, -.27, .838), island=(60, 9), uv='front', color=SKIN); mo.frames = ['closed', 'half', 'open']

# --- gills: three feathery stalks a side (HEAD_OWN 'ears'), flat fronds facing the front with saw-tooth edges
GILLS = [((.32, .02, 1.05), (.53, .09, 1.25), .07), ((.37, .03, .975), (.7, .1, 1.04), .075), ((.38, .03, .885), (.64, .09, .805), .068)]
ea = K.part('ears', 'head', (0, 0, .95), uv='front', color=GILL, density=1.3)
for sx in (1, -1):
    for r0, r1, w in GILLS:
        a, b = Vector((sx * r0[0] * HS, r0[1], r0[2])), Vector((sx * (r1[0] + r0[0] * (HS - 1)), r1[1], r1[2]))
        d = (b - a).normalized(); s = d.cross(Y).normalized()        # in the front plane, across the stalk
        t = s.cross(d).normalized()                                  # front-back: the frond's thin side
        rings = []
        for f, k in ((0, .6), (.26, 1.25), (.34, .72), (.55, 1.2), (.63, .68), (.82, .95)):
            rings.append(flat_ring(a + (b - a) * f, s, t, w * k, .016 * (1.2 - f), 4))
        rings.append([b])
        ea.loft(rings, caps=(False, False))

# --- tail: a flat fin from the back of the hips sweeping out to the character's left, tapering to a point
TP = [((.03, .16, .26), .11, .065), ((.17, .25, .22), .125, .05), ((.33, .31, .2), .11, .032), ((.48, .34, .205), .08, .02), ((.6, .35, .21), .04, .01)]
tl = K.part('tail', 'hips', (.03, .14, .26), uv='side', color=SKIN, density=1.2)
rings = []
for i, (c, h, th) in enumerate(TP):
    c = Vector(c); nxt = Vector(TP[min(i + 1, len(TP) - 1)][0]); prv = Vector(TP[max(i - 1, 0)][0])
    d = (nxt - prv).normalized(); side = Vector((0, 0, 1)).cross(d).normalized()
    r = flat_ring(c, (0, 0, 1), side, h, th, 6)
    r[0].z += h * .25; r[1].z += h * .12; r[5].z += h * .12                     # the top fin stands higher than the belly
    rings.append(r)
rings.append([Vector((.68, .355, .205))])
tl.loft(rings, caps=(True, False))

# --- legs: short thick stumps, flat round feet with toes painted
th = K.part('thigh_L', 'hips', (.15, 0, .16), uv='tube', color=SKIN, island=(10, 6))
th.tube([((.15, 0, .17), .075, .07), ((.155, -.005, .09), .07, .066)], n=6, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.155, -.005, .09), uv='tube', color=SKIN, island=(10, 6))
sh.tube([((.155, -.005, .1), .069, .065), ((.165, -.012, .04), .064, .06)], n=6, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.17, -.015, .04), uv='top', color=SKIN, density=1.3)
ft.tube([((.17, .045, .038), .075, .038), ((.18, -.1, .03), .085, .03)], n=6, sq=.8, up=(0, 0, 1), caps=(True, True))

# --- arms: short chunky arms 35 degrees out, flat four-finger hands facing the front with a thumb
SH, EL, WR = Vector((.17, 0, .535)), Vector((.29, -.012, .44)), Vector((.36, -.022, .365))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=SKIN, island=(12, 7))
ua.tube([(tuple(SH + Vector((-.03, 0, .0))), .055, .055), (tuple(EL), .052, .05)], n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=SKIN, island=(12, 7))
d = (WR - EL).normalized()
fa.tube([(tuple(EL - d * .01), .05, .05), (tuple(WR + d * .01), .045, .042)], n=6, caps=(False, False))
hn = K.part('hand_L', 'forearm_L', tuple(WR), uv='front', color=SKIN, density=1.6)
hdir = (d + Vector((0, 0, -.6))).normalized(); s = hdir.cross(Y).normalized(); t = s.cross(hdir).normalized()
hn.loft([flat_ring(WR, s, t, .046, .036, 6), flat_ring(WR + hdir * .055, s, t, .08, .032, 6),
         flat_ring(WR + hdir * .11, s, t, .078, .024, 6), [WR + hdir * .13]], caps=(False, False))
tb = WR + hdir * .035 - s * .05
hn.loft([flat_ring(WR + hdir * .02 - s * .03, hdir, t, .02, .016, 4), flat_ring(tb, hdir, t, .016, .013, 4), [tb + (hdir - s).normalized() * .03]], caps=(False, False))
for a_ in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand'): K.mirror(a_ + '_L', a_ + '_R')

# mouth_anim: the centre of the smile on the head island ('face' uv = flat from the front over the head's box);
# the three frames sit side by side in the 'mouth' strip. Written by finish().
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); dd = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / dd.x * (w - 1), y0 + .5 + (1 - (z - a.z) / dd.z) * (h - 1))
    (l, t_), (r, bt) = px(-.11, .875), px(.11, .79)
    mx, my, mw, mh = K.parts['mouth'].rect; fw = mw // 3
    tw, th_ = min(int(r - l) + 2, fw), min(int(bt - t_) + 2, mh)
    tx, ty = int(round((l + r) / 2 - tw / 2)), int(round(t_))
    K._manim = dict(target=[tx, ty, tw, th_], frames={n: [mx + i * fw, my, tw, th_] for i, n in enumerate(('closed', 'half', 'open'))})
    json.dump(dict(head_box=[list(a), list(b)], parts={n: [[min(v[i] for v in p.verts) for i in range(3)], [max(v[i] for v in p.verts) for i in range(3)]]
                   for n, p in K.parts.items() if p.verts}), open(os.path.join(K.out, 'marks.json'), 'w'))
    return used
K._pack = _pack

K.face_yaw = 20
K.finish(render=not os.environ.get('S_NORENDER'))

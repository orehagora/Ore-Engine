# c_duck: streamer body for "cute duck in a raincoat", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_duck_in_a_raincoat_ref.png (front view only; depth is a guess).
# A plump upright yellow duckling ~3 heads tall: a very big round head (wider than the coat), a three-leaf feather
# tuft on the forehead, tall dark eyes set wide, round pink blush, a wide flat orange bill (upper bill = part 'nose',
# HEAD_OWN; lower bill inside the head mesh so the texture mouth frames open it), a red bucket rain hat pushed back with
# a wide brim drooping low at the sides and back ('hat' + 'hat_brim'), a red raincoat (torso + 'collar' with two
# points + flared 'coat_skirt' + sleeves) with three gold buttons ('buttons': no garment noun reaches it), yellow
# three-fingered wing hands, a yellow belly under the hem, short orange legs (thighs) and teal wellies (shin + foot).
# Measured off the picture (991 px feet..y 25 hat top = 1.15 m, 1 px = .00119 m, z = (991 - y_px) * .00119,
# centre x 766): hat top 1.15, crown half .181 at 1.054 / .211 at 1.0, brim widest +-.369 at .822, back brim down to
# ~.63; head chin .638, widest +-.247 at .79, +-.207 at .68; eyes x +-.096 z .78-.87; bill top .80, bottom .68,
# half width .133; blush x +-.155 z .77; tuft .88-.98 x +-.09; coat collar .625, buttons z .563/.466/.363 x 0,
# coat +-.198 at .41, +-.228 at .34, hem .293 +-.245; belly to .2 (+-.183 at .25); hands x .265-.375 z .36-.45;
# legs x +-.095 half .032 z .155-.2; boots top .153 half .059, foot half .081 toe out.
import sys, os, json, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
from mathutils import Vector, Matrix
K = Kit('c_duck', out('c_duck'), tex=(256, 128), tri_budget=(700, 1000))
YEL, RED, BILL, TEAL, LEG, GOLD = '#efbb2d', '#c21d1a', '#e8821a', '#2f8683', '#be5503', '#b98a2e'

# --- belly (yellow, below the coat hem) and the coat body
hips = K.part('hips', None, (0, 0, .25), uv='tube', color=YEL, island=(16, 8))
hips.tube([((0, 0, .205), .12, .11), ((0, -.004, .24), .18, .16), ((0, -.004, .31), .2, .172)], n=10, caps=(True, False))
TORSO = [((0, -.004, .33), .222, .178), ((0, -.004, .42), .205, .168), ((0, -.002, .5), .195, .162),
         ((0, 0, .565), .178, .152), ((0, .004, .615), .13, .118)]
torso = K.part('torso', 'hips', (0, 0, .3), uv='frontback', color=RED, density=1.4)
torso.tube(TORSO, n=10, caps=(False, False))
# flared skirt of the coat (starts with 'coat': "red coat" / "red jacket" reach it)
sk = K.part('coat_skirt', 'hips', (0, 0, .4), uv='tube', color=RED)
sk.tube([((0, -.004, .43), .21, .172), ((0, -.006, .36), .23, .186), ((0, -.006, .293), .25, .2)], n=10, caps=(False, False))
neck = K.part('neck', 'torso', (0, 0, .6), uv='tube', color=YEL, island=(6, 6))
neck.tube([((0, 0, .58), .11, .1), ((0, 0, .665), .11, .1)], n=6, caps=(False, False))
# pointed shirt collar lying on the shoulders: the two front corners of the lower ring pulled down into points
co = K.part('collar', 'torso', (0, 0, .62), uv='tube', color=RED)
co.tube([((0, .004, .648), .128, .12), ((0, 0, .592), .2, .175)], n=10, caps=(False, False))
for v in co.verts:
    if v.z < .6 and v.y < -.1 and abs(v.x) < .07: v.z -= .06; v.y -= .008; v.x *= 1.3
# three gold buttons down the front: shallow 6-sided domes (a name no garment noun reaches keeps the gold)
bt = K.part('buttons', 'torso', (0, -.16, .46), uv='front', color=GOLD, island=(8, 20))
for z, yf in ((.563, -.153), (.466, -.163), (.363, -.18)):
    ring = [Vector((.029 * math.sin(a), yf - .002, z + .029 * math.cos(a))) for a in [2 * math.pi * (k + .5) / 6 for k in range(6)]]
    bt.loft([ring, [Vector((0, yf - .02, z))]], caps=(False, False))

# --- head: a big ball of our own 12-corner rings, widest at the bill line, top tucked into the hat
HEAD = [((0, 0, .625), .14, .13), ((0, -.005, .68), .212, .19), ((0, -.008, .75), .243, .215), ((0, -.008, .81), .247, .218),
        ((0, -.006, .875), .235, .21), ((0, -.002, .94), .2, .185), ((0, 0, .99), .13, .125)]
hd = K.part('head', 'neck', (0, 0, .64), uv='face', color=YEL, density=2.4)
hd.tube(HEAD, n=12, sq=.92, caps=(False, True))
# lower bill: a flat wedge in the head mesh under the upper bill (the texture mouth opens on its front)
hd.tube([((0, -.18, .693), .1, .026), ((0, -.25, .689), .104, .024), ((0, -.29, .69), .07, .016)], n=6, up=(0, 0, 1), caps=(False, True))
# upper bill: wide, flat, rounded, sticking out (HEAD_OWN 'nose')
nb = K.part('nose', 'head', (0, -.22, .755), uv='front', color=BILL, density=2)
nb.tube([((0, -.18, .768), .118, .044), ((0, -.24, .765), .138, .043), ((0, -.295, .757), .126, .035), ((0, -.318, .752), .076, .021)],
        n=8, sq=.8, up=(0, 0, 1), caps=(False, True))
# the strip of mouth pictures (no polygons): closed, half, open
mo = K.part('mouth', 'head', (0, -.29, .69), island=(48, 10), uv='front', color=BILL); mo.frames = ['closed', 'half', 'open']
# three-leaf feather tuft on the forehead (HEAD_OWN 'brows', so a hat swap keeps it)
tf = K.part('brows', 'head', (0, -.2, .9), uv='tube', color=YEL, island=(10, 10))
tf.lock([(0, -.212, .88), (0, -.228, .93), (0, -.216, .975)], .056, away=(0, 0, .85))
for sx in (-1, 1):
    tf.lock([(sx * .022, -.21, .88), (sx * .058, -.222, .915), (sx * .09, -.21, .945)], .044, away=(0, 0, .85))

# --- red bucket rain hat, pushed back: a round crown and a wide brim drooping low at the sides and back
HC = .955
hat = K.part('hat', 'head', (0, 0, 1.0), uv='tube', color=RED)
hat.tube([((0, 0, HC), .243, .228), ((0, .002, 1.02), .226, .212), ((0, .004, 1.08), .19, .178), ((0, .004, 1.125), .13, .122),
          ((0, .004, 1.15), 0, 0)], n=12, caps=(False, False))
br = K.part('hat_brim', 'hat', (0, 0, HC), uv='tube', color=RED, density=1.2)
N = 14
def brim_pt(a, k, dz=0.0, kr=1.0):
    """a: angle from the front (0) towards the character's left; k: 0 at the crown base .. 1 at the rim."""
    s, c = math.sin(a), math.cos(a)
    rx = .243 + (.37 - .243) * k; ry = .228 + ((.27 if c > 0 else .34) - .228) * k
    drop = (.0 * max(c, 0) ** 2 + .17 * s * s + .3 * max(-c, 0) ** 2) * k ** 1.3
    return Vector((rx * s * kr, -ry * c * kr, HC - drop + dz))
A = [2 * math.pi * (i + .5) / N for i in range(N)]
br.loft([[brim_pt(a, 0, .012, .95) for a in A], [brim_pt(a, .55) for a in A], [brim_pt(a, 1) for a in A],
         [brim_pt(a, 1, -.05, 1.015) for a in A], [brim_pt(a, 1, -.045, .93) for a in A]], caps=(False, False))
# tilt the hat back: front rides up over the tuft, back hangs behind the head
_tilt = Matrix.Translation((0, 0, HC)) @ Matrix.Rotation(-0.2, 4, 'X') @ Matrix.Translation((0, 0, -HC))
for _n in ('hat', 'hat_brim'):
    _p = K.parts[_n]; _p.pivot = _tilt @ _p.pivot
    for _v in _p.verts: _v[:] = _tilt @ _v

# --- legs: short orange legs (thigh), teal wellies (shin = shaft, foot)
th = K.part('thigh_L', 'hips', (.095, 0, .24), uv='tube', color=LEG, island=(8, 8))
th.tube([((.095, 0, .25), .04, .04), ((.097, 0, .14), .034, .034)], n=5, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.098, 0, .15), uv='tube', color=TEAL, island=(14, 10))
sh.tube([((.098, 0, .148), .064, .062), ((.1, -.002, .06), .058, .056)], n=6, caps=(True, False))
ft = K.part('foot_L', 'shin_L', (.1, -.01, .05), uv='front', color=TEAL, density=1.4)
ft.tube([((.1, .055, .045), .06, .045), ((.106, -.03, .042), .076, .042), ((.115, -.105, .032), .062, .032)],
        n=6, sq=.85, up=(0, 0, 1), caps=(True, True))

# --- arms: red sleeves ~35 degrees out, wide cuffs; yellow wing hands with three fingers
SH, EL, WR = Vector((.17, 0, .55)), Vector((.25, -.008, .47)), Vector((.31, -.016, .4))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=RED)
ua.tube([(tuple(SH + Vector((-.03, 0, .01))), .075, .08), (tuple(EL), .08, .08)], n=8, caps=(False, False))
d = (WR - EL).normalized()
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=RED)
fa.tube([(tuple(EL - d * .01), .079, .079), (tuple(WR - d * .03), .086, .085), (tuple(WR + d * .005), .088, .086)], n=8, caps=(False, True))
W = WR - d * .01
hn = K.part('hand_L', 'forearm_L', tuple(W), uv='front', color=YEL, density=1.8)
side = Vector((-d.z, 0, d.x)).normalized()
if side.x < 0: side = -side
hn.tube([(tuple(W), .05, .034), (tuple(W + d * .06), .068, .03), (tuple(W + d * .11), .04, .024), (tuple(W + d * .13), 0, 0)],
        n=6, sq=.8, caps=(False, False))
for sg in (-1, 1):
    a = math.radians(38 * sg); fd = (d * math.cos(a) + side * math.sin(a)).normalized()
    b = W + d * .065 + side * (.048 * sg)
    hn.tube([(tuple(b), .022, .016), (tuple(b + fd * .07), 0, 0)], n=4, caps=(False, False))
for a_ in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand'): K.mirror(a_ + '_L', a_ + '_R')

# mouth_anim: the target is the lower bill's pixels on the head island ('face' uv = flat from the front over the
# head's own box); the three frames sit side by side in the 'mouth' strip. Written by finish() into islands.json.
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); dd = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / dd.x * (w - 1), y0 + .5 + (1 - (z - a.z) / dd.z) * (h - 1))
    (l, t), (r, bt_) = px(-.105, .722), px(.105, .664)
    mx, my, mw, mh = K.parts['mouth'].rect; fw = mw // 3
    tw, th_ = min(int(r - l) + 2, fw), min(int(bt_ - t) + 2, mh)
    tx, ty = int(round((l + r) / 2 - tw / 2)), int(round(t))
    K._manim = dict(target=[tx, ty, tw, th_], frames={n: [mx + i * fw, my, tw, th_] for i, n in enumerate(('closed', 'half', 'open'))})
    json.dump(dict(head_box=[list(a), list(b)], parts={n: [[min(v[i] for v in p.verts) for i in range(3)], [max(v[i] for v in p.verts) for i in range(3)]]
                   for n, p in K.parts.items() if p.verts}), open(os.path.join(K.out, 'marks.json'), 'w'))
    return used
K._pack = _pack

K.face_yaw = 20
K.finish(render=not os.environ.get('S_NORENDER'))

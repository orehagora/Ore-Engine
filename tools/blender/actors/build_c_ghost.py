# c_ghost: streamer body for "cute ghost", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_ghost_ref.png (front view only; every depth is a guess).
# A little friendly sheet ghost: one smooth rounded body like an upside-down cup (head dome and sheet one continuous
# 16-corner shape, as c_penguin's pear), a scalloped hem whose points break the outline (hips), big dark oval eyes,
# round blush, an open D smile, two stubby arms with mitten hands, a lavender bow tie (part 'tie': GROUPS "tie" reaches
# it, so "red bow tie" recolours it) and a tiny striped party hat tilted to the character's left (part 'hat*').
# Rig: head = the dome above z .56 with the face, torso + hips = the rest of the sheet; neck, thighs, shins, feet are
# small stubs hidden inside the sheet.
# Measured off the picture (dome top 1.01 m, 1 px = .00125 m, z = (985 - y_px) * .00125, centre x 752):
# dome half w .129 at .98, .165 at .956, .2 at .931, .214 at .906, .241 at .856, .268 at .806, .276 at .731,
# .291 at .606; sheet .305 at .33, .331 at .23, .371 at .13, .404 at .056, hem points at 0; eyes x +-.11 z .766
# (half .039 x .069), blush x +-.164 z .675, mouth z .686-.608 half w .052, bow tie z .461-.579 half w .124,
# hands centre x .415 z .406 (half .048 x .065); hat cuff centre (.129, .963) half .106, pom (.226, 1.175) r .038,
# cone axis 24.6 degrees toward +x.
import sys, os, json, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
from mathutils import Vector, Matrix
K = Kit('c_ghost', out('c_ghost'), tex=(256, 128), tri_budget=(700, 1000))
WHITE, LAV, PURP, CUFF = '#f2eaee', '#ddd2e6', '#c4a3e0', '#9f86b8'
Y = Vector((0, 1, 0))
N = 16
DY = .82  # half depth / half width of the sheet


def ring(z, hw, hd, zoff=None, mul=None, n=N):
    """Same corner layout as tube(n, phase .5) on a vertical path: corner 0 at the back, front face flat."""
    pts = []
    for k in range(n):
        a = 2 * math.pi * (k + .5) / n; q = mul[k] if mul else 1.0
        pts.append(Vector((hw * q * math.sin(a), hd * q * math.cos(a), z + (zoff[k] if zoff else 0))))
    return pts


def flat_ring(c, s, t, w, th, n):
    c, s, t = Vector(c), Vector(s).normalized(), Vector(t).normalized()
    return [c + s * math.cos(2 * math.pi * k / n) * w + t * math.sin(2 * math.pi * k / n) * th for k in range(n)]


# --- hips: the lower sheet flaring out to the scalloped hem (lobes hang to z 0, notches at .05)
LOBE = [0 if k % 2 == 0 else .05 for k in range(N)]
LMUL = [1.03 if k % 2 == 0 else .97 for k in range(N)]
hips = K.part('hips', None, (0, 0, .2), uv='tube', color=WHITE, density=1.2)
# try 3: the flare moved into the torso (one smooth mesh); hips keep only the hem, so the part seam sits low
hips.loft([ring(.12, .368, .368 * DY), ring(.05, .4, .4 * DY), ring(.0, .404, .404 * DY, LOBE, LMUL)], caps=(False, False))
TORSO = [((0, 0, .12), .368, .368 * DY), ((0, 0, .2), .333, .333 * DY), ((0, 0, .3), .31, .31 * DY), ((0, 0, .41), .3, .3 * DY), ((0, 0, .52), .295, .295 * DY)]
torso = K.part('torso', 'hips', (0, 0, .2), uv='frontback', color=WHITE, density=1.3)
torso.tube(TORSO, n=N, caps=(False, False))
neck = K.part('neck', 'torso', (0, 0, .52), uv='tube', color=WHITE, island=(6, 6))
neck.tube([((0, 0, .48), .12, .1), ((0, 0, .57), .12, .1)], n=4, caps=(False, False))

# --- head: the dome, continuing the sheet's last ring, rounding to a soft top
HEAD = [((0, 0, .52), .295, .295 * DY), ((0, 0, .6), .29, .29 * DY), ((0, 0, .66), .286, .286 * DY), ((0, 0, .73), .278, .278 * DY),
        ((0, 0, .81), .266, .266 * .84), ((0, 0, .87), .236, .236 * .86), ((0, 0, .925), .2, .2 * .88),
        ((0, 0, .965), .15, .15 * .9), ((0, 0, .995), .085, .085 * .92), ((0, 0, 1.01), 0, 0)]
hd = K.part('head', 'neck', (0, 0, .55), uv='face', color=WHITE, density=2.2)
hd.tube(HEAD, n=N, caps=(False, False))
mo = K.part('mouth', 'head', (0, -.24, .65), island=(54, 14), uv='front', color=WHITE); mo.frames = ['closed', 'half', 'open']

# --- party hat: striped cone, a fat cuff, a pom; built upright at the origin then tilted onto the dome's left shoulder
hat = K.part('hat', 'head', (0, 0, 0), uv='tube', color=WHITE, density=1.4)
hat.tube([((0, 0, .0), .084, .084), ((0, 0, .07), .062, .062), ((0, 0, .14), .038, .038), ((0, 0, .2), .014, .014), ((0, 0, .214), 0, 0)],
         n=8, caps=(True, False))
cuff = K.part('hat_cuff', 'hat', (0, 0, 0), uv='tube', color=CUFF, island=(32, 8))
cuff.tube([((0, 0, -.03), .086, .086), ((0, 0, -.018), .104, .104), ((0, 0, .016), .104, .104), ((0, 0, .03), .09, .09)],
          n=10, caps=(False, False))
pom = K.part('hat_pom', 'hat', (0, 0, .225), uv='tube', color=PURP, island=(12, 8))
pom.tube([((0, 0, .19), 0, 0), ((0, 0, .2), .026, .026), ((0, 0, .222), .038, .038), ((0, 0, .246), .032, .032), ((0, 0, .26), 0, 0)],
         n=8, caps=(False, False))
HAT = Matrix.Translation((.14, -.02, .95)) @ Matrix.Rotation(math.radians(24.6), 4, 'Y') @ Matrix.Scale(1.12, 4)  # try 2: x1.12, out .015
for _n in ('hat', 'hat_cuff', 'hat_pom'):
    _p = K.parts[_n]; _p.pivot = HAT @ Vector(_p.pivot)
    for _v in _p.verts: _v[:] = HAT @ _v

# --- bow tie: a knot and two wings flaring out, sitting on the front of the sheet just under the mouth
tie = K.part('tie', 'torso', (0, -.25, .52), uv='front', color=PURP, density=1.6)
tie.tube([((0, -.252, .548), .024, .016), ((0, -.258, .52), .028, .018), ((0, -.252, .492), .024, .016)], n=6, caps=(True, True))
for sx in (1, -1):
    tie.tube([((sx * .015, -.246, .52), .014, .024), ((sx * .07, -.246, .52), .016, .046), ((sx * .118, -.232, .52), .013, .058)],
             n=6, up=(0, 0, 1), caps=(False, True))

# --- legs: tiny stubs hidden inside the sheet (the rig needs them)
th = K.part('thigh_L', 'hips', (.1, 0, .2), uv='tube', color=WHITE, island=(6, 6))
th.tube([((.1, 0, .2), .04, .04), ((.11, -.01, .13), .035, .035)], n=4, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.11, -.01, .13), uv='tube', color=WHITE, island=(6, 6))
sh.tube([((.11, -.01, .13), .035, .035), ((.12, -.02, .07), .03, .03)], n=4, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.12, -.02, .06), uv='top', color=WHITE, island=(6, 6))
ft.tube([((.12, .01, .06), .035, .02), ((.12, -.09, .06), .035, .02)], n=4, up=(0, 0, 1), caps=(True, True))

# --- arms: stubby sheet arms reaching out and down (longer than the picture's so the mittens reach a keyboard)
SH, EL, WR = Vector((.23, -.01, .57)), Vector((.33, -.02, .49)), Vector((.41, -.03, .425))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=WHITE, island=(14, 8))
ua.tube([(tuple(SH), .07, .064), (tuple(SH + (EL - SH) * .5), .066, .06), (tuple(EL), .06, .056)], n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=WHITE, island=(14, 8))
d = (WR - EL).normalized()
fa.tube([(tuple(EL - d * .012), .06, .056), (tuple(WR + d * .01), .052, .05)], n=6, caps=(False, False))
hn = K.part('hand_L', 'forearm_L', tuple(WR), uv='front', color=WHITE, density=1.6)
hdir = (d + Vector((0, 0, -.7))).normalized(); s = hdir.cross(Y).normalized(); t = s.cross(hdir).normalized()
hn.loft([flat_ring(WR, s, t, .048, .046, 6), flat_ring(WR + hdir * .04, s, t, .066, .06, 6), flat_ring(WR + hdir * .085, s, t, .066, .06, 6),
         flat_ring(WR + hdir * .122, s, t, .045, .042, 6), [WR + hdir * .138]], caps=(False, False))
tb = WR + hdir * .035 - s * .055 + Vector((0, 0, .01))      # the thumb bump, up and towards the body
up_in = (-s * .8 - hdir * .5).normalized()
hn.loft([flat_ring(tb - up_in * .01, hdir, t, .02, .018, 4), flat_ring(tb + up_in * .018, hdir, t, .017, .015, 4), [tb + up_in * .032]], caps=(False, False))
for a_ in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand'): K.mirror(a_ + '_L', a_ + '_R')

# mouth_anim: the smile on the head island ('face' uv = flat from the front over the head's box); the three frames sit
# side by side in the 'mouth' strip. Written by finish().
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); dd = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / dd.x * (w - 1), y0 + .5 + (1 - (z - a.z) / dd.z) * (h - 1))
    (l, t_), (r, bt) = px(-.065, .7), px(.065, .6)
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

# Signs, flags and course markers (sg_*) and hazards and traps (hz_*): two generic sets matching library/refs/signs_ref.png
# and hazards_ref.png (ASSET_ORDER.md table 1). The method of vc_piece.py copied (not imported: it runs on import): one
# model per run through the shared RProp path (glb + sidecar + grey texture + texel speckle), every face toned by the
# way it faces. All are level pieces (assets/level/<name>) facing -Y.
#   blender -b --factory-startup --python sh_piece.py -- <name>
# Faces are planar-mapped onto a square tone column at a fixed metres-per-column scale (square texels on round shapes).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
NAME = sys.argv[sys.argv.index('--') + 1]
P = RProp(NAME, 'level_piece', tex=(64, 64), budget=(20, 100))
TONE = dict(T=.45, F=-.12, S=-.7)   # tops, fronts, sides
import _rebuild_common as _RC
_run = _RC.subprocess.run

GRAIN = """import sys, numpy as np
from PIL import Image
t = sys.argv[1]; a = np.asarray(Image.open(t).convert('RGB')).astype(float)
rs = np.random.RandomState(7); H, W = a.shape[:2]
g = rs.choice([-.11, -.04, 0, .05, .09], size=(H, W))   # texel speckle in close tones
Image.fromarray(np.clip(a * (1 + g)[..., None], 0, 255).astype(np.uint8)).save(t)"""


def _grain_run(args, **kw):
    '''after the grey painter, speckle every texel in close tones (the biggest loss on 29 Nov was smooth fills)'''
    r = _run(args, **kw)
    if any(str(a).endswith('_rebuild_paint.py') for a in args):
        _run(['python', '-c', GRAIN, os.path.join(args[-1], 'texture.png')], check=True)   # Blender's python has no PIL
        if COLOUR:
            json.dump(COLOUR, open(os.path.join(args[-1], 'colour.json'), 'w'))
            _run(['python', '-c', PAINT, args[-1]], check=True)
    return r


COLOUR = {}   # part -> [base rgb, ncols, [[u0, v0, u1, v1, rgb] per column]]: full-colour paint; that part's tint is NEUTRAL
NEUTRAL = '#bcbcbc'   # the engine draws tex x tint x 2, so this tint shows a painted texture unchanged
PAINT = """import sys, json, numpy as np
from PIL import Image
d = sys.argv[1]; t = d + '/texture.png'; C = json.load(open(d + '/colour.json'))
a = np.asarray(Image.open(t).convert('RGB')).astype(float)
for e in json.load(open(d + '/islands.json'))['islands']:
    if e['part'] not in C or e.get('shares'): continue
    base, nc, marks = C[e['part']]; x, y, w, h = e['rect']; g = a[y:y + h, x:x + w].mean(2, keepdims=True) / 188
    o = g * np.array(base, float); cw = w / nc
    for c in range(nc):
        for u0, v0, u1, v1, col in marks:
            xs = int(c * cw + u0 * cw); xe = max(xs + 1, int(c * cw + u1 * cw)); ys = int(v0 * h); ye = max(ys + 1, int(v1 * h))
            o[ys:ye, xs:xe] = g[ys:ye, xs:xe] * np.array(col, float)
    a[y:y + h, x:x + w] = o
Image.fromarray(np.clip(a, 0, 255).astype(np.uint8)).save(t)"""


_RC.subprocess.run = _grain_run
LDIR = Vector((.45, -1, 0)).normalized()   # lit from the front-left, the camera sees the front and right


def toned(name, mat, tint, px, m, cols='TFS', **kw):
    """a part whose island holds one square px column per tone letter, each column m metres wide; returns a face maker"""
    P.part(name, mat, tint, island=(px * len(cols), px), **kw); R = {}
    for i, f in enumerate(cols):
        r = (i / len(cols), 0, (i + 1) / len(cols), 1); R[f] = r
        tone = [['r', 0, 0, 1, 1, TONE[f], 0]]; k = dict(kw); k['ops'] = tone + k.get('ops', []) if mat == 'sheet' else k.get('ops', []) + tone
        P.area(name, r, mat, **k)
    p = P.K.parts[name]

    def face(pts, c, tone=None):
        """one flat face, wound outward from the point c, mapped at m metres per column (square texels)"""
        Q = [Vector(q) for q in pts]; n = Vector()
        for a, b in zip(Q, Q[1:] + Q[:1]): n += a.cross(b)
        if n.length < 1e-10: return
        n.normalize()
        if c is not None and n.dot(sum(Q, Vector()) / len(Q) - Vector(c)) < 0: Q = Q[::-1]; n = -n
        k = tone or ('T' if n.z > .7 else 'S' if n.z < -.5 else 'F' if n.dot(LDIR) > .55 else 'S')
        ax = Vector((0, 0, 1)).cross(n); ax = Vector((1, 0, 0)) if ax.length < 1e-4 else ax.normalized(); ay = n.cross(ax)
        us = [q.dot(ax) for q in Q]; vs = [q.dot(ay) for q in Q]; du = (max(us) - min(us)) or 1e-6; dv = (max(vs) - min(vs)) or 1e-6
        r = R[k]; su, sv = min(1, du / m), min(1, dv / m)
        p.face(Q, [uvmap(r, (u - min(us)) / du * su, (v - min(vs)) / dv * sv) for u, v in zip(us, vs)])
    return face


def prism(F, A, B, cap=True, bottom=False):
    """walls between two rings (A below B), the top cap and optionally the bottom"""
    c = (sum(A, Vector()) + sum(B, Vector())) / (len(A) + len(B))
    for i in range(len(A)): F([A[i], A[(i + 1) % len(A)], B[(i + 1) % len(B)], B[i]], c)
    if cap: F(B, c)
    if bottom: F(A, c)


def box(F, lo, hi, bottom=False):
    x0, y0, z0 = lo; x1, y1, z1 = hi
    r = lambda z: [Vector(q) for q in ((x0, y0, z), (x1, y0, z), (x1, y1, z), (x0, y1, z))]
    prism(F, r(z0), r(z1), bottom=bottom)


def cyl(F, c, r0, r1, z0, z1, n=8, cap=True, phase=.5):
    prism(F, hring((c[0], c[1], z0), r0, r0, n, phase), hring((c[0], c[1], z1), r1, r1, n, phase), cap)


def lathe(F, prof, n=8, c=(0, 0), cap=True):
    """rings [(z, r)] bottom first; r = 0 ends in a tip"""
    rings = [[Vector((c[0], c[1], z))] if r == 0 else hring((c[0], c[1], z), r, r, n) for z, r in prof]
    mid = Vector((c[0], c[1], (prof[0][0] + prof[-1][0]) / 2))
    for A, B in zip(rings, rings[1:]):
        for i in range(n):
            q = [A[i % len(A)], A[(i + 1) % len(A)], B[(i + 1) % len(B)], B[i % len(B)]]
            q = [v for j, v in enumerate(q) if j == 0 or (v - q[j - 1]).length > 1e-6]
            if len(q) > 2 and (q[0] - q[-1]).length > 1e-6 or len(q) > 3: F(q, mid)
    if cap and len(rings[-1]) > 1: F(rings[-1], mid)


def beam4(F, a, b, w, caps=False):
    """a square beam w wide from a to b (braces, rope, chain)"""
    a, b = Vector(a), Vector(b); t = (b - a).normalized(); s = t.cross(Vector((0, 0, 1)) if abs(t.z) < .9 else Vector((1, 0, 0))).normalized() * w / 2; u = t.cross(s).normalized() * w / 2
    ring = lambda c: [c + s + u, c - s + u, c - s - u, c + s - u]
    prism(F, ring(a), ring(b), cap=caps, bottom=caps)


def torus(F, c, R, r, n=10, m=4, Fs=None):
    """a hoop standing in the XZ plane round c; Fs = face makers taken in turn per segment (stripes)"""
    def pt(i, j):
        a = 2 * math.pi * i / n; b = 2 * math.pi * (j + .5) / m; d = R + r * math.cos(b)
        return Vector((c[0] + d * math.cos(a), c[1] + r * math.sin(b), c[2] + d * math.sin(a)))
    for i in range(n):
        for j in range(m):
            q = [pt(i, j), pt(i + 1, j), pt(i + 1, j + 1), pt(i, j + 1)]
            a = 2 * math.pi * (i + .5) / n; (Fs[i % len(Fs)] if Fs else F)(q, Vector((c[0] + R * math.cos(a), c[1], c[2] + R * math.sin(a))))


def panel(F, pts, y, th):
    """a flat outline in XZ at depth y, th thick (front, back and rim)"""
    A = [Vector((x, y - th / 2, z)) for x, z in pts]; B = [Vector((x, y + th / 2, z)) for x, z in pts]
    prism(F, A, B, cap=True, bottom=True)


def settle():
    """centre the footprint and stand it on z = 0"""
    ps = [p for p in P.K.parts.values() if p.verts]; vs = [v for p in ps for v in p.verts]
    d = Vector(((min(v.x for v in vs) + max(v.x for v in vs)) / 2, (min(v.y for v in vs) + max(v.y for v in vs)) / 2, min(v.z for v in vs)))
    for p in ps: p.verts = [v - d for v in p.verts]; p.pivot = p.pivot - d; p._key = {}


WOOD = dict(grad=.05, noise=.12, ops=[['l', .3, 0, .3, 1, -.3, 1], ['l', .7, 0, .7, 1, -.25, 1]])
SOLID, made = True, 'any level: course and route markers (racing, platform, adventure, open world)'


def post(F, x, h, w=.07, cap=.1, y=0):
    """a square wooden post with a low pyramid cap"""
    prism(F, [Vector(q) for q in ((x - w, y - w, 0), (x + w, y - w, 0), (x + w, y + w, 0), (x - w, y + w, 0))],
          [Vector(q) for q in ((x - w, y - w, h), (x + w, y - w, h), (x + w, y + w, h), (x - w, y + w, h))], cap=False)
    lathe(F, [(h, w * 1.414), (h + cap, 0)], n=4, c=(x, y))


def foot(F, x, w, h, y=0):
    prism(F, [Vector(q) for q in ((x - w, y - w, 0), (x + w, y - w, 0), (x + w, y + w, 0), (x - w, y + w, 0))],
          [Vector(q) for q in ((x - w * .8, y - w * .8, h), (x + w * .8, y - w * .8, h), (x + w * .8, y + w * .8, h), (x - w * .8, y + w * .8, h))])


# ---- signs, flags and course markers ---------------------------------------------------------------------------
if NAME == 'sg_signpost':   # wooden signpost: square post, one wide blank plank board with cut corners on its front
    PO = toned('post', 'sheet', '#6e4426', 16, 1.6, **WOOD)
    BD = toned('board', 'sheet', '#8a5a32', 32, 1.2, grad=.05, noise=.12, ops=[['l', 0, .2, 1, .2, -.5, 1], ['r', .47, .32, .53, .38, -.9, 0], ['r', .47, .04, .53, .1, -.9, 0]])
    post(PO, 0, 1.4, .08, .08)
    c = .1; W, z0, z1 = .6, .88, 1.38
    panel(BD, [(-W + c, z0), (W - c, z0), (W, z0 + c), (W, z1 - c), (W - c, z1), (-W + c, z1), (-W, z1 - c), (-W, z0 + c)], -.11, .07)
    SOLID = [1.1, 1.63, .3]
    what, tags = 'wooden signpost: square post with a low pointed cap and one wide blank plank board with cut corners and two nails on its front', ['signpost', 'sign', 'board', 'marker', 'route', 'wood', 'town', 'path']
elif NAME == 'sg_flag':   # red pennant on a thin wooden pole, tapering to a point and waving
    PL = toned('pole', 'sheet', '#6e4426', 16, 2.0, **WOOD)
    CL = toned('cloth', 'fabric', '#b01c1c', 16, .8)
    cyl(PL, (0, 0), .045, .04, 0, 1.95, n=4)
    xs = [0, .3, .6, .92]; ys = [0, .07, -.02, .05]; top = [1.94, 1.86, 1.84, 1.74]; bot = [1.3, 1.42, 1.56, 1.74]
    for k in range(3):
        q = [(xs[k] + .03, ys[k], bot[k]), (xs[k + 1] + .03, ys[k + 1], bot[k + 1]), (xs[k + 1] + .03, ys[k + 1], top[k + 1]), (xs[k] + .03, ys[k], top[k])]
        if k == 2: q = q[:2] + q[3:]
        CL(q, None, 'F'); CL(q[::-1], None, 'S')
    SOLID = [.2, 1.95, .2]
    what, tags = 'red pennant flag on a thin wooden pole, the cloth tapering to a point and waving', ['flag', 'red flag', 'pennant', 'pole', 'marker', 'goal', 'capture', 'course']
elif NAME == 'sg_banner':   # sackcloth banner hung by loops from a sagging rope between two wooden posts
    PO = toned('posts', 'sheet', '#6e4426', 16, 2.0, **WOOD)
    RP = toned('rope', 'sheet', '#9a7848', 8, .3, grad=0, noise=.15, ops=[['l', k / 4, 0, (k + 1) / 4, 1, -.45, 1] for k in range(4)])
    CL = toned('cloth', 'fabric', '#ecd2a4', 32, 1.2)
    for x in (-.75, .75): post(PO, x, 1.9, .07, .08)
    sag = lambda x: 1.82 - .14 * (1 - (x / .75) ** 2)
    xs = [-.75, -.375, 0, .375, .75]
    for a, b in zip(xs, xs[1:]): beam4(RP, (a, 0, sag(a)), (b, 0, sag(b)), .035)
    cx = [-.55, -.18, .18, .55]; wv = [0, .04, -.03, .02]; bz = [.98, 1.0, .97, 1.02]
    for k in range(3):
        q = [(cx[k], -.03 + wv[k], bz[k]), (cx[k + 1], -.03 + wv[k + 1], bz[k + 1]), (cx[k + 1], -.03 + wv[k + 1], sag(cx[k + 1]) - .03), (cx[k], -.03 + wv[k], sag(cx[k]) - .03)]
        CL(q, None, 'F'); CL(q[::-1], None, 'S')
    SOLID = [1.64, 1.98, .14]
    what, tags = 'sackcloth banner: a pale blank cloth hung from a sagging rope between two square wooden posts', ['banner', 'cloth', 'rope', 'marker', 'finish', 'festival', 'course', 'village']
elif NAME == 'sg_arch':   # wooden gate arch: two posts on foot blocks, a long top beam and two corner braces
    PO = toned('wood', 'sheet', '#6e4426', 16, 2.4, **WOOD)
    FT = toned('feet', 'sheet', '#5a3a22', 8, .4, grad=.05, noise=.14)
    for x in (-.85, .85):
        prism(PO, [Vector(q) for q in ((x - .09, -.09, .2), (x + .09, -.09, .2), (x + .09, .09, .2), (x - .09, .09, .2))], [Vector(q) for q in ((x - .09, -.09, 1.95), (x + .09, -.09, 1.95), (x + .09, .09, 1.95), (x - .09, .09, 1.95))], cap=False)
        foot(FT, x, .17, .22)
        s = 1 if x > 0 else -1; beam4(PO, (x - s * .08, 0, 1.55), (x - s * .45, 0, 1.94), .08)
    box(PO, (-1.15, -.13, 1.95), (1.15, .13, 2.2), bottom=True)
    SOLID = [2.3, 2.16, .34]
    what, tags = 'wooden gate arch: two square posts on foot blocks, a long top beam overhanging both ends and two corner braces', ['arch', 'gate', 'gateway', 'marker', 'checkpoint', 'entrance', 'course', 'goal']
elif NAME == 'sg_ring':   # checkpoint ring: a red and white striped hoop on a short wooden post and a square foot
    RR = toned('ring_red', 'sheet', '#a82020', 8, .4, grad=0, noise=.12)
    RW = toned('ring_white', 'sheet', '#d8ccb8', 8, .4, grad=0, noise=.12)
    PO = toned('stand', 'sheet', '#6e4426', 16, .5, **WOOD)
    torus(None, (0, 0, .98), .5, .065, n=10, m=4, Fs=[RR, RW])
    prism(PO, [Vector(q) for q in ((-.05, -.05, .14), (.05, -.05, .14), (.05, .05, .14), (-.05, .05, .14))], [Vector(q) for q in ((-.05, -.05, .45), (.05, -.05, .45), (.05, .05, .45), (-.05, .05, .45))], cap=False)
    foot(PO, 0, .22, .15)
    SOLID = [1.16, 1.56, .44]
    what, tags = 'checkpoint ring: a red and white striped hoop standing upright on a short wooden post with a square foot', ['ring', 'hoop', 'checkpoint', 'marker', 'jump through', 'race', 'course', 'stunt']
elif NAME == 'sg_pad':   # round waypoint pad: a low red drum with a red and white target painted on top
    RD = toned('red', 'sheet', '#941c1c', 16, 1.7, grad=0, noise=.12)
    WH = toned('white', 'sheet', '#c8bca8', 16, 1.7, grad=0, noise=.12, cols='T')
    cyl(RD, (0, 0), .85, .85, 0, .2, n=12)
    for r, F_, z in ((.66, WH, .203), (.48, RD, .206), (.3, WH, .209), (.13, RD, .212)): F_(hring((0, 0, z), r, r, 12), Vector((0, 0, 0)), 'T')
    SOLID = [1.7, .17, 1.7]
    what, tags = 'round waypoint pad: a low red twelve-sided drum with a red and white target painted on its top', ['pad', 'waypoint', 'target', 'marker', 'checkpoint', 'spawn', 'goal', 'course']
elif NAME == 'sg_startline':   # start-finish marker: two wooden posts and a black and white chequered band near the top
    PO = toned('posts', 'sheet', '#6e4426', 16, 2.0, **WOOD)
    WB = toned('band_white', 'sheet', '#d8d4cc', 16, .2, grad=0, noise=.1, cols='FS')
    BB = toned('band_black', 'sheet', '#262426', 16, .2, grad=0, noise=.1, cols='F')
    for x in (-.75, .75): post(PO, x, 1.9, .07, .08)
    for x in (-.75, .75): foot(PO, x, .11, .06)
    for a in range(8):   # chequer squares as geometry: a painted chequer blurs at this size
        for b in range(2):
            x0, x1, z0, z1 = -.68 + a * .17, -.68 + (a + 1) * .17, 1.46 + b * .17, 1.46 + (b + 1) * .17
            ((BB if (a + b) % 2 else WB))([(x0, -.02, z0), (x1, -.02, z0), (x1, -.02, z1), (x0, -.02, z1)], None, 'F')
    WB([(-.68, .02, 1.46), (-.68, .02, 1.8), (.68, .02, 1.8), (.68, .02, 1.46)], None, 'S')
    SOLID = [1.72, 1.98, .22]
    what, tags = 'start and finish marker: two square wooden posts with a black and white chequered band stretched between them near the top', ['start', 'finish', 'start line', 'finish line', 'checkered', 'race', 'marker', 'course']
# ---- hazards and traps ------------------------------------------------------------------------------------------
elif NAME == 'hz_spikes':   # floor spikes: a square rusty iron plate with corner studs and nine tall pyramid spikes
    PL = toned('plate', 'sheet', '#4e3c3a', 16, 1.4, grad=.05, noise=.16, ops=[['r', a, b, a + .05, b + .05, .45, 0] for a in (.04, .91) for b in (.04, .91)] + [['l', 0, .5, 1, .5, -.25, 1]])
    SP = toned('spikes', 'sheet', '#6e6668', 8, .3, grad=.2, noise=.14)
    box(PL, (-.7, -.6, 0), (.7, .6, .1))
    for i in range(3):
        for j in range(3):
            x, y = -.42 + .42 * i + (.08 if j == 1 else 0), -.36 + .36 * j; h = (.6, .44, .52)[(i * 2 + j) % 3]
            lathe(SP, [(.1, .13), (.1 + h, 0)], n=4, c=(x, y), cap=False)
    SOLID = [1.4, .72, 1.2]
    what, tags = 'floor spikes: a square rusty iron plate with corner studs and nine tall grey pyramid spikes', ['spikes', 'spike trap', 'floor spikes', 'trap', 'hazard', 'dungeon', 'temple', 'platform']
elif NAME == 'hz_saw':   # round toothed saw blade sunk upright in a dark slot in a low metal base plate
    BL = toned('blade', 'sheet', NEUTRAL, 32, 1.2, grad=.1, noise=.2)
    COLOUR['blade'] = [[92, 88, 86], 3, [[.12, .1, .2, .7, [122, 52, 34]], [.42, .3, .48, .95, [110, 48, 32]], [.66, .05, .76, .5, [128, 58, 36]], [.84, .4, .9, .8, [104, 46, 30]], [.25, .55, .4, .6, [116, 50, 32]]]]
    BS = toned('base', 'sheet', '#4e4642', 16, 1.6, grad=.05, noise=.16, ops=[['r', .03, .4, .06, .6, .5, 0], ['r', .94, .4, .97, .6, .5, 0]])
    SL = toned('slot', 'plain', '#1a1616', 8, 1.4, cols='T')
    HB = toned('hub', 'sheet', NEUTRAL, 8, .3, grad=0, noise=.1)
    COLOUR['hub'] = [[44, 40, 40], 3, [[.38, .38, .62, .62, [130, 126, 120]]]]
    N, ro, ri, zc, zb = 16, .58, .42, .4, .1
    out = []
    for k in range(N):
        for a, r in ((k / N, ro), ((k + .85) / N, ri)): out.append(Vector((r * math.cos(2 * math.pi * a), 0, zc + r * math.sin(2 * math.pi * a))))
    out = [v for v in out if v.z >= zb]; e = math.sqrt(ri * ri - (zb - zc) ** 2)   # only the part above the slot
    out = [Vector((e, 0, zb))] + out + [Vector((-e, 0, zb))]; C = Vector((0, 0, zb)); n_ = len(out)
    for y, t in ((-.02, 'F'), (.02, 'S')):   # a fan round an inside point (the toothed outline is concave)
        for k in range(n_ - 1):
            q = [C + Vector((0, y, 0)), out[k] + Vector((0, y, 0)), out[k + 1] + Vector((0, y, 0))]
            BL(q if y < 0 else q[::-1], None, t)
    HB([(.13 * math.cos(math.pi * k / 3), -.03, zc + .13 * math.sin(math.pi * k / 3)) for k in range(6)], None, 'F')
    box(BS, (-.75, -.26, 0), (.75, .26, .1))
    SL([(-.66, -.06, .101), (.66, -.06, .101), (.66, .06, .101), (-.66, .06, .101)], Vector((0, 0, 0)), 'T')
    SOLID = [1.5, .9, .52]
    what, tags = 'saw blade trap: a big round blade with sixteen sharp teeth, dark steel with rust-red streaks and a dark hub with a centre bolt, sunk in a dark slot in a low metal base plate', ['saw', 'saw blade', 'trap', 'hazard', 'blade', 'spin', 'dungeon', 'factory']
elif NAME == 'hz_mine':   # round mine: a dark olive-grey drum with a red band, a red button on top and four fat square prongs
    MN = toned('body', 'sheet', '#585246', 16, .9, grad=.05, noise=.16)
    RD = toned('red', 'sheet', '#a01c1c', 16, .9, grad=0, noise=.14)
    lathe(MN, [(0, .4), (.1, .4)], n=8, cap=False)
    lathe(RD, [(.1, .41), (.22, .41)], n=8, cap=False)
    lathe(MN, [(.22, .4), (.42, .27)], n=8)
    lathe(RD, [(.42, .17), (.5, .16)], n=5)
    for k in range(4):   # fat square prongs: top, end and both sides
        a = math.pi / 4 + math.pi * k / 2; d = Vector((math.cos(a), math.sin(a), 0)); s = Vector((-d.y, d.x, 0)) * .1
        A = [d * .3 + s, d * .56 + s, d * .56 - s, d * .3 - s]
        lo = [v + Vector((0, 0, .04)) for v in A]; hi = [v + Vector((0, 0, .24)) for v in A]
        MN(hi, Vector((0, 0, 0)), 'T'); MN([lo[1], lo[2], hi[2], hi[1]], Vector((0, 0, .1)))
        MN([lo[0], lo[1], hi[1], hi[0]], d * .4 + Vector((0, 0, .1)) - s); MN([lo[2], lo[3], hi[3], hi[2]], d * .4 + Vector((0, 0, .1)) + s)
    SOLID = [1.12, .5, 1.12]
    what, tags = 'round mine: a dark olive-grey eight-sided drum with a red band, a red push button on top and four fat square prongs', ['mine', 'land mine', 'trap', 'hazard', 'explosive', 'bomb', 'war', 'boom']
elif NAME == 'hz_firepot':   # stone fire pot: a straight-walled dark stone bowl with a rim on a waisted foot, chunky blocky flames
    ST = toned('stone', 'sheet', '#5a4c46', 16, .9, grad=.05, noise=.18, ops=[['l', 0, .33, 1, .33, -.3, 1], ['l', 0, .66, 1, .66, -.3, 1], ['l', .5, 0, .5, .33, -.3, 1], ['l', .25, .33, .25, .66, -.3, 1], ['l', .75, .33, .75, .66, -.3, 1]])
    lathe(ST, [(0, .34), (.16, .25), (.28, .42), (.6, .44)], n=8, cap=False)
    O, I = hring((0, 0, .6), .48, .48, 8), hring((0, 0, .6), .36, .36, 8)
    for i in range(8): ST([O[i], O[(i + 1) % 8], I[(i + 1) % 8], I[i]], Vector((0, 0, 0)), 'T')
    def tongue(F, x, y, w, z0, z1):   # a blocky flame tongue: the faces the three-quarter camera sees (front, right, top)
        F([(x - w, y - w, z0), (x + w, y - w, z0), (x + w, y - w, z1), (x - w, y - w, z1)], None, 'F')
        F([(x + w, y - w, z0), (x + w, y + w, z0), (x + w, y + w, z1), (x + w, y - w, z1)], None, 'S')
        F([(x - w, y - w, z1), (x + w, y - w, z1), (x + w, y + w, z1), (x - w, y + w, z1)], None, 'T')
    FR = toned('glow_fire_red', 'sheet', '#c8281a', 8, .7, grad=.2, noise=.18)
    FO = toned('glow_fire_orange', 'sheet', '#f07818', 8, .7, grad=.2, noise=.18)
    FY = toned('glow_fire_yellow', 'sheet', '#f8d040', 8, .7, grad=.2, noise=.18)
    tongue(FR, 0, 0, .27, .5, .74)
    for x, y, w, z1 in ((-.13, -.1, .11, 1.08), (.14, -.06, .1, .96), (.02, .12, .12, 1.2)): tongue(FO, x, y, w, .74, z1)
    for x, y, w, z0, z1 in ((-.13, -.1, .055, 1.08, 1.34), (.02, .12, .06, 1.2, 1.5)): tongue(FY, x, y, w, z0, z1)
    SOLID = [.96, 1.38, .96]
    made = 'any level: a fire hazard or brazier (dungeon, temple, castle)'
    what, tags = 'stone fire pot: a straight-walled dark stone bowl with a rim on a waisted foot, chunky blocky flames red at the base, orange in the middle and yellow at the tips', ['fire', 'fire pot', 'brazier', 'flame', 'trap', 'hazard', 'temple', 'dungeon']
elif NAME == 'hz_bumper':   # round bumper post: a grey stone column between a red foot ring and a red top ring
    BD = toned('body', 'sheet', '#665a56', 16, 1.0, grad=.05, noise=.18)
    RM = toned('rim', 'sheet', '#a01c1c', 16, 1.0, grad=0, noise=.14, ops=[['l', 0, .5, 1, .5, -.25, 1]])
    lathe(RM, [(0, .42), (.14, .42)], n=8, cap=False)
    prism(RM, hring((0, 0, .14), .42, .42, 8), hring((0, 0, .14), .28, .28, 8), cap=False)
    lathe(BD, [(.14, .28), (.86, .28)], n=8, cap=False)
    prism(RM, hring((0, 0, .86), .28, .28, 8), hring((0, 0, .86), .36, .36, 8), cap=False)
    lathe(RM, [(.86, .36), (1.0, .36)], n=8, cap=False)
    BD(hring((0, 0, 1.0), .36, .36, 8), Vector((0, 0, 0)), 'T')
    SOLID = [.84, 1.0, .84]
    what, tags = 'round bumper post: a grey stone column with a wide red foot ring and a red top ring round a flat grey top', ['bumper', 'bounce', 'pinball', 'hazard', 'arena', 'kart', 'obstacle', 'knockback']
elif NAME == 'hz_pendulum':   # pendulum: a stout braced wooden frame with iron corner plates, a chain of dark links, a heavy half-moon blade
    FR = toned('frame', 'sheet', '#5e3c24', 16, 2.2, **WOOD)
    FT = toned('feet', 'sheet', '#4e4642', 8, .5, grad=.05, noise=.16)
    IP = toned('plates', 'sheet', '#2e2a2a', 8, .4, grad=0, noise=.12, ops=[['r', .15, .15, .3, .3, .6, 0], ['r', .7, .7, .85, .85, .6, 0]])
    CN = toned('chain', 'sheet', '#2e2a2a', 8, .2, grad=0, noise=.1, ops=[['r', .3, .2, .7, .8, -.6, 0]])
    BL = toned('blade', 'sheet', '#7a7672', 16, 1.4, grad=.1, noise=.18)
    BR = toned('blade_edge', 'sheet', '#9a1c1c', 16, 1.4, grad=0, noise=.14)
    for x in (-.8, .8):
        prism(FR, [Vector(q) for q in ((x - .12, -.12, .2), (x + .12, -.12, .2), (x + .12, .12, .2), (x - .12, .12, .2))], [Vector(q) for q in ((x - .12, -.12, 2.0), (x + .12, -.12, 2.0), (x + .12, .12, 2.0), (x - .12, .12, 2.0))], cap=False)
        foot(FT, x, .24, .2)
        s = 1 if x > 0 else -1; beam4(FR, (x - s * .1, 0, 1.55), (x - s * .48, 0, 1.99), .1)
        for z0, z1 in ((1.8, 2.24), (.2, .5)): IP([(x - .13, -.125, z0), (x + .13, -.125, z0), (x + .13, -.125, z1), (x - .13, -.125, z1)], None, 'F')   # iron corner plates
    box(FR, (-1.05, -.14, 2.0), (1.05, .14, 2.26))
    zc = 1.3
    for k in range(5):   # chain links, alternately facing front and side (the faces the camera sees)
        z0, z1, w = 1.98 - k * .136, 1.98 - k * .136 - .12, (.06, .03)[k % 2]
        CN([(-w, -.03, z1), (w, -.03, z1), (w, -.03, z0), (-w, -.03, z0)], None, 'F'); CN([(w, -.03, z1), (w, .03, z1), (w, .03, z0), (w, -.03, z0)], None, 'S')
    ang = [180 + 30 * k for k in range(7)]
    arc = lambda r, rz: [Vector((r * math.cos(math.radians(a)), 0, zc + rz * math.sin(math.radians(a)))) for a in ang]
    A, B = arc(.58, .56), arc(.48, .44); T_ = [Vector((v.x, 0, zc)) for v in B]   # outer edge, inside of the red edge, the flat top
    for y, t in ((-.03, 'F'), (.03, 'S')):
        for j in range(6):
            for P0, P1, F_ in ((A, B, BR), (B, T_, BL)):
                q = [P1[j], P1[j + 1], P0[j + 1], P0[j]] if P1 is B else [P0[j], P0[j + 1], P1[j + 1], P1[j]]
                q = [v + Vector((0, y, 0)) for v in q]
                if (q[0] - q[3]).length + (q[1] - q[2]).length < 1e-6: continue
                F_(q, Vector((0, -y * 200, zc)), t)
    SOLID = [2.1, 2.26, .48]
    what, tags = 'swinging pendulum blade trap: a stout braced wooden frame with iron corner plates on stone feet, a chain of dark links and a heavy steel half-moon blade with a red edge', ['pendulum', 'blade', 'axe', 'swing', 'trap', 'hazard', 'dungeon', 'temple']
elif NAME == 'hz_pit':   # square pit cover: a plank trapdoor in a dark iron frame with corner studs and a ring handle
    FR = toned('frame', 'sheet', '#4a3e3a', 16, 1.4, grad=.05, noise=.18, ops=[['r', a, b, a + .05, b + .05, .55, 0] for a in (.03, .48, .92) for b in (.03, .92)])
    TD = toned('planks', 'sheet', '#5e4228', 32, 1.2, grad=.05, noise=.16, ops=[['l', k / 5, 0, k / 5, 1, -.6, 1] for k in range(1, 5)], cols='TF')
    HD = toned('handle', 'sheet', '#2e2a2a', 8, .3, grad=0, noise=.1)
    O = [Vector(q) for q in ((-.7, -.7, 0), (.7, -.7, 0), (.7, .7, 0), (-.7, .7, 0))]
    T = [Vector(q) for q in ((-.7, -.7, .14), (.7, -.7, .14), (.7, .7, .14), (-.7, .7, .14))]
    I = [Vector(q) for q in ((-.6, -.6, .14), (.6, -.6, .14), (.6, .6, .14), (-.6, .6, .14))]
    prism(FR, O, T, cap=False)
    for i in range(4): FR([T[i], T[(i + 1) % 4], I[(i + 1) % 4], I[i]], Vector((0, 0, -1)), 'T')
    TD([Vector((-.6, -.6, .12)), Vector((.6, -.6, .12)), Vector((.6, .6, .12)), Vector((-.6, .6, .12))], Vector((0, 0, 0)), 'T')
    torus(HD, (.28, .02, .135), .1, .025, n=6, m=3)   # an iron ring lying... standing on the planks
    SOLID = [1.4, .25, 1.4]
    made = 'any level: a pit trap or hidden drop (dungeon, jungle, castle)'
    what, tags = 'square pit cover: a wooden plank trapdoor in a dark iron frame with corner studs and an iron ring handle', ['pit', 'trapdoor', 'trap', 'hazard', 'cover', 'hatch', 'dungeon', 'floor']
else:
    raise SystemExit('unknown model ' + NAME)

if NAME.startswith('hz_') and 'hazard' not in made and 'pit' not in made: made = 'any level: a trap or hazard (dungeon, platform, arena, factory)'
settle()
P.finish(describe=what, tags=tags + (['hazard'] if NAME.startswith('hz_') else ['sign']), solid=SOLID, made_for=made)

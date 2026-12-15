# Shared helpers for the ROOM props (streamer's room). One file per prop, run as:
#   blender -b --factory-startup --python tools\blender\props\<name>.py
# The prop file defines build(R) (geometry, through ps1kit faces only) and paint(T) (details on top of the
# automatic grey base coat) and ends with prop(...). The same file is re-run by system Python with --paint.
#
# How the texture is laid out: every helper (box, loft, tube, quad, poly) puts its polygons into a named PANEL of
# its part. Panels are packed into the part's island; panels.json gives each panel's pixel rect plus the painted
# light (from the real face normals), so paint(T) only adds details: T('wood', 'top_s').col('f').frame(...).
# Panel coordinates in paint are fractions, (0, 0) = top-left. A loft/box side panel is the strip of its columns:
# box = l, f, r, b (left, front, right, back as the viewer sees them from the front); caps are '<name>_c'.
import sys, os, json, math, subprocess, shutil

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
KITDIR = __import__('os').environ.get('PS1KIT_DIR', 'ps1kit')
sys.path.insert(0, KITDIR)
BASE = 188  # grey that tint x texture keeps the tint's brightness at
LIGHT = (-.35, -.55, .76)  # painted light: from the front, left and above

try:
    import bpy  # noqa
    from mathutils import Vector
    from ps1kit import Kit, _Forced
    IN_BLENDER = True
except ImportError:
    IN_BLENDER = False

MATS = (('glow', 'glow'), ('wood', 'wood'), ('metal', 'metal'), ('chrome', 'metal'), ('cushion', 'fabric'), ('fabric', 'fabric'), ('cloth', 'cloth'),
        ('blanket', 'cloth'), ('sheet', 'cloth'), ('curtain', 'cloth'), ('leather', 'leather'), ('screen', 'glass'), ('glass', 'glass'), ('leaf', 'leaf'),
        ('pot', 'clay'), ('card', 'card'), ('paper', 'card'), ('fur', 'fur'), ('plush', 'fur'), ('rubber', 'rubber'), ('ceramic', 'ceramic'))


def _mat_for(name):
    for k, m in MATS:
        if name.startswith(k): return m
    return 'plastic'


# ----------------------------------------------------------------------------------------------- Blender side
if IN_BLENDER:
    def _se(c, e): return math.copysign(abs(c) ** e, c)

    def _frame(t, face=None):
        t = t.normalized(); f = Vector(face) if face else (Vector((0, 0, 1)) if abs(t.y) > .95 else Vector((0, -1, 0)))
        f = f - t * f.dot(t); f = f.normalized() if f.length > 1e-6 else t.orthogonal().normalized()
        return f.cross(t).normalized(), f  # side, face  (vertical path: side = +X, face = front)

    def ring(c, rx, ry=None, n=6, t=(0, 0, 1), sq=1.0, phase=.5, face=None):
        """A ring of n points round centre c, square to direction t. Corner 0 is opposite `face` (default: the back;
        for a path along Y: the bottom), then the viewer's left, the face side in the middle, the viewer's right."""
        ry = rx if ry is None else ry; c = Vector(c); side, f = _frame(Vector(t), face)
        return [c - side * (rx * _se(math.sin(2 * math.pi * (k + phase) / n), sq)) - f * (ry * _se(math.cos(2 * math.pi * (k + phase) / n), sq)) for k in range(n)]

    def rect(x0, y0, x1, y1, z):
        """Box ring at height z: back-left, front-left, front-right, back-right (columns l, f, r, b)."""
        return [Vector((x0, y1, z)), Vector((x0, y0, z)), Vector((x1, y0, z)), Vector((x1, y1, z))]

    def _normal(pts):
        n = Vector()
        for i in range(len(pts)): a, b = pts[i], pts[(i + 1) % len(pts)]; n += Vector(((a.y - b.y) * (a.z + b.z), (a.z - b.z) * (a.x + b.x), (a.x - b.x) * (a.y + b.y)))
        return n.normalized() if n.length > 1e-9 else Vector((0, 0, 1))

    def _lit(n):
        d = n.dot(Vector(LIGHT).normalized()); return round(.78 + (.45 if d > 0 else .1) * d, 3)

    class Pt:
        """One kit part (= one tintable colour region) with its panels."""
        def __init__(s, room, p, mat): s.R, s.p, s.mat, s.panels, s.xf = room, p, mat, {}, None  # xf: optional function applied to every point (tilted pieces)

        def _panel(s, name, w, h, **hints):
            d = hints.pop('dens', 1.0); w, h = max(w, .012) * d, max(h, .012) * d
            if w > 5 * h: w = 5 * h  # long thin strips (poles, edges) are squeezed along their length
            if h > 5 * w: h = 5 * w
            pn = s.panels.get(name)
            if pn is None: pn = s.panels[name] = dict(w=w, h=h, faces=[], mat=hints.pop('mat', s.mat)); pn.update(hints)
            else: pn['w'], pn['h'] = max(pn['w'], w), max(pn['h'], h)
            return pn

        def _face(s, pn, pts, luv):
            s.p.face([s.xf(Vector(q)) for q in pts] if s.xf else pts, [(0, 0)] * len(pts)); pn['faces'].append((len(s.p.faces) - 1, luv))

        def poly(s, pts, name, uvs=None, out=None, **hints):
            """One flat polygon in its own panel. Without uvs it is seen square-on (u to the viewer's right, v up)."""
            P = [Vector(q) for q in pts]; n = _normal(P)
            if out is not None and n.dot(Vector(out)) < 0: n = -n
            elif out is None and n.dot(Vector(LIGHT)) < 0: n = -n
            ax = max(range(3), key=lambda i: abs(n[i]))
            if ax == 2: uu, vv = [q.x for q in P], [q.y for q in P]
            elif ax == 1: uu, vv = [q.x * (-1 if n.y > 0 else 1) for q in P], [q.z for q in P]
            else: uu, vv = [q.y * (1 if n.x > 0 else -1) for q in P], [q.z for q in P]
            w, h = max(uu) - min(uu), max(vv) - min(vv)
            if uvs is None: uvs = [((u - min(uu)) / max(w, 1e-9), (v - min(vv)) / max(h, 1e-9)) for u, v in zip(uu, vv)]
            pn = s._panel(name, w, h, **hints); pn['light'] = [[max(_lit(n), (pn.get('light') or [[0]])[0][0])]] if 'cols' not in pn else pn['light']; s._face(pn, P, list(uvs)); return s

        def quad(s, pts, name, **hints):
            """Four points bottom-left, bottom-right, top-right, top-left of the picture."""
            return s.poly(pts, name, uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], **hints)

        def loft(s, rings, name, caps=(True, True), skip=(), colnames=None, **hints):
            """Join rings (lists of points; a 1-point ring is a tip). Side panel `name`: columns across, first ring at
            the bottom unless it is the higher one. caps: per end False, True (panel name + '_c') or a panel name.
            skip: column numbers to leave out (faces nobody sees)."""
            R = [[Vector(q) for q in r] for r in rings]; n = max(len(r) for r in R)
            cs = [sum(r, Vector()) / len(r) for r in R]; d = [0.0]
            for a, b in zip(cs, cs[1:]): d.append(d[-1] + max((b - a).length, 1e-6))
            ref = max((r for r in R if len(r) == n), key=lambda r: sum((r[i] - r[(i + 1) % n]).length for i in range(n)))
            el = [(ref[i] - ref[(i + 1) % n]).length for i in range(n)]; per = sum(el); us = [0.0]
            for e in el: us.append(us[-1] + e / per)
            top_first = cs[0].z >= cs[-1].z - 1e-6; vs = [(1 - x / d[-1]) if top_first else x / d[-1] for x in d]
            # the side strip is as long as the surface really is (a flat disc of rings still gets room)
            run = sum(max(max((a[i % len(a)] - b[i % len(b)]).length for i in range(n)), 1e-4) for a, b in zip(R, R[1:]))
            pn = s._panel(name, per, run, **hints); light = []
            for j in range(len(R) - 1):
                A, B = R[j], R[j + 1]; row = []; mid = (cs[j] + cs[j + 1]) / 2
                for i in range(n):
                    i2 = (i + 1) % n
                    if len(A) == 1 and len(B) == 1: row.append(1.0); continue
                    if len(A) == 1: P, t = [A[0], B[i], B[i2]], [((us[i] + us[i + 1]) / 2, vs[j]), (us[i], vs[j + 1]), (us[i + 1], vs[j + 1])]
                    elif len(B) == 1: P, t = [A[i], A[i2], B[0]], [(us[i], vs[j]), (us[i + 1], vs[j]), ((us[i] + us[i + 1]) / 2, vs[j + 1])]
                    else: P, t = [A[i], A[i2], B[i2], B[i]], [(us[i], vs[j]), (us[i + 1], vs[j]), (us[i + 1], vs[j + 1]), (us[i], vs[j + 1])]
                    nn = _normal(P); c = sum(P, Vector()) / len(P)
                    if nn.dot(c - mid) < 0: nn = -nn
                    row.append(_lit(nn))
                    if i not in skip: s._face(pn, P, t)
                light.append(row)
            if 'light' not in pn:
                pn.update(light=light if not top_first else light, cols=us, rows=[1 - v for v in vs], soft=n > 4, colnames=colnames)
            for end, cap in ((0, caps[0]), (-1, caps[1])):
                if cap and len(R[end]) > 2:
                    other = cs[-1] if end == 0 else cs[0]
                    s.poly(R[end], cap if isinstance(cap, str) else name + '_c', out=cs[end] - other if (cs[end] - other).length > 1e-6 else None)
            return s

        def box(s, lo, hi, name, faces='lfrbtu', top=None, **hints):
            """A box from corner lo to corner hi. faces: which of left, front, right, back, top, under to make.
            top=(x0, y0, x1, y1): a different rectangle at the top (a tapered box). Panels: name (side strip, columns
            l f r b) and name + '_c' (top and underside)."""
            lo, hi = [min(a, b) for a, b in zip(lo, hi)], [max(a, b) for a, b in zip(lo, hi)]
            t = top or (lo[0], lo[1], hi[0], hi[1])
            return s.loft([rect(lo[0], lo[1], hi[0], hi[1], lo[2]), rect(t[0], t[1], t[2], t[3], hi[2])], name, caps=('u' in faces, 't' in faces),
                          skip=[i for i, c in enumerate('lfrb') if c not in faces], colnames='lfrb', **hints)

        def tube(s, path, name, n=6, sq=1.0, phase=.5, face=None, caps=(True, True), rect=False, **hints):
            """Rings along a path of (centre, half_width, half_depth) entries; (centre, 0, 0) is a tip."""
            cs = [Vector(q[0]) for q in path]; rings = []
            for i, q in enumerate(path):
                t = cs[min(i + 1, len(cs) - 1)] - cs[max(i - 1, 0)]
                k = math.sqrt(2) if rect and n == 4 else 1  # rect: n=4 with exact half sizes (a bar, a slab)
                rings.append([cs[i]] if q[1] == 0 and q[2] == 0 else ring(cs[i], q[1] * k, q[2] * k, n, t, sq, phase, face))
            s.loft(rings, name, caps, **hints); s.panels[name].setdefault('fu', .5 - phase / n); return s   # fu: where the face side (front / top) sits across the panel

    def rot(axis, deg, about=(0, 0, 0)):
        """A function turning points `deg` degrees about an axis ('x', 'y', 'z') through `about`: part.xf = rot(...)."""
        from mathutils import Matrix
        M = Matrix.Rotation(math.radians(deg), 3, axis.upper()); o = Vector(about)
        return lambda v: o + M @ (Vector(v) - o)

    def star_base(metal, wheel, r=.30, top=.42):
        """Swivel-chair foot: five spokes with casters and the gas column up to `top`."""
        for k in range(5):
            a = math.radians(90 + 72 * k); e = Vector((math.cos(a) * r, math.sin(a) * r, .065))
            metal.tube([((0, 0, .11), .028, .022), (e, .02, .014)], 'spoke', n=4, rect=True, face=(0, 0, 1), caps=(False, True))
            wheel.box((e.x - .022, e.y - .028, 0), (e.x + .022, e.y + .028, .055), 'caster', faces='lfrb')
        metal.tube([((0, 0, .07), .045, .045), ((0, 0, .15), .04, .04), ((0, 0, .17), .024, .024), ((0, 0, top), .024, .024)], 'column', n=6, caps=(True, False))

    class RKit(Kit):
        def _pack(s): return s.room._pack()   # one packing of ALL panels over the whole sheet (tighter than an island per part)

    class Room:
        def __init__(s, name, tex, budget):
            s.name = name; s.out = os.path.join(PROJ, 'assets', '_build', name)
            s.K = RKit(name, s.out, tex=tex, tri_budget=budget); s.K.room = s; s.pts = {}

        def part(s, name, color, mat=None, pivot=(0, 0, 0), parent=None):
            """One part per differently-coloured region, named by role; `glow...` parts glow in the game."""
            p = s.K.part(name, parent, pivot, None, 'tube', color); s.pts[name] = Pt(s, p, mat or _mat_for(name)); return s.pts[name]

        def _centre(s):
            """Origin to the centre of the footprint, bottom at z = 0."""
            vs = [v for pt in s.pts.values() for v in pt.p.verts]
            lo = [min(v[i] for v in vs) for i in range(3)]; hi = [max(v[i] for v in vs) for i in range(3)]
            sh = Vector((-(lo[0] + hi[0]) / 2, -(lo[1] + hi[1]) / 2, -lo[2]))
            for pt in s.pts.values():
                for v in pt.p.verts: v += sh
                pt.p.pivot += sh; pt.p._key = {}

        def _pack(s):
            """Shelf-pack every panel of every part into the sheet at the largest common scale, stretch the shelves to
            fill it, give each panel whole pixels, write the faces' uvs and panels.json."""
            W, H = s.K.W, s.K.H; P = [(pn, q, name) for pn, pt in s.pts.items() for name, q in pt.panels.items()]
            P.sort(key=lambda e: (-e[1]['h'], -e[1]['w']))
            def attempt(k):
                x = y = rh = 0; rows = [[]]
                for e in P:
                    w, h = max(3, round(e[1]['w'] * k)), max(3, round(e[1]['h'] * k))
                    if w > W: return None
                    if x + w > W: x, y, rh = 0, y + rh, 0; rows.append([])
                    if y + h > H: return None
                    rows[-1].append((e, w, h)); x += w; rh = max(rh, h)
                return rows
            lo_, hi_ = 1.0, 20000.0
            for _ in range(40):
                mid = (lo_ + hi_) / 2
                if attempt(mid): lo_ = mid
                else: hi_ = mid
            rows = attempt(lo_); toth = sum(max(h for _, _, h in r) for r in rows); fy = min(2.2, H / toth); y = 0; used = 0; out = {}
            for r in rows:
                rh = int(max(h for _, _, h in r) * fy); fx = min(2.2, W / sum(w for _, w, _ in r)); x = 0
                for (pn, q, name), w, h in r:
                    w2, h2 = int(w * fx), min(rh, int(h * fy)); q['px'] = (x, y, w2, h2); x += w2; used += w2 * h2
                y += rh
            E = .3
            for pn, pt in s.pts.items():
                pt.p.rect = (0, 0, W, H); out[pn] = {}
                for name, q in pt.panels.items():
                    X0, Y0, w, h = q['px']
                    for fi, luv in q['faces']:
                        t = []
                        for u, v in luv:
                            X = X0 + E + u * (w - 2 * E); Y = Y0 + E + (1 - v) * (h - 2 * E)
                            t.append(((X - .5) / (W - 1), 1 - (Y - .5) / (H - 1)))
                        pt.p.faces[fi] = (pt.p.faces[fi][0], _Forced(t))
                    out[pn][name] = dict(rect=list(q['px']), **{k: q[k] for k in ('mat', 'light', 'cols', 'rows', 'soft', 'colnames', 'grain', 'fu') if q.get(k) is not None})
            json.dump(dict(texture=[W, H], parts=out), open(os.path.join(s.out, 'panels.json'), 'w'))
            return used / (W * H)


# ------------------------------------------------------------------------------------------------- paint side
def _np():
    import numpy as np
    from PIL import Image, ImageFilter
    return np, Image, ImageFilter


def _noise(w, h, cw, ch, seed, amp):
    np, Image, _ = _np(); r = np.random.RandomState(seed % (2 ** 31)).rand(max(2, ch), max(2, cw))
    return 1 + amp * 2 * (np.asarray(Image.fromarray((r * 255).astype(np.uint8)).resize((w, h), Image.BICUBIC)) / 255.0 - .5)


def material(mat, w, h, seed=1, grain=None):
    """Grey material grain as a multiplier array (h, w) around 1.0."""
    np, Image, _ = _np(); yy, xx = np.mgrid[0:h, 0:w].astype(float); u = xx / max(w - 1, 1); v = yy / max(h - 1, 1)
    if grain is None: grain = 'h' if w >= h else 'v'
    if grain == 'v' and mat in ('wood', 'metal', 'card'): return material(mat, h, w, seed, 'h').T
    rs = np.random.RandomState(seed)
    if mat == 'wood':
        M = _noise(w, h, max(2, w // 14), h, seed, .09) * _noise(w, h, max(2, w // 6), max(2, h // 5), seed + 7, .05)
        for y in rs.choice(h, max(1, h // 5), replace=False):  # darker grain lines, broken
            a = rs.randint(0, max(1, w // 2)); b = a + rs.randint(max(2, w // 3), w + 1); M[y, a:b] *= rs.uniform(.84, .92)
        return M
    if mat == 'metal':
        return _noise(w, h, max(2, w // 10), h, seed, .04) + .13 * np.exp(-((u + v - .62) / .16) ** 2) - .1 * np.exp(-((u + v - 1.15) / .22) ** 2) + .06 * np.exp(-((u + v - 1.6) / .1) ** 2)
    if mat in ('fabric', 'cloth', 'leather'):
        try:
            import ps1cloth
            if mat == 'fabric': im = ps1cloth.weave(w, h, '#bcbcbc', cell=3, seed=seed, round_=0)
            elif mat == 'cloth': im = ps1cloth.folds(w, h, '#bcbcbc', seed=seed, round_=0, drop=0, strength=1.1)
            else: im = ps1cloth.leather(w, h, '#bcbcbc', seed=seed, round_=0)
            a = np.asarray(im.convert('L')).astype(float); return a / max(a.mean(), 1)
        except Exception:
            return _noise(w, h, w // 2, h // 2, seed, .08)
    if mat == 'card': return _noise(w, h, max(2, w // 3), h, seed, .035) * _noise(w, h, max(2, w // 8), max(2, h // 8), seed + 3, .05)
    if mat == 'fur': return _noise(w, h, max(2, w // 2), max(2, h // 3), seed, .12) * _noise(w, h, max(2, w // 6), max(2, h // 6), seed + 5, .06)
    if mat == 'clay': return _noise(w, h, max(2, w // 4), max(2, h // 2), seed, .06) * (1 + .04 * np.sin(v * h * 1.3))
    if mat == 'rubber': return _noise(w, h, max(2, w // 3), max(2, h // 3), seed, .05)
    if mat == 'leaf': return _noise(w, h, max(2, w // 3), max(2, h // 3), seed, .06) * (1.08 - .2 * np.abs(u - .5) * 2)
    if mat == 'glass': return 1.0 - .16 * (np.abs(u - .5) * 2) ** 3 - .16 * (np.abs(v - .5) * 2) ** 3 + .16 * np.exp(-((u * .8 + v - .55) / .12) ** 2) + .07 * np.exp(-((u * .8 + v - .82) / .05) ** 2)
    if mat == 'glow': return 1.2 - .22 * (np.abs(u - .5) * 2) ** 2 - .16 * (np.abs(v - .45) * 2) ** 2 + _noise(w, h, max(2, w // 4), max(2, h // 4), seed, .03) - 1
    if mat == 'ceramic': return _noise(w, h, max(2, w // 8), max(2, h // 8), seed, .03) + .16 * np.exp(-(((u - .38) / .1) ** 2 + ((v - .3) / .22) ** 2))
    return _noise(w, h, max(2, w // 6), max(2, h // 6), seed, .035) + .07 * np.exp(-((v - .12) / .1) ** 2) - .05 * v  # plastic


class Cv:
    """A rectangle of the texture; all coordinates are fractions of it, (0, 0) = top-left. Values are multipliers."""
    def __init__(s, T, x, y, w, h, info=None): s.T, s.x, s.y, s.w, s.h, s.info = T, x, y, max(w, 1), max(h, 1), info or {}
    @property
    def a(s): return s.T.M[s.y:s.y + s.h, s.x:s.x + s.w]
    @property
    def fu(s): return s.info.get('fu', .5)   # tubes: the middle of the front (or top) is here, not at .5
    def _x(s, f): return int(round(f * s.w))
    def _y(s, f): return int(round(f * s.h))
    def sub(s, x0, y0, x1, y1):
        X0, Y0 = s._x(x0), s._y(y0); return Cv(s.T, s.x + X0, s.y + Y0, max(s._x(x1) - X0, 1), max(s._y(y1) - Y0, 1))
    def col(s, i, j=None):
        """One column of a loft / box strip by number or by letter (l f r b); col(i, j) = columns i..j."""
        c = s.info['cols']; n = s.info.get('colnames') or ''
        i = n.index(i) if isinstance(i, str) else i; j = i if j is None else (n.index(j) if isinstance(j, str) else j)
        return s.sub(c[i], 0, c[j + 1], 1)
    def row(s, i, j=None):
        r = sorted(s.info['rows']); j = i if j is None else j; return s.sub(0, r[i], 1, r[j + 1])
    def mul(s, m): s.a[...] = s.a * m; return s
    def rect(s, x0, y0, x1, y1, m): c = s.sub(x0, y0, x1, y1); c.a[...] = c.a * m; return s
    def put(s, x0, y0, x1, y1, v): c = s.sub(x0, y0, x1, y1); c.a[...] = v; return s
    def hline(s, y, m=.7, x0=0, x1=1, hi=None, px=1):
        Y = min(max(s._y(y), 0), s.h - px); X0, X1 = s._x(x0), max(s._x(x1), s._x(x0) + 1); s.a[Y:Y + px, X0:X1] *= m
        if hi and Y + px < s.h: s.a[Y + px, X0:X1] *= hi
        return s
    def vline(s, x, m=.7, y0=0, y1=1, hi=None, px=1):
        X = min(max(s._x(x), 0), s.w - px); Y0, Y1 = s._y(y0), max(s._y(y1), s._y(y0) + 1); s.a[Y0:Y1, X:X + px] *= m
        if hi and X + px < s.w: s.a[Y0:Y1, X + px] *= hi
        return s
    def frame(s, x0=0, y0=0, x1=1, y1=1, m=.68, hi=1.1, fill=None):
        """A drawn rectangle (drawer front, panel, bezel): dark outline, a light line inside its top and left."""
        c = s.sub(x0, y0, x1, y1); a = c.a
        if fill: a[...] = a * fill
        if c.w > 4 and c.h > 4 and hi: a[1, 1:-1] *= hi; a[1:-1, 1] *= (1 + (hi - 1) * .6)
        a[0, :] *= m; a[-1, :] *= m * .92; a[:, 0] *= m; a[:, -1] *= m * .92; return c
    def dot(s, x, y, r=1.5, m=.6, hi=None):
        np = _np()[0]; yy, xx = np.mgrid[0:s.h, 0:s.w]; cx, cy = x * (s.w - 1), y * (s.h - 1); d = (xx - cx) ** 2 + (yy - cy) ** 2
        s.a[d <= r * r] *= m
        if hi: s.a[(xx - cx + r * .4) ** 2 + (yy - cy + r * .4) ** 2 <= (r * .35) ** 2] *= hi / m
        return s
    def ring(s, x, y, r, m=.6, t=1.0):
        np = _np()[0]; yy, xx = np.mgrid[0:s.h, 0:s.w]; d = np.sqrt((xx - x * (s.w - 1)) ** 2 + (yy - y * (s.h - 1)) ** 2); s.a[np.abs(d - r) <= t / 2] *= m; return s
    def line(s, x0, y0, x1, y1, m=.7):
        n = max(abs(s._x(x1) - s._x(x0)), abs(s._y(y1) - s._y(y0)), 1)
        for k in range(n + 1):
            X = min(max(int(round((x0 + (x1 - x0) * k / n) * (s.w - 1))), 0), s.w - 1); Y = min(max(int(round((y0 + (y1 - y0) * k / n) * (s.h - 1))), 0), s.h - 1); s.a[Y, X] *= m
        return s
    def grad(s, top=1.08, bottom=.86):
        np = _np()[0]; s.a[...] = s.a * np.linspace(top, bottom, s.h)[:, None]; return s
    def gradx(s, left=1.08, right=.86):
        np = _np()[0]; s.a[...] = s.a * np.linspace(left, right, s.w)[None, :]; return s
    def mat(s, name, seed=3, grain=None, level=1.0):
        """Repaint this rectangle with another material (keeps nothing of what was there)."""
        s.a[...] = material(name, s.w, s.h, seed, grain) * level; return s
    def grid(s, nx, ny, m=.72, hi=1.08):
        """Evenly spaced raised cells (keys, tiles, speaker grille): dark gaps, a light top-left on each cell."""
        for i in range(nx + 1): s.vline(min(i / nx, .999), m, hi=hi if i < nx else None)
        for j in range(ny + 1): s.hline(min(j / ny, .999), m, hi=hi if j < ny else None)
        return s
    def stripes(s, n, m=.8, vertical=False, duty=.5):
        for i in range(n):
            a, b = i / n, (i + duty) / n
            if vertical: s.rect(a, 0, b, 1, m)
            else: s.rect(0, a, 1, b, m)
        return s


class Tex:
    def __init__(s, out):
        np = _np()[0]; s.out = out; d = json.load(open(os.path.join(out, 'panels.json'))); s.W, s.H = d['texture']; s.parts = d['parts']
        s.M = np.full((s.H, s.W), .9); s.np = np

    def __call__(s, part, panel):
        q = s.parts[part][panel]; x, y, w, h = q['rect']; return Cv(s, x, y, w, h, q)

    def has(s, part, panel): return panel in s.parts.get(part, {})

    def auto(s):
        """Base coat of every panel: painted light from the real face normals x material grain x edge wear."""
        np, Image, ImageFilter = _np(); seed = 0
        for part, pans in s.parts.items():
            for name, q in pans.items():
                seed += 1; x, y, w, h = q['rect']; L = np.array(q.get('light') or [[1.0]], float)
                cols = q.get('cols') or [0, 1]; rows = sorted(q.get('rows') or [0, 1])
                if q.get('rows') and q['rows'][0] > q['rows'][-1]: L = L[::-1]
                lit = np.ones((h, w))
                for j in range(L.shape[0]):
                    for i in range(L.shape[1]):
                        X0, X1 = int(round(cols[i] * w)), int(round(cols[i + 1] * w)); Y0, Y1 = int(round(rows[j] * h)), int(round(rows[j + 1] * h))
                        lit[Y0:max(Y1, Y0 + 1), X0:max(X1, X0 + 1)] = L[j, i]
                if q.get('soft') and w > 3:  # round things: blend the facets into a soft cylinder shade (wrapping round the seam)
                    k = max(1, w // (2 * L.shape[1])); pad = np.concatenate([lit[:, -3 * k:], lit, lit[:, :3 * k]], 1)
                    ker = np.hanning(2 * k + 3)[1:-1]; ker /= ker.sum(); pad = sum(np.roll(pad, d - k, 1) * ker[d] for d in range(2 * k + 1)); lit = pad[:, 3 * k:3 * k + w]
                if q['mat'] == 'glow': lit = 1 + (lit - lit.mean()) * .3  # a glowing part is bright all round
                M = lit * material(q['mat'], w, h, seed, q.get('grain'))
                M *= np.linspace(1.04, .93, h)[:, None]  # every face is a little darker towards its lower edge
                if q.get('soft'):
                    if h > 5: M[0, :] *= 1.06; M[-1, :] *= .86
                else:
                    for i in range(len(cols) - 1):  # hard-edged faces: a caught light on the upper edge, dark at the sides and foot
                        X0, X1 = int(round(cols[i] * w)), max(int(round(cols[i + 1] * w)), int(round(cols[i] * w)) + 1)
                        if X1 - X0 > 5 and h > 5: M[0, X0:X1] *= 1.08; M[-1, X0:X1] *= .84; M[:, X0] *= .9; M[:, X1 - 1] *= .88
                s.M[y:y + h, x:x + w] = M
        return s

    def save(s):
        np, Image, _ = _np(); g = np.clip(BASE * s.M, 92, 246).astype(np.uint8)
        used = np.zeros_like(g, bool)
        for pans in s.parts.values():
            for q in pans.values(): x, y, w, h = q['rect']; used[y:y + h, x:x + w] = True
        assert g[used].std() > 5, 'texture is flat (std %.1f)' % g[used].std()  # self-check: never a flat fill
        Image.fromarray(np.dstack([g, g, g]), 'RGB').save(os.path.join(s.out, 'texture.png'))  # R = G = B: grey only, the game tints it
        print('PAINT ok: grey %d..%d, mean %.0f, std %.1f' % (g[used].min(), g[used].max(), g[used].mean(), g[used].std()))


# ------------------------------------------------------------------------------------------------------ entry
def prop(name, build, paint=None, tex=(128, 128), budget=(40, 350), describe='', tags=(), mount='floor'):
    """Build (in Blender) or paint (system Python, --paint) one prop and copy the finished files to assets/props."""
    out = os.path.join(PROJ, 'assets', '_build', name); script = os.path.abspath(sys.modules['__main__'].__file__)
    if '--paint' in sys.argv:
        T = Tex(out).auto()
        if paint: paint(T)
        T.save(); return
    if not IN_BLENDER: raise SystemExit('run with: blender -b --factory-startup --python ' + script)
    R = Room(name, tex, budget); build(R); R._centre()
    for f in ('texture.png', 'islands.json'):
        if os.path.exists(os.path.join(out, f)): os.remove(os.path.join(out, f))  # a fresh layout every build
    R.K.finish(render=False)
    r = subprocess.run(['python', script, '--paint'], capture_output=True, text=True); print(r.stdout, r.stderr, flush=True)
    if r.returncode: raise SystemExit('paint failed')
    st = R.K.finish()
    dst = os.path.join(PROJ, 'assets', 'props', name); os.makedirs(dst, exist_ok=True)
    shutil.copy(os.path.join(out, name + '.glb'), os.path.join(dst, name + '.glb')); shutil.copy(os.path.join(out, 'sheet.png'), os.path.join(dst, 'sheet.png'))
    scores = {}
    sp = os.path.join(HERE, '_room_scores.json')
    if os.path.exists(sp): scores = json.load(open(sp))
    side = dict(name=name, kind='prop', path='res://assets/props/%s/%s.glb' % (name, name), describe=describe, tags=list(tags) + [mount],
                size=[st['width'], st['height'], st['depth']], triangles=st['tris'], parts={n: pt.p.color for n, pt in R.pts.items()},
                score=scores.get(name, 0), made_for='streamer room template')
    json.dump(side, open(os.path.join(dst, name + '.json'), 'w'), indent=1)
    print('PROP', name, 'tris', st['tris'], 'size', side['size'], 'parts', list(side['parts']), flush=True)

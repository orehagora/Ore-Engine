# Shared helpers for the GAME LEVEL props (outdoor and dungeon pieces). Every polygon goes through ps1kit
# (part.face); nothing here adds a ready-made shape. A build script does:
#   from _level_common import *
#   P = Prop('crate', tex=(64, 64), budget=(30, 170))
#   w = P.part('wood', 'planks', '#8a6238', n=4)          # one kit part per tinted region; material = grey paint
#   box(w, (-.4, -.4, 0), (.4, .4, .8), each=True, top=FULL)
#   P.finish(describe='...', tags=[...], solid=True, made_for='...')
# finish() builds once without rendering (to get the island layout), paints texture.png in GREY with
# _level_paint.py (system python), builds again with renders, then copies glb + sheet + sidecar to assets/level.
import sys, os, json, math, subprocess, shutil, random
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
SCORES = os.path.join(HERE, '_level_scores.json')
FULL = (0, 0, 1, 1)
try:
    sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
    from ps1kit import Kit
    from mathutils import Vector
except ImportError:  # run with plain python only to refresh sidecar scores (see the bottom)
    Kit = None


def uvmap(rect, u, v): return (rect[0] + u * (rect[2] - rect[0]), rect[1] + v * (rect[3] - rect[1]))


def sub(rect, u0, v0, u1, v1):
    """a sub-rectangle of a rect (all 0..1)"""
    return uvmap(rect, u0, v0) + uvmap(rect, u1, v1)


def _se(c, e): return math.copysign(abs(c) ** e, c)


def hring(c, rx, ry=None, n=8, phase=.5, sq=1.0, mul=None):
    """A horizontal ring of n points round c=(x, y, z). Corner 0 is at the back (+Y), going round by +X to the front.
    n=4 with sq=.01 is a rectangle of half sizes rx, ry."""
    ry = rx if ry is None else ry; out = []
    for k in range(n):
        a = 2 * math.pi * (k + phase) / n; q = mul[k] if mul else 1.0
        out.append(Vector((c[0] + rx * q * _se(math.sin(a), sq), c[1] + ry * q * _se(math.cos(a), sq), c[2])))
    return out


def xring(x, c, ry, rz=None, n=8, phase=.5, sq=1.0, mul=None):
    """A ring standing in the YZ plane at x, round c=(y, z). Corner 0 is at the bottom, the middle corner at the top."""
    rz = ry if rz is None else rz; out = []
    for k in range(n):
        a = 2 * math.pi * (k + phase) / n; q = mul[k] if mul else 1.0
        out.append(Vector((x, c[0] + ry * q * _se(math.sin(a), sq), c[1] - rz * q * _se(math.cos(a), sq))))
    return out


def flat(p, pts, rect=FULL):
    """One flat polygon; its picture is the rect seen square-on (u along the horizontal, v up or back)."""
    P = [Vector(q) for q in pts]; nrm = Vector()
    for a, b in zip(P, P[1:] + P[:1]): nrm += Vector(((a.y - b.y) * (a.z + b.z), (a.z - b.z) * (a.x + b.x), (a.x - b.x) * (a.y + b.y)))
    if nrm.length < 1e-10: return
    nrm.normalize(); ax = Vector((0, 0, 1)).cross(nrm)
    ax = Vector((1, 0, 0)) if ax.length < 1e-4 else ax.normalized(); ay = nrm.cross(ax)
    us = [q.dot(ax) for q in P]; vs = [q.dot(ay) for q in P]
    du = max(us) - min(us) or 1; dv = max(vs) - min(vs) or 1
    p.face(P, [uvmap(rect, (u - min(us)) / du, (v - min(vs)) / dv) for u, v in zip(us, vs)])


def quad(p, pts, rect=FULL):
    """4 points given bottom-left, bottom-right, top-right, top-left of the picture."""
    p.face(pts, [uvmap(rect, 0, 0), uvmap(rect, 1, 0), uvmap(rect, 1, 1), uvmap(rect, 0, 1)])


def tri(p, pts, rect=FULL):
    """3 points: bottom-left, bottom-right, tip (top middle of the picture)."""
    p.face(pts, [uvmap(rect, 0, 0), uvmap(rect, 1, 0), uvmap(rect, .5, 1)])


def skin(p, rings, rect=FULL, closed=True, vs=None, us=None, cap0=None, cap1=None):
    """Join rings (lists of points; a 1-point ring is a tip). The first ring is the bottom row of the picture.
    v follows the real surface length, u the widest ring's edge lengths. cap0 / cap1: rect for a flat end polygon."""
    R = [[Vector(q) for q in r] for r in rings]; n = max(len(r) for r in R)
    def pt(r, i): return r[0] if len(r) == 1 else r[i % n]
    if vs is None:
        d = [0.0]
        for A, B in zip(R, R[1:]): d.append(d[-1] + sum((pt(A, i) - pt(B, i)).length for i in range(n)) / n)
        vs = [x / (d[-1] or 1) for x in d]
    m = n if closed else n - 1
    if us is None:
        per = lambda r: sum((pt(r, i + 1) - pt(r, i)).length for i in range(m)) if len(r) > 1 else 0
        big = max(R, key=per); e = [0.0]
        for i in range(m): e.append(e[-1] + (pt(big, i + 1) - pt(big, i)).length)
        us = [x / (e[-1] or 1) for x in e]
    for j in range(len(R) - 1):
        A, B = R[j], R[j + 1]
        if len(A) == 1 and len(B) == 1: continue
        for i in range(m):
            um = (us[i] + us[i + 1]) / 2
            if len(A) == 1: f, t = [A[0], pt(B, i + 1), pt(B, i)], [(um, vs[j]), (us[i + 1], vs[j + 1]), (us[i], vs[j + 1])]
            elif len(B) == 1: f, t = [pt(A, i), pt(A, i + 1), B[0]], [(us[i], vs[j]), (us[i + 1], vs[j]), (um, vs[j + 1])]
            else: f, t = [pt(A, i), pt(A, i + 1), pt(B, i + 1), pt(B, i)], [(us[i], vs[j]), (us[i + 1], vs[j]), (us[i + 1], vs[j + 1]), (us[i], vs[j + 1])]
            keep = []; kt = []
            for q, uv in zip(f, t):  # drop doubled corners (a ring pinched to an edge)
                k = tuple(round(c, 5) for c in q)
                if k not in keep: keep.append(k); kt.append((q, uv))
            if len(kt) >= 3: p.face([q for q, _ in kt], [uvmap(rect, *uv) for _, uv in kt])
    if cap0 and len(R[0]) > 2: flat(p, R[0], cap0)
    if cap1 and len(R[-1]) > 2: flat(p, R[-1], cap1)
    return R


def lathe(p, prof, n=8, c=(0, 0), rect=FULL, phase=.5, sq=1.0, mul=None, cap0=None, cap1=None, vs=None):
    """Rings stacked along Z. prof = [(z, r) | (z, rx, ry) | (z, rx, ry, (dx, dy))], bottom first; r = 0 is a tip.
    mul = n multipliers on every ring (or a function ring_index -> n multipliers) for uneven, organic rings."""
    rings = []
    for j, e in enumerate(prof):
        z, rx = e[0], e[1]; ry = e[2] if len(e) > 2 else rx; dx, dy = e[3] if len(e) > 3 else (0, 0)
        m = mul(j) if callable(mul) else mul
        rings.append([Vector((c[0] + dx, c[1] + dy, z))] if rx == 0 and ry == 0 else hring((c[0] + dx, c[1] + dy, z), rx, ry, n, phase, sq, m))
    return skin(p, rings, rect, cap0=cap0, cap1=cap1, vs=vs)


def proj(p, pts, rect, bounds, axes=(0, 2)):
    """A polygon whose picture is laid flat over world bounds (a0, b0, a1, b1) along two axes (0 = x, 1 = y, 2 = z):
    neighbouring polygons then share one continuous picture (a wall front, an arch)."""
    a0, b0, a1, b1 = bounds
    p.face(pts, [uvmap(rect, (q[axes[0]] - a0) / (a1 - a0), (q[axes[1]] - b0) / (b1 - b0)) for q in pts])


def slab(p, pts, off, face=FULL, edge=None, back=None):
    """A flat plate with thickness: the outline pts, the same outline moved by off, and the edge strip between."""
    A = [Vector(q) for q in pts]; B = [q + Vector(off) for q in A]
    flat(p, A, face); flat(p, B, back or face); skin(p, [A, B], edge or face); return A, B


def box(p, lo, hi, side=FULL, top=None, bottom=None, each=False, skip=''):
    """An upright box. side: rect for the four walls (wrapped round, starting at the front-left corner; each=True gives
    every wall the whole rect). top / bottom: rects. skip: walls to leave out, letters from 'frbl'."""
    x0, y0, z0 = lo; x1, y1, z1 = hi
    c = [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]; L = [x1 - x0, y1 - y0, x1 - x0, y1 - y0]; tot = sum(L); u = 0.0
    for i, name in enumerate('frbl'):
        a, b = c[i], c[(i + 1) % 4]; ua = u / tot; u += L[i]; ub = u / tot
        if name in skip: continue
        quad(p, [(a[0], a[1], z0), (b[0], b[1], z0), (b[0], b[1], z1), (a[0], a[1], z1)], side if each else sub(side, ua, 0, ub, 1))
    if top: quad(p, [(x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)], top)
    if bottom: quad(p, [(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0)], bottom)


def beam(p, a, b, w, d=None, rect=FULL, caps=(True, True), up=(0, 0, 1), w1=None, d1=None):
    """A four-sided bar from a to b. Upright: w along X, d along Y. Lying: w = horizontal thickness, d = vertical.
    w1 / d1 = size at the far end (a taper)."""
    A, B = Vector(a), Vector(b); d = w if d is None else d; w1 = w if w1 is None else w1; d1 = (d * w1 / w if w else d) if d1 is None else d1
    t = (B - A).normalized(); ref = Vector(up)
    if abs(t.dot(ref)) > .95: ref = Vector((0, -1, 0))
    sx = t.cross(ref).normalized(); sy = sx.cross(t)
    rg = lambda c, ww, dd: [c + sx * ww / 2 * i + sy * dd / 2 * j for i, j in ((1, 1), (1, -1), (-1, -1), (-1, 1))]
    return skin(p, [rg(A, w, d), rg(B, w1, d1)], rect, cap0=rect if caps[0] else None, cap1=rect if caps[1] else None)


def blob(p, c, rx, ry, rz, n=6, rows=3, seed=1, jit=.18, rect=FULL, flat_bottom=0.0, phase=.5):
    """An uneven rounded lump (leaf crown, rock, bush) from rows of rings with a tip above and below.
    flat_bottom 0..1 cuts the underside off flat at that share of the lower half."""
    rnd = random.Random(seed); rings = []
    a0 = math.radians(-90 + 90 * flat_bottom)   # rings at even ANGLES up the lump, so the top is a dome and not a cone
    for j in range(rows + 2):
        a = a0 + (math.pi / 2 - a0) * j / (rows + 1); r = math.cos(a); z = c[2] + rz * math.sin(a)
        if j == rows + 1: rings.append([Vector((c[0] + rnd.uniform(-.1, .1) * rx, c[1] + rnd.uniform(-.1, .1) * ry, c[2] + rz))])
        elif j == 0 and flat_bottom == 0: rings.append([Vector((c[0], c[1], c[2] - rz))])
        else:
            m = [1 + rnd.uniform(-jit, jit) for _ in range(n)]
            rings.append(hring((c[0], c[1], z + rnd.uniform(-.04, .04) * rz), rx * r, ry * r, n, phase + rnd.uniform(-.15, .15), 1.0, m))
    return skin(p, rings, rect)


class Prop:
    def __init__(s, name, tex=(64, 64), budget=(30, 170)):
        s.name = name; s.out = os.path.join(ROOT, 'assets', '_build', name)
        s.K = Kit(name, s.out, tex=tex, tri_budget=budget); s.paint = {}; s.tints = {}

    def part(s, name, mat, tint, pivot=(0, 0, 0), parent=None, island=None, density=1.0, **kw):
        """One tinted region. mat + kw = the grey material painted over its whole island (see _level_paint.py).
        island=(w, h): relative island size (default: a square of the part's area)."""
        p = s.K.part(name, parent, pivot, island=island, uv='tube', color='#bcbcbc', density=density)
        s.paint[name] = [[list(FULL), mat, kw]]; s.tints[name] = tint; return p

    def area(s, name, rect, mat, **kw):
        """Paint a different material into a sub-rectangle of a part's island; returns the rect for the geometry."""
        s.paint[name].append([list(rect), mat, kw]); return rect

    def finish(s, describe, tags, solid=True, made_for='any level', tile=None, offcentre=False):
        K = s.K
        for p in K.parts.values():
            if p.island is None:
                a = sum((p.verts[f[i]] - p.verts[f[0]]).cross(p.verts[f[i + 1]] - p.verts[f[0]]).length / 2 for f, _ in p.faces for i in range(1, len(f) - 1))
                e = max(math.sqrt(a) * 100 * p.density, 6); p.island = (e, e)
        tp = os.path.join(s.out, 'texture.png')
        if os.path.exists(tp): os.remove(tp)  # fresh layout every build
        K.finish(render=False)
        json.dump(s.paint, open(os.path.join(s.out, 'paint.json'), 'w'))
        subprocess.run(['python', os.path.join(HERE, '_level_paint.py'), s.out], check=True)
        st = K.finish()
        xs = [v.x for p in K.parts.values() for v in p.verts]; ys = [v.y for p in K.parts.values() for v in p.verts]
        if tile: assert abs(min(xs) + tile / 2) < 1e-3 and abs(max(xs) - tile / 2) < 1e-3, 'does not tile at %s m: x %.3f..%.3f' % (tile, min(xs), max(xs))
        elif not offcentre: assert abs(min(xs) + max(xs)) < .12 * (max(xs) - min(xs)) + .02 and abs(min(ys) + max(ys)) < .12 * (max(ys) - min(ys)) + .02, 'origin is not at the centre of the footprint: x %.2f..%.2f y %.2f..%.2f' % (min(xs), max(xs), min(ys), max(ys))
        dst = os.path.join(ROOT, 'assets', 'level', s.name); os.makedirs(dst, exist_ok=True)
        shutil.copy(os.path.join(s.out, s.name + '.glb'), dst); shutil.copy(os.path.join(s.out, 'sheet.png'), dst)
        size = [round(st['width'], 2), round(st['height'], 2), round(st['depth'], 2)]
        scores = json.load(open(SCORES)) if os.path.exists(SCORES) else {}
        side = dict(name=s.name, kind='level_piece', path='res://assets/level/%s/%s.glb' % (s.name, s.name), describe=describe, tags=tags,
                    size=size, triangles=st['tris'], parts=s.tints, solid=(size if solid is True else solid or None),
                    score=scores.get(s.name, 0), made_for=made_for)
        json.dump(side, open(os.path.join(dst, s.name + '.json'), 'w'), indent=1)
        print('LEVELPROP', s.name, st['tris'], 'tris', 'in_budget' if st['in_budget'] else 'OUT OF BUDGET', size, flush=True)
        return st


if __name__ == '__main__':  # python _level_common.py : write the scores from _level_scores.json into the sidecars
    for n, sc in json.load(open(SCORES)).items():
        f = os.path.join(ROOT, 'assets', 'level', n, n + '.json')
        if os.path.exists(f): d = json.load(open(f)); d['score'] = sc; json.dump(d, open(f, 'w'), indent=1)

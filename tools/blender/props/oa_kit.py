# Open-air kit, set A (30 Nov 2026, try 2): rock ground, cliffs, a rock arch with boulders, a stone bridge kit and
# water, as reusable level pieces on the 2 m grid. Own lean builder (not ps1kit): every part is ONE glb node with ONE
# full-colour texture from assets/textures/oa_*.png (painted by oa_paint.py, run it first), tint #bcbcbc (shows the
# texture as painted). Every face is mapped by metres, so neighbours join with no seam.
#   blender -b --factory-startup --python oa_kit.py -- build [name ...]   -> assets/level/<name>/
#   blender -b --factory-startup --python oa_kit.py -- scene <ground|cliffs|arch|bridge|water|test> <out.png> [px]
# Blender axes: Z up, a piece's cliff face / wall runs along X facing -Y; engine axes are (x, up, -y).
# CLIFFS, LIPS, RIMS, UNDERSIDES (marching squares through the cell CENTRES): a piece sits on a vertex of the 2 m grid
# and its kind comes from which of the four 2 m squares round it are rock (piece_at): straight (2 side by side),
# outer / diag_outer (1: a right-angle corner or a 45-degree cut), inner / diag_inner (3). Every face starts and ends at
# a cell-edge midpoint with one shared seam profile, so any chain closes with no gap. The cliff picture spans 8 m along
# a face and 16 m up: straight faces come in four variants (_b, _c, _d) that show the four 2 m quarters of it; lay them
# in order along a run (variant = (i + j) % 4 on vertex (2i, 2j)) and the picture repeats only every 8 m.
import bpy, bmesh, sys, os, math, random, json
from mathutils import Vector, Matrix
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
TEX = os.path.join(ROOT, 'assets', 'textures')
NEUTRAL = '#bcbcbc'
CLIFF_UV = (8.0, 16.0)   # metres the cliff picture spans along a face and up


class Model:
    def __init__(s, name): s.name = name; s.parts = {}   # part -> [texture, [(points, uvs)]]

    def face(s, part, tex, pts, uvs, out=None):
        """one polygon; out: a direction it must face (flips the winding if needed)"""
        pts = [Vector(p) for p in pts]
        if out is not None:
            n = Vector()
            for a, b in zip(pts, pts[1:] + pts[:1]): n += a.cross(b)
            if n.dot(Vector(out)) < 0: pts, uvs = pts[::-1], uvs[::-1]
        s.parts.setdefault(part, [tex, []])[1].append((pts, list(uvs)))

    def tris(s):
        return sum(len(p) - 2 for _, F in s.parts.values() for p, _ in F)

    def bounds(s):
        P = [q for _, F in s.parts.values() for p, _ in F for q in p]
        return Vector([min(q[i] for q in P) for i in range(3)]), Vector([max(q[i] for q in P) for i in range(3)])


# ------------------------------------------------------------------ uv helpers
def top_uv(p): return (p[0] / 2 + .5, p[1] / 2 + .5)


def rockface(M, pts, centre=None, z_top=.62, out=None):
    """a face of a free-standing rock: up-facing faces get the ground picture (part 'top'), the rest the strata picture
    mapped along their main horizontal axis and by height (so the bands stay level over the whole rock). Faces with
    more than 3 corners are split into triangles (they need not be flat). Facing: away from `centre`, or along `out`."""
    P = [Vector(q) for q in pts]
    if len(P) > 3:
        for k in range(1, len(P) - 1): rockface(M, [P[0], P[k], P[k + 1]], centre, z_top, out)
        return
    n = (P[1] - P[0]).cross(P[2] - P[0])
    if n.length < 1e-9: return
    c = sum(P, Vector()) / 3
    ref = Vector(out) if out is not None else c - Vector(centre)
    if n.dot(ref) < 0: P = P[::-1]; n = -n
    n.normalize()
    if n.z > z_top: M.face('top', 'oa_ground', P, [top_uv(q) for q in P]); return
    ax = 1 if abs(n.x) > abs(n.y) else 0
    M.face('rock', 'oa_cliff', P, [(q[ax] / CLIFF_UV[0], q.z / CLIFF_UV[1]) for q in P])


def rings_to_rock(M, rings, centre, cap_top=True, **kw):
    """triangles between jittered rings (lists of points; a 1-point ring is a tip), each triangle flat-shaded"""
    for A, B in zip(rings, rings[1:]):
        n = max(len(A), len(B))
        for i in range(n):
            a0, a1 = A[i % len(A)], A[(i + 1) % len(A)]; b0, b1 = B[i % len(B)], B[(i + 1) % len(B)]
            if len(A) > 1: rockface(M, [a0, a1, b1] if len(B) > 1 else [a0, a1, b0], centre, **kw)
            if len(B) > 1: rockface(M, [a0, b1, b0], centre, **kw)
    if cap_top and len(rings[-1]) > 2: rockface(M, rings[-1], centre, **kw)


def jring(rnd, c, rx, ry, n, jit=.15, zj=.08, ph=None):
    ph = rnd.uniform(0, 1) if ph is None else ph
    return [Vector((c[0] + rx * math.cos(2 * math.pi * (k + ph) / n) * (1 + rnd.uniform(-jit, jit)),
                    c[1] + ry * math.sin(2 * math.pi * (k + ph) / n) * (1 + rnd.uniform(-jit, jit)), c[2] + rnd.uniform(-zj, zj))) for k in range(n)]


# ------------------------------------------------------------------ cliffs
PATHS = dict(straight=([(-1, 0), (1, 0)], [(1, 1), (-1, 1)]),
             outer=([(-1, 0), (0, 0), (0, 1)], [(-1, 1)]),
             inner=([(-1, 0), (0, 0), (0, -1)], [(1, -1), (1, 1), (-1, 1)]),
             diag_outer=([(-1, 0), (0, 1)], [(-1, 1)]),
             diag_inner=([(-1, 0), (0, -1)], [(1, -1), (1, 1), (-1, 1)]))
KINDS = list(PATHS)
SEAM = [.30, .38, .26, .34]   # the seam column's offset at z = 0, 1, 2, 3 m (repeats every 4 m): the same on every piece


def skirt(z): return .45 * max(0.0, 1 - z / 1.6)   # talus: the face leans out at its foot


def seam(z, amp=1.0, foot=True):
    k = z % 4; i = int(math.floor(k)); f = k - i
    return amp * (SEAM[i] * (1 - f) + SEAM[(i + 1) % 4] * f) + (skirt(z) if foot else 0)


def edge_normal(p, n):
    """at a path end (on a cell edge) the offset runs ALONG that edge towards the open side, whatever the face's angle,
    so a straight, a corner and a 45-degree piece meet in the same seam column"""
    if abs(abs(p.x) - 1) < 1e-3 and abs(p.y) < .99: return Vector((0, 1 if n.y > 0 else -1, 0))
    return Vector((1 if n.x > 0 else -1, 0, 0))


def samples(path, cuts):
    """[s, point, offset direction] at the path's ends, its corner (miter: n1 + n2) and at path lengths `cuts`"""
    P = [Vector((*q, 0)) for q in path]; segs = []; s0 = 0
    for a, b in zip(P, P[1:]):
        d = b - a; L = d.length; t = d / L; segs.append((s0, L, a, t, Vector((t.y, -t.x, 0)))); s0 += L
    out = []
    for s in sorted(set([0.0, s0] + [sg[0] for sg in segs[1:]] + list(cuts))):
        k = max(i for i, sg in enumerate(segs) if sg[0] <= s + 1e-9); a0, L, a, t, n = segs[k]
        p = a + t * (s - a0)
        if s < 1e-9 or s > s0 - 1e-9: n = edge_normal(p, n)
        elif k > 0 and abs(s - a0) < 1e-9: n = segs[k - 1][4] + n   # a corner: the miter
        out.append([s, p, n])
    return out, s0


def base_line(S, h):
    """the canonical foot of a face: the offset polyline through its ends and corner only (shared by every variant of a
    kind and by its underside piece); returns f(s) -> point"""
    key = [e for e in S if e[0] < 1e-9 or e[0] > S[-1][0] - 1e-9 or e[2].length > 1.2]
    pts = [(e[0], e[1] + e[2] * h) for e in key]
    def f(s):
        for (s0, p0), (s1, p1) in zip(pts, pts[1:]):
            if s0 - 1e-9 <= s <= s1 + 1e-9: return p0 + (p1 - p0) * ((s - s0) / (s1 - s0))
        return pts[-1][1]
    return f


def rows_for(H):
    return [0, .8] + [float(z) for z in range(2, int(H) + 1, 2)] if H >= 4 else None


def cliff(M, kind, H, seed, quarter=0, tex='oa_cliff', uvm=CLIFF_UV, rows=None, amp=1.0, foot=True, bottom=True):
    """a cliff (or pool rim) piece H tall. Columns sit at a few irregular places along the face and bulge out or recess
    (0.1-0.55 m): the light on those broad facets makes the vertical structure, the paint has none."""
    path, corners = PATHS[kind]; rnd = random.Random(seed); rows = rows or rows_for(H)
    L = sum((Vector(b) - Vector(a)).length for a, b in zip(path, path[1:]))
    cuts = []; s = rnd.uniform(.45, .7)
    while s < L - .4:
        cuts.append(s); s += rnd.uniform(.55, .9)   # no facet narrower than about 0.5 m
    S, L = samples(path, cuts); foot_line = base_line(S, seam(0, amp, foot))
    col = []; up = rnd.random() < .5
    for j, (s, p, n) in enumerate(S):
        end = j in (0, len(S) - 1)
        if end: base = None
        elif n.length > 1.2: base = (.3 if kind == 'outer' else .1) * amp   # a corner: outer ones bulge, inner ones barely
        else: up = not up; base = amp * (rnd.uniform(.28, .4) if up else rnd.uniform(.12, .2))   # bulges and recesses 0.1-0.3 m apart: no black slots
        col.append((end, base, [rnd.uniform(-.04, .04) for _ in rows], [0 if (end or i in (0, len(rows) - 1)) else rnd.uniform(-.15, .15) for i in range(len(rows))]))
    ledge = [rnd.uniform(-.05, .05) for _ in rows]
    def P(j, i):
        s, p, n = S[j]; end, base, jit, zj = col[j]; z = rows[i] + zj[i]
        if i == 0: return foot_line(s) + Vector((0, 0, 0))
        if end: return p + n * seam(rows[i], amp, foot) + Vector((0, 0, rows[i]))
        d = base * (1 + jit[i]) + (skirt(z) if foot else 0) + (0 if i == len(rows) - 1 else ledge[i] * amp)
        return p + n * d + Vector((0, 0, z))
    G = [[P(j, i) for i in range(len(rows))] for j in range(len(S))]
    uv = lambda q, s: ((2 * quarter + s) / uvm[0], q.z / uvm[1])
    for j in range(len(S) - 1):
        out = S[j][2] + S[j + 1][2]
        for i in range(len(rows) - 1):
            a, b, c, d = G[j][i], G[j + 1][i], G[j + 1][i + 1], G[j][i + 1]; sa, sb = S[j][0], S[j + 1][0]
            if (i + j) % 2: M.face('rock', tex, [a, b, c], [uv(a, sa), uv(b, sb), uv(c, sb)], out); M.face('rock', tex, [a, c, d], [uv(a, sa), uv(c, sb), uv(d, sa)], out)
            else: M.face('rock', tex, [a, b, d], [uv(a, sa), uv(b, sb), uv(d, sa)], out); M.face('rock', tex, [b, c, d], [uv(b, sb), uv(c, sb), uv(d, sa)], out)
    top = [G[j][-1] for j in range(len(S))] + [Vector((x, y, H)) for x, y in corners]
    M.face('top', 'oa_ground', top, [top_uv(q) for q in top], (0, 0, 1))
    if bottom:
        bot = [G[j][0] for j in range(len(S))] + [Vector((x, y, 0)) for x, y in corners]
        M.face('rock', tex, bot, [top_uv(q) for q in bot], (0, 0, -1))
    for colp, c, e in ((G[-1], corners[0], S[-1]), (G[0], corners[-1], S[0])):   # end walls in the cell-edge planes
        pts = list(colp) + [Vector((c[0], c[1], H)), Vector((c[0], c[1], 0))]
        ax = 0 if abs(abs(e[1].x) - 1) < 1e-3 and abs(e[1].y) < .99 else 1
        o = Vector((0, 0, 0)); o[ax] = 1 if e[1][ax] > 0 else -1
        M.face('rock', tex, pts, [((q.y if ax == 0 else q.x) / uvm[0], q.z / uvm[1]) for q in pts], o)
    for a, b in zip(corners, corners[1:]):   # back walls along the cell edges inside the rock
        q = [Vector((a[0], a[1], 0)), Vector((b[0], b[1], 0)), Vector((b[0], b[1], H)), Vector((a[0], a[1], H))]
        mid = (Vector(a) + Vector(b)) / 2
        M.face('rock', tex, q, [((p.x + p.y) / uvm[0], p.z / uvm[1]) for p in q], (mid.x, mid.y, 0))


def lip(M, kind, seed):
    """a thick (0.5-0.8 m) ragged, notched rock rim on a cliff top along its face, overhanging it unevenly"""
    path, _ = PATHS[kind]; rnd = random.Random(seed)
    L = sum((Vector(b) - Vector(a)).length for a, b in zip(path, path[1:]))
    S, L = samples(path, [L * k / 4 for k in (1, 2, 3)] if kind in ('straight', 'diag_outer', 'diag_inner') else [.5, 1.5])
    rings = []
    for j, (s, p, n) in enumerate(S):
        end = j in (0, len(S) - 1); nn = n.normalized(); k = n.length   # k: the miter's length at a corner
        o = .86 if end else rnd.uniform(.8, .96); h = .55 if end else (rnd.uniform(.18, .3) if rnd.random() < .2 else rnd.uniform(.45, .75))
        rings.append([p + n * o + Vector((0, 0, -.55 + (0 if end else rnd.uniform(-.12, .12)))), p + n * (o - .14) + Vector((0, 0, h)),
                      p - nn * (.9 if end else rnd.uniform(.75, 1.0)), p + n * .74])   # .74: past the cliff top's furthest corner
    for j in range(len(S) - 1):
        A, B = rings[j], rings[j + 1]; out = S[j][2] + S[j + 1][2]
        for (i0, i1, k_) in ((0, 1, 'side'), (1, 2, 'top'), (3, 0, 'under')):
            q = [A[i0], B[i0], B[i1], A[i1]]
            if k_ == 'top':
                for t in ([q[0], q[1], q[2]], [q[0], q[2], q[3]]): M.face('top', 'oa_ground', t, [top_uv(p) for p in t], (0, 0, 1))
            else:
                ua, ub = S[j][0] / CLIFF_UV[0], S[j + 1][0] / CLIFF_UV[0]
                uvs = [(ua, A[i0].z / CLIFF_UV[1]), (ub, B[i0].z / CLIFF_UV[1]), (ub, B[i1].z / CLIFF_UV[1]), (ua, A[i1].z / CLIFF_UV[1])]
                o = out if k_ == 'side' else out.normalized() - Vector((0, 0, 1))
                M.face('rock', 'oa_cliff', [q[0], q[1], q[2]], uvs[:3], o); M.face('rock', 'oa_cliff', [q[0], q[2], q[3]], [uvs[0], uvs[2], uvs[3]], o)
    for R, e in ((rings[0], S[0]), (rings[-1], S[-1])):   # end caps in the cell-edge plane
        ax = 0 if abs(abs(e[1].x) - 1) < 1e-3 and abs(e[1].y) < .99 else 1
        o = Vector((0, 0, 0)); o[ax] = 1 if e[1][ax] > 0 else -1
        M.face('rock', 'oa_cliff', R, [((q.y if ax == 0 else q.x) / CLIFF_UV[0], q.z / CLIFF_UV[1]) for q in R], o)


UNDER_DEPTH = dict(full=3.0, full_2=5.5, full_3=8.0)


def underside(M, kind, seed):
    """the rock under a floating island's piece, as a chunky hanging block: its outline (the cliff's canonical foot line
    and the cell's rock corners, or the whole cell) goes down a little inward to a jagged bottom ring, then to a blunt
    point. Edge pieces hang 1.6 m, inner cells 3, 5.5 or 8 m (full, full_2, full_3): laid deeper towards the middle,
    they make one broad tapering mass under the island, not a comb of equal points"""
    rnd = random.Random(seed); D = UNDER_DEPTH.get(kind, 1.6)
    if kind.startswith('full'): poly = [Vector((x, y, 0)) for x, y in ((-1, -1), (0, -1), (1, -1), (1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0))]
    else:
        path, corners = PATHS[kind]; S, L = samples(path, []); f = base_line(S, seam(0))
        foot = [f(L * k / 4) for k in range(5)]
        poly = foot[:]; prev = foot[-1]
        for c in [Vector((x, y, 0)) for x, y in corners]: poly += [(prev + c) / 2, c]; prev = c
        poly.append((prev + foot[0]) / 2)
    c = sum(poly, Vector()) / len(poly)
    r1 = [c + (q - c) * rnd.uniform(.86, .96) + Vector((0, 0, -D * rnd.uniform(.8, 1.05))) for q in poly]
    tip = [c + Vector((rnd.uniform(-.2, .2), rnd.uniform(-.2, .2), -D - rnd.uniform(.6, 1.1)))]
    rings_to_rock(M, [poly, r1, tip], c + Vector((0, 0, -D / 2)), cap_top=False)


# ------------------------------------------------------------------ simple boxes (bridge)
def box(M, part, tex, lo, hi, skip='', scale=2.0):
    """axis box; faces mapped by world metres (picture = scale metres); skip letters: t b (top, bottom) x X y Y (sides)"""
    (x0, y0, z0), (x1, y1, z1) = lo, hi; f = lambda a, b: (a / scale, b / scale)
    F = dict(t=([(x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)], 0, 1, (0, 0, 1)), b=([(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0)], 0, 1, (0, 0, -1)),
             y=([(x0, y0, z0), (x1, y0, z0), (x1, y0, z1), (x0, y0, z1)], 0, 2, (0, -1, 0)), Y=([(x0, y1, z0), (x1, y1, z0), (x1, y1, z1), (x0, y1, z1)], 0, 2, (0, 1, 0)),
             x=([(x0, y0, z0), (x0, y1, z0), (x0, y1, z1), (x0, y0, z1)], 1, 2, (-1, 0, 0)), X=([(x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)], 1, 2, (1, 0, 0)))
    for k, (pts, a, b, out) in F.items():
        if k in skip: continue
        t = part[k] if isinstance(part, dict) else part; tx = tex[k] if isinstance(tex, dict) else tex
        M.face(t, tx, pts, [f(p[a], p[b]) for p in pts], out)


def sidecar_box(lo, hi):
    """a Blender-axes box -> engine solid box {at, size} (engine x, up, -y)"""
    return dict(at=[round((lo[0] + hi[0]) / 2, 3), round((lo[2] + hi[2]) / 2, 3), round(-(lo[1] + hi[1]) / 2, 3)],
                size=[round(hi[0] - lo[0], 3), round(hi[2] - lo[2], 3), round(hi[1] - lo[1], 3)])


ROCK_BOXES = dict(straight=[((-1, 0), (1, 1))], outer=[((-1, 0), (0, 1))], inner=[((-1, 0), (1, 1)), ((0, -1), (1, 0))],
                  diag_outer=[((-1, 0), (0, 1))], diag_inner=[((-1, 0), (1, 1)), ((0, -1), (1, 0))])
KIND_WORDS = dict(straight=('straight face, 2 m wide', 'rock in the back half of the cell'), outer=('outer (convex) right-angle corner', 'rock in the back-left quarter'),
                  inner=('inner (concave) right-angle corner', 'rock in all but the front-left quarter'),
                  diag_outer=('45-degree outer cut', 'rock in the back-left triangle'), diag_inner=('45-degree inner cut', 'rock in all but the front-left triangle'))
VARIANTS = ['', '_b', '_c', '_d']


def cliff_name(kind, H, v=0): return 'oa_cliff_%s_%d%s' % (kind, H, VARIANTS[v] if kind == 'straight' else '')


# ------------------------------------------------------------------ the pieces
def build(name):
    M = Model(name); side = dict(solid=None); seed = sum(map(ord, name))
    if name in ('oa_ground_2', 'oa_ground_4', 'oa_ground_8', 'oa_ground_8_b', 'oa_path_straight', 'oa_path_bend', 'oa_path_widen'):
        n = dict(oa_ground_4=2, oa_ground_8=4, oa_ground_8_b=4).get(name, 1); T = .2
        tex = name if name.startswith('oa_path') or name.startswith('oa_ground_8') else 'oa_ground'
        big = name.startswith('oa_ground_8')
        for i in range(n):
            for j in range(n):
                x0, y0 = -n + 2 * i, -n + 2 * j
                uv = [(i / n, j / n), ((i + 1) / n, j / n), ((i + 1) / n, (j + 1) / n), (i / n, (j + 1) / n)] if big else [(0, 0), (1, 0), (1, 1), (0, 1)]
                M.face('ground', tex, [(x0, y0, T), (x0 + 2, y0, T), (x0 + 2, y0 + 2, T), (x0, y0 + 2, T)], uv, (0, 0, 1))
        box(M, 'ground', 'oa_ground' if big else tex, (-n, -n, 0), (n, n, T), skip='tb')
        side.update(solid=[2 * n, T, 2 * n], tile=2 * n)
        what = dict(oa_ground_2='rock ground tile, 2 x 2 m slab 20 cm thick, packed orange-red earth and rock with speckle, pebbles and hairline cracks; tiles seamlessly in every rotation',
                    oa_ground_4='rock ground tile, 4 x 4 m slab 20 cm thick (four 2 m cells), packed orange-red earth and rock; tiles seamlessly with the 2 m tile in every rotation',
                    oa_ground_8='rock ground tile, 8 x 8 m slab 20 cm thick: the 2 m ground under large soft darker and lighter patches (6-10 m) that fade out at its border, so it joins 2 m tiles and other 8 m tiles in any turn; mix with _b and the small tiles so the patches do not repeat',
                    oa_ground_8_b='rock ground tile, 8 x 8 m, a second layout of large soft tonal patches; joins every other ground tile in any turn',
                    oa_path_straight='worn path ground tile, 2 x 2 m: a pale trodden dust path about 1 m wide with ragged dusty edges runs straight through the middle, edge to edge; joins the other path and ground tiles',
                    oa_path_bend='worn path ground tile, 2 x 2 m: a pale trodden dust path about 1 m wide with ragged edges turns a quarter circle from the middle of one edge to the middle of the next',
                    oa_path_widen='worn path ground tile, 2 x 2 m: the dust path widens from 1 m at both edges to nearly 2 m in the middle (a trodden clearing), ragged edges; joins straight path tiles')[name]
        tags = ['ground', 'floor', 'tile', 'rock', 'earth', 'desert', 'canyon', 'mesa', 'open air', 'tiling', 'seamless'] + (['path', 'trail', 'road', 'dirt path'] if 'path' in name else [])
    elif name.startswith('oa_cliff_lip'):
        kind = name[len('oa_cliff_lip_'):] or 'straight' if name != 'oa_cliff_lip' else 'straight'
        lip(M, kind, seed)
        what = 'cliff-top lip, %s: a thick ragged rock rim 0.5-0.8 m high with notches, sitting on a cliff piece top along its face and overhanging it unevenly (to about 1 m out)' % KIND_WORDS[kind][0]
        tags = ['cliff', 'lip', 'rim', 'edge', 'rock', 'ledge', 'overhang', 'open air', kind]
    elif name.startswith('oa_cliff_'):
        rest = name[len('oa_cliff_'):].split('_')
        v = VARIANTS.index('_' + rest[-1]) if rest[-1] in ('b', 'c', 'd') else 0
        if v: rest = rest[:-1]
        H = int(rest[-1]); kind = '_'.join(rest[:-1])
        cliff(M, kind, H, seed, quarter=v if kind == 'straight' else seed % 4)
        side['solid_boxes'] = [sidecar_box((a[0], a[1], 0), (b[0], b[1], H)) for a, b in ROCK_BOXES[kind]]; side['tile'] = 2
        what = 'cliff %s, %d m tall: sheer orange-red rock in broad bulging and recessed facets with soft level strata bands, leaning out at a talus foot, flat rock top; the cliff line runs through the 2 m cell centre (%s); lay ground tiles with their top at %d m beside it%s' % (
            KIND_WORDS[kind][0], H, KIND_WORDS[kind][1], H,
            '; variant %s of 4 (lay _, _b, _c, _d in order along a run: the bands then repeat every 8 m)' % 'abcd'[v] if kind == 'straight' else '')
        tags = ['cliff', 'rock', 'wall', 'mesa', 'canyon', 'plateau', 'layered', 'strata', 'open air', 'island', kind] + (['corner'] if kind != 'straight' else []) + (['diagonal', '45 degree'] if 'diag' in kind else [])
    elif name.startswith('oa_underside_'):
        kind = name[len('oa_underside_'):]; D = UNDER_DEPTH.get(kind, 1.6)
        underside(M, kind, seed)
        what = 'floating island underside, %s: a chunky block of rock hanging about %.1f m (plus a blunt point) below the piece in the same cell; lay edge pieces under the cliffs and full, full_2, full_3 under inner cells 1, 2 and 3+ cells from the edge, so the island tapers to one broad cone with no flat bottom; place it at the cliff base' % ('under an inner ground cell' if kind.startswith('full') else 'under a cliff ' + KIND_WORDS[kind][0], D)
        tags = ['underside', 'floating island', 'island', 'rock', 'bottom', 'stalactite', 'sky island', 'open air', kind]
    elif name == 'oa_rock_arch':
        build_arch(M)
        side['solid_boxes'] = [sidecar_box((-6.4, -2.3, 0), (-2.2, 2.3, 6.8)), sidecar_box((2.2, -2.3, 0), (6.3, 2.3, 6.2)), sidecar_box((-2.2, -2.0, 4.6), (2.2, 2.0, 6.3))]
        what = 'natural rock arch: a low, thick mass of banded orange-red rock about 10 m long, 4 m deep and 6-7 m tall with a round walk-through hole 4.4 m wide and 4.6 m high, its ends rising into knobbly outcrops (to 7.6 m) that are part of the same rock; a landmark a path passes through'
        tags = ['arch', 'rock arch', 'natural arch', 'hole', 'rock', 'outcrop', 'gateway', 'landmark', 'canyon', 'desert', 'open air']
    elif name in ('oa_boulder_s', 'oa_boulder_m', 'oa_boulder_l'):
        k = dict(oa_boulder_s=.6, oa_boulder_m=1.2, oa_boulder_l=2.0)[name]; rnd = random.Random(int(k * 10))
        R = [jring(rnd, (0, 0, z * k), rx * k, ry * k, 7, .16, .05 * k) for z, rx, ry in ((-.05, .78, .62), (.38, .92, .74), (.8, .7, .58), (1.05, .32, .28))]
        rings_to_rock(M, R, Vector((0, 0, .5 * k)))
        lo, hi = M.bounds(); side['solid'] = [round((hi.x - lo.x) * .8, 2), round(hi.z * .9, 2), round((hi.y - lo.y) * .8, 2)]
        what = '%s boulder: a chunky faceted orange-red rock with soft level strata bands and a lighter top, about %.1f m across' % (dict(oa_boulder_s='small', oa_boulder_m='medium', oa_boulder_l='large')[name], 1.8 * k)
        tags = ['boulder', 'rock', 'stone', 'cover', 'canyon', 'desert', 'open air', 'nature']
    elif name == 'oa_bridge_deck':
        box(M, 'stone', 'oa_stone', (-1.5, -1, 0), (1.5, 1, .35), skip='tyY')
        box(M, dict(t='deck', x='stone', X='stone', b='stone'), dict(t='oa_slabs', x='oa_stone', X='oa_stone', b='oa_stone'), (-1.62, -1, .35), (1.62, 1, .5), skip='yY')
        side.update(solid=[3.24, .5, 2], tile=2)
        what = 'stone bridge deck segment, 2 m long and 3.2 m wide, 50 cm thick: square paving slabs on top, a projecting cornice band, grey block sides; open ends, tiles along its length (Blender y / engine z)'
        tags = ['bridge', 'deck', 'stone bridge', 'walkway', 'paving', 'stone', 'span', 'open air', 'tiling']
    elif name == 'oa_bridge_balustrade':
        box(M, 'stone', 'oa_stone', (-.16, -1, 0), (.16, 1, .16), skip='byY')
        box(M, 'stone', 'oa_stone', (-.18, -1, .8), (.18, 1, .94), skip='yY')
        box(M, 'stone', 'oa_stone', (-.21, -.21, 0), (.21, .21, 1.02), skip='tb')
        box(M, 'cap', 'oa_cap', (-.25, -.25, 1.02), (.25, .25, 1.14), scale=.5)
        for y in (-.72, -.42, .42, .72): box(M, 'stone', 'oa_stone', (-.07, y - .07, .16), (.07, y + .07, .8), skip='tb')
        side['solid_boxes'] = [sidecar_box((-.2, -1, 0), (.2, 1, 1.1))]
        what = 'stone bridge balustrade segment, 2 m long, 1.1 m high: a square post with a gilded cap in the middle, a plinth rail and a top rail the full length, four square balusters; tiles end to end, stand it on the deck edge'
        tags = ['balustrade', 'railing', 'parapet', 'bridge', 'rail', 'post', 'stone', 'open air', 'tiling']
    elif name == 'oa_bridge_pier':
        box(M, 'stone', 'oa_stone', (-.95, -.95, 0), (.95, .95, .5), skip='b')
        box(M, 'stone', 'oa_stone', (-1.02, -1.02, .5), (1.02, 1.02, .62), skip='b')   # plinth cornice
        box(M, 'stone', 'oa_stone', (-.72, -.72, .62), (.72, .72, 3.3), skip='tb')
        for z in (1.4, 2.4): box(M, 'stone', 'oa_stone', (-.79, -.79, z), (.79, .79, z + .14))   # banded string courses
        a, b = .74, .95
        for out, q in (((0, -1, 0), [(-a, -a, 3.3), (a, -a, 3.3), (b, -b, 3.65), (-b, -b, 3.65)]), ((0, 1, 0), [(-a, a, 3.3), (a, a, 3.3), (b, b, 3.65), (-b, b, 3.65)]),
                       ((-1, 0, 0), [(-a, -a, 3.3), (-a, a, 3.3), (-b, b, 3.65), (-b, -b, 3.65)]), ((1, 0, 0), [(a, -a, 3.3), (a, a, 3.3), (b, b, 3.65), (b, -b, 3.65)])):
            M.face('stone', 'oa_stone', q, [((p[0] + p[1]) / 2, p[2] / 2) for p in q], out)
        box(M, 'stone', 'oa_stone', (-b, -b, 3.65), (b, b, 3.85), skip='t')
        box(M, 'stone', 'oa_stone', (-1.05, -1.05, 3.85), (1.05, 1.05, 4.0), skip='t')   # cap slab; no top: the deck sits on it
        side['solid'] = [2.1, 4.0, 2.1]
        what = 'stone bridge pier, 4 m tall: a square block shaft 1.45 m wide with two banded string courses, on a plinth with a cornice, a flared capital under a projecting cap slab; stack two for 8 m; the deck lies on its top'
        tags = ['pier', 'pillar', 'support', 'column', 'bridge', 'stone', 'open air']
    elif name == 'oa_bridge_ramp':
        W, Hh = 1.62, .5
        q = [(-W, -1, 0), (W, -1, 0), (W, 1, Hh), (-W, 1, Hh)]; M.face('deck', 'oa_slabs', q, [(p[0] / 2, p[1] / 2) for p in q], (0, -.25, 1))
        for x, o in ((-W, -1), (W, 1)): q = [(x, -1, 0), (x, 1, 0), (x, 1, Hh)]; M.face('stone', 'oa_stone', q, [(p[1] / 2, p[2] / 2) for p in q], (o, 0, 0))
        q = [(-W, 1, 0), (W, 1, 0), (W, 1, Hh), (-W, 1, Hh)]; M.face('stone', 'oa_stone', q, [(p[0] / 2, p[2] / 2) for p in q], (0, 1, 0))
        for sx in (-1, 1):   # stepped block side walls, then a big end post with a gilded cap
            x0, x1 = sorted((sx * 1.3, sx * 1.66))
            for k in range(4):
                y0 = -.5 + .375 * k; box(M, 'stone', 'oa_stone', (x0, y0, 0), (x1, y0 + .375, .45 + .17 * (k + 1)), skip='b')
            px = sx * 1.46; box(M, 'stone', 'oa_stone', (px - .26, -1, 0), (px + .26, -.48, 1.25), skip='tb')
            box(M, 'cap', 'oa_cap', (px - .31, -1.05, 1.25), (px + .31, -.43, 1.4), scale=.5)
        side['slope'] = dict(rise=Hh, run=2.0, width=2.6, up_towards='engine -z (Blender +y)', top=Hh)
        side['solid_boxes'] = [sidecar_box((-1.66, -1, 0), (-1.3, 1, 1.2)), sidecar_box((1.3, -1, 0), (1.66, 1, 1.2))]
        what = 'stone bridge end ramp (abutment), 3.3 m wide, rising 50 cm over 2 m from the ground to the deck top: paved slope between stepped block side walls, a big square end post with a gilded cap at each front corner'
        tags = ['bridge', 'ramp', 'abutment', 'bridge end', 'approach', 'stone', 'slope', 'steps', 'open air']
    elif name in ('oa_water_2', 'oa_water_4') or name.startswith('oa_water_edge_'):
        n = 2 if name == 'oa_water_4' else 1; tex = name if name.startswith('oa_water_edge_') else 'oa_water'
        for i in range(n):
            for j in range(n):
                x0, y0 = -n + 2 * i, -n + 2 * j
                M.face('water', tex, [(x0, y0, 0), (x0 + 2, y0, 0), (x0 + 2, y0 + 2, 0), (x0, y0 + 2, 0)], [(0, 0), (1, 0), (1, 1), (0, 1)], (0, 0, 1))
        side['tile'] = 2 * n
        if name.startswith('oa_water_edge_'):
            kind = name[len('oa_water_edge_'):]
            what = 'water surface tile at a pool rim (%s): lighter turquoise near the rim line where the basin shows through, fading to the plain water 1 m out; lay it on the same cell, turn and waterline as the rim piece' % KIND_WORDS[kind][0]
        else:
            what = 'water surface tile, %d x %d m flat pool surface, deep turquoise with darker patches and pale ripple glints; tiles seamlessly in every rotation; lay it at the rim pieces\' waterline (rim base + 0.4 m), never on another surface' % (2 * n, 2 * n)
        tags = ['water', 'pool', 'lake', 'river', 'pond', 'surface', 'liquid', 'open air', 'tiling', 'seamless']
    elif name.startswith('oa_water_rim_'):
        kind = name[len('oa_water_rim_'):]
        cliff(M, kind, 1.4, seed, tex='oa_rim', uvm=(2.0, 2.0), rows=[0, .4, 1.0, 1.4], amp=.4, foot=False)
        side['solid_boxes'] = [sidecar_box((a[0], a[1], 0), (b[0], b[1], 1.4)) for a, b in ROCK_BOXES[kind]]; side['tile'] = 2
        what = 'pool rim, %s: a 1.4 m rock bank in the cliff bands, wet and dark below a pale waterline strip 0.4 m up; lay the water (edge) tile at that line; top flush with ground tiles (rim base + 1.4 m); same cell layout as the cliffs' % KIND_WORDS[kind][0]
        tags = ['water', 'pool', 'rim', 'bank', 'edge', 'basin', 'shore', 'rock', 'open air', kind]
    else:
        raise SystemExit('unknown piece ' + name)
    return M, what, tags, side


def build_arch(M):
    """one wide low rock mass with a round hole: spokes run from the hole's outline (a horseshoe 4.4 m wide, round top
    4.6 m up) through a bulging middle ring to the mass's outline, which rises into a peak at each end; front, back,
    a ridge along the top, the hole's tube; two more lumps fused onto the ends"""
    rnd = random.Random(9)
    hole = [(2.2, 0), (2.2, 1.2)] + [(2.2 * math.cos(math.radians(22.5 * i)), 2.4 + 2.2 * math.sin(math.radians(22.5 * i))) for i in range(9)] + [(-2.2, 1.2), (-2.2, 0)]
    outl = [(4.7, 0), (5.1, 2.6), (4.6, 4.9), (3.9, 6.9), (2.9, 6.2), (1.8, 6.1), (.6, 6.4), (-.8, 6.2), (-1.9, 6.3), (-3.0, 6.6), (-3.9, 7.6), (-5.2, 2.8), (-4.7, 0)]   # 10 m long, 6.2-7.6 m tall
    assert len(hole) == len(outl)
    H, O, Mi = [], [], []
    for (hx, hz), (ox, oz) in zip(hole, outl):
        H.append(Vector((hx, 0, hz))); O.append(Vector((ox, 0, oz)))
        m = Vector((hx + (ox - hx) * .48 + rnd.uniform(-.3, .3), 0, hz + (oz - hz) * .5 + rnd.uniform(-.3, .3)))
        if hz == 0: m.z = 0
        Mi.append(m)
    depth = lambda v, sgn, base, j: Vector((v.x, sgn * (base + rnd.uniform(-j, j)), v.z))
    Hf = [depth(v, -1, 1.8, .15) for v in H]; Hb = [depth(v, 1, 1.8, .15) for v in H]
    Mf = [depth(v, -1, 2.15, .25) for v in Mi]; Mb = [depth(v, 1, 2.1, .25) for v in Mi]
    Of = [depth(v, -1, 1.6, .25) for v in O]; Ob = [depth(v, 1, 1.6, .25) for v in O]
    Rg = [Vector((v.x, rnd.uniform(-.4, .4), v.z + (0 if v.z == 0 else rnd.uniform(.35, .7)))) for v in O]
    for k in range(len(H) - 1):
        for A, B in ((Hf, Mf), (Mf, Of)): rockface(M, [A[k], A[k + 1], B[k + 1], B[k]], out=(0, -1, .2))
        for A, B in ((Hb, Mb), (Mb, Ob)): rockface(M, [A[k], A[k + 1], B[k + 1], B[k]], out=(0, 1, .2))
        o = (O[k] + O[k + 1]) / 2 - Vector((0, 0, 2.4)); o.y = 0
        rockface(M, [Of[k], Of[k + 1], Rg[k + 1], Rg[k]], out=o + Vector((0, 0, .5))); rockface(M, [Rg[k], Rg[k + 1], Ob[k + 1], Ob[k]], out=o + Vector((0, 0, .5)))
        h = (H[k] + H[k + 1]) / 2; inw = Vector((0, 0, 2.4)) - h if h.z > 1.2 else Vector((-h.x, 0, 0)); inw.y = 0
        rockface(M, [Hf[k], Hf[k + 1], Hb[k + 1], Hb[k]], out=inw)
    for sx, tall, cx, rs0 in ((-1, 5.0, 5.2, 1.4), (1, 4.2, 5.1, 1.3)):   # lumps fused onto the ends
        c = (sx * cx, rnd.uniform(-.3, .3)); zs = [-.2, tall * .35, tall * .68, tall]; prof = [1.0, .9, .65, .3]
        R = [jring(rnd, (c[0] - sx * .4 * k, c[1], z), rs0 * f, rs0 * f * .9, 7, .16, .15) for k, (z, f) in enumerate(zip(zs, prof))]
        rings_to_rock(M, R, Vector((c[0], c[1], tall / 2)))


NAMES = (['oa_ground_2', 'oa_ground_4', 'oa_ground_8', 'oa_ground_8_b', 'oa_path_straight', 'oa_path_bend', 'oa_path_widen'] +
         [cliff_name('straight', 4)] + [cliff_name(k, 4) for k in KINDS[1:]] +
         [cliff_name('straight', H, v) for H in (8, 16) for v in range(4)] + [cliff_name(k, H) for H in (8, 16) for k in KINDS[1:]] +
         ['oa_cliff_lip'] + ['oa_cliff_lip_' + k for k in KINDS[1:]] + ['oa_underside_' + k for k in KINDS + ['full', 'full_2', 'full_3']] +
         ['oa_rock_arch', 'oa_boulder_s', 'oa_boulder_m', 'oa_boulder_l', 'oa_bridge_deck', 'oa_bridge_balustrade', 'oa_bridge_pier', 'oa_bridge_ramp',
          'oa_water_2', 'oa_water_4'] + ['oa_water_edge_' + k for k in KINDS] + ['oa_water_rim_' + k for k in KINDS])


# ------------------------------------------------------------------ blender
_mats = {}


def material(tex):
    if tex in _mats and _mats[tex].name in bpy.data.materials: return _mats[tex]
    m = bpy.data.materials.new(tex); m.use_nodes = True; nt = m.node_tree; bsdf = nt.nodes['Principled BSDF']
    bsdf.inputs['Roughness'].default_value = 1.0
    if 'Specular IOR Level' in bsdf.inputs: bsdf.inputs['Specular IOR Level'].default_value = 0.0
    tn = nt.nodes.new('ShaderNodeTexImage'); tn.image = bpy.data.images.load(os.path.join(TEX, tex + '.png'), check_existing=True); tn.interpolation = 'Closest'
    nt.links.new(tn.outputs['Color'], bsdf.inputs['Base Color']); nt.nodes.active = tn; _mats[tex] = m; return m


def place(M, at=(0, 0, 0), rot=0, coll=None):
    """the model's parts as objects (one mesh node per part, flat shaded), turned rot quarter turns about Z"""
    objs = []; R = Matrix.Rotation(math.radians(90 * rot), 4, 'Z'); T = Matrix.Translation(Vector(at))
    for part, (tex, F) in M.parts.items():
        me = bpy.data.meshes.new(part); bm = bmesh.new(); uvl = bm.loops.layers.uv.new('UVMap')
        for pts, uvs in F:
            vs = [bm.verts.new(p) for p in pts]
            try: f = bm.faces.new(vs)
            except ValueError: continue
            for lp, uv in zip(f.loops, uvs): lp[uvl].uv = uv
        bm.to_mesh(me); bm.free()
        for p in me.polygons: p.use_smooth = False
        me.materials.append(material(tex))
        o = bpy.data.objects.new(part, me); o.matrix_world = T @ R; (coll or bpy.context.scene.collection).objects.link(o); objs.append(o)
    return objs


def fresh():
    bpy.ops.wm.read_factory_settings(use_empty=True); _mats.clear()


AMBIENT = (.18, .17, .27)   # the engine's default: srgb_to_linear(#8a86a8) x 0.7; the sun adds max(n.sun, 0) at strength 1


def setup_render(px, bg=(.07, .025, .13)):
    """judging renders light like the engine (ps1.cpp: albedo x (ambient + max(n.sun, 0)), no shadows): Cycles on the CPU,
    direct light only, a white sun (strength pi = 1.0 on a facing surface) and the ambient as the world light; the
    camera sees a dusk-purple background"""
    sc = bpy.context.scene; sc.render.engine = 'CYCLES'; sc.cycles.device = 'CPU'; sc.cycles.samples = 12; sc.cycles.use_denoising = False
    sc.cycles.max_bounces = 0; sc.view_settings.view_transform = 'Standard'
    w = bpy.data.worlds.new('w'); sc.world = w; w.use_nodes = True; nt = w.node_tree; nt.nodes.clear()
    amb = nt.nodes.new('ShaderNodeBackground'); amb.inputs['Color'].default_value = (*AMBIENT, 1)
    sky = nt.nodes.new('ShaderNodeBackground'); sky.inputs['Color'].default_value = (*bg, 1)
    lp = nt.nodes.new('ShaderNodeLightPath'); mx = nt.nodes.new('ShaderNodeMixShader'); out = nt.nodes.new('ShaderNodeOutputWorld')
    nt.links.new(lp.outputs['Is Camera Ray'], mx.inputs[0]); nt.links.new(amb.outputs[0], mx.inputs[1]); nt.links.new(sky.outputs[0], mx.inputs[2]); nt.links.new(mx.outputs[0], out.inputs[0])
    sc.render.resolution_x, sc.render.resolution_y = px; sc.render.film_transparent = False
    cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); sc.collection.objects.link(cam); sc.camera = cam
    sun = bpy.data.lights.new('sun', 'SUN'); sun.energy = math.pi; sun.use_shadow = False
    so = bpy.data.objects.new('sun', sun); sc.collection.objects.link(so); return cam


def aim(cam, target, yaw, pitch, dist, ortho=None, lens=35):
    yaw, pitch = math.radians(yaw), math.radians(pitch); t = Vector(target)
    d = Vector((math.sin(yaw) * math.cos(pitch), -math.cos(yaw) * math.cos(pitch), math.sin(pitch)))
    cam.location = t + d * dist; cam.rotation_euler = (t - cam.location).to_track_quat('-Z', 'Y').to_euler()
    if ortho: cam.data.type = 'ORTHO'; cam.data.ortho_scale = ortho
    else: cam.data.lens = lens
    cam.data.clip_end = dist * 6
    so = bpy.data.objects.get('sun')   # the sun comes from the camera's front-left, 45 degrees up
    if so: so.rotation_euler = (math.radians(45), 0, yaw + math.radians(-55))


def render(path):
    bpy.context.scene.render.filepath = path; bpy.ops.render.render(write_still=True)


def export(name):
    M, what, tags, side = build(name); fresh(); place(M)
    dst = os.path.join(ROOT, 'assets', 'level', name); os.makedirs(dst, exist_ok=True)
    bpy.ops.export_scene.gltf(filepath=os.path.join(dst, name + '.glb'), export_format='GLB', export_yup=True, export_apply=False)
    lo, hi = M.bounds(); tris = M.tris()
    cam = setup_render((192, 192)); c = (lo + hi) / 2; r = (hi - lo).length / 2
    aim(cam, c, -35, 35, r * 4, ortho=r * 2.1); render(os.path.join(dst, 'sheet.png'))
    hgt = hi.z if name.startswith('oa_underside') else hi.z - max(lo.z, 0)
    d = dict(name=name, kind='level_piece', path='res://assets/level/%s/%s.glb' % (name, name), describe=what + '; modular open-air kit on the 2 m grid, origin at the bottom centre of its cell',
             tags=tags + ['kit', 'modular', 'level kit', 'open-air kit'], size=[round(hi.x - lo.x, 2), round(hi.z - lo.z if name.startswith('oa_underside') else hgt, 2), round(hi.y - lo.y, 2)],
             triangles=tris, parts={p: NEUTRAL for p in M.parts}, solid=side.pop('solid'), score=0, made_for='any open-air level: floating rock islands, canyons, mesas, bridges over water')
    d.update({k: v for k, v in side.items() if v is not None})
    json.dump(d, open(os.path.join(dst, name + '.json'), 'w'), indent=1)
    print('OA_BUILT', name, tris, 'tris', d['size'], flush=True)


# ------------------------------------------------------------------ laying out islands (judging scenes)
QUAD = [(0, 0), (-1, 0), (-1, -1), (0, -1)]   # the squares round vertex (2i, 2j), counter-clockwise from (+x, +y)


def piece_at(region, i, j, diag=True):
    """marching squares on the 2 m grid: which piece (and quarter turns) sits on vertex (2i, 2j) of a region of squares;
    None when no square is in it, 'full' when all four are; diag: 45-degree cuts instead of right-angle corners"""
    rock = [k for k, (di, dj) in enumerate(QUAD) if (i + di, j + dj) in region]
    if not rock: return None
    if len(rock) == 4: return 'full', 0
    if len(rock) == 1: return ('diag_outer' if diag else 'outer'), (rock[0] - 1) % 4
    if len(rock) == 3: return ('diag_inner' if diag else 'inner'), ([k for k in range(4) if k not in rock][0] - 2) % 4
    a, b = rock; assert (b - a) % 4 in (1, 3), 'squares touch only at a corner near vertex %s' % ((2 * i, 2 * j),)
    return 'straight', a if (b - a) % 4 == 1 else b


def verts_of(region): return sorted({(i + di, j + dj) for i, j in region for di in (0, 1) for dj in (0, 1)})


def island(put, region, H, z=0, lips=True, skip=(), under=True, diag=True, sharp=()):
    """cliffs (straight variants by position), lips and undersides on a region of squares; returns its inner vertices.
    Inner undersides hang deeper the further a vertex is from the edge (breadth-first steps)."""
    kinds = {}
    for i, j in verts_of(region):
        k = piece_at(region, i, j, diag and (i, j) not in sharp)
        if k: kinds[(i, j)] = k
    dist = {v: 0 for v, k in kinds.items() if k[0] != 'full'}; front = list(dist)
    while front:
        nxt = []
        for i, j in front:
            for w in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
                if w in kinds and w not in dist: dist[w] = dist[(i, j)] + 1; nxt.append(w)
        front = nxt
    inside = []
    for (i, j), k in kinds.items():
        if k[0] == 'full':
            if under: put('oa_underside_' + ['full', 'full', 'full_2', 'full_3'][min(dist.get((i, j), 3), 3)], (2 * i, 2 * j, z), (i * 3 + j * 5) % 4)
            inside.append((i, j)); continue
        if under: put('oa_underside_' + k[0], (2 * i, 2 * j, z), k[1])
        put(cliff_name(k[0], H, (i + j) % 4), (2 * i, 2 * j, z), k[1])
        if lips and (i, j) not in skip: put('oa_cliff_lip' + ('' if k[0] == 'straight' else '_' + k[0]), (2 * i, 2 * j, z + H), k[1])
    return inside


def pool(put, pool_sq, land, z):
    """a pool sunk in land: rims on its edge vertices (rim base z), water edge tiles on them, plain water inside;
    returns the vertices it took"""
    took = set()
    for i, j in verts_of(pool_sq):
        k = piece_at(land - pool_sq, i, j)
        took.add((i, j))
        if k and k[0] != 'full':
            put('oa_water_rim_' + k[0], (2 * i, 2 * j, z), k[1]); put('oa_water_edge_' + k[0], (2 * i, 2 * j, z + .4), k[1])
        else: put('oa_water_2', (2 * i, 2 * j, z + .4), (i + j) % 4)
    return took


def path_piece(prev, cur, nxt, widen=False):
    """path tile and turn on vertex cur, joining the directions to prev and nxt (0 +x, 1 +y, 2 -x, 3 -y)"""
    d = lambda a, b: {(1, 0): 0, (0, 1): 1, (-1, 0): 2, (0, -1): 3}[(b[0] - a[0], b[1] - a[1])]
    e = {d(cur, prev), d(cur, nxt)}
    if e in ({1, 3}, {0, 2}): return ('oa_path_widen' if widen else 'oa_path_straight'), 0 if e == {1, 3} else 1
    return 'oa_path_bend', next(r for r in range(4) if e == {(3 + r) % 4, r % 4})


def squares(text, ch):
    rows = text.strip('\n').split('\n')[::-1]
    return {(i, j) for j, r in enumerate(rows) for i, c in enumerate(r) if c in ch}


TEST_MAP = """
......AAAA....
.....AAAAAAA..
...AAAAAAAAAA.
...AAAAAAAAAAA
...AAAAAAAAAA.
....AAAAAAAA..
.....AAAAAA...
..............
......SS......
..............
....AAAAAAA...
...AAAAAAAAA..
..AAAAAAAAAAA.
..AAAAAAAAAAA.
.AAAAAAAAAAAA.
.AAAAAAppppAA.
.AAAAAAppppAA.
.AAAAAAppppAA.
AAAAAAAppppAA.
AAAAAAAAAAAAA.
.AAAAAAAAAAAAA
.AAAAAAAAAAAAA
..AAAAAAAAAAAA
..AAAAAAAAAAA.
...AAAAAAAAAA.
....AAAAAAAA..
......AAAA....
"""


def test_island(put):
    """the assembled check, shaped like the level reference: a long low plateau A (cliffs 8 m, a third of its 24 m
    width) with a path snaking from its front, through the arch, past a 10 x 8 m pool sunk in its top, onto the
    bridge across a 6 m gap to plateau B; the bridge pier stands on a rock spire in the gap; broad tapering undersides"""
    A_ = squares(TEST_MAP, 'Ap'); A = {q for q in A_ if q[1] < 17}; B = {q for q in A_ if q[1] > 19}; S = squares(TEST_MAP, 'S'); P = squares(TEST_MAP, 'p')
    route = [(7, 1), (7, 2), (7, 3), (6, 3), (5, 3), (4, 3)] + [(4, j) for j in range(4, 15)] + [(5, 14), (6, 14), (7, 14), (7, 15), (7, 16), (7, 17)]
    routeB = [(7, 20), (7, 21), (7, 22), (8, 22), (9, 22), (10, 22)]
    paths = {}
    for R in (route, routeB):
        for k in range(1, len(R) - 1): paths[R[k]] = path_piece(R[k - 1], R[k], R[k + 1], widen=R[k] == (4, 9))
    Z = 8; took = pool(put, P, A_, Z - 1.4)
    for region, skip in ((A, [(7, 17)]), (B, [(7, 20)])):
        for i, j in island(put, region, Z, 0, skip=skip):
            if (i, j) in took: continue
            n, r = paths.get((i, j), ('oa_ground_2', (i * 3 + j) % 4)); put(n, (2 * i, 2 * j, Z - .2), r)
    for i, j in island(put, S, Z - 4, 0): put('oa_ground_2', (2 * i, 2 * j, Z - 4.2))
    put('oa_rock_arch', (8, 12, Z)); put('oa_boulder_l', (24.5, 4, Z)); put('oa_boulder_m', (23, 28, Z), 1); put('oa_boulder_s', (15, 5, Z))
    put('oa_boulder_m', (20, 46, Z)); put('oa_boulder_s', (12, 48, Z))
    put('oa_bridge_ramp', (14, 34, Z)); put('oa_bridge_ramp', (14, 40, Z), 2)
    for y in (36, 38):
        put('oa_bridge_deck', (14, y, Z)); put('oa_bridge_balustrade', (12.58, y, Z + .5)); put('oa_bridge_balustrade', (15.42, y, Z + .5))
    put('oa_bridge_pier', (14, 37, Z - 4))


def scene(which, out, px):
    fresh(); cam = setup_render(px); B = {}
    def put(n, at, rot=0):
        if n not in B: B[n] = build(n)[0]
        place(B[n], at, rot)
    if which == 'ground':   # an 8 m patch tile beside 2 m tiles carrying a path with bends and a widening
        put('oa_ground_8', (-4, 0, 0))
        route = [(-1, 0), (0, 0), (1, 0), (1, 1), (2, 1), (2, 2), (2, 3), (2, 4)]
        paths = {route[k]: path_piece(route[k - 1], route[k], route[k + 1], widen=route[k] == (2, 2)) for k in range(1, len(route) - 1)}
        for i in range(4):
            for j in range(4):
                n, r = paths.get((i, j), ('oa_ground_2', (i + 2 * j) % 4)); put(n, (1 + 2 * i, -3 + 2 * j, 0), r)
        aim(cam, (0, 0, 0), -36, 40, 15, lens=35)
    elif which == 'cliffs':   # an 8 m mesa with straight runs, a 45-degree cut, right-angle corners and lips, on ground
        region = squares("""
.###.
#####
####.
.##..
""", '#')
        for i, j in island(put, region, 8, 0, under=False, sharp={(5, 2), (0, 2)}): put('oa_ground_2', (2 * i, 2 * j, 7.8))
        for x in range(-12, 24, 8):
            for y in range(-12, 20, 8): put('oa_ground_8' if (x + y) % 16 else 'oa_ground_8_b', (x, y, -.2), (x + y) // 8 % 4)
        aim(cam, (5, 4, 3.8), -24, 18, 24, lens=35)
    elif which == 'arch':
        for x in range(-24, 25, 8):
            for y in range(-16, 17, 8): put('oa_ground_8' if (x + y) % 16 else 'oa_ground_8_b', (x, y, -.2), (x + y) // 8 % 4)
        put('oa_rock_arch', (0, 0, 0)); put('oa_boulder_l', (4.6, -6, 0)); put('oa_boulder_m', (-4.8, -6.5, 0)); put('oa_boulder_s', (.4, -7.4, 0))
        aim(cam, (0, -2, 3.6), -4, 8, 22, lens=35)
    elif which == 'bridge':
        for k in range(-2, 3):
            put('oa_bridge_deck', (0, 2 * k, 0)); put('oa_bridge_balustrade', (-1.42, 2 * k, .5)); put('oa_bridge_balustrade', (1.42, 2 * k, .5))
        for k in (-1, 1): put('oa_bridge_pier', (0, 3 * k, -4))
        put('oa_bridge_ramp', (0, -6, 0)); put('oa_bridge_ramp', (0, 6, 0), 2)
        for x in range(-6, 7, 2):
            put(cliff_name('straight', 4), (x, -6, -4), 2); put(cliff_name('straight', 4), (x, 6, -4), 0)
            for y in (-8, -10, 8, 10): put('oa_ground_2', (x, y, -.2), (x + y) // 2 % 4)
        for x in range(-5, 6, 2):
            for y in range(-5, 6, 2): put('oa_water_2', (x, y, -2.6), (x + y) // 2 % 4)
        aim(cam, (0, 0, -1), -68, 17, 17, lens=35)
    elif which == 'water':   # a pool with 45-degree corners sunk in the ground, ground round it
        P = squares("""
.##.
####
####
.##.
""", '#'); land = {(i, j) for i in range(-4, 8) for j in range(-4, 8)}
        took = pool(put, P, land, 0)
        for i, j in verts_of(land):
            if (i, j) not in took and -3 <= i <= 7 and -3 <= j <= 7: put('oa_ground_2', (2 * i, 2 * j, 1.2), (i + j) % 4)
        aim(cam, (4, 4, .6), -30, 38, 14, lens=35)
    elif which == 'test':
        test_island(put)
        aim(cam, (14, 25, -1), 52, 31, 66, lens=35)
    else:
        raise SystemExit('unknown scene ' + which)
    if os.environ.get('OA_TOP'): aim(cam, (14, 20, 0), 0, 89, 80, ortho=46)
    render(out)


if __name__ == '__main__':
    a = sys.argv[sys.argv.index('--') + 1:]
    if a[0] == 'build':
        for n in a[1:] or NAMES: export(n)
    elif a[0] == 'scene':
        scene(a[1], a[2], (int(a[3]), int(a[3]) * 3 // 4) if len(a) > 3 else (640, 480))

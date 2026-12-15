# Set B models for the open-air level (30 Nov 2026): outpost buildings (round domed tower, stepped-roof hut, market
# hut, walk-in hangar), an octagonal landing pad and a small parked craft, and seven hand-held guns. Built on
# oa_kit.py's lean builder (Model / place / Cycles judging light like the engine); grey 64 px tiles from sb_paint.py
# (run it first), every face mapped in metres, ONE grey texture per part and the colour from the sidecar tint, so a
# record recolours any part ("c": {"trim": "#..."}). Parts: walls, trim, roof, door, glow_* (glow in the game) ...
#   blender -b --factory-startup --python sb_kit.py -- build [name ...]
#   blender -b --factory-startup --python sb_kit.py -- cells <out folder> [name ...]   (judging renders)
#   blender -b --factory-startup --python sb_kit.py -- test <out.png> [px]        (on the set A island)
# Axes (Blender): Z up. Buildings and the pad face -Y (door to -Y); the craft and the guns face +Y (Blender +Y is the
# engine's -Z, forward). Origin: bottom centre of the footprint; for a gun, the HAND POINT (see GUNS below).
import bpy, sys, os, math, json
from mathutils import Vector
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import oa_kit as OA
from oa_kit import Model, fresh, setup_render, aim, render, ROOT, TEX

# ------------------------------------------------------------------ geometry helpers
TEXOF, TINT = {}, {}   # part -> texture, part -> default tint (filled per model)


def F(M, part, pts, out=None, tile=2.0):
    """one flat face in metres: u along the face's horizontal, v up its slope (tops: x, y); out = a direction it faces
    or, as ('c', point), a point it faces away from"""
    P = [Vector(p) for p in pts]; n = Vector()
    for a, b in zip(P, P[1:] + P[:1]): n += a.cross(b)
    if n.length < 1e-12: return
    if tile == 2.0: tile = TEX_TILE.get(TEXOF[part], 2.0)
    n.normalize()
    if out is not None:
        o = (sum(P, Vector()) / len(P) - Vector(out[1])) if isinstance(out, tuple) and out and out[0] == 'c' else Vector(out)
        if n.dot(o) < 0: P = P[::-1]; n = -n
    ax = Vector((0, 0, 1)).cross(n); ax = Vector((1, 0, 0)) if ax.length < 1e-4 else ax.normalized(); ay = n.cross(ax)
    M.face(part, TEXOF[part], P, [(p.dot(ax) / tile, p.dot(ay) / tile) for p in P])


def ring(c, z, r, n, phase=.5):
    """n corners round (c.x, c.y) at height z; phase .5 puts a flat side facing -Y"""
    return [Vector((c[0] + r * math.cos(a), c[1] + r * math.sin(a), z)) for a in (-math.pi / 2 - math.pi / n + 2 * math.pi * (k + phase - .5) / n for k in range(n))]


def band(M, part, A, B, tile=2.0):
    """side faces between two rings (A, B of equal length), facing away from their axis"""
    n = len(A)
    for i in range(n):
        q = [A[i], A[(i + 1) % n], B[(i + 1) % n], B[i]]; m = sum(q, Vector()) / 4
        ctr = (sum(A, Vector()) + sum(B, Vector())) / (2 * n); F(M, part, q, ('c', Vector((ctr.x, ctr.y, m.z))), tile)


def annulus(M, part, A, B, up=True):
    """flat or sloped ring face between two rings (ledges)"""
    n = len(A)
    for i in range(n): F(M, part, [A[i], A[(i + 1) % n], B[(i + 1) % n], B[i]], (0, 0, 1 if up else -1))


def cap(M, part, R, up=True): F(M, part, R, (0, 0, 1 if up else -1))


def box(M, part, lo, hi, skip='d', tile=2.0):
    x0, y0, z0 = lo; x1, y1, z1 = hi
    c = ('c', Vector(((x0 + x1) / 2, (y0 + y1) / 2, (z0 + z1) / 2)))
    f = dict(f=[(x0, y0, z0), (x1, y0, z0), (x1, y0, z1), (x0, y0, z1)], b=[(x0, y1, z0), (x1, y1, z0), (x1, y1, z1), (x0, y1, z1)],
             l=[(x0, y0, z0), (x0, y1, z0), (x0, y1, z1), (x0, y0, z1)], r=[(x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)],
             t=[(x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)], d=[(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0)])
    for k, q in f.items():
        if k not in skip: F(M, part, q, c, tile)


def loft(M, part, rings, caps=(True, True), tile=2.0, centre=None):
    """skin a list of rings (equal corner counts, in order); faces point away from the line through the ring centres"""
    for A, B in zip(rings, rings[1:]):
        ca, cb = sum(A, Vector()) / len(A), sum(B, Vector()) / len(B)
        for i in range(len(A)):
            q = [A[i], A[(i + 1) % len(A)], B[(i + 1) % len(B)], B[i]]; F(M, part, q, ('c', (ca + cb) / 2 if centre is None else Vector(centre)), tile)
    mid = sum(rings[len(rings) // 2], Vector()) / len(rings[0])
    if caps[0]: F(M, part, rings[0], ('c', mid), tile)
    if caps[1]: F(M, part, rings[-1], ('c', mid), tile)


def cyl(M, part, a, b, r, n=8, r1=None, caps=(True, True), phase=.5):
    """a cylinder (or cone, r1) between points a and b"""
    a, b = Vector(a), Vector(b); t = (b - a).normalized(); s = t.cross(Vector((0, 0, 1)) if abs(t.z) < .9 else Vector((1, 0, 0))).normalized(); u = s.cross(t)
    R = lambda c, rr: [c + (s * math.cos(2 * math.pi * (k + phase) / n) + u * math.sin(2 * math.pi * (k + phase) / n)) * rr for k in range(n)]
    loft(M, part, [R(a, r), R(b, r if r1 is None else r1)], caps, tile=.5)


def slab(M, part, q, n, th, tile=2.0):
    """a flat panel of outline q (any polygon) standing th proud along unit normal n: front face and rim"""
    n = Vector(n).normalized(); A = [Vector(p) for p in q]; B = [p + n * th for p in A]
    F(M, part, B, n, tile); c = sum(A, Vector()) / len(A) + n * th / 2
    for i in range(len(A)): F(M, part, [A[i], A[(i + 1) % len(A)], B[(i + 1) % len(A)], B[i]], ('c', c), tile)


def on_plane(p0, nrm, x, z):
    """the point (x, ?, z) on the plane through p0 with normal nrm (walls that lean back)"""
    p0, nrm = Vector(p0), Vector(nrm); y = p0.y - (nrm.x * (x - p0.x) + nrm.z * (z - p0.z)) / nrm.y
    return Vector((x, y, z))


# ------------------------------------------------------------------ the models
STONE, GOLD, DARK, GLOW = '#6f6480', '#c8962e', '#1c161c', '#ffcc48'   # try 2: muted grey-violet stone (judge), gold yellower
DOME = '#d8aa38'
TEX_TILE = dict(sb_stone=3.0, sb_panel=4.0)   # metres one tile covers (few big blocks on walls, big roof panels)
SPECS = {}


def model(name, kind, folder, parts, describe, tags, made_for):
    def deco(fn): SPECS[name] = dict(fn=fn, kind=kind, folder=folder, parts=parts, describe=describe, tags=tags, made_for=made_for); return fn
    return deco


BUILDING = 'any outdoor level: desert or frontier outpost, colony, temple town, sci-fi base'


@model('b_dome_tower', 'level_piece', 'level', dict(walls=('sb_stone', STONE), trim=('sb_gold', GOLD), roof=('sb_gold', DOME), door=('sb_dark', DARK), glow_windows=('sb_glow', GLOW)),
       'round stone tower: a squat twelve-sided drum of big uneven stone blocks with thick metal bands at the foot, the middle and under the dome, an eight-panel ribbed dome with a ball-and-spike finial, a tall dark doorway in a thick square metal frame and a ring of tall lit window slits; 6.4 m across, 11 m tall',
       ['tower', 'round tower', 'dome', 'domed tower', 'outpost', 'temple', 'observatory', 'stone', 'building'], BUILDING)
def b_dome_tower(M, side):
    n = 12; c = (0, 0); ap = math.cos(math.pi / n)
    lo = lambda z, r: ring(c, z, r, n)
    band(M, 'trim', lo(0, 3.2), lo(.85, 3.18)); annulus(M, 'trim', lo(.85, 3.18), lo(.85, 3.0))               # thick foot band
    band(M, 'walls', lo(.85, 3.0), lo(2.5, 2.96))
    annulus(M, 'trim', lo(2.5, 2.96), lo(2.5, 3.1), up=False); band(M, 'trim', lo(2.5, 3.1), lo(3.0, 3.1)); annulus(M, 'trim', lo(3.0, 3.1), lo(3.0, 2.95))   # mid band
    band(M, 'walls', lo(3.0, 2.95), lo(5.55, 2.88))
    annulus(M, 'trim', lo(5.55, 2.88), lo(5.55, 3.02), up=False); band(M, 'trim', lo(5.55, 3.02), lo(6.3, 3.2)); annulus(M, 'trim', lo(6.3, 3.2), lo(6.3, 2.9))   # band at the dome's base
    m = 8; dr = lambda z, r: ring(c, z, r, m)   # the dome: eight panels with a metal rib on each edge
    prof = [(6.3 + 2.55 * math.sin(math.radians(a)), 2.9 * math.cos(math.radians(a))) for a in (0, 24, 48, 68, 82)]
    loft(M, 'roof', [dr(z, r) for z, r in prof], caps=(False, True), centre=(0, 0, 6.3))
    for k in range(m):
        rp = prof[::2]   # one rib per panel edge in two straight pieces (triangle budget)
        for (z0, r0), (z1, r1) in zip(rp, rp[1:]): cyl(M, 'trim', dr(z0, r0 + .05)[k], dr(z1, r1 + .05)[k], .1, n=3, caps=(False, False))
    cyl(M, 'trim', (0, 0, 8.75), (0, 0, 9.15), .45, n=6, r1=.3, caps=(False, False)); cyl(M, 'trim', (0, 0, 9.15), (0, 0, 9.4), .3, n=6, r1=.34, caps=(False, False))
    cyl(M, 'trim', (0, 0, 9.4), (0, 0, 9.75), .34, n=6, r1=.12, caps=(False, True)); cyl(M, 'trim', (0, 0, 9.75), (0, 0, 11.0), .12, n=6, r1=.0, caps=(False, False))
    y = -3.2 * ap - .03   # doorway 1.8 x 3.0 m in front of the foot band, a thick portal frame round it
    F(M, 'door', [(-.9, y, 0), (.9, y, 0), (.9, y, 3.0), (-.9, y, 3.0)], (0, -1, 0))
    for x0, x1 in ((-1.32, -.9), (.9, 1.32)): box(M, 'trim', (x0, y - .3, 0), (x1, y + .45, 3.05))
    box(M, 'trim', (-1.45, y - .34, 3.0), (1.45, y + .45, 3.55))
    r_at = lambda z: 2.95 + (2.88 - 2.95) * (z - 3.0) / (5.55 - 3.0)
    for k in range(1, n):
        th = -math.pi / 2 + 2 * math.pi * k / n; d = Vector((math.cos(th), math.sin(th), 0)); t = Vector((-d.y, d.x, 0))
        for z0, z1, w in ((3.6, 4.9, .16),) + (((1.3, 1.9, .14),) if k in (3, 6, 9) else ()):
            a = r_at((z0 + z1) / 2) * ap + .03
            F(M, 'glow_windows', [d * a + t * -w + Vector((0, 0, z0)), d * a + t * w + Vector((0, 0, z0)), d * a + t * w + Vector((0, 0, z1)), d * a + t * -w + Vector((0, 0, z1))], d)
    side['solid'] = [6.4, 11.0, 6.4]


@model('b_hut_stepped', 'level_piece', 'level', dict(walls=('sb_stone', STONE), roof=('sb_stone', STONE), trim=('sb_gold', GOLD), door=('sb_dark', DARK), glow_windows=('sb_glow', GLOW)),
       'small square stone hut with leaning walls of big uneven blocks and a stepped roof: one broad upper tier with a wide flat top, a thick metal band at each step, a dark doorway in a thick metal frame and small lit window slits; 4.2 x 4.2 m, 3.7 m tall',
       ['hut', 'house', 'dwelling', 'stepped roof', 'pyramid roof', 'outpost', 'village', 'stone', 'building'], BUILDING)
def b_hut_stepped(M, side):
    sq = lambda z, h: ring((0, 0), z, h * math.sqrt(2), 4)
    band(M, 'walls', sq(0, 2.1), sq(1.95, 1.84))
    annulus(M, 'trim', sq(1.95, 1.84), sq(1.95, 1.98), up=False); band(M, 'trim', sq(1.95, 1.98), sq(2.45, 1.98)); annulus(M, 'trim', sq(2.45, 1.98), sq(2.45, 1.55))
    band(M, 'roof', sq(2.45, 1.55), sq(3.25, 1.42))
    annulus(M, 'trim', sq(3.25, 1.42), sq(3.25, 1.52), up=False); band(M, 'trim', sq(3.25, 1.52), sq(3.65, 1.52)); annulus(M, 'trim', sq(3.65, 1.52), sq(3.65, 1.3))
    cap(M, 'roof', sq(3.65, 1.3))   # the broad flat top
    nf = Vector((0, -1.95, .26)).normalized(); p0 = (0, -2.1, 0)   # the leaning front wall
    P = lambda x, z, o=0: on_plane(p0, nf, x, z) + nf * o
    F(M, 'door', [P(-.5, 0, .02), P(.5, 0, .02), P(.5, 1.55, .02), P(-.5, 1.55, .02)], nf)
    for q in ([P(-.82, 0), P(-.5, 0), P(-.5, 1.55), P(-.82, 1.55)], [P(.5, 0), P(.82, 0), P(.82, 1.55), P(.5, 1.55)], [P(-.82, 1.55), P(.82, 1.55), P(.82, 1.88), P(-.82, 1.88)]):
        slab(M, 'trim', q, nf, .12)
    for sx in (-1, 1):   # three slits on each side wall, two on the back
        ns = Vector((sx * 1.95, 0, .26)).normalized()
        for y in (-.7, 0, .7):
            x = lambda z: sx * (2.1 - .133 * z) + sx * .02
            F(M, 'glow_windows', [(x(.95), y - .09, .95), (x(.95), y + .09, .95), (x(1.45), y + .09, 1.45), (x(1.45), y - .09, 1.45)], ns)
    for x0 in (-.55, .55):
        yb = lambda z: 2.1 - .133 * z + .02
        F(M, 'glow_windows', [(x0 - .09, yb(.95), .95), (x0 + .09, yb(.95), .95), (x0 + .09, yb(1.45), 1.45), (x0 - .09, yb(1.45), 1.45)], (0, 1, .1))
    side['solid'] = [4.2, 3.65, 4.2]


@model('b_hut_market', 'level_piece', 'level', dict(walls=('sb_ashlar', '#c4987c'), roof=('sb_cloth', '#b84e46'), posts=('sb_wood', '#6a4a36'), door=('sb_dark', DARK), glow_windows=('sb_glow', GLOW)),
       'small market hut: low rough stone walls under a steep sagging cloth tent roof with deep draped folds and a scalloped hanging hem, the roof held past the walls on four thin wooden corner poles and a ridge pole, an open dark doorway and small lit windows; 4.1 x 3.3 m, 3.6 m tall',
       ['hut', 'market', 'stall', 'tent roof', 'awning', 'shop', 'bazaar', 'village', 'outpost', 'building'], BUILDING)
def b_hut_market(M, side):
    W, D, H = 1.7, 1.25, 2.05
    box(M, 'walls', (-W, -D, 0), (W, D, H), skip='dt')
    X = [-2.05, -1.37, -.68, 0, .68, 1.37, 2.05]; EZ, RZ, EY = 1.9, 3.6, 1.65
    sag = lambda i: .24 if i % 2 else 0
    for sy in (-1, 1):   # each slope: 3 rows from eave to ridge, the panel middles sagging between the poles' lines
        rows = []
        for t in (0, .5, 1):
            rows.append([Vector((x, sy * EY * (1 - t), EZ + (RZ - EZ) * t - sag(i) * math.sin(math.pi * max(t, .15)) * (1 - t * .6))) for i, x in enumerate(X)])
        for A, B in zip(rows, rows[1:]):
            for i in range(len(X) - 1):
                q = [A[i], A[i + 1], B[i + 1], B[i]]; F(M, 'roof', q, (0, sy, 1)); F(M, 'roof', q, (0, -sy, -1))
        for i in range(len(X) - 1):   # the hanging hem, scalloped: deepest in each panel middle
            a, b = rows[0][i], rows[0][i + 1]; da, db = (.24 if i % 2 == 0 else .42), (.42 if i % 2 == 0 else .24)
            q = [a - Vector((0, 0, da)), b - Vector((0, 0, db)), b, a]; F(M, 'roof', q, (0, sy, 0)); F(M, 'roof', q, (0, -sy, 0))
    for sx in (-1, 1):   # cloth gable ends, stone gables under them
        t = [(sx * 2.02, -EY + .04, EZ), (sx * 2.02, EY - .04, EZ), (sx * 2.02, 0, RZ - .02)]; F(M, 'roof', t, (sx, 0, 0)); F(M, 'roof', t, (-sx, 0, 0))
        tw = [(sx * W, -D, H), (sx * W, D, H), (sx * W, 0, 3.3)]; F(M, 'walls', tw, (sx, 0, 0))
    for sx in (-1, 1):
        for sy in (-1, 1): box(M, 'posts', (sx * 2.0 - .06, sy * 1.6 - .06, 0), (sx * 2.0 + .06, sy * 1.6 + .06, EZ + .06), skip='d')
    box(M, 'posts', (-2.06, -.05, RZ - .08), (2.06, .05, RZ + .04), skip='')
    F(M, 'door', [(-.05, -D - .02, 0), (.85, -D - .02, 0), (.85, -D - .02, 1.6), (-.05, -D - .02, 1.6)], (0, -1, 0))
    x0, y0 = -1.0, -D - .025
    F(M, 'glow_windows', [(x0 - .19, y0, 1.05), (x0 + .19, y0, 1.05), (x0 + .19, y0, 1.42), (x0 - .19, y0, 1.42)], (0, -1, 0))
    box(M, 'posts', (x0 - .27, y0 - .08, .97), (x0 + .27, y0 + .02, 1.05), skip='')
    F(M, 'glow_windows', [(W + .02, -.55, 1.05), (W + .02, -.17, 1.05), (W + .02, -.17, 1.42), (W + .02, -.55, 1.42)], (1, 0, 0))
    side['solid'] = [3.5, 2.05, 2.6]


@model('b_hangar_walkin', 'level_piece', 'level', dict(walls=('sb_stone', STONE), roof=('sb_panel', '#7a6e8a'), trim=('sb_gold', GOLD), door=('sb_dark', '#2a2228'), glow_lights=('sb_glow', GLOW)),
       'low bunker hangar of big uneven stone blocks: a flat roof of big panels with three big lit roof lights, wide chamfered shoulders sloping down each side and short slopes front and back, heavy metal corner brackets, a huge open doorway 8 m wide and 4 m high with its top corners cut at 45 degrees in a thick metal frame, a dark walk-in tunnel 6.5 m deep with a floor and a row of small ceiling lights, lit window slits on the sides; 12 x 9 m, 5.2 m tall; the doorway and inside are walkable (sidecar solid_boxes)',
       ['hangar', 'garage', 'bunker', 'base', 'tunnel', 'entrance', 'goal', 'level end', 'walk-in', 'outpost', 'sci-fi', 'building'], BUILDING + '; the end goal of a level (walk into the doorway); fits a 14 m plateau with a metre spare each side')
def b_hangar_walkin(M, side):
    W, Y0, Y1, ZW, ZF, ZT, IN, INF = 6.0, -4.5, 4.5, 2.9, 4.8, 5.2, 2.0, .6
    a = IN * (ZF - ZW) / (ZT - ZW)
    O = [(-W, 0), (-W, ZW), (-W + a, ZF), (W - a, ZF), (W, ZW), (W, 0)]   # the end walls (front and back) up to the short slope
    H = [(-4.0, 0), (-4.0, 3.2), (-3.2, 4.0), (3.2, 4.0), (4.0, 3.2), (4.0, 0)]   # the doorway: 45-degree cut top corners
    DEEP = 2.0   # the tunnel runs from the front (y -4.5) to y 2: 6.5 m
    for sx in (-1, 1):   # side walls and the wide chamfered shoulders (each a hexagon between the hips)
        F(M, 'walls', [(sx * W, Y0, 0), (sx * W, Y1, 0), (sx * W, Y1, ZW), (sx * W, Y0, ZW)], (sx, 0, 0))
        F(M, 'roof', [(sx * W, Y0, ZW), (sx * W, Y1, ZW), (sx * (W - a), Y1, ZF), (sx * (W - IN), Y1 - INF, ZT), (sx * (W - IN), Y0 + INF, ZT), (sx * (W - a), Y0, ZF)], (sx, 0, 1))
    for sy, y in ((-1, Y0), (1, Y1)):   # short slopes front and back
        F(M, 'roof', [(-W + a, y, ZF), (W - a, y, ZF), (W - IN, y - sy * INF, ZT), (-W + IN, y - sy * INF, ZT)], (0, sy, 1))
    F(M, 'roof', [(-W + IN, Y0 + INF, ZT), (W - IN, Y0 + INF, ZT), (W - IN, Y1 - INF, ZT), (-W + IN, Y1 - INF, ZT)], (0, 0, 1))
    F(M, 'walls', [(x, Y1, z) for x, z in O], (0, 1, 0))
    for q in ((O[0], H[0], H[1], O[1]), (O[1], H[1], H[2], O[2]), (O[2], H[2], H[3], O[3]), (O[3], H[3], H[4], O[4]), (O[4], H[4], H[5], O[5])):   # front wall round the doorway: five convex pieces
        F(M, 'walls', [(x, Y0, z) for x, z in q], (0, -1, 0))
    for (x0, z0), (x1, z1) in zip(H, H[1:]):   # the tunnel: walls and ceiling facing in, the back wall, the floor
        F(M, 'door', [(x0, Y0, z0), (x1, Y0, z1), (x1, DEEP, z1), (x0, DEEP, z0)], (-(x0 + x1), 0, -(z0 + z1)))
    F(M, 'door', [(x, DEEP, z) for x, z in H], (0, -1, 0))
    F(M, 'door', [(-4.0, Y0, .02), (4.0, Y0, .02), (4.0, DEEP, .02), (-4.0, DEEP, .02)], (0, 0, 1))
    # the thick metal frame: .6 wide, .45 proud, its top corners cut at 45 degrees like the doorway
    Ho = [(-4.6, 0), (-4.6, 3.45), (-3.45, 4.6), (3.45, 4.6), (4.6, 3.45), (4.6, 0)]; yf = Y0 - .45
    for i in range(len(H) - 1):
        F(M, 'trim', [(H[i][0], yf, H[i][1]), (H[i + 1][0], yf, H[i + 1][1]), (Ho[i + 1][0], yf, Ho[i + 1][1]), (Ho[i][0], yf, Ho[i][1])], (0, -1, 0))
        for L, s in ((Ho, 1), (H, -1)):
            (x0, z0), (x1, z1) = L[i], L[i + 1]; F(M, 'trim', [(x0, Y0, z0), (x1, Y0, z1), (x1, yf, z1), (x0, yf, z0)], (s * (x0 + x1), 0, s * (z0 + z1)))
    for sx in (-1, 1):
        for sy, y in ((-1, Y0), (1, Y1)):   # heavy corner brackets: an L of metal round each corner, a strap up each hip
            xa, xb = sorted((sx * (W + .12), sx * (W - .75))); ya, yb = sorted((y + sy * .12, y - sy * .75))
            box(M, 'trim', (xa, ya, 0), (xb, yb, ZW + .1))
            box(M, 'trim', (xa, ya, ZW - .45), (xb, yb, ZW + .1))
            cyl(M, 'trim', (sx * W, y, ZW), (sx * (W - a), y, ZF), .2, n=4); cyl(M, 'trim', (sx * (W - a), y, ZF), (sx * (W - IN), y - sy * INF, ZT), .2, n=4)
        F(M, 'trim', [(sx * (W + .08), Y0, ZW - .4), (sx * (W + .08), Y1, ZW - .4), (sx * (W + .08), Y1, ZW), (sx * (W + .08), Y0, ZW)], (sx, 0, 0))   # thick band under the shoulder
        for y in (-2.6, -1.5, -.4, .7):   # lit slits on the side walls
            F(M, 'glow_lights', [(sx * (W + .1), y - .16, 1.0), (sx * (W + .1), y + .16, 1.0), (sx * (W + .1), y + .16, 2.1), (sx * (W + .1), y - .16, 2.1)], (sx, 0, 0))
    F(M, 'trim', [(-W + a, Y0 - .06, ZF - .35), (W - a, Y0 - .06, ZF - .35), (W - a, Y0 - .06, ZF), (-W + a, Y0 - .06, ZF)], (0, -1, 0))   # band along the front top edge
    for x in (-2.7, 0, 2.7):   # three big roof lights in thick metal frames
        box(M, 'trim', (x - 1.15, -2.6, ZT), (x + 1.15, -.6, ZT + .12), skip='d')
        F(M, 'glow_lights', [(x - .9, -2.35, ZT + .14), (x + .9, -2.35, ZT + .14), (x + .9, -.85, ZT + .14), (x - .9, -.85, ZT + .14)], (0, 0, 1))
    for y in (-4.0, -2.2, -.4, 1.4):   # a row of small lights across the tunnel ceiling at each step in
        for x in (-2.4, -.8, .8, 2.4):
            F(M, 'glow_lights', [(x - .3, y - .14, 3.97), (x + .3, y - .14, 3.97), (x + .3, y + .14, 3.97), (x - .3, y + .14, 3.97)], (0, 0, -1))
    F(M, 'glow_lights', [(-1.6, DEEP - .03, 2.0), (1.6, DEEP - .03, 2.0), (1.6, DEEP - .03, 2.3), (-1.6, DEEP - .03, 2.3)], (0, -1, 0))
    # collision: the two side blocks (with the frame), the back, the roof over the doorway; the doorway and inside stay open
    sb = [((-W - .15, Y0 - .5, 0), (-4.0, Y1 + .15, ZT)), ((4.0, Y0 - .5, 0), (W + .15, Y1 + .15, ZT)), ((-4.0, DEEP, 0), (4.0, Y1 + .15, ZT)), ((-4.0, Y0 - .5, 4.0), (4.0, DEEP, ZT))]
    side['solid'] = None; side['solid_boxes'] = [eng_box(lo, hi) for lo, hi in sb]
    side['goal'] = dict(at=[0.0, 2.0, round(-(Y0 + 1.5), 2)], size=[8.0, 4.0, 3.0], note='a trigger just inside the doorway (engine axes): walking in ends the level')


@model('b_pad_octagon', 'level_piece', 'level', dict(slabs=('sb_slabs', '#6c5e68'), trim=('sb_gold', '#e6b23c'), glow_lights=('sb_glow', GLOW)),
       'octagonal landing pad: a low eight-sided platform of stone slabs with a bevelled edge, a painted border band inset from the edge and a small light at each corner; 8 m across, 30 cm tall',
       ['landing pad', 'helipad', 'pad', 'platform', 'octagon', 'spaceport', 'outpost', 'parking', 'floor'], 'any level: a landing or parking pad for a craft, a spawn or goal platform')
def b_pad_octagon(M, side):
    n = 8; ap = math.cos(math.pi / n); R = lambda a: a / ap
    band(M, 'slabs', ring((0, 0), 0, R(4.0), n), ring((0, 0), .22, R(3.88), n)); annulus(M, 'slabs', ring((0, 0), .22, R(3.88), n), ring((0, 0), .28, R(3.76), n))
    cap(M, 'slabs', ring((0, 0), .28, R(3.76), n))
    annulus(M, 'trim', ring((0, 0), .29, R(3.55), n), ring((0, 0), .29, R(3.2), n))
    for p in ring((0, 0), .28, R(3.62), n):
        box(M, 'glow_lights', (p.x - .11, p.y - .11, .28), (p.x + .11, p.y + .11, .36), skip='d')
    side['solid'] = [8.0, .3, 8.0]; side['tile'] = 8.0


@model('v_shuttle_small', 'prop', 'props', dict(hull=('sb_hull', '#d2c0a8'), panels=('sb_metal', '#56565e'), stripe=('sb_hull', '#d86a28'), glass=('sb_glow', '#2a3a4c'), glow_engines=('sb_glow', '#8cd0ff')),
       'small parked two-seat shuttle craft: a stubby rounded body, a big bubble canopy over the front, short stubby wings bent down with coloured tips, two round engine pods at the back with lit nozzles, one swept tail fin and three short landing legs with foot pads; 5 m long',
       ['shuttle', 'spaceship', 'ship', 'craft', 'hover craft', 'dropship', 'vehicle', 'parked', 'landing pad', 'sci-fi', 'prop'], 'any level: a parked craft on a landing pad (prop, not an enemy)')
def v_shuttle_small(M, side):
    def sec(y, hw, zb, zt):
        h = zt - zb
        return [Vector(q) for q in ((-hw * .55, y, zb), (hw * .55, y, zb), (hw, y, zb + h * .34), (hw, y, zb + h * .66), (hw * .62, y, zt), (-hw * .62, y, zt), (-hw, y, zb + h * .66), (-hw, y, zb + h * .34))]
    st = [(-2.4, .5, .98, 1.45), (-1.7, .86, .74, 1.72), (-.5, 1.0, .66, 1.86), (.6, .95, .68, 1.8), (1.6, .72, .78, 1.56), (2.45, .3, .96, 1.24)]
    rings = [sec(*s) for s in st]; loft(M, 'hull', rings, centre=None)
    for A, B in zip(rings, rings[1:]):   # an orange stripe along each side face, standing 1.5 cm proud
        for i0, i1, sx in ((2, 3, 1), (7, 6, -1)):
            a0, a1, b0, b1 = A[i0], A[i1], B[i0], B[i1]
            lerp = lambda p, q, t: p + (q - p) * t
            q = [lerp(a0, a1, .3), lerp(b0, b1, .3), lerp(b0, b1, .7), lerp(a0, a1, .7)]
            nrm = (q[1] - q[0]).cross(q[3] - q[0]).normalized(); nrm = nrm if nrm.x * sx > 0 else -nrm
            F(M, 'stripe', [p + nrm * .015 for p in q], nrm)
    cs = [(.0, .5, 1.85, 1.87), (.45, .62, 1.83, 2.32), (1.0, .6, 1.77, 2.28), (1.5, .45, 1.64, 1.98), (1.85, .22, 1.54, 1.62)]
    can = [[Vector((-hw * math.cos(math.pi * k / 6), y, zb + (zt - zb) * math.sin(math.pi * k / 6))) for k in range(7)] for y, hw, zb, zt in cs]
    for A, B in zip(can, can[1:]):
        for i in range(6): F(M, 'glass', [A[i], A[i + 1], B[i + 1], B[i]], ('c', Vector((0, (A[0].y + B[0].y) / 2, 1.6))), tile=1.0)
    F(M, 'glass', can[0], (0, -1, 0)); F(M, 'glass', can[-1], (0, 1, 0))
    for sx in (-1, 1):   # stub wings bent down: an inner hull panel and an orange tip, top, bottom and edges
        root = [(sx * .9, -1.35, 1.12), (sx * .9, .35, 1.12)]; mid = [(sx * 1.85, -1.15, .8), (sx * 1.85, -.15, .8)]; tip = [(sx * 2.4, -1.05, .6), (sx * 2.4, -.45, .6)]
        for part, a, b in (('hull', root, mid), ('stripe', mid, tip)):
            top = [Vector(p) + Vector((0, 0, .07)) for p in (a[0], b[0], b[1], a[1])]; bot = [Vector(p) - Vector((0, 0, .07)) for p in (a[0], b[0], b[1], a[1])]
            F(M, part, top, (0, 0, 1)); F(M, part, bot, (0, 0, -1))
            for i in range(4):
                if part == 'hull' and i == 3: continue
                F(M, part, [bot[i], bot[(i + 1) % 4], top[(i + 1) % 4], top[i]], ('c', sum(top, Vector()) / 4 - Vector((0, 0, .07))))
        cyl(M, 'panels', (sx * 1.02, -1.2, 1.5), (sx * 1.02, -2.7, 1.5), .36, n=8)
        cyl(M, 'panels', (sx * 1.02, -.85, 1.5), (sx * 1.02, -1.2, 1.5), .16, n=8, r1=.36, caps=(True, False))
        F(M, 'glow_engines', [Vector((sx * 1.02 + .27 * math.cos(2 * math.pi * k / 8), -2.72, 1.5 + .27 * math.sin(2 * math.pi * k / 8))) for k in range(8)], (0, -1, 0))
    fin = [(-2.45, 1.38), (-1.45, 1.72), (-1.95, 2.55), (-2.6, 2.55)]   # swept tail fin, its top edge orange
    for part, pts in (('hull', [fin[0], fin[1], (-1.75, 2.2), (-2.5, 2.2)]), ('stripe', [(-2.5, 2.2), (-1.75, 2.2), fin[2], fin[3]])):
        A = [Vector((-.05, y, z)) for y, z in pts]; B = [Vector((.05, y, z)) for y, z in pts]
        F(M, part, A, (-1, 0, 0)); F(M, part, B, (1, 0, 0))
        for i in range(4): F(M, part, [A[i], A[(i + 1) % 4], B[(i + 1) % 4], B[i]], ('c', sum(A, Vector()) / 4))
    for x, y, z in ((0, 1.7, .8), (-.75, -1.0, .7), (.75, -1.0, .7)):   # landing legs with foot pads
        box(M, 'panels', (x - .06, y - .06, .08), (x + .06, y + .06, z), skip='d')
        box(M, 'panels', (x - .18, y - .18, 0), (x + .18, y + .18, .08))
    side['solid'] = [4.9, 2.6, 5.4]; side['anim'] = 'static'


# GUNS: built in metres at real size (a little chunkier), muzzle along +Y (the engine's -Z, forward), top up +Z.
# ORIGIN = the HAND POINT: the middle of the firing hand's closed fist on the pistol grip, half way down the grip
# and centred on it left to right. Attach a gun by putting its origin on the hand bone's palm point with the barrel
# along the hand's forward. Sidecar "hand" (always [0, 0, 0]), "hand2" (the support hand, two-handed guns) and
# "muzzle" are in the engine's axes (x right, y up, z back: forward is -z).
GUNS = {}
GUN_PARTS = dict(body=('sb_metal', '#3c3e44'), parts=('sb_metal', '#787a80'), grip=('sb_grip', '#5e4430'), glow_light=('sb_glow', '#48e0ff'))


def grip(M, y0, y1, ztop, back, zbot, w, part='grip'):
    """a pistol grip: top edge y0..y1 at ztop, raked back by `back` at zbot"""
    A = [Vector(q) for q in ((-w, y0, ztop), (w, y0, ztop), (w, y1, ztop), (-w, y1, ztop))]
    B = [p + Vector((0, -back, zbot - ztop)) for p in A]; loft(M, part, [A, B], caps=(False, True), tile=.25)


def gun(name, describe, tags, hand, hand2, muzzle, accent):
    def deco(fn):
        SPECS[name] = dict(fn=fn, kind='prop', folder='props', parts=dict(GUN_PARTS, accent=('sb_metal', accent)), describe=describe, tags=tags + ['gun', 'weapon', 'held', 'hand-held'],
                           made_for='any shooter or action game: held by the player or a bot (origin = hand point; see sb_kit.py GUNS)', hand=hand, hand2=hand2, muzzle=muzzle)
        return fn
    return deco


T = .25   # metres per tile on guns
GUN_THICK = 1.4


@gun('gun_sidearm', 'chunky sidearm pistol: a boxy slide over a short frame, a short barrel tip, a thick raked grip with ridges, a trigger guard and a small light on the back of the slide; 22 cm long',
     ['pistol', 'sidearm', 'handgun'], (0, -.035, -.045), None, (0, .148, .046), '#e07a20')
def gun_sidearm(M, side):
    box(M, 'body', (-.018, -.06, .022), (.018, .13, .07), skip='', tile=T); box(M, 'parts', (-.016, -.05, -.004), (.016, .1, .022), skip='', tile=T)
    cyl(M, 'parts', (0, .13, .046), (0, .148, .046), .01, n=6)
    grip(M, -.055, -.008, -.004, .028, -.105, .017)
    box(M, 'parts', (-.006, -.005, -.032), (.006, .045, -.024), skip='', tile=T); box(M, 'parts', (-.006, .037, -.032), (.006, .045, -.004), skip='', tile=T)
    box(M, 'accent', (-.0195, -.045, .021), (.0195, -.025, .071), skip='', tile=T)   # accent band round the slide
    F(M, 'glow_light', [(-.007, -.0605, .052), (.007, -.0605, .052), (.007, -.0605, .064), (-.007, -.0605, .064)], (0, -1, 0))


@gun('gun_smg', 'compact submachine gun: a boxy receiver, a short ribbed barrel shroud, a straight box magazine under the middle, a raked pistol grip, a folded wire stock and a small top sight with a light; 45 cm long',
     ['smg', 'submachine gun', 'machine pistol', 'automatic'], (0, -.07, -.06), (0, .2, .0), (0, .29, .035), '#30b0a0')
def gun_smg(M, side):
    box(M, 'body', (-.023, -.12, -.01), (.023, .16, .07), skip='', tile=T)
    cyl(M, 'parts', (0, .16, .035), (0, .26, .035), .022, n=8); cyl(M, 'body', (0, .26, .035), (0, .29, .035), .012, n=6)
    box(M, 'parts', (-.015, .03, -.14), (.015, .07, -.01), skip='t', tile=T); box(M, 'accent', (-.017, .028, -.175), (.017, .072, -.14), skip='', tile=T)   # magazine with an accent base
    grip(M, -.065, -.022, -.01, .025, -.115, .019)
    for z in (.0, .05): box(M, 'parts', (-.006, -.3, z), (.006, -.12, z + .012), skip='', tile=T)
    box(M, 'parts', (-.02, -.315, -.03), (.02, -.295, .075), skip='', tile=T)
    box(M, 'parts', (-.01, .07, .07), (.01, .11, .09), skip='d', tile=T)
    F(M, 'glow_light', [(-.006, .069, .074), (.006, .069, .074), (.006, .069, .086), (-.006, .069, .086)], (0, -1, 0))


@gun('gun_shotgun', 'pump shotgun: a thick barrel over a tube magazine, a fat ribbed pump grip under the barrel, a boxy receiver, a solid wooden stock running into the grip and a small light on the receiver; 95 cm long',
     ['shotgun', 'pump shotgun', 'scattergun', 'boomstick'], (0, -.15, -.035), (0, .335, .0), (0, .62, .047), '#c83030')
def gun_shotgun(M, side):
    box(M, 'body', (-.025, -.12, -.02), (.025, .12, .065), skip='', tile=T)
    cyl(M, 'body', (0, .12, .047), (0, .62, .047), .03, n=8); cyl(M, 'parts', (0, .12, .0), (0, .52, .0), .022, n=8)   # wide barrel over the tube
    cyl(M, 'grip', (0, .25, .0), (0, .42, .0), .042, n=8); cyl(M, 'accent', (0, .55, .047), (0, .585, .047), .036, n=8)
    A = [Vector(q) for q in ((-.023, -.12, -.02), (.023, -.12, -.02), (.023, -.12, .062), (-.023, -.12, .062))]
    Bq = [Vector(q) for q in ((-.025, -.2, -.075), (.025, -.2, -.075), (.025, -.2, .05), (-.025, -.2, .05))]
    C = [Vector(q) for q in ((-.027, -.5, -.11), (.027, -.5, -.11), (.027, -.5, .05), (-.027, -.5, .05))]
    loft(M, 'grip', [A, Bq, C], caps=(False, True), tile=T)
    box(M, 'parts', (-.007, -.02, -.05), (.007, .05, -.04), skip='', tile=T)
    F(M, 'glow_light', [(.026, .0, .03), (.026, .03, .03), (.026, .03, .045), (.026, .0, .045)], (1, 0, 0))


@gun('gun_rifle', 'assault rifle: a boxy receiver with a carry handle sight on top, a long handguard, a thin barrel with a muzzle brake, a forward-curved magazine, a raked pistol grip and a solid stock; 105 cm long',
     ['rifle', 'assault rifle', 'carbine', 'automatic', 'soldier'], (0, -.09, -.07), (0, .3, .02), (0, .63, .035), '#d8a820')
def gun_rifle(M, side):
    box(M, 'body', (-.025, -.14, -.02), (.025, .18, .07), skip='', tile=T); box(M, 'parts', (-.023, .18, -.01), (.023, .42, .06), skip='', tile=T)
    box(M, 'accent', (-.025, .26, -.012), (.025, .31, .062), skip='', tile=T)
    cyl(M, 'body', (0, .42, .035), (0, .6, .035), .012, n=6); cyl(M, 'parts', (0, .58, .035), (0, .63, .035), .019, n=6)
    A = [Vector(q) for q in ((-.016, .02, -.02), (.016, .02, -.02), (.016, .07, -.02), (-.016, .07, -.02))]
    loft(M, 'parts', [A, [p + Vector((0, .02, -.08)) for p in A], [p + Vector((0, .055, -.15)) for p in A]], caps=(False, True), tile=T)
    grip(M, -.09, -.048, -.02, .028, -.125, .02)
    for y0 in (-.07, .08): box(M, 'body', (-.008, y0, .07), (.008, y0 + .03, .1), skip='d', tile=T)
    box(M, 'body', (-.012, -.075, .1), (.012, .115, .118), skip='', tile=T)
    A = [Vector(q) for q in ((-.023, -.14, -.02), (.023, -.14, -.02), (.023, -.14, .068), (-.023, -.14, .068))]
    loft(M, 'body', [A, [Vector(q) for q in ((-.025, -.42, -.085), (.025, -.42, -.085), (.025, -.42, .07), (-.025, -.42, .07))]], caps=(False, True), tile=T)
    box(M, 'parts', (-.027, -.44, -.09), (.027, -.42, .075), skip='', tile=T)
    F(M, 'glow_light', [(-.006, .1155, .1), (.006, .1155, .1), (.006, .1155, .114), (-.006, .1155, .114)], (0, 1, 0))


@gun('gun_heavy', 'heavy machine gun: a bulky receiver, a fat round barrel shroud with three raised rings, a barrel tip, a big round drum magazine under the receiver, a carry handle on top, a rear pistol grip and a stub stock; 115 cm long',
     ['heavy gun', 'machine gun', 'minigun', 'lmg', 'heavy weapon', 'drum'], (0, -.17, -.095), (0, .06, .155), (0, .82, .04), '#40a050')
def gun_heavy(M, side):
    box(M, 'body', (-.046, -.2, -.04), (.046, .15, .1), skip='', tile=T)
    cyl(M, 'body', (0, .15, .04), (0, .75, .04), .05, n=8)
    for y in (.3, .48, .66): cyl(M, 'parts', (0, y, .04), (0, y + .025, .04), .058, n=8)
    cyl(M, 'parts', (0, .75, .04), (0, .82, .04), .022, n=6)
    cyl(M, 'accent', (-.045, -.03, -.1), (.045, -.03, -.1), .095, n=10)   # the drum magazine under the receiver
    for y0 in (-.03, .1): box(M, 'parts', (-.009, y0, .1), (.009, y0 + .02, .16), skip='d', tile=T)
    box(M, 'parts', (-.012, -.035, .16), (.012, .125, .18), skip='', tile=T)
    grip(M, -.185, -.14, -.04, .03, -.155, .022)
    box(M, 'body', (-.04, -.33, -.02), (.04, -.2, .085), skip='', tile=T)
    F(M, 'glow_light', [(-.01, -.2005, .07), (.01, -.2005, .07), (.01, -.2005, .09), (-.01, -.2005, .09)], (0, -1, 0))


@gun('gun_sniper', 'long sniper rifle: a slim receiver, a very long thin barrel with a muzzle brake, a long fore-end with a folded bipod under it, a big scope with wide lenses on mounts, a small box magazine, a raked grip and a long stock; 130 cm long',
     ['sniper', 'sniper rifle', 'marksman', 'long rifle', 'scope'], (0, -.085, -.07), (0, .33, -.01), (0, .87, .03), '#3878d8')
def gun_sniper(M, side):
    box(M, 'body', (-.022, -.12, -.02), (.022, .16, .06), skip='', tile=T); box(M, 'body', (-.02, .16, -.012), (.02, .42, .052), skip='', tile=T)
    cyl(M, 'body', (0, .42, .03), (0, .84, .03), .012, n=6); cyl(M, 'parts', (0, .82, .03), (0, .87, .03), .02, n=6)
    cyl(M, 'parts', (0, -.06, .13), (0, .2, .13), .028, n=8); cyl(M, 'parts', (0, -.1, .13), (0, -.06, .13), .042, n=8, r1=.028); cyl(M, 'parts', (0, .2, .13), (0, .25, .13), .028, n=8, r1=.046)
    for y0 in (-.01, .14): cyl(M, 'accent', (0, y0, .13), (0, y0 + .02, .13), .033, n=8)
    for y0 in (-.02, .13): box(M, 'body', (-.008, y0, .06), (.008, y0 + .025, .105), skip='d', tile=T)
    for sx in (-1, 1): box(M, 'parts', (sx * .016 - .005, .24, -.03), (sx * .016 + .005, .5, -.018), skip='', tile=T)
    box(M, 'parts', (-.014, .0, -.07), (.014, .05, -.02), skip='t', tile=T)
    grip(M, -.085, -.045, -.02, .025, -.12, .018)
    A = [Vector(q) for q in ((-.02, -.12, -.02), (.02, -.12, -.02), (.02, -.12, .058), (-.02, -.12, .058))]
    loft(M, 'grip', [A, [Vector(q) for q in ((-.022, -.2, -.07), (.022, -.2, -.07), (.022, -.2, .06), (-.022, -.2, .06))], [Vector(q) for q in ((-.024, -.47, -.095), (.024, -.47, -.095), (.024, -.47, .06), (-.024, -.47, .06))]], caps=(False, True), tile=T)
    F(M, 'glow_light', [Vector((.034 * math.cos(2 * math.pi * k / 8), -.1005, .13 + .034 * math.sin(2 * math.pi * k / 8))) for k in range(8)], (0, -1, 0))


@gun('gun_launcher', 'shoulder rocket launcher: a wide eight-sided tube with a raised front ring and a flared rear end, a boxy sight on the left side with a lit lens, a front grip and a rear pistol grip under the tube; 115 cm long',
     ['launcher', 'rocket launcher', 'bazooka', 'rpg', 'missile', 'heavy weapon'], (0, -.06, -.05), (0, .14, -.05), (0, .5, .075), '#e0b020')
def gun_launcher(M, side):
    cyl(M, 'body', (0, -.55, .075), (0, .44, .075), .085, n=8); cyl(M, 'parts', (0, .42, .075), (0, .5, .075), .098, n=8, caps=(True, False))   # fat tube
    cyl(M, 'parts', (0, -.55, .075), (0, -.65, .075), .085, n=8, r1=.118, caps=(False, False)); cyl(M, 'accent', (0, .24, .075), (0, .3, .075), .09, n=8)
    box(M, 'parts', (-.13, .02, .09), (-.085, .16, .16), skip='', tile=T); box(M, 'parts', (-.1, .06, .05), (-.08, .1, .09), skip='', tile=T)
    grip(M, .12, .165, .01, .022, -.1, .018); grip(M, -.08, -.035, .01, .025, -.11, .019)
    F(M, 'glow_light', [(-.123, .0195, .105), (-.092, .0195, .105), (-.092, .0195, .145), (-.123, .0195, .145)], (0, -1, 0))


# ------------------------------------------------------------------ build, place, export
def eng(v): return [round(v[0], 3), round(v[2], 3), round(-v[1], 3)]   # Blender (x, y, z) -> engine (x, up, -y)


def eng_box(lo, hi):
    c = [(a + b) / 2 for a, b in zip(lo, hi)]; s = [b - a for a, b in zip(lo, hi)]
    return dict(at=eng(c), size=[round(s[0], 3), round(s[2], 3), round(s[1], 3)])


def build(name):
    S = SPECS[name]; M = Model(name); side = {}
    TEXOF.clear(); TINT.clear()
    for p, (tex, tint) in S['parts'].items(): TEXOF[p] = tex; TINT[p] = tint
    S['fn'](M, side)
    if 'hand' in S:   # guns: move the hand point to the origin
        h = Vector(S['hand'])
        k = Vector((GUN_THICK, 1, GUN_THICK))   # try 2: 1.4x thicker cross-sections so they read at third-person distance
        for part, (tex, Fs) in M.parts.items(): M.parts[part][1] = [([(p - h) * k for p in pts], uvs) for pts, uvs in Fs]
    return M, side, dict(TINT)


def srgb2lin(c): c = c / 255; return c / 12.92 if c <= .04045 else ((c + .055) / 1.055) ** 2.4


def tinted(tex, tint, glow):
    """the judging material: the grey tile x tint / 188 (as the game draws it); glow parts emit"""
    key = '%s|%s|%d' % (tex, tint, glow)
    if key in bpy.data.materials: return bpy.data.materials[key]
    m = bpy.data.materials.new(key); m.use_nodes = True; nt = m.node_tree; bsdf = nt.nodes['Principled BSDF']
    bsdf.inputs['Roughness'].default_value = 1.0
    if 'Specular IOR Level' in bsdf.inputs: bsdf.inputs['Specular IOR Level'].default_value = 0.0
    tn = nt.nodes.new('ShaderNodeTexImage'); tn.image = bpy.data.images.load(os.path.join(TEX, tex + '.png'), check_existing=True); tn.interpolation = 'Closest'
    k = (255 / 188) ** 2.2; c = [srgb2lin(int(tint[i:i + 2], 16)) * k for i in (1, 3, 5)]
    mul = nt.nodes.new('ShaderNodeVectorMath'); mul.operation = 'MULTIPLY'; mul.inputs[1].default_value = c
    nt.links.new(tn.outputs['Color'], mul.inputs[0])
    if glow:
        em = nt.nodes.new('ShaderNodeEmission'); nt.links.new(mul.outputs[0], em.inputs['Color']); em.inputs['Strength'].default_value = 1.0
        nt.links.new(em.outputs[0], nt.nodes['Material Output'].inputs['Surface'])
    else: nt.links.new(mul.outputs[0], bsdf.inputs['Base Color'])
    return m


def place(M, tints=None, at=(0, 0, 0), rot=0):
    """the model's parts as objects (oa_kit.place); with tints, judging materials instead of the grey tiles"""
    objs = OA.place(M, at, 0)
    import mathutils
    for o in objs:
        o.matrix_world = mathutils.Matrix.Translation(Vector(at)) @ mathutils.Matrix.Rotation(math.radians(rot), 4, 'Z')
        if tints: o.data.materials[0] = tinted(M.parts[o.name.split('.')[0]][0], tints[o.name.split('.')[0]], o.name.startswith('glow'))
    return objs


def export(name):
    S = SPECS[name]; M, side, tints = build(name); fresh(); place(M)
    dst = os.path.join(ROOT, 'assets', S['folder'], name); os.makedirs(dst, exist_ok=True)
    bpy.ops.export_scene.gltf(filepath=os.path.join(dst, name + '.glb'), export_format='GLB', export_yup=True, export_apply=False)
    lo, hi = M.bounds(); tris = M.tris()
    fresh(); place(M, tints); cam = setup_render((192, 192)); c = (lo + hi) / 2; r = (hi - lo).length / 2
    aim(cam, c, -35 if not name.startswith('gun_') else 70, 30, r * 4, ortho=r * 2.1); render(os.path.join(dst, 'sheet.png'))
    size = [round(hi.x - lo.x, 2), round(hi.z - lo.z, 2), round(hi.y - lo.y, 2)]
    d = dict(name=name, kind=S['kind'], path='res://assets/%s/%s/%s.glb' % (S['folder'], name, name), describe=S['describe'], tags=S['tags'],
             size=size, triangles=tris, parts={p: t for p, t in tints.items() if p in M.parts}, solid=side.pop('solid', size if S['kind'] != 'prop' or not name.startswith('gun_') else None),
             score=0, made_for=S['made_for'])
    if 'hand' in S:
        h = Vector(S['hand']); k = Vector((GUN_THICK, 1, GUN_THICK))
        d.update(hand=[0, 0, 0], hand2=eng((Vector(S['hand2']) - h) * k) if S['hand2'] else None, muzzle=eng((Vector(S['muzzle']) - h) * k), solid=None)
    d.update(side)
    if d.get('solid') is None: d.pop('solid', None)
    json.dump(d, open(os.path.join(dst, name + '.json'), 'w'), indent=1)
    print('SB_BUILT', name, tris, 'tris', size, flush=True)


def cells(out, names, px=320):
    """one judging render per model, three-quarter from above (guns from the side, muzzle right), engine light"""
    os.makedirs(out, exist_ok=True)
    for n in names:
        M, side, tints = build(n); fresh(); place(M, tints)
        cam = setup_render((px, px * 3 // 4), bg=(.22, .22, .22)) if n.startswith('gun_') else setup_render((px, px))
        lo, hi = M.bounds(); c = (lo + hi) / 2; r = (hi - lo).length / 2
        if n.startswith('gun_'): aim(cam, c, 90, 12, r * 4, ortho=max(hi.y - lo.y, (hi.z - lo.z) * 1.6) * 1.2)   # each gun fitted to its cell (sizes in the sidecars)
        else: aim(cam, c, -32, 30, r * 4, ortho=r * 2.05)
        render(os.path.join(out, n + '.png'))


OUTPOST = [   # where the set B pieces stand on set A's test island (oa_kit.test_island, ground top at z = 8), as in the level reference:
    # pad and market huts on the front lobe, the tower and stepped huts grouped behind, the hangar beyond the bridge with the path into its doorway
    ('b_hut_market', (10.2, 4.0, 8), 0), ('b_hut_market', (24.3, 10.5, 8), 90), ('b_pad_octagon', (18.2, 9.8, 8), 0), ('v_shuttle_small', (18.2, 9.8, 8.36), -100),
    ('b_dome_tower', (18.5, 29, 8), 0), ('b_hut_stepped', (11.5, 22, 8), 0), ('b_hut_stepped', (23.6, 26.3, 8), -8), ('b_hut_stepped', (5.3, 24.5, 8), 6),
    ('b_hangar_walkin', (15, 46.3, 8), 0)]


def test(out, px):
    """set A's assembled island with the set B pieces on it, from the level reference's camera"""
    fresh(); cam = setup_render((px, px if os.environ.get('SB_TOP') else px * 2 // 3)); B = {}
    def put(n, at, rot=0):
        if n not in B: B[n] = OA.build(n)[0]
        OA.place(B[n], at, rot)
    OA.test_island(put)
    cache = {}
    for n, at, rot in OUTPOST:
        if n not in cache: cache[n] = build(n)
        place(cache[n][0], cache[n][2], at, rot)
    OA.aim(cam, (14, 25, -1), 52, 31, 66, lens=35)
    if os.environ.get('SB_TOP'): OA.aim(cam, (14, 27, 0), 0, 89, 90, ortho=64)   # straight down: nothing may hang over an edge
    render(out)


def glbview(glb, sidecar, out, px=360):
    """any finished model in colour: each node's material copied and multiplied by its sidecar tint / 188 (glow_* emit),
    engine light, three-quarter front view (the creature before/after renders)"""
    fresh(); cam = setup_render((px, px), bg=(.22, .22, .22)); parts = json.load(open(sidecar))['parts']
    bpy.ops.import_scene.gltf(filepath=glb)
    ms = [o for o in bpy.context.scene.objects if o.type == 'MESH']
    for o in ms:
        n = o.name.split('.')[0]; tint = parts.get(n, '#bcbcbc'); k = (255 / 188) ** 2.2; c = [srgb2lin(int(tint[i:i + 2], 16)) * k for i in (1, 3, 5)]
        for i, m in enumerate(o.data.materials):
            m = m.copy(); o.data.materials[i] = m; nt = m.node_tree
            img = next(x for x in nt.nodes if x.type == 'TEX_IMAGE').image; nt.nodes.clear()   # the import may be unlit: rebuild the tree
            tn = nt.nodes.new('ShaderNodeTexImage'); tn.image = img; tn.interpolation = 'Closest'
            outn = nt.nodes.new('ShaderNodeOutputMaterial'); bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled'); bsdf.inputs['Roughness'].default_value = 1.0
            if 'Specular IOR Level' in bsdf.inputs: bsdf.inputs['Specular IOR Level'].default_value = 0.0
            mul = nt.nodes.new('ShaderNodeVectorMath'); mul.operation = 'MULTIPLY'; mul.inputs[1].default_value = c; nt.links.new(tn.outputs['Color'], mul.inputs[0])
            if n.startswith('glow'):
                em = nt.nodes.new('ShaderNodeEmission'); nt.links.new(mul.outputs[0], em.inputs['Color']); nt.links.new(em.outputs[0], outn.inputs['Surface'])
            else: nt.links.new(mul.outputs[0], bsdf.inputs['Base Color']); nt.links.new(bsdf.outputs[0], outn.inputs['Surface'])
    bpy.context.view_layer.update()
    pts = [o.matrix_world @ v.co for o in ms for v in o.data.vertices]
    lo = Vector([min(q[i] for q in pts) for i in range(3)]); hi = Vector([max(q[i] for q in pts) for i in range(3)]); c = (lo + hi) / 2; r = (hi - lo).length / 2
    aim(cam, c, -18, 16, r * 4, ortho=r * 2.1); render(out)


if __name__ == '__main__':
    a = sys.argv[sys.argv.index('--') + 1:]
    if a[0] == 'build':
        for n in a[1:] or list(SPECS): export(n)
    elif a[0] == 'cells': cells(a[1], a[2:] or list(SPECS))
    elif a[0] == 'test': test(a[1], int(a[2]) if len(a) > 2 else 960)
    elif a[0] == 'glbview': glbview(a[1], a[2], a[3])

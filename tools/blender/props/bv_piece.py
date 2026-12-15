# Buildings and a ground vehicle: two generic sets matching library/refs/buildings_ref.png and vehicles_ref.png
# (ASSET_ORDER.md table 1, rows 6 and 7). Built like pf_piece.py (its helpers copied, not imported: it runs on import):
# one model per run through the shared RProp path (glb + sidecar + grey texture).
# Buildings (kind 'level_piece', assets/level/b_*) face -Y; the vehicle (kind 'prop', assets/props/car_buggy) faces
# +Y like every car of _city_common.py, its wheels separate parts wheel_FL/FR/RL/RR with the pivot on the axle (the
# vehicles base, engine/game/vehicle.cpp, spins nodes named wheel_* and steers wheel_F*).
#   blender -b --factory-startup --python bv_piece.py -- <b_tower|b_castle_wall|b_keep|b_hangar|b_temple|b_factory|car_buggy>
# Paint: every face takes a tone by the way it faces (tops light, fronts mid, sides dark), as the reference is shaded;
# big walls are cut into tiles of a few metres, each showing the whole texture, so blocks and bricks keep one size.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
NAME = sys.argv[sys.argv.index('--') + 1]
CAR_ = NAME.startswith('car_')
P = RProp(NAME, 'prop' if CAR_ else 'level_piece', tex=(128, 128), budget=(150, 300) if CAR_ else (60, 450))
TONE = dict(T=.45, F=-.12, S=-.7)   # tops, fronts, sides (pf_piece.py: the painter keeps 60% of an area's mean shift)


def toned(name, mat, tint, island, **kw):
    """a part whose island holds columns T | F | S (top, front, side tones); returns rect(face)."""
    P.part(name, mat, tint, island=island, **kw); R = {}
    for i, f in enumerate('TFS'):
        r = (i / 3, 0, (i + 1) / 3, 1); R[f] = r
        tone = [['r', 0, 0, 1, 1, TONE[f], 0]]; k = dict(kw); k['ops'] = tone + k.get('ops', []) if mat == 'sheet' else k.get('ops', []) + tone   # a sheet draws ops in order: the tone goes under the marks
        P.area(name, r, mat, **k)
    return lambda f: R[f]


def tiles(p, rect, a, b, c, n_u, n_v):
    """quad a (bottom-left) - b (bottom-right) - c (top-right) cut into n_u x n_v tiles, each the whole rect"""
    a, b, c = Vector(a), Vector(b), Vector(c); du = (b - a) / n_u; dv = (c - b) / n_v
    for i in range(n_u):
        for j in range(n_v):
            o = a + du * i + dv * j; quad(p, [o, o + du, o + du + dv, o + dv], rect)


def tbox(p, R, lo, hi, tile=2.5, skip='d'):
    """a box with toned faces (top T, front/back F, left/right S), each face cut into tiles of about `tile` metres.
    skip letters: f r b l (walls), t (top), d (bottom, skipped by default)"""
    x0, y0, z0 = lo; x1, y1, z1 = hi; dx, dy, dz = x1 - x0, y1 - y0, z1 - z0
    n = lambda L: max(1, round(L / tile))
    walls = dict(f=((x0, y0), (x1, y0), 'F', dx), r=((x1, y0), (x1, y1), 'S', dy), b=((x1, y1), (x0, y1), 'F', dx), l=((x0, y1), (x0, y0), 'S', dy))
    for k, (a, b, f, w) in walls.items():
        if k not in skip: tiles(p, R(f), (a[0], a[1], z0), (b[0], b[1], z0), (b[0], b[1], z1), n(w), n(dz))
    if 't' not in skip: tiles(p, R('T'), (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), n(dx), n(dy))


def spread(a, b, w, gap):
    """teeth w wide spread from a to b with about `gap` between, the end teeth flush with a and b"""
    k = max(1, int((b - a + gap) // (w + gap))); s = (b - a - k * w) / max(k - 1, 1)
    return [(a + i * (w + s), a + i * (w + s) + w) for i in range(k)] if k > 1 else [((a + b - w) / 2, (a + b + w) / 2)]


def merlons(p, R, x0, x1, y0, y1, z, h, w, gap, d, sides='frbl'):
    """battlements along the outer edge of a rectangle: square teeth w wide, d deep, h tall from z"""
    if 'f' in sides:
        for u0, u1 in spread(x0, x1, w, gap): tbox(p, R, (u0, y0, z), (u1, y0 + d, z + h), tile=9)
    if 'b' in sides:
        for u0, u1 in spread(x0, x1, w, gap): tbox(p, R, (u0, y1 - d, z), (u1, y1, z + h), tile=9)
    if 'l' in sides:
        for u0, u1 in spread(y0 + d + gap, y1 - d - gap, w, gap): tbox(p, R, (x0, u0, z), (x0 + d, u1, z + h), tile=9)
    if 'r' in sides:
        for u0, u1 in spread(y0 + d + gap, y1 - d - gap, w, gap): tbox(p, R, (x1 - d, u0, z), (x1, u1, z + h), tile=9)


def slit(p, R, a0, a1, z0, z1, at, side='f', d=.06):
    """a dark opening standing d proud of a wall: side 'f' = the front wall at y = at, 'r' = the right wall at x = at"""
    if side == 'f': tbox(p, R, (a0, at - d, z0), (a1, at, z1), tile=9)
    else: tbox(p, R, (at, a0, z0), (at + d, a1, z1), tile=9)


def front_poly(p, rect, pts, y):
    """a flat polygon facing -Y at depth y from (x, z) points"""
    flat(p, [(x, y, z) for x, z in pts], rect)


def arch_pts(w, z0, z1, za, n=4):
    """a door outline: straight sides from z0 to z1, a round arch up to za"""
    return [(-w, z0), (w, z0)] + [(w * math.cos(math.pi * k / n), z1 + (za - z1) * math.sin(math.pi * k / n)) for k in range(n + 1)]


def settle():
    """centre the footprint and stand it on z = 0"""
    ps = [p for p in P.K.parts.values() if p.verts]; vs = [v for p in ps for v in p.verts]
    d = Vector(((min(v.x for v in vs) + max(v.x for v in vs)) / 2, (min(v.y for v in vs) + max(v.y for v in vs)) / 2, min(v.z for v in vs)))
    for p in ps: p.verts = [v - d for v in p.verts]; p.pivot = p.pivot - d; p._key = {}


STONE = '#756f6a'   # measured: 0.85 x the first try's #8a8680
SOLID, TILE = True, None
if NAME == 'b_tower':   # tall square stone tower: a corbel band under square battlements, narrow slit windows
    S = toned('stone', 'blocks', STONE, (48, 24), rows=4, cols=3, mortar=.35); s = P.K.parts['stone']
    D = toned('slits', 'plain', '#1c1a1c', (8, 8)); d = P.K.parts['slits']
    W, H = 1.8, 6.2
    tbox(s, S, (-W, -W, 0), (W, W, H - .45), skip='dt', tile=1.5)
    tbox(s, S, (-W - .14, -W - .14, H - .45), (W + .14, W + .14, H), tile=1.6)
    merlons(s, S, -W - .14, W + .14, -W - .14, W + .14, H, .6, .55, .4, .4)
    for x, z in ((.3, 1.8), (.3, 4.0)): slit(d, D, x - .12, x + .12, z, z + .85, -W)
    for y, z in ((-.2, 3.2), (.5, 5.0)): slit(d, D, y - .12, y + .12, z, z + .8, W, 'r')
    what, tags = 'tall square stone tower, a corbel band under square battlements, narrow slit windows', ['tower', 'castle', 'stone', 'fort', 'medieval', 'lookout']
elif NAME == 'b_castle_wall':   # straight castle wall section, 6 m, tiles end to end: big stone blocks, four square merlons
    S = toned('stone', 'blocks', STONE, (48, 24), rows=4, cols=3, mortar=.35); s = P.K.parts['stone']
    L, T, H = 3.0, .5, 3.2
    tbox(s, S, (-L, -T, 0), (L, T, H), tile=1.5)
    for u0, u1 in spread(-L, L, .9, .8): tbox(s, S, (u0, -T, H), (u1, T, H + .8), tile=9)
    TILE = 6.0
    what, tags = 'straight castle wall section of big grey stone blocks with four square battlements along the top, six metres long, tiles end to end', ['castle wall', 'wall', 'castle', 'battlements', 'fort', 'stone', 'medieval']
elif NAME == 'b_keep':   # square castle keep: battlements, four corner turrets with pyramid caps, an arched door, slit windows
    S = toned('stone', 'blocks', STONE, (48, 24), rows=4, cols=3, mortar=.35); s = P.K.parts['stone']
    D = toned('slits', 'plain', '#1c1a1c', (8, 8)); d = P.K.parts['slits']
    DR = toned('door', 'planks', '#4a3020', (12, 12), dir='v', n=3, nails=False); dr = P.K.parts['door']
    W, H, a = 2.7, 4.8, .7
    tbox(s, S, (-W, -W, 0), (W, W, H), tile=1.6)
    c = W - a + .2   # turret centres: they stand .2 m out of each corner
    merlons(s, S, -c + a, c - a, -W, W, H, .55, .45, .35, .35, sides='fb')
    merlons(s, S, -W, W, -c + a - .35, c - a + .35, H, .55, .45, .35, .35, sides='lr')
    for sx in (-1, 1):
        for sy in (-1, 1):
            cx, cy = sx * c, sy * c; zt = H + .7
            tbox(s, S, (cx - a, cy - a, 0), (cx + a, cy + a, zt), tile=2.8)
            e = a + .1; q = [(cx - e, cy - e, zt), (cx + e, cy - e, zt), (cx + e, cy + e, zt), (cx - e, cy + e, zt)]; top = (cx, cy, zt + .55)
            for i, f in enumerate('TFFS'): tri(s, [q[i], q[(i + 1) % 4], top], S(f))   # front cap face lit, right mid
    front_poly(s, S('F'), arch_pts(.88, 0, 2.0, 2.65), -W - .03)    # light stone surround
    front_poly(dr, DR('F'), arch_pts(.62, 0, 1.85, 2.38), -W - .06)  # plank door
    for x in (-1.1, 1.1):
        for z in (2.5, 3.9): slit(d, D, x - .12, x + .12, z, z + .75, -W)
    for y in (-.9, .9):
        for z in (2.5, 3.9): slit(d, D, y - .12, y + .12, z, z + .75, W, 'r')
    what, tags = 'square stone castle keep, battlements round the top, four corner turrets with pyramid caps, an arched plank door, slit windows', ['keep', 'castle', 'tower', 'fort', 'stone', 'medieval', 'stronghold']
elif NAME == 'b_hangar':   # metal hangar: a ribbed half-round roof on low walls, a flat ribbed front with two cross-braced doors
    ribs_h = [['l', 0, (i + .5) / 10, 1, (i + .5) / 10, -.35, 1.2] for i in range(10)]
    ribs_v = [['l', (i + .5) / 8, 0, (i + .5) / 8, 1, -.3, 1.2] for i in range(8)]
    RF = toned('roof', 'sheet', '#6a6866', (48, 24), grad=.1, noise=.08, ops=ribs_h); r = P.K.parts['roof']
    WL = toned('walls', 'sheet', '#6a6866', (32, 24), grad=.15, noise=.08, ops=ribs_v); w = P.K.parts['walls']
    DO = toned('doors', 'sheet', '#5e5c5a', (24, 24), grad=.1, noise=.06, ops=ribs_v[::2] + [['o', 0, 0, 1, 1, .18, 2.2], ['l', .05, .05, .95, .95, -.4, 1.6], ['l', .05, .95, .95, .05, -.4, 1.6]]); dd = P.K.parts['doors']
    R0, L, n, zw, ha = 4.0, 4.0, 12, .7, 3.3
    prof = [(R0 * math.cos(math.pi * k / n), zw + ha * math.sin(math.pi * k / n)) for k in range(n + 1)]
    for (x0, z0), (x1, z1) in zip(prof, prof[1:]):   # roof bands rear to front in two strips
        f = 'T' if abs(x0 - x1) / math.hypot(x0 - x1, z0 - z1) > .55 else 'S'
        for y0, y1 in ((-L, 0), (0, L)): quad(r, [(x1, y0, z1), (x0, y0, z0), (x0, y1, z0), (x1, y1, z1)], RF(f))
    for sx in (-1, 1): tiles(w, WL('S'), (sx * R0, -sx * L, 0), (sx * R0, sx * L, 0), (sx * R0, sx * L, zw), 2, 1)
    end = [(R0, 0)] + prof + [(-R0, 0)]
    for y in (-L, L): proj(w, [(x, y, z) for x, z in (end if y < 0 else end[::-1])], WL('F'), (-R0, 0, R0, zw + ha))
    for x0, x1 in ((-2.9, -.04), (.04, 2.9)): tbox(dd, DO, (x0, -L - .1, 0), (x1, -L, 3.0), tile=9)
    what, tags = 'metal aircraft hangar, a ribbed half-round roof on low walls, a flat ribbed front with two big cross-braced doors', ['hangar', 'airfield', 'aircraft', 'shed', 'warehouse', 'military', 'metal']
elif NAME == 'b_temple':   # small stone temple: three steps, four front columns, a beam and a triangular pediment, a slate roof
    S = toned('stone', 'blocks', '#7f7366', (48, 24), rows=3, cols=2, mortar=.7, jit=.08); s = P.K.parts['stone']
    C = toned('columns', 'plain', '#a09480', (24, 12)); c = P.K.parts['columns']
    D = toned('door', 'plain', '#2a2420', (8, 8)); d = P.K.parts['door']
    RF = toned('roof', 'shingles', '#6a6a70', (32, 24), rows=4, cols=5); r = P.K.parts['roof']
    for w, dp, z0, z1 in ((3.6, 3.7, 0, .3), (3.35, 3.45, .3, .6), (3.1, 3.2, .6, .9)): tbox(s, S, (-w, -dp, z0), (w, dp - .3, z1), tile=2.2)
    tbox(s, S, (-2.5, -1.2, .9), (2.5, 2.6, 3.9), skip='dt', tile=1.6)   # the cella
    slit(d, D, -.6, .6, .9, 2.7, -1.2)
    for x in (-2.55, -.85, .85, 2.55):
        tbox(c, C, (x - .38, -3.03, .9), (x + .38, -2.27, 1.12), tile=9)
        tube(c, [((x, -2.65, 1.12), .3), ((x, -2.65, 3.66), .27)], n=6, rect=C('F'))
        tbox(c, C, (x - .4, -3.05, 3.66), (x + .4, -2.25, 3.9), tile=9)
    tbox(s, S, (-2.95, -3.1, 3.9), (2.95, 2.75, 4.45), tile=2.2)   # the beam over the columns
    a, b, z1, z2, e = -3.2, 2.85, 4.45, 5.6, 3.15
    tri(s, [(-2.95, -3.1, z1), (2.95, -3.1, z1), (0, -3.1, z2 - .1)], S('F'))   # pediments
    tri(s, [(2.95, 2.75, z1), (-2.95, 2.75, z1), (0, 2.75, z2 - .1)], S('F'))
    tiles(r, RF('T'), (e, a, z1 - .1), (e, b, z1 - .1), (0, b, z2), 4, 2)
    tiles(r, RF('S'), (-e, b, z1 - .1), (-e, a, z1 - .1), (0, a, z2), 4, 2)
    what, tags = 'small stone temple on three steps, four front columns under a beam and a triangular pediment, a grey slate roof, a dark door', ['temple', 'shrine', 'columns', 'ruins', 'stone', 'ancient']
elif NAME == 'b_factory':   # brick factory: a long flat-roofed hall under a concrete cap, framed multi-pane windows, a round brick chimney
    B = toned('brick', 'blocks', '#6c4635', (48, 24), rows=7, cols=4, mortar=.45, jit=.1, bevel=.08); b = P.K.parts['brick']
    CP = toned('cap', 'plain', '#5c5c5a', (24, 12)); cp = P.K.parts['cap']
    G = toned('windows', 'sheet', '#a8b2c4', (16, 16), grad=.1, noise=.04, ops=[['g', .1, .1, .9, .9, 3, 2, -.72, .78, .74, 0]]); g = P.K.parts['windows']
    W, Dp, H = 5.0, 2.5, 3.6
    tbox(b, B, (-W, -Dp, 0), (W, Dp, H), skip='dt', tile=1.5)
    tbox(cp, CP, (-W - .15, -Dp - .15, H), (W + .15, Dp + .15, H + .3), tile=3)
    for x in (-3.6, -1.2, 1.2, 3.6): slit(g, G, x - .78, x + .78, .8, 2.9, -Dp)
    for y in (-1.1, 1.1): slit(g, G, y - .6, y + .6, .8, 2.9, W, 'r')
    tube(b, [((3.4, 1.1, H + .3), .78), ((3.4, 1.1, H + 4.9), .66)], n=8, rect=B('F'))
    tube(cp, [((3.4, 1.1, H + 4.9), .74), ((3.4, 1.1, H + 5.3), .74)], n=8, rect=CP('S'), cap1=CP('T'))
    what, tags = 'brick factory: a long flat-roofed hall under a concrete cap, framed multi-pane windows, a tall round brick chimney', ['factory', 'industrial', 'mill', 'brick', 'chimney', 'works', 'warehouse']
elif NAME == 'car_buggy':   # open dune buggy: low tub, light roll cage of tubes, two seats, engine out the back, big chunky wheels
    B = toned('body', 'sheet', '#3c7020', (60, 30), grad=.15, noise=.08); body = P.K.parts['body']
    FR = toned('frame', 'metal', '#b8b8bc', (24, 8), streak=.2); f = P.K.parts['frame']
    EN = toned('engine', 'metal', '#5a5c62', (24, 12), bands=3); e = P.K.parts['engine']
    SE = toned('seat', 'plain', '#1c1c20', (12, 8)); st_ = P.K.parts['seat']
    st = [(-1.25, .42, .72, .84, .58, .52), (-.7, .36, .7, .8, .64, .58), (.5, .36, .66, .74, .64, .57), (1.15, .38, .6, .66, .52, .44), (1.5, .36, .6, .64, .4, .34)]
    rings = [[Vector((x, y, z)) for x, z in ((-w + .04, z0), (w - .04, z0), (w, zs), (wt, zt), (-wt, zt), (-w, zs))] for y, z0, zs, zt, w, wt in st]
    for A, Bq in zip(rings, rings[1:]):
        for i in range(6): quad(body, [A[i], A[(i + 1) % 6], Bq[(i + 1) % 6], Bq[i]], B('SSSTFF'[i]))   # the camera sees the left side
    flat(body, rings[0], B('S')); flat(body, rings[-1], B('F'))
    wheels4(P, .86, (-.95, 1.05), .5, t=.4, n=8, inner=False, spokes=5, tint='#3a3a3e')
    hl = P.part('glow_head', lens_sheet(1), '#fff3c0', island=(12, 6))
    for x0, x1 in ((-.3, -.12), (.12, .3)): quad(hl, [(x1, 1.515, .44), (x0, 1.515, .44), (x0, 1.515, .58), (x1, 1.515, .58)])   # facing +Y
    bar = lambda a_, b_, k='S': beam(f, a_, b_, .09, rect=FR(k), caps=(False, False))
    for sg in (-1, 1):   # roll cage: a rear hoop, top rails, front legs to the cowl, rear braces
        bar((sg * .58, -.55, .8), (sg * .5, -.5, 1.8)); bar((sg * .5, -.5, 1.8), (sg * .48, .1, 1.75), 'T'); bar((sg * .48, .1, 1.75), (sg * .6, .7, .72))
        bar((sg * .5, -.5, 1.8), (sg * .38, -1.2, .86))
    bar((-.5, -.5, 1.8), (.5, -.5, 1.8), 'T'); bar((-.48, .1, 1.75), (.48, .1, 1.75), 'T'); bar((-.44, 1.6, .42), (.44, 1.6, .42), 'F')
    for sx in (-.27, .27): tbox(st_, SE, (sx - .21, -.62, .76), (sx + .21, -.46, 1.3), tile=9)
    tbox(e, EN, (-.4, -1.3, .84), (.4, -.75, 1.2), tile=9); tbox(e, EN, (-.28, -1.22, 1.2), (.28, -.84, 1.42), tile=9)
    SOLID = [1.9, 1.5, 3.0]
    what, tags = 'open dune buggy: a low tub body, a light roll cage of tubes, two seats, an engine out the back and big chunky off-road wheels', ['buggy', 'dune buggy', 'car', 'vehicle', 'offroad', 'racing', 'drive', 'desert']
else:
    raise SystemExit('unknown model ' + NAME)

if not TILE: settle()
P.finish(describe=what, tags=tags + ([] if CAR_ else ['building']), solid=SOLID, tile=TILE,
         made_for='any game: a drivable or parked off-road car (vehicles base: wheel_* parts spin, wheel_F* steer)' if CAR_ else 'any outdoor level: town, castle, airfield or works')

# Level kit: modular pieces on a shared 2 m grid in four skins (one mesh per piece, the skin is the paint; snow = the
# stone piece with a separate pale snow part on its top faces). Matches library/refs/level_kit_ref.png.
#   blender -b --factory-startup --python kit_piece.py -- <piece> <skin>
#   piece: floor wall corridor ramp platform | track (skin asphalt only); skin: stone metal wood snow
# Writes assets/level/kit_<piece>_<skin>/ through the shared RProp path (glb + sidecar + texture), like every level piece.
import sys, os, json; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
piece, skin_ = sys.argv[sys.argv.index('--') + 1:][:2]
NAME = 'kit_%s_%s' % (piece, skin_)
P = RProp(NAME, 'level_piece', tex=(64, 64), budget=(6, 200))
TINT = dict(stone='#585856', metal='#4a4b56', wood='#574637', snow='#585856', asphalt='#3c3c40')   # measured: tint x target / seen on the try-1 sheet
SNOW = '#d1d9ed'


def metal_ops(cols=2, rows=2):
    """riveted steel plates: dark seams between cols x rows plates, a row of bright rivet heads beside every seam and edge"""
    S = Sheet()
    S.outline(0, 0, 1, 1, -.45, 1)
    for i in range(1, cols): S.line(i / cols, 0, i / cols, 1, -.5, 1)
    for j in range(1, rows): S.line(0, j / rows, 1, j / rows, -.5, 1)
    n = 4 * cols   # rivets: a dark dot 2-3 px across with one light pixel up and left of its centre
    for j in range(rows + 1):
        v = min(max(j / rows, .06), .94) + (.06 if j and j < rows else 0)
        S.grid(0, v - .03, 1, v + .03, n, 1, -.75, .42, 1.0); S.grid(-.012, v, .988, v + .025, n, 1, .45, .14, .6)
    for i in range(cols + 1):
        u = min(max(i / cols, .06), .94) + (.06 if i and i < cols else 0)
        S.grid(u - .03, 0, u + .03, 1, 1, n, -.75, 1.0, .42); S.grid(u - .012, .012, u + .013, 1.012, 1, n, .45, .6, .14)
    return S.ops


def mat(face):
    """(material, kwargs) for one kind of face: 'wall' (upright), 'top' (walked on), 'edge' (thin sides and rims)"""
    s = 'stone' if skin_ == 'snow' else skin_
    if face == 'slope' and s != 'wood': face = 'top'   # wood planks run ACROSS the ramp, the rest paint it like a floor
    if s == 'stone':
        return 'blocks', dict(wall=dict(rows=5, cols=3, gain=1.5, mortar=.3, jit=.22), top=dict(rows=3, cols=3, bevel=.2, gain=1.5, mortar=.3, jit=.22), edge=dict(rows=1, cols=4, gain=1.5, mortar=.3, jit=.22))[face]
    if s == 'metal':
        return 'sheet', dict(grad=.2, noise=.14, gain=1.3, ops=dict(wall=metal_ops(), top=metal_ops(), edge=metal_ops(4, 1))[face])
    if s == 'wood':
        return 'planks', dict(wall=dict(n=6, dir='h', nails=False, gain=1.4), top=dict(n=5, dir='v', gain=1.4), slope=dict(n=6, dir='h', gain=1.4), edge=dict(n=2, dir='h', nails=False, gain=1.4))[face]
    return 'plain', dict(ops=Sheet().rect(0, 0, 1, .5, -.05).ops)


def body(areas, island=(64, 64)):
    """the piece's one stone/metal/wood part; areas: {face kind: rect of the island}"""
    first = next(iter(areas)); m, kw = mat(first)
    p = P.part('body', m, TINT[skin_], island=island, **kw)
    for k, r in areas.items():
        m, kw = mat(k); P.area('body', r, m, **kw)
    return p


def snow_part(island=(40, 40)):
    S = Sheet(grad=.15, noise=.3)
    for k in range(22):   # mottled drifts: many small soft patches a little lighter or darker (never a few dark spots: they read as eyes)
        u, v = ((k * 37) % 23) / 23, ((k * 53) % 19) / 19; S.ell(u - .06, v - .045, u + .06, v + .045, .09 if k % 3 else -.07)
    S.rect(0, 0, 1, .3, -.2)   # the sides and drips (island rows 0-.3 on every snow part) sit in a blue shadow
    return P.part('snow', S, SNOW, island=island)


def ring(x0, x1, y0, y1, z): return [(x0, y0, z), (x1, y0, z), (x1, y1, z), (x0, y1, z)]


def snow_slab(p, x0, x1, y0, y1, z0, z1, b=.05, rect=FULL, top=FULL):
    """a snow layer: straight sides, a rounded top edge (the top ring pulled in by b), flat top"""
    skin(p, [ring(x0, x1, y0, y1, z0), ring(x0, x1, y0, y1, z1 - b), ring(x0 + b, x1 - b, y0 + b, y1 - b, z1)], rect, cap1=top)


def drips(p, a, b, zt, plane, axis, n, seed=1, rect=FULL):
    """a hanging snow fringe on an upright plane (axis 'y': the plane y = plane, x from a to b; 'x': x = plane, y from a to
    b): a 7 cm band under the cap, then n downward points of uneven length"""
    rnd = random.Random(seed); P_ = lambda t, z: (t, plane, z) if axis == 'y' else (plane, t, z)
    zb = zt - .07; quad(p, [P_(a, zb), P_(b, zb), P_(b, zt), P_(a, zt)], sub(rect, 0, .6, 1, 1))
    for k in range(n):
        t0, t1 = a + (b - a) * k / n, a + (b - a) * (k + 1) / n
        p.face([P_(t0, zb), P_(t1, zb), P_((t0 + t1) / 2, zb - rnd.uniform(.08, .2))], [uvmap(rect, 0, .6), uvmap(rect, 1, .6), uvmap(rect, .5, 0)])


extra = {}
WALL, TOP, EDGE = (0, .3, .62, 1), (.62, .3, 1, 1), (0, 0, 1, .3)
if piece == 'floor':   # 2 x 2 m slab, 20 cm thick (snow: 10 cm of stone under 12 cm of snow)
    p = body({'top': (0, .25, 1, 1), 'edge': (0, 0, 1, .25)})
    zt = .1 if skin_ == 'snow' else .2
    box(p, (-1, -1, 0), (1, 1, zt), side=(0, 0, 1, .25), top=None if skin_ == 'snow' else (0, .25, 1, 1), each=True)
    if skin_ == 'snow': snow_slab(snow_part(), -1, 1, -1, 1, zt, .22, top=(0, .3, 1, 1), rect=(0, 0, 1, .3))
    solid, tile, what = [2, .22 if skin_ == 'snow' else .2, 2], 2, 'floor tile, 2 x 2 m slab'
elif piece == 'wall':  # 2 m wide, 2.6 m tall, 30 cm thick; tiles end to end along X
    p = body({'wall': (0, .2, 1, 1), 'edge': (0, 0, 1, .2)})
    H = 2.6; F, E = (0, .2, 1, 1), (0, 0, 1, .2)
    quad(p, [(-1, -.15, 0), (1, -.15, 0), (1, -.15, H), (-1, -.15, H)], F); quad(p, [(1, .15, 0), (-1, .15, 0), (-1, .15, H), (1, .15, H)], F)
    for x in (-1, 1): quad(p, [(x, -.15, 0), (x, .15, 0), (x, .15, H), (x, -.15, H)], E)
    if skin_ == 'snow':
        s = snow_part(); snow_slab(s, -1, 1, -.19, .19, H, H + .18, b=.06, rect=(0, .3, 1, .6), top=(0, .6, 1, 1))
        for sy in (-1, 1): drips(s, -1, 1, H + .02, sy * .19, 'y', 7, seed=3 + sy, rect=(0, 0, 1, .3))
    else: quad(p, [(-1, -.15, H), (1, -.15, H), (1, .15, H), (-1, .15, H)], E)
    solid, tile, what = [2, H, .3], 2, 'straight wall section, 2 m wide and 2.6 m tall, tiles end to end'
elif piece == 'corridor':   # 2 m long square tube open front and back: floor, two walls, ceiling; 1.9 m wide, 2.35 m high inside
    W, Wi, H, Hi, F, L = 1.2, .95, 2.6, 2.35, .2, 1.0
    WR, FR, RR = (0, .3, .55, 1), (.55, .3, 1, 1), (0, 0, 1, .3)
    p = body({'wall': WR, 'top': FR, 'edge': RR})
    for sx in (-1, 1):   # outer and inner side walls
        proj(p, [(sx * W, -L, 0), (sx * W, L, 0), (sx * W, L, H), (sx * W, -L, H)], WR, (-L, 0, L, H), (1, 2))
        proj(p, [(sx * Wi, -L, F), (sx * Wi, L, F), (sx * Wi, L, Hi), (sx * Wi, -L, Hi)], WR, (-L, 0, L, H), (1, 2))
    quad(p, [(-Wi, -L, F), (Wi, -L, F), (Wi, L, F), (-Wi, L, F)], FR)   # floor inside
    quad(p, [(-Wi, -L, Hi), (Wi, -L, Hi), (Wi, L, Hi), (-Wi, L, Hi)], FR)   # ceiling inside
    if skin_ != 'snow': quad(p, [(-W, -L, H), (W, -L, H), (W, L, H), (-W, L, H)], FR)   # roof
    for y in (-L, L):   # the frame round each opening
        for f in ([(-W, 0), (W, 0), (Wi, F), (-Wi, F)], [(W, 0), (W, H), (Wi, Hi), (Wi, F)], [(W, H), (-W, H), (-Wi, Hi), (Wi, Hi)], [(-W, H), (-W, 0), (-Wi, F), (-Wi, Hi)]):
            proj(p, [(x, y, z) for x, z in f], RR, (-W, 0, W, H))
    if skin_ == 'snow':
        s = snow_part(); snow_slab(s, -W - .04, W + .04, -L, L, H, H + .18, b=.06, rect=(0, .3, 1, .6), top=(0, .6, 1, 1))
        for sx in (-1, 1): drips(s, -L, L, H + .02, sx * (W + .04), 'x', 6, seed=5 + sx, rect=(0, 0, 1, .3))
        for sy in (-1, 1): drips(s, -W, W, H + .02, sy * (L + .03), 'y', 7, seed=9 + sy, rect=(0, 0, 1, .3))
    # one box cannot hold a tube: the engine gets no solid; these boxes (engine axes: x, up, z = -Blender y) are the walls,
    # floor and roof for whoever adds per-piece boxes
    extra['solid_boxes'] = [dict(at=[sx * (W + Wi) / 2, H / 2, 0], size=[W - Wi, H, 2 * L]) for sx in (-1, 1)] + \
                           [dict(at=[0, F / 2, 0], size=[2 * W, F, 2 * L]), dict(at=[0, (H + Hi) / 2, 0], size=[2 * W, H - Hi, 2 * L])]
    solid, tile, what = None, None, 'corridor section, 2 m long square tube with floor, two walls and a ceiling, open at both ends, 1.9 m wide and 2.35 m high inside'
elif piece == 'ramp':   # 2 x 2 m wedge rising 1 m towards the back (+Y); walk up from the front
    SL, SD = (0, .35, 1, 1), (0, 0, 1, .35)
    p = body({'slope': SL, 'wall': SD})
    if skin_ != 'snow': quad(p, [(-1, -1, 0), (1, -1, 0), (1, 1, 1), (-1, 1, 1)], SL)
    for x in (-1, 1): proj(p, [(x, -1, 0), (x, 1, 0), (x, 1, 1)], SD, (-1, 0, 1, 1), (1, 2))
    quad(p, [(1, 1, 0), (-1, 1, 0), (-1, 1, 1), (1, 1, 1)], SD)
    if skin_ == 'snow':
        s = snow_part(); T, E = (0, .3, 1, 1), (0, 0, 1, .3); t = .14
        quad(s, [(-1, -1, t), (1, -1, t), (1, 1, 1 + t), (-1, 1, 1 + t)], T)
        quad(s, [(-1, -1, 0), (1, -1, 0), (1, -1, t), (-1, -1, t)], E); quad(s, [(1, 1, 1), (-1, 1, 1), (-1, 1, 1 + t), (1, 1, 1 + t)], E)
        for x in (-1, 1): quad(s, [(x, -1, 0), (x, 1, 1), (x, 1, 1 + t), (x, -1, t)], E)
    # a box would block the slope: no solid until the engine has a slope collider
    extra['slope'] = dict(rise=1.0, run=2.0, width=2.0, up_towards='engine -z (Blender +y)', top=1.14 if skin_ == 'snow' else 1.0)
    solid, tile, what = None, 2, 'wedge ramp, 2 x 2 m, rising 1 m towards the back'
elif piece == 'platform':   # 2 x 2 m raised block 60 cm high (wood: a raised plank frame round the top)
    p = body({'top': (0, .35, 1, 1), 'wall': (0, 0, 1, .35)}); T, Sd = (0, .35, 1, 1), (0, 0, 1, .35)
    if skin_ == 'wood':
        H, Hf, I = .6, .68, .85
        box(p, (-1, -1, 0), (1, 1, Hf), side=Sd, each=True)
        for f in ([(-1, -1), (1, -1), (I, -I), (-I, -I)], [(1, -1), (1, 1), (I, I), (I, -I)], [(1, 1), (-1, 1), (-I, I), (I, I)], [(-1, 1), (-1, -1), (-I, -I), (-I, I)]):
            proj(p, [(x, y, Hf) for x, y in f], Sd, (-1, -1, 1, 1), (0, 1))   # frame top
            a, b = f[3], f[2]; quad(p, [(a[0], a[1], H), (b[0], b[1], H), (b[0], b[1], Hf), (a[0], a[1], Hf)], sub(Sd, 0, 0, 1, .3))   # frame inner side
        quad(p, [(-I, -I, H), (I, -I, H), (I, I, H), (-I, I, H)], T)
        top = Hf
    else:
        H = .45 if skin_ == 'snow' else .6
        box(p, (-1, -1, 0), (1, 1, H), side=Sd, top=None if skin_ == 'snow' else T, each=True); top = H
        if skin_ == 'snow': snow_slab(snow_part(), -1, 1, -1, 1, H, .62, b=.06, rect=(0, 0, 1, .3), top=(0, .3, 1, 1)); top = .62
    solid, tile, what = [2, top, 2], 2, 'raised square platform, 2 x 2 m' + (' with a raised plank frame round the top' if skin_ == 'wood' else '')
elif piece == 'track':   # 4 m wide, 8 m long road slab with red and white kerb blocks along both edges; tiles along Y
    assert skin_ == 'asphalt', 'the track has one skin: asphalt'
    K0, Z, L = 1.2, .08, 3.0   # 4 m wide, 6 m long; kerbs 80 cm wide in 50 cm blocks
    p = P.part('body', 'plain', TINT['asphalt'], island=(64, 40))
    P.area('body', (0, .2, 1, 1), 'sheet', noise=.35, ops=Sheet().grid(0, 0, 1, 1, 22, 26, .3, .22, .22).grid(.02, .02, 1.02, 1.02, 15, 19, -.3, .25, .25).ops)   # speckled asphalt
    P.area('body', (0, 0, 1, .2), 'plain')
    quad(p, [(-K0, -L, Z), (K0, -L, Z), (K0, L, Z), (-K0, L, Z)], (0, .2, 1, 1))
    for sx in (-1, 1): quad(p, [(sx * 2, -L, 0), (sx * 2, L, 0), (sx * 2, L, Z), (sx * 2, -L, Z)], (0, 0, 1, .2))
    for y in (-L, L): quad(p, [(-2, y, 0), (2, y, 0), (2, y, Z), (-2, y, Z)], (0, 0, 1, .2))
    KS = lambda: Sheet(grad=.2, noise=.1).outline(0, 0, 1, 1, -.2, 1)
    ka = P.part('kerb_a', KS(), '#c82626', island=(16, 16)); kb = P.part('kerb_b', KS(), '#eeeeee', island=(16, 16))
    for sx in (-1, 1):   # flush with the road top, side by side with it (never laid on it)
        for i in range(12):
            k = ka if (i + (sx > 0)) % 2 == 0 else kb; y0, y1 = -L + i * .5, -L + (i + 1) * .5; a, b = sorted((sx * K0, sx * 2))
            quad(k, [(a, y0, Z), (b, y0, Z), (b, y1, Z), (a, y1, Z)])
    solid, tile, what = None, 4, 'race track piece, 4 m wide and 6 m long speckled asphalt road with wide red and white kerb blocks along both edges, tiles along its length'
else:
    raise SystemExit('unknown piece ' + piece)

SK = dict(stone='grey stone blocks', metal='riveted steel plates', wood='wooden planks', snow='stone blocks under a thick snow layer', asphalt='dark asphalt')
P.finish(describe='%s, %s; modular level kit on a 2 m grid' % (what, SK[skin_]),
         tags=['kit', 'modular', 'level kit', piece, skin_, 'tiling'] + dict(floor=['floor', 'tile', 'ground'], wall=['wall'], corridor=['corridor', 'tunnel', 'hallway'],
              ramp=['ramp', 'slope'], platform=['platform', 'block', 'step'], track=['track', 'road', 'race', 'kerb', 'circuit'])[piece] +
              dict(stone=['stone', 'dungeon', 'castle'], metal=['metal', 'steel', 'sci-fi', 'industrial'], wood=['wood', 'wooden', 'planks'],
                   snow=['snow', 'winter', 'ice', 'stone'], asphalt=['asphalt', 'racing'])[skin_],
         solid=solid, made_for='any level: snap the pieces together on a 2 m grid', tile=tile if piece in ('floor', 'wall', 'platform', 'track') else None)
if extra:
    f = os.path.join(ROOT, 'assets', 'level', NAME, NAME + '.json'); d = json.load(open(f)); d.update(extra); json.dump(d, open(f, 'w'), indent=1)

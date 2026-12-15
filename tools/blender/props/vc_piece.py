# Ground vehicles (rebuilt tall and chunky) and containers: two generic sets matching library/refs/vehicles_ref.png and
# containers_ref.png (ASSET_ORDER.md table 1). The method of bv_piece.py copied (not imported: it runs on import):
# one model per run through the shared RProp path (glb + sidecar + grey texture), every face toned by the way it faces.
# Vehicles (kind 'prop', assets/props/v_*) face +Y, wheels separate parts wheel_FL/FR/RL/RR (bike wheel_F/R) with the
# pivot on the axle; containers (kind 'level_piece', assets/level/c_*) face -Y.
#   blender -b --factory-startup --python vc_piece.py -- <v_car|v_truck|v_van|v_motorbike|c_chest|c_barrel|c_sack|c_jar|c_vase|c_locker>
# Round containers are lathes whose faces each take the tone column of their facing (rounded look under flat light).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
NAME = sys.argv[sys.argv.index('--') + 1]
CAR_ = NAME.startswith('v_')
P = RProp(NAME, 'prop' if CAR_ else 'level_piece', tex=(128, 128) if CAR_ else (64, 64), budget=(150, 300) if CAR_ else (30, 100))
TONE = dict(T=.45, H=.12, F=-.12, S=-.7)   # tops, lit fronts (lathes), fronts, sides
import _rebuild_common as _RC
_run = _RC.subprocess.run


GRAIN = """import sys, numpy as np
from PIL import Image
t = sys.argv[1]; a = np.asarray(Image.open(t).convert('RGB')).astype(float)
rs = np.random.RandomState(7); H, W = a.shape[:2]
g = rs.choice([-.11, -.04, 0, .05, .09], size=(H, W))   # texel speckle in close tones (row grain made stripes on lathes)
Image.fromarray(np.clip(a * (1 + g)[..., None], 0, 255).astype(np.uint8)).save(t)"""


def _grain_run(args, **kw):
    '''containers: after the grey painter, speckle every texel in two or three close tones (wood grain, weave, mottling)'''
    r = _run(args, **kw)
    if not CAR_ and any(str(a).endswith('_rebuild_paint.py') for a in args):
        _run(['python', '-c', GRAIN, os.path.join(args[-1], 'texture.png')], check=True)   # Blender's python has no PIL
    return r


_RC.subprocess.run = _grain_run


def toned(name, mat, tint, island, cols='TFS', **kw):
    """a part whose island holds one column per tone letter; returns rect(letter)."""
    P.part(name, mat, tint, island=island, **kw); R = {}
    for i, f in enumerate(cols):
        r = (i / len(cols), 0, (i + 1) / len(cols), 1); R[f] = r
        tone = [['r', 0, 0, 1, 1, TONE[f], 0]]; k = dict(kw); k['ops'] = tone + k.get('ops', []) if mat == 'sheet' else k.get('ops', []) + tone
        P.area(name, r, mat, **k)
    return lambda f: R[f]


def tbox(p, R, lo, hi, skip='d', side='S', front='F'):
    """a box, one quad per face: top T, front/back `front`, left/right `side` (skip letters f r b l t d)"""
    x0, y0, z0 = lo; x1, y1, z1 = hi
    walls = dict(f=((x0, y0), (x1, y0), front), r=((x1, y0), (x1, y1), side), b=((x1, y1), (x0, y1), front), l=((x0, y1), (x0, y0), side))
    for k, (a, b, f) in walls.items():
        if k not in skip: quad(p, [(a[0], a[1], z0), (b[0], b[1], z0), (b[0], b[1], z1), (a[0], a[1], z1)], R(f))
    if 't' not in skip: quad(p, [(x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)], R('T'))


def sub_(r, u0, v0, u1, v1): return (r[0] + (r[2] - r[0]) * u0, r[1] + (r[3] - r[1]) * v0, r[0] + (r[2] - r[0]) * u1, r[1] + (r[3] - r[1]) * v1)


LDIR = Vector((.45, -1, 0)).normalized()   # containers: lit from the front-left, the camera sees the front and right


def shade_lathe(p, R, prof, n=8, mul=None, cap0=None, cap1=None, ldir=LDIR):
    """rings along Z from prof [(z, r)], bottom first; each quad maps its own slice of the tone column of its facing
    (T top, H facing the light, F half turned, S away), so stave lines and bands stay continuous round the body."""
    zs = [e[0] for e in prof]; vs = [(z - zs[0]) / (zs[-1] - zs[0]) for z in zs]
    rings = [hring((0, 0, z), r, r, n, .5, 1.0, mul(j) if callable(mul) else mul) for j, (z, r) in enumerate(prof)]
    for j in range(len(rings) - 1):
        A, B = rings[j], rings[j + 1]
        for i in range(n):
            f = [A[i], A[(i + 1) % n], B[(i + 1) % n], B[i]]
            nr = (f[1] - f[0]).cross(f[3] - f[0]).normalized()
            if nr.dot(f[0] - Vector((0, 0, f[0].z))) < 0: nr = -nr
            d = Vector((nr.x, nr.y, 0)).normalized().dot(ldir) if abs(nr.z) < .99 else 0
            k = 'T' if nr.z > .7 else 'H' if d > .55 else 'F' if d > -.1 else 'S'
            r = sub_(R(k), i / n, vs[j], (i + 1) / n, vs[j + 1])
            p.face(f, [uvmap(r, 0, 0), uvmap(r, 1, 0), uvmap(r, 1, 1), uvmap(r, 0, 1)])
    if cap0: flat(p, rings[0], cap0)
    if cap1: flat(p, rings[-1], cap1)
    return rings


def settle():
    """centre the footprint and stand it on z = 0"""
    ps = [p for p in P.K.parts.values() if p.verts]; vs = [v for p in ps for v in p.verts]
    d = Vector(((min(v.x for v in vs) + max(v.x for v in vs)) / 2, (min(v.y for v in vs) + max(v.y for v in vs)) / 2, min(v.z for v in vs)))
    for p in ps: p.verts = [v - d for v in p.verts]; p.pivot = p.pivot - d; p._key = {}


# ---- vehicles -------------------------------------------------------------------------------------------------
def body(p, R, st):
    """lower body from cross-sections rear (-Y) to nose (+Y): (y, z bottom, z shoulder, z top, half width, top half width).
    The camera sees the left side: left faces F, right faces S (bv_piece.py car_buggy)."""
    rings = [[Vector((x, y, z)) for x, z in ((-w + .03, z0), (w - .03, z0), (w, zs), (wt, zt), (-wt, zt), (-w, zs))] for y, z0, zs, zt, w, wt in st]
    for A, B in zip(rings, rings[1:]):
        for i in range(1, 6): quad(p, [A[i], A[(i + 1) % 6], B[(i + 1) % 6], B[i]], R('xSSTFF'[i]))
    flat(p, rings[0], R('S')); flat(p, rings[-1], R('F'))


def cab(p, R, w, pts, wb, wt, zb):
    """the cabin: side outline pts (y, z) rear-bottom, rear-top, front-top, front-bottom; half width wb at the bottom, wt at the roof"""
    hw = lambda z: wb if z <= zb + 1e-4 else wt
    L = [Vector((-hw(z), y, z)) for y, z in pts]; Rr = [Vector((hw(z), y, z)) for y, z in pts]
    flat(p, L, R('F')); flat(p, Rr, R('S'))
    quad(p, [Rr[0], L[0], L[1], Rr[1]], R('S'))   # rear
    quad(p, [L[1], Rr[1], Rr[2], L[2]], R('T'))   # roof
    quad(p, [L[3], Rr[3], Rr[2], L[2]], R('F'))   # windscreen
    gl = [L[3], Rr[3], Rr[2], L[2]]
    pane(w, gl, u0=.07, v0=.08, u1=.93, v1=.9, centre=(0, 0, zb))
    return L, Rr


def side_windows(w, L, Rr, spans, zb, v0=.14, v1=.88):
    """dark side windows on both cabin sides, spans = [(u0, u1)] rear to front"""
    for S in (L, Rr):
        q = [S[0], S[3], S[2], S[1]]
        for u0, u1 in spans: pane(w, q, u0=u0, v0=v0, u1=u1, v1=v1, centre=(0, (S[0].y + S[3].y) / 2, zb + .3))


def nose(P, y, hw, z0, z1, gw, bm, BM, yr, bz=(.2, .48)):
    """front and rear bumpers, square headlights with orange corner lamps and a dark grille between them, at the nose y"""
    tbox(bm, BM, (-hw - .02, y - .1, bz[0]), (hw + .02, y + .12, bz[1]), skip='d')
    tbox(bm, BM, (-hw - .02, yr - .12, bz[0]), (hw + .02, yr + .1, bz[1]), skip='d')
    g = P.part('grille', 'sheet', '#2a2828', island=(16, 6), ops=[['l', 0, (k + .5) / 3, 1, (k + .5) / 3, -.5, 1] for k in range(3)])
    quad(g, [(gw, y + .015, z0), (-gw, y + .015, z0), (-gw, y + .015, z1), (gw, y + .015, z1)])
    hl = P.part('glow_head', 'plain', '#f4ecd0', island=(8, 6)); ind = P.part('lamp_ind', 'plain', '#e88a20', island=(4, 4))
    for sg in (-1, 1):
        a, b = sg * (gw + .03), sg * (hw - .14); c, e = sg * (hw - .13), sg * (hw - .02)
        quad(hl, [(max(a, b), y + .02, z0), (min(a, b), y + .02, z0), (min(a, b), y + .02, z1), (max(a, b), y + .02, z1)])
        quad(ind, [(max(c, e), y + .02, z0), (min(c, e), y + .02, z0), (min(c, e), y + .02, z1), (max(c, e), y + .02, z1)])


def mirrors(bm, BM, hw, y, z):
    for sg in (-1, 1): tbox(bm, BM, (sg * hw - .09, y - .05, z), (sg * hw + .09, y + .05, z + .12), skip='d')


SOLID, TILE, made = True, None, None
if NAME in ('v_car', 'v_truck', 'v_van'):
    TINT = dict(v_car='#3c4384', v_truck='#a39796', v_van='#a88925')[NAME]   # measured: top 1.27 x tint, side .93 x
    B = toned('body', 'sheet', TINT, (60, 30), grad=.1, noise=.1); b = P.K.parts['body']
    BM = toned('bumper', 'plain', '#363232', (12, 6)); bm = P.K.parts['bumper']
    w = P.part('windows', 'sheet', '#2c2630', island=(16, 12), grad=.3, noise=.05)
    hw = .86
    if NAME == 'v_car':   # small boxy family car: tall cabin with four side windows, short bonnet and boot
        body(b, B, [(-1.78, .32, .78, .98, hw - .02, hw - .06), (-1.7, .28, .8, 1.0, hw, hw - .04), (1.6, .28, .8, .98, hw, hw - .04), (1.78, .32, .74, .92, hw - .02, hw - .07)])
        L, Rr = cab(b, B, w, [(-1.68, .99), (-1.5, 1.72), (.2, 1.72), (.95, .99)], hw - .06, hw - .16, .99)
        side_windows(w, L, Rr, [(.06, .48), (.53, .9)], .99)
        quad(w, [Rr[0] + Vector((-.12, -.012, .1)), L[0] + Vector((.12, -.012, .1)), L[1] + Vector((.12, -.012, -.08)), Rr[1] + Vector((-.12, -.012, -.08))])   # rear window
        nose(P, 1.78, hw, .55, .74, .36, bm, BM, -1.78)
        mirrors(bm, BM, hw, .85, 1.0)
        wheels4(P, .74, (-1.12, 1.12), .47, t=.36, n=8, inner=False, spokes=5, tint='#3a3a3e')
        SOLID = [1.8, 1.75, 3.8]
        what, tags = 'small boxy family car, tall cabin with four dark side windows, square headlights, big dark wheels with light hubs', ['car', 'family car', 'hatchback', 'vehicle', 'drive', 'traffic', 'city', 'parked car']
    elif NAME == 'v_truck':   # pickup: tall cab, long bonnet, open load bed with low walls at the back
        body(b, B, [(-2.15, .34, .82, 1.0, hw - .02, hw - .04), (-2.08, .3, .84, 1.02, hw, hw - .02), (1.9, .3, .84, 1.02, hw, hw - .04), (2.08, .34, .78, .95, hw - .02, hw - .07)])
        L, Rr = cab(b, B, w, [(-.55, 1.02), (-.5, 1.85), (.3, 1.85), (1.0, 1.02)], hw - .04, hw - .14, 1.02)
        side_windows(w, L, Rr, [(.1, .9)], 1.02)
        for x0, x1 in ((-hw, -hw + .09), (hw - .09, hw)): tbox(b, B, (x0, -2.08, 1.02), (x1, -.56, 1.48), skip='d')   # bed walls
        tbox(b, B, (-hw + .09, -2.08, 1.02), (hw - .09, -1.99, 1.48), skip='d')   # tailgate
        bi = P.part('bed', 'plain', '#2e2a2c', island=(12, 12))
        quad(bi, [(-hw + .09, -1.99, 1.03), (hw - .09, -1.99, 1.03), (hw - .09, -.56, 1.03), (-hw + .09, -.56, 1.03)])
        quad(bi, [(hw - .09, -.555, 1.03), (-hw + .09, -.555, 1.03), (-hw + .09, -.555, 1.45), (hw - .09, -.555, 1.45)])
        nose(P, 2.08, hw, .58, .78, .36, bm, BM, -2.15)
        mirrors(bm, BM, hw, .95, 1.05)
        wheels4(P, .74, (-1.35, 1.3), .49, t=.36, n=8, inner=False, spokes=5, tint='#3a3a3e')
        SOLID = [1.8, 1.9, 4.4]
        what, tags = 'white pickup truck: tall cab with dark windows, long bonnet, open load bed with low walls, big dark wheels', ['pickup', 'truck', 'pickup truck', 'vehicle', 'drive', 'farm', 'traffic', 'utility']
    else:   # tall boxy delivery van: one tall box, short sloped nose, windows only at the front doors
        body(b, B, [(-2.05, .32, .8, .98, hw + .02, hw), (-1.98, .28, .82, 1.0, hw + .04, hw + .02), (1.75, .28, .8, .98, hw + .04, hw), (1.95, .32, .76, .92, hw + .02, hw - .04)])
        L, Rr = cab(b, B, w, [(-2.0, .99), (-1.95, 2.25), (.85, 2.25), (1.5, .99)], hw + .0, hw - .06, .99)
        side_windows(w, L, Rr, [(.8, .93)], .99, v0=.38, v1=.82)
        nose(P, 1.95, hw + .02, .55, .74, .36, bm, BM, -2.05)
        mirrors(bm, BM, hw + .02, 1.2, 1.15)
        wheels4(P, .76, (-1.3, 1.22), .49, t=.36, n=8, inner=False, spokes=5, tint='#3a3a3e')
        SOLID = [1.85, 2.25, 4.1]
        what, tags = 'tall boxy yellow delivery van: one tall box body, short sloped nose, windows only at the front doors, big dark wheels', ['van', 'delivery van', 'vehicle', 'drive', 'courier', 'traffic', 'city', 'work van']
    made = 'any game: a drivable or parked car (vehicles base: wheel_* parts spin, wheel_F* steer)'
elif NAME == 'v_motorbike':   # red road bike: low tank, flat black seat, round headlight, two exhausts, big wheels
    RD = toned('body', 'sheet', '#982121', (32, 16), grad=.15, noise=.08); rd = P.K.parts['body']
    SE = toned('seat', 'plain', '#2a2628', (12, 8)); se = P.K.parts['seat']
    FR = toned('frame', 'metal', '#a8a8ac', (16, 8), streak=.2); fr = P.K.parts['frame']
    EN = toned('engine', 'metal', '#5a5c62', (16, 12), bands=3); en = P.K.parts['engine']
    EX = toned('exhaust', 'metal', '#b4b4b8', (16, 8), streak=.3); ex = P.K.parts['exhaust']
    rw, yf, yr = .37, .74, -.74
    wheel(P, 'wheel_F', 0, yf, rw, t=.16, n=8, inner=True, tint='#3a3a3e', spokes=5)
    wheel(P, 'wheel_R', 0, yr, rw, t=.2, n=8, owner='wheel_F', inner=True, tint='#3a3a3e')
    tube(rd, [((0, -.14, .86), .16, .1), ((0, .1, .93), .22, .17), ((0, .4, .93), .16, .13)], n=6, rect=RD('F'), cap0=RD('S'), cap1=RD('F'))   # low tank
    beam(rd, (0, -.56, .9), (0, -.9, .96), .22, .12, rect=RD('F'), w1=.15, d1=.08)   # tail cowl
    arc = lambda yc, a0, a1, r: [(0, yc + r * math.cos(math.radians(a)), rw + r * math.sin(math.radians(a))) for a in (a0, (a0 + a1) / 2, a1)]
    mg = arc(yf, 140, 35, rw + .06); beam(rd, mg[0], mg[1], .18, .03, rect=RD('T'), caps=(False, False)); beam(rd, mg[1], mg[2], .18, .03, rect=RD('T'), caps=(False, False))   # front mudguard
    beam(se, (0, -.1, .95), (0, -.62, .99), .28, .11, rect=SE('T'))
    tbox(en, EN, (-.16, -.22, .34), (.16, .26, .74), skip='d', side='F', front='S')   # engine block
    for sg in (-1, 1):
        beam(fr, (sg * .09, yf, rw), (sg * .08, .5, 1.02), .05, rect=FR('F'), caps=(False, False))   # fork legs
        beam(fr, (sg * .09, yr, rw), (sg * .09, -.12, .5), .05, .07, rect=FR('F'), caps=(False, False))   # swing arm
        tube(ex, [((sg * .19, .26, .4), .045), ((sg * .21, -.25, .33), .055), ((sg * .22, -.98, .42), .06)], n=4, rect=EX('F'), cap1=EX('S'))
    beam(fr, (0, .48, 1.0), (0, .18, .5), .06, rect=FR('F'))   # down tube
    beam(fr, (-.32, .44, 1.13), (.32, .44, 1.13), .045, rect=FR('T'))   # handlebar
    for sg in (-1, 1):
        beam(fr, (sg * .26, .44, 1.13), (sg * .3, .42, 1.26), .025, rect=FR('F'), caps=(False, False))
        quad(se, [(sg * .3 - .06, .43, 1.25), (sg * .3 + .06, .43, 1.25), (sg * .3 + .06, .43, 1.33), (sg * .3 - .06, .43, 1.33)], SE('F'))   # mirror heads
    hb = P.part('lamp_body', 'metal', '#3a3a3e', island=(8, 8))
    tube(hb, [((0, .5, 1.0), .11), ((0, .62, 1.0), .12)], n=6, rect=FULL, up=(0, 0, 1))
    hl = P.part('glow_head', 'plain', '#f4ecd0', island=(8, 8)); disc(hl, (0, .625, 1.0), .1, normal=(0, 1, 0), n=8)
    tl = P.part('lamp_tail', 'plain', '#c02020', island=(4, 4)); quad(tl, [(.06, -.915, .92), (-.06, -.915, .92), (-.06, -.915, 1.0), (.06, -.915, 1.0)])
    SOLID = [.8, 1.4, 2.25]
    what, tags = 'red road motorbike: low fuel tank, flat black seat, round headlight, chrome fork, two exhausts, big spoked wheels', ['motorbike', 'motorcycle', 'bike', 'road bike', 'vehicle', 'ride', 'racing', 'drive']
    made = 'any game: a ridable or parked motorbike (vehicles base: wheel_* parts spin, wheel_F steers)'
# ---- containers -----------------------------------------------------------------------------------------------
elif NAME == 'c_chest':   # wooden treasure chest: plank box, round lid, dark iron bands, a lock plate on the front
    WD = toned('wood', 'planks', '#774926', (24, 16), cols='TFS', n=4, dir='h', nails=False); wd = P.K.parts['wood']
    LD = toned('lid', 'planks', '#774926', (24, 16), cols='TFS', n=5, dir='v', nails=False); ld = P.K.parts['lid']
    MB = toned('bands', 'metal', '#3e3634', (16, 8), cols='TFS', ops=[['g', 0, 0, 1, 1, 4, 1, .7, .18, .3, 0]]); mb = P.K.parts['bands']
    W, D, H, rl = .45, .35, .48, .35
    tbox(wd, WD, (-W, -D, 0), (W, D, H), skip='dt')
    N = 5; ang = [math.pi * k / N for k in range(N + 1)]
    ring = lambda x, r: [Vector((x, -r * math.cos(a), H + rl * (r / D) * math.sin(a))) for a in ang]
    A, Bq = ring(-W, D), ring(W, D)
    for k in range(N): quad(ld, [A[k], Bq[k], Bq[k + 1], A[k + 1]], LD('F' if k == 0 else 'T' if k < N - 1 else 'S'))
    flat(ld, Bq, LD('S')); flat(ld, A[::-1], LD('S'))
    for x in (-.29, .29):   # two iron straps over the lid and down the front
        Ar, Br = ring(x - .055, D + .015), ring(x + .055, D + .015)
        for k in range(N): quad(mb, [Ar[k], Br[k], Br[k + 1], Ar[k + 1]], MB('F' if k == 0 else 'T'))
        quad(mb, [(x - .055, -D - .015, 0), (x + .055, -D - .015, 0), (x + .055, -D - .015, H), (x - .055, -D - .015, H)], MB('F'))
    tbox(mb, MB, (-W - .015, -D - .015, H - .07), (W + .015, D + .015, H), skip='dtb')   # rim band
    tbox(mb, MB, (W - .06, -D - .016, 0), (W + .015, D, .07), skip='dtb')   # foot band
    tbox(mb, MB, (-W - .015, -D - .016, 0), (W + .015, D, .07), skip='dtbr')
    LK = P.part('lock', 'sheet', '#4a4240', island=(8, 8), grad=.15, noise=.05, ops=[['e', .36, .5, .64, .74, -.85], ['r', .44, .22, .56, .56, -.85, 0], ['o', 0, 0, 1, 1, .4, 1]])
    quad(LK, [(-.07, -D - .03, H - .13), (.07, -D - .03, H - .13), (.07, -D - .03, H + .04), (-.07, -D - .03, H + .04)])
    for x0, x1 in ((-W - .02, -W + .07), (W - .07, W + .02)): tbox(mb, MB, (x0, -D - .02, H - .1), (x1, -D + .07, H + .02), skip='db')   # corner caps
    SOLID = [.92, .78, .72]
    what, tags = 'wooden treasure chest: plank box, rounded plank lid, two dark iron straps and a rim band, an iron lock plate', ['chest', 'treasure chest', 'treasure', 'loot', 'container', 'reward', 'dungeon', 'interact']
elif NAME == 'c_crate':   # wooden crate: plank faces inside a thick frame, an X brace on every side, corner nails
    fr = [['r', 0, 0, 1, 1, -.2, 0]] + [['l', k / 5, 0, k / 5, 1, -.5, 1] for k in range(1, 5)] + [['o', 0, 0, 1, 1, .55, 3.2], ['l', .1, .1, .9, .9, .5, 3], ['l', .1, .9, .9, .1, .5, 3]] + [['r', a, b, a + .06, b + .06, -.8, 0] for a in (.04, .9) for b in (.04, .9)]
    CR = toned('wood', 'sheet', '#674328', (48, 16), cols='TFS', grad=.05, noise=.1, ops=fr); cr = P.K.parts['wood']
    TPs = toned('top', 'sheet', '#674328', (16, 16), cols='T', grad=.05, noise=.1, ops=[['l', 0, k / 5, 1, k / 5, -.6, 1] for k in range(1, 5)] + [['o', 0, 0, 1, 1, .5, 3]] + [['r', a, b, a + .06, b + .06, -.8, 0] for a in (.04, .9) for b in (.04, .9)])
    S_ = .42; tbox(cr, CR, (-S_, -S_, 0), (S_, S_, 2 * S_), skip='dt'); tbox(P.K.parts['top'], TPs, (-S_, -S_, 0), (S_, S_, 2 * S_), skip='dfrbl')
    FB = toned('frame', 'sheet', '#7b5330', (24, 8), cols='TFS', grad=0, noise=.08, ops=[['r', a, .25, a + .06, .75, -.8, 0] for a in (.03, .91)]); fb = P.K.parts['frame']
    e, t, o = S_ + .025, .1, S_   # edge boards standing proud of the front (y = -e) and right (x = e) faces
    for z0, z1 in ((0, t), (2 * o - t, 2 * o)):
        quad(fb, [(-o, -e, z0), (o, -e, z0), (o, -e, z1), (-o, -e, z1)], FB('F')); quad(fb, [(e, -o, z0), (e, o, z0), (e, o, z1), (e, -o, z1)], FB('S'))
    for u0, u1 in ((-o, -o + t), (o - t, o)):
        quad(fb, [(u0, -e, t), (u1, -e, t), (u1, -e, 2 * o - t), (u0, -e, 2 * o - t)], FB('F')); quad(fb, [(e, u0, t), (e, u1, t), (e, u1, 2 * o - t), (e, u0, 2 * o - t)], FB('S'))
    SOLID = True
    what, tags = 'square wooden crate: plank sides in a thick light frame with an X brace on every face and nails at the corners', ['crate', 'box', 'wooden crate', 'container', 'cargo', 'storage', 'dock', 'warehouse']
elif NAME == 'c_barrel':   # wooden barrel: bulging staves, two dark iron hoops, a plank lid
    staves = [['l', (k + .5) / 8, 0, (k + .5) / 8, 1, -.4, 1] for k in range(8)]
    BR = toned('wood', 'sheet', '#6b4026', (96, 20), cols='THFS', grad=.06, noise=.1, ops=staves); br = P.K.parts['wood']
    HP = toned('hoops', 'sheet', '#3a3433', (32, 6), cols='THFS', grad=0, noise=.06, ops=[['g', 0, .2, 1, .8, 7, 1, .75, .22, .5, 0]]); hp = P.K.parts['hoops']
    for prof, prt, R_ in (([(0, .3), (.16, .34)], br, BR), ([(.16, .352), (.25, .372)], hp, HP), ([(.25, .36), (.5, .385), (.75, .36)], br, BR),
                          ([(.75, .372), (.84, .352)], hp, HP), ([(.84, .34), (1.0, .3)], br, BR)): shade_lathe(prt, R_, prof, n=7)
    TP = P.part('lid', 'planks', '#6c4220', island=(16, 16), n=5, dir='v', nails=False)
    flat(TP, hring((0, 0, 1.0), .3, .3, 7, .5, 1.0, None))
    SOLID = [.74, 1.0, .74]
    what, tags = 'wooden barrel: bulging staves, two dark iron hoops, a round plank lid', ['barrel', 'cask', 'keg', 'container', 'wood', 'storage', 'tavern', 'dock']
elif NAME == 'c_sack':   # tied cloth sack: fat lumpy body, pinched neck with a rope tie, ragged open top
    rnd = random.Random(3); m = lambda j: [1 + rnd.uniform(-.35, .35) if j == 4 else 1 + rnd.uniform(-.1, .1) for _ in range(7)]
    SK = toned('sack', 'fabric', '#94795a', (80, 22), cols='THFS'); sk = P.K.parts['sack']
    rings = shade_lathe(sk, SK, [(0, .38), (.22, .43), (.46, .3), (.56, .12), (.74, .24)], n=7, mul=m, cap0=SK('S'))
    RP = P.part('rope', 'rope', '#8a5a28', island=(16, 8), ops=[['l', k / 6, 0, (k + 1) / 6, 1, -.4, 1] for k in range(6)])
    tube(RP, [((0, 0, .53), .155), ((0, 0, .61), .145)], n=6, rect=FULL)
    tbox(RP, lambda f: FULL, (-.02, -.2, .5), (.1, -.13, .62), skip='db')   # the knot
    for dx in (0, .08): tube(RP, [((dx, -.18, .52), .04), ((dx + .03, -.34, .3 + dx), .035)], n=3, rect=FULL)   # hanging tails
    SOLID = [.86, .76, .86]
    what, tags = 'tied cloth sack of grain: fat lumpy body, pinched neck tied with a rope, ragged open top', ['sack', 'bag', 'grain sack', 'container', 'cloth', 'farm', 'storage', 'loot']
elif NAME == 'c_jar':   # round clay jar: fat body, short wide neck, open dark mouth
    JR = toned('clay', 'sheet', '#743e25', (80, 20), cols='THFS', grad=.05, noise=.12, ops=[['r', 0, .66, 1, .71, .45, 0], ['r', 0, .9, 1, 1, -.15, 0]])
    j = P.K.parts['clay']
    shade_lathe(j, JR, [(0, .22), (.14, .38), (.34, .45), (.54, .36), (.63, .21), (.68, .28), (.75, .25)], n=7, cap0=JR('S'))
    MO = P.part('mouth', 'plain', '#3a2014', island=(8, 8)); flat(MO, hring((0, 0, .74), .2, .2, 7, .5, 1.0, None))
    SOLID = [.82, .74, .82]
    what, tags = 'round clay jar: fat orange-brown body with two pale bands, a short wide neck, an open mouth', ['jar', 'clay jar', 'pot', 'pottery', 'container', 'urn', 'storage', 'ancient']
elif NAME == 'c_vase':   # tall slim vase: narrow foot, swelling body with a blue painted band, thin neck, flared lip
    VS = toned('vase', 'sheet', '#867562', (64, 24), cols='THFS', grad=.05, noise=.12); v = P.K.parts['vase']
    zig = [['r', 0, 0, 1, 1, .3, 0], ['r', 0, 0, 1, .14, -.5, 0], ['r', 0, .86, 1, 1, -.5, 0]] + [['p', [[k / 7, .3], [(k + .5) / 7, .72], [(k + 1) / 7, .3]], -.5] for k in range(7)]
    P.part('band', 'sheet', '#7c82a8', island=(56, 12), grad=0, noise=.04, ops=zig); bd = P.K.parts['band']; BD = lambda k: FULL   # one picture round the band: the zigzag must read
    shade_lathe(v, VS, [(0, .14), (.24, .22), (.4, .25)], n=7, cap0=VS('S'))
    shade_lathe(bd, BD, [(.4, .25), (.55, .235)], n=7)
    shade_lathe(v, VS, [(.55, .235), (.8, .075), (.92, .08), (1.0, .17)], n=7)
    MO = P.part('mouth', 'plain', '#2e261e', island=(6, 6)); flat(MO, hring((0, 0, .98), .13, .13, 7, .5, 1.0, None))
    SOLID = [.5, 1.0, .5]
    what, tags = 'tall slim ceramic vase: cream body, a blue painted zigzag band, a thin neck and flared lip', ['vase', 'pottery', 'urn', 'container', 'decor', 'ancient', 'temple', 'breakable']
elif NAME == 'c_locker':   # one tall narrow metal locker: vented door with a handle on the front, a plinth
    MT = toned('metal', 'metal', '#726961', (24, 24), cols='TFS', streak=.08); mt = P.K.parts['metal']
    W, D, H = .27, .27, 1.88
    tbox(mt, MT, (-W, -D, .06), (W, D, H), skip='d')
    tbox(mt, MT, (-W + .02, -D + .02, 0), (W - .02, D - .02, .06), skip='dt')
    vents = [['r', .24, a, .62, a + .018, -.8, 0] for a in (.875, .84, .805, .175, .14, .105)]
    DR = P.part('door', 'sheet', '#776d64', island=(24, 48), grad=.12, noise=.1, ops=[['o', 0, 0, 1, 1, -.5, 1.2], ['r', .12, .44, .2, .56, .3, 0], ['r', .1, .43, .14, .57, -.6, 0], ['r', .86, .2, .92, .3, -.4, 0], ['r', .86, .7, .92, .8, -.4, 0]] + vents)
    quad(DR, [(-W + .03, -D - .012, .1), (W - .03, -D - .012, .1), (W - .03, -D - .012, H - .04), (-W + .03, -D - .012, H - .04)])
    HD = toned('handle', 'metal', '#8a8682', (8, 8), cols='TFS'); hd = P.K.parts['handle']
    tbox(hd, HD, (-W + .07, -D - .05, .9), (-W + .11, -D - .012, 1.12), skip='db')   # door handle
    for z in (.3, 1.55): tbox(hd, HD, (W - .04, -D - .035, z), (W + .015, -D - .012, z + .17), skip='db')   # hinges
    SOLID = [.54, 1.88, .54]
    what, tags = 'tall narrow grey metal locker: one door with vent slots top and bottom and a handle, on a low plinth', ['locker', 'metal locker', 'cabinet', 'container', 'school', 'gym', 'storage', 'military']
else:
    raise SystemExit('unknown model ' + NAME)

settle()
P.finish(describe=what, tags=tags + ([] if CAR_ else ['container']), solid=SOLID, tile=TILE,
         made_for=made or 'any level: storage, loot or set dressing (dungeon, town, dock, school)')

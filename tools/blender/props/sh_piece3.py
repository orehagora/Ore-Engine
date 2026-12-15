# Hazards TRY 3 (new technique; sh_piece.py is try 1-2 and is not changed): hz_firepot, hz_saw, hz_mine, hz_pendulum.
# The shared grey painter runs, then sh_piece.py's grain step, then THIS script's painter (system python + PIL)
# overwrites the painted parts' islands with FULL-COLOUR pixels; those parts get the NEUTRAL tint #bcbcbc (the engine
# draws tex x tint x 2, so #bcbcbc shows the texture as painted). Two kinds of painted part:
#   toned  : the face maker of sh_piece.py (one square column per tone T/F/S); each column painted in colour x a tone
#   picture: flat outlines mapped by their own x/z into the island (saw blade, flame, pendulum blade, hub)
#   blender -b --factory-startup --python sh_piece3.py -- <hz_firepot|hz_saw|hz_mine|hz_pendulum>
#   python sh_piece3.py paint <build folder>        (run by the hook below)
import sys, os, math, json

# shared geometry (the builder makes it, the painter draws its picture)
SAW = dict(ro=.9, ri=.76, zc=.3, zb=.06, N=16)
PEND = dict(hw=.66, zc=1.12, dep=.56, sag=.16)
FLAME = dict(z0=.6, top=1.56, hw=.3)
TF = dict(T=1.12, F=.96, S=.74)   # colour x tone per column of a toned part


# ---------------------------------------------------------------- painter (system python, numpy + PIL)
def paint(out):
    import numpy as np
    from PIL import Image
    png = os.path.join(out, 'texture.png'); img = np.asarray(Image.open(png).convert('RGB')).astype(float).copy()
    spec = json.load(open(os.path.join(out, 'paint3.json'))); R = np.random.default_rng(29)

    def pick(h, w, block=2):
        a = np.kron(R.random(((h + block - 1) // block, (w + block - 1) // block)), np.ones((block, block)))[:h, :w]
        return np.where(R.random((h, w)) < .3, R.random((h, w)), a)

    def speck(h, w, base, off=(-.14, -.05, .04, .12)):
        """fine 2 px clumps and single pixels in four close tones round base"""
        return np.array(base, float) * (1 + np.array(off)[(pick(h, w) * len(off)).astype(int)])[..., None]

    def flecks(a, share, col):
        m = R.random(a.shape[:2]) < share; a[m] = np.array(col, float); return a

    def xz(h, w, x0, x1, z0, z1):
        """world x, z of every texel centre of a picture island (row 0 = top)"""
        X = x0 + (np.arange(w) + .5) / w * (x1 - x0); Z = z1 - (np.arange(h) + .5) / h * (z1 - z0)
        return np.meshgrid(X, Z)

    def stone(h, w): return flecks(speck(h, w, (98, 86, 82)), .03, (126, 114, 108))
    def mine_body(h, w): return flecks(speck(h, w, (80, 70, 64)), .03, (104, 92, 84))
    def red(h, w): return flecks(speck(h, w, (156, 30, 26), (-.25, -.1, .05, .16)), .04, (90, 18, 16))
    def dark(h, w): return speck(h, w, (48, 42, 40))
    def inside(h, w): return speck(h, w, (36, 28, 26))
    def prong(h, w): return speck(h, w, (116, 60, 52))
    def rim(h, w): return speck(h, w, (104, 98, 94), (-.18, -.06, .05, .14))

    def embers(h, w):
        a = speck(h, w, (112, 24, 12), (-.35, -.1, .1, .3)); a = flecks(a, .12, (214, 92, 24)); return flecks(a, .06, (250, 180, 50))

    def flame(h, w):
        """blocky heat field in 3-4 px steps: yellow core low in the middle, orange, red-orange at the tongue tips"""
        b = 3; hh, ww = (h + b - 1) // b, (w + b - 1) // b
        t = 1 - (np.arange(hh) + .5) / hh; u = (np.arange(ww) + .5) / ww
        U, T = np.meshgrid(u, t)
        heat = .92 - 1.05 * T - 1.25 * np.abs(U - .5) + .22 * (R.random((hh, ww)) - .5)
        pal = np.array([(196, 34, 14), (236, 88, 18), (250, 146, 28), (255, 206, 52), (255, 236, 120)], float)
        idx = np.digitize(heat, [.12, .36, .6, .82])
        return np.kron(pal[idx], np.ones((b, b, 1)))[:h, :w]

    def sawblade(h, w):
        S = SAW; X, Z = xz(h, w, -S['ro'], S['ro'], S['zb'], S['zc'] + S['ro']); r = np.hypot(X, Z - S['zc'])
        a = speck(h, w, (76, 66, 64))                                      # dark steel disc
        rust = np.kron(R.random(((h + 2) // 3, (w + 5) // 6)) < .22, np.ones((3, 6)))[:h, :w].astype(bool) & (r < .58) & (r > .26)
        a[rust] = speck(h, w, (114, 56, 40))[rust]                          # rust-red smears (short sideways runs)
        g = r > .62; a[g] = speck(h, w, (116, 110, 106), (-.1, -.03, .03, .08))[g]   # lighter ground edge and teeth
        a *= (1 + .12 * (Z - S['zc']) / S['ro'] - .08 * X / S['ro'])[..., None]   # painted light from the top left
        a[(r > .6) & (r <= .62)] = (50, 44, 44)                           # a dark groove inside the edge
        return a

    def hub(h, w):
        X, Z = xz(h, w, -.24, .24, SAW['zc'] - .24, SAW['zc'] + .24); r = np.hypot(X, Z - SAW['zc'])
        a = speck(h, w, (140, 134, 128)); a[r < .14] = speck(h, w, (50, 46, 46))[r < .14]; a[r < .06] = (112, 106, 100); return a

    def pblade(h, w):
        P = PEND; X, Z = xz(h, w, -P['hw'], P['hw'], P['zc'] - P['dep'], P['zc']); k = np.clip(1 - (X / P['hw']) ** 2, 0, 1)
        d = Z - (P['zc'] - P['dep'] * np.sqrt(k))                          # height above the lower edge
        a = speck(h, w, (74, 70, 70))
        rb = d < .2; a[rb] = flecks(speck(h, w, (150, 30, 26), (-.3, -.12, .05, .18)), .15, (74, 40, 38))[rb]
        e = d < .085; a[e] = speck(h, w, (192, 188, 186), (-.12, -.04, .04, .08))[e]   # light ground edge
        tick = e & (np.arange(w)[None] % 3 == 0); a[tick] = a[tick] * .78
        return a

    F = dict(stone=stone, mine_body=mine_body, red=red, dark=dark, inside=inside, prong=prong, rim=rim, embers=embers,
             flame=flame, sawblade=sawblade, hub=hub, pblade=pblade)
    for e in json.load(open(os.path.join(out, 'islands.json')))['islands']:
        if e.get('shares') or e['part'] not in spec: continue
        kind, cols = spec[e['part']]; x, y, w, h = e['rect']
        if not cols: img[y:y + h, x:x + w] = F[kind](h, w); continue
        for i, c in enumerate(cols):
            xs, xe = x + round(i * w / len(cols)), x + round((i + 1) * w / len(cols))
            img[y:y + h, xs:xe] = F[kind](h, xe - xs) * TF[c]
    Image.fromarray(np.clip(img, 0, 255).astype(np.uint8)).save(png); print('PAINTED3', out)


if __name__ == '__main__' and len(sys.argv) > 1 and sys.argv[1] == 'paint':
    paint(sys.argv[2]); raise SystemExit

# ---------------------------------------------------------------- builder (Blender)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
import _rebuild_common as _RC
NAME = sys.argv[sys.argv.index('--') + 1]
P = RProp(NAME, 'level_piece', tex=(64, 64), budget=(20, 400))
TONE = dict(T=.45, F=-.12, S=-.7)
NEUTRAL = '#bcbcbc'
SPEC = {}   # part -> [painter kind, tone columns or None for a picture]
_run = _RC.subprocess.run
GRAIN = """import sys, numpy as np
from PIL import Image
t = sys.argv[1]; a = np.asarray(Image.open(t).convert('RGB')).astype(float)
rs = np.random.RandomState(7); H, W = a.shape[:2]
g = rs.choice([-.11, -.04, 0, .05, .09], size=(H, W))
Image.fromarray(np.clip(a * (1 + g)[..., None], 0, 255).astype(np.uint8)).save(t)"""


def _hooked(args, **kw):   # after the grey painter: grain on everything, then the full-colour painter on SPEC parts
    r = _run(args, **kw)
    if any(str(a).endswith('_rebuild_paint.py') for a in args):
        _run(['python', '-c', GRAIN, os.path.join(args[-1], 'texture.png')], check=True)
        json.dump(SPEC, open(os.path.join(args[-1], 'paint3.json'), 'w'))
        _run(['python', os.path.abspath(__file__), 'paint', args[-1]], check=True)
    return r


_RC.subprocess.run = _hooked
LDIR = Vector((.45, -1, 0)).normalized()


def toned(name, mat, tint, px, m, cols='TFS', kind=None, **kw):
    """sh_piece.py's toned part (square px column per tone letter, m metres per column); kind = full-colour painter"""
    if kind: tint = NEUTRAL; SPEC[name] = [kind, cols]
    P.part(name, mat, tint, island=(px * len(cols), px), **kw); R = {}
    for i, f in enumerate(cols):
        r = (i / len(cols), 0, (i + 1) / len(cols), 1); R[f] = r
        tone = [['r', 0, 0, 1, 1, TONE[f], 0]]; k = dict(kw); k['ops'] = tone + k.get('ops', []) if mat == 'sheet' else k.get('ops', []) + tone
        P.area(name, r, mat, **k)
    p = P.K.parts[name]

    def face(pts, c, tone=None):
        Q = [Vector(q) for q in pts]; n = Vector()
        for a, b in zip(Q, Q[1:] + Q[:1]): n += a.cross(b)
        if n.length < 1e-10: return
        n.normalize()
        if c is not None and n.dot(sum(Q, Vector()) / len(Q) - Vector(c)) < 0: Q = Q[::-1]; n = -n
        k = tone or ('T' if n.z > .7 else 'S' if n.z < -.5 else 'F' if n.dot(LDIR) > .55 else 'S')
        if k not in R: k = cols[0]
        ax = Vector((0, 0, 1)).cross(n); ax = Vector((1, 0, 0)) if ax.length < 1e-4 else ax.normalized(); ay = n.cross(ax)
        us = [q.dot(ax) for q in Q]; vs = [q.dot(ay) for q in Q]; du = (max(us) - min(us)) or 1e-6; dv = (max(vs) - min(vs)) or 1e-6
        r = R[k]; su, sv = min(1, du / m), min(1, dv / m)
        p.face(Q, [uvmap(r, (u - min(us)) / du * su, (v - min(vs)) / dv * sv) for u, v in zip(us, vs)])
    return face


def picture(name, kind, island, x0, x1, z0, z1):
    """a part whose faces lie in XZ planes, mapped by their own x/z into the island (the painter draws that picture)"""
    SPEC[name] = [kind, None]; p = P.part(name, 'plain', NEUTRAL, island=island, edge=0)

    def face(pts, front=True):
        Q = [Vector(q) for q in pts]
        if not front: Q = Q[::-1]
        p.face(Q, [uvmap(FULL, (q.x - x0) / (x1 - x0), (q.z - z0) / (z1 - z0)) for q in Q])
    return face


def prism(F, A, B, cap=True, bottom=False):
    c = (sum(A, Vector()) + sum(B, Vector())) / (len(A) + len(B))
    for i in range(len(A)): F([A[i], A[(i + 1) % len(A)], B[(i + 1) % len(B)], B[i]], c)
    if cap: F(B, c)
    if bottom: F(A, c)


def box(F, lo, hi, bottom=False):
    x0, y0, z0 = lo; x1, y1, z1 = hi
    r = lambda z: [Vector(q) for q in ((x0, y0, z), (x1, y0, z), (x1, y1, z), (x0, y1, z))]
    prism(F, r(z0), r(z1), bottom=bottom)


def lathe(F, prof, n=8, c=(0, 0), cap=True):
    rings = [[Vector((c[0], c[1], z))] if r == 0 else hring((c[0], c[1], z), r, r, n) for z, r in prof]
    mid = Vector((c[0], c[1], (prof[0][0] + prof[-1][0]) / 2))
    for A, B in zip(rings, rings[1:]):
        for i in range(n):
            q = [A[i % len(A)], A[(i + 1) % len(A)], B[(i + 1) % len(B)], B[i % len(B)]]
            q = [v for j, v in enumerate(q) if j == 0 or (v - q[j - 1]).length > 1e-6]
            if len(q) > 2 and (q[0] - q[-1]).length > 1e-6 or len(q) > 3: F(q, mid)
    if cap and len(rings[-1]) > 1: F(rings[-1], mid)


def beam4(F, a, b, w, caps=False):
    a, b = Vector(a), Vector(b); t = (b - a).normalized(); s = t.cross(Vector((0, 0, 1)) if abs(t.z) < .9 else Vector((1, 0, 0))).normalized() * w / 2; u = t.cross(s).normalized() * w / 2
    ring = lambda c: [c + s + u, c - s + u, c - s - u, c + s - u]
    prism(F, ring(a), ring(b), cap=caps, bottom=caps)


def settle():
    ps = [p for p in P.K.parts.values() if p.verts]; vs = [v for p in ps for v in p.verts]
    d = Vector(((min(v.x for v in vs) + max(v.x for v in vs)) / 2, (min(v.y for v in vs) + max(v.y for v in vs)) / 2, min(v.z for v in vs)))
    for p in ps: p.verts = [v - d for v in p.verts]; p.pivot = p.pivot - d; p._key = {}


def foot(F, x, w, h, y=0):
    prism(F, [Vector(q) for q in ((x - w, y - w, 0), (x + w, y - w, 0), (x + w, y + w, 0), (x - w, y + w, 0))],
          [Vector(q) for q in ((x - w * .8, y - w * .8, h), (x + w * .8, y - w * .8, h), (x + w * .8, y + w * .8, h), (x - w * .8, y + w * .8, h))])


WOOD = dict(grad=.05, noise=.12, ops=[['l', .3, 0, .3, 1, -.3, 1], ['l', .7, 0, .7, 1, -.25, 1]])
made = 'any level: a trap or hazard (dungeon, platform, arena, factory)'

if NAME == 'hz_saw':   # a big hooked-tooth blade standing in the slot of a thin dark plate; centre a little above the plate
    S = SAW; ro, ri, zc, zb, N = S['ro'], S['ri'], S['zc'], S['zb'], S['N']
    BL = picture('blade', 'sawblade', (64, 40), -ro, ro, zb, zc + ro)
    RM = toned('blade_rim', 'sheet', NEUTRAL, 8, .3, kind='rim')
    HB = picture('hub', 'hub', (16, 16), -.24, .24, zc - .24, zc + .24)
    BS = toned('base', 'sheet', '#3e3836', 16, 1.7, grad=.05, noise=.16, ops=[['r', .03, .4, .06, .6, .5, 0], ['r', .94, .4, .97, .6, .5, 0]])
    SL = toned('slot', 'plain', '#141010', 8, 1.5, cols='T')
    out, s = [], 2 * math.pi / N
    for k in range(N):   # hooked teeth: a long ramp up to the tip, then a sheer drop to the gullet
        a = k * s
        for da, r in ((0, ri), (.1, ri + .04), (.62, ro), (.66, ri)): out.append(Vector((r * math.cos(a + da * s), 0, zc + r * math.sin(a + da * s))))
    i0 = next(i for i in range(len(out)) if out[i].z < zb and out[(i + 1) % len(out)].z >= zb)   # walk from the right cut
    ring = out[i0 + 1:] + out[:i0 + 1]; vis = []
    for v in ring:
        if v.z >= zb: vis.append(v)
        else: break
    e = math.sqrt(ri * ri - (zb - zc) ** 2); vis = [Vector((e, 0, zb))] + vis + [Vector((-e, 0, zb))]; C = Vector((0, 0, zb))
    for y, front in ((-.035, True), (.035, False)):   # a fan round the slot centre (the toothed outline is concave)
        for k in range(len(vis) - 1):
            BL([C + Vector((0, y, 0)), vis[k] + Vector((0, y, 0)), vis[k + 1] + Vector((0, y, 0))], front)
    for k in range(len(vis) - 1):   # the rim: the blade's thickness all round the teeth
        a, b = vis[k], vis[k + 1]; RM([a + Vector((0, -.035, 0)), b + Vector((0, -.035, 0)), b + Vector((0, .035, 0)), a + Vector((0, .035, 0))], Vector((0, 0, zc)))
    H0 = [Vector((v.x, -.035, zc + v.y)) for v in hring((0, 0, 0), .24, .24, 8)]; H1 = [Vector((v.x, -.09, v.z)) for v in H0]   # a ring in XZ
    for i in range(8):   # hub sides (outward) and its front cap
        q = [H0[i], H0[(i + 1) % 8], H1[(i + 1) % 8], H1[i]]; n = (q[1] - q[0]).cross(q[3] - q[0]); m = sum(q, Vector()) / 4 - Vector((0, -.06, zc))
        HB(q, n.dot(m) > 0)
    HB(H1, (H1[1] - H1[0]).cross(H1[2] - H1[0]).y < 0)
    box(BS, (-.96, -.17, 0), (.96, .17, zb))
    SL([(-.9, -.06, zb + .001), (.9, -.06, zb + .001), (.9, .06, zb + .001), (-.9, .06, zb + .001)], Vector((0, 0, 0)), 'T')
    SOLID = [1.92, zc + ro, .34]
    what, tags = 'saw blade trap: a big round blade with sixteen hooked teeth, dark steel with rust-red streaks, a lighter ground edge and a hub with a centre bolt, standing in the slot of a thin dark metal plate', ['saw', 'saw blade', 'trap', 'hazard', 'blade', 'spin', 'dungeon', 'factory']
elif NAME == 'hz_mine':   # squat eight-sided domed mine: dark foot, red band, olive-brown wall and dome, red button, 4 prongs
    MN = toned('body', 'sheet', NEUTRAL, 16, .8, kind='mine_body')
    RD = toned('red', 'sheet', NEUTRAL, 16, .8, kind='red')
    DK = toned('foot', 'sheet', NEUTRAL, 8, .8, kind='dark')
    PR = toned('prongs', 'sheet', NEUTRAL, 8, .3, kind='prong')
    lathe(DK, [(0, .5), (.06, .5)], cap=False)
    lathe(MN, [(.06, .5), (.12, .5)], cap=False)
    lathe(RD, [(.12, .5), (.22, .5)], cap=False)
    lathe(MN, [(.22, .5), (.34, .5), (.5, .32)], cap=True)
    lathe(RD, [(.5, .17), (.58, .17)])
    for d in [Vector((math.cos(math.radians(-17 + 90 * k)), math.sin(math.radians(-17 + 90 * k)), 0)) for k in range(4)]:   # short square prongs, diagonal to the sheet camera
        sd = Vector((-d.y, d.x, 0)) * .065; A = [d * .44 + sd, d * .78 + sd, d * .78 - sd, d * .44 - sd]
        lo = [v + Vector((0, 0, .12)) for v in A]; hi = [v + Vector((0, 0, .26)) for v in A]; c = d * .6 + Vector((0, 0, .19))
        PR(hi, c); PR([lo[1], lo[2], hi[2], hi[1]], c); PR([lo[0], lo[1], hi[1], hi[0]], c); PR([lo[2], lo[3], hi[3], hi[2]], c)
    SOLID = [1.56, .58, 1.56]
    what, tags = 'round mine: a squat eight-sided domed body in speckled olive-brown with a dark foot and a red band, a round red push button on top and four short square prongs', ['mine', 'land mine', 'trap', 'hazard', 'explosive', 'bomb', 'war', 'boom']
elif NAME == 'hz_firepot':   # speckled stone bowl on a waisted foot, dark inside, ember disc, three crossed jagged flame quads
    ST = toned('stone', 'sheet', NEUTRAL, 16, .7, kind='stone')
    IN = toned('inside', 'sheet', NEUTRAL, 8, .7, kind='inside')
    EM = toned('glow_embers', 'sheet', NEUTRAL, 12, .8, cols='T', kind='embers')
    lathe(ST, [(0, .42), (.07, .42), (.3, .3), (.38, .33), (.62, .5), (.74, .5)], cap=False)
    O, I = hring((0, 0, .74), .5, .5, 8), hring((0, 0, .74), .4, .4, 8)
    for i in range(8): ST([O[i], O[(i + 1) % 8], I[(i + 1) % 8], I[i]], Vector((0, 0, 0)), 'T')
    D = hring((0, 0, .64), .4, .4, 8)
    for i in range(8):   # inner wall facing the axis
        q = [I[i], I[(i + 1) % 8], D[(i + 1) % 8], D[i]]; m = sum(q, Vector()) / 4; IN(q, Vector((m.x * 3, m.y * 3, m.z)))
    EM(D, Vector((0, 0, 0)), 'T')
    z0, top, hw = FLAME['z0'], FLAME['top'], FLAME['hw']
    SPEC['glow_flame'] = ['flame', None]; fl = P.part('glow_flame', 'plain', NEUTRAL, island=(32, 48), edge=0)
    PROF = [[(-1, .3), (-.74, .58), (-.5, .42), (-.24, .82), (0, .52), (.2, 1.0), (.42, .5), (.7, .7), (1, .28)],
            [(-1, .22), (-.6, .5), (-.3, .32), (.05, .74), (.35, .4), (.66, .56), (1, .2)],
            [(-1, .24), (-.66, .46), (-.3, .3), (0, .66), (.34, .36), (.7, .5), (1, .2)]]
    for ang, prof, wk in ((28, PROF[0], 1.0), (-27, PROF[1], .86), (83, PROF[2], .86)):   # the first square to the camera
        a = math.radians(ang); ax = Vector((math.cos(a), math.sin(a), 0))
        for (u0, t0), (u1, t1) in zip(prof, prof[1:]):
            q = [ax * u0 * hw * wk + Vector((0, 0, z0)), ax * u1 * hw * wk + Vector((0, 0, z0)), ax * u1 * hw * wk + Vector((0, 0, z0 + t1 * (top - z0) * wk ** .5)), ax * u0 * hw * wk + Vector((0, 0, z0 + t0 * (top - z0) * wk ** .5))]
            uv = [uvmap(FULL, (u * wk + 1) / 2, (v.z - z0) / (top - z0)) for u, v in zip((u0, u1, u1, u0), q)]
            fl.face(q, uv); fl.face(q[::-1], uv[::-1])   # both sides
    SOLID = [1.0, 1.4, 1.0]
    made = 'any level: a fire hazard or brazier (dungeon, temple, castle)'
    what, tags = 'stone fire pot: a speckled dark stone bowl with a wide rim on a waisted foot, dark inside with glowing embers, jagged flat flame tongues yellow at the core, orange and red at the tips', ['fire', 'fire pot', 'brazier', 'flame', 'trap', 'hazard', 'temple', 'dungeon']
elif NAME == 'hz_pendulum':   # frame as try 2; wider crescent blade (dark steel, red band, light ground edge), ring chain links
    FR = toned('frame', 'sheet', '#5e3c24', 16, 2.2, **WOOD)
    FT = toned('feet', 'sheet', '#4e4642', 8, .5, grad=.05, noise=.16)
    IP = toned('plates', 'sheet', '#2e2a2a', 8, .4, grad=0, noise=.12, ops=[['r', .15, .15, .3, .3, .6, 0], ['r', .7, .7, .85, .85, .6, 0]])
    CN = toned('chain', 'sheet', '#3a3434', 8, .2, grad=0, noise=.1)
    for x in (-.8, .8):
        prism(FR, [Vector(q) for q in ((x - .12, -.12, .2), (x + .12, -.12, .2), (x + .12, .12, .2), (x - .12, .12, .2))], [Vector(q) for q in ((x - .12, -.12, 2.0), (x + .12, -.12, 2.0), (x + .12, .12, 2.0), (x - .12, .12, 2.0))], cap=False)
        foot(FT, x, .24, .2)
        s = 1 if x > 0 else -1; beam4(FR, (x - s * .1, 0, 1.55), (x - s * .48, 0, 1.99), .1)
        for z0, z1 in ((1.8, 2.24), (.2, .5)): IP([(x - .13, -.125, z0), (x + .13, -.125, z0), (x + .13, -.125, z1), (x - .13, -.125, z1)], None, 'F')
    box(FR, (-1.05, -.14, 2.0), (1.05, .14, 2.26))
    hw, zc, dep, sag = PEND['hw'], PEND['zc'], PEND['dep'], PEND['sag']
    BL = picture('blade', 'pblade', (64, 24), -hw, hw, zc - dep, zc)
    xs = [hw * (2 * k / 12 - 1) for k in range(13)]
    bot = lambda x: zc - dep * math.sqrt(max(0, 1 - (x / hw) ** 2))
    tp = lambda x: zc - sag * (1 - (x / hw) ** 2)   # a concave top: the two tips stand up
    for y, front in ((-.025, True), (.025, False)):
        for a, b in zip(xs, xs[1:]):
            q = [(a, y, bot(a)), (b, y, bot(b)), (b, y, tp(b)), (a, y, tp(a))]
            Q = []
            for v in q:
                if all(abs(v[0] - e[0]) + abs(v[2] - e[2]) > 1e-6 for e in Q): Q.append(v)   # the tips are triangles
            BL(Q, front)
    box(IP, (-.08, -.05, zc - sag - .06), (.08, .05, zc + .06))   # the blade's mount, the chain hangs from it
    z = 2.0; k = 0
    while z - .16 > zc + .02:   # chain: open rings facing the camera between thin links seen edge-on
        z1 = z - .17
        if k % 2 == 0:
            for lo, hi in (((-.07, -.015, z1), (-.045, .015, z)), ((.045, -.015, z1), (.07, .015, z)), ((-.07, -.015, z - .025), (.07, .015, z)), ((-.07, -.015, z1), (.07, .015, z1 + .025))):
                box(CN, lo, hi, bottom=True)
        else: box(CN, (-.014, -.06, z1), (.014, .06, z), bottom=True)
        z -= .14; k += 1
    SOLID = [2.1, 2.26, .48]
    what, tags = 'swinging pendulum blade trap: a stout braced wooden frame with iron corner plates on stone feet, a chain of dark ring links and a wide steel crescent blade with a red band and a light ground edge', ['pendulum', 'blade', 'axe', 'swing', 'trap', 'hazard', 'dungeon', 'temple']
else:
    raise SystemExit('sh_piece3 builds hz_firepot, hz_saw, hz_mine, hz_pendulum only (the rest: sh_piece.py)')

settle()
P.finish(describe=what, tags=tags + ['hazard'], solid=SOLID, made_for=made)

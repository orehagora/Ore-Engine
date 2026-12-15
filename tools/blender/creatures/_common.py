# Shared helpers for the pickup / creature / monster build scripts in this folder.
# Each <name>.py holds build(K, M) and paint(P) and ends with run(...).
#   Blender (blender -b --factory-startup --python <name>.py): builds, lays out the islands,
#   calls itself with system python to paint texture.png (grey only), builds again with renders, copies the results.
#   System python (python <name>.py): only repaints texture.png.
import os, sys, json, math, random, shutil, subprocess

ROOT = r'.'
KIT = __import__('os').environ.get('PS1KIT_DIR', 'ps1kit')
sys.path.insert(0, KIT)
try:
    import bpy  # noqa
    IN_BLENDER = True
except ImportError:
    IN_BLENDER = False
UP = (0, 0, 1)
S = 4  # paint big, then shrink


# ------------------------------------------------------------------ Blender side
def _uv_px(K, part, pt, back):
    """texture pixel of a rest-pose point on a part (same maths as ps1kit.finish)"""
    from mathutils import Vector
    from mathutils.geometry import closest_point_on_tri, barycentric_transform
    p = K.parts[part]; P = Vector(pt); x0, y0, w, h = p.rect
    forced = [(f, t) for f, t in p.faces if t and (p.uv == 'tube' or type(t).__name__ == '_Forced')]
    if forced and (p.uv == 'tube' or len(forced) == len(p.faces)):
        best = None
        for f, t in forced:
            for i in range(1, len(f) - 1):
                a, b, c = p.verts[f[0]], p.verts[f[i]], p.verts[f[i + 1]]
                if (b - a).cross(c - a).length < 1e-10: continue
                cp = closest_point_on_tri(P, a, b, c); d = (cp - P).length
                if best is None or d < best[0]:
                    uv = barycentric_transform(cp, a, b, c, Vector((*t[0], 0)), Vector((*t[i], 0)), Vector((*t[i + 1], 0)))
                    best = (d, uv.x, uv.y)
        u, v = best[1], best[2]
    else:
        a = Vector([min(q[i] for q in p.verts) for i in range(3)]); b = Vector([max(q[i] for q in p.verts) for i in range(3)])
        fx, fy, fz = [(P[i] - a[i]) / max(b[i] - a[i], 1e-9) for i in range(3)]
        m = p.uv if p.uv != 'tube' else 'front'
        u, v = {'front': (fx, fz), 'face': (fx, fz), 'back': (1 - fx, fz), 'side': (fy, fz), 'top': (fx, fy),
                'frontback': ((1 - fx * .5) if back else fx * .5, fz)}[m]
    return [round(x0 + .5 + u * (w - 1), 2), round(y0 + .5 + (1 - v) * (h - 1), 2)]


def run(script, name, kind, build, paint, describe, tags, rig='none', tex=(64, 64), budget=(20, 120)):
    out = os.path.join(ROOT, 'assets', '_build', name)
    if not IN_BLENDER:
        P = Painter(out); paint(P); P.save(); return
    from ps1kit import Kit
    os.makedirs(out, exist_ok=True)
    tp = os.path.join(out, 'texture.png')
    if os.path.exists(tp): os.remove(tp)  # always a fresh layout: the paint script repaints everything anyway
    K = Kit(name, out, tex=tex, tri_budget=budget)
    req = []
    def M(mark, part, point, back=False): req.append((mark, part, tuple(point), back))
    build(K, M)
    K.finish(render=False)
    json.dump({m: _uv_px(K, part, pt, back) for m, part, pt, back in req}, open(os.path.join(out, 'marks.json'), 'w'))
    subprocess.run(['python', os.path.abspath(script)], check=True)
    st = K.finish()
    assert os.path.exists(tp), 'paint step wrote no texture.png'
    dz = bpy.data.objects[name].location.z
    live = [n for n, p in K.parts.items() if p.faces]
    json.dump({n: [round(K.parts[n].pivot.x, 4), round(K.parts[n].pivot.y, 4), round(K.parts[n].pivot.z + dz, 4)] for n in live},
              open(os.path.join(out, 'pivots.json'), 'w'), indent=1)
    if rig == 'humanoid':
        need = ['hips', 'torso', 'neck', 'head'] + [a + s for a in ('uparm', 'forearm', 'hand', 'thigh', 'shin', 'foot') for s in ('_L', '_R')]
        assert all(n in live for n in need), 'humanoid part missing: %s' % [n for n in need if n not in live]
    folder = 'pickups' if kind == 'pickup' else 'enemies'
    dst = os.path.join(ROOT, 'assets', folder, name); os.makedirs(dst, exist_ok=True)
    shutil.copy(os.path.join(out, name + '.glb'), dst); shutil.copy(os.path.join(out, 'sheet.png'), dst)
    sc = os.path.join(dst, name + '.json'); score = json.load(open(sc)).get('score', 0) if os.path.exists(sc) else 0
    json.dump(dict(name=name, kind=kind, path='res://assets/%s/%s/%s.glb' % (folder, name, name), describe=describe, tags=tags,
                   size=[st['width'], st['height'], st['depth']], triangles=st['tris'],
                   parts={n: K.parts[n].color for n in live}, rig=rig, score=score, made_for='template library'),
              open(sc, 'w'), indent=1)
    print('DONE', name, st['tris'], 'tris', len(live), 'parts', flush=True)


def humanoid(K, col, **o):
    """The 16 shared humanoid parts (hips root, torso, neck, arms, legs; the caller adds `head` on `neck`), unposed:
    symmetric stand, arms hanging a little out from the body, legs straight. Returns the numbers used.
    All (x, z) pairs are for the LEFT side (+X). col: part name without side -> tint, 'skin' as the fallback."""
    d = dict(y=0.0, crotch=.80, waist=1.02, chest=1.25, sh=1.42, neck_top=1.50,
             pelvis=(.17, .11), waistr=(.14, .095), chestr=(.19, .12), shr=(.20, .11), neckr=.055,
             shx=.21, arm=(.055, .045, .035), elbow=(.27, 1.13), wrist=(.30, .86), hand=(.10, .045, .022),
             hipx=.10, leg=(.085, .06, .045), calf=.062, knee=(.11, .47), ankle=(.115, .09), foot=(.26, .055, .05),
             sq=.85, limb_n=6, limb_sq=1.0, torso_n=8, hunch=0.0)
    d.update(o); y = d['y']; hu = d['hunch']; n = d['limb_n']; lsq = d['limb_sq']
    c = lambda k: col.get(k, col['skin'])
    pw, pd = d['pelvis']; ww, wd = d['waistr']; cw, cd = d['chestr']; sw, sd = d['shr']
    hips = K.part('hips', None, (0, y, d['crotch'] + .1), uv='frontback', color=c('hips'))
    hips.tube([((0, y, d['crotch'] - .03), pw * .5, pd * .75), ((0, y, d['crotch'] + .09), pw, pd), ((0, y, d['waist'] + .01), ww, wd)],
              n=d['torso_n'], sq=d['sq'], caps=(True, False))
    torso = K.part('torso', 'hips', (0, y, d['waist']), uv='frontback', color=c('torso'))
    torso.tube([((0, y, d['waist'] - .02), ww + .01, wd + .01), ((0, y - .01 - hu * .5, d['chest']), cw, cd), ((0, y - hu, d['sh']), sw, sd),
                ((0, y - hu * 1.1, d['sh'] + .05), d['neckr'] * 1.6, d['neckr'] * 1.4)], n=d['torso_n'], sq=d['sq'], caps=(False, True))
    neck = K.part('neck', 'torso', (0, y - hu * 1.1, d['sh'] + .03), uv='tube', color=c('neck'))
    neck.tube([((0, y - hu * 1.1, d['sh'] + .02), d['neckr'] * 1.15, d['neckr'] * 1.15), ((0, y - hu * 1.4 - .01, d['neck_top'] + .03), d['neckr'], d['neckr'])], n=6, caps=(False, False))
    a1, a2, a3 = d['arm']; sx = d['shx']; ex, ez = d['elbow']; wx, wz = d['wrist']; shz = d['sh'] - .03; y0_ = y; y = y - hu
    ua = K.part('uparm_L', 'torso', (sx, y, shz), uv='tube', color=c('uparm'))
    ua.tube([((sx - .03, y, shz + .01), a1 * .8, a1 * .8), ((sx + .03, y, shz - .05), a1, a1 * 1.05), ((ex, y, ez), a2, a2)], n=n, sq=lsq, caps=(True, False))
    fa = K.part('forearm_L', 'uparm_L', (ex, y, ez), uv='tube', color=c('forearm'))
    fa.tube([((ex, y, ez + .02), a2 * 1.05, a2 * 1.05), ((ex + (wx - ex) * .3, y - .005, ez + (wz - ez) * .3), a2 * 1.12, a2 * 1.1), ((wx, y - .01, wz), a3, a3)], n=n, sq=lsq, caps=(True, False))
    hl, hw, ht = d['hand']
    hd = K.part('hand_L', 'forearm_L', (wx, y - .01, wz), uv='side', color=c('hand'), density=1.3)
    hd.tube([((wx, y - .01, wz + .015), ht, hw * .7), ((wx + .004, y - .018, wz - hl * .5), ht * 1.25, hw), ((wx, y - .022, wz - hl), ht * .8, hw * .7)], n=5, sq=lsq, caps=(False, True))
    hd.tube([((wx - .004, y - .01 - hw * .7, wz - hl * .28), ht * .8, ht * .9), ((wx - .008, y - .01 - hw * 1.35, wz - hl * .62), 0, 0)], n=3, caps=(False, False))
    y = y0_
    t1, t2, t3 = d['leg']; lx = d['hipx']; kx, kz = d['knee']; ax, az = d['ankle']; hz = d['crotch'] + .09
    th = K.part('thigh_L', 'hips', (lx, y, hz), uv='tube', color=c('thigh'))
    th.tube([((lx, y, hz + .03), t1 * .95, t1), ((lx + (kx - lx) * .4, y - .005, hz + (kz - hz) * .4), t1, t1 * 1.05), ((kx, y, kz), t2, t2)], n=n, sq=lsq, caps=(True, False))
    sh = K.part('shin_L', 'thigh_L', (kx, y, kz), uv='tube', color=c('shin'))
    sh.tube([((kx, y, kz + .02), t2 * 1.05, t2 * 1.05), ((kx + (ax - kx) * .3, y + .012, kz + (az - kz) * .3), d['calf'], d['calf'] * 1.1), ((ax, y, az), t3, t3)], n=n, sq=lsq, caps=(True, False))
    fl, fw, fh = d['foot']
    ft = K.part('foot_L', 'shin_L', (ax, y, az), uv='side', color=c('foot'))
    ft.tube([((ax, y + fl * .3, fh * .6), fw * .8, fh * .6), ((ax, y - fl * .08, max(az * .62, fh * .75)), fw, max(az * .62, fh * .75)), ((ax + .008, y - fl * .7, fh * .42), fw * .95, fh * .42)],
            n=6, sq=.6, up=UP)
    for a in ('uparm', 'forearm', 'hand', 'thigh', 'shin', 'foot'): K.mirror(a + '_L', a + '_R')
    return d


def loincloth(K, d, color, drop=.22, name='loincloth'):
    """belt band round the pelvis with a hanging flap in front and behind (part on `hips`)"""
    y = d['y']; pw, pd = d['pelvis']; z0 = d['crotch'] + .07; z1 = d['crotch'] + .15
    p = K.part(name, 'hips', (0, y, z1), uv='frontback', color=color)
    p.tube([((0, y, z0), pw + .015, pd + .015), ((0, y, z1), pw * .93 + .015, pd * .93 + .015)], n=d['torso_n'], sq=d['sq'], caps=(False, False))
    for sy in (-1, 1):
        yy = y + sy * (pd + .02); p.face([(-pw * .5, yy, z0 + .01), (pw * .5, yy, z0 + .01), (pw * .42, yy + sy * .02, z0 - drop * .8), (0, yy + sy * .025, z0 - drop), (-pw * .42, yy + sy * .02, z0 - drop * .8)])
    return p


def shoulder_pad(K, d, color, k=1.0, name='pad_L'):
    """a domed plate over the left shoulder, part on uparm_L; mirror it with K.mirror(name, 'pad_R')"""
    sx = d['shx']; y = d['y'] - d['hunch']; z = d['sh'] - .03; r = d['arm'][0] * k
    p = K.part(name, 'uparm_L', (sx, y, z), uv='tube', color=color)
    p.tube([((sx + .01, y, z + r * 1.5), 0, 0), ((sx + .02, y, z + r * .9), r * 1.25, r * 1.45), ((sx + r * .9, y, z - r * .9), r * 1.5, r * 1.7)], n=6, caps=(False, False))
    return p


def blade(K, name, parent, grip, length, width, color, guard=None, pommel=.06):
    """a sword held in a hanging fist: it points forward (-Y) from `grip` (the fist's centre), flat faces to the sides.
    Blade part `name`; the guard and grip bar are part of it (island: blade on the left 70%, hilt on the right)."""
    x, y, z = grip; p = K.part(name, parent, grip, uv='tube', color=color); X = (1, 0, 0)
    p.tube([((x, y - .05, z), width, width * .22), ((x, y - .05 - length * .8, z + length * .04), width * .8, width * .18), ((x, y - .05 - length, z + length * .05), 0, 0)], n=4, up=X, caps=(True, False), rect=(0, 0, .7, 1))
    p.tube([((x, y + pommel, z), width * .35, width * .35), ((x, y - .05, z), width * .3, width * .3)], n=4, up=X, caps=(True, False), rect=(.7, 0, 1, .5))
    g = guard or width * 2.2
    p.tube([((x, y - .045, z - g), width * .3, width * .3), ((x, y - .045, z + g), width * .3, width * .3)], n=4, caps=(True, True), rect=(.7, .5, 1, 1))
    return p


def box(part, lo, hi, taper=1.0):
    """A box from 6 hand-placed quads (top face shrunk by `taper`). Island: left half = front and back,
    third quarter = both sides, last quarter = top and bottom. Paint it with P.boxfill."""
    x0, y0, z0 = lo; x1, y1, z1 = hi; cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
    a0, a1, b0, b1 = cx + (x0 - cx) * taper, cx + (x1 - cx) * taper, cy + (y0 - cy) * taper, cy + (y1 - cy) * taper
    A, B, C, D = (x0, y0, z0), (x1, y0, z0), (a1, b0, z1), (a0, b0, z1); E, F, G, H = (x0, y1, z0), (x1, y1, z0), (a1, b1, z1), (a0, b1, z1)
    fr, sd, tp = [(0, 0), (.5, 0), (.5, 1), (0, 1)], [(.5, 0), (.75, 0), (.75, 1), (.5, 1)], [(.75, 0), (1, 0), (1, 1), (.75, 1)]
    part.face([A, B, C, D], fr); part.face([F, E, H, G], fr); part.face([B, F, G, C], sd); part.face([E, A, D, H], sd)
    part.face([D, C, G, H], tp); part.face([A, B, F, E], tp); return part


# ------------------------------------------------------------------ paint side (system python: numpy + PIL)
if not IN_BLENDER:
    import numpy as np
    from PIL import Image, ImageDraw, ImageFilter
    import ps1cloth
    BASE = 188.0

    def _noise(H4, W4, seed, cell=3.0, amp=.08):
        r = np.random.RandomState(seed).rand(max(2, int(H4 / S / cell) + 1), max(2, int(W4 / S / cell) + 1))
        n = np.asarray(Image.fromarray((r * 255).astype(np.uint8)).resize((W4, H4), Image.BICUBIC)) / 255.0
        return 1 + amp * (n - .5) * 2

    def _L(W4, H4): im = Image.new('L', (W4, H4), 0); return im, ImageDraw.Draw(im)
    def _a(im, blur=0.0): return np.asarray(im.filter(ImageFilter.GaussianBlur(blur * S)) if blur else im) / 255.0
    def _cloth(fn, w, h, **kw): return np.asarray(fn(w, h, '#bcbcbc', **kw).convert('L').resize((w * S, h * S), Image.BICUBIC)) / BASE

    def _cracks(d, W4, H4, rnd, n, lo=150, hi=255):
        for _ in range(n):
            x, y = rnd.uniform(.1, .9) * W4, rnd.uniform(.05, .8) * H4; a = rnd.uniform(0, math.pi); pts = [(x, y)]
            for _k in range(rnd.randint(3, 6)):
                a += rnd.uniform(-.9, .9); L = rnd.uniform(1.5, 4) * S; x += math.cos(a) * L; y += math.sin(a) * L; pts.append((x, y))
            d.line(pts, fill=rnd.randint(lo, hi), width=max(2, S // 2))

    def material(mat, w, h, seed, polys=None, **kw):
        """multiplier field (h*S, w*S) around 1.0: the grain of one material, no form shading"""
        W4, H4 = w * S, h * S; rnd = random.Random(seed); yy, xx = np.mgrid[0:H4, 0:W4].astype(float); u = (xx + .5) / W4; v = (yy + .5) / H4
        if mat == 'plain': return _noise(H4, W4, seed, 3, .06)
        if mat == 'skin':
            M = _noise(H4, W4, seed, 5, .1) * _noise(H4, W4, seed + 1, 2, .04)
            for _ in range(kw.get('blobs', 3)):
                cx, cy, r = rnd.uniform(.2, .8), rnd.uniform(.15, .85), rnd.uniform(.12, .25)
                g = np.exp(-((u - cx) / r) ** 2 - ((v - cy) / (r * 1.3)) ** 2); M += .1 * g - .12 * np.roll(g, int(r * H4 * .9), axis=0)
            return M
        if mat == 'scales':
            sz = kw.get('size', 3.0) * S; im, d = _L(W4, H4); li, dl = _L(W4, H4); j = 0; y = -sz / 2
            while y < H4 + sz:
                x = -sz + (sz / 2 if j % 2 else 0) + rnd.uniform(-.1, .1) * sz
                while x < W4 + sz:
                    k = rnd.uniform(.85, 1.15)
                    d.arc([x, y - sz * .6 * k, x + sz, y + sz * .6 * k], 0, 180, fill=rnd.randint(150, 255), width=max(2, S // 2))
                    dl.arc([x + sz * .15, y - sz * .9 * k, x + sz * .85, y + sz * .25 * k], 20, 160, fill=rnd.randint(90, 200), width=max(2, S // 2))
                    x += sz
                y += sz * .62; j += 1
            return _noise(H4, W4, seed, 4, .1) * (1 - .36 * _a(im, .25) + .16 * _a(li, .3))
        if mat == 'fur':
            ang0 = kw.get('dir', 90); ln = kw.get('len', 4.0); dk, dd = _L(W4, H4); li, dl = _L(W4, H4)
            for _ in range(int(w * h * kw.get('dense', .9))):
                x, y = rnd.uniform(-.05, 1.05) * W4, rnd.uniform(-.1, 1.0) * H4; a = math.radians(ang0 + rnd.uniform(-22, 22)); L = ln * S * rnd.uniform(.5, 1.3)
                (dd if rnd.random() < .55 else dl).line([(x, y), (x + math.cos(a) * L, y + math.sin(a) * L)], fill=rnd.randint(110, 255), width=max(2, int(S * rnd.uniform(.4, .8))))
            return _noise(H4, W4, seed, 5, .09) * (1 - .2 * _a(dk, .3) + .13 * _a(li, .3))
        if mat == 'bone':
            im, d = _L(W4, H4); _cracks(d, W4, H4, rnd, kw.get('cracks', max(2, (w * h) // 250)))
            pits, dp = _L(W4, H4)
            for _ in range(max(2, w * h // 60)):
                x, y = rnd.uniform(0, W4), rnd.uniform(0, H4); r = rnd.uniform(.3, .8) * S; dp.ellipse([x - r, y - r, x + r, y + r], fill=rnd.randint(80, 200))
            c = _a(im, .15)
            return 1.1 * _noise(H4, W4, seed, 4, .09) * (1 - .45 * c + .12 * np.roll(c, S, axis=1) - .2 * _a(pits, .3))
        if mat in ('metal', 'plate'):
            st = kw.get('streak', .4); t = v if kw.get('across') else u
            M = .82 + .5 * np.exp(-((t - st) / .08) ** 2) - .28 * np.exp(-((t - st - .18) / .1) ** 2) + .16 * np.exp(-((t - .93) / .05) ** 2)
            sc, d = _L(W4, H4)
            for _ in range(max(3, w * h // 40)):
                x, y = rnd.uniform(0, W4), rnd.uniform(0, H4); d.line([(x, y), (x + rnd.uniform(-1, 1) * S * 2, y + rnd.uniform(2, 6) * S)], fill=rnd.randint(60, 170), width=1)
            M = M * _noise(H4, W4, seed, 4, .06) + .12 * _a(sc)
            if mat == 'plate':
                cell = kw.get('cell', 10.0) * S; im, d = _L(W4, H4); rv, dr = _L(W4, H4); y = cell * rnd.uniform(.5, .9)
                while y < H4:
                    d.line([(0, y), (W4, y)], fill=255, width=max(2, S // 2)); x = cell * rnd.uniform(.3, .7)
                    while x < W4:
                        dr.ellipse([x - S * .6, y - S * 1.9, x + S * .6, y - S * .7], fill=255)
                        if rnd.random() < kw.get('vert', .5): d.line([(x + cell * .5, y), (x + cell * .5, y + cell)], fill=220, width=max(2, S // 2))
                        x += cell
                    y += cell
                c = _a(im, .15); r_ = _a(rv, .15); M = M * (1 - .5 * c + .22 * np.roll(c, S, axis=0)) * (1 - .4 * r_ + .5 * np.roll(r_, -S // 2, axis=0))
            return M
        if mat == 'wood':
            a0 = math.radians(kw.get('dir', 90)); dk, dd = _L(W4, H4); li, dl = _L(W4, H4); ca, sa = math.cos(a0), math.sin(a0); span = max(W4, H4) * 1.5
            for _ in range(int((W4 * abs(sa) + H4 * abs(ca)) / S * 1.3) + 4):
                o = rnd.uniform(-.2, 1.2); x, y = (o * W4, -S) if abs(sa) > abs(ca) else (-S, o * H4); pts = []; wob = rnd.uniform(-1, 1); k = 0
                while k <= 10:
                    t = k / 10 * span; q = math.sin(k * .9 + wob * 5) * S * 1.2; pts.append((x + ca * t - sa * q, y + sa * t + ca * q)); k += 1
                (dd if rnd.random() < .6 else dl).line(pts, fill=rnd.randint(80, 230), width=max(2, int(S * rnd.uniform(.35, .9))), joint='curve')
            for _ in range(kw.get('knots', 1)):
                x, y = rnd.uniform(.2, .8) * W4, rnd.uniform(.2, .8) * H4; r = rnd.uniform(1, 1.8) * S
                dd.ellipse([x - r, y - r * 1.5, x + r, y + r * 1.5], outline=255, width=max(2, S // 2)); dd.ellipse([x - r * .4, y - r * .6, x + r * .4, y + r * .6], fill=230)
            return _noise(H4, W4, seed, 6, .1) * (1 - .3 * _a(dk, .2) + .16 * _a(li, .25))
        if mat == 'stone':
            im, d = _L(W4, H4); _cracks(d, W4, H4, rnd, kw.get('cracks', 2))
            return _noise(H4, W4, seed, 2, .14) * _noise(H4, W4, seed + 3, 6, .12) * (1 - .4 * _a(im, .15))
        if mat == 'cloth': return _cloth(ps1cloth.folds, w, h, seed=seed, round_=0, drop=0, strength=kw.get('strength', 1.3), direction=kw.get('dir', 90), n=kw.get('n'))
        if mat == 'leather': return _cloth(ps1cloth.leather, w, h, seed=seed, round_=0)
        if mat == 'weave': return _cloth(ps1cloth.weave, w, h, seed=seed, round_=0, cell=kw.get('cell', 4.0))
        if mat in ('slime', 'glass'):
            M = _noise(H4, W4, seed, 6, .06) + .42 * np.exp(-((u - .34) / .1) ** 2 - ((v - .26) / .13) ** 2) + .2 * np.exp(-((u - .62) / .05) ** 2 - ((v - .2) / .05) ** 2)
            if mat == 'glass': M += .3 * np.exp(-((u - .72) / .035) ** 2) * (v > .15) * (v < .8) - .18 * np.exp(-((u - .5) / .5) ** 8)
            else:
                im, d = _L(W4, H4)
                for _ in range(kw.get('bubbles', max(2, w * h // 150))):
                    x, y, r = rnd.uniform(.1, .9) * W4, rnd.uniform(.35, .9) * H4, rnd.uniform(.7, 1.6) * S
                    d.ellipse([x - r, y - r, x + r, y + r], outline=rnd.randint(150, 255), width=max(2, S // 2))
                c = _a(im, .15); M = M * (1 - .3 * c) + .2 * np.roll(np.roll(c, -S // 2, axis=0), -S // 2, axis=1)
            return M
        if mat == 'facets':  # every polygon its own tone, as a cut stone or a struck coin catches the light
            im = Image.new('L', (W4, H4), 150); d = ImageDraw.Draw(im); ed, de = _L(W4, H4); lo, hi = kw.get('lo', .62), kw.get('hi', 1.28)
            for pl in polys or []:
                cx = sum(p[0] for p in pl) / len(pl) / W4; cy = sum(p[1] for p in pl) / len(pl) / H4
                t = .5 + .9 * (.5 - cy) + .5 * (.5 - cx) + rnd.uniform(-.22, .22)
                d.polygon(pl, fill=int(255 * min(max((lo + (hi - lo) * min(max(t, 0), 1)) / 1.4, 0), 1))); de.line(pl + [pl[0]], fill=255, width=max(2, S // 2))
            return (np.asarray(im.filter(ImageFilter.GaussianBlur(S * .3))) / 255.0 * 1.4) * _noise(H4, W4, seed, 2, .05) + .14 * _a(ed, .2)
        if mat == 'glow': return 1.04 + .28 * np.exp(-((u - .5) / .33) ** 2 - ((v - .5) / .33) ** 2) + 0 * xx
        if mat == 'paper':
            im, d = _L(W4, H4); y = 2.5 * S
            while y < H4 - S:
                x = rnd.uniform(1, 3) * S
                while x < W4 - 2 * S:
                    L = rnd.uniform(1, 4) * S; d.line([(x, y), (x + L, y)], fill=rnd.randint(90, 200), width=max(2, S // 2)); x += L + rnd.uniform(.8, 2) * S
                y += rnd.uniform(2.2, 3) * S
            return 1.14 * _noise(H4, W4, seed, 5, .07) * (1 - (.3 * _a(im, .2) if kw.get('text', True) else 0))
        raise ValueError('unknown material ' + mat)

    class Painter:
        def __init__(s, out):
            s.out = out; d = json.load(open(os.path.join(out, 'islands.json'))); s.W, s.H = d['texture']
            s.isl = {e['part']: e for e in d['islands']}; s.marks = json.load(open(os.path.join(out, 'marks.json')))
            s.c = np.full((s.H * S, s.W * S), 110.0); s.px1 = []; s.late = []; s.head_kw = None; s._clip = None; s.done = set(); s._seed = 1

        def e(s, part): e = s.isl[part]; return s.isl[e['shares']] if e['shares'] else e
        def rect(s, part): return s.e(part)['rect']
        def uv(s, part, u, v): x, y, w, h = s.rect(part); return (x + u * w, y + (1 - v) * h)
        def m(s, name): return tuple(s.marks[name])
        def on(s, part): s._clip = s.rect(part) if part else None; return s

        def fill(s, part, mat='plain', base=1.0, round=.38, drop=.2, mode=None, rect=None, seed=None, rim=.4, **kw):
            """Base coat of one island (or of rect=(u0, v0, u1, v1) of it, v from the bottom): material grain x painted form.
            mode: 'tube' (lit middle column, dark seam), 'up' (lit top = centre column, dark belly at the edges),
            'flat' (lit inside the polygons' outline, darker rim and below); default from the part's uv mode."""
            e = s.e(part); x, y, w, h = e['rect']; s.done.add(e['part']); s._seed += 1; seed = seed or s._seed * 7 + len(part)
            polys = [[((px - x) * S, (py - y) * S) for px, py in pl] for pl in e['polys']]
            if rect:
                u0, v0, u1, v1 = rect; nx, ny = x + int(u0 * w + .5), y + int((1 - v1) * h + .5); nw, nh = max(1, int((u1 - u0) * w + .5)), max(1, int((v1 - v0) * h + .5))
                polys = [[(px - (nx - x) * S, py - (ny - y) * S) for px, py in pl] for pl in polys]; x, y, w, h = nx, ny, nw, nh
            W4, H4 = w * S, h * S; yy, xx = np.mgrid[0:H4, 0:W4].astype(float); u = (xx + .5) / W4; v = (yy + .5) / H4
            M = material(mat, w, h, seed, polys=polys, **kw)
            mode = mode or ('up' if 'lying along' in e['how'] else 'tube' if e['uv'] == 'tube' else 'flat')
            if mode == 'tube': sh = (1 - round * np.abs(2 * u - 1) ** 2) * (1.07 - drop * v)
            elif mode == 'up': sh = (1.1 - (round + .1) * np.abs(2 * u - 1) ** 1.7) * (1.02 - drop * .3 * v)
            elif mode == 'none': sh = 1.0
            elif mode == 'panel': sh = (1 - rim * np.maximum(np.abs(2 * u - 1), np.abs(2 * v - 1)) ** 5) * (1.08 - drop * v)
            else:
                im, d = _L(W4, H4)
                for pl in polys:
                    if len(pl) >= 3: d.polygon(pl, fill=255)
                g = np.asarray(im.filter(ImageFilter.GaussianBlur(max(2.0, min(W4, H4) * .14)))) / 255.0
                sh = (1 - rim + rim * 1.1 * np.clip(g * 1.25, 0, 1)) * (1.07 - (0 if e['uv'] == 'top' else drop) * v)
            s.c[y * S:(y + h) * S, x * S:(x + w) * S] = BASE * base * M * sh; return s

        def boxfill(s, part, mat='plain', base=1.0, **kw):
            """base coat of a part made with box(): lit front, darker sides, light top"""
            s.fill(part, mat, base, mode='panel', rect=(0, 0, .5, 1), **kw); s.fill(part, mat, base * .78, mode='panel', rect=(.5, 0, .75, 1), **kw)
            return s.fill(part, mat, base * 1.1, mode='panel', rect=(.75, 0, 1, 1), drop=.05, **{k: v for k, v in kw.items() if k != 'drop'})
        def ring(s, xy, r, width, val, alpha=1.0, blur=.2, ry=None, mul=False):
            im, d = _L(s.W * S, s.H * S); ry = ry or r; d.ellipse([(xy[0] - r) * S, (xy[1] - ry) * S, (xy[0] + r) * S, (xy[1] + ry) * S], outline=255, width=max(1, int(round(width * S)))); return s._apply(im, val, alpha, blur, mul)

        # ---- details, in texture pixels (floats); val = grey 0..255, or a multiplier with mul=True
        def _apply(s, im, val, alpha=1.0, blur=.2, mul=False):
            m = _a(im, blur) * alpha
            if s._clip:
                x, y, w, h = s._clip; k = np.zeros_like(m); k[y * S:(y + h) * S, x * S:(x + w) * S] = 1; m = m * k
            s.c = s.c * (1 + (val - 1) * m) if mul else s.c * (1 - m) + val * m; return s
        def spot(s, xy, r, val, alpha=1.0, blur=.25, ry=None, mul=False):
            im, d = _L(s.W * S, s.H * S); ry = ry or r; d.ellipse([(xy[0] - r) * S, (xy[1] - ry) * S, (xy[0] + r) * S, (xy[1] + ry) * S], fill=255); return s._apply(im, val, alpha, blur, mul)
        def line(s, pts, width, val, alpha=1.0, blur=.2, mul=False):
            im, d = _L(s.W * S, s.H * S); d.line([(px * S, py * S) for px, py in pts], fill=255, width=max(1, int(round(width * S))), joint='curve'); return s._apply(im, val, alpha, blur, mul)
        def poly(s, pts, val, alpha=1.0, blur=.2, mul=False):
            im, d = _L(s.W * S, s.H * S); d.polygon([(px * S, py * S) for px, py in pts], fill=255); return s._apply(im, val, alpha, blur, mul)
        def band(s, part, v0, v1, val, u0=0.0, u1=1.0, alpha=1.0, blur=.3, mul=True):
            """a strip across an island in island coordinates (v from the bottom): belts, stripes, cuffs, a dark underside"""
            a, b = s.uv(part, u0, v1), s.uv(part, u1, v0); s.on(part).poly([a, (b[0], a[1]), b, (a[0], b[1])], val, alpha, blur, mul); return s.on(None)
        def eye(s, xy, r=1.6, kind='dark', ry=None):
            """dark: a dark ball in a shadowed socket with one glint; light: a pale ball, dark rim and pupil; slit: pale with a slit pupil"""
            ry = ry or r; s.spot(xy, r * 1.8, .62, blur=.6, ry=ry * 1.8, mul=True)
            if kind == 'dark': s.spot(xy, r, 42, ry=ry, blur=.15)
            else:
                s.spot(xy, r * 1.15, 50, ry=ry * 1.15, blur=.15); s.spot(xy, r * .85, 240, ry=ry * .85, blur=.15)
                if kind == 'slit': s.spot(xy, r * .22, 30, ry=ry * .8, blur=.1)
                else: s.spot(xy, r * .42, 30, blur=.1)
            if r >= 1.2: s.px1.append((xy[0] - r * .4, xy[1] - ry * .4, 252))
            return s
        def teeth(s, a, b, n, length, val=238, up=False):
            """a row of pointed teeth between two pixel points, on a dark mouth line"""
            s.line([a, b], 1.2, 40, blur=.15)
            for i in range(n):
                t0, t1 = i / n, (i + .8) / n; p0 = (a[0] + (b[0] - a[0]) * t0, a[1] + (b[1] - a[1]) * t0); p1 = (a[0] + (b[0] - a[0]) * t1, a[1] + (b[1] - a[1]) * t1)
                s.poly([p0, p1, ((p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2 + (-length if up else length))], val, blur=.1)
            return s
        def face(s, **kw):
            """paint the K.head face with ps1face.paint_head at 1x (then turned to grey); bald by default"""
            s.head_kw = dict(dict(skin='#c9905f', iris='#3a3020', hair='#c9905f', hairline=0, fringe=0, contrast=1.3, smile=-.3), **kw); s.done.update(('head', 'mouth', 'ears')); return s

        def humanoid(s, skin='skin', over=None, muscle=1.0, **kw):
            """base coat of the 16 shared humanoid parts (right limbs share the left islands). over: part name without side ->
            (material, kwargs). Adds chest, belly and spine shading on the torso, finger lines on the hand, toe lines on the foot."""
            over = over or {}
            for b in ('hips', 'torso', 'neck', 'uparm_L', 'forearm_L', 'hand_L', 'thigh_L', 'shin_L', 'foot_L'):
                mat, k = over.get(b.replace('_L', ''), (skin, kw)); k = dict(k)
                if b in ('uparm_L', 'forearm_L', 'thigh_L', 'shin_L', 'neck'): k.setdefault('round', .5)
                s.fill(b, mat, **k)
            T = 'torso'
            if muscle:
                m = 1 - .32 * muscle
                s.on(T); s.line([s.uv(T, .06, .7), s.uv(T, .15, .56), s.uv(T, .25, .6), s.uv(T, .35, .56), s.uv(T, .44, .7)], 1.6, m, mul=True, blur=.6)  # under the chest
                s.line([s.uv(T, .25, .86), s.uv(T, .25, .08)], 1.2, m, mul=True, blur=.5)
                for v in (.44, .32, .2): s.line([s.uv(T, .15, v + .02), s.uv(T, .25, v), s.uv(T, .35, v + .02)], 1.0, m + .08, mul=True, blur=.5)
                s.line([s.uv(T, .75, .95), s.uv(T, .75, .05)], 1.8, m, mul=True, blur=.7)  # spine
                for u in (.64, .86): s.spot(s.uv(T, u, .68), 3.0, m + .05, mul=True, blur=1.0, ry=4.5)  # shoulder blades
                s.on(None)
            s.band(T, 0, .1, .7, blur=.6); s.band('hips', .85, 1, .75, blur=.5)
            x, y, w, h = s.rect('hand_L'); s.on('hand_L')
            for i in (1, 2, 3): s.line([(x + w * (.2 + i * .17), y + h * .55), (x + w * (.2 + i * .17), y + h)], .7, .55, mul=True, blur=.2)
            s.band('hand_L', .52, .58, .75, blur=.3)
            x, y, w, h = s.rect('foot_L'); s.on('foot_L')
            for i in (0, 1, 2): s.line([(x + w * (.06 + i * .07), y + h * .55), (x + w * (.02 + i * .07), y + h)], .7, .55, mul=True, blur=.2)
            s.on(None); s.band('foot_L', 0, .14, .6, blur=.4); return s

        def maw(s, k=1.0, fangs=0.0):
            """a monster's mouth over the painted face: a dark downturned gash with a row of teeth, optional lower fangs (pixels long)"""
            fm = s.e('head')['face_marks']; mx, my = fm['mouth']; hw = fm['mouth_box'][2] * .5 * k
            def fn(d, img):
                d.polygon([(mx - hw, my + 1.6), (mx - hw * .6, my - .6), (mx + hw * .6, my - .6), (mx + hw, my + 1.6), (mx + hw * .5, my + 2.4), (mx - hw * .5, my + 2.4)], fill=38)
                for i in range(-int(hw) + 1, int(hw), 2): d.point((int(mx + i), int(my)), fill=235); d.point((int(mx + i + 1), int(my + 2)), fill=205)
                for sx in (1, -1):
                    if fangs: d.polygon([(mx + sx * hw * .8, my + 2), (mx + sx * hw * .45, my + 2), (mx + sx * hw * .62, my + 2 - fangs)], fill=246)
            s.late.append(fn); return s

        def save(s):
            left = [p for p, e in s.isl.items() if not e['shares'] and p not in s.done and e['polys']]
            assert not left, 'islands never painted (flat fills are not allowed): %s' % left
            img = Image.fromarray(np.clip(BASE + (s.c - BASE) * 1.25, 40, 250).astype(np.uint8)).resize((s.W, s.H), Image.LANCZOS)  # a little more contrast: the game only tints, the paint is all the shading
            if s.head_kw:
                from ps1face import paint_head
                rgb = paint_head(s.out, img.convert('RGB'), **s.head_kw); g = np.asarray(rgb.convert('L')).astype(float); a = np.asarray(img).astype(float)
                for p in ('head', 'mouth', 'ears'):
                    if p in s.isl and not s.isl[p]['shares']:
                        x, y, w, h = s.isl[p]['rect']; a[y:y + h, x:x + w] = np.clip(g[y:y + h, x:x + w] * 1.2, 30, 250)
                x, y, w, h = s.isl['head']['rect']; n = max(1, int(h * .32))  # a bald crown: paint_head leaves the top of the skull hair-dark
                wt = (np.linspace(1, 0, n) ** 1.2 * .85)[:, None]; a[y:y + n, x:x + w] = a[y:y + n, x:x + w] * (1 - wt) + (178 - 40 * np.abs(np.linspace(-1, 1, w))[None, :] ** 2) * wt
                n2 = int(h * .62); e = max(1, int(w * .17)); ramp = np.linspace(.8, 0, e)[None, :]  # and no sideburns
                a[y:y + n2, x:x + e] = a[y:y + n2, x:x + e] * (1 - ramp) + 128 * ramp; a[y:y + n2, x + w - e:x + w] = a[y:y + n2, x + w - e:x + w] * (1 - ramp[:, ::-1]) + 128 * ramp[:, ::-1]
                img = Image.fromarray(a.astype(np.uint8))
            d = ImageDraw.Draw(img)
            for fn in s.late: fn(d, img)
            for x, y, v in s.px1:
                if 0 <= int(x) < s.W and 0 <= int(y) < s.H: img.putpixel((int(x), int(y)), int(v))
            if s.head_kw:
                from ps1face import sync_mouth_frames
                img = sync_mouth_frames(s.out, img.convert('RGB')).convert('L')
            a = np.asarray(img); assert a.std() > 8, 'texture is nearly flat'
            img.convert('RGB').save(os.path.join(s.out, 'texture.png'))

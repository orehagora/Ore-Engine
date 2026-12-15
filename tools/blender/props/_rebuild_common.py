# Helpers for the REBUILD pack (the 80 models remade from scratch, 24 Nov 2026). Builds on _city_common.py (imported,
# not changed): the same Sheet painting in real coordinates, plus
#   RProp(name, kind): writes to the folder of ANY kind (prop, level_piece, pickup, enemy) with that kind's sidecar,
#   tube() / ball() / disc(): rings along a path, a dome at even angles, a flat n-gon (eyes, buttons, lenses),
#   RProp.humanoid(): the 16 shared humanoid parts of creatures/_common.py painted through the same grey painter,
#   coloured review renders (c_front, c_side, hero, c_back, top) for _rebuild_review.py.
# Creatures face -Y (the kit's 'front' render shows their face).
#   from _rebuild_common import *
#   P = RProp('wolf', 'enemy', tex=(128, 64), budget=(300, 600))
#   b = P.part('body', Sheet(...), '#6a6a70'); tube(b, [((0, .5, .6), .16, .2), ...])
#   P.finish(describe=..., tags=[...], rig='rigid_parts')
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
from _level_common import _se
RSCORES = os.path.join(HERE, '_rebuild_scores.json')
FOLDER = dict(prop='props', level_piece='level', pickup='pickups', enemy='enemies')
HUMANOID = ['hips', 'torso', 'neck', 'head'] + [a + s for a in ('uparm', 'forearm', 'hand', 'thigh', 'shin', 'foot') for s in ('_L', '_R')]


def tube(p, path, n=6, rect=FULL, up=(0, 0, 1), phase=.5, sq=1.0, cap0=None, cap1=None, vs=None, mul=None):
    """Rings along a path of (point, r) or (point, rx, ry); r = 0 is a tip. rx is sideways, ry along `up`: corner 0
    is at the bottom (or the back for an upright path), the middle corner at the top (or the front)."""
    P = [Vector(e[0]) for e in path]; rings = []
    for i, e in enumerate(path):
        rx = e[1]; ry = e[2] if len(e) > 2 else rx
        if rx == 0 and ry == 0: rings.append([P[i]]); continue
        t = (P[min(i + 1, len(P) - 1)] - P[max(i - 1, 0)]).normalized(); ref = Vector(up).normalized()
        if abs(t.dot(ref)) > .95: ref = Vector((0, -1, 0)) if abs(ref.y) < .9 else Vector((0, 0, 1))
        sx = t.cross(ref).normalized(); sy = sx.cross(t).normalized()
        rings.append([P[i] + sx * rx * (mul[k] if mul else 1) * _se(math.sin(a), sq) - sy * ry * (mul[k] if mul else 1) * _se(math.cos(a), sq)
                      for k, a in ((k, 2 * math.pi * (k + phase) / n) for k in range(n))])
    return skin(p, rings, rect, cap0=cap0, cap1=cap1, vs=vs)


def ball(p, c, rx, ry=None, rz=None, n=8, rows=4, rect=FULL, a0=-90, a1=90, mul=None, phase=.5, sq=1.0, cap0=None, cap1=None):
    """A dome or ball with its rings at even ANGLES from a0 (-90 = bottom tip) to a1 (90 = top tip)."""
    ry = rx if ry is None else ry; rz = rx if rz is None else rz; rings = []
    for j in range(rows + 1):
        a = math.radians(a0 + (a1 - a0) * j / rows); r = math.cos(a); z = c[2] + rz * math.sin(a)
        rings.append([Vector((c[0], c[1], z))] if r < 1e-4 else hring((c[0], c[1], z), rx * r, ry * r, n, phase, sq, mul(j) if callable(mul) else mul))
    return skin(p, rings, rect, cap0=cap0, cap1=cap1)


def disc(p, c, r, normal=(0, -1, 0), n=6, rect=FULL, ry=None, up=(0, 0, 1), phase=.5):
    """A flat n-gon facing `normal` (an eye, a button, a lens, a coin face); its picture is the rect seen square-on."""
    nr = Vector(normal).normalized(); ref = Vector(up)
    if abs(nr.dot(ref)) > .95: ref = Vector((0, 1, 0))
    ax = ref.cross(nr).normalized(); ay = nr.cross(ax); ry = r if ry is None else ry; pts = []; uvs = []
    for k in range(n):
        a = 2 * math.pi * (k + phase) / n; pts.append(Vector(c) + ax * r * math.sin(a) + ay * ry * math.cos(a)); uvs.append(uvmap(rect, .5 + .5 * math.sin(a), .5 + .5 * math.cos(a)))
    p.face(pts, uvs); return pts


def eyes(P, parent, pts, r, normal=(0, -1, 0), name='glow_eyes', tint='#ffe040', pupil=None, n=6, ry=None, off=.012):
    """Flat eye discs just proud of the surface in one part (they read at any size, unlike painted eyes).
    pupil = (tint, share of r): a second part of darker discs on top."""
    e = P.part(name, Sheet(grad=.3, noise=.04).ell(.25, .55, .55, .85, .25), tint, parent=parent, island=(8, 8), edge=0)
    nr = Vector(normal).normalized()
    for c in pts:
        nn = Vector((nr.x * (1 if c[0] >= 0 else -1), nr.y, nr.z))
        disc(e, Vector(c), r, nn, n, ry=ry)
    if pupil:
        q = P.part('pupil', Sheet(grad=.2, noise=.04).ell(.2, .6, .45, .85, .3), pupil[0], parent=parent, island=(6, 6), edge=0)
        for c in pts:
            nn = Vector((nr.x * (1 if c[0] >= 0 else -1), nr.y, nr.z))
            disc(q, Vector(c) + nn * off, r * pupil[1], nn, n, ry=(ry * pupil[1] if ry else None))
    return e


LIGHT = Vector((-.35, -.55, .76)).normalized() if Kit else None


def lit(p, pts, centre, steps=5, rect=FULL, top=None, jit=0):
    """One polygon painted by where it FACES: the island (material 'ramp') is `steps` bands from dark to light and
    the polygon takes the band of its angle to the light, so every facet of a rock, gem or crystal has its own tone.
    centre: a point inside the model. top=(part, z): polygons facing up more than z go to that part (moss, snow)."""
    P = [Vector(q) for q in pts]; nrm = Vector()
    for a, b in zip(P, P[1:] + P[:1]): nrm += Vector(((a.y - b.y) * (a.z + b.z), (a.z - b.z) * (a.x + b.x), (a.x - b.x) * (a.y + b.y)))
    if nrm.length < 1e-10: return
    nrm.normalize()
    if nrm.dot(sum(P, Vector()) / len(P) - Vector(centre)) < 0: nrm = -nrm
    if top and nrm.z > top[1]: flat(top[0], P, FULL); return
    k = int((nrm.dot(LIGHT) * .5 + .5) * steps)
    if jit: m = sum(P, Vector()) / len(P); k += random.Random(round(m.x * 977 + m.y * 613 + m.z * 331, 3)).randint(-jit, jit)   # glitter: facets a step lighter or darker
    k = min(steps - 1, max(0, k))
    flat(p, P, sub(rect, (k + .15) / steps, .06, (k + .85) / steps, .94))


def lskin(p, rings, centre, steps=5, rect=FULL, cap0=False, cap1=False, top=None, jit=0):
    """skin() for faceted things: every polygon is painted by lit()."""
    R = [[Vector(q) for q in r] for r in rings]; n = max(len(r) for r in R)
    pt = lambda r, i: r[0] if len(r) == 1 else r[i % n]
    for A, B in zip(R, R[1:]):
        for i in range(n):
            f = []
            for q in (pt(A, i), pt(A, i + 1), pt(B, i + 1), pt(B, i)):
                if all((q - e).length > 1e-5 for e in f): f.append(q)
            if len(f) >= 3: lit(p, f, centre, steps, rect, top, jit)
    if cap0 and len(R[0]) > 2: lit(p, R[0], centre, steps, rect, top)
    if cap1 and len(R[-1]) > 2: lit(p, R[-1], centre, steps, rect, top)
    return R


def jring(c, rx, ry, n, rnd, jit=.2, zj=0.0, phase=.5):
    """an uneven horizontal ring (rocks, rubble): every corner pushed in or out and up or down a little"""
    return [q + Vector((0, 0, rnd.uniform(-zj, zj))) for q in hring(c, rx, ry, n, phase + rnd.uniform(-.2, .2), 1.0, [1 + rnd.uniform(-jit, jit) for _ in range(n)])]


def blade(p, base, tip, width, rect=FULL, facing=None, at=.45):
    """A flat pointed leaf / petal / grass blade: a kite from base to tip, widest at `at` of its length."""
    A, B = Vector(base), Vector(tip); d = B - A; f = Vector(facing) if facing else Vector((0, 0, 1))
    sd = d.cross(f); sd = (Vector((1, 0, 0)) if sd.length < 1e-5 else sd.normalized()) * width / 2; m = A + d * at
    p.face([A, m + sd, B, m - sd], [uvmap(rect, .5, 0), uvmap(rect, 1, at), uvmap(rect, .5, 1), uvmap(rect, 0, at)])


def masonry(S, a0, b0, a1, b1, cols, rows, seed=1, lo=.03, hi=.22, g=.07):
    """stone blocks in courses drawn on a Sheet in its own coordinates: every other course half a block along,
    each block its own tone, the sheet's base showing between them as mortar"""
    rnd = random.Random(seed); w = (a1 - a0) / cols; h = (b1 - b0) / rows
    for j in range(rows):
        for i in range(-1, cols + 1):
            x0 = max(a0, a0 + (i + (.5 if j % 2 else 0)) * w + w * g / 2); x1 = min(a1, a0 + (i + 1 + (.5 if j % 2 else 0)) * w - w * g / 2)
            if x1 - x0 > w * .15: S.rect(x0, b0 + j * h + h * g, x1, b0 + (j + 1) * h - h * g, rnd.uniform(lo, hi))
    return S


def boards(S, a0, b0, a1, b1, n, seed=1, vertical=True, val=-.28, tone=.1):
    """n planks side by side drawn on a Sheet: each its own tone, a dark joint between them"""
    rnd = random.Random(seed)
    for i in range(n):
        t0, t1 = i / n, (i + 1) / n
        if vertical: S.rect(a0 + (a1 - a0) * t0, b0, a0 + (a1 - a0) * t1, b1, rnd.uniform(-tone, tone))
        else: S.rect(a0, b0 + (b1 - b0) * t0, a1, b0 + (b1 - b0) * t1, rnd.uniform(-tone, tone))
    for i in range(1, n):
        t = i / n
        if vertical: S.line(a0 + (a1 - a0) * t, b0, a0 + (a1 - a0) * t, b1, val, 1)
        else: S.line(a0, b0 + (b1 - b0) * t, a1, b0 + (b1 - b0) * t, val, 1)
    return S


def pbox(p, lo, hi, rect=FULL, skip='', sides=None, top=None):
    """A box whose four walls and top each show the WHOLE rect (a plank face, a block). skip: walls to leave out, letters of 'frbl', and 't' for the top. No underside."""
    box(p, lo, hi, side=sides or rect, top=None if 't' in skip else (top or rect), each=True, skip=skip)


class RProp(CProp):
    def __init__(s, name, kind, tex=(64, 64), budget=(90, 170)):
        Prop.__init__(s, name, tex, budget); s.kind = kind

    def mirror(s, src, dst, parent=None):
        """a part mirrored across X that shares src's island (leg_FL -> leg_FR); its tint goes into the sidecar"""
        b = s.K.mirror(src, dst, parent); b.share = s.K.parts[src].share or src; s.tints[dst] = s.tints[src]; return b

    def humanoid(s, col, mats=None, **o):
        """creatures/_common.py humanoid() (16 shared parts, the caller adds `head` on `neck`), registered for the grey
        painter. col: part name without side -> tint ('skin' = fallback); mats: the same keys -> material or Sheet."""
        sys.path.insert(0, os.path.join(HERE, '..', 'creatures'))
        import _common as CR
        d = CR.humanoid(s.K, col, **o); mats = mats or {}
        for n, p in s.K.parts.items():
            k = n[:-2] if n[-2:] in ('_L', '_R') else n; s.tints[n] = col.get(k, col['skin']); p.color = '#bcbcbc'
            if not p.share: s.paint[n] = [[list(FULL), mats.get(k, mats.get('skin', Sheet(grad=.35, round_=.35, noise=.12))), {}]]
        return d

    def adopt(s, name, tint, mat):
        """register a part made straight on the kit (creatures/_common.py loincloth(), shoulder_pad()) for tint and paint"""
        p = s.K.parts[name]; p.color = '#bcbcbc'; s.tints[name] = tint
        if not p.share: s.paint[name] = [[list(FULL), mat, {}]]
        return p

    def scale(s, k):
        """scale the whole model about the origin (a humanoid built at the shared 1.55 m size, then made smaller or
        bigger); call it last, after every part is built"""
        for p in s.K.parts.values():
            p.verts = [v * k for v in p.verts]; p.pivot = p.pivot * k; p._key = {}

    def finish(s, describe, tags, solid=None, made_for='any level', tile=None, offcentre=False, rig=None, nose=False):
        K = s.K
        for p in K.parts.values():
            if p.island is None and not p.share and p.uv == 'tube':
                a = sum((p.verts[f[i]] - p.verts[f[0]]).cross(p.verts[f[i + 1]] - p.verts[f[0]]).length / 2 for f, _ in p.faces for i in range(1, len(f) - 1))
                e = max(math.sqrt(a) * 100 * p.density, 6); p.island = (e, e)
        for f in ('texture.png', 'islands.json'):
            if os.path.exists(os.path.join(s.out, f)): os.remove(os.path.join(s.out, f))  # fresh layout every build
        K.finish(render=False)
        spec = {n: [[r, 'sheet', dict(ops=m.ops, **m.kw, **kw)] if isinstance(m, Sheet) else [r, m, kw] for r, m, kw in L] for n, L in s.paint.items()}
        json.dump(spec, open(os.path.join(s.out, 'paint.json'), 'w'))
        subprocess.run(['python', os.path.join(HERE, '_rebuild_paint.py'), s.out], check=True)
        st = K.finish(); s.views()
        live = [n for n, p in K.parts.items() if p.faces]
        if rig == 'humanoid': assert all(n in live for n in HUMANOID), 'humanoid part missing: %s' % [n for n in HUMANOID if n not in live]
        assert all(n in s.tints for n in live), 'part without a tint: %s' % [n for n in live if n not in s.tints]
        xs = [v.x for p in K.parts.values() for v in p.verts]; ys = [v.y for p in K.parts.values() for v in p.verts]
        if tile: assert abs(min(xs) + tile / 2) < 1e-3 and abs(max(xs) - tile / 2) < 1e-3, 'does not tile at %s m: x %.3f..%.3f' % (tile, min(xs), max(xs))
        elif not offcentre: assert abs(min(xs) + max(xs)) < .12 * (max(xs) - min(xs)) + .02 and abs(min(ys) + max(ys)) < .12 * (max(ys) - min(ys)) + .02, 'origin is not at the centre of the footprint: x %.2f..%.2f y %.2f..%.2f' % (min(xs), max(xs), min(ys), max(ys))
        folder = FOLDER[s.kind]; dst = os.path.join(ROOT, 'assets', folder, s.name); os.makedirs(dst, exist_ok=True)
        shutil.copy(os.path.join(s.out, s.name + '.glb'), dst); shutil.copy(os.path.join(s.out, 'sheet.png'), dst)
        shutil.copy(os.path.join(s.out, 'texture.png'), os.path.join(dst, s.name + '_texture.png'))
        size = [round(st['width'], 2), round(st['height'], 2), round(st['depth'], 2)]
        scores = json.load(open(RSCORES)) if os.path.exists(RSCORES) else {}
        side = dict(name=s.name, kind=s.kind, path='res://assets/%s/%s/%s.glb' % (folder, s.name, s.name), describe=describe, tags=tags,
                    size=size, triangles=st['tris'], parts={n: s.tints[n] for n in live}, solid=(size if solid is True else solid or None))
        if s.kind in ('enemy', 'pickup'): side['rig'] = rig or 'none'
        side.update(score=scores.get(s.name, 0), made_for=made_for)
        json.dump(side, open(os.path.join(dst, s.name + '.json'), 'w'), indent=1)
        print('REBUILT', s.name, st['tris'], 'tris', 'in_budget' if st['in_budget'] else 'OUT OF BUDGET', size, flush=True)
        return st

    def views(s):
        """coloured renders for judging: every part's island multiplied by its default tint, as the game does"""
        import bpy
        import numpy as np
        sc = bpy.context.scene; cam = sc.camera; sc.display.shading.light = 'FLAT'; sc.display.shading.color_type = 'TEXTURE'
        ms = [o for o in sc.objects if o.type == 'MESH']
        for o in ms: o.hide_render = bool(o.modifiers)
        tn = next(n for n in bpy.data.materials[s.name + '_mat'].node_tree.nodes if n.type == 'TEX_IMAGE'); W, H = tn.image.size
        a = np.array(tn.image.pixels[:], dtype=np.float32).reshape(H, W, 4)
        for n, p in s.K.parts.items():
            if p.share or not p.faces: continue
            x0, y0, w, h = p.rect; c = [int(s.tints[n][i:i + 2], 16) / 255 for i in (1, 3, 5)]
            a[H - y0 - h:H - y0, x0:x0 + w, :3] = np.clip(a[H - y0 - h:H - y0, x0:x0 + w, :3] * 255 / 188 * np.array(c), 0, 1)
        ti = bpy.data.images.new('tinted', W, H, alpha=False); ti.pixels = a.ravel().tolist(); tn.image = ti
        pts = [o.matrix_world @ v.co for o in ms if not o.modifiers for v in o.data.vertices]
        lo = Vector([min(q[i] for q in pts) for i in range(3)]); hi = Vector([max(q[i] for q in pts) for i in range(3)])
        c = (lo + hi) / 2; r = (hi - lo).length / 2; sc.render.resolution_x = sc.render.resolution_y = 400
        for name, yaw, pitch in (('c_front', 0, .08), ('c_side', 90, .08), ('hero', -35, .45), ('c_back', 150, .3), ('top', 0, 1.45)):
            yaw = math.radians(yaw); d = Vector((math.sin(yaw) * math.cos(pitch), -math.cos(yaw) * math.cos(pitch), math.sin(pitch)))
            cam.location = c + d * r * 4; cam.rotation_euler = (c - cam.location).to_track_quat('-Z', 'Y').to_euler()
            cam.data.ortho_scale = r * 2.1; cam.data.clip_end = r * 10
            sc.render.filepath = os.path.join(s.out, 'renders', name + '.png'); bpy.ops.render.render(write_still=True)


def write_scores():
    """python _rebuild_common.py : write the scores from _rebuild_scores.json into the sidecars"""
    for n, sc in json.load(open(RSCORES)).items():
        for folder in FOLDER.values():
            f = os.path.join(ROOT, 'assets', folder, n, n + '.json')
            if os.path.exists(f): d = json.load(open(f)); d['score'] = sc; json.dump(d, open(f, 'w'), indent=1)


if __name__ == '__main__': write_scores()

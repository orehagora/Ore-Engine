# Helpers for the CITY and RACING pack. Builds on _level_common.py (same ring / skin / box helpers, imported, not
# changed) and adds: a Prop that writes to assets/props or assets/level, drawn grey panels (Sheet -> the 'sheet'
# material of _city_paint.py), spinning wheels, and a whole four-wheel vehicle from a list of cross-sections.
#   from _city_common import *
#   P = CProp('mailbox', tex=(64, 64), budget=(90, 170))
#   S = Sheet((x0, z0, x1, z1)); S.rect(...); b = P.part('body', S, '#2a4a9a')      # paint in real metres
#   P.finish(describe=..., tags=[...], kind='prop')
# VEHICLES face +Y in Blender (= -Z, forward, in Godot): the kit's 'front' render shows their REAR, 'hero' their nose.
from _level_common import *
SCORES = os.path.join(HERE, '_city_scores.json')


class Sheet:
    """Paint commands in real coordinates over bounds (a0, b0, a1, b1); see _city_paint.py for the commands."""
    def __init__(s, bounds=FULL, grad=.25, noise=.08, **kw): s.b = bounds; s.ops = []; s.kw = dict(grad=grad, noise=noise, **kw)
    def u(s, a): return (a - s.b[0]) / (s.b[2] - s.b[0])
    def v(s, b): return (b - s.b[1]) / (s.b[3] - s.b[1])
    def rect(s, a0, b0, a1, b1, val, hi=0): s.ops.append(['r', s.u(a0), s.v(b0), s.u(a1), s.v(b1), val, hi]); return s
    def outline(s, a0, b0, a1, b1, val, w=1.0): s.ops.append(['o', s.u(a0), s.v(b0), s.u(a1), s.v(b1), val, w]); return s
    def line(s, a0, b0, a1, b1, val, w=1.0): s.ops.append(['l', s.u(a0), s.v(b0), s.u(a1), s.v(b1), val, w]); return s
    def ell(s, a0, b0, a1, b1, val): s.ops.append(['e', s.u(a0), s.v(b0), s.u(a1), s.v(b1), val]); return s
    def poly(s, pts, val): s.ops.append(['p', [[s.u(a), s.v(b)] for a, b in pts], val]); return s
    def grid(s, a0, b0, a1, b1, cols, rows, val, fx=.7, fy=.7, hi=0): s.ops.append(['g', s.u(a0), s.v(b0), s.u(a1), s.v(b1), cols, rows, val, fx, fy, hi]); return s
    def check(s, a0, b0, a1, b1, cols, rows, val=.3): s.ops.append(['c', s.u(a0), s.v(b0), s.u(a1), s.v(b1), cols, rows, val]); return s


def glass_sheet(): return Sheet(grad=.4, noise=.05).poly([(.12, 0), (.34, 0), (.8, 1), (.58, 1)], .2).outline(0, 0, 1, 1, -.3, 1)
def lens_sheet(cols=3): return Sheet(grad=.2, noise=.04).grid(0, 0, 1, 1, cols, 1, .18, .7, .8).outline(0, 0, 1, 1, -.3, 1)


class CProp(Prop):
    def part(s, name, mat, tint, pivot=(0, 0, 0), parent=None, island=None, density=1.0, share=None, **kw):
        p = s.K.part(name, parent, pivot, island=island, uv='tube', color='#bcbcbc', density=density, share=share)
        if not share: s.paint[name] = [[list(FULL), mat, kw]]
        s.tints[name] = tint; return p

    def finish(s, describe, tags, solid=True, made_for='city and racing levels', tile=None, offcentre=False, kind='prop', nose=False):
        K = s.K
        for p in K.parts.values():
            if p.island is None and not p.share:
                a = sum((p.verts[f[i]] - p.verts[f[0]]).cross(p.verts[f[i + 1]] - p.verts[f[0]]).length / 2 for f, _ in p.faces for i in range(1, len(f) - 1))
                e = max(math.sqrt(a) * 100 * p.density, 6); p.island = (e, e)
        for f in ('texture.png', 'islands.json'):
            if os.path.exists(os.path.join(s.out, f)): os.remove(os.path.join(s.out, f))  # fresh layout every build
        K.finish(render=False)
        spec = {n: [[r, 'sheet', dict(ops=m.ops, **m.kw, **kw)] if isinstance(m, Sheet) else [r, m, kw] for r, m, kw in L] for n, L in s.paint.items()}
        json.dump(spec, open(os.path.join(s.out, 'paint.json'), 'w'))
        subprocess.run(['python', os.path.join(HERE, '_city_paint.py'), s.out], check=True)
        st = K.finish(); s.hero(nose)
        xs = [v.x for p in K.parts.values() for v in p.verts]; ys = [v.y for p in K.parts.values() for v in p.verts]
        if tile: assert abs(min(xs) + tile / 2) < 1e-3 and abs(max(xs) - tile / 2) < 1e-3, 'does not tile at %s m: x %.3f..%.3f' % (tile, min(xs), max(xs))
        elif not offcentre: assert abs(min(xs) + max(xs)) < .12 * (max(xs) - min(xs)) + .02 and abs(min(ys) + max(ys)) < .12 * (max(ys) - min(ys)) + .02, 'origin is not at the centre of the footprint: x %.2f..%.2f y %.2f..%.2f' % (min(xs), max(xs), min(ys), max(ys))
        folder = 'level' if kind == 'level_piece' else 'props'
        dst = os.path.join(ROOT, 'assets', folder, s.name); os.makedirs(dst, exist_ok=True)
        shutil.copy(os.path.join(s.out, s.name + '.glb'), dst); shutil.copy(os.path.join(s.out, 'sheet.png'), dst)
        size = [round(st['width'], 2), round(st['height'], 2), round(st['depth'], 2)]
        scores = json.load(open(SCORES)) if os.path.exists(SCORES) else {}
        side = dict(name=s.name, kind=kind, path='res://assets/%s/%s/%s.glb' % (folder, s.name, s.name), describe=describe, tags=tags,
                    size=size, triangles=st['tris'], parts={n: t for n, t in s.tints.items() if K.parts[n].faces}, solid=(size if solid is True else solid or None),
                    score=scores.get(s.name, 0), made_for=made_for)
        json.dump(side, open(os.path.join(dst, s.name + '.json'), 'w'), indent=1)
        print('LEVELPROP', s.name, st['tris'], 'tris', 'in_budget' if st['in_budget'] else 'OUT OF BUDGET', size, flush=True)
        return st

    def hero(s, nose):
        """two more renders for judging: 'hero' (three-quarter from above, at the nose of a vehicle) and 'top'"""
        import bpy
        sc = bpy.context.scene; cam = sc.camera; sc.display.shading.light = 'FLAT'; sc.display.shading.color_type = 'TEXTURE'
        ms = [o for o in sc.objects if o.type == 'MESH']
        for o in ms: o.hide_render = bool(o.modifiers)
        import numpy as np   # tint every part's island with its default colour, as the game does, for these two renders only
        tn = next(n for n in bpy.data.materials[s.name + '_mat'].node_tree.nodes if n.type == 'TEX_IMAGE'); W, H = tn.image.size
        a = np.array(tn.image.pixels[:], dtype=np.float32).reshape(H, W, 4)
        for n, p in s.K.parts.items():
            if p.share: continue
            x0, y0, w, h = p.rect; c = [int(s.tints[n][i:i + 2], 16) / 255 for i in (1, 3, 5)]
            a[H - y0 - h:H - y0, x0:x0 + w, :3] = np.clip(a[H - y0 - h:H - y0, x0:x0 + w, :3] * 255 / 188 * np.array(c), 0, 1)
        ti = bpy.data.images.new('tinted', W, H, alpha=False); ti.pixels = a.ravel().tolist(); tn.image = ti
        pts = [o.matrix_world @ v.co for o in ms if not o.modifiers for v in o.data.vertices]
        lo = Vector([min(q[i] for q in pts) for i in range(3)]); hi = Vector([max(q[i] for q in pts) for i in range(3)])
        c = (lo + hi) / 2; r = (hi - lo).length / 2; sc.render.resolution_x = sc.render.resolution_y = 480
        for name, yaw, pitch in (('hero', math.radians(215 if nose else -35), .45), ('top', 0, 1.45)):
            d = Vector((math.sin(yaw) * math.cos(pitch), -math.cos(yaw) * math.cos(pitch), math.sin(pitch)))
            cam.location = c + d * r * 4; cam.rotation_euler = (c - cam.location).to_track_quat('-Z', 'Y').to_euler()
            cam.data.ortho_scale = r * 2.1; cam.data.clip_end = r * 10
            sc.render.filepath = os.path.join(s.out, 'renders', name + '.png'); bpy.ops.render.render(write_still=True)


def yring(y, c, rx, rz=None, n=8, phase=.5, sq=1.0):
    """A ring standing in the XZ plane at y, round c=(x, z). Corner 0 is at the bottom, the middle corner at the top."""
    rz = rx if rz is None else rz
    return [Vector((c[0] + rx * math.copysign(abs(math.sin(a)) ** sq, math.sin(a)), y, c[1] - rz * math.copysign(abs(math.cos(a)) ** sq, math.cos(a)))) for a in (2 * math.pi * (k + phase) / n for k in range(n))]


def pane(p, f, rect=FULL, u0=.08, v0=.1, u1=.92, v1=.9, off=.015, centre=None):
    """A flat panel standing just proud of a quad f (bottom-left, bottom-right, top-right, top-left): windows on a
    cabin, a door panel, a sign. centre: a point inside the model, so the panel goes outwards."""
    BL, BR, TR, TL = [Vector(q) for q in f]
    bi = lambda u, v: (BL * (1 - u) + BR * u) * (1 - v) + (TL * (1 - u) + TR * u) * v
    n = (BR - BL).cross(TL - BL).normalized()
    if centre is not None and n.dot((BL + TR) / 2 - Vector(centre)) < 0: n = -n
    q = [bi(u0, v0) + n * off, bi(u1, v0) + n * off, bi(u1, v1) + n * off, bi(u0, v1) + n * off]; quad(p, q, rect); return q


def wheel(P, name, x, y, r, t=.2, n=10, owner=None, inner=True, tint='#6a6a70', spokes=5):
    """A wheel in the YZ plane, its own part with the pivot on the axle (the game spins it about X).
    The first wheel owns the picture (face + tread strip); the others pass owner=<its name> and share it."""
    FACE, TREAD = (0, 0, 1, .8), (0, .8, 1, 1)
    if owner is None:
        p = P.part(name, 'tyre', tint, pivot=(x, y, r), island=(40, 50), spokes=spokes, edge=0); P.paint[name][0][0] = list(FACE)
        P.area(name, TREAD, Sheet(grad=.1, noise=.1).grid(0, 0, 1, 1, n, 1, -.25, .45, 1))
    else: p = P.part(name, None, tint, pivot=(x, y, r), share=owner)
    sg = 1 if x >= 0 else -1; an = [2 * math.pi * k / n for k in range(n)]
    ring = lambda xx: [Vector((xx, y + r * math.sin(a), r + r * math.cos(a))) for a in an]
    A, B = ring(x + sg * t / 2), ring(x - sg * t / 2); uvs = [uvmap(FACE, .5 + .5 * math.sin(a), .5 + .5 * math.cos(a)) for a in an]
    p.face(A, uvs)
    if inner: p.face(B, uvs)
    skin(p, [A, B], TREAD, vs=[0, 1]); return p


def wheels4(P, wx, wy, r, t=.2, n=10, inner=True, tint='#6a6a70', spokes=5):
    """four wheels: wy = (rear y, front y)"""
    for nm, x, y in (('wheel_FL', -wx, wy[1]), ('wheel_FR', wx, wy[1]), ('wheel_RL', -wx, wy[0]), ('wheel_RR', wx, wy[0])):
        wheel(P, nm, x, y, r, t, n, None if nm == 'wheel_FL' else 'wheel_FL', inner, tint, spokes)


CAR = dict(SIDE=(0, 0, 1, .36), TOP=(0, .36, 1, .74), FRONT=(0, .74, .3, 1), REAR=(.3, .74, .6, 1), ROOF=(.6, .74, .9, 1), PLAIN=(.9, .74, 1, 1))


def carbody(p, st, R=CAR):
    """The lower body from cross-sections, rear (-Y) to nose (+Y): (y, z bottom, z shoulder, z top, half width, half
    width of the top). Sides are painted from the side, the top from above, the two ends square-on.
    Returns the painting bounds of side (y, z), top (y, x) and end (x, z)."""
    y0, y1 = st[0][0], st[-1][0]; W = max(s[4] for s in st); H = max(s[3] for s in st)
    rings = [[Vector((x, y, z)) for x, z in ((-w + .04, z0), (w - .04, z0), (w, zs), (wt, zt), (-wt, zt), (-w, zs))] for y, z0, zs, zt, w, wt in st]
    for A, B in zip(rings, rings[1:]):
        for i in range(6):
            f = [A[i], A[(i + 1) % 6], B[(i + 1) % 6], B[i]]
            if i in (1, 5): proj(p, f, R['SIDE'], (y0, 0, y1, H), (1, 2))
            else: proj(p, f, R['TOP'], (y0, -W, y1, W), (1, 0))
    proj(p, rings[0], R['REAR'], (-W, 0, W, H), (0, 2)); proj(p, rings[-1], R['FRONT'], (-W, 0, W, H), (0, 2))
    return dict(side=(y0, 0, y1, H), top=(y0, -W, y1, W), end=(-W, 0, W, H))


def cabin(pb, pg, base, top, R=CAR, sides=((.06, .47), (.53, .94)), front=True, rear=True, roof=None, vin=(.12, .88)):
    """The greenhouse: base = (y rear, y front, z, half width), top the same for the roof. The walls and roof are body
    (pillars), the windows are panes of the glass part pg just proud of them. sides: the side windows as (from, to)
    shares of the wall, rear to front. roof: another part for the roof (two-tone cars)."""
    (a0, a1, zb, wb), (b0, b1, zt, wt) = base, top; c = ((a0 + a1) / 2, zb)
    lo = [Vector(q) for q in ((-wb, a0, zb), (wb, a0, zb), (wb, a1, zb), (-wb, a1, zb))]; hi = [Vector(q) for q in ((-wt, b0, zt), (wt, b0, zt), (wt, b1, zt), (-wt, b1, zt))]
    cen = (0, (a0 + a1) / 2, zb)
    for i, nm in enumerate(('rear', 'R', 'front', 'L')):
        f = [lo[i], lo[(i + 1) % 4], hi[(i + 1) % 4], hi[i]]; quad(pb, f, R['PLAIN'])
        if nm in ('R', 'L'):
            for u0, u1 in sides:
                if nm == 'L': u0, u1 = 1 - u1, 1 - u0
                pane(pg, f, FULL, u0, vin[0], u1, vin[1], centre=cen)
        elif (nm == 'front' and front) or (nm == 'rear' and rear): pane(pg, f, FULL, .07, vin[0], .93, vin[1], centre=cen)
    proj(roof or pb, hi, R['ROOF'], (b0, -wt, b1, wt), (1, 0))
    return lo, hi


def car(P, st, cab, wx, wy, wr, tint, wt=.22, doors=(), grille=True, plate=True, glass='#27303a', sides=((.06, .47), (.53, .94)),
        rear_glass=True, roof=None, lights=True, bumpers=True, mirrors=True, handles=True, spokes=5, vin=(.12, .88), head_z=None, tail_z=None, arches=True, wn=10):
    """A whole four-wheel road vehicle. st: carbody stations; cab: (base, top) for cabin() or None; wx: wheel centre x;
    wy: (rear axle y, front axle y); wr: wheel radius; doors: y of the door seams; grille: (half width, z0, z1).
    Returns the parts and the Sheets (side, top, front, rear, roof) so the caller can draw more on them."""
    b = P.part('body', 'sheet', tint, island=(110, 100), grad=.2); g = P.part('glass', glass_sheet(), glass, island=(30, 20))
    B = carbody(b, st); y0, y1 = st[0][0], st[-1][0]; W = B['end'][2]; H = B['end'][3]
    zs = sum(s[2] for s in st) / len(st); z0 = min(s[1] for s in st)
    S = dict(side=Sheet(B['side'], grad=.3), top=Sheet(B['top'], grad=.0, round_=.12), front=Sheet(B['end'], grad=.3), rear=Sheet(B['end'], grad=.3))
    for k, r in (('side', 'SIDE'), ('top', 'TOP'), ('front', 'FRONT'), ('rear', 'REAR')): P.area('body', CAR[r], S[k])
    sd = S['side']; sd.rect(y0, 0, y1, z0 + .1, -.22); sd.line(y0, zs - .04, y1, zs - .04, .16, 1)       # sill, shoulder highlight
    for y in (wy if arches else ()): sd.ell(y - wr * 1.25, -wr * .3, y + wr * 1.25, wr * 2.3, -.42)                            # wheel arches
    for y in doors:
        sd.line(y, z0 + .1, y, zs + .1, -.26, 1)
    if handles:
        for a, c in zip(doors, doors[1:]): sd.rect(c - .26, zs - .16, c - .08, zs - .11, -.3)
    if cab:
        lo, hi = cabin(b, g, cab[0], cab[1], sides=sides, rear=rear_glass, roof=roof, vin=vin)
        S['roof'] = Sheet((cab[1][0], -cab[1][3], cab[1][1], cab[1][3]), grad=0, round_=.14); P.area('body', CAR['ROOF'], S['roof'])
        S['top'].line(cab[0][1] + .06, -W, cab[0][1] + .06, W, -.22, 1)                                    # bonnet seam
        S['top'].line(cab[0][0] - .06, -W, cab[0][0] - .06, W, -.2, 1)                                     # boot seam
    P.area('body', CAR['PLAIN'], Sheet(grad=.2))
    f = S['front']
    if grille:
        gw, g0, g1 = grille if grille is not True else (st[-1][4] * .42, st[-1][2] - .15, st[-1][2] - .02)
        f.rect(-gw, g0, gw, g1, -.42); f.grid(-gw, g0, gw, g1, 5, 1, -.15, .5, .8)
    if plate: f.rect(-.24, z0 + .04, .24, z0 + .16, .25); S['rear'].rect(-.24, z0 + .1, .24, z0 + .22, .25)
    S['rear'].line(-W, zs - .02, W, zs - .02, -.22, 1)
    wheels4(P, wx, wy, wr, wt, n=wn, spokes=spokes)
    zf, zr = st[-1], st[0]
    if lights:
        hl = P.part('glow_head', lens_sheet(2), '#fff3c0', island=(16, 8)); tl = P.part('glow_tail', lens_sheet(3), '#e02a1c', island=(16, 8))
        for sg in (-1, 1):
            w = zf[4]; z = head_z or zf[2]; quad(hl, [(sg * w * .5, y1 + .015, z - .16), (sg * w * .93, y1 + .015, z - .16), (sg * w * .93, y1 + .015, z + .0), (sg * w * .5, y1 + .015, z + .0)])
            w = zr[4]; z = tail_z or zr[2]; quad(tl, [(sg * w * .45, y0 - .015, z - .14), (sg * w * .95, y0 - .015, z - .14), (sg * w * .95, y0 - .015, z + .0), (sg * w * .45, y0 - .015, z + .0)])
    t = None
    if bumpers or mirrors:
        t = P.part('trim', 'metal', '#2a2c30', island=(30, 12), streak=.2)
        if bumpers:
            beam(t, (-zf[4] - .03, y1 - .02, zf[1] + .08), (zf[4] + .03, y1 - .02, zf[1] + .08), .16, .16)
            beam(t, (-zr[4] - .03, y0 + .02, zr[1] + .08), (zr[4] + .03, y0 + .02, zr[1] + .08), .16, .16)
        if mirrors and cab:
            for sg in (-1, 1): beam(t, (sg * (cab[0][3] + .02), cab[0][1] - .12, cab[0][2] + .1), (sg * (cab[0][3] + .24), cab[0][1] - .16, cab[0][2] + .12), .07, .12)
    return dict(body=b, glass=g, trim=t, S=S, B=B)


def write_scores():
    """python _city_common.py : write the scores from _city_scores.json into the sidecars"""
    for n, sc in json.load(open(SCORES)).items():
        for folder in ('props', 'level'):
            f = os.path.join(ROOT, 'assets', folder, n, n + '.json')
            if os.path.exists(f): d = json.load(open(f)); d['score'] = sc; json.dump(d, open(f, 'w'), indent=1)


if __name__ == '__main__': write_scores()

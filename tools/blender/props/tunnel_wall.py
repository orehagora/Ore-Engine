# Tunnel wall: a tiling 6 m section of a deep chasm or canyon wall: a crumbly rock face in jutting horizontal
# strata with three round tunnel mouths of different sizes (a big one low left, a middle one high right over a jutting
# ledge, a small one low right) that really go back into the rock, darkening to a closed end.
# Built with Blender's own tools (owner rule, level-art.md): a jittered rock slab, a ledge unioned on, jagged tunnel
# prisms cut out with an exact boolean, then every face fed to the kit and painted by the way it faces the light.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
import bpy, bmesh
P = EProp('tunnel_wall', 'level_piece', tex=(128, 128), budget=(200, 1000))
TW, TH, BACK, COLS = 6.0, 5.0, 2.95, 6
ZB = [0, 1.0, 2.0, 2.9, 3.95, 5.0]   # layer bottoms; each layer: a shadow notch at its foot, a near-upright face, a lit shelf on top
NS = len(ZB) - 1; ROWS = 3 * NS - 1
rnd = random.Random(11)
LAY = [(rnd.uniform(-.15, .15), rnd.uniform(.1, .22)) for _ in range(NS)]                  # each layer's set-back and how far it juts
EXL = [rnd.uniform(-.35, .35) for _ in range(NS)]
EX = [EXL[j // 3] + rnd.uniform(-.08, .08) for j in range(ROWS + 1)]
# the two ends are the SAME broken profile 6 m apart (x = -3 + EX and 3 + EX), so neighbours interlock like puzzle edges
EDY = [rnd.uniform(-.06, .06) for _ in range(ROWS + 1)]


def row_z(j):
    st, k = divmod(j, 3)
    return TH if j == ROWS else (ZB[st] + (.08 if st else 0), ZB[st] + .3, ZB[st + 1])[k]


def end_x(z, sgn):
    """x of the left (-1) or right (+1) end at height z: straight between the end rows"""
    for j in range(ROWS):
        z0, z1 = row_z(j), row_z(j + 1)
        if z0 - 1e-6 <= z <= z1 + 1e-6: t = (z - z0) / ((z1 - z0) or 1); return sgn * TW / 2 + EX[j] + (EX[j + 1] - EX[j]) * t
    return sgn * TW / 2 + EX[-1]


def on_end(co): return any(abs(co.x - end_x(co.z, sg)) < 1e-2 for sg in (-1, 1))


def solid(name, verts, faces):
    me = bpy.data.meshes.new(name); me.from_pydata([tuple(v) for v in verts], [], faces); me.update()
    bm = bmesh.new(); bm.from_mesh(me); bmesh.ops.recalc_face_normals(bm, faces=bm.faces); bm.to_mesh(me); bm.free()
    ob = bpy.data.objects.new(name, me); bpy.context.scene.collection.objects.link(ob); return ob


# the slab: stepped layers on the front, a flat back
V = []; F = []
idx = lambda i, j, b: b * (COLS + 1) * (ROWS + 1) + j * (COLS + 1) + i
for b in (0, 1):
    for j in range(ROWS + 1):
        st, k = divmod(j, 3); z0 = row_z(j); back_, jut = LAY[min(st, NS - 1)]
        for i in range(COLS + 1):
            edge = i in (0, COLS); x = (-TW / 2 if i == 0 else TW / 2) + EX[j] if edge else -TW / 2 + TW * i / COLS
            if b: V.append(Vector((x, BACK, z0 if edge or j in (0, ROWS) else z0))); continue
            out = (-.08, jut, jut * .85)[k] if j < ROWS else jut * .85      # notch sits back, then the face juts out
            if edge: V.append(Vector((x, back_ + EDY[j] - out, z0))); continue
            dz = (rnd.uniform(0, .04), rnd.uniform(-.1, .12), rnd.uniform(-.3, 0))[k] if 0 < j < ROWS else 0   # rows never cross
            V.append(Vector((x + rnd.uniform(-.2, .2), back_ + rnd.uniform(-.15, .15) - out * rnd.uniform(.2, 2.0), z0 + dz)))   # blocks jut unevenly
for j in range(ROWS):
    for i in range(COLS):
        F.append([idx(i, j, 0), idx(i + 1, j, 0), idx(i + 1, j + 1, 0), idx(i, j + 1, 0)])
        F.append([idx(i, j, 1), idx(i, j + 1, 1), idx(i + 1, j + 1, 1), idx(i + 1, j, 1)])
for j in range(ROWS):
    F.append([idx(0, j, 0), idx(0, j + 1, 0), idx(0, j + 1, 1), idx(0, j, 1)])
    F.append([idx(COLS, j, 0), idx(COLS, j, 1), idx(COLS, j + 1, 1), idx(COLS, j + 1, 0)])
for i in range(COLS):
    F.append([idx(i, 0, 0), idx(i, 0, 1), idx(i + 1, 0, 1), idx(i + 1, 0, 0)])
    F.append([idx(i, ROWS, 0), idx(i + 1, ROWS, 0), idx(i + 1, ROWS, 1), idx(i, ROWS, 1)])
slab_ob = solid('slab', V, F)


def prism(name, rings):
    """closed solid from rings of equal count"""
    n = len(rings[0]); V = [q for r in rings for q in r]; F = []
    for j in range(len(rings) - 1):
        for k in range(n): F.append([j * n + k, j * n + (k + 1) % n, (j + 1) * n + (k + 1) % n, (j + 1) * n + k])
    F.append(list(range(n))[::-1]); F.append([(len(rings) - 1) * n + k for k in range(n)])
    return solid(name, V, F)


# the ledge under the high tunnel, unioned on: an uneven slab jutting out of the face
L = [Vector(q) for q in ((.3, -1.0, 2.1), (1.0, -1.35, 2.05), (1.8, -1.2, 2.12), (2.5, -1.1, 2.05), (2.55, .6, 2.05), (.25, .6, 2.1))]
ledge = prism('ledge', [[q + Vector((0, 0, 0)) for q in L], [q + Vector((rnd.uniform(-.1, .1), rnd.uniform(-.12, .05), .42)) for q in L]])


def tunnel(cx, cz, r, n=8):
    """a jagged round tunnel along +Y with a flat floor, narrowing to a closed end 2.6 m in"""
    m = [1 + rnd.uniform(-.12, .12) for _ in range(n)]; rings = []
    for y, k in ((-1.6, 1.2), (.05, 1.0), (1.3, .78), (2.6, .5)):
        ring = []
        for a in range(n):
            t = 2 * math.pi * (a + .5) / n; x = cx + r * k * m[a] * math.sin(t); z = cz - r * k * m[a] * math.cos(t)
            ring.append(Vector((x, y + rnd.uniform(-.1, .1), max(z, cz - r * .62))))
        rings.append(ring)
    return prism('t%.1f' % cx, rings)


def lip(cx, cz, r, n=9):
    """a thick rock rim round a mouth, unioned on before the tunnel is cut: rings outer-back, crest, inner, joined round"""
    m = [1 + rnd.uniform(-.18, .18) for _ in range(n)]; rings = []; broken = [rnd.random() < .35 for _ in range(n)]
    sc = min(1, (2.55 - abs(cx)) / (r * 1.6 * 1.18))   # shrink the rim to stay inside the tile (clamping x made overlapping faces and broke the boolean)
    for y, k in ((.25, max(1.6 * sc, 1.3 * sc + .15)), (-.55, 1.3 * sc), (.25, min(.9, 1.3 * sc - .15))):
        rings.append([Vector((cx + r * k * m[a] * math.sin(2 * math.pi * (a + .5) / n), y + rnd.uniform(-.16, .12) + (.35 if broken[a] and y < 0 else 0),   # broken: some crest stones sit back

                              max(cz - r * k * m[a] * math.cos(2 * math.pi * (a + .5) / n), .02))) for a in range(n)])
    V = [q for ring in rings for q in ring]; F = []
    for j in range(3):
        for a in range(n): F.append([j * n + a, j * n + (a + 1) % n, (j + 1) % 3 * n + (a + 1) % n, (j + 1) % 3 * n + a])
    return solid('lip%.1f' % cx, V, F)


T = [(-.95, 1.45, 1.2, 8), (1.5, 3.4, .9, 7), (2.0, .66, .5, 6)]
cutters = [tunnel(*t) for t in T]
bpy.context.view_layer.objects.active = slab_ob


def boolean(op, ob):
    """apply one exact boolean at once, so a failing step shows instead of collapsing the whole chain"""
    md = slab_ob.modifiers.new(op, 'BOOLEAN'); md.operation = op; md.object = ob; md.solver = 'EXACT'
    n0 = len(slab_ob.data.polygons); keep = slab_ob.data.copy(); bpy.ops.object.modifier_apply(modifier=md.name)
    if len(slab_ob.data.polygons) < n0 * .8:   # the exact solver sometimes collapses the whole mesh: undo that step
        slab_ob.data = keep; print('BOOL FAILED, skipped', op, ob.name, flush=True); assert op == 'UNION', 'a tunnel cut failed'; return False
    print('BOOL', op, ob.name, n0, '->', len(slab_ob.data.polygons), flush=True); return True


# cut first, then add the rims (rims added before the cut made the exact cut collapse to 2 faces)
for c in cutters: boolean('DIFFERENCE', c)
boolean('UNION', ledge)
for t in T:
    assert any(boolean('UNION', lip(*t)) for _ in range(5)), 'no rim would join'   # a failed rim is rebuilt with new random breaks
dg = bpy.context.evaluated_depsgraph_get()
bm = bmesh.new(); bm.from_object(slab_ob, dg)
for v in bm.verts:   # an uneven top edge, made after the boolean (a jittered top row before it broke the boolean)
    if v.co.z > TH - 1e-3 and v.co.y < 1.0 and not on_end(v.co): v.co.z -= rnd.uniform(.1, .7)
bmesh.ops.triangulate(bm, faces=bm.faces, quad_method='BEAUTY', ngon_method='BEAUTY')
bmesh.ops.dissolve_limit(bm, angle_limit=math.radians(2), verts=bm.verts, edges=bm.edges)   # merge coplanar triangles back into quads where flat
bm.normal_update()

rk = P.part('rock', 'ramp', '#5e463a', island=(110, 50), edge=0, base='facets', cells=5, lo=-.55, hi=.35)
sh = P.part('shelf', 'ramp', '#7a5e4a', island=(40, 20), edge=0, base='facets', cells=4, lo=-.2, hi=.2)
un = P.part('under', 'ramp', '#3c281c', island=(40, 20), edge=0, base='facets', cells=4, lo=-.3, hi=.1)
tn = P.part('tunnel', 'ramp', '#4e3628', island=(50, 30), edge=0, base='facets', cells=4, lo=-.5, hi=.15)
th = P.part('throat', 'ramp', '#2a1c14', island=(36, 22), edge=0, lo=-.5, hi=.05)
dp = P.part('deep', Sheet(grad=.5, noise=.05), '#140e0a', island=(20, 20))
STEPS = 5
for f in bm.faces:
    pts = [Vector(v.co) for v in f.verts]; c = sum(pts, Vector()) / len(pts); nr = f.normal
    if c.y > BACK - .01 and nr.y > .9: continue                                  # the back: never seen
    if all(on_end(v.co) for v in f.verts) and abs(nr.x) > .3: continue           # open ends, so neighbours butt together without overlap
    if c.y > .3 and c.z < TH - .01 and any(abs(c.x - end_x(c.z, sg)) < .06 for sg in (-1, 1)): continue   # slivers the boolean left on the ends
    if c.z < 1e-3 and nr.z < -.9: continue                                       # the underside
    k = min(STEPS - 1, max(0, int((nr.dot(LIGHT) * .5 + .5) * STEPS)))
    band = sub(FULL, (k + .15) / STEPS, .06, (k + .85) / STEPS, .94)
    if c.y > 2.45: flat(dp, pts)                                                 # the closed far ends
    elif c.y > 1.3 and c.z < TH - .8: flat(th, pts, band)                        # the dark throat
    elif c.y > .45 and c.z < TH - .8: flat(tn, pts, band)                        # inside a tunnel
    elif nr.z > .55: flat(sh, pts, band)                                         # lit shelf tops
    elif nr.z < -.3: flat(un, pts, band)                                         # shadowed notches and undersides
    else: flat(rk, pts, band)
bm.free()
P.finish(describe='tunnel wall, tiling section of a deep chasm or canyon wall, crumbly rock face in stepped layers with lit shelves and shadowed notches, broken top and end outline, three round tunnel mouths of different sizes with raised broken rims and dark throats going deep into the rock, a jutting ledge under the high one',
         tags=['cliff', 'chasm', 'canyon', 'rock wall', 'cave', 'tunnel', 'burrow', 'cave mouth', 'desert', 'mine', 'tiling', 'wall', 'underground'],
         solid=None, made_for='desert canyons, chasms and cave levels: a wall to line a ravine; place copies every 6 m along X, the broken ends interlock')

# Judging sheets for the beast base and the terrain/nature set (a copy of props/_pf_sheet.py's method, not changed):
# reference left, our models right in the reference's grid and cell size, one shared camera, flat unlit, nearest-
# neighbour textures, each part's island tinted with its sidecar colour as the game does. '' leaves a cell empty.
#   python _beast_sheet.py tint <beasts|terrain>
#   blender -b --factory-startup --python _beast_sheet.py -- <beasts|terrain>
#   python _beast_sheet.py compose <beasts|terrain>      (library/pregen/sheets/beasts.png or terrain.png)
#   python _beast_sheet.py measure <beasts|terrain>      (mean colour of each cell's model, ours vs the reference)
import sys, os, json, math
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
# cell = the reference's cell; rows may have their own cell width (terrain: 5 across on top, 6 below)
SET = dict(beasts=dict(grid=[['horse', 'cow'], ['sheep', 'pig']], ref='beasts_ref.png', out='beasts.png', cw=[512, 512], ch=320, yaw=50, pitch=10, fill=.9),
           terrain=dict(grid=[['na_tree_round', 'tree_pine', 'na_tree_dead', 'na_rock_small', 'na_rock_large'],
                              ['na_rock_flat', 'na_bush', 'na_flowers', 'na_cliff', 'na_island', 'na_planet']],
                        ref='terrain_ref.png', boxes=[[0, 220, 420, 640, 830, 1100]], out='terrain.png', cw=[256, 213], ch=320, yaw=30, pitch=18, fill=.8))
YAW = dict(cow=44)
FILL = dict(na_rock_small=.5, na_rock_flat=.8, na_flowers=.7, na_bush=.8)   # the reference draws these smaller in their cells


def folder(n):
    for f in ('enemies', 'level', 'props'):
        if os.path.exists(os.path.join(ROOT, 'assets', f, n, n + '.json')): return f
    raise SystemExit('no model ' + n)


def names(k): return sorted({n for row in SET[k]['grid'] for n in row if n})


def tint(k):
    import numpy as np
    from PIL import Image
    for n in names(k):
        b = os.path.join(ROOT, 'assets', '_build', n); isl = json.load(open(os.path.join(b, 'islands.json')))
        parts = json.load(open(os.path.join(ROOT, 'assets', folder(n), n, n + '.json')))['parts']
        a = np.asarray(Image.open(os.path.join(b, 'texture.png')).convert('RGB')).astype(float)
        for e in isl['islands']:
            if e['shares'] or e['part'] not in parts: continue
            x, y, w, h = e['rect']; c = np.array([int(parts[e['part']][i:i + 2], 16) for i in (1, 3, 5)]) / 255
            a[y:y + h, x:x + w] = np.clip(a[y:y + h, x:x + w] / 188 * c * 255, 0, 255)
        Image.fromarray(a.astype(np.uint8)).save(os.path.join(b, 'tinted.png'))
    # fit: each model spans what the reference's item spans in its cell (width and height shares of the cell)
    S = SET[k]; ref = np.asarray(Image.open(os.path.join(ROOT, 'library', 'refs', S['ref'])).convert('RGB')).astype(float); bg = np.median(ref[:4].reshape(-1, 3), 0); fit = {}
    for j, row in enumerate(S['grid']):
        for i, n in enumerate(row):
            if not n: continue
            bx = S.get('boxes', []); x0, x1 = (bx[j][i], bx[j][i + 1]) if j < len(bx) else (i * S['cw'][j], (i + 1) * S['cw'][j])   # the top row is not on an even grid
            c = ref[j * S['ch']:(j + 1) * S['ch'], x0:x1]; m = np.abs(c - bg).sum(2) > 30
            ys, xs = np.nonzero(m); fit[n] = [(np.percentile(xs, 99.5) - np.percentile(xs, .5)) / S['cw'][j], (np.percentile(ys, 99.5) - np.percentile(ys, .5)) / S['ch']]
    os.makedirs(os.path.join(ROOT, 'assets', '_build', '_sheet_' + k), exist_ok=True)
    json.dump(dict(fit=fit, bg=[int(x) for x in bg]), open(os.path.join(ROOT, 'assets', '_build', '_sheet_' + k, 'fit.json'), 'w'))


def render(k):
    import bpy
    from mathutils import Vector
    S = SET[k]; out = os.path.join(ROOT, 'assets', '_build', '_sheet_' + k); os.makedirs(out, exist_ok=True)
    yaw, pitch = math.radians(S['yaw']), math.radians(S['pitch']); ch = S['ch']; FIT = json.load(open(os.path.join(out, 'fit.json')))['fit']
    for j, row in enumerate(S['grid']):
        cw = S['cw'][j]
        for n in row:
            if not n: continue
            bpy.ops.wm.read_factory_settings(use_empty=True); sc = bpy.context.scene
            sc.render.engine = 'BLENDER_WORKBENCH'; sc.display.shading.light = 'FLAT'; sc.display.shading.color_type = 'TEXTURE'
            sc.render.film_transparent = True; sc.render.resolution_x, sc.render.resolution_y = cw, ch; sc.view_settings.view_transform = 'Standard'
            bpy.ops.import_scene.gltf(filepath=os.path.join(ROOT, 'assets', folder(n), n, n + '.glb'))
            img = bpy.data.images.load(os.path.join(ROOT, 'assets', '_build', n, 'tinted.png'))
            for m in bpy.data.materials:
                if not m.use_nodes: continue
                for nd in m.node_tree.nodes:
                    if nd.type == 'TEX_IMAGE': nd.image = img; nd.interpolation = 'Closest'
            ms = [o for o in sc.objects if o.type == 'MESH']
            cd = bpy.data.cameras.new('cam'); cd.type = 'ORTHO'; cam = bpy.data.objects.new('cam', cd); sc.collection.objects.link(cam); sc.camera = cam
            yw = math.radians(YAW[n]) if n in YAW else yaw   # head turned more toward the viewer, as the reference stands them
            d = Vector((math.sin(yw) * math.cos(pitch), -math.cos(yw) * math.cos(pitch), math.sin(pitch)))
            pts = [o.matrix_world @ v.co for o in ms for v in o.data.vertices]
            lo = Vector([min(q[i] for q in pts) for i in range(3)]); hi = Vector([max(q[i] for q in pts) for i in range(3)]); c = (lo + hi) / 2; r = (hi - lo).length / 2
            cam.location = c + d * r * 6; cam.rotation_euler = (c - cam.location).to_track_quat('-Z', 'Y').to_euler(); bpy.context.view_layer.update()
            M = cam.matrix_world.inverted(); q = [M @ p for p in pts]
            w = max(p.x for p in q) - min(p.x for p in q); h = max(p.y for p in q) - min(p.y for p in q)
            fw, fh = FIT[n]; cd.ortho_scale = max(w / fw, h * cw / (ch * fh)) if cw >= ch else max(h / fh, w * ch / (cw * fw)); cd.clip_end = r * 20   # fit f of the cell
            cx = (max(p.x for p in q) + min(p.x for p in q)) / 2; cy = (max(p.y for p in q) + min(p.y for p in q)) / 2
            cam.location = cam.matrix_world @ Vector((cx, cy, 0))
            sc.render.filepath = os.path.join(out, n + '.png'); bpy.ops.render.render(write_still=True)


def _right(k):
    from PIL import Image
    S = SET[k]; g = S['grid']; W = max(len(r) * S['cw'][j] for j, r in enumerate(g)); right = Image.new('RGB', (W, len(g) * S['ch']), tuple(json.load(open(os.path.join(ROOT, 'assets', '_build', '_sheet_' + k, 'fit.json')))['bg']))
    for j, row in enumerate(g):
        for i, n in enumerate(row):
            if n: im = Image.open(os.path.join(ROOT, 'assets', '_build', '_sheet_' + k, n + '.png')).convert('RGBA'); right.paste(im, (i * S['cw'][j], j * S['ch']), im)
    return right


def compose(k):
    from PIL import Image, ImageDraw
    S = SET[k]; ref = Image.open(os.path.join(ROOT, 'library', 'refs', S['ref'])).convert('RGB'); right = _right(k)
    H = right.height; ref = ref.resize((round(ref.width * H / ref.height), H), Image.NEAREST)
    sheet = Image.new('RGB', (ref.width + right.width + 12, H + 22), (20, 20, 20)); sheet.paste(ref, (0, 22)); sheet.paste(right, (ref.width + 12, 22))
    d = ImageDraw.Draw(sheet); d.text((6, 5), 'reference', fill=(230, 230, 230)); d.text((ref.width + 18, 5), 'our models (same camera, flat, nearest)', fill=(230, 230, 230))
    dst = os.path.join(ROOT, 'library', 'pregen', 'sheets', S['out']); sheet.save(dst); print('SHEET', dst, sheet.size)


def measure(k):
    """mean colour of the non-background pixels in each cell: reference vs ours (for new tint = old x ref / ours)"""
    import numpy as np
    from PIL import Image
    S = SET[k]; ref = np.asarray(Image.open(os.path.join(ROOT, 'library', 'refs', S['ref'])).convert('RGB')).astype(float); ours = np.asarray(_right(k)).astype(float)
    bg = np.median(ref[:4].reshape(-1, 3), 0)
    for j, row in enumerate(S['grid']):
        for i, n in enumerate(row):
            if not n: continue
            x0, x1, y0, y1 = i * S['cw'][j], (i + 1) * S['cw'][j], j * S['ch'], (j + 1) * S['ch']
            m = []
            for a, b in ((ref, bg), (ours, bg)):
                c = a[y0:y1, x0:x1].reshape(-1, 3); c = c[np.abs(c - b).sum(1) > 30]; m.append(c.mean(0) if len(c) else np.zeros(3))
            print('%-14s ref %s ours %s ratio %s' % (n, m[0].astype(int), m[1].astype(int), np.round(m[0] / np.maximum(m[1], 1), 2)))


if __name__ == '__main__':
    a = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else sys.argv[1:]
    k = a[-1]
    if len(a) == 1: render(k)
    else: dict(tint=tint, compose=compose, measure=measure)[a[0]](k)

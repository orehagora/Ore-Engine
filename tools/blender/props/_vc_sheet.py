# Judging sheets for the rebuilt ground vehicles and the containers (vc_piece.py; copied from _bv_sheet.py): the
# reference on the left, our models on the right in the reference's grid and cell size, every model from the same
# three-quarter camera, flat unlit, nearest-neighbour textures, each part's island tinted with its sidecar colour.
#   python _vc_sheet.py tint <vehicles|containers>
#   blender -b --factory-startup --python _vc_sheet.py -- <vehicles|containers>
#   python _vc_sheet.py compose <vehicles|containers>   (library/pregen/sheets/vehicles.png or containers.png)
import sys, os, json, math
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
VE = [['v_car', 'go_kart', 'v_truck', 'v_van'], ['v_motorbike', 'car_buggy', 'cart', '']]
CO = [['c_chest', 'c_crate', 'c_barrel', 'c_sack'], ['c_jar', 'c_vase', 'c_locker', '']]
# cell = the reference's own cell (its size split by its grid); fill = share of the cell the model spans
SET = dict(containers=dict(grid=CO, ref='containers_ref.png', out='containers.png', bg=(128, 128, 130), cell=(276, 367), yaw=28, pitch=22, fill=.8),
           vehicles=dict(grid=VE, ref='vehicles_ref.png', out='vehicles.png', bg=(128, 128, 130), cell=(276, 367), yaw=206, pitch=28, fill=.9))
FILL = {}
YAW = dict(cart=116, v_motorbike=226)   # a model built facing another way than the set (the level-piece cart's shafts point along -X)


def folder(n):
    for f in ('props', 'level', 'pickups'):
        if os.path.exists(os.path.join(ROOT, 'assets', f, n, n + '.json')): return f
    raise SystemExit('no model ' + n)


def names(k): return sorted({n for row in SET[k]['grid'] for n in row if n})


def tint(k):
    import numpy as np
    from PIL import Image
    for n in names(k):
        b = os.path.join(ROOT, 'assets', '_build', n); isl = json.load(open(os.path.join(b, 'islands.json')))
        parts = json.load(open(os.path.join(ROOT, 'assets', folder(n), n, n + '.json')))['parts']
        t = os.path.join(b, 'texture.png'); t = t if os.path.exists(t) else os.path.join(b, n + '_texture.png')   # older builds (crate)
        a = np.asarray(Image.open(t).convert('RGB')).astype(float)
        for e in isl['islands']:
            if e.get('shares') or e['part'] not in parts: continue
            x, y, w, h = e['rect']; c = np.array([int(parts[e['part']][i:i + 2], 16) for i in (1, 3, 5)]) / 255
            a[y:y + h, x:x + w] = np.clip(a[y:y + h, x:x + w] / 188 * c * 255, 0, 255)
        Image.fromarray(a.astype(np.uint8)).save(os.path.join(b, 'tinted.png'))


def render(k):
    import bpy
    from mathutils import Vector
    S = SET[k]; out = os.path.join(ROOT, 'assets', '_build', '_sheet_' + k); os.makedirs(out, exist_ok=True)
    cw, ch = S['cell']
    only = os.environ.get('VC_ONLY', '').split(',') if os.environ.get('VC_ONLY') else None
    for n in names(k):
        if only and n not in only: continue
        yaw, pitch = math.radians(YAW.get(n, S['yaw'])), math.radians(S['pitch'])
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
        d = Vector((math.sin(yaw) * math.cos(pitch), -math.cos(yaw) * math.cos(pitch), math.sin(pitch)))
        pts = [o.matrix_world @ v.co for o in ms for v in o.data.vertices]
        lo = Vector([min(q[i] for q in pts) for i in range(3)]); hi = Vector([max(q[i] for q in pts) for i in range(3)]); c = (lo + hi) / 2; r = (hi - lo).length / 2
        cam.location = c + d * r * 6; cam.rotation_euler = (c - cam.location).to_track_quat('-Z', 'Y').to_euler(); bpy.context.view_layer.update()
        M = cam.matrix_world.inverted(); q = [M @ p for p in pts]
        w = max(p.x for p in q) - min(p.x for p in q); h = max(p.y for p in q) - min(p.y for p in q)
        f = FILL.get(n, S['fill']); vw = max(w, h * cw / ch) / f   # visible width: the tighter of width / height spans f of the cell
        cd.ortho_scale = vw if cw >= ch else vw * ch / cw   # ortho_scale is the longer render side
        cd.clip_end = r * 20
        cx = (max(p.x for p in q) + min(p.x for p in q)) / 2; cy = (max(p.y for p in q) + min(p.y for p in q)) / 2
        cam.location = cam.matrix_world @ Vector((cx, cy, 0))
        sc.render.filepath = os.path.join(out, n + '.png'); bpy.ops.render.render(write_still=True)


def compose(k):
    from PIL import Image, ImageDraw
    S = SET[k]; ref = Image.open(os.path.join(ROOT, 'library', 'refs', S['ref'])).convert('RGB'); g = S['grid']; rows, cols = len(g), len(g[0]); cw, ch = S['cell']
    right = Image.new('RGB', (cols * cw, rows * ch), S['bg'])
    for j, row in enumerate(g):
        for i, n in enumerate(row):
            if not n: continue
            im = Image.open(os.path.join(ROOT, 'assets', '_build', '_sheet_' + k, n + '.png')).convert('RGBA'); right.paste(im, (i * cw, j * ch), im)
    H = right.height; ref = ref.resize((round(ref.width * H / ref.height), H), Image.NEAREST)
    sheet = Image.new('RGB', (ref.width + right.width + 12, H + 22), (20, 20, 20)); sheet.paste(ref, (0, 22)); sheet.paste(right, (ref.width + 12, 22))
    d = ImageDraw.Draw(sheet); d.text((6, 5), 'reference', fill=(230, 230, 230)); d.text((ref.width + 18, 5), 'our models (same camera, flat, nearest)', fill=(230, 230, 230))
    dst = os.path.join(ROOT, 'library', 'pregen', 'sheets', S['out']); sheet.save(dst); print('SHEET', dst, sheet.size)


if __name__ == '__main__':
    a = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else sys.argv[1:]
    k = a[-1]
    if len(a) == 1: render(k)
    else: dict(tint=tint, compose=compose)[a[0]](k)

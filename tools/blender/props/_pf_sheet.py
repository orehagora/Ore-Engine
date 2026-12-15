# Judging sheets for the pickups and the furniture (copied from _kit_sheet.py, the level kit's sheet): the reference on
# the left, our models on the right in the reference's grid and cell size, every model from the same three-quarter
# camera, flat unlit, nearest-neighbour textures, each part's island tinted with its sidecar colour as the game does.
#   python _pf_sheet.py tint <pickups|furniture>
#   blender -b --factory-startup --python _pf_sheet.py -- <pickups|furniture>
#   python _pf_sheet.py compose <pickups|furniture>   (library/pregen/sheets/pickups.png or furniture.png)
import sys, os, json, math
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
PK = [['pk_coin', 'pk_gem', 'pk_key', 'pk_star'], ['pk_orb', 'pk_potion', 'pk_token', 'pk_badge']]
FU = [['fu_bed', 'fu_table', 'fu_chair', 'fu_sofa', 'fu_bookshelf'], ['fu_desk', 'fu_floor_lamp', 'fu_door', 'fu_window', 'fu_clock']]
# cell = the reference's own cell (1104 x 735 split by its grid); fill = share of the cell's short side the model spans
SET = dict(pickups=dict(grid=PK, ref='pickups_ref.png', out='pickups.png', bg=(50, 50, 52), cell=(276, 367), yaw=14, pitch=8, fill=.8, square=True),
           furniture=dict(grid=FU, ref='furniture_ref.png', out='furniture.png', bg=(128, 128, 130), cell=(220, 367), yaw=32, pitch=24, fill=.92))
FILL = dict(fu_clock=.8, fu_floor_lamp=1.0, fu_chair=.78)   # the reference draws these a little smaller or bigger in their cells


def folder(n):
    for f in ('pickups', 'props'):
        if os.path.exists(os.path.join(ROOT, 'assets', f, n, n + '.json')): return f
    raise SystemExit('no model ' + n)


def names(k): return sorted({n for row in SET[k]['grid'] for n in row})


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


def render(k):
    import bpy
    from mathutils import Vector
    S = SET[k]; out = os.path.join(ROOT, 'assets', '_build', '_sheet_' + k); os.makedirs(out, exist_ok=True)
    yaw, pitch = math.radians(S['yaw']), math.radians(S['pitch']); cw, ch = S['cell']
    for n in names(k):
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
        # fit by the model's projected extent so nothing touches the cell edge: width against cw, height against ch
        M = cam.matrix_world.inverted(); q = [M @ p for p in pts]
        w = max(p.x for p in q) - min(p.x for p in q); h = max(p.y for p in q) - min(p.y for p in q)
        f = FILL.get(n, S['fill']); cd.ortho_scale = (max(w, h) * ch / cw if S.get('square') else max(w * ch / cw, h / .8)) / f;   # pickups: the larger side spans f of the cell width
        cd.clip_end = r * 20   # height capped at 80% of the tall cell
        cx = (max(p.x for p in q) + min(p.x for p in q)) / 2; cy = (max(p.y for p in q) + min(p.y for p in q)) / 2
        cam.location = cam.matrix_world @ Vector((cx, cy, 0))
        sc.render.filepath = os.path.join(out, n + '.png'); bpy.ops.render.render(write_still=True)


def compose(k):
    from PIL import Image, ImageDraw
    S = SET[k]; ref = Image.open(os.path.join(ROOT, 'library', 'refs', S['ref'])).convert('RGB'); g = S['grid']; rows, cols = len(g), len(g[0]); cw, ch = S['cell']
    right = Image.new('RGB', (cols * cw, rows * ch), S['bg'])
    for j, row in enumerate(g):
        for i, n in enumerate(row):
            im = Image.open(os.path.join(ROOT, 'assets', '_build', '_sheet_' + k, n + '.png')).convert('RGBA'); right.paste(im, (i * cw, j * ch), im)
    H = right.height; ref = ref.resize((round(ref.width * H / ref.height), H), Image.NEAREST)
    sheet = Image.new('RGB', (ref.width + right.width + 12, H + 22), (20, 20, 20)); sheet.paste(ref, (0, 22)); sheet.paste(right, (ref.width + 12, 22))
    d = ImageDraw.Draw(sheet); d.text((6, 5), 'reference', fill=(230, 230, 230)); d.text((ref.width + 18, 5), 'our models (same camera, flat, nearest)', fill=(230, 230, 230))
    dst = os.path.join(ROOT, 'library', 'pregen', 'sheets', S['out']); sheet.save(dst); print('SHEET', dst, sheet.size)


if __name__ == '__main__':
    a = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else sys.argv[1:]
    k = a[-1]
    if os.environ.get('PF_GRID'): SET[k]['grid'] = [r.split(',') for r in os.environ['PF_GRID'].split(';')]   # trial grid of other models
    if len(a) == 1: render(k)
    else: dict(tint=tint, compose=compose)[a[0]](k)

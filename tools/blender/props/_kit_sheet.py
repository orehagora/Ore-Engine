# Judging sheets for the level kit and the effects: the reference picture on the left, our models on the right laid
# out in the reference's grid, every model seen from the same three-quarter camera, flat unlit, nearest-neighbour
# textures, each part's island tinted with its sidecar colour as the game does.
#   python _kit_sheet.py tint <kit|fx>      (system python: tinted textures into assets/_build/<name>/tinted.png)
#   blender -b --factory-startup --python _kit_sheet.py -- <kit|fx>     (renders, one per model)
#   python _kit_sheet.py compose <kit|fx>   (library/pregen/sheets/level_kit.png or effects.png)
import sys, os, json, math
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
KIT = [['kit_%s_%s' % (p, s) if p != 'track' else 'kit_track_asphalt' for p in ('floor', 'wall', 'corridor', 'ramp', 'platform', 'track')] for s in ('stone', 'metal', 'wood', 'snow')]
FX = [['fx_puff', 'fx_spark', 'fx_splash'], ['fx_ring', 'fx_smoke', 'fx_flash']]
SET = dict(kit=dict(grid=KIT, folder='level', ref='level_kit_ref.png', out='level_kit.png', bg=(122, 122, 122), cell=184, scale=3.55, fit=2.15),
           fx=dict(grid=FX, folder='effects', ref='effects_ref.png', out='effects.png', bg=(44, 44, 46), cell=184, scale=None, fit=1.7))
YAW, PITCH = math.radians(32), math.radians(26)


def names(k): return sorted({n for row in SET[k]['grid'] for n in row})


def tint(k):
    import numpy as np
    from PIL import Image
    for n in names(k):
        b = os.path.join(ROOT, 'assets', '_build', n); isl = json.load(open(os.path.join(b, 'islands.json')))
        parts = json.load(open(os.path.join(ROOT, 'assets', SET[k]['folder'], n, n + '.json')))['parts']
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
    for n in names(k):
        bpy.ops.wm.read_factory_settings(use_empty=True); sc = bpy.context.scene
        sc.render.engine = 'BLENDER_WORKBENCH'; sc.display.shading.light = 'FLAT'; sc.display.shading.color_type = 'TEXTURE'
        sc.render.film_transparent = True; sc.render.resolution_x = sc.render.resolution_y = S['cell']; sc.view_settings.view_transform = 'Standard'
        bpy.ops.import_scene.gltf(filepath=os.path.join(ROOT, 'assets', S['folder'], n, n + '.glb'))
        img = bpy.data.images.load(os.path.join(ROOT, 'assets', '_build', n, 'tinted.png'))
        for m in bpy.data.materials:
            if not m.use_nodes: continue
            for nd in m.node_tree.nodes:
                if nd.type == 'TEX_IMAGE': nd.image = img; nd.interpolation = 'Closest'
        ms = [o for o in sc.objects if o.type == 'MESH']
        pts = [o.matrix_world @ v.co for o in ms for v in o.data.vertices]
        lo = Vector([min(q[i] for q in pts) for i in range(3)]); hi = Vector([max(q[i] for q in pts) for i in range(3)]); c = (lo + hi) / 2; r = (hi - lo).length / 2
        cd = bpy.data.cameras.new('cam'); cd.type = 'ORTHO'; cam = bpy.data.objects.new('cam', cd); sc.collection.objects.link(cam); sc.camera = cam
        d = Vector((math.sin(YAW) * math.cos(PITCH), -math.cos(YAW) * math.cos(PITCH), math.sin(PITCH)))
        cam.location = c + d * r * 6; cam.rotation_euler = (c - cam.location).to_track_quat('-Z', 'Y').to_euler()
        cd.ortho_scale = S['scale'] if S['scale'] and n != 'kit_track_asphalt' else r * S['fit']; cd.clip_end = r * 20
        sc.render.filepath = os.path.join(out, n + '.png'); bpy.ops.render.render(write_still=True)


def compose(k):
    from PIL import Image, ImageDraw
    S = SET[k]; ref = Image.open(os.path.join(ROOT, 'library', 'refs', S['ref'])).convert('RGB'); g = S['grid']; rows, cols = len(g), len(g[0]); c = S['cell']
    right = Image.new('RGB', (cols * c, rows * c), S['bg'])
    for j, row in enumerate(g):
        for i, n in enumerate(row):
            im = Image.open(os.path.join(ROOT, 'assets', '_build', '_sheet_' + k, n + '.png')).convert('RGBA'); right.paste(im, (i * c, j * c), im)
    H = right.height; ref = ref.resize((round(ref.width * H / ref.height), H), Image.NEAREST)
    sheet = Image.new('RGB', (ref.width + right.width + 12, H + 22), (20, 20, 20)); sheet.paste(ref, (0, 22)); sheet.paste(right, (ref.width + 12, 22))
    d = ImageDraw.Draw(sheet); d.text((6, 5), 'reference', fill=(230, 230, 230)); d.text((ref.width + 18, 5), 'our models (same camera, flat, nearest)', fill=(230, 230, 230))
    dst = os.path.join(ROOT, 'library', 'pregen', 'sheets', S['out']); sheet.save(dst); print('SHEET', dst, sheet.size)


if __name__ == '__main__':
    a = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else sys.argv[1:]
    if len(a) == 1: render(a[0])
    else: dict(tint=tint, compose=compose)[a[0]](a[1])

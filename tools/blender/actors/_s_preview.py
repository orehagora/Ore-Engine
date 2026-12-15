# Preview an s_* build inside an OPEN Blender (blender MCP) without touching the open file: the kit's own finish()
# resets Blender to factory settings, saves a .blend and exports, so here it is replaced by a builder that puts the
# posed parts (flat placeholder colours) into a separate scene "s_build" and renders front / three-quarter / side
# views with Workbench. Nothing is written except the PNG renders.
# Use (in the MCP): exec(open(r'...\_s_preview.py').read()); preview('s_cowboy', r'<out dir>')
import bpy, bmesh, math, os, sys, runpy, importlib
from mathutils import Vector, Matrix
HERE = r'tools\blender\actors'
KITDIR = __import__('os').environ.get('PS1KIT_DIR', 'ps1kit')


def _scene():
    sc = bpy.data.scenes.get('s_build') or bpy.data.scenes.new('s_build')
    for o in list(sc.collection.all_objects):  # everything in s_build was made by this previewer
        bpy.data.objects.remove(o, do_unlink=True)
    w = bpy.context.window or bpy.context.window_manager.windows[0]
    w.scene = sc
    return sc


def _finish(K, render=True):
    if getattr(K, '_hair', None): K._commit_hair()
    sc = _scene(); objs = {}
    for p in K.parts.values():
        if not p.faces: continue
        bm = bmesh.new(); bv = [bm.verts.new(v - p.pivot) for v in p.verts]
        for f, _ in p.faces:
            try: bm.faces.new([bv[i] for i in f]).smooth = True
            except ValueError: pass
        me = bpy.data.meshes.new('sb_' + p.name); bm.to_mesh(me); bm.free()
        o = bpy.data.objects.new('sb_' + p.name, me); sc.collection.objects.link(o)
        o.color = [int(p.color[i:i + 2], 16) / 255 for i in (1, 3, 5)] + [1]
        objs[p.name] = o
    root = bpy.data.objects.new('sb_root', None); sc.collection.objects.link(root)
    for n, o in objs.items():
        p = K.parts[n]; par = K.parts.get(p.parent)
        while par is not None and par.name not in objs: par = K.parts.get(par.parent)
        o.parent = objs[par.name] if par else root
        o.location = p.pivot - (par.pivot if par else Vector())
        if n in K.pose: o.rotation_euler = K.pose[n].to_euler('XYZ')
    bpy.context.view_layer.update()
    zs = [(o.matrix_world @ v.co).z for o in objs.values() for v in o.data.vertices]
    root.location.z = -min(zs); bpy.context.view_layer.update()
    tris = sum(len(f.vertices) - 2 for o in objs.values() for f in o.data.polygons)
    K._preview = dict(tris=tris, height=round(max(zs) - min(zs), 3))
    return K._preview


def preview(name, out_dir, views=(('front', 0), ('q', 40), ('side', 90), ('face', 15))):
    sys.path.insert(0, KITDIR); sys.path.insert(0, HERE)
    import ps1kit; importlib.reload(ps1kit)
    for m in ('_s_body',):
        if m in sys.modules: importlib.reload(sys.modules[m])
    ps1kit.Kit.finish = lambda s, render=True: _finish(s, render)
    os.environ['S_NORENDER'] = '1'
    g = runpy.run_path(os.path.join(HERE, 'build_%s.py' % name), run_name='__main__')
    K = g['K']; sc = bpy.data.scenes['s_build']
    sc.render.engine = 'BLENDER_WORKBENCH'; sc.display.shading.light = 'STUDIO'; sc.display.shading.color_type = 'OBJECT'
    sc.render.resolution_x, sc.render.resolution_y = 420, 640; sc.render.film_transparent = False
    if not sc.world: sc.world = bpy.data.worlds.new('sb_world')
    sc.world.color = (.35, .38, .45)
    cam = bpy.data.objects.new('sb_cam', bpy.data.cameras.new('sb_cam')); cam.data.type = 'ORTHO'; sc.collection.objects.link(cam); sc.camera = cam
    h = K._preview['height']; outs = []
    for v, yaw in views:
        a = math.radians(yaw); face = v == 'face'
        c = Vector((0, 0, h - .13 if face else h / 2)); r = .2 if face else h * .55
        cam.location = c + Vector((math.sin(a), -math.cos(a), .05)) * 6
        cam.rotation_euler = (c - cam.location).to_track_quat('-Z', 'Y').to_euler(); cam.data.ortho_scale = r * 2.2
        sc.render.filepath = os.path.join(out_dir, 'mcp_%s.png' % v); bpy.ops.render.render(write_still=True); outs.append(sc.render.filepath)
    return dict(K._preview, renders=outs)

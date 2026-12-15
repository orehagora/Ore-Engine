"""Shaded head close-ups of a p_* donor (before any paint): front, three-quarter, side, back, top-ish.
blender -b assets/_build/actors/<name>/<name>.blend --python tools/blender/actors/_p_look.py -- <out png>
Workbench solid shading with studio light, so the hair's volume reads (the kit's own renders are flat colour)."""
import bpy, sys, math, os
from mathutils import Vector
out = sys.argv[sys.argv.index('--') + 1]
sc = bpy.context.scene
sc.render.engine = 'BLENDER_WORKBENCH'
sh = sc.display.shading
sh.light = 'STUDIO'; sh.color_type = 'MATERIAL'; sh.show_shadows = False; sh.show_cavity = True
sh.show_object_outline = True; sh.background_type = 'VIEWPORT'
sc.render.resolution_x = sc.render.resolution_y = 320
sc.render.film_transparent = False
bpy.context.view_layer.update()
head = bpy.data.objects.get('head')
objs = [o for o in bpy.data.objects if o.type == 'MESH' and (o.name in ('head', 'hair') or o.name.startswith('hair') or (head and o.parent and (o.parent == head or (o.parent.parent == head))))]
pts = [o.matrix_world @ Vector(c) for o in objs for c in o.bound_box]
lo = Vector((min(p.x for p in pts), min(p.y for p in pts), min(p.z for p in pts)))
hi = Vector((max(p.x for p in pts), max(p.y for p in pts), max(p.z for p in pts)))
c = (lo + hi) / 2; size = max(hi - lo) * 1.15
cam_d = bpy.data.cameras.new('lookcam'); cam_d.type = 'ORTHO'; cam_d.ortho_scale = size
cam = bpy.data.objects.new('lookcam', cam_d); sc.collection.objects.link(cam); sc.camera = cam
files = []
for i, (yaw, pitch) in enumerate(((0, 0), (35, 0), (90, 0), (180, 0), (25, 35))):
    a = math.radians(yaw); p = math.radians(pitch)
    d = Vector((math.sin(a) * math.cos(p), -math.cos(a) * math.cos(p), math.sin(p)))
    cam.location = c + d * 3
    cam.rotation_euler = (-d).to_track_quat('-Z', 'Y').to_euler()
    f = out.replace('.png', '_%d.png' % i); sc.render.filepath = f
    bpy.ops.render.render(write_still=True); files.append(f)
try:
    from PIL import Image
    ims = [Image.open(f) for f in files]
    W = Image.new('RGB', (320 * len(ims), 320))
    for i, im in enumerate(ims): W.paste(im.convert('RGB'), (320 * i, 0))
    W.save(out)
    for f in files: os.remove(f)
except ImportError:
    print('no PIL in Blender: separate files kept')

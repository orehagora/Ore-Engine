# Extra coloured renders after RProp.finish() (which has already swapped in the tinted texture): one camera per
# (name, yaw, pitch) in the same frame as RProp.views (yaw 0 = in front, 90 = the creature's left side), so a model
# can be laid beside a reference picture taken from another angle.  ref_views(P, [('ref_q', 50, .25)])
import os, math
from mathutils import Vector


def ref_views(P, shots):
    import bpy
    sc = bpy.context.scene; cam = sc.camera
    ms = [o for o in sc.objects if o.type == 'MESH' and not o.modifiers]
    pts = [o.matrix_world @ v.co for o in ms for v in o.data.vertices]
    lo = Vector([min(q[i] for q in pts) for i in range(3)]); hi = Vector([max(q[i] for q in pts) for i in range(3)])
    c = (lo + hi) / 2; r = (hi - lo).length / 2
    for name, yaw, pitch in shots:
        yaw = math.radians(yaw); d = Vector((math.sin(yaw) * math.cos(pitch), -math.cos(yaw) * math.cos(pitch), math.sin(pitch)))
        cam.location = c + d * r * 4; cam.rotation_euler = (c - cam.location).to_track_quat('-Z', 'Y').to_euler()
        cam.data.ortho_scale = r * 2.1; cam.data.clip_end = r * 10
        sc.render.filepath = os.path.join(P.out, 'renders', name + '.png'); bpy.ops.render.render(write_still=True)


def sidecar(P, **kv):
    """set fields the builder does not write (kind 'critter', anim) in the finished sidecar"""
    import json
    from _rebuild_common import ROOT, FOLDER
    f = os.path.join(ROOT, 'assets', FOLDER[P.kind], P.name, P.name + '.json')
    d = json.load(open(f)); d.update(kv); json.dump(d, open(f, 'w'), indent=1)

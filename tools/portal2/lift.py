"""Author the single-player transfer cabin from inventory/model-views/originals/test-lift.png."""

import json
from math import cos, sin, tau
from pathlib import Path

import trimesh
from ore_palette import register_palette


RESOURCE = "res://assets/props/portal2/test_lift/cabin.glb"
GATE = "res://assets/props/portal2/test_lift/gate.glb"
REVERSE_GATE = "res://assets/props/portal2/test_lift/gate-reverse.glb"


def build_cabin():
    folder = Path(__file__).resolve().parents[2] / "assets/props/portal2/test_lift"
    folder.mkdir(parents=True, exist_ok=True)
    meshes = {}

    def part(mesh, colour):
        meshes.setdefault(colour, []).append(mesh)

    def panel(position, size, colour, yaw=0):
        mesh = trimesh.creation.box(extents=size)
        mesh.apply_transform(trimesh.transformations.rotation_matrix(yaw, [0, 1, 0]))
        mesh.apply_translation(position)
        part(mesh, colour)

    def collar(y, height, inner, outer, colour):
        mesh = trimesh.creation.annulus(r_min=inner, r_max=outer, height=height, sections=24)
        mesh.apply_transform(trimesh.transformations.rotation_matrix(tau / 4, [1, 0, 0]))
        mesh.apply_translation([0, y, 0])
        part(mesh, colour)

    iron, black, silver, lamp = "42494e", "222629", "a1a6a6", "f1eef1"
    for y, h, inner, outer, colour in (
        (.045,.07,.04,1.13,silver), (.09,.08,1.11,1.24,black),
        (2.64,.12,1.07,1.23,silver), (2.78,.25,1.08,1.27,black),
        (3.18,.62,1.12,1.24,iron), (3.51,.08,1.08,1.29,black),
        (2.55,.045,1.04,1.095,lamp),
    ):
        collar(y,h,inner,outer,colour)
    for i in range(12):
        angle = i * tau / 12
        x,z = sin(angle),cos(angle)
        if z > .6:
            continue
        panel([1.15*x,1.36,1.15*z],[.07,2.5,.09],black,angle)
        if i in (3,5,7,9):
            panel([1.12*x,1.39,1.12*z],[.27,2.30,.06],silver,angle)
            panel([1.075*x,1.50,1.075*z],[.185,1.99,.035],lamp,angle)
            panel([1.053*x,2.23,1.053*z],[.065,.125,.02],"b13a38",angle)
        if i in (4,6,8):
            panel([1.20*x,1.1,1.20*z],[.37,2.13,.055],iron,angle)
    scene = trimesh.Scene()
    for colour, pieces in meshes.items():
        combined = trimesh.util.concatenate(pieces)
        rgb = [int(colour[j:j+2],16) for j in (0,2,4)]
        material = trimesh.visual.material.PBRMaterial(name=colour, baseColorFactor=rgb+[255],
                       emissiveFactor=[.60,.58,.60] if colour == lamp else [0,0,0],
                       roughnessFactor=.67,metallicFactor=.2)
        combined.visual = trimesh.visual.TextureVisuals(material=material)
        scene.add_geometry(combined,node_name="cabin_"+colour,geom_name="cabin_"+colour)
    (folder/"cabin.glb").write_bytes(trimesh.exchange.gltf.export_glb(scene))
    (folder/"cabin.json").write_text(json.dumps({"name":"Chamber transfer lift","kind":"prop",
        "path":RESOURCE,"describe":"Cylindrical overhead motor, illuminated uprights and a steel landing."},
        indent=2)+"\n",encoding="utf-8")
    register_palette(folder/"cabin.glb")


def build_gate():
    """Two sliding leaves and their lit exit figure, based on the Smooth Jazz source view."""
    folder = Path(__file__).resolve().parents[2] / "assets/props/portal2/test_lift"
    scene = trimesh.Scene()
    colours = {}
    def put(node,mesh,tint,parent="world"):
        colours[node] = "#"+tint
        scene.add_geometry(mesh,node_name=node,geom_name=node,parent_node_name=parent)
    def rect(x,y,z,w,h,d):
        mesh = trimesh.creation.box(extents=[w,h,d])
        mesh.apply_translation([x,y,z])
        return mesh
    for r0,r1,z,name,tint in ((1.14,1.38,0,"outer-band","30383c"),(1.10,1.17,.085,"inner-lip","5d6467")):
        ring = trimesh.creation.annulus(r_min=r0,r_max=r1,height=.20,sections=32)
        ring.apply_translation([0,1.09,z])
        put(name,ring,tint)
    # Recess each sliding leaf behind the wall, leaving the circular passage clear.
    for i in range(32):
        vertices = []
        for a in (tau*i/32,tau*(i+1)/32):
            dx,dy = cos(a),sin(a)
            far = min(2.49/max(abs(dx),.00001),(1.50 if dy>=0 else 1.32)/max(abs(dy),.00001))
            vertices.extend(([1.29*dx,1.09+1.29*dy,.228],[far*dx,1.09+far*dy,.228]))
        face = trimesh.Trimesh(vertices=vertices,faces=[[0,1,3],[0,3,2],[3,1,0],[2,3,0]],process=False)
        put("wall_recess_"+str(i),face,"757b78")
    for side in (-1,1):
        put("vertical_seam_"+str(side),rect(side*1.88,1.15,.237,.024,2.62,.018),"45494a")
    for side,name in ((-1,"left_leaf"),(1,"right_leaf")):
        scene.graph.update(frame_to=name,frame_from="world")
        points = [[.018*side,1.09,.09]]
        for i in range(17):
            a = -tau/4 + i*tau/32
            points.append([side*(.012+1.10*cos(a)),1.09+1.10*sin(a),.09])
        triangles = [[0,j,j+1] if side>0 else [0,j+1,j] for j in range(1,17)]
        triangles += [list(reversed(t)) for t in triangles]
        put(name+"_face",trimesh.Trimesh(vertices=points,faces=triangles,process=False),
            "646b6c" if side<0 else "3e494e",name)
    put("exit-sign",rect(0,2.65,.19,1.02,.48,.10),"272d32")
    put("glow_exit-panel",rect(0,2.65,.251,.91,.39,.028),"c9ecdf")
    # The right door bears the cyan running figure. Its limbs move with the leaf.
    def figure(prefix,parent,x,y,z,k,colour):
        for i,(x0,y0,x1,y1) in enumerate(((0,.32,-.12,.04),(-.12,.04,.045,-.09),(.045,-.09,-.10,-.29),
            (-.06,.06,-.20,-.12),(-.20,-.12,-.35,-.12),(-.018,.26,.14,.12),(.14,.12,.24,.18),
            (-.018,.26,-.17,.25),(-.17,.25,-.27,.12))):
            segment = trimesh.creation.cylinder(radius=.047*k,sections=8,
                segment=[[x+k*x0,y+k*y0,z],[x+k*x1,y+k*y1,z]])
            put(prefix+str(i),segment,colour,parent)
        head = trimesh.creation.icosphere(subdivisions=1,radius=.082*k)
        head.apply_translation([x+.055*k,y+.44*k,z])
        put(prefix+"head",head,colour,parent)
    figure("glow_runner","right_leaf",.53,1.05,.118,1.35,"91d4cd")
    figure("sign-runner","world",.17,2.64,.278,.38,"2b393d")
    for i,(x,y,angle) in enumerate(((-.21,2.67,0),(-.252,2.61,.68),(-.168,2.61,-.68))):
        arrow = rect(0,0,0,.043,.12,.012)
        arrow.apply_transform(trimesh.transformations.rotation_matrix(angle,[0,0,1]))
        arrow.apply_translation([x,y,.278])
        put("arrow"+str(i),arrow,"2b393d")
    (folder/"gate.glb").write_bytes(trimesh.exchange.gltf.export_glb(scene))
    (folder/"gate.json").write_text(json.dumps({"name":"Circular test exit","kind":"prop","path":GATE,
        "parts":colours},indent=2)+"\n",encoding="utf-8")
    # Two switch courts approach from the back. Reflect the faces while
    # preserving each sliding leaf's local X axis and animation.
    for geometry in scene.geometry.values():
        geometry.apply_scale([1,1,-1])
    (folder/"gate-reverse.glb").write_bytes(trimesh.exchange.gltf.export_glb(scene))
    (folder/"gate-reverse.json").write_text(json.dumps({"name":"Reverse-facing circular test exit","kind":"prop",
        "path":REVERSE_GATE,"parts":colours},indent=2)+"\n",encoding="utf-8")


def attach_cabin(level, route):
    if not level["relay"].get("require_exit_field"):
        return
    relay = level["relay"]
    reverse = relay.get("exit_direction")==1
    direction = -1 if reverse else 1
    relay.setdefault("appearance",{}).setdefault("palette",{})["scrub_field"] = "#69c9ed"
    if "door" in relay:
        relay["door"].update(model=REVERSE_GATE if reverse else GATE, model_scale=relay["door"]["s"][1]/2.40, leaf_travel=1.18)
    x,y,z = level["goal"]
    level["items"].append({"glb":RESOURCE,"p":[x,y+.015,z-.18*direction],"ghost":1,**({"yaw":180} if reverse else {})})
    doors = []
    for name,side in (("left",-1),("right",1)):
        door = "lift-door-"+name
        level["items"].append({"id":door,"p":[x+side*.54,y+1.25,z+.48*direction],
                               "s":[.27,2.30,.066],"c":"#637278","ghost":1})
        doors.append({"move":door,"by":[side*.42,0,-.09],"over":.30})
    level.setdefault("triggers",[]).append({"id":"open-transfer-cabin","when":{"flag":"exit_field_crossed"},
                                            "do":doors,"bot":False})
    if route["section"] == "sp_a1_intro1__ballast":
        route["actions"][-2:-2] = [{"aim":[x,y+1.6,z],"wait":.22},{"capture":"03-chamber-lift"}]


if __name__ == "__main__":
    build_cabin()
    build_gate()

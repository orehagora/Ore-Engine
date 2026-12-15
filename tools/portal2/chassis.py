"""Generate the suspended facility core for the restart, transfer and boss scenes."""

from math import cos, sin, tau
from pathlib import Path
import json
import numpy as np
import trimesh
from ore_palette import register_palette


def build(colour):
    directory = Path(__file__).resolve().parents[2] / "assets/props/portal2/ceiling_core"
    file = directory / (colour + ".glb")
    directory.mkdir(parents=True,exist_ok=True)
    metadata = file.with_suffix(".json")
    if not metadata.exists():
        metadata.write_text(json.dumps({"name":f"Suspended facility core ({colour})","kind":"prop",
                             "path":f"res://assets/props/portal2/ceiling_core/{colour}.glb",
                             "describe":"Articulated hanging chassis with a lit optic, bearing joints and suspension cables."},
                             indent=2)+"\n",encoding="utf-8")
    if file.is_file():
        register_palette(file)
        return
    scene = trimesh.Scene()
    white, bone, iron, dark, cable = "d3d0bb","a6a599","4a4f50","252a2c","383b3a"
    def add(name, mesh, tint):
        rgb = [int(tint[i:i+2],16) for i in (0,2,4)]
        mesh.visual = trimesh.visual.TextureVisuals(material=trimesh.visual.material.PBRMaterial(
            name=tint,baseColorFactor=rgb+[255],metallicFactor=.14,roughnessFactor=.78))
        scene.add_geometry(mesh,node_name=name,geom_name=name)
    def shell(name,p,s,tint,angle=0):
        m = trimesh.creation.icosphere(subdivisions=1)
        m.apply_scale(s)
        if angle:
            m.apply_transform(trimesh.transformations.rotation_matrix(angle,[0,0,1]))
        m.apply_translation(p)
        add(name,m,tint)
    def rod(name,start,end,r,tint,sides=8):
        u,v=np.array(start),np.array(end)
        d=v-u
        m=trimesh.creation.cylinder(radius=r,height=np.linalg.norm(d),sections=sides)
        m.apply_transform(trimesh.geometry.align_vectors([0,0,1],d/np.linalg.norm(d)))
        m.apply_translation((u+v)/2)
        add(name,m,tint)
    shell("face-shell",[-.78,.15,.35],[.72,.85,.57],white,-.35)
    shell("visor",[-.72,.12,.81],[.46,.46,.17],dark)
    rod("optic-rim",[-.72,.12,.87],[-.72,.12,.996],.258,iron,16)
    rod("iris",[-.72,.12,.995],[-.72,.12,1.013],.187,"eab645" if colour=="amber" else "48abea",16)
    rod("pupil",[-.72,.12,1.014],[-.72,.12,1.019],.072,"fff4c8",12)
    for i,(a,b,r) in enumerate([
        ((-.5,.6,.05),(-.05,1.28,-.4),.27),((-.05,1.28,-.4),(.86,1.58,-.36),.36),
        ((.86,1.58,-.36),(1.2,2.68,-.27),.47),((1.2,2.68,-.27),(.20,3.45,-.46),.34),
        ((.20,3.45,-.46),(.20,4.76,-.46),.37)]):
        rod(f"spine-{i}",a,b,r,dark)
        shell(f"bearing-{i}",b,[r*1.33,r*1.25,r*1.16],iron)
    shell("lower-shroud",[.66,1.7,-.07],[.66,1.04,.5],bone,-.65)
    shell("upper-shroud",[1.0,2.47,-.16],[.84,1.05,.56],white,-.37)
    rod("ceiling-flange",[.20,4.35,-.46],[.20,4.67,-.46],.86,iron,12)
    for i in range(7):
        a=i*tau/7
        start=(.18+.75*cos(a),4.48,-.45+.60*sin(a))
        bend=(1.27+.29*cos(a),2.75+.15*sin(a),-.37+.55*sin(a))
        end=(-.53+.28*cos(a),.64,-.06+.24*sin(a))
        rod(f"cable-{i}-upper",start,bend,.045,cable,6)
        rod(f"cable-{i}-lower",bend,end,.047,"8d7851" if i==3 else cable,6)
    directory.mkdir(parents=True,exist_ok=True)
    file.write_bytes(trimesh.exchange.gltf.export_glb(scene,include_normals=False))
    register_palette(file)


def daylight_panel():
    directory = Path(__file__).resolve().parents[2] / "assets/props/portal2/vault_daylight"
    directory.mkdir(parents=True,exist_ok=True)
    resource = "res://assets/props/portal2/vault_daylight/panel.glb"
    file = directory / "panel.glb"
    if not file.exists() or "glow_blind" not in json.loads(file.with_suffix(".json").read_text(encoding="utf-8")).get("parts",{}):
        mesh = trimesh.creation.box(extents=[.035,1.88,2.3])
        mesh.visual = trimesh.visual.TextureVisuals(material=trimesh.visual.material.PBRMaterial(
            name="lit_blind",baseColorFactor=[247,232,182,255],emissiveFactor=[.7,.64,.46]))
        scene = trimesh.Scene()
        scene.add_geometry(mesh,node_name="glow_blind")
        file.write_bytes(trimesh.exchange.gltf.export_glb(scene,include_normals=False))
        file.with_suffix(".json").write_text(json.dumps({"kind":"prop","name":"Luminous vault blind",
                                                   "path":resource},indent=2)+"\n",encoding="utf-8")
    register_palette(file)
    return resource


def vault_mural():
    """Flat painted panels of a tropical coast inside the relaxation container."""
    directory = Path(__file__).resolve().parents[2] / "assets/props/portal2/vault_mural"
    resource = "res://assets/props/portal2/vault_mural/mural.glb"
    if (directory/"mural.glb").exists():
        register_palette(directory/"mural.glb")
        return resource
    directory.mkdir(parents=True,exist_ok=True)
    scene = trimesh.Scene()
    layers = []
    def polygon(colour,vertices):
        z = -.001*len(layers)
        points = [[x,y,z] for x,y in vertices]
        faces = [[0,i+1,i] for i in range(1,len(points)-1)]
        layers.append((colour,points,faces))
    for y,h,tint in ((0,.52,"a59771"),(.52,.22,"c1a171"),(.74,.13,"d2ad74"),(.87,.21,"99a59b"),
                     (1.08,.26,"b3b5a0"),(1.34,.29,"d1bc90"),(1.63,.38,"d4c499"),
                     (2.01,.55,"cfc19b"),(2.56,.65,"c1b594")):
        polygon(tint,[(-4,y),(4,y),(4,y+h),(-4,y+h)])
    for x,top,lean in ((-2.75,2.35,.48),(-1.25,2.95,-.7),(2.13,2.51,-.46),(3.07,1.96,.29)):
        crown=x+lean
        polygon("746b51",[(x-.10,0),(x+.11,0),(crown+.04,top),(crown-.04,top)])
        for k in range(10):
            a=tau*k/10
            reach=.53+.24*abs(cos(a))
            tip=(crown+cos(a)*reach,top+.19*sin(a)-.30)
            belly=(crown+cos(a)*reach*.48,top+.22*sin(a)+.07)
            polygon("68705a",[(crown,top),belly,tip,(belly[0],belly[1]-.085)])
    for i,(tint,points,faces) in enumerate(layers):
        mesh = trimesh.Trimesh(vertices=points,faces=faces,process=False)
        rgb=[int(tint[j:j+2],16) for j in (0,2,4)]
        mesh.visual=trimesh.visual.TextureVisuals(material=trimesh.visual.material.PBRMaterial(
            name=tint,baseColorFactor=rgb+[255],doubleSided=True,roughnessFactor=1,metallicFactor=0))
        scene.add_geometry(mesh,node_name=f"paint_{i}")
    (directory/"mural.glb").write_bytes(trimesh.exchange.gltf.export_glb(scene,include_normals=False))
    (directory/"mural.json").write_text(json.dumps({"kind":"prop","name":"Relaxation room coast mural",
                                                    "path":resource},indent=2)+"\n",encoding="utf-8")
    register_palette(directory/"mural.glb")
    return resource


def place(map_id,level,items):
    colour = "blue" if map_id == "sp_a4_finale4" else "amber"
    build(colour)
    start,goal = level["start"],level["goal"]
    at = level.get("facility_core_at", [goal[0]+1.9,max(start[1],goal[1])+2.35,goal[2]+.15])
    return [*items,{"id":"facility-core","glb":f"res://assets/props/portal2/ceiling_core/{colour}.glb",
                    "p":at,"scale":level.get("facility_core_scale",.86),"yaw":-12,"ghost":1}],at

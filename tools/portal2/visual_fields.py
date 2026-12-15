"""Source-view finishes for the decayed selector, bridge catch and vertical funnel."""

from collections import defaultdict
from math import cos, sin, tau
from pathlib import Path
import json
from random import Random


class ChamberMesh:
    def __init__(self, luminous=()):
        import trimesh
        self.geometry = trimesh
        self.pieces = defaultdict(list)
        self.luminous = set(luminous)

    def box(self, centre, extent, tint, tilt=(0, 0, 0)):
        g = self.geometry
        mesh = g.creation.box(extents=extent)
        mesh.apply_transform(g.transformations.euler_matrix(*tilt))
        mesh.apply_translation(centre)
        self.pieces[tint].append(mesh)

    def rod(self, start, end, radius, tint, sides=7):
        self.pieces[tint].append(self.geometry.creation.cylinder(
            radius=radius, segment=[start, end], sections=sides))

    def export(self, name):
        import numpy as np
        g = self.geometry
        scene = g.Scene()
        parts = {}
        for color, pieces in self.pieces.items():
            mesh = g.util.concatenate(pieces)
            faces = mesh.triangles.reshape(-1,3)
            mesh = g.Trimesh(vertices=faces, faces=np.arange(len(faces)).reshape(-1,3),
                             vertex_normals=np.repeat(mesh.face_normals,3,axis=0), process=False)
            rgba = [int(color[i:i+2], 16) for i in (1, 3, 5)] + [255]
            mesh.visual = g.visual.TextureVisuals(material=g.visual.material.PBRMaterial(
                baseColorFactor=rgba, metallicFactor=0, roughnessFactor=.9))
            node = "glow_"+color[1:] if color in self.luminous else color
            scene.add_geometry(mesh, node_name=node, geom_name=node)
            parts[node] = color
        asset = f"assets/props/portal2/{name}/{name}.glb"
        path = Path(__file__).resolve().parents[2] / asset
        path.parent.mkdir(parents=True, exist_ok=True)
        binary = g.exchange.gltf.export_glb(scene, include_normals=True)
        if not path.exists() or path.read_bytes() != binary:
            path.write_bytes(binary)
        path.with_suffix(".json").write_text(
            json.dumps({"name":name, "kind":"prop", "path":"res://"+asset,
                        "parts":parts}) + "\n", encoding="utf-8")
        return {"glb": "res://" + asset, "p": [0,0,0], "ghost": 1}


def trim(items, p, s, c="#e9ecf0", lit=False):
    items.append({"p":p, "s":s, "c":c, "ghost":1, "glow":int(lit)})


def carousel(level):
    rng = Random(2002)
    m = ChamberMesh()
    items = level["items"]
    items[:] = [item for item in items if item.get("c") not in
                {"#45523a", "#5f794b", "#687e48", "#475f41"}]
    level["start"] = [-2.45,0,6.85]
    level.update(ambient="#d5c9ac", sky="#545652")
    # Keep the structural collision lid; its visible underside opens onto this broken rack.
    for item in items:
        if item.get("p") == [0,4.02,3.8]:
            item["p"][1] = 5.65
            item["c"] = "#55544e"
        p = item["p"]
        if item.get("glow") and abs(p[0]) < .01 and p[1] > 3.5:
            item["c"] = "#768477"
        if item.get("relay_surface") == "hub":
            item["c"] = "#7e827a"
    for x in (-3.6,-1.8,0,1.8,3.6):
        m.box([x,4.15,3.45],[.07,.13,7.8],"#595b55")
    for i in range(5):
        for j in range(6):
            x,z = -3.55+i*1.77, .01+j*1.42
            if rng.random() < .3:
                continue
            incline = rng.choice((.025,.08,.12,.28)) * rng.choice((-1,1))
            m.box([x,4.01-rng.uniform(0,.36),z],[1.69,.09,1.34],
                  rng.choice(("#8d928b","#b1aaa0","#757a73")), (incline,0,incline*.6))
    for side in (-1,1):
        for i in range(15):
            x,z = side*rng.uniform(2.4,3.92),rng.uniform(.2,6)
            m.box([x,.085+rng.uniform(0,.11),z],[rng.uniform(.25,1),.07,rng.uniform(.22,.8)],
                  rng.choice(("#888777","#9e9b89","#626957","#b2afa0")),
                  (rng.uniform(-.25,.25),rng.uniform(-1.2,1.2),rng.uniform(-.3,.3)))
    for i in range(26):
        x,z = rng.uniform(-3.75,2.8),rng.uniform(.05,3.7)
        end = rng.uniform(1.0,3.55)
        prev = (x,4.22,z)
        for j in range(1,9):
            y = 4.22 - (4.22-end)*j/8
            pos = (x+.13*sin(j*.8+i),y,z+.08*cos(j/1.8+i))
            m.rod(prev,pos,.014,"#464d37",4)
            for sign in (-1,1):
                m.box([pos[0]+sign*.085,y-.045,pos[2]], [.19,.032,.095],
                      rng.choice(("#53633b","#6f7442","#8b844e")),
                      (-.4,sign*.65,sign*.55))
            prev = pos
    # A shadowed observation window beside the active hub surface.
    trim(items,[-2.77,1.84,-.295],[2.55,2.44,.07],"#4d5650")
    trim(items,[-2.77,1.87,-.245],[2.27,1.80,.04],"#76837c")
    for x in (-3.80,-2.73,-1.68):
        trim(items,[x,1.84,-.207],[.06,1.91,.04],"#3e4943")
    for x in (-3.82,-1.60):
        for j in range(8):
            trim(items,[x,.026,.14+j*.36],[.09,.015,.17],"#c0bd79",True)
    items.append(m.export("selector_ceiling_and_debris"))


def column(level):
    rng = Random(2027)
    items = level["items"]
    for item in items:
        if "s" in item and item.get("ghost") and item.get("c") in ("#d0d2c9","#656a70"):
            item["c"] = rng.choice(("#515a61","#46505a","#51575e","#49525b"))
        if item.get("glow"):
            item["c"] = "#dae6e6"
        if item.get("relay_surface") == "catch_face":
            item["c"] = "#7d8791"
    level.update(start=[-.45,0,3.5],sky="#3d444c",ambient="#c2c8d2",fog=.27,fog_range=[5,27])
    m = ChamberMesh()
    # The bridge from the entrance overlooks the contaminated water on its right.
    front = next(item for item in items if item.get("s")==[14.7,.36,7.65])
    front.update(p=[-3.15,-.18,4.175],s=[7.7,.36,7.65])
    items.append({"p":[4.2,-.18,6.55],"s":[7,.36,2.9],"c":"#535961"})
    m.box([1.81,-.40,-1.56],[11.84,.08,3.69],"#605044")
    m.box([4.19,-.40,2.72],[7.02,.08,5.07],"#605044")
    for i in range(430):
        x,z = rng.uniform(-4.13,7.68),rng.uniform(-3.36,5.12)
        if z>.28 and x<.73:
            continue
        zone = abs(x-3.7) < 1.15 or abs(x+1.8) < .42
        tint = rng.choice(("#a29477","#b8a180","#8d806b")) if zone else rng.choice(("#6f604f","#76634f","#574b41"))
        m.box([x,-.350+rng.uniform(-.006,.006),z],[rng.uniform(.035,.36),.008,rng.uniform(.018,.085)],tint,
              (0,rng.uniform(-.3,.3),0))
    for side in (-1,1):
        for k in range(8):
            x,z=side*5.1,-9.5+2.18*k
            trim(items,[x,5.15,z],[1.44,.14,1.55],"#252d33")
            if k%3==0:
                for dx in (-.47,-.16,.16,.47):
                    trim(items,[x+dx,5.055,z],[.095,.035,1.18],"#f0f6fc",True)
            trim(items,[side*7.03,4.60,z],[.055,.055,1.9],"#e8eef0",True)
    for x in (-6,-4,-2,0):
        trim(items,[x,.009,4.16],[.035,.013,7.5],"#353a3d")
    for z in (1.35,3.4,5.45,7.5):
        trim(items,[-3.15,.009,z],[7.7,.013,.035],"#393d42")
    items.append(m.export("bridge_catch_water"))


def funnel(level):
    items = level["items"]
    for item in items:
        if "s" in item and item.get("c") in ("#aab3bb","#555e69"):
            item["c"] = "#b3b5bd"
        if item.get("glow"):
            item["c"] = "#e3e9ef"
    level["ambient"] = "#d9dbe5"
    level["relay"].setdefault("appearance",{}).setdefault("palette",{})["flow"]=[.16,.34,1.]
    for x in range(-5,7,2):
        trim(items,[x,.006,-.9],[.022,.01,17.7],"#999da5")
    for z in range(-9,8,2):
        trim(items,[.5,.006,z],[10.9,.01,.022],"#999da5")
    # The ribbed well sits under the centreline of the actual rising field.
    m = ChamberMesh()
    # Smooth ceramic panels frame the sign and raised chamber floor.
    for ix in range(5):
        for iz in range(7):
            m.box([-3.91+ix*2.17,.016,-8.70+iz*2.55],[2.15,.012,2.53],
                  ("#9fa1ae","#aaabb6","#a4a6b0")[(ix+iz*2)%3])
    for iz in range(5):
        for iy in range(3):
            m.box([-5.135,1.08+iy*2.18,-7.65+iz*3.15],[.11,2.15,3.12],
                  ("#353943","#434752","#393e49")[(iy+iz)%3])
    for radius,height,width,tint in ((.90,.030,.15,"#272d47"),(.72,.085,.11,"#3a4ba5"),
                                     (.58,.106,.056,"#486ece"),(.48,.119,.037,"#7798df")):
        for i in range(40):
            a,b=i*tau/40,(i+1)*tau/40
            m.rod([1+cos(a)*radius,height,.55+sin(a)*radius],
                  [1+cos(b)*radius,height,.55+sin(b)*radius],width,tint)
    for i in range(18):
        a=i*tau/18
        m.box([1+.76*cos(a),.17,.55+.76*sin(a)],[.27,.085,.09],
              "#6f849d" if i%3 else "#90bce9", (0,-a,0))
    rng = Random(2049)
    for i in range(170):
        a,r,y = rng.uniform(0,tau),rng.uniform(.06,.66),rng.uniform(.25,5.2)
        s = rng.uniform(.014,.031)
        m.box([1+r*cos(a),y,.55+r*sin(a)],[s,s*1.7,s],
              rng.choice(("#4969ca","#8cb0df","#6686d6")))
    # Perimeter service lights and the illuminated bank between TEST and the current.
    trim(items,[-.62,4.2,-4.18],[.96,2.39,.205],"#353b42")
    for x in (-1.,-.24):
        for dy in (0,.66,1.32):
            trim(items,[x,3.48+dy,-4.06],[.069,.52,.035],"#f1f2f3",True)
    trim(items,[-.62,5.35,-4.05],[.78,.087,.055],"#e7e9f3",True)
    items.append(m.export("funnel_emitter_well"))


def finish(kind, level):
    {"selector_rooms":carousel, "wall_catch":column, "rise_funnel":funnel}[kind](level)

"""Two source-framed industrial approaches with continuous walkable catwalks."""

import copy
import json
import math

def vault_mesh(library):
    target=library/"vault_hatch"/"vault_hatch.glb"
    sidecar=target.with_suffix(".json")
    if target.exists() and sidecar.exists():
        return "res://assets/props/portal2/vault_hatch/vault_hatch.glb"
    import numpy as np
    import trimesh
    from trimesh.transformations import rotation_matrix

    groups={}
    def add(mesh,colour,at=(0,0,0),transform=None):
        if transform is not None:
            mesh.apply_transform(transform)
        mesh.apply_translation(at)
        mesh.visual.vertex_colors=[186,186,186,255]
        groups.setdefault(colour,[]).append(mesh)
    def bar(a,b,w,colour):
        delta=np.array(b)-np.array(a)
        m=trimesh.creation.box([w,w,np.linalg.norm(delta)])
        rot=trimesh.geometry.align_vectors([0,0,1],delta)
        add(m,colour,(np.array(a)+np.array(b))/2,rot)
    def ring(inner,outer,z,depth,colour,at=(0,0)):
        add(trimesh.creation.annulus(r_min=inner,r_max=outer,height=depth,sections=64),
            colour,[at[0],at[1],z])
    add(trimesh.creation.cylinder(radius=4.54,height=.25,sections=64),(165,141,82))
    ring(4.36,5.22,.10,.66,(75,75,66))
    ring(4.40,4.57,.46,.15,(107,100,71))
    ring(5.14,5.36,.03,.23,(55,58,58))
    for i in range(16):
        phi=i*math.tau/16
        x,y=4.84*math.cos(phi),4.84*math.sin(phi)
        add(trimesh.creation.box([.42,.24,.29]),(94,91,73),(x,y,.58),rotation_matrix(phi,[0,0,1]))
        for a in (-.13,.13):
            add(trimesh.creation.cylinder(radius=.055,height=.07,sections=8),
                (57,56,52),(x+a*math.cos(phi),y+a*math.sin(phi),.76))
    for q in range(-3,4):
        span=math.sqrt(4.30**2-q**2)
        bar([q,-span,.175],[q,span,.175],.034,(113,101,65))
        bar([-span,q,.185],[span,q,.185],.034,(117,102,65))
    for x in (-3,-2,-1,0,1,2):
        for y in (-3,-2,-1,0,1,2):
            if max(x*x+y*y,(x+1)**2+(y+1)**2)<17:
                bar([x,y,.20],[x+1,y+1,.20],.037,(130,114,72))
    # Raised mechanical cover at the top of the circular opening.
    ring(.60,2.30,1.04,.44,(157,141,94),(.72,4.7))
    ring(.59,.78,1.32,.20,(60,62,59),(.72,4.7))
    ring(2.12,2.33,1.34,.15,(84,83,70),(.72,4.7))
    target.parent.mkdir(parents=True,exist_ok=True)
    palette={}
    scene=trimesh.Scene()
    for colour,meshes in groups.items():
        key="finish_"+bytes(colour).hex()
        palette[key]="#"+bytes(colour).hex()
        scene.add_geometry(trimesh.util.concatenate(meshes),node_name=key,geom_name=key)
    target.write_bytes(scene.export(file_type="glb"))
    sidecar.write_text(json.dumps({"name":"Vault hatch","parts":palette}),encoding="utf-8")
    return "res://assets/props/portal2/vault_hatch/vault_hatch.glb"


def industrial_approach(row,kind,hint,stage_id,library,box,prop,walk):
    is_vault=kind=="vault_entry"
    items=[]
    steel="#343e44" if is_vault else "#2e3e48"
    worn="#746651" if is_vault else "#5e686b"
    rail="#686755" if is_vault else "#69777c"
    def part(x,y,z,w,h,d,col,solid=False):
        box(items,[x,y,z],[w,h,d],col,**({} if solid else {"ghost":1}))
    def runway(x1,x2,z1,z2,y):
        part((x1+x2)/2,y-.13,(z1+z2)/2,x2-x1,.26,z2-z1,steel,True)
        for i in range(math.ceil((z2-z1)/.36)):
            part((x1+x2)/2,y+.004,z1+.10+i*.36,x2-x1,.012,.055,worn)
        for k in range(math.ceil((x2-x1)/.38)):
            part(x1+.10+k*.38,y+.013,(z1+z2)/2,.035,.01,z2-z1,rail)
    def fence(x1,z1,x2,z2,y):
        dx,dz=x2-x1,z2-z1
        for height in (.45,1.02):
            part((x1+x2)/2,y+height,(z1+z2)/2,abs(dx)+.055,.067,abs(dz)+.055,rail)
        steps=max(1,int((abs(dx)+abs(dz))/1.45))
        for i in range(steps+1):
            part(x1+dx*i/steps,y+.51,z1+dz*i/steps,.076,1.04,.076,steel)
    def girder(x,z):
        part(x,.15,z,.37,14,.37,steel)
        for dx in (-.22,.22):
            part(x+dx,.15,z,.12,14,.59,worn)
    def fixture(x,y,z):
        part(x,y,z,1.69,1.12,.25,steel)
        for j in range(3):
            for k in range(4):
                box(items,[x-.55+k*.36,y-.34+j*.34,z+.15],[.28,.22,.075],
                    "#f4f2ce" if is_vault else "#cde5ff",ghost=1,glow=1)
    # Shafts are deep enough for the relative height of the player, conveyor and exit
    # platform to read. A fall returns to the entrance by the standard relay retry.
    for x in (-9.0,9.0):
        part(x,.5,-1,.42,18,24,steel,True)
        for z in (-10,-5,0,5,10):
            girder(x*.96,z)
    for z in (-11.6,10.6):
        part(0,.4,z,18.3,18,.36,steel,True)
    part(0,-7.7,-.5,18,.27,22,"#181e24",True)
    for z in (-9,-4,1,6):
        part(0,8.8,z,18,.37,.35,steel)
    start=[5.2,2.6,7.4]
    goal=[-4.2,2.6,-8.8]
    relay={"name":row["map"],"hint":hint,"projector":True,"projector_channels":2,"kill_y":-4,"yaw":24}
    if is_vault:
        start=[4.0,2.6,4.6]
        runway(2.5,7.5,1.55,9.25,2.6)
        runway(-6.6,-1.0,-10.45,-5.25,2.6)
        fence(2.55,2.05,2.55,8.7,2.6)
        fence(-6.4,-9.4,-6.4,-5.5,2.6)
        items.append({"glb":vault_mesh(library),"p":[-3.55,4.18,-10.80],"scale":1.28,"ghost":1})
        for x in (1.05,2.82):
            girder(x,-9.60)
        fixture(5.0,6.15,-7.45)
        # Two draped supply leads run between the high floodlight and upper wall.
        for x in (3.9,4.45):
            for j in range(19):
                z=-9+j*.61
                y=7.5-1.95*math.sin(math.pi*j/18)
                part(x,y,z,.053,.28,.65,"#20272b")
        for x in (-5.65,-3.15):
            part(x,-2.52,-6,.24,9.85,.38,worn)
        prop(items,"arched_grille",[-4.15,2.6,-10.15],1.16,solid=True)
        # Position the near portal to the side of the camera-hatch sightline.
        items.extend([{"relay_surface":"departure","p":[7.13,3.86,4.1],"s":[.22,2.7,2.4],"relay_normal":[-1,0,0],"c":"#919584"},
                      {"relay_surface":"landing","p":[-1.73,3.86,-8.55],"s":[2.15,2.7,.22],"relay_normal":[0,0,1],"c":"#9c9c89"}])
        relay["yaw"]=13
        relay["required_crossings"]=1
        actions=[{"wait":.28},walk(3.1,2.6,3.9),{"shoot":1,"aim":[-1.73,3.88,-8.44]},
                 walk(5.15,2.6,4.1),{"shoot":0,"aim":[7.02,3.86,4.1]},
                 {"walk_through":[7.02,3.86,4.1],"axis":[1,0,0]},{"wait":.45},{"crossings":1},
                 walk(-4.2,2.6,-7.12),{"walk":goal}]
        events=[]
    else:
        start=[5.2,2.6,5.85]
        runway(4.0,6.45,-5.6,9.25,2.6)
        runway(-5.78,6.45,-8.15,-5.5,2.6)
        runway(-5.78,-2.75,-10.1,-8.1,2.6)
        fence(4.0,-5.4,4.0,8.9,2.6)
        fence(6.45,-7.9,6.45,8.9,2.6)
        fence(-5.54,-5.53,3.8,-5.53,2.6)
        fence(-2.52,-8.1,6.1,-8.1,2.6)
        for x in (-6.25,2.85):
            for z in (-8.8,0.75):
                girder(x,z)
        # Conveyor and scanning enclosure sit below the player on the opposite
        # side of the void; the operator traverses the working route around them.
        for z in (-2.25,-.55):
            part(-2.5,.83,z,10.5,.16,.11,rail)
        for j in range(17):
            x=-7.35+j*.61
            part(x,.86,-1.4,.13,.12,1.88,worn)
        for x in (-4.3,-1.55):
            prop(items,"graphite_tripod" if x< -2 else "chalk_tripod",[x,.99,-1.4],1.23,solid=True)
        prop(items,"deck_switch_open_ring",[-3.4,.99,-1.38],1.2)
        for k in range(14):
            angle=math.tau*k/14
            box(items,[-3.4+.62*math.cos(angle),1.27,-1.38+.62*math.sin(angle)],
                [.23,.052,.21],"#59c8ff",ghost=1,glow=1)
        part(-3.4,5.96,-1.4,1.65,.54,1.4,worn)
        for x in (-3.87,-2.93):
            part(x,4.35,-1.40,.11,3,.13,worn)
        prop(items,"open_instrument_housing",[-3.4,2.82,-1.4],1.8)
        for offset in (-.54,.54):
            part(-3.4+offset,3.55,-1.52,.25,.86,.73,rail)
            part(-3.4+offset*.82,3.05,-1.32,.43,.22,.64,steel)
        for x in (-7.75,-6.65,-5.55,-4.45):
            part(x,2.16,-6.13,1.08,2.59,.11,"#939a8d")
        runway(-8.4,-2.8,-6,-3.85,.9)
        for x in (-7.6,-5.6,-3.6):
            part(x,3,-5.72,.09,3.8,.11,rail)
        for y in (1.08,3.96):
            part(-5.63,y,-5.72,5.33,.1,.11,rail)
        for x in (-6.95,-5.2):
            prop(items,"chalk_tripod",[x,.91,-4.97],1.15,solid=True)
        part(-5.55,4.05,-5.74,5.7,.29,.9,worn)
        box(items,[-5.55,3.89,-5.43],[3.9,.059,.093],"#accad4",ghost=1,glow=1)
        for step in range(16):
            part(1.38,2.95+step*.22,-4+step*.41,1.45,.12,.46,worn)
        fixture(2.72,4.95,-.48)
        relay["yaw"]=36
        actions=[{"wait":.28},walk(5.18,2.6,-6.65),walk(-4.16,2.6,-6.65),{"walk":goal}]
        events=[]
    relay["guide"]=copy.deepcopy(actions)
    level={"start":start,"goal":goal,"goal_reach":.55,"relay":relay,"items":items,
           "sky":"#28323b","ambient":"#868c8c" if is_vault else "#778692","sun":[-52,-35]}
    return ({"section":stage_id,"source_map":row["map_id"],"title":row["map"],
             "chapter":row["chapter_or_course"],"objective":hint,"level":level},
            {"section":stage_id,"actions":actions,"required_events":events,"goal":goal})

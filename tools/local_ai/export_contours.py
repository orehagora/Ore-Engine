from pathlib import Path
import sys,json,math,bpy,bmesh
folder=Path(sys.argv[-1]).resolve()
spec=json.loads((folder/'contours.json').read_text())
bpy.ops.object.select_all(action='SELECT')
bpy.ops.object.delete(use_global=False)
node_colors={}
paint_path=folder/"paint.json"
tint_path=folder/"paint-tint.json"
paint_tint=json.loads(tint_path.read_text()) if tint_path.exists() else "#ffffff"
layout_path=folder/"paint-layout.json"
layout=json.loads(layout_path.read_text()) if layout_path.exists() else {}
paint=json.loads(paint_path.read_text()) if paint_path.exists() else {}
for part in spec['parts']:
    outline=part['outline']
    n=len(outline)
    rings=part['rings']
    verts=[]
    for depth,su,sv,du,dv in rings:
        for u,v in outline:
            a,b=u*su+du,v*sv+dv
            x,y,z={'y':(a,depth,b),'z':(a,b,depth),'x':(depth,a,b)}[part['axis']]
            verts.append((x,-z,y))
    faces=[]
    for j in range(len(rings)-1):
        for i in range(n):
            a=j*n+i;b=j*n+(i+1)%n
            faces.append((a,b,b+n,a+n))
    if len(rings)>1 and part['cap_start']:faces.append(list(reversed(range(n))))
    if part['cap_end'] or len(rings)==1:faces.append(list(range(len(verts)-n,len(verts))))
    assert faces
    mat=bpy.data.materials.new(part['name'])
    rgb=bytes.fromhex(part['color'].lstrip('#'))
    mat.diffuse_color=(*[((x/255+.055)/1.055)**2.4 if x>10 else x/3294.6 for x in rgb],1)
    mat.use_nodes=True
    shader=next(n for n in mat.node_tree.nodes if n.type=='BSDF_PRINCIPLED')
    shader.inputs['Base Color'].default_value=mat.diffuse_color
    shader.inputs['Roughness'].default_value=1.0
    painted = part['name'] in paint
    if painted:
        tex = mat.node_tree.nodes.new("ShaderNodeTexImage")
        tex.image = bpy.data.images.load(str(folder / paint[part['name']]))
        tile_size = tex.image.size[1]
        tex.image.pack()
        tex.interpolation = "Closest"
        mat.node_tree.links.new(tex.outputs["Color"], shader.inputs["Base Color"])
    for i,(x,y,z) in enumerate(part['copies']):
        mesh=bpy.data.meshes.new(part['name'])
        mesh.from_pydata(verts,[],faces)
        mesh.validate();mesh.update()
        bm=bmesh.new();bm.from_mesh(mesh);bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces));bm.to_mesh(mesh);bm.free()
        obj=bpy.data.objects.new(part['name'],mesh)
        bpy.context.collection.objects.link(obj)
        obj.location=(x,-z,y)
        node_colors[obj.name]=paint_tint if painted else '#'+part['color'].lstrip('#')
        mesh.materials.append(mat)
        uv=mesh.uv_layers.new(name='Ore material UV')
        lo=[min(v[j] for v in verts) for j in range(3)]
        hi=[max(v[j] for v in verts) for j in range(3)]
        for poly in mesh.polygons:
            normal=poly.normal
            axis=max(range(3),key=lambda j:abs(normal[j]))
            axes=[a for a in range(3) if a!=axis]
            for idx in poly.loop_indices:
                pt=mesh.vertices[mesh.loops[idx].vertex_index].co
                if painted:
                    # Blender X,Y,Z correspond to Ore X,-Z,Y. Atlas tiles show side, top, front.
                    tile, horizontal, vertical = [(0,1,2),(2,0,2),(1,0,1)][axis]
                    u=(pt[horizontal]-lo[horizontal])/max(1e-9,hi[horizontal]-lo[horizontal])
                    v=(pt[vertical]-lo[vertical])/max(1e-9,hi[vertical]-lo[vertical])
                    if part["name"] in layout and "corners" in layout[part["name"]]:
                        row=layout[part["name"]]
                        tl,tr,br,bl=row["corners"]["xyz"[tile]]
                        target=[(1-v)*((1-u)*bl[k]+u*br[k])+v*((1-u)*tl[k]+u*tr[k]) for k in (0,1)]
                        aw,ah=row["size"]
                        uv.data[idx].uv=((target[0]+.5)/aw,1-(target[1]+.5)/ah)
                    elif part["name"] in layout:
                        row=layout[part["name"]]
                        left,top,w,h=row["rects"]["xyz"[tile]]
                        aw,ah=row["size"]
                        uv.data[idx].uv=((left+.5+(w-1)*u)/aw,1-(top+.5+(h-1)*(1-v))/ah)
                    else:
                        uv.data[idx].uv=((tile+(0.5+(tile_size-1)*u)/tile_size)/3,(0.5+(tile_size-1)*v)/tile_size)
                    continue
                uv_scale=part.get('uv_scale',3)
                uv.data[idx].uv=(pt[axes[0]]*uv_scale,pt[axes[1]]*uv_scale)
(folder/'node-colors.json').write_text(json.dumps(node_colors))
bpy.ops.wm.save_as_mainfile(filepath=str(folder/'model.blend'))
bpy.ops.export_scene.gltf(filepath=str(folder/'model.glb'),export_format='GLB')

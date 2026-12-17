"""Static mesh reconstruction for approved orthographic character sheets. Run in Ore's modelling venv."""
import argparse
import hashlib
import io
import json
import math
from pathlib import Path
import subprocess
import sys
from uuid import uuid4

import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage
from skimage.measure import marching_cubes
import trimesh

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "work/local-ai/character-deps"))
sys.path.insert(0, str(ROOT / "tools"))
from character_review import (F5_BINARIES, MODEL_URI, capture_digest, registered_camera,
                              registered_evidence, registered_scene, validate_native_image)
from character_registration import supplementary_patches, validate_supplementary_faces
from local_ai.character_skin import pack_skin, validated_binding

VIEWS = ("front", "side", "top")


def silhouette(path):
    rgba = np.array(Image.open(path).convert("RGBA"))
    rgb = rgba[:, :, :3]
    if rgba[:, :, 3].min() < 128:
        mask = rgba[:, :, 3] >= 128
    else:
        border = np.vstack((rgb[0],rgb[-1],rgb[:,0],rgb[:,-1])).astype(float)
        delta = np.linalg.norm(rgb-np.median(border,axis=0),axis=2)
        limit = max(13, np.percentile(np.linalg.norm(border-np.median(border,axis=0),axis=1),99)+4)
        if limit > 55:
            raise ValueError(f"{path.name} requires transparency or a clean background")
        mask = delta > limit
    objects,n = ndimage.label(mask)
    if not n:
        raise ValueError("Empty silhouette "+path.name)
    counts = np.bincount(objects.ravel())
    mask = (counts[objects] > mask.size*.0003) & (objects>0)
    if not mask.any() or mask[0].any() or mask[-1].any() or mask[:,0].any() or mask[:,-1].any():
        raise ValueError("Unclear or clipped silhouette "+path.name)
    yy,xx=np.where(mask)
    box = (slice(yy.min(),yy.max()+1),slice(xx.min(),xx.max()+1))
    mask=mask[box]
    nearest = ndimage.distance_transform_edt(~mask,return_distances=False,return_indices=True)
    return mask,rgb[box][tuple(nearest)], [int(xx.min()),int(yy.min()),int(xx.max()+1),int(yy.max()+1)]


def hull(views,size,budget):
    nx,ny,nz=np.maximum(12,np.rint(size/size.max()*144).astype(int))
    masks=[]
    for (mask,_,_),wh in zip(views, [(nx,ny),(nz,ny),(nx,nz)]):
        masks.append(np.array(Image.fromarray(mask).resize(wh,Image.Resampling.NEAREST)))
    front,side,top=masks
    # Volume order X right, Y up, Z forward. Side looks left, top looks down the image.
    vox=front[::-1].T[:,:,None] & side[::-1,::-1][None,:,:] & top.T[:,None,:]
    projections=[vox.any(2).T[::-1],vox.any(0)[::-1,::-1],vox.any(1).T]
    coverage=[float(p.sum()/m.sum()) for p,m in zip(projections,masks)]
    if min(coverage)<.80:
        raise ValueError(f"Inconsistent silhouettes, retained fractions {coverage}")
    # Signed-distance rounding constrained by the thickness of each measured section.
    # Keep narrow features such as ear tips, legs and gaps at the measured pixel bounds.
    def signed(mask):
        padded=np.pad(mask,1)
        return (ndimage.distance_transform_edt(padded)-ndimage.distance_transform_edt(~padded))[1:-1,1:-1].astype("float32")
    a=signed(front)[::-1].T[:,:,None]
    b=signed(side)[::-1,::-1][None,:,:]
    c=signed(top).T[:,None,:]
    def intersect(a,b,r):
        return np.minimum(a,b)-np.maximum(r-np.abs(a-b),0)**2/(4*r)
    radius=ndimage.maximum_filter(ndimage.distance_transform_edt(np.pad(vox,1))[1:-1,1:-1,1:-1],size=29)
    radius=np.maximum(1.,(radius-10)*1.15).astype("float32")
    field=intersect(intersect(a,b,radius),c,radius)
    density=ndimage.gaussian_filter(np.pad(field,4,constant_values=-2),.8)+.5
    v,f,_,_=marching_cubes(density,.5,allow_degenerate=False)
    mesh=trimesh.Trimesh((v-3.5)/[nx,ny,nz]*size,f)
    mesh.fix_normals(multibody=True)
    mesh=mesh.simplify_quadric_decimation(face_count=min(len(f),budget))
    # Collapsing a thin edge can leave a zero-volume pair with opposite windings.
    _,idx,cnt=np.unique(np.sort(mesh.faces,axis=1),axis=0,return_inverse=True,return_counts=True)
    if np.any(cnt>1):
        for pair in np.flatnonzero(cnt>1):
            normals=mesh.face_normals[idx==pair]
            if len(normals)!=2 or normals[0]@normals[1]>-.999:
                raise ValueError("Ambiguous duplicate face after simplification")
        mesh.update_faces(cnt[idx]==1)
        mesh.remove_unreferenced_vertices()
    mesh.fix_normals(multibody=True)
    if not mesh.is_volume or mesh.body_count!=1:
        raise ValueError(f"Found {mesh.body_count} components, watertight={mesh.is_watertight}, volume={mesh.is_volume}. Check thin attachments and view alignment.")
    mesh.apply_translation(-mesh.bounds[0])
    mesh.vertices*=size/mesh.extents
    mesh.apply_translation(-size*[.5,0,.5])
    return mesh,coverage


def paint(mesh,views,folder):
    atlas=Image.new('RGB',(sum(im.shape[1]+16 for _,im,_ in views),max(im.shape[0] for _,im,_ in views)+16))
    vert=mesh.triangles.reshape((-1,3))
    x,y,z=((vert-mesh.bounds[0])/mesh.extents).T
    normal=mesh.face_normals
    # The camera-facing surfaces use their own image. Opposite flanks share profile texels.
    weights=np.c_[normal[:,2],abs(normal[:,0]),normal[:,1]]
    ids=np.argmax(weights,axis=1)
    ids[(normal[:,2]<-.65)&(normal[:,1]<.5)]=1
    shifts=np.zeros_like(x)
    overrides=folder/'patches.json'
    if overrides.exists():
        centres=(mesh.triangles_center-mesh.bounds[0])/mesh.extents
        for patch in json.loads(overrides.read_text()):
            region=((centres>=patch['min'])&(centres<=patch['max'])).all(axis=1)
            if 'from' in patch:
                region &= ids==VIEWS.index(patch['from'])
            ids[region]=VIEWS.index(patch['use'])
            shifts[np.repeat(region,3)]=patch.get('offset_v',0)
    ids=np.repeat(ids,3)
    uv=np.empty((len(vert),2))
    offset=0
    mapping={}
    for i,((_,im,box),u,v) in enumerate(zip(views,(x,1-z,x),(1-y,1-y,z))):
        h,w=im.shape[:2]
        atlas.paste(Image.fromarray(np.pad(im,((8,8),(8,8),(0,0)),mode='edge')),(offset,0))
        mapping[VIEWS[i]]=dict(source=box,atlas=[offset+8,8,w,h])
        valid=ids==i
        uv[valid,0]=(offset+8.5+u[valid]*(w-1))/atlas.width
        uv[valid,1]=1-(8.5+np.clip(v[valid]+shifts[valid],0,1)*(h-1))/atlas.height
        offset+=w+16
    atlas.save(folder/'atlas.png')
    (folder/'mapping.json').write_text(json.dumps(mapping,indent=2))
    visual=trimesh.visual.TextureVisuals(uv=uv,image=atlas)
    return trimesh.Trimesh(vert,np.arange(len(vert)).reshape((-1,3)),visual=visual,process=False)


def registered_inputs(geometry_path,size,budget,*,geometry_hash=None):
    raw = geometry_path.read_bytes()
    if geometry_hash is not None and hashlib.sha256(raw).hexdigest() != geometry_hash:
        raise ValueError("Changed effective registered geometry")
    geometry=json.loads(raw.decode('utf-8-sig'))
    vertices=np.asarray(geometry['vertices'],dtype=float)
    faces=np.asarray(geometry['faces'])
    if (vertices.ndim!=2 or vertices.shape[1]!=3 or not np.isfinite(vertices).all()
            or faces.ndim!=2 or faces.shape[1]!=3 or faces.dtype.kind not in 'iu'
            or not 1<=len(faces)<=budget or faces.min()<0 or faces.max()>=len(vertices)
            or len(np.unique(faces))!=len(vertices)):
        raise ValueError('Invalid registered vertices, faces or triangle budget')
    mesh=trimesh.Trimesh(vertices,faces,process=False)
    if (not np.allclose(mesh.extents,size,rtol=0,atol=1e-5)
            or abs(mesh.bounds[0,1])>1e-5 or not mesh.is_volume
            or not np.isfinite(mesh.area_faces).all() or np.any(mesh.area_faces<=0)
            or len(np.unique(np.sort(faces,axis=1),axis=0))!=len(faces)
            or any(not part.is_volume for part in mesh.split(only_watertight=False))):
        raise ValueError('Registered geometry must retain its dimensions, deck root and closed winding')
    mesh.metadata['solid_faces'] = [group.tolist() for group in
        trimesh.graph.connected_components(mesh.face_adjacency, nodes=np.arange(len(faces)))]
    validate_interfaces(mesh,geometry)
    validate_channels(mesh,geometry.get('channels',{}))
    if '_registered_export' in geometry:
        if geometry_hash is None:
            raise ValueError('Registered export requires hash-bound effective geometry')
        export = geometry['_registered_export']
        if export['patches']:
            validate_supplementary_faces(geometry, export['patches'], export['faces'])
        mesh.metadata['registered_export'] = export
        mesh.metadata['registered_export_hash'] = geometry_hash
        if 'binding' in export:
            mesh.metadata['registered_binding'] = validated_binding(export['binding'], len(vertices))
    return mesh,geometry['paint']


def triangles_touch(a, b):
    """Separating axes for two triangles, including coplanar boundaries."""
    edges = np.roll(a, -1, axis=0)-a
    sides = np.roll(b, -1, axis=0)-b
    na, nb = np.cross(edges[0],edges[1]), np.cross(sides[0],sides[1])
    axes = np.vstack((na,nb,np.cross(edges[:,None],sides).reshape(-1,3),
                      np.cross(na,edges),np.cross(nb,sides)))
    length = np.linalg.norm(axes,axis=1)
    axes = axes[length>1e-14]/length[length>1e-14,None]
    x,y = a@axes.T,b@axes.T
    return not np.any((x.max(axis=0)<y.min(axis=0)-1e-8) | (y.max(axis=0)<x.min(axis=0)-1e-8))


def triangle_contact(a, b):
    """Return the vertices of the shared point, segment or coplanar polygon."""
    epsilon = 1e-10
    edges = np.roll(b, -1, axis=0)-b
    normal = np.cross(edges[0], edges[1])
    normal /= np.linalg.norm(normal)
    distances = (a-b[0])@normal
    distances[abs(distances)<=epsilon] = 0
    # Take the section of a in b's plane, retaining all of a if coplanar.
    polygon = []
    for i, start in enumerate(a):
        j = (i+1)%3
        if distances[i]==0:
            polygon.append(start)
        elif distances[i]*distances[j]<0:
            polygon.append(start+(a[j]-start)*(distances[i]/(distances[i]-distances[j])))

    # Clip that section against each inward edge half-plane of b.
    for origin, edge in zip(b, edges):
        if not polygon:
            break
        inward = np.cross(normal, edge)/np.linalg.norm(edge)
        distances = (np.asarray(polygon)-origin)@inward
        distances[abs(distances)<=epsilon] = 0
        clipped = []
        for i, start in enumerate(polygon):
            j = (i+1)%len(polygon)
            if distances[i]>=0:
                clipped.append(start)
            if distances[i]*distances[j]<0:
                clipped.append(start+(polygon[j]-start)*(distances[i]/(distances[i]-distances[j])))
        polygon = clipped
    return np.asarray(polygon)


def strictly_inside(point, triangles):
    delta = triangles-point
    lengths = np.linalg.norm(delta,axis=2)
    if lengths.min()<1e-8:
        return False
    a,b,c = (delta/lengths[:,:,None]).transpose(1,0,2)
    determinant = np.einsum('ij,ij->i',a,np.cross(b,c))
    denominator = 1+(a*b+b*c+c*a).sum(axis=1)
    return abs(np.arctan2(determinant,denominator).sum())>math.pi*1.9


def validate_interfaces(mesh, geometry):
    components = geometry.get('components')
    if components is None:
        return
    groups = {frozenset(group) for group in mesh.metadata['solid_faces']}
    owned = {name:frozenset(group) for name,group in components.items()}
    if (groups != set(owned.values()) or len(groups)!=len(components)
            or any(len(group)!=len(owned[name]) for name,group in components.items())):
        raise ValueError('Registered component ownership disagrees with closed topology')
    mesh.metadata['solid_names'] = {tuple(sorted(group)):name for name,group in components.items()}
    interfaces = {}
    for item in geometry['interfaces']:
        names = item['components']
        pair = frozenset(names)
        bounds = np.asarray(item['bounds_tyn'],dtype=float)
        if (len(names)!=2 or len(pair)!=2 or not pair<=components.keys()
                or pair in interfaces or bounds.shape!=(3,2)
                or not np.isfinite(bounds).all() or np.any(bounds[:,0]>bounds[:,1])):
            raise ValueError('Invalid registered mating interface')
        # Ledger entries are mesh face IDs ordered by the interface's components.
        ledger = None
        if 'face_pairs' in item:
            first_name,second_name = names
            entries = item['face_pairs']
            if not isinstance(entries,list) or not entries:
                raise ValueError('Invalid registered interface face ledger')
            ledger = set()
            for faces in entries:
                if (not isinstance(faces,list) or len(faces)!=2
                        or any(type(face) is not int for face in faces)
                        or faces[0] not in owned[first_name] or faces[1] not in owned[second_name]):
                    raise ValueError('Invalid registered interface face ownership')
                ledger.add(tuple(sorted(faces)))
            if len(ledger)!=len(entries):
                raise ValueError('Invalid registered interface face ledger')
        interfaces[pair] = bounds,ledger
    triangles = mesh.triangles*np.array([-1,1,1])
    for index,(name,group) in enumerate(components.items()):
        a = triangles[group]
        for other,other_group in list(components.items())[index+1:]:
            b = triangles[other_group]
            pair = frozenset((name,other))
            bounds,ledger = interfaces.get(pair,(None,None))
            amin,amax = a.min(axis=1),a.max(axis=1)
            bmin,bmax = b.min(axis=1),b.max(axis=1)
            touched = False
            witnessed = set()
            for i,first in enumerate(a):
                hits = np.flatnonzero(np.all((amax[i]>=bmin-1e-8)&(bmax>=amin[i]-1e-8),axis=1))
                for j in hits:
                    contact = triangle_contact(first,b[j])
                    if not len(contact):
                        continue
                    touched = True
                    face_pair = tuple(sorted((group[i],other_group[j])))
                    if (bounds is None or (ledger is not None and face_pair not in ledger)
                            or np.any(contact<bounds[:,0]-1e-7) or np.any(contact>bounds[:,1]+1e-7)):
                        raise ValueError('Excluded component intersection: '+name+' / '+other)
                    witnessed.add(face_pair)
            # Boundary intersections catch crossing shells. A wholly enclosed shell
            # has no crossing, so test containment separately.
            if not touched and (strictly_inside(a[0,0],b) or strictly_inside(b[0,0],a)):
                raise ValueError('Excluded enclosed component: '+name+' / '+other)
            if bounds is not None and not touched:
                raise ValueError('Missing contact at registered interface: '+name+' / '+other)
            if ledger is not None and witnessed!=ledger:
                raise ValueError('Missing face contact at registered interface: '+name+' / '+other)
            if {tuple(p) for p in a.reshape(-1,3)}=={tuple(p) for p in b.reshape(-1,3)}:
                raise ValueError('Coincident registered solids')


def channel_polygon(triangle, length):
    polygon = list(triangle)
    for plane,sign in ((0,1),(length,-1)):
        clipped = []
        for a,b in zip(polygon,polygon[1:]+polygon[:1]):
            da,db = sign*(a[2]-plane), sign*(b[2]-plane)
            if da>=0:
                clipped.append(a)
            if (da>=0)!=(db>=0):
                clipped.append(a+(b-a)*(da/(da-db)))
        polygon = clipped
    return np.asarray(polygon)


def validate_channels(mesh, channels):
    triangles = mesh.triangles*np.array([-1,1,1])
    for name, channel in channels.items():
        start,end = np.asarray(channel['start']),np.asarray(channel['end'])
        axis = end-start
        length = np.linalg.norm(axis)
        radius = channel['radius']
        if not math.isfinite(length) or length<=0 or not math.isfinite(radius) or radius<=0:
            raise ValueError('Invalid registered channel '+name)
        axis = axis/length
        helper = np.eye(3)[np.argmin(abs(axis))]
        u = np.cross(axis,helper)
        u /= np.linalg.norm(u)
        coords = (triangles-start)@np.array([u,np.cross(axis,u),axis]).T
        candidates = (coords[:,:,2].max(axis=1)>=0)&(coords[:,:,2].min(axis=1)<=length)
        for triangle in coords[candidates]:
            polygon = channel_polygon(triangle,length).reshape(-1,3)[:,:2]
            origin = np.zeros(2)
            if len(polygon)>=3 and polygon_location(origin,polygon)>0:
                raise ValueError('Obstructed registered channel '+name)
            for a,b in zip(polygon,np.roll(polygon,-1,axis=0)):
                edge = b-a
                scale = np.dot(edge,edge)
                nearest = a if not scale else a+edge*np.clip(-np.dot(a,edge)/scale,0,1)
                if np.linalg.norm(nearest)<radius-1e-8:
                    raise ValueError('Obstructed registered channel '+name)


def cross2(a, b):
    return a[0]*b[1]-a[1]*b[0]


def polygon_location(point, polygon):
    """Return -1 outside, 0 on the boundary, and 1 inside."""
    inside = False
    for a, b in zip(polygon, np.roll(polygon, -1, axis=0)):
        edge, offset = b-a, point-a
        if abs(cross2(edge, offset)) <= 1e-10 and np.dot(point-a, point-b) <= 1e-10:
            return 0
        if (a[1] > point[1]) != (b[1] > point[1]):
            inside ^= point[0] < a[0]+(point[1]-a[1])*edge[0]/edge[1]
    return 1 if inside else -1


def edge_samples(triangle, polygon):
    """Witness each interval of the triangle boundary cut by polygon edges."""
    for a, b in zip(triangle, np.roll(triangle, -1, axis=0)):
        edge = b-a
        stops = [0., 1.]
        for c, d in zip(polygon, np.roll(polygon, -1, axis=0)):
            side = d-c
            determinant = cross2(edge, side)
            if determinant:
                t = cross2(c-a, side)/determinant
                u = cross2(c-a, edge)/determinant
                if 0 < t < 1 and 0 <= u <= 1:
                    stops.append(t)
            elif abs(cross2(c-a, edge)) <= 1e-10:
                stops.extend(t for p in (c,d) if 0 < (t := np.dot(p-a, edge)/np.dot(edge, edge)) < 1)
        stops.sort()
        yield a
        for lo, hi in zip(stops, stops[1:]):
            yield a+edge*((lo+hi)/2)


def continuous_paint(triangle, boundary, cuts):
    if any(polygon_location(p, boundary) < 0 for p in edge_samples(triangle, boundary)):
        return False
    for cut in cuts:
        if (any(polygon_location(p, cut) > 0 for p in edge_samples(triangle, cut))
                or any(polygon_location(p, triangle) > 0 for p in cut)
                or polygon_location(triangle.mean(axis=0), cut) > 0):
            return False
    return True


def simple_source_polygon(polygon):
    edges = list(zip(polygon, np.roll(polygon, -1, axis=0)))
    if not sum(cross2(a, b) for a, b in edges):
        return False
    for i, (a, b) in enumerate(edges):
        for j, (c, d) in enumerate(edges[i+1:], i+1):
            if j == i+1 or (i == 0 and j == len(edges)-1):
                continue
            if (np.all(np.maximum(np.minimum(a, b), np.minimum(c, d)) <=
                       np.minimum(np.maximum(a, b), np.maximum(c, d)))
                    and cross2(b-a, c-a)*cross2(b-a, d-a) <= 0
                    and cross2(d-c, a-c)*cross2(d-c, b-c) <= 0):
                return False
    return True


def serialized_paint(uv, pixel, offset, atlas_size, polygon, cuts, face):
    """Check both float32 UV encodings in the original source coordinate space."""
    orientation = cross2(pixel[1]-pixel[0], pixel[2]-pixel[0])
    flip = np.array([1, -1])
    origin = np.array([0, 1])
    for label, decoded in (
            ('packer', (uv*flip+origin).astype('<f4').astype(float)*flip+origin),
            ('glTF', uv.astype('<f4').astype(float))):
        restored = decoded*atlas_size-offset-.5
        area = cross2(restored[1]-restored[0], restored[2]-restored[0])
        if abs(area) <= 1e-10 or np.sign(area) != np.sign(orientation):
            raise ValueError(f'{label} float32 UV changes orientation at face {face}')
        if not continuous_paint(restored, polygon, cuts):
            raise ValueError(f'{label} float32 UV crosses the source island or exclusion at face {face}')


def registered_paint(mesh, assignments, map_path, source_path, *, render=False):
    raw_map, raw_source = map_path.read_bytes(), source_path.read_bytes()
    surface=json.loads(raw_map.decode('utf-8-sig'))
    export = mesh.metadata.get('registered_export')
    supplementary = set()
    if export is not None:
        if (hashlib.sha256(raw_map).hexdigest() != export['base_map_sha256']
                or hashlib.sha256(raw_source).hexdigest() != export['source_sha256']):
            raise ValueError('Changed registered export source or signed map')
        if export['patches']:
            combined = dict(surface, patches=[*surface['patches'], *export['patches']])
            supplementary = {p['id'] for p in supplementary_patches(surface, combined)}
            surface = combined
    with Image.open(io.BytesIO(raw_source)) as im:
        source=im.convert('RGB')
    if list(source.size)!=surface['source_dimensions_px'] or len(assignments)!=len(mesh.faces):
        raise ValueError('Registered paint requires the original image size and one patch per triangle')
    patches={p['id']:p for p in surface['patches']}
    if len(patches)!=len(surface['patches']):
        raise ValueError('Duplicate registered patch IDs')
    tiles={}
    polygons={}
    mapping={}
    atlas_x=atlas_y=row_height=0
    atlas_width=max(1024,*(p['tile_size_px'][0] for p in patches.values()))
    def tile_key(assignment):
        patch_id = assignment['patch']
        if 'subpatch' not in assignment:
            return patch_id, None
        subpatch = assignment['subpatch']
        if subpatch != 'distinct_eligible_skin_patch':
            raise ValueError('Unknown registered paint subpatch')
        return patch_id, subpatch

    for patch_id, subpatch in dict.fromkeys(map(tile_key, assignments)):
        if patch_id not in patches:
            raise ValueError('Unknown registered patch: '+patch_id)
        p=patches[patch_id]
        if p['kind'] not in ('surface','emission'):
            raise ValueError('Aperture evidence cannot supply paint: '+patch_id)
        if subpatch and not isinstance(p.get(subpatch), dict):
            raise ValueError('Registered eligible hip subpatch is absent from '+patch_id)
        polygon=np.asarray((p[subpatch] if subpatch else p)['source_polygon_px'],dtype=int)
        if patch_id in supplementary and not simple_source_polygon(polygon):
            raise ValueError('Invalid supplementary source polygon for '+patch_id)
        padding=p['padding_px']
        x,y=polygon.min(axis=0)-padding
        w,h=map(int,polygon.max(axis=0)-polygon.min(axis=0)+1+2*padding)
        if not subpatch and p['tile_size_px']!=[w,h]:
            raise ValueError('Invalid registered tile dimensions for '+patch_id)
        tile = patch_id if subpatch is None else patch_id+'/'+subpatch
        mask=Image.new('1',(w,h))
        draw=ImageDraw.Draw(mask)
        draw.polygon([tuple(v) for v in polygon-[x,y]],fill=1)
        cuts=[]
        for exclude in p['subtract_source_polygons']:
            cut=np.asarray(patches[exclude]['source_polygon_px'])-[x,y]
            cuts.append(cut)
            draw.polygon([tuple(v) for v in cut],fill=0)
        inside=np.asarray(mask)
        yy,xx=np.where(inside)
        if (not len(xx) or (xx+x).min()<0 or (yy+y).min()<0
                or (xx+x).max()>=source.width or (yy+y).max()>=source.height):
            raise ValueError('Empty or off-image registered patch '+patch_id)
        tiles[tile]=inside
        polygons[tile]=(polygon-[x,y],cuts)
        if atlas_x+w>atlas_width:
            atlas_x=0
            atlas_y+=row_height
            row_height=0
        mapping[tile]=dict(source_origin=[int(x),int(y)],atlas=[atlas_x,atlas_y,w,h],kind=p['kind'])
        if subpatch:
            mapping[tile].update(parent=patch_id, subpatch=subpatch)
        atlas_x+=w
        row_height=max(row_height,h)
    atlas_size=(atlas_width,atlas_y+row_height)
    uv=np.empty((len(assignments),3,2))
    for i,a in enumerate(assignments):
        patch_id, subpatch = tile_key(a)
        tile = patch_id if subpatch is None else patch_id+'/'+subpatch
        region=mapping[tile]
        x,y,w,h=region['atlas']
        raw=a['pixels']
        if (not isinstance(raw,list) or len(raw)!=3
                or any(not isinstance(pair,list) or len(pair)!=2 or
                       any(type(v) not in (int,float) for v in pair) for pair in raw)):
            raise ValueError('Invalid triangle source coordinates for '+patch_id)
        pixel=np.asarray(raw,dtype=float)-region['source_origin']
        if (not np.isfinite(pixel).all()
                or np.any(pixel<0) or np.any(pixel>[w-1,h-1])):
            raise ValueError('Invalid triangle source coordinates for '+patch_id)
        if abs(cross2(pixel[1]-pixel[0],pixel[2]-pixel[0])) <= 1e-10:
            raise ValueError('Collapsed continuous UV triangle for '+patch_id)
        if not continuous_paint(pixel,*polygons[tile]):
            raise ValueError('Triangle crosses the source island or an exclusion in '+tile)
        uv[i]=(pixel+[x+.5,y+.5])/atlas_size
        if export is not None:
            serialized_paint(uv[i],pixel,[x,y],atlas_size,*polygons[tile],i)
    if not render:
        return
    atlas=Image.new('RGB',atlas_size)
    for patch_id,inside in tiles.items():
        region=mapping[patch_id]
        x,y=region['source_origin']
        ax,ay,w,h=region['atlas']
        # Extend only selected source pixels into padding and excluded regions.
        nearest=ndimage.distance_transform_edt(~inside,return_distances=False,return_indices=True)
        rgb=np.asarray(source.crop((x,y,x+w,y+h)))
        atlas.paste(Image.fromarray(rgb[tuple(nearest)]),(ax,ay))
    uv[:,:,1]=1-uv[:,:,1]
    return atlas, mapping, uv


def validate_registered(geometry_path,map_path,source_path,size,budget,*,render=False,geometry_hash=None):
    check_dimensions(size,budget)
    mesh,assignments=registered_inputs(geometry_path,size,budget,geometry_hash=geometry_hash)
    paint=registered_paint(mesh,assignments,map_path,source_path,render=render)
    return mesh,assignments,paint


def paint_registered(mesh, assignments, paint, folder):
    atlas,mapping,uv=paint
    atlas.save(folder/'atlas.png')
    (folder/'mapping.json').write_text(json.dumps(dict(patches=mapping,faces=assignments),indent=2))
    visual=trimesh.visual.TextureVisuals(uv=uv.reshape((-1,2)),image=atlas)
    metadata = mesh.metadata.copy()
    if 'registered_binding' in metadata:
        local, inverse, weights = metadata['registered_binding']
        metadata['registered_binding'] = local, inverse, weights[mesh.faces.ravel()]
    return trimesh.Trimesh(mesh.triangles.reshape((-1,3)),np.arange(mesh.faces.size).reshape((-1,3)),
                           visual=visual,metadata=metadata,process=False)


def registered_glb(mesh):
    scene=trimesh.Scene()
    parts={}
    binding = mesh.metadata.get('registered_binding')
    part_weights = {}
    for index, faces in enumerate(mesh.metadata['solid_faces']):
        name=mesh.metadata.get('solid_names',{}).get(tuple(sorted(faces)),f'solid-{index}')
        part=mesh.submesh([faces],append=True,repair=False)
        if 'registered_export' in mesh.metadata or binding is not None:
            part.metadata.clear()
        if binding is not None:
            weights = binding[2][mesh.faces[faces].ravel()]
            indices = part.faces.ravel()
            part_weights[name] = np.empty((len(part.vertices), weights.shape[1]))
            part_weights[name][indices] = weights
            if (not np.array_equal(part.triangles, mesh.triangles[faces])
                    or not np.array_equal(part_weights[name][indices], weights)):
                raise ValueError('Registered component loses indexed skin correspondence')
        parts[name]=part
        scene.add_geometry(part,geom_name=name,node_name=name)
    raw=scene.export(file_type='glb')
    loaded=trimesh.load(io.BytesIO(raw),file_type='glb',force='scene',process=False)
    if set(loaded.geometry)!=set(parts):
        raise ValueError('Export altered registered solid ownership')
    for name, part in parts.items():
        matrix, geometry=loaded.graph[name]
        other=loaded.geometry[geometry]
        expected_uv=part.visual.uv[part.faces]
        actual_uv=other.visual.uv[other.faces]
        if (not np.array_equal(matrix,np.eye(4)) or other.faces.shape!=part.faces.shape
                or not np.allclose(part.triangles,other.triangles,rtol=0,atol=1e-6)
                or not np.allclose(expected_uv,actual_uv,rtol=0,atol=1e-7)):
            raise ValueError('Export altered registered positions or UV correspondence')
        original=part.visual.material.image.convert('RGB')
        embedded=other.visual.material.baseColorTexture.convert('RGB')
        if original.size!=embedded.size or original.tobytes()!=embedded.tobytes():
            raise ValueError('Export altered registered atlas samples')
        # UV seams carry independent corners. Rejoin with original indices
        # within this solid only, preserving the submitted topology.
        xyz=np.empty_like(part.vertices)
        xyz[part.faces.ravel()]=other.triangles.reshape(-1,3)
        ends=part.faces.ravel()
        if not np.array_equal(xyz[ends],other.triangles.reshape(-1,3)):
            raise ValueError('Export cracked a registered seam')
        # Painted meshes duplicate UV corners. Weld only inside the part.
        closed=trimesh.Trimesh(xyz,part.faces,process=False)
        closed.merge_vertices(merge_tex=True,merge_norm=True)
        if not closed.is_volume or closed.body_count!=1:
            raise ValueError('Exported registered solid failed topology verification')
    return pack_skin(raw, binding, part_weights) if binding is not None else raw


def calibrated_shell():
    directory = ROOT/"engine/build_f5_99721-185446/direct"
    for name, expected in F5_BINARIES.items():
        path = directory/name
        if not path.is_file() or capture_digest(path) != expected:
            raise ValueError(f"Calibrated registered Ore executable missing or changed: {path}")
    return directory/"OreEngine.exe"


def native_frame(shell, data, scene, out, *, camera=None):
    """Publish only a fresh, decoded frame from a successful invocation."""
    fresh = out.with_name(f".capture-{uuid4().hex}.png")
    mode = "room-registered" if camera is not None else "room"
    scene_digest = capture_digest(scene)
    try:
        subprocess.run([shell, '--data', data, '--judge', mode, scene, '--out', fresh],
                       check=True, timeout=90, creationflags=subprocess.CREATE_NO_WINDOW)
        if camera is not None:
            validate_native_image(fresh, camera)
        else:
            with Image.open(fresh) as frame:
                if frame.format != "PNG" or frame.size != (480, 356):
                    raise ValueError("Unexpected Ore room capture dimensions")
                frame.load()
        if capture_digest(scene) != scene_digest:
            raise ValueError("Ore capture scene changed during rendering")
        fresh.replace(out)
    finally:
        fresh.unlink(missing_ok=True)


def capture(mesh,folder,stage,size,*,registered=False):
    witnesses = {view: folder/(view+'.json') for view in VIEWS}
    exact = {view: registered_camera(path, view) for view, path in witnesses.items()
             if registered and path.is_file()}
    if exact and len(exact) != len(VIEWS):
        raise ValueError("Registered capture requires all three JSON witnesses")
    before = {view: capture_digest(witnesses[view]) for view in exact}
    receipt = folder/(stage+'-registered-capture.json')
    if exact:
        receipt.unlink(missing_ok=True)
    shell = calibrated_shell() if exact else ROOT/'engine/build/bin/RelWithDebInfo/OreEngine.exe'
    data=folder/'ore-data'
    dest=data/'assets/props/study'
    dest.mkdir(exist_ok=True,parents=True)
    (data/'library').mkdir(exist_ok=True)
    (data/'game/sandbox').mkdir(exist_ok=True,parents=True)
    (data/'game/sandbox/creatures.json').write_text('{}')
    if registered:
        raw=registered_glb(mesh)
    else:
        raw=mesh.export(file_type="glb")
        loaded=trimesh.load(io.BytesIO(raw),file_type="glb",force="mesh",process=False)
        if (len(loaded.faces)!=len(mesh.faces) or not np.allclose(loaded.extents,size,atol=1e-5)
                or not np.allclose(mesh.triangles,loaded.triangles,atol=1e-5)):
            raise ValueError("Export altered triangle positions, count or dimensions")
        loaded.merge_vertices(merge_tex=True,merge_norm=True)
        if not loaded.is_volume or loaded.body_count!=1:
            raise ValueError("Exported GLB failed closed geometry verification")
    (dest/'model.glb').write_bytes(raw)
    (folder/(stage+'.glb')).write_bytes(raw)
    record=dict(name='study',path=MODEL_URI,kind='prop',size=size.tolist(),
                triangles=len(mesh.faces),describe='Isolated static character review')
    export = mesh.metadata.get('registered_export')
    if export and 'binding_sha256' in export:
        record.update(binding_sha256=export['binding_sha256'], rig_review='pending')
    (dest/'model.json').write_text(json.dumps(record))
    (data/'assets/index.json').write_text(json.dumps([record]))
    (folder/(stage+'.json')).write_text(json.dumps(record))
    focus=np.array([0,size[1]/2,0])
    poses=dict(front=[0,0,1],side=[1,0,0],top=[0,1,.0001],turn=[-.66,.24,1])
    cameras={}
    for view,direction in poses.items():
        offset=np.array(direction)*size.max()*32
        extent=size.max()*1.2
        cameras[view]=dict(p=(focus+offset).tolist(),look=focus.tolist(),
                           fov=math.degrees(2*math.atan(extent/2/np.linalg.norm(offset))))
    for view,cam in cameras.items():
        scene=dict(cam=cam,sky='#383349',ambient='#cbcbcb' if stage=='model' else '#999999',
                   sun=[-40,-35],items=[dict(glb=record['path'],p=[0,0,0])])
        path=folder/(stage+'-'+view+'-scene.json')
        path.write_text(json.dumps(scene))
        out=folder/(stage+'-'+view+'-ore.png')
        native_frame(shell, data, path, out)
        with Image.open(out) as frame:
            frame.crop((60,41,420,287)).save(folder/(stage+'-'+view+'.png'))
    if exact:
        for view, camera in exact.items():
            stem = stage+'-registered-'+view
            scene = folder/(stem+'-scene.json')
            scene.write_text(json.dumps(registered_scene(camera, stage)), encoding='utf-8')
            native_frame(shell, data, scene, folder/(stem+'.png'), camera=camera)
        calibrated_shell()
        evidence = registered_evidence(folder, stage)
        native_model = capture_digest(dest/'model.glb')
        if (evidence['hashes'][stage+'.glb'] != native_model
                or native_model != hashlib.sha256(raw).hexdigest()
                or any(evidence['hashes'][v+'.json'] != before[v] for v in exact)):
            raise ValueError("Model or registered witness changed during native capture")
        receipt.write_text(json.dumps(evidence, indent=2), encoding='utf-8')


def check_dimensions(size,budget):
    if not np.isfinite(size).all() or size.shape!=(3,) or min(size)<=0 or not 100<=budget<=50000:
        raise ValueError("Require positive XYZ dimensions in metres and a triangle budget")


def build(folder,stage,size,budget,*,registered=False,geometry=None,geometry_hash=None):
    check_dimensions(size,budget)
    if registered:
        mesh,assignments,paint_data=validate_registered(
            geometry or folder/'geometry.json',folder/'surface_map.json',folder/'source.png',size,budget,
            render=stage=='model',geometry_hash=geometry_hash)
    else:
        views=[silhouette(folder/(name+'.png')) for name in VIEWS]
    if stage=="solid":
        if not registered:
            mesh,coverage=hull(views,size,budget)
            print("Silhouette coverage",coverage,"triangles",len(mesh.faces))
        lock = dict(vertices=mesh.vertices,faces=mesh.faces)
        if 'registered_export_hash' in mesh.metadata:
            lock['registered_export_hash'] = mesh.metadata['registered_export_hash']
        np.savez(folder/'locked.npz', **lock)
        mesh.visual=trimesh.visual.TextureVisuals(uv=np.ones((len(mesh.vertices),2))*.5,
                                                image=Image.new('RGB',(4,4),'#8aabc4'))
    else:
        with np.load(folder/'locked.npz') as locked:
            if registered:
                if not (np.array_equal(mesh.vertices,locked['vertices'])
                        and np.array_equal(mesh.faces,locked['faces'])):
                    raise ValueError('Registered geometry changed since solid pass')
                locked_hash = locked['registered_export_hash'].item() if 'registered_export_hash' in locked else None
                if mesh.metadata.get('registered_export_hash') != locked_hash:
                    raise ValueError('Registered export inputs changed since solid pass')
                mesh=paint_registered(mesh,assignments,paint_data,folder)
            else:
                mesh=trimesh.Trimesh(locked['vertices'],locked['faces'],process=False)
                if not np.allclose(mesh.extents,size):
                    raise ValueError('Changed dimensions since solid pass')
                mesh=paint(mesh,views,folder)
    capture(mesh,folder,stage,size,registered=registered)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder",type=Path)
    parser.add_argument("stage",choices=['solid','model','validate'])
    parser.add_argument("--size",nargs=3,type=float,required=True)
    parser.add_argument("--budget",type=int,required=True)
    parser.add_argument("--registered",action="store_true")
    parser.add_argument("--geometry",type=Path,help="Effective geometry for registered construction")
    parser.add_argument("--geometry-sha256",help="Expected SHA-256 of effective geometry bytes")
    parser.add_argument("--inputs",nargs=3,type=Path,metavar=('GEOMETRY','SURFACE_MAP','SOURCE'))
    a=parser.parse_args()
    if a.stage=='validate':
        if not a.inputs:
            parser.error("validate requires --inputs GEOMETRY SURFACE_MAP SOURCE")
        validate_registered(*a.inputs,np.asarray(a.size),a.budget,geometry_hash=a.geometry_sha256)
    else:
        if a.geometry is not None and not a.registered:
            parser.error("--geometry requires registered construction")
        if (a.geometry is None) != (a.geometry_sha256 is None):
            parser.error("--geometry and --geometry-sha256 are required together for construction")
        build(a.folder.resolve(),a.stage,np.asarray(a.size),a.budget,registered=a.registered,
              geometry=a.geometry,geometry_hash=a.geometry_sha256)

"""Measure the native Ore render against its reference texels on visible mesh triangles."""
import json
from pathlib import Path
import subprocess

import cv2
import numpy as np
from PIL import Image
import trimesh

from model_prop import ROOT, FLAGS, worker_environment


def surface_pixels(scene, eye, target, width=360, height=246, fov=32):
    direction = eye - target
    direction /= np.linalg.norm(direction)
    right = np.cross([0., 1., 0.], direction)
    right /= np.linalg.norm(right)
    up = np.cross(direction, right)
    focal = height / (2 * np.tan(np.radians(fov * .5)))
    depth_buffer = np.full((height,width), np.inf)
    owners = np.full((height,width), -1, dtype=int)
    uv_buffer = np.zeros((height,width,2))
    nodes = list(scene.graph.nodes_geometry)
    for index,node in enumerate(nodes):
        transform, geometry = scene.graph[node]
        mesh = scene.geometry[geometry]
        world = trimesh.transform_points(mesh.vertices, transform)
        relative = world-eye
        depths = -relative @ direction
        xy = np.column_stack([width/2 + focal*(relative@right)/depths, height/2 - focal*(relative@up)/depths])
        # The native shader snaps normalized device positions to a 320 by 240 subgrid.
        snap = np.array([width/640,height/480])
        xy = np.rint(xy/snap)*snap
        for face in mesh.faces:
            if np.any(depths[face] <= 0):
                continue
            a,b,c = xy[face]
            lo = np.maximum(0,np.floor(np.min(xy[face],axis=0)).astype(int))
            hi = np.minimum([width,height],np.ceil(np.max(xy[face],axis=0)).astype(int))
            if np.any(lo>=hi):
                continue
            x,y = np.meshgrid(np.arange(lo[0],hi[0])+.5,np.arange(lo[1],hi[1])+.5)
            det=(b[1]-c[1])*(a[0]-c[0])+(c[0]-b[0])*(a[1]-c[1])
            if abs(det)<1.e-6:
                continue
            l0=((b[1]-c[1])*(x-c[0])+(c[0]-b[0])*(y-c[1]))/det
            l1=((c[1]-a[1])*(x-c[0])+(a[0]-c[0])*(y-c[1]))/det
            weights=np.stack([l0,l1,1-l0-l1],axis=-1)
            inside=weights.min(axis=2)>=0
            weighted=weights/depths[face]
            z=1/np.maximum(weighted.sum(axis=2),1.e-8)
            rows,cols=slice(lo[1],hi[1]),slice(lo[0],hi[0])
            use=inside & (z<depth_buffer[rows,cols])
            depth_buffer[rows,cols][use]=z[use]
            owners[rows,cols][use]=index
            uv_buffer[rows,cols][use]=(weighted[use]@mesh.visual.uv[face])*z[use,None]
    return nodes,owners,uv_buffer


def calibrate(folder, name):
    """Keep atlas registration fixed and correct measured palette and grain strength per visible surface."""
    folder=Path(folder)
    scene=trimesh.load(folder/"model.glb",force="scene")
    target=scene.bounds.mean(axis=0)
    eye=target+np.array([.62,.54,1.15])*np.max(scene.extents)*1.65
    rec=dict(cam=dict(p=eye.tolist(),look=target.tolist(),fov=32),sky="#808080",ambient="#c4c4c4",sun=[-40,-35],
             items=[{"glb":f"res://assets/props/{name}/model.glb","p":[0,0,0]}])
    camera=folder/"paint-camera.json"
    camera.write_text(json.dumps(rec))
    out=folder/"paint-camera.png"
    subprocess.run([str(ROOT/"engine/build/bin/RelWithDebInfo/OreEngine.exe"),"--data",str(folder/"ore-data"),"--judge","room",
                    str(camera),"--out",str(out)],check=True,stdout=subprocess.DEVNULL,timeout=90,creationflags=FLAGS,env=worker_environment())
    with Image.open(out) as shot:
        rendered=np.asarray(shot.convert("RGB").crop((60,41,420,287)),dtype=np.float32)
    nodes,owner,uv=surface_pixels(scene,eye,target)
    maps=json.loads((folder/"paint.json").read_text())
    layouts=json.loads((folder/"paint-layout.json").read_text())
    reference_dir=folder/"source-texels"
    reference_dir.mkdir(exist_ok=True)
    receipt={}
    for part,filename in maps.items():
        path=folder/filename
        original=reference_dir/filename
        if not original.exists():
            original.write_bytes(path.read_bytes())
        with Image.open(original) as im:
            reference=np.array(im,dtype=np.float32)
        with Image.open(path) as im:
            current=np.array(im,dtype=np.float32)
        h,w=current.shape[:2]
        u=(uv[:,:,0]*w-.5).astype('float32')
        v=((1-uv[:,:,1])*h-.5).astype('float32')
        expected=cv2.remap(reference,u,v,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
        related=[i for i,n in enumerate(nodes) if n==part or (n.startswith(part+".") and n[len(part)+1:].isdigit())]
        member=np.isin(owner,related)
        for axis,(left,top,width,height) in layouts[part]["rects"].items():
            visible=member & (u>=left) & (u<left+width) & (v>=top) & (v<top+height)
            visible=cv2.erode(visible.astype('uint8'),np.ones((3,3),'uint8')).astype(bool)
            if visible.sum()<20:
                continue
            a,b=expected[visible],rendered[visible]
            ratio=np.clip((np.median(a,axis=0)+1)/(np.median(b,axis=0)+1),.65,1.65)
            # Match grain after removing local mean and accounting for the pending exposure correction.
            target_lum=expected.mean(2)
            observed_lum=(rendered*ratio).mean(2)
            mask=cv2.erode(visible.astype('uint8'),np.ones((5,5),'uint8')).astype(bool)
            strength=1.
            if mask.sum()>30:
                detail_a=(target_lum-cv2.GaussianBlur(target_lum,(0,0),1.4))[mask]
                detail_b=(observed_lum-cv2.GaussianBlur(observed_lum,(0,0),1.4))[mask]
                strength=float(np.clip(np.std(detail_a)/max(.5,np.std(detail_b)),.85,1.4))
            tile=current[top:top+height,left:left+width]
            smoothed=cv2.GaussianBlur(tile,(0,0),1.4)
            tile=(smoothed+(tile-smoothed)*strength)*ratio
            current[:,left-4:left+width+4]=cv2.copyMakeBorder(tile,top,h-height-top,4,4,cv2.BORDER_REPLICATE)
            receipt[part+"."+axis]=dict(pixels=int(visible.sum()),rgb_gain=ratio.tolist(),grain_gain=strength)
        Image.fromarray(current.round().clip(0,255).astype('uint8')).save(path)
    (folder/"native-paint-measurements.json").write_text(json.dumps(receipt,indent=2))
    return receipt

"""Procedural Moba. Build the five world-space crossing meshes and their UV islands.
Run with py -3.13. Source units are 768x576, depth profiles are in metres.
The camera is used only at export to register landmarks. No runtime projection.
"""
from pathlib import Path
from PIL import Image, ImageDraw
import numpy as np
from scipy.ndimage import gaussian_filter, distance_transform_edt, map_coordinates
import io, json, struct, hashlib

# Height above footing, depth of rear wall, horizontal crown, vertical toe.
# The original study supplies the visible faces. Hidden returns are inferred.
solids={
 'WestLantern':(1.86,.62,.16,279),'WestWatch':(1.72,.59,.13,329),
 'SouthLamp':(2.35,.95,.18,566),'EastLamp':(2.05,.83,.16,481),
 'GladeGate':(3.65,1.13,.18,132),'ArchWest':(3.1,1.18,.23,252),
 'GladeStone':(1.28,.96,.23,236),'SouthernArch':(3.32,1.75,.25,556),
 'MillWheel':(4.65,1.04,.27,195),'Hub':(1.97,1.18,.29,197),
 'TopParapet':(.81,.48,.05,352),'LowParapet':(.86,.53,.04,396),
 'ArchPier':(1.88,.91,.05,347),'Granary':(1.81,1.53,.19,152),
 'JadeArch':(4.86,.93,.09,187),'GlassFinials':(1.23,.64,.14,270),
 'LakeTemple':(1.92,1.53,.21,410),'GardenWall':(1.25,.85,.18,535),
 'StackWest':(6.08,.96,.29,194),'StackMiddle':(6.43,.94,.28,173),
 'StackEast':(6.65,1.14,.31,176),'FeedConduit':(3.76,.46,.16,269),
 'Furnace':(3.62,2.16,.13,309),'ServiceHouse':(2.98,2.32,.18,454),
 'ServicePipes':(1.96,.65,.19,427),'SouthernWorks':(3.15,1.85,.18,586),
 'Chimneys':(4.07,1.26,.22,530),'Fence':(1.24,.26,.06,113)
}

def solid_section(name,pos,uv,face):
    rise,thickness,crown,toe=solids[name]
    x=pos[:,0]*24+384
    y=(pos[:,2]-.75*pos[:,1])*19.2+288
    # Cross-sectional breadth follows the measured outline on each course.
    rows=np.rint((y+48)/4).astype(int)
    lo=np.full(169,1000.)
    hi=np.full(169,-1000.)
    np.minimum.at(lo,rows,x)
    np.maximum.at(hi,rows,x)
    t=(2*x-lo[rows]-hi[rows])/np.maximum(hi[rows]-lo[rows],1)
    bulge=np.sqrt(np.maximum(0,1-t*t))
    z=.14+np.minimum(rise,np.maximum(0,(toe-y)/15.3))+bulge*crown
    if name.startswith('Stack'):z+=1.48
    if name=='FeedConduit':z+=.66
    if 'Parapet' in name:z=.21+.51*bulge
    if name=='MillWheel':
        # Profile across the visible rim, inset spokes and raised axle.
        radius=np.hypot((x-146)/63,(y-133)/60)
        z=.33+np.maximum(0,194-y)/16.4+np.interp(radius,[0,.19,.32,.67,.82,1.1],[.6,.43,.04,.09,.48,.23])
    front=np.column_stack((pos[:,0],z,(y-288)/19.2+.75*z))
    back=front.copy()
    back[:,1]=np.maximum(.025,z-thickness*(.76+.43*bulge))
    back[:,2]-=.75*(z-back[:,1])
    # Build closed return walls between the independently shaped front and
    # rear courses. Extend the profile down to the footing behind the facade.
    count=len(pos)
    tri=face.reshape(-1,3)
    edge=tri[:,[0,1,1,2,2,0]].reshape(-1,2)
    _,indices,n=np.unique(np.sort(edge,axis=1),axis=0,return_index=True,return_counts=True)
    a,b=edge[indices[n==1]].T
    walls=np.column_stack((b,a,a+count,b,a+count,b+count)).reshape(-1,3)
    shape=np.vstack([front,back])
    tris=np.vstack([tri,tri[:,::-1]+count,walls])
    nrm=np.zeros_like(shape)
    a,b,c=shape[tris].transpose(1,0,2)
    norm=np.cross(b-a,c-a)
    for col in tris.T:np.add.at(nrm,col,norm)
    nrm/=np.maximum(np.linalg.norm(nrm,axis=1,keepdims=True),1.e-10)
    return shape,nrm,np.vstack((uv,uv)),tris

ROOT=Path(__file__).resolve().parents[1]
D=ROOT/'work/procedural-moba/20261216-1414'
OUT=ROOT/'assets/games/procedural_moba/regions'
OUT.mkdir(exist_ok=True)
review=D/'camera'
review.mkdir(exist_ok=True)
spec=json.loads(Path(__file__).with_name('pm_sites.json').read_text())
# One vertex per four source pixels. Extra margin for feathering at the meeting
# with the procedural terrain. Each vertex belongs to a shared world-space seam.
Y,X=np.mgrid[-48:625:4,-48:817:4]
H,W=X.shape
X=X.astype(float)
Y=Y.astype(float)
def area(points):
    im=Image.new('L',(W,H))
    ImageDraw.Draw(im).polygon([((x+48)/4,(y+48)/4) for x,y in np.array(points).reshape(-1,2)],fill=1)
    return np.array(im,dtype=bool)

from pm_asset import Asset

def build(k,data):
    f=D/'expansion/art'/f'land-{k}.png'
    receipt=json.loads(f.with_suffix('.json').read_text())
    pic=Image.open(f).convert('RGB')
    assert pic.size==(768,576)
    base=pic.resize((640,480),Image.Resampling.LANCZOS)
    base.save(review/f'plan-{k}.png')
    # Select unobstructed woodland patches for areas hidden by spurious HUD in the study.
    # These are UV transfers from the same generated art, with no new painted pixels.
    for x,y,w,h,u,v in data.get('occluded',[]):
        x,y,w,h,u,v=[round(n/1.2) for n in (x,y,w,h,u,v)]
        patch=base.crop((u,v,u+w,v+h))
        yy,xx=np.mgrid[:h,:w]
        pad=np.minimum.reduce([xx,yy,w-1-xx,h-1-yy])
        mask=Image.fromarray(np.uint8(np.clip(pad*31,0,255)))
        base.paste(patch,(x,y),mask)
    base.save(review/f'surface-{k}.png')
    # Road stone outside the detailed site uses the central tread rectified into lane space.
    cx,cy,r=data['tread']
    road=pic.transform((128,128),Image.Transform.AFFINE,
        (r/128,r/128,cx-r,.8*r/128,-.8*r/128,cy),Image.Resampling.BICUBIC)
    road.save(OUT/f'road-{k}.png')
    names=[data['bed']]
    ids=np.zeros(X.shape,dtype=np.int32)
    terrain=np.full_like(X,.095)
    source=np.asarray(pic,dtype=float)
    light=map_coordinates(source.mean(axis=2),[Y,X],order=1,mode='reflect')
    roughness=(light-gaussian_filter(light,2.5))/128
    for name,base_h,cap,bevel,points in data['sections']:
        mask=area(points)
        assert mask.any(),name
        ids[mask]=len(names)
        names.append(name)
        # Each hand-traced section has its own contour, shoulder, crown and toe.
        # The bevel is the horizontal run, in source units, from toe to crest.
        dist=distance_transform_edt(mask)*4
        crown=np.clip((dist-2)/max(1,bevel),0,1)
        z=base_h+cap*(crown*.86+.14*np.sqrt(crown))
        z+=roughness*min(.28,cap*.17)
        terrain[mask]=.1 if name in solids else z[mask]
    # Remove terrain peaks over the playable lane and preserve level entrances.
    edge=np.minimum.reduce([X,768-X,Y,576-Y])
    fade=np.clip(1+edge/47,0,1)
    terrain=np.maximum(.07,gaussian_filter(terrain,.53))
    terrain=.07+(terrain-.07)*fade
    road_dist=abs(.8*(X-384)+(Y-288))
    terrain=.07+(terrain-.07)*np.clip((road_dist-50)/37,0,1)
    # A one-to-one floor projection. Bound vertical grade to keep each section
    # facing forward, even at a sheer cliff or an overhanging tower cap.
    for i in range(H-2,-1,-1):
        terrain[i]=np.minimum(terrain[i],terrain[i+1]+.255)
    coords=np.stack([(X-384)/24,terrain,(Y-288)/19.2+.75*terrain],axis=-1)
    assert np.diff(coords[:,:,2],axis=0).min()>0
    a=np.arange(H*W).reshape(H,W)[:-1,:-1].reshape(-1,1)
    tris=(a+[0,W,1,1,W,W+1]).reshape(-1,3)
    owner=ids.ravel()[tris]
    owner=np.where(owner[:,0]==owner[:,2],owner[:,0],owner[:,1])
    positions=coords.reshape(-1,3)
    a,b,c=positions[tris].transpose(1,0,2)
    fn=np.cross(b-a,c-a)
    normals=np.zeros_like(positions)
    for j in tris.T:np.add.at(normals,j,fn)
    normals/=np.maximum(np.linalg.norm(normals,axis=1,keepdims=True),1e-9)
    # Each island gets a separately packed texture containing only its own
    # visible material and padded edges for minification. Never ship a scene quad.
    pad=40
    rgb=np.pad(np.asarray(base),((pad,pad),(pad,pad),(0,0)),mode='reflect')
    yy,xx=np.mgrid[-pad:480+pad,-pad:640+pad]
    depth=np.minimum.reduce([xx,yy,639-xx,479-yy])
    # Follow the shore instead of a rectangle on the outer two metres.
    blend=np.clip(1+depth/(28+9*np.sin(xx*.073+yy*.093)),0,1)
    alpha=np.uint8(255*blend*blend*(3-2*blend))
    packed=np.dstack([rgb,alpha])
    obj=Asset()
    log=[]
    # Fill the unseen footing under each detached prop with soil or masonry
    # from its own region. The occluded patch is only exposed from the rear.
    under=np.isin(owner,[i for i,n in enumerate(names) if n in solids])
    support,foundation=np.unique(tris[under].ravel(),return_inverse=True)
    if len(support):
        ground=positions[support].copy()
        ground[:,2]-=.75*(ground[:,1]-.08)
        ground[:,1]=.08
        uv=np.column_stack((X.ravel()[support],Y.ravel()[support]))/1.2+pad
        uv/=np.array([packed.shape[1],packed.shape[0]])
        underlay=np.asarray(road.resize((72,72))).copy()
        obj.add('Footings',ground,normals[support],uv,foundation,Image.fromarray(underlay))
    for index,name in enumerate(names):
        used,face=np.unique(tris[owner==index].ravel(),return_inverse=True)
        if not len(used):continue
        uv=np.column_stack((X.ravel()[used],Y.ravel()[used]))/1.2+pad
        offset=np.maximum(0,np.floor(uv.min(axis=0)).astype(int)-4)
        right,bottom=np.ceil(uv.max(axis=0)).astype(int)+4
        tile=packed[offset[1]:bottom,offset[0]:right].copy()
        local=uv-offset
        # Keep only material assigned to the triangles. Extrapolate under the
        # island border instead of picking up neighbouring props in the mip chain.
        mask=Image.new('L',(tile.shape[1],tile.shape[0]))
        brush=ImageDraw.Draw(mask)
        for triangle in local[face.reshape(-1,3)]:
            brush.polygon(list(map(tuple,triangle)),fill=1)
        dist,near=distance_transform_edt(np.array(mask)==0,return_indices=True)
        blank=dist>2
        tile[blank]=tile[near[0][blank],near[1][blank]]
        pos,nrm,uv=positions[used],normals[used],local/[tile.shape[1],tile.shape[0]]
        if name in solids:
            pos,nrm,uv,face=solid_section(name,pos,uv,face)
        obj.add(name,pos,nrm,uv,face,Image.fromarray(tile))
        log.append(dict(name=name,profile=solids.get(name),triangles=int(face.size//3),crop=(offset-pad).tolist()+[tile.shape[1],tile.shape[0]],bounds=[pos.min(0).tolist(),pos.max(0).tolist()]))
    out=OUT/f'site-{k}.glb'
    obj.save(out)
    np.save(review/f'heights-{k}.npy',terrain)
    info=dict(source=str(f.relative_to(ROOT)),job=receipt['prompt_id'],camera=[0,40,30],half_width=16,output=str(out.relative_to(ROOT)),sha256=hashlib.sha256(out.read_bytes()).hexdigest(),road=data['tread'],covered=data.get('occluded',[]),sections=log)
    out.with_suffix('.json').write_text(json.dumps(info,indent=2))
    print(k,len(log),len(tris),round(terrain.max(),2),out.stat().st_size,flush=True)
for i,entry in enumerate(spec,1):build(i,entry)

# Independent roadside props. Each row is a measured silhouette section
# (source Y, left and right turns, depth radius, height above the ground).
profiles=[
 ('RimeFir',[(171,149,151,.04,4.65),(203,130,161,.56,3.75),(215,139,159,.32,3.51),
             (245,118,173,.91,2.68),(251,131,162,.5,2.48),(274,107,176,1.19,1.84),
             (281,127,163,.72,1.7),(308,106,172,1.23,1.02),(316,140,152,.15,.86),(339,140,152,.21,-.24)]),
 ('FrostBeacon',[(210,301,311,.21,2.6),(215,298,313,.31,2.48),(231,301,311,.2,1.89),
                 (235,287,323,.65,1.64),(243,290,320,.56,1.48),(271,292,322,.59,.24),(277,286,326,.69,-.19)]),
 ('MossStone',[(172,277,287,.14,1.66),(180,269,298,.45,1.43),(197,265,314,.78,1.06),
               (215,276,323,.83,.58),(227,297,325,.53,.14),(232,305,322,.31,-.13)]),
 ('RootPillar',[(27,343,351,.21,2.93),(37,326,367,.78,2.78),(49,328,366,.74,2.48),
                (56,338,361,.48,2.17),(100,336,356,.49,.37),(114,332,357,.69,-.12)]),
 ('ValleyRuin',[(310,126,132,.08,1.95),(320,114,150,.74,1.68),(330,116,151,.67,1.46),
                (339,120,149,.62,1.18),(355,116,153,.71,.32),(366,108,154,.81,-.17)]),
 ('RoseBank',[(420,305,316,.18,1.24),(430,296,321,.43,1.02),(443,283,327,.8,.76),
              (451,284,333,.9,.52),(471,272,332,1.13,-.19)]),
 ('JadePillar',[(13,275,283,.14,3.83),(21,266,290,.5,3.65),(35,269,289,.42,3.36),
                (42,269,282,.28,3.21),(122,263,279,.33,.43),(135,258,282,.46,-.14)]),
 ('ReedBed',[(211,609,613,.05,2.1),(228,597,627,.41,1.81),(244,582,643,.78,1.53),
             (258,580,645,.98,1.23),(282,595,644,.72,.55),(299,618,645,.42,-.19)]),
 ('FoundryFlue',[(31,337,352,.31,4.85),(37,330,364,.66,4.71),(45,332,360,.6,4.54),
                 (53,336,358,.47,4.22),(146,338,364,.48,.69),(158,332,366,.7,.33),(169,331,369,.78,-.12)]),
 ('CopperDuct',[(48,224,242,.34,3.93),(57,216,250,.65,3.74),(72,219,248,.56,3.31),
                (96,218,246,.53,2.43),(103,213,252,.81,2.23),(110,218,248,.58,1.94),
                (143,218,248,.61,.64),(151,210,255,.85,.43),(166,212,253,.8,-.12)])]
props=Asset()
for i,(name,rows) in enumerate(profiles):
    src=Image.open(D/'expansion/art'/f'land-{i//2+1}.png').convert('RGB')
    x0=min(r[1] for r in rows)-2
    y0=rows[0][0]-2
    crop=src.crop((x0,y0,max(r[2] for r in rows)+2,rows[-1][0]+2))
    centre=sum(rows[-1][1:3])/2
    v=[];uv=[];tri=[]
    ring=[(-1,0),(-.7,.73),(-.19,.95),(.38,.92),(.79,.57),(1,0),(.61,-.84),(.07,-.93),(-.71,-.66)]
    n=len(ring)
    for j,(y,l,r,depth,h) in enumerate(rows):
        for b,(x,z) in enumerate(ring):
            px=(l+r+(r-l)*x)/2
            v.append([(px-centre)/24,h,depth*z])
            uv.append([(px-x0)/crop.width,(y-y0)/crop.height])
            if j:
                a=(j-1)*n+b
                c=(j-1)*n+(b+1)%n
                tri.extend([[a,a+n,c],[c,a+n,c+n]])
    for j in range(1,n-1):
        t=len(v)-n
        tri.extend([[0,j,j+1],[t,t+j+1,t+j]])
    v=np.array(v);tri=np.array(tri)
    normal=np.zeros_like(v)
    a,b,c=v[tri].transpose(1,0,2)
    for col in tri.T:np.add.at(normal,col,np.cross(b-a,c-a))
    normal/=np.maximum(1.e-9,np.linalg.norm(normal,axis=1,keepdims=True))
    props.add(name,v,normal,np.array(uv),tri,crop)
props.save(OUT/'verges.glb')
(OUT/'verges.json').write_text(json.dumps([dict(name=name,sections=rows,source=f'land-{i//2+1}.png') for i,(name,rows) in enumerate(profiles)],indent=2))


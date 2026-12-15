"""Paint the streamer's atlas from the build's UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

DIR = Path(__file__).resolve().parent
layout = json.loads((DIR / 'islands.json').read_text())
parts = {i['part']: i for i in layout['islands'] if not i['shares']}
S = 4
SKIN = '#7a4e34'
BLUE = '#2a4a8a'
HAIR = '#1e1a18'
base = Image.open(DIR / 'texture_base.png').convert('RGB')
atlas = base.resize(tuple(n*S for n in base.size), Image.NEAREST)


def rgb(c):
    return np.array(ImageColor.getrgb(c), dtype=float)


def pic(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def mix(a, b, mask):
    t = np.clip(mask, 0, 1)[..., None]
    return a*(1-t) + b*t


def stroke(im, points, color, width):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x,y in points],
                            fill=color, width=max(1, round(width*S)), joint='curve')


def coord(w,h):
    y,x = np.mgrid[:h*S,:w*S]
    return (x+.5)/S, (y+.5)/S


def cloth(w,h,seed,n=4,angle=70,color=BLUE):
    im = Image.new('RGB',(w*S,h*S))
    return on_canvas(folds,0,0,w,h,color,im,big=S,seed=seed,n=n,
                     strength=1.55,direction=angle,spread=26,drop=.28)


def pair(a, x, center, spacing, width, active=1):
    light = np.clip(a[:,:,2]/138,.46,1.1)
    for offset in (-spacing/2, spacing/2):
        mask = np.clip((width/2-abs(x-center-offset))*2+.5,0,1)*active
        a = mix(a, rgb('#d9d8ce')*light[...,None]**.65,mask)
    return a


def elastic(a,x,y,start):
    rib = .70+.12*np.cos(2*np.pi*x/1.85)
    rib += .12*np.exp(-((y-start-.65)/.38)**2)
    return mix(a,a*rib[...,None],np.clip(y-start+.5,0,1))


def jacket(w,h):
    x,y = coord(w//2,h)
    halves = []
    for back in (False,True):
        a = np.asarray(cloth(w//2,h,34 if back else 16,n=6)).astype(float)
        mid = 24.5
        if back:
            a *= (1-.32*np.exp(-((x-mid)/3.4)**2-((y-26)/22)**2))[...,None]
        # Follow the taper of the actual projected side edges.
        edge = np.interp(y,[8,23,42,55,59],[.5,1.1,5.35,6.08,6.8])
        for xx in (x,49-x):
            a = pair(a,xx,edge+2.45,2.25,1.25,(y>18)&(y<55))
        a = elastic(a,x,y,55)
        im = pic(a)
        for flip in (False,True):
            def seam(points,color,width):
                stroke(im,[(49-u if flip else u,v) for u,v in points],color,width)
            seam([(11,2),(7,5),(3,8),(5,13)],'#1e3356',1)
            seam([(11,2),(7,5),(3.3,8)],'#526995',.65)
            if not back:
                seam([(14,37),(10.5,47),(10,49)],'#152a4a',1.55)
                seam([(14.8,37),(11.2,48)],'#536d92',.65)
        if not back:
            stroke(im,[(mid,0),(mid,h)],'#17283e',2.1)
            stroke(im,[(mid+.2,0),(mid+.2,h)],'#78818a',.65)
            for row in range(1,h,2):
                stroke(im,[(mid-.5,row),(mid+.35,row+.25)],'#a6a5a0',.45)
            on_canvas(metal,23,3,3,4,'#d0d0c9',im)
        if back:
            yoke = [(2,9),(10,11),(19,12),(30,12),(40,11),(47,9)]
            stroke(im,[(u,v+.65) for u,v in yoke],'#26395a',.8)
            stroke(im,yoke,'#52688a',.65)
        halves.append(im)
    im = Image.new('RGB',(w*S,h*S))
    for i,half in enumerate(halves):
        im.paste(half,(i*half.width,0))
    return im


def afro(w,h):
    x,y = coord(w,h)
    v = y/h
    # On this loft column zero is yaw zero, facing the forehead.
    front = .5+.5*np.cos(2*np.pi*x/w)
    light = (.48+.52*front)*np.exp(-((v-.23)/.52)**2)
    rng = np.random.default_rng(733)
    cloud = pic(rng.uniform(0,255,(13,27))).resize((w*S,h*S),Image.BICUBIC)
    light *= .68+.58*np.asarray(cloud)/255
    a = rgb(HAIR)*(.66+.88*light[...,None])
    im = pic(a)
    draw = ImageDraw.Draw(im)
    for _ in range(w*h):
        px,py = rng.uniform(0,w),rng.uniform(0,h)
        rx,ry = rng.uniform(.65,1.5),rng.uniform(.6,1.15)
        k = light[int(py*S),int(px*S)]
        tone = rng.uniform(-12,6)+k*rng.uniform(4,44)
        c = tuple(np.clip(rgb(HAIR)*(.65+.82*k)+tone,0,255).astype(int))
        start = rng.integers(110,220)
        for cx in (px,px-w,px+w):
            draw.arc(((cx-rx)*S,(py-ry)*S,(cx+rx)*S,(py+ry)*S),
                     int(start),int(start+215),fill=c,width=3)
    return im


def shoes(w,h):
    x,y = coord(w,h)
    im = leather(w,h,'#dcd8d0',seed=33,round_=.1).resize((w*S,h*S),Image.BICUBIC)
    a = np.asarray(im).astype(float)
    a = mix(a,rgb('#687787'),.45*y/h+.18*(x/w)**2)
    im = pic(a)
    stroke(im,[(13,6.1),(19,6.3),(25,3),(32,2.6)],'#475f81',2)
    stroke(im,[(15,5.7),(19,5.9),(24.7,2.8)],'#8797a6',.65)
    for j in range(3):
        stroke(im,[(9+3*j,4.2-.53*j),(11+3*j,4.8-.53*j)],'#e3dfd4',1.1)
    for yy,color,wd in [(7.9,'#626f7d',1),(9,'#c4c4c0',1.5),(10.65,'#536073',1)]:
        stroke(im,[(0,yy-.65),(6,yy),(32,yy),(37,yy-.5)],color,wd)
    return im


def island(name,w,h):
    x,y = coord(w,h)
    if name=='torso':
        return jacket(w,h)
    if name=='hair':
        return afro(w,h)
    if name=='foot_L':
        return shoes(w,h)
    if name=='bandana':
        a = np.asarray(cloth(w,h,32,3,5,'#a82a2a')).astype(float)
        edge = np.minimum(y,h-y)
        a *= (.66+.34*np.clip(edge/5,0,1))[...,None]
        im = pic(a)
        for j in range(5):
            px = .65+4.15*j
            py = 14+(j%2)*10
            stroke(im,[(px,py+7),(px-.7,py+2),(px-.5,py-5),(px+.5,py-8),(px+1.1,py-4),(px+.6,py)],'#ba8675',.7)
            stroke(im,[(px+2,py-2),(px+2,py+1)],'#cda698',.7)
        return im
    if name=='hand_L':
        m = (.65+.35*np.exp(-((x-7)/5.2)**2))*(1-.17*y/h)
        m += .10*np.exp(-((y-13)/2)**2)*np.cos((x-3)*2.15)
        im = pic(rgb(SKIN)*m[...,None]**[1,1.25,1.45])
        for j in range(3):
            px = 4.6+2.55*j
            stroke(im,[(px,14+j%2),(px-.15,18),(px-.8,23)],'#4d2e23',.75)
        return im
    if name=='collar':
        a = np.asarray(cloth(w,h,53,2,10)).astype(float)
        a = mix(a,rgb('#d5d4c9')*(.8+.2*np.sin(np.pi*x/w))[...,None],y<2)
        im = pic(a)
        center = 12
        stroke(im,[(center,0),(center,h)],'#172838',2)
        on_canvas(metal,center-1,2,3,5,'#c4c7c4',im)
        return im
    seed = {'thigh_L':11,'shin_L':17,'hips':11,'uparm_L':9,'forearm_L':4}[name]
    a = np.asarray(cloth(w,h,seed,3 if 'arm' in name else 5)).astype(float)
    # Balance illumination across the stitched elbow and knee rings.
    if name in ('thigh_L','uparm_L'):
        a *= (1+.16*(y/h)**3)[...,None]
    if name in ('shin_L','forearm_L'):
        a *= (1-.16*np.exp(-(y/(h*.23))**2))[...,None]
    if name=='hips':
        a *= (.76+.24*np.exp(-((y/h-.72)/.3)**2))[...,None]
    centers = (.1875,.6875) if name=='hips' else (2/3,)
    for center in centers:
        a = pair(a,x,.5+center*(w-1),w*.085,w*.045)
    if name in ('forearm_L','shin_L'):
        a = elastic(a,x,y,h-(2 if name=='forearm_L' else 3))
    return pic(a)


def box(rect):
    x,y,w,h = rect
    return x,y,x+w,y+h


for name,part in parts.items():
    if name in ('mouth','head','neck'):
        continue
    x,y,w,h = part['rect']
    tile = island(name,w,h)
    if part['uv']=='tube':
        strip = Image.blend(tile.crop((0,0,S,h*S)),tile.crop(((w-1)*S,0,w*S,h*S)),.5)
        tile.paste(strip,(0,0))
        tile.paste(strip,((w-1)*S,0))
    atlas.paste(tile,(x*S,y*S))

img = atlas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
hair_box = box(parts['hair']['rect'])
curls = img.crop(hair_box)
img = paint_head(DIR,img,skin=SKIN,hair=HAIR,iris='#2a1e18',brow_tilt=0,
                 contrast=1.1,smile=1,grin=.5,lash=.8,hairline=.178,fringe=0)
# The generic cap painter assumes strands. Use the curls generated in this run.
img.paste(curls,hair_box)
marks = parts['head']['face_marks']
mx,my = marks['mouth']
nx,ny = marks['nose']
face_box = box(parts['head']['rect'])
a = np.asarray(img.crop(face_box)).astype(float)
yy,xx = np.indices(a.shape[:2])
depth = np.clip((yy-ny-2-6*np.exp(-((xx-mx)/12)**2))/5,0,1)
lip_clear = np.clip(((xx-mx)/9)**2+((yy-my)/3.6)**2-1,0,1)
grain = np.random.default_rng(40).uniform(.72,1,a.shape[:2])
img.paste(pic(mix(a,rgb(HAIR),.24*depth*lip_clear*grain)),face_box)
# A single reflected pixel keeps the small slider legible on the rendered chest.
jx,jy,_,_ = parts['torso']['rect']
img.putpixel((jx+24,jy+4),(211,212,203))
img = sync_mouth_frames(DIR,img)
img.save(DIR/'texture.png')



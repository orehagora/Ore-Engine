"""Repaint the original s_gamer atlas from its UV manifest."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN, CLOTH, DENIM = '#d09a74', '#4a4e58', '#3a4a66'
manifest = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in manifest['islands'] if not p['shares']}
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)


def stroke(im, points, color, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=color, width=max(1, round(width*S)), joint='curve')


def shape(im, points, color):
    ImageDraw.Draw(im).polygon([(round(x*S), round(y*S)) for x, y in points], fill=color)


def coat(w, h, color, painter=folds, **kwargs):
    im = Image.new('RGB', (w*S, h*S))
    return on_canvas(painter, 0, 0, w, h, color, im, big=S, **kwargs)


def coords(im):
    y, x = np.indices((im.height, im.width))
    return (x+.5)/S, (y+.5)/S


def toned(im, factor):
    a = np.asarray(im)*factor[..., None]
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def put(name, im):
    x, y, w, h = parts[name]['rect']
    assert im.size == (w*S, h*S)
    canvas.paste(im, (x*S, y*S))


def ribbing(im, y):
    w, h = im.width//S, im.height//S
    band = coat(w, h-y, '#454852', weave, cell=3)
    x, _ = coords(band)
    band = toned(band, .92+.15*np.cos(x*np.pi))
    im.paste(band, (0, y*S))
    stroke(im, [(0,y),(w,y)], '#2e3038', .6)


def hoodie_body(back=False):
    im = coat(46,60,CLOTH,n=6,seed=15 if back else 31,direction=64,
              strength=1.45,round_=.48,drop=.30)
    x,y = coords(im)
    if back:
        im = toned(im, 1-.32*np.exp(-((x-23)/4)**2-((y-26)/21)**2))
    else:
        im = toned(im, 1-.35*np.exp(-((x-23)/10)**2-(y/7)**2))
        # A patch cut from a separate piece of the same sweatshirt fabric.
        outline = [(14,37),(31,37),(32,40),(38,48),(38,54),(8,54),(8,48),(13,41)]
        mask = Image.new('L', im.size)
        shape(mask,outline,255)
        patch=coat(46,60,'#50545d',n=4,seed=12,direction=23,strength=.85)
        pocket_light=1+.12*np.exp(-((x-22)/13)**2-((y-42)/7)**2)
        pocket_light-=.22*np.clip((y-49)/5,0,1)
        im.paste(toned(patch,pocket_light),mask=mask)
        stroke(im,outline+[outline[0]],'#31343a',.7)
        for a,b,c in [(14,13,8),(31,32,38)]:
            pts = [(a,38),(b,41),(c,48)]
            stroke(im,pts,'#25272e',1.8)
            stroke(im,[(u,v+1) for u,v in pts],'#626571',.75)
        for pts in [[(19,3),(18.5,8),(18,14),(17,19)],[(27,3),(26.8,9),(28,15),(28,21)]]:
            stroke(im,[(u+.7,v+.9) for u,v in pts],'#272932',2.4)
            stroke(im,pts,'#d0ccc0',2)
            u,v=pts[-1]
            im.paste(coat(2,2,'#a6a5a1',metal), (round((u-1)*S),round(v*S)))
        # Two grips, directional pad and two face buttons in a single print.
        shape(im,[(16,30),(17.5,25),(19.5,24),(26,24),(28.5,25),(30,30),
                  (28.5,31),(25.5,28.5),(20.5,28.5),(17.5,31)],'#aa7858')
        stroke(im,[(18.4,26.3),(21.5,26.3)],'#494449',.85)
        stroke(im,[(20,25),(20,27.7)],'#494449',.85)
        stroke(im,[(25.4,26.8),(25.9,26.8)],'#56484a')
        stroke(im,[(27,25.7),(27.5,25.7)],'#56484a')
    for side in [-1,1]:
        pts=[(23+side*10,1),(23+side*15,5),(23+side*19,12),(23+side*22,14)]
        stroke(im,pts,'#363942',1.1)
        stroke(im,[(u,v-.8) for u,v in pts],'#5d6069',.55)
    ribbing(im,58)
    return im


torso = Image.new('RGB',(92*S,60*S))
torso.paste(hoodie_body(),(0,0))
torso.paste(hoodie_body(True),(46*S,0))
put('torso',torso)

hood = coat(54,40,CLOTH,n=5,seed=43,direction=68,strength=1.3,drop=.43)
x,y = coords(hood)
# The omitted tube faces span columns 3 to 6 of the ten-sided shell.
distance = np.maximum.reduce([16.4-x, x-32.3, 8.3-y])
lining = np.clip(1-distance/3,0,1)
hood = toned(hood,1-.54*lining)
for edge in [15,33.7]:
    stroke(hood,[(edge,8),(edge,39.8)],'#51535d',.65)
for u in [1.1,52.9]:
    stroke(hood,[(u,1),(u,40)],'#42454e',.7)
put('hood',hood)

for name,w,h,seed,angle in [('uparm_L',41,33,21,50),('forearm_L',37,28,9,132)]:
    sleeve = coat(w,h,CLOTH,n=3,seed=seed,direction=angle,strength=1.55,drop=.28)
    elbow = coat(w,h,CLOTH,n=3,seed=seed+4,direction=18,spread=16,strength=1.55)
    x,y=coords(sleeve)
    at_elbow = h if name=='uparm_L' else 0
    mask = Image.fromarray((255*np.exp(-((y-at_elbow)/7)**2)).astype('uint8'))
    sleeve.paste(elbow,mask=mask)
    # Both sides of the elbow sample the same softly lit ring.
    axis=(x/w-.5)*2
    join=np.array(ImageColor.getrgb(CLOTH))*(.88-.29*axis**2)[...,None]
    weight=(.90*np.exp(-((y-at_elbow)/4.5)**2))[...,None]
    sleeve=Image.fromarray((np.asarray(sleeve)*(1-weight)+join*weight).astype('uint8'))
    if name=='forearm_L':
        ribbing(sleeve,27)
    put(name,sleeve)

for name in ['hips','thigh_L','shin_L']:
    _,_,w,h=parts[name]['rect']
    seed={'hips':10,'thigh_L':33,'shin_L':17}[name]
    jeans=coat(w,h,DENIM,n=5,direction=58,spread=23,seed=seed,strength=1.3)
    x,y=coords(jeans)
    if name=='hips':
        jeans.paste(coat(w,4,'#39363a',leather),(0,2*S))
        for sign in [-1,1]:
            pts=[(24+sign*9,6),(24+sign*12,11),(24+sign*18,14)]
            stroke(jeans,pts,'#232c3b',1.5)
            stroke(jeans,[(u,v+.8) for u,v in pts],'#596072',.7)
        stroke(jeans,[(24,6),(24,18),(22,21)],'#293347',1)
    else:
        knee=h if name=='thigh_L' else 0
        jeans=toned(jeans,1+.32*np.exp(-((x-w*.52)/(w*.22))**2-((y-knee)/10)**2))
        knee_light=.91-.31*((x/w-.5)*2)**2+.20*np.exp(-((x/w-.5)/.21)**2)
        join=np.array(ImageColor.getrgb(DENIM))*knee_light[...,None]
        weight=(.98*np.exp(-((y-knee)/5.5)**2))[...,None]
        jeans=Image.fromarray((np.asarray(jeans)*(1-weight)+join*weight).astype('uint8'))
        if name=='shin_L':
            bunch=coat(w,h,'#37455d',n=6,direction=12,spread=23,seed=28,strength=1.7)
            mask=Image.fromarray((255*np.clip((y-h+14)/9,0,1)).astype('uint8'))
            jeans.paste(bunch,mask=mask)
            stroke(jeans,[(0,h-1.5),(w,h-1.5)],'#343e51',1)
    for u in [w*.25,w*.75]:
        stroke(jeans,[(u,0),(u,h)],'#30394a',1)
        stroke(jeans,[(u+.8,0),(u+.8,h)],'#525a68',.6)
    put(name,jeans)

hand=Image.new('RGB',(18*S,23*S),SKIN)
x,y=coords(hand)
light=(1-.39*((x-8.8)/10)**2)*(.99-.16*y/23-.22*np.exp(-(y/3)**2)
                                  -.12*np.exp(-((y-13)/1.5)**2))
rgb=np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.32,1.7]
hand=Image.fromarray(rgb.astype('uint8'))
for u,end in [(5,21),(8.5,23),(12,21)]:
    stroke(hand,[(u+1,14),(u+.4,17),(u,end)],'#88573f',.85)
    stroke(hand,[(u+1.7,end-2.8),(u+2,end-1.5)],'#c49376',.7)
put('hand_L',hand)

shoe=coat(37,11,'#d8d4cc',leather,seed=8,round_=.12)
x,y=coords(shoe)
shade=np.clip((y-3)/6,0,1)
shoe=toned(shoe,1-.25*shade)
a=np.asarray(shoe).astype(float)+shade[...,None]*[-6,0,9]
shoe=Image.fromarray(np.clip(a,0,255).astype('uint8'))
shape(shoe,[(8,4),(18,1.4),(25,1),(21,6.3),(16,7.2)],'#8e939a')
shape(shoe,[(30,1),(37,.2),(37,7.8),(26,7.8),(29,5)],'#9296a0')
stroke(shoe,[(0,7.5),(10,8),(23,8),(37,7)],'#d6d2c8',1.7)
stroke(shoe,[(0,9.9),(11,10),(27,10),(37,9.4)],'#555964',1.6)
for u in [11,14.5,18]:
    stroke(shoe,[(u,4.8),(u+3,2.7)],'#636971',1.5)
    stroke(shoe,[(u,4.2),(u+3,2.1)],'#dedbd1',1)
put('foot_L',shoe)

img=canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
# Make the back seam continuous at the actual sampling resolution.
for name in ['hood','hips','uparm_L','forearm_L','shin_L','thigh_L']:
    x,y,w,h=parts[name]['rect']
    img.paste(img.crop((x+1,y,x+2,y+h)),(x,y))
    img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
img=paint_head(MODEL_DIR,img,skin=SKIN,iris='#4a3a2a',hair='#2a2422',
               contrast=1.0,brow_tilt=0,smile=.6,hairline=.15,fringe=5)
marks=parts['head']['face_marks']
draw=ImageDraw.Draw(img)
centers=[]
for key in ['eye_on_image_left','eye_on_image_right']:
    bx,by,bw,bh=marks[key]
    cx=bx+bw//2
    top=max(marks['brow'][1]+1,by-2)
    radius=(bw+2)//2
    draw.ellipse((cx-radius,top,cx+radius,top+radius*2),outline='#343033')
    draw.point((cx-3,top+2),fill='#d4c9b3')
    centers.append(cx)
draw.line([(centers[0]+radius,top+5),(centers[0]+radius+2,top+4),
           (centers[1]-radius-2,top+4),(centers[1]-radius,top+5)],fill='#403737')
img=sync_mouth_frames(MODEL_DIR,img)
img.save(MODEL_DIR/'texture.png')

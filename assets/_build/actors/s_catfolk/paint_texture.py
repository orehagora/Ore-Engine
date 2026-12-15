"""Paint the s_catfolk atlas. All dimensions below are native texture pixels."""
import json
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
parts = {i['part']: i for i in json.loads((MODEL_DIR / 'islands.json').read_text())['islands']}
SKIN, HAIR = '#d7a07c', '#c87a3a'
TEAL, SHORTS, LEGS = '#4a6a5a', '#3a3a44', '#2a2a30'
S = 4


def rgb_image(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255)))


def material(fn, w, h, colour, **kw):
    result = Image.new('RGB', (S*w, S*h))
    return on_canvas(fn, 0, 0, w, h, colour, result, big=S, **kw)


def line(im, points, colour, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=colour, width=max(1, round(width*S)), joint='curve')


def oval(im, bounds, colour):
    ImageDraw.Draw(im).ellipse(tuple(round(v*S) for v in bounds), fill=colour)


def jacket():
    panels = []
    for back in (False, True):
        p = material(folds, 38, 53, TEAL, n=6, direction=62, seed=13+back,
                     strength=1.6, round_=.48, drop=.34)
        if back:
            y, x = np.mgrid[:p.height, :p.width] / S
            hollow = np.exp(-((x-19)/4)**2 - ((y-21)/17)**2)
            p = rgb_image(np.asarray(p)*(1-.25*hollow[..., None]))
        waist = material(folds, 38, 19, '#d8cbb0', n=4, direction=53,
                         round_=.46, strength=1.8, seed=51+back)
        waist = Image.blend(waist, material(folds, 38, 19, '#d4cab7', n=2, direction=15, seed=7, strength=1.3, round_=.45), .45)
        p.paste(waist, (0, 34*S))
        line(p, [(0,34.5),(38,34.5)], '#665f50', 1.2)
        line(p, [(0,32),(38,32)], '#334c41', 2)
        line(p, [(0,31),(38,31)], '#6b8271', .55)
        if not back:
            line(p, [(19,0),(19,33)], '#26352f', 2.5)
            line(p, [(19,0),(19,33)], '#9c9982', .8)
            for row in range(2,33,2):
                line(p, [(18.7,row),(19.4,row+.35)], '#cfbea1', .6)
            for box in [(26,14,30,17),(24.8,12.3,26.4,14.3),
                        (27,11,28.6,13.3),(29.5,11.8,31,14)]:
                oval(p, box, '#d4ba91')
        panels.append(p)
    im = Image.new('RGB', (76*S,53*S))
    for i,p in enumerate(panels):
        im.paste(p,(38*S*i,0))
    return im


def fur(w,h,part):
    y,x = np.mgrid[:h*S,:w*S]/S
    u,v = x/w,y/h
    light = .60+.4*np.sin(np.pi*u)**1.3-.08*v
    colour = np.array(ImageColor.getrgb(HAIR),float)
    if part == 'tail':
        for i,centre in enumerate((.21,.38,.58,.77,.93)):
            bend = .027*np.sin(2*np.pi*u+i*1.7)
            light -= (.30+.14*np.cos(2*np.pi*u+i))*np.exp(-((v-centre-bend)/.041)**2)
        tip = np.clip((.17+.025*np.cos(2*np.pi*u)-v)*18,0,1)[...,None]
        colour = colour*(1-tip)+np.array([226,202,163])*tip
    else:
        light -= .33*np.exp(-(v/.18)**2)
        inset = np.clip((.20+.035*v-abs(u-.5))*8,0,1)*np.clip((v-.16)*7,0,1)*np.clip((.88-v)*7,0,1)
        colour = colour*(1-inset[...,None])+np.array([222,163,149])*inset[...,None]
    im = rgb_image(colour*light[...,None])
    rnd = random.Random(91)
    for _ in range(w*h//2):
        px,py = rnd.uniform(0,w-.26),rnd.uniform(0,h-.26)
        tone = np.array(im.getpixel((int(px*S),int(py*S))))*rnd.uniform(.85,1.15)
        line(im, [(px,py),(px+.65*np.sin(px*.7+py*.17),py+rnd.uniform(3,5))],
             tuple(np.clip(tone,0,255).astype(int)),.52)
    if part == 'cat_ears':
        for edge in (3,9):
            for py in (12.5,17,21):
                line(im, [(edge,py+1),(edge+(.9 if edge==3 else -.9),py-2)], '#dbc3a8', .43)
    return im


def clothes(name,w,h):
    if name=='torso':
        return jacket()
    if name in ('tail','cat_ears'):
        return fur(w,h,name)
    if name=='hand_L':
        y,x = np.mgrid[:h*S,:w*S]/S
        light = .64+.36*np.exp(-((x-7)/6)**2)-.09*(y/h)**2
        light -= .08*np.exp(-((y-12)/1.4)**2)
        im = rgb_image(np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.25,1.45])
        for x in (4.8,7.3,9.7):
            line(im,[(x+1,12),(x,17),(x-.3,21)],'#9b684f',.65)
            oval(im,(x-1.5,18,x-.5,19.5),'#d4a38e')
        return im
    if name=='foot_L':
        im = material(leather,w,h,'#c8a888',seed=27)
        line(im,[(0,12),(28,12)],'#4c403a',2)
        line(im,[(0,10.9),(28,10.9)],'#a18c72',.8)
        rnd = random.Random(12)
        for _ in range(145):
            x = rnd.uniform(12,w)
            y = rnd.uniform(-3,3)
            line(im,[(x,y),(x+(x-20)*.13,y+rnd.uniform(3,5))],
                 rnd.choice(('#876e57','#b69b7a','#d8c3a0','#e0caaa')), .8)
        return im
    if name=='collar':
        im = material(folds,w,h,TEAL,n=2,seed=19)
        line(im,[(0,1),(19,1)],'#899781',1)
        line(im,[(9.5,0),(9.5,16)],'#2a3934',2)
        im.paste(material(metal,3,5,'#b5ae95'),(8*S,3*S))
        line(im,[(9,5),(9,6)],'#484942',.7)
        return im
    colour = parts[name]['color']
    seeds = {'hips':6,'thigh_L':31,'shin_L':4,'uparm_L':12,'forearm_L':24}
    im = material(folds,w,h,colour,n=3 if 'arm' in name else 5,
                  direction=62,spread=28,strength=1.55,round_=.44,seed=seeds[name])
    if name=='forearm_L':
        im.paste(material(weave,w,2,'#354e43',cell=3),(0,24*S))
        for x in range(1,w,2):
            line(im,[(x,24),(x,26)],'#657769',.6)
    if name=='hips':
        line(im,[(0,4),(55,4)],'#25262b',1.3)
        for sign in (-1,1):
            line(im,[(27+sign*9,5),(27+sign*12,10),(27+sign*16,12)],'#54525a',.9)
        line(im,[(28,5),(28,13),(26,16)],'#26262c',.85)
        oval(im,(26,1.2,28.7,3.3),'#a19c87')
    if name=='thigh_L':
        im.paste(material(folds,w,12,SHORTS,n=3,seed=44),(0,0))
        line(im,[(0,10),(w,10)],'#53515a',.8)
        line(im,[(0,12),(w,12)],'#1b1a20',1.4)
    return im


def tabby_hair(img):
    x,y,w,h = parts['hair']['rect']
    shell = np.asarray(img.crop((x,y,x+w,y+h)))
    v,u = np.mgrid[:h,:w]
    angle = 2*np.pi*u/(w-1)
    shade = np.ones((h,w))
    for i,row in enumerate((4,10,17)):
        ridge = row+1.8*np.cos(2*angle+i)+1.3*np.sin(angle)
        shade -= (.035+.26*(.5+.5*np.sin(2*angle+i*1.8))**1.4)*np.exp(-((v-ridge)/1.85)**2)
    img.paste(rgb_image(shell*shade[...,None]),(x,y))


def paint():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name,part in parts.items():
        if part['shares'] or name in ('head','hair','neck','mouth'):
            continue
        x,y,w,h = part['rect']
        canvas.paste(clothes(name,w,h),(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    img = paint_head(MODEL_DIR,img,skin=SKIN,hair=HAIR,iris='#a07a2a',contrast=1.05,
                     brow_weight=1.5,brow_tilt=-.15,smile=1,grin=.3,lash=1.4)
    tabby_hair(img)
    for part in parts.values():
        if part['uv']=='tube' and not part['shares']:
            x,y,w,h = part['rect']
            seam = Image.blend(img.crop((x,y,x+1,y+h)),img.crop((x+w-1,y,x+w,y+h)),.5)
            for edge in (x,x+w-1):
                img.paste(seam,(edge,y))
    marks = parts['head']['face_marks']
    draw = ImageDraw.Draw(img)
    for key in ('eye_on_image_left','eye_on_image_right'):
        x,y,w,h = marks[key]
        draw.line((x+w//2,y+1,x+w//2,y+h-2),fill='#2c231b')
    nx,ny = marks['nose']
    draw.line((nx-1,ny,nx+1,ny),fill='#d89998')
    draw.point((nx,ny+1),fill='#ad7773')
    for sign in (-1,1):
        for i,slope in enumerate((-3,-1,2)):
            a,b = nx+sign*7,nx+sign*(17-i)
            y = ny-2+i*2
            draw.line((a,y+1,b,y+slope+1),fill='#af8066')
            draw.line((a,y,b,y+slope),fill='#d9bda1')
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    paint()



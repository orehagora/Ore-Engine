"""Repaint the s_wizard atlas from its original UV layout."""
import json
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageColor, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = '#c08a6a'
HAIR = '#9a9690'
ROBE = '#3a3466'
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)


def rgb(array):
    return Image.fromarray(np.uint8(np.clip(array, 0, 255)))


def line(im, points, colour, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x,y in points],
                            fill=colour, width=max(1, round(width*S)), joint='curve')


def border(im, top, height, pattern=None):
    w = im.width // S
    band = weave(w, height, '#796341' if pattern == 'stars' else '#937b52', cell=3, seed=14).resize((im.width,height*S), Image.BICUBIC)
    line(band, [(0,.25),(w,.25)], '#b49c72', .6)
    line(band, [(0,height-.45),(w,height-.45)], '#55422f', .8)
    if pattern == 'runes':
        for k in range(13):
            x = (k+.5)*w/13
            line(band, [(x-2,4.7),(x,1.4),(x+1.7,3.1),(x,4.6)], '#514536', 1)
            line(band, [(x+.5,1.4),(x+2,2.9)], '#cab78c', .8)
    if pattern == 'stars':
        for x in (5,16,24,36):
            pts = [(x+math.sin(i*math.pi/4)*(2.1 if i%2==0 else .62),
                    height/2+math.cos(i*math.pi/4)*(2.1 if i%2==0 else .62)) for i in range(8)]
            ImageDraw.Draw(band).polygon([(a*S,b*S) for a,b in pts],fill='#dfcda6')
    u = np.linspace(-1,1,im.width)
    im.paste(rgb(np.asarray(band)*(.97-.30*u*u)[None,:,None]), (0,top*S))


def beard(u,v):
    # Sweep the locks toward the point as the projected beard narrows.
    breadth = np.interp(v,[0,.15,.54,.78,1],[.85,1,.87,.54,.12])
    flow = (u-.5)/breadth + .095*np.sin(9*v+4*u) + .025*np.sin(17*v-5*u)
    strands = .12*np.cos(32*flow+.7*np.sin(8*v)) + .08*np.sin(75*flow+2*v)
    value = (.93 + strands + .12*np.exp(-((v-.24)/.13)**2)
             - .38*np.minimum(1,abs((u-.5)*2/breadth))**1.7
             - .25*np.exp(-(v/.085)**2) - .12*v)
    return rgb(np.minimum(np.array([200,196,188]), value[...,None]*np.array(ImageColor.getrgb(HAIR))))


def paint_part(name):
    x,y,w,h = parts[name]['rect']
    im = Image.new('RGB',(w*S,h*S))
    v,u = np.mgrid[0:im.height,0:im.width]
    u = u/(im.width-1)
    v = v/(im.height-1)
    if name == 'beard':
        im = beard(u,v)
    elif name == 'hand_L':
        light = .99-.31*(2*u-1)**2-.23*np.exp(-(v/.18)**2)-.12*v
        for xk in (.30,.49,.69,.88):
            light -= .18*np.exp(-((u-xk)/.075)**2-((v-.61)/.09)**2)
            light += .12*np.exp(-((u-xk)/.07)**2-((v-.53)/.09)**2)
        im = rgb(np.array(ImageColor.getrgb(SKIN))*light[...,None]**np.array([1,1.25,1.45]))
        for pos in (3.3,5.1,7.1):
            line(im, [(pos+.6,9.7),(pos,13),(pos-.15,16.5)], '#784f3e', .65)
    elif name == 'foot_L':
        on_canvas(leather,0,0,w,h,'#493529',im,seed=8)
        line(im, [(0,5.8),(8,5.5),(20,5.7)], '#291e19', 1.6)
        line(im, [(1,4.9),(9,4.8),(14,5.1)], '#70533f', .55)
    elif name == 'torso':
        for left, width, seed in [(0,28,10),(28,29,7)]:
            on_canvas(folds,left,0,width,h,ROBE,im,n=4,seed=seed,direction=67,spread=22)
        shade = 1-.32*np.exp(-((u-.75)/.043)**2)*np.sin(np.pi*v)
        im = rgb(np.asarray(im)*shade[...,None])
        for edge in [[(7,0),(11,9),(16,17)],[(21,0),(18,11),(13,24),(5,33)]]:
            line(im,edge,'#221e30',3.4)
            line(im,edge,'#88724e',2)
            line(im,edge,'#b7a07a',.7)
        on_canvas(leather,0,30,w,4,'#654939',im,seed=4)
        line(im,[(0,33.7),(w,33.7)],'#312526',.75)
        clasp = metal(5,5,'#baa16c').resize((5*S,5*S),Image.BICUBIC)
        mask = Image.new('L',clasp.size)
        ImageDraw.Draw(mask).ellipse((0,0,5*S-1,5*S-1),fill=255)
        im.paste(clasp,(12*S,29*S),mask)
    else:
        settings = {
            'robe': (ROBE,6,90,10,1.4,16,.42),
            'hat': ('#2e2a58',4,90,20,.68,5,.20),
            'collar': (ROBE,3,62,15,1.2,3,.26),
            'uparm_L': (ROBE,3,67,21,1.4,5,.30),
            'forearm_L': (ROBE,3,106,17,1.4,11,.27),
        }
        colour,n,direction,spread,strength,seed,drop = settings.get(name,('#28253e',2,90,10,.15,2,.15))
        on_canvas(folds,0,0,w,h,colour,im,n=n,direction=direction,spread=spread,
                  strength=strength,seed=seed,drop=drop)
        if name == 'robe':
            shade = 1-.30*np.exp(-((u-.5)/.062)**2)*v**1.3
            im = rgb(np.asarray(im)*shade[...,None])
            border(im,75,6,'runes')
        elif name == 'hat':
            tip = folds(w,12,colour,n=3,direction=90,spread=35,seed=8,strength=.85)
            tip = tip.resize((w*S,12*S),Image.BICUBIC)
            fade = np.linspace(.85,0,12*S)[:,None]*np.ones((1,w*S))
            im.paste(tip,(0,0),Image.fromarray(np.uint8(255*fade)))
            border(im,31,5,'stars')
        elif name == 'collar':
            border(im,20,5)
        elif name == 'forearm_L':
            border(im,15,3)
            im.paste('#231e32',(0,18*S,im.width,im.height))
    canvas.paste(im,(x*S,y*S))


for part in parts:
    if part not in ('head','mouth','hair','neck'):
        paint_part(part)
img = canvas.resize(base.size,Image.LANCZOS)
# Replace atlas-border filter samples with clamped samples from their own material.
for name, part in parts.items():
    x,y,w,h = part['rect']
    tile = canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
    if part['uv']=='tube':
        seam = Image.blend(tile.crop((0,0,1,h)),tile.crop((w-1,0,w,h)),.5)
        tile.paste(seam,(0,0))
        tile.paste(seam,(w-1,0))
    img.paste(tile,(x,y))
img = img.quantize(colors=256,dither=Image.NONE).convert('RGB')
tx,ty,_,_ = parts['torso']['rect']
ImageDraw.Draw(img).arc((tx+12,ty+29,tx+16,ty+33),35,170,fill='#473727')
ImageDraw.Draw(img).arc((tx+12,ty+29,tx+16,ty+33),180,290,fill='#b09a69')
img.putpixel((tx+13,ty+30),(207,183,133))
img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#5a6a7a',hair=HAIR,brow='#b0aca4',
                 brow_weight=1.7,brow_tilt=-.2,smile=.4,lash=.7,contrast=1.45)
marks = parts['head']['face_marks']
cx,by = marks['brow']
wrinkles = Image.new('L',img.size)
pen = ImageDraw.Draw(wrinkles)
for offset,half in [(10,5),(7,7),(4,8)]:
    pen.line([(cx-half,by-offset),(cx-3,by-offset+1),(cx+2,by-offset+1),(cx+half,by-offset)],fill=90)
for side,key in [(-1,'eye_on_image_left'),(1,'eye_on_image_right')]:
    x,y,w,h = marks[key]
    edge = x-1 if side<0 else x+w
    for rise in (-2,1,3):
        pen.line([(edge,y+1),(edge+side*2,y+1+rise)],fill=105)
img = Image.composite(rgb(np.asarray(img)*.60),img,wrinkles.filter(ImageFilter.GaussianBlur(.48)))
mx,my = marks['mouth']
draw = ImageDraw.Draw(img)
for sign in (-1,1):
    def points(path):
        return [(mx+sign*dx,my+dy) for dx,dy in path]
    outline = [(0,-2),(2,-4),(4,-3),(6,-2),(7,0),(8,3),(6,2),(5,0),(3,-1),(0,-1)]
    draw.polygon(points([(a,b+1) for a,b in outline]),fill='#635548')
    draw.polygon(points(outline),fill='#989288')
    draw.line(points([(1,-2),(3,-3),(5,-2),(7,1)]),fill='#b9b3a8')
    draw.line(points([(3,-1),(5,-1),(7,2)]),fill='#79766f')
img = sync_mouth_frames(MODEL_DIR,img)
img.save(MODEL_DIR / 'texture.png')



"""Paint the boarder's atlas in place. Coordinates below are local texture pixels."""
import json
import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import numpy as np
from PIL import Image, ImageDraw, ImageColor
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, feather

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
S = 4
atlas = base.resize((base.width*S, base.height*S), Image.NEAREST)
SKIN, HAIR, PURPLE, OLIVE = '#e0b090', '#c06a3a', '#6a4a8a', '#5a5a48'


def points(coords):
    return [(round(x*S), round(y*S)) for x, y in coords]


def line(im, coords, color, width=1):
    ImageDraw.Draw(im).line(points(coords), fill=color, width=max(1, round(width*S)), joint='curve')


def poly(im, coords, color):
    ImageDraw.Draw(im).polygon(points(coords), fill=color)


def oval(im, box, color):
    ImageDraw.Draw(im).ellipse(tuple(round(v*S) for v in box), fill=color)


def coat(im, fn, x, y, w, h, color, **options):
    on_canvas(fn, x, y, w, h, color, im, big=S, **options)


def surface(color, light, powers=(1, 1, 1)):
    rgb = np.array(ImageColor.getrgb(color))
    return Image.fromarray(np.clip(rgb * np.maximum(light[..., None], .1)**powers, 0, 255).astype('uint8'))


def rib(im, w, top, h, color):
    coat(im, weave, 0, top, w, h, color, cell=3, seed=81)
    for x in range(1, w, 2):
        line(im, [(x, top+.6), (x-.25, top+h)], '#55415e', .6)
    line(im, [(0, top), (w, top)], '#3b2d45')


def torso(im, w, h):
    for x, width, seed in [(0, 43, 16), (43, 42, 21)]:
        coat(im, folds, x, 0, width, h, PURPLE, n=6, seed=seed, strength=1.4, drop=.31)
    # A shallow spine hollow under the dropped hood.
    yy, xx = np.indices((h*S, w*S))/S
    shade = 1-.20*np.exp(-((xx-64)/4.3)**2-((yy-30)/21)**2)
    im.paste(Image.fromarray((np.asarray(im)*shade[..., None]).astype('uint8')))
    collar = [(10,-1),(14,4),(21,8),(27,5),(32,-1)]
    line(im, collar, '#382a42', 3)
    line(im, collar, '#92739c', 1)
    for x, end, dx in [(18,22,-1.7),(25,18,1.3)]:
        oval(im,(x-1.2,5.2,x+1.2,7.6),'#322a36')
        cord = [(x,6.7),(x+dx,12),(x+dx*.6,end)]
        line(im, [(a+.7,b+.6) for a,b in cord], '#49364e', 1.7)
        line(im, cord, '#c5b7a7', 1.1)
        line(im, [(x+dx*.6,end-1),(x+dx*.6,end+1)], '#8c8475', 1.3)
    pocket = [(7,55),(7,49),(13,42),(14,39),(28,39),(30,43),(35,49),(35,55),(32,57),(10,57)]
    mask = Image.new('L', im.size)
    poly(mask, pocket, 255)
    cloth = im.copy()
    coat(cloth, folds, 6, 38, 31, 21, '#705480', n=3, direction=20, seed=9)
    im.paste(cloth,(0,0),mask)
    line(im,pocket+[pocket[0]],'#4a3654',1)
    for opening in [[(7,49),(13,42),(14,40)],[(28,40),(30,44),(35,49)]]:
        line(im,opening,'#38283e',2.3)
        line(im,[(x,y+1) for x,y in opening],'#96779e',1)
    line(im,[(14,39.6),(28,39.6)],'#94779d',.8)
    rib(im,w,60,5,'#695174')


def paint(part):
    name = part['part']
    x,y,w,h = part['rect']
    yy, xx = np.indices((h*S,w*S))
    u,v = xx/(w*S-1), yy/(h*S-1)
    dome = .60+.40*np.sin(np.pi*u)
    im = Image.new('RGB',(w*S,h*S))
    if name == 'torso':
        torso(im,w,h)
    elif name in ('uparm_L','forearm_L','hoodie_hood'):
        coat(im,folds,0,0,w,h,PURPLE,n=3,seed=w,direction=52,spread=35,strength=1.4)
        if name == 'forearm_L':
            rib(im,w,25,3,'#64506e')
        if name == 'hoodie_hood':
            inset = np.exp(-((u-.51)/.32)**4 - ((v-.32)/.27)**2)
            im = Image.fromarray((np.asarray(im)*(1-.66*inset[...,None])).astype('uint8'))
            line(im,[(4,4),(7,9),(12,13),(17,14),(22,12),(26,6)],'#8a6899',1.3)
    elif name in ('hips','thigh_L'):
        coat(im,folds,0,0,w,h,OLIVE,n=6,seed=w,direction=65,spread=32,drop=.33)
        if name == 'hips':
            coat(im,leather,0,0,w,8,'#373331',seed=41)
            poly(im,[(23,1),(30,1),(30,7),(23,7)],'#a99d82')
            poly(im,[(24.5,2.4),(28.7,2.4),(28.7,5.8),(24.5,5.8)],'#343332')
            line(im,[(26.5,4),(30,4)],'#c2b59a',.8)
        else:
            for c in (15,48):
                line(im,[(c,0),(c-1,21),(c,43)],'#424338')
                coat(im,folds,c-7,15,15,18,'#686951',seed=c,n=3,direction=65)
                line(im,[(c-7,16),(c-6,32),(c+6,33),(c+8,16)],'#35382e',1.2)
                flap=[(c-8,14),(c+8,14.5),(c+7,19),(c,21),(c-7,19)]
                poly(im,flap,'#77755e')
                line(im,flap[1:],'#3e4035',1.2)
                line(im,flap[:2],'#969079',.7)
                oval(im,(c-.8,17,c+.8,18.6),'#474637')
            line(im,[(0,41),(w,41)],'#464739',1.4)
    elif name in ('hand_L','shin_L'):
        light = dome*(1-.13*v)-.13*np.exp(-((v-.03)/.10)**2)
        if name=='hand_L':
            light -= .12*np.exp(-((v-.66)/.08)**2)
        im = surface(SKIN,light,(1,1.25,1.45))
        if name=='shin_L':
            coat(im,folds,0,31,w,12,'#d9d6c9',n=2,direction=8,seed=55,round_=.38)
            coat(im,weave,0,31,w,3,'#c9c7b9',cell=3)
        else:
            for k in (4.2,7.1,10.2):
                line(im,[(k+1,14),(k+.6,18),(k,22.8)],'#975f4a',.85)
                oval(im,(k-1.5,19.5,k-.3,21.4),'#dca88d')
    elif name.startswith('bunch_'):
        lock = feather(w,h,HAIR,seed=23 if name.endswith('L') else 51)
        im = lock.resize(im.size,Image.BICUBIC)
    elif name=='helmet':
        coat(im,metal,0,0,w,h,'#c8b030',seed=11)
        matte = surface('#c8b030',(.77+.23*np.sin(np.pi*u))*(1.13-.35*v))
        im = Image.blend(matte,im,.19)
        for cx,cy in [(5,9),(16,7),(30,7),(41,9),(12,14),(35,14)]:
            oval(im,(cx-1.15,cy-2.7,cx+1.15,cy+2.8),'#dbbb58')
            oval(im,(cx-1.2,cy-3,cx+1.1,cy+1.8),'#38332c')
        star=[]
        for i in range(10):
            a=i*math.pi/5-1.8
            r=4.6 if i%2==0 else 2
            star.append((14+math.cos(a)*r,23+math.sin(a)*r))
        poly(im,star,'#e0cfad')
        poly(im,[(33,25),(36,21),(41,19),(38,23)],'#658e86')
        line(im,[(0,30.3),(w,30.3)],'#72603c',1)
        line(im,[(0,32),(w,32)],'#413b34',2)
    elif 'pad_' in name:
        coat(im,leather,0,0,w,h,'#2a2a2e',seed=28)
        line(im,[(0,4.3),(w,4.3)],'#504e50',2)
        cap=surface('#72737a',.55+.56*np.exp(-((u-.45)/.35)**2-((v-.33)/.36)**2))
        mask=Image.new('L',im.size)
        oval(mask,(1.4,.8,7.7,8),255)
        im.paste(cap,(0,0),mask)
    elif name=='foot_L':
        coat(im,leather,0,0,w,h,'#424249',seed=8)
        line(im,[(20,3),(23,5),(31,4)],'#65616a',1.4)
        poly(im,[(0,4),(4,6),(7,8),(8,10.6),(0,11)],'#b9b7aa')
        line(im,[(0,11),(32,10.5)],'#dad3c0',2)
        line(im,[(0,12.5),(32,12)],'#888777',1.1)
        for i in range(4):
            a=7+i*3.25
            b=6.5-i*.72
            line(im,[(a,b-.9),(a+2,b+1.8)],'#25252c',2.4)
            line(im,[(a,b-.9),(a+2,b+1.8)],'#dedbce',1.25)
    elif name=='skateboard':
        # Opposite broad faces have precisely coincident polygons in this side UV.
        grain=np.random.default_rng(23).normal(0,.055,u.shape)
        stripe=np.clip((np.sin(12*v+2.4*u+.85*np.sin(7*v))- .20)*3,0,1)
        colors=(1-stripe[...,None])*[57,58,61]+stripe[...,None]*[104,147,135]
        im=Image.fromarray(np.clip(colors*(1.02-.13*v+grain)[...,None],0,255).astype('uint8'))
        edge=[(4.9,.55),(12.4,1.83),(11.95,4.32),(11.95,30.04),(12.5,33.42),(4.82,34.5),(.5,30.25),(.5,4.11),(4.9,.55)]
        line(im,edge,'#cbb28a',1.7)
    else:
        return  # These islands are filled by paint_head at native resolution.
    atlas.paste(im,(x*S,y*S))


for part in parts.values():
    paint(part)
img = atlas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#4a5a4a',hair=HAIR,brow_tilt=-.2,
                 smile=1,grin=.3,blush=.3,lash=1,contrast=1,fringe=7)
# Warm pinpoint freckles skip the tip shadow and the eye boxes.
nx,ny=parts['head']['face_marks']['nose']
for dx,dy in [(-14,-3),(-12,-5),(-10,-2),(-8,-4),(-5,-3),(-2,-4),(1,-5),
              (4,-3),(7,-4),(9,-2),(11,-5),(14,-3),(12,-1)]:
    pos=(nx+dx,ny+dy)
    img.putpixel(pos,tuple(int(ch*k) for ch,k in zip(img.getpixel(pos),(.81,.72,.68))))
# Match the two edge columns of every wrapped island after downsampling.
for part in parts.values():
    if part['uv']=='tube':
        x,y,w,h=part['rect']
        for row in range(y,y+h):
            left,right=img.getpixel((x,row)),img.getpixel((x+w-1,row))
            matched=tuple((a+b)//2 for a,b in zip(left,right))
            img.putpixel((x,row),matched)
            img.putpixel((x+w-1,row),matched)
img.save(MODEL_DIR / 'texture.png')
print('Painted copper bunches, freckles, a mustard helmet and the animated grin.')
print('Painted the purple hoodie, cargo shorts, pads, high-tops and striped deck.')
print('The grip and underside share UVs and display the same deck artwork.')

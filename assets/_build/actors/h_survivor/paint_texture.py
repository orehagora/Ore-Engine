"""Paint the h_survivor atlas at four times its export resolution."""
import json
import math
from pathlib import Path
import random
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
DATA = json.loads((ROOT / 'islands.json').read_text())
PARTS = {p['part']: p for p in DATA['islands'] if not p['shares']}
S = 4
SKIN = '#b88a62'
OLIVE = '#5a5a3e'
LEGS = '#4a4038'
THREAD = '#aa9872'
rng = random.Random(418)
glints = []


def scaled(points):
    return [(round(x*S), round(y*S)) for x, y in points]


class Tile:
    def __init__(self, name):
        self.x, self.y, self.w, self.h = PARTS[name]['rect']
        self.im = Image.new('RGB', (self.w*S, self.h*S))

    def coat(self, fn, color, **kw):
        on_canvas(fn, 0, 0, self.w, self.h, color, self.im, big=S, **kw)

    def line(self, points, color, width=1):
        ImageDraw.Draw(self.im).line(scaled(points), fill=color, width=max(1, round(width*S)), joint='curve')

    def stain(self, box, color, opacity, blur):
        mask = Image.new('L', self.im.size)
        ImageDraw.Draw(mask).ellipse(scaled([box[:2], box[2:]]), fill=opacity)
        self.im.paste(color, (0, 0, *self.im.size), mask.filter(ImageFilter.GaussianBlur(blur*S)))

    def fabric(self, points, fn, color, **kw):
        mask = Image.new('L', self.im.size)
        ImageDraw.Draw(mask).polygon(scaled(points), fill=255)
        box = mask.getbbox()
        if box:
            w, h = box[2]-box[0], box[3]-box[1]
            cloth = fn(max(2, math.ceil(w/S)), max(2, math.ceil(h/S)), color, **kw)
            self.im.paste(cloth.resize((w,h), Image.BICUBIC), box, mask.crop(box))

    def stitch(self, points, color=THREAD):
        for (x,y),(u,v) in zip(points, points[1:]):
            length = math.hypot(u-x,v-y)
            for a in np.arange(.6, length-.5, 2.6):
                b = min(length, a+1.05)
                self.line([(x+(u-x)*j/length,y+(v-y)*j/length) for j in (a,b)],color,.58)

    def patch(self, x, y, w, h, style):
        pts = [(x+1,y),(x+w,y+.8),(x+w-.6,y+h),(x,y+h-.7)]
        mat,col = {'denim':(weave,'#52606a'), 'hide':(leather,'#694832'),
                   'plaid':(weave,'#774c3c'), 'knee':(folds,'#655645')}[style]
        self.line(pts+[pts[0]], '#322c24', 2)
        self.fabric(pts,mat,col)
        if style == 'plaid':
            for j in range(2,w-1,4):
                self.line([(x+j,y+.7),(x+j-.4,y+h-1)],'#454537',1.4)
            for j in range(2,h,4):
                self.line([(x+.5,y+j),(x+w-.6,y+j+.4)],'#b0966c',.7)
        self.stitch(pts+[pts[0]])

    def buckle(self,x,y):
        pts = [(x-2,y-1.5),(x+2,y-1.5),(x+2,y+1.5),(x-2,y+1.5)]
        self.line(pts+[pts[0]], '#252421', 2)
        self.fabric(pts,metal,'#a69e84')
        self.line([(x-1,y),(x+1,y)],'#352f29',1)
        glints.append((self.x+round(x-1),self.y+round(y-1)))


def strap(t,pts,width):
    t.line(pts,'#302921',width+1.5)
    t.line(pts,'#564634',width)
    t.line([(x-width*.3,y) for x,y in pts],'#84745b',.8)


def pocket(t,x,y,w,h,color):
    shape = [(x,y),(x+w,y-.6),(x+w-.6,y+h-1),(x+w*.5,y+h),(x+.7,y+h-1)]
    t.line(shape+[shape[0]],'#37382d',1.6)
    t.fabric(shape,folds,color,n=2)
    flap = [(x-.3,y),(x+w+.3,y-.6),(x+w,y+2),(x+w*.5,y+3.5),(x,y+2.6)]
    t.line(flap+[flap[0]],'#35372c',1.2)
    t.fabric(flap,folds,color,n=2)
    t.stitch(shape[1:],'#918769')
    t.line([(x+w*.5-1,y+2),(x+w*.5+1,y+2)],'#39362c',1.5)
    glints.append((t.x+round(x+w*.5),t.y+round(y+1)))


def fray(t,y):
    t.line([(0,y),(t.w,y)],'#332f28',1)
    for x in np.arange(.5,t.w,1.6):
        t.line([(x,y+rng.uniform(-1,0)),(x-.45,y+rng.uniform(.4,1.8))],
               rng.choice(('#766952','#968366','#504838')),.6)


def torso(t):
    for x,w,seed in [(0,37,9),(37,36,17)]:
        on_canvas(folds,x,0,w,t.h,OLIVE,t.im,big=S,n=5,seed=seed,strength=1.4,drop=.34)
    t.stain((49,9,59,44),'#302f24',100,2.5)
    for x in [0,33,37,70]:
        t.stain((x-2,9,x+3,24),'#2e2d24',95,2)
    for x in (4,22):
        pocket(t,x,16,10,9,'#66664b')
    t.patch(6,29,8,8,'denim')
    t.patch(25,32,7,6,'hide')
    t.patch(55,24,10,8,'plaid')
    t.patch(40,34,7,6,'denim')
    for pts in [[(11,0),(6,7),(3,15)],[(26,0),(31,8),(34,16)],
                [(47,0),(43,10),(44,22),(39,38)],[(62,0),(66,11),(65,22),(70,38)]]:
        strap(t,pts,3.3)
    t.line([(12,0),(14,6),(18,10),(22,6),(25,0)],'#38382a',2)
    t.line([(18.2,8),(18.2,44)],'#33332a',2.4)
    for y in range(10,44,2):
        t.line([(17.6,y),(18.9,y+.7)],'#a29879',.65)
    t.buckle(18,11)


def pack(t):
    t.coat(folds,'#4a5a5a',seed=35,n=6,strength=1.45,round_=.15,drop=.38)
    for x in (12,82):
        t.fabric([(x,2),(x+2,2),(x+2,36),(x,36)],metal,'#79796e')
    # The outward face crosses the atlas seam. Repeat the flap across both ends.
    for x in (-15,82,32):
        flap=[(x,3),(x+30,3),(x+28,11),(x+15,14),(x+2,11)]
        t.line(flap+[flap[0]],'#303c3b',2)
        t.fabric(flap,folds,'#62726d',n=3,seed=21)
        t.stitch(flap[1:],'#949982')
    pocket(t,18,16,12,15,'#5a6862')
    pocket(t,65,17,12,13,'#566863')
    for x in (7,38,57,89):
        strap(t,[(x,3),(x+.6,13),(x,32)],3.3)
        t.buckle(x,16)
    for _ in range(33):
        x=rng.uniform(0,97)
        y=rng.uniform(28,39)
        t.stain((x-3,y-1,x+4,y+2),'#54402e',rng.randint(70,180),.75)


def skin(t):
    v,u = np.mgrid[:t.h*S,:t.w*S]
    m=(.63+.37*np.sin(np.pi*u/(t.w*S-1)))*(.98+.05*np.cos(v/(t.h*S)*np.pi))
    rgb=np.array(ImageColor.getrgb(SKIN))*m[...,None]**np.array([1,1.32,1.7])
    t.im=Image.fromarray(rgb.astype('uint8'))


def garment(name,t):
    w,h=t.w,t.h
    if name=='torso':
        torso(t)
    elif name=='backpack':
        pack(t)
    elif name=='bedroll':
        t.coat(folds,'#6a5a3a',seed=23,n=5,direction=82)
        t.line([(6,0),(7,12),(6,26),(6,37)],'#443821',1.3)
        for y in (8,25):
            t.fabric([(0,y),(w,y),(w,y+3.5),(0,y+3.5)],leather,'#483727')
            t.line([(0,y+.5),(w,y+.5)],'#958065',.7)
            t.buckle(12,y+1.7)
        # End triangles collapse onto one UV row. Wind the edge of the
        # blanket and vary that sampled row to suggest the rolled layers.
        for y in (1.9,35.1):
            a=np.linspace(0,3.9*math.pi,100)
            r=np.linspace(.03,1,len(a))
            t.line(list(zip(16+14*r*np.cos(a),y+1.8*r*np.sin(a))),'#382e21',.8)
    elif name=='hat':
        t.coat(weave,'#8a3e2e',cell=3,seed=7)
        for x in (8,17,26):
            t.line([(x+1,1),(x-.6,8),(x,16)],'#623428',1)
            t.line([(x+1.8,1),(x+.3,8),(x+.8,16)],'#a1543e',.65)
        t.fabric([(0,16.7),(w,16.7),(w,h),(0,h)],weave,'#693529',cell=3)
        t.line([(0,16.8),(w,16.8)],'#ad5d44',.75)
        t.fabric([(21,9),(27,9),(26.6,14),(20.5,14)],weave,'#724c3e',cell=2)
        for x in (21,23,25):
            t.line([(x,13.7),(x+1.2,9)],'#b28966',.7)
    elif name=='scarf':
        t.coat(weave,'#7a6a50',cell=3,seed=4)
        for y in (14,20):
            t.line([(0,y),(6,y-.6),(16,y+1.8),(25,y)],'#514735',1.6)
            t.line([(0,y-.8),(6,y-1.4),(16,y+.8),(25,y-.8)],'#97866b',.85)
        for x in range(1,w,2):
            t.line([(x,7.5),(x-.6,9+rng.random()*1.5)],rng.choice(('#b3a184','#4a4031')),.85)
    elif name in ('jacket','uparm_L','forearm_R'):
        t.coat(folds,OLIVE,seed={'jacket':11,'uparm_L':16,'forearm_R':25}[name],
               n=5 if name=='jacket' else 3,direction=65,strength=1.4,drop=.31)
        if name=='jacket':
            t.patch(4,13,9,8,'plaid')
            t.patch(26,8,9,8,'hide')
            fray(t,28.8)
        elif name=='uparm_L':
            t.patch(4,17,10,8,'hide')
            t.stitch([(10,1),(8,12),(6,16)])
        else:
            t.fabric([(0,16),(w,16),(w,19.6),(0,19.6)],folds,'#53543c',direction=0,n=2)
            t.line([(0,16),(w,16)],'#79795b',.8)
            t.buckle(10,17.6)
    elif name in ('hips','thigh_L','shin_L'):
        t.coat(folds,LEGS,n=4,seed={'hips':3,'thigh_L':7,'shin_L':13}[name],
               direction=15 if name=='hips' else 67,spread=35,strength=1.55)
        t.line([(6,0),(5,h*.53),(6,h)],'#373029',1.5)
        t.stitch([(7,0),(6,h*.53),(7,h)],'#83725e')
        if name=='hips':
            t.line([(14,4),(16,11),(21,17),(25,12),(28,4)],'#3a332d',1)
        elif name=='shin_L':
            t.patch(13,2,13,10,'knee')
            fray(t,38.8)
        else:
            t.line([(8,0),(11,5),(15,8)],'#90806a',1)
            t.patch(26,18,7,9,'knee')
    elif name=='foot_L':
        t.coat(leather,'#493629',seed=27,worn=.85)
        t.stain((0,4,11,8),'#a68b69',155,1)
        t.line([(0,8.1),(13,8.4),(22,8),(33,8)],'#a38c6a',.75)
        t.line([(0,9.3),(33,9.3)],'#292622',2)
        for x in (12,15,18):
            t.line([(x,4.8),(x+2,2.2)],'#231f1c',1.7)
            t.line([(x,4.4),(x+2,2)],'#b09a78',.8)
    elif name=='hand_L':
        skin(t)
        for x in (3,5.6,8.1,10.5):
            t.stain((x-1,8.7,x+1.3,11),'#d5a27b',125,.6)
            t.line([(x,12),(x-.4,15.4),(x+.1,19)],'#78503c',.75)
            t.line([(x+.5,16.4),(x+1.1,16.6)],'#c29773',.8)
        t.stain((2,11,9,14),'#634b35',75,.7)
    elif name=='forearm_L':
        skin(t)
        for j in range(3):
            y=6+j*3.2
            pts=[(x,y+1.5*math.cos(x/(w-1)*2*math.pi+j*.7)) for x in range(w+1)]
            outline=pts+[(x,v+3.8) for x,v in reversed(pts)]
            t.fabric(outline,folds,'#bdb6a0',seed=52+j,round_=.39,direction=8,n=2)
            t.line(pts,'#777367',.95)
            t.line([(x,v+.75) for x,v in pts],'#c5bfad',.65)
        t.stain((18,10,23.5,12.5),'#885248',95,.7)
        t.fabric([(0,0),(w,0),(w,2.6),(0,2.6)],folds,OLIVE,n=2,direction=0)
    else:
        raise ValueError(name)


def paint():
    base=Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    tiles={}
    for name in PARTS:
        if name in ('head','hair','neck','ears','mouth'):
            continue
        tile=Tile(name)
        garment(name,tile)
        tiles[name]=tile
        canvas.paste(tile.im,(tile.x*S,tile.y*S))
    small=canvas.resize(base.size,Image.LANCZOS)
    # Render the border texels in isolation to suppress ringing between
    # adjacent islands. Keep unused atlas space exactly as exported.
    atlas=base.copy()
    for name,t in tiles.items():
        local=t.im.resize((t.w,t.h),Image.LANCZOS)
        interior=(1,1,t.w-1,t.h-1)
        local.paste(small.crop((t.x+1,t.y+1,t.x+t.w-1,t.y+t.h-1)),interior)
        if PARTS[name]['uv']=='tube':
            edge=Image.blend(local.crop((0,0,1,t.h)),local.crop((t.w-1,0,t.w,t.h)),.5)
            local.paste(edge,(0,0))
            local.paste(edge,(t.w-1,0))
        atlas.paste(local,(t.x,t.y))
    atlas=atlas.quantize(colors=256,dither=Image.NONE).convert('RGB')
    for point in glints:
        atlas.putpixel(point,(184,174,146))
    atlas=paint_head(ROOT,atlas,skin=SKIN,iris='#2a1a10',hair='#3a2a1e',
                     brow_tilt=.4,smile=0,contrast=1.2,lash=.8)
    hx,hy,hw,hh=PARTS['hair']['rect']
    atlas.paste(atlas.crop((hx,hy,hx+1,hy+hh)),(hx+hw-1,hy))
    marks=PARTS['head']['face_marks']
    x,y,w,h=marks['eye_on_image_left']
    for dx,dy,s in [(0,0,.08),(1,0,.14),(2,1,.21),(3,1,.17),(4,2,.14),(5,2,.09),(2,2,.09)]:
        pos=(x+dx,y+h+4+dy)
        atlas.putpixel(pos,tuple(round(c*(1-s)) for c in atlas.getpixel(pos)))
    x,y,w,h=marks['eye_on_image_right']
    by=marks['brow'][1]
    for p in [(x+w-3,by-3),(x+w-4,by-2),(x+w-4,by-1)]:
        atlas.putpixel(p,tuple(round(c*.76+d*.24) for c,d in zip(atlas.getpixel(p),(217,154,119))))
    atlas=sync_mouth_frames(ROOT,atlas)
    atlas.save(ROOT/'texture.png')


if __name__=='__main__':
    paint()


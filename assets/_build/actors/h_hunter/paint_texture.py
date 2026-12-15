"""Paint the hunter atlas. Coordinates in the detail painters are local texels."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
RUST = '#8a4a3a'
SUIT = '#2a2a30'
BONE = '#c8bca4'


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def pixels(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255)))


class Tile:
    def __init__(self, w, h, seed):
        self.w, self.h = w, h
        self.seed = seed
        self.rng = np.random.default_rng(seed)
        self.im = Image.new('RGB', (w*S, h*S))
        self.y, self.x = (np.indices((h*S, w*S)) + .5) / S

    def coat(self, fn, colour, **kw):
        on_canvas(fn, 0, 0, self.w, self.h, colour, self.im, seed=self.seed, **kw)

    def line(self, points, colour, width=.75):
        ImageDraw.Draw(self.im).line([(round(x*S), round(y*S)) for x,y in points],
                                     fill=colour, width=max(1, round(width*S)), joint='curve')

    def panel(self, points, colour=RUST, brightness=1):
        # Local gradients and bevels give each overlapping plate its own light.
        mask = Image.new('L', self.im.size)
        ImageDraw.Draw(mask).polygon([(x*S,y*S) for x,y in points], fill=255)
        xs, ys = zip(*points)
        u = (self.x-min(xs))/max(.1,max(xs)-min(xs))
        v = (self.y-min(ys))/max(.1,max(ys)-min(ys))
        light = .63 + .29*np.sin(np.pi*np.clip(u,0,1)) + .24*np.exp(-((v-.18)/.24)**2) - .24*v
        light += .16*np.exp(-((u-.37)/.16)**2-((v-.32)/.38)**2)
        grain = np.asarray(metal(self.w,self.h,colour,seed=self.seed).resize(self.im.size,Image.BICUBIC))
        plate = pixels(.19*grain + .81*rgb(colour)*light[...,None]*brightness)
        shadow = mask.filter(ImageFilter.GaussianBlur(S*.65))
        self.im.paste('#201d20', (0,S), shadow)
        self.im.paste(plate,(0,0),mask)
        self.line(points[:2],tuple((rgb(colour)*1.16).clip(0,255).astype(int)),.55)

    def stud(self, x, y):
        d = ImageDraw.Draw(self.im)
        d.ellipse(((x-1)*S,(y-1)*S,(x+1)*S,(y+1)*S),fill='#3c3431')
        self.line([(x-.5,y-.45),(x+.35,y-.45)],'#c1ad94',.75)


def helmet(t, palette_reference=False):
    t.coat(metal,BONE,streak=.31)
    x,y = t.x,t.y
    dist = np.minimum(abs(x-33.5),np.minimum(x,67-x))
    stripe = np.clip((2.3+.045*np.maximum(10-y,0)-dist)*2,0,1)
    base = rgb(BONE)+(rgb(RUST)-rgb(BONE))*stripe[...,None]
    light = .98-.44*(y/30)**1.6+.19*np.exp(-((y-6)/4.6)**2)
    light += .11*np.cos((x-31)/67*2*np.pi)
    if palette_reference:
        for cx,cy,rx,ry in [(13,15,3.5,1.9),(52,21,2.2,3),(8,17,1.4,1.1)]:
            light -= .47*np.exp(-((x-cx+.55*(y-cy))/rx)**2-((y-cy)/ry)**2)
    t.im = pixels(base*light[...,None]*(.90+.13*np.asarray(t.im)/rgb(BONE)))
    for sign in (-1,1):
        def side(points):
            return [(33.5+sign*px,py) for px,py in points]
        seam = side([(9,4),(11,8),(13,10),(18,11),(20,15),(26,16),(30,14)])
        t.line([(a,b+.65) for a,b in seam],'#b2a792')
        t.line(seam,'#685e52')
        t.line(side([(9,23),(15,21),(20,17),(26,18)]),'#665d53',1)
        if palette_reference:
            t.stud(33.5+sign*18,18.8)
    if palette_reference:
        ImageDraw.Draw(t.im).ellipse((23*S,11*S,44*S,22*S),fill='#253338')
    for _ in range(24):
        a,b=t.rng.uniform([2,6],[63,26])
        t.line([(a,b),(a+1.8,b-1.1)],'#e0cdb1',.45)


def visor(t):
    x,y=t.x/32,t.y/13
    radius=np.hypot((x-.5)/.5,(y-.5)/.5)
    edge=np.exp(-((radius-.86)/.1)**2)
    sky=np.exp(-((y-.25)/.26)**2-((x-.42)/.44)**2)
    streak=np.exp(-((y-(.21+.66*(x-.55)**2-.10*x))/.046)**2-((x-.39)/.28)**4)
    t.im=pixels(rgb('#1a2a30')*(.53+.43*sky[...,None])+edge[...,None]*[9,23,22]
                +sky[...,None]*[10,14,15]+streak[...,None]*[109,120,114])


def torso(t):
    t.coat(folds,SUIT,n=4,direction=60)
    for offset, power in [(0,1),(34.5,.89)]:
        def plate(points, gain=1):
            t.panel([(x+offset,y) for x,y in points],brightness=power*gain)
        for y,half in [(34,10),(28,10.8),(22,12)]:
            plate([(17-half,y),(17+half,y),(16+half,y+5),(17,y+7),(18-half,y+5)])
        plate([(4,3),(11,1),(17,4),(23,1),(30,3),(32,13),(29,20),
               (24,23),(17,25),(10,23),(5,20),(2,13)])
        if offset:
            plate([(15,4),(19,4),(20,13),(18.6,23),(18.5,35),(16.3,37),(15,22),(14,13)],1.08)
        else:
            for s in (-1,1):
                pts=[(17+s*x,y) for x,y in [(2,9),(7,7),(12,7),(14,10)]]
                t.line(pts,'#6b4034')
                t.line([(x,y+.7) for x,y in pts],'#a1654c',.55)
        for px,py in [(6,6),(28,6),(7,18),(27,18)]:
            t.stud(offset+px,py)
    for px,py in [(9,13),(10,14),(25,20),(22,30),(62,9),(44,17)]:
        t.line([(px,py),(px+2,py-1.1)],'#b08a6e',.55)


def cloak(t):
    t.coat(folds,'#6a5a48',n=6,strength=1.5,direction=91,spread=10,round_=.18,drop=.37)
    x,y=t.x,t.y
    hem=76+.09*x+1.5*np.sin(x*.62)+.9*np.sin(x*1.71)
    dust=np.clip((y-50)/30,0,1)
    grain=t.rng.normal(0,1.2+6*dust)
    shade=1-.42*np.clip((y-hem+2)/3,0,1)
    t.im=pixels(np.asarray(t.im)*shade[...,None]+(grain+4*dust)[...,None])
    for _ in range(85):
        px=t.rng.uniform(12,54)
        py=75+.09*px+t.rng.uniform(-2,5)
        t.line([(px,py),(px-.35,py+t.rng.uniform(.6,3))],
               t.rng.choice(['#403731','#80725c','#544638']),.4)


def garment(name,t):
    w,h=t.w,t.h
    if name in ('hips','thigh','uparm','neck'):
        t.coat(folds,SUIT,n=3,direction=66,spread=25,drop=.26)
        for sign in (-1,1):
            def pos(u,v):
                return (w*(.5+sign*u),h*v)
            seam=[pos(.33,0),pos(.27,.28),pos(.31,.69),pos(.24,1)]
            t.line(seam,'#191a20',1.25)
            t.line([(x+.7,y) for x,y in seam],'#44434a',.6)
            for v in [.49,.58,.68]:
                t.line([pos(.29,v),pos(.39,v-.055)],'#18191e',.8)
    elif name in ('shin','forearm','collar'):
        t.coat(metal,RUST,streak=.39)
        if name=='collar':
            t.panel([(0,2),(w,2),(w,10),(.5*w,13),(0,10)])
        else:
            t.panel([(w*.18,h*.12),(w*.4,h*.03),(w*.66,h*.05),(w*.83,h*.18),
                     (w*.72,h*.78),(w*.54,h*.92),(w*.31,h*.82)])
            t.line([(w*.46,h*.19),(w*.43,h*.51),(w*.52,h*.80)],'#ab7056',.75)
            t.stud(w*.70,h*.21)
            for px,py in [(.35,.32),(.37,.36),(.61,.7)]:
                t.line([(px*w,py*h),(px*w+2.3,py*h-1.4)],'#b99b80',.55)
    elif name=='gunbelt':
        t.coat(leather,'#4a3424',worn=.9)
        for px in (1,3,11,13):
            t.panel([(px,5),(px+1.3,5),(px+1.3,18),(px,19)],'#76583b')
            t.line([(px,10),(px+1.4,10)],'#32251f',2)
        t.panel([(5.8,6),(9.2,6),(9.2,18),(5.8,18)],'#8f8778')
        t.line([(6.8,9),(8.4,9),(8.4,15),(6.8,15)],'#443f39',1)
    elif name=='holster':
        t.coat(leather,'#4a3424')
        t.panel([(0,0),(4,0),(6,2.7),(2,3)],'#58616a')
        t.line([(2.5,4),(7,5.1),(11,4)],'#82644c',.75)
    elif name=='hand':
        t.coat(leather,SUIT)
        for px in (2.6,4.9,7.2,9.1):
            t.line([(px,10),(px-.4,14),(px-.7,17)],'#14161a')
            t.panel([(px-1,8),(px+.45,8),(px+.45,9.8),(px-.9,10.1)],'#595651')
    elif name=='foot':
        t.coat(leather,SUIT)
        t.panel([(0,4),(9,2.7),(13,5.7),(12,7),(0,7.4)],'#44434a')
        t.line([(0,7.7),(15,7.6),(31,7.2)],'#17171b',2)


def main():
    layout=json.loads((MODEL_DIR/'islands.json').read_text())
    base=Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    islands=[e for e in layout['islands'] if not e['shares']]
    painters={'torso':torso,'cloak':cloak,'faceplate':visor}
    for seed,e in enumerate(islands,11):
        name=e['part'].split('_')[0]
        if name in ('head','hair','mouth'):
            continue
        x,y,w,h=e['rect']
        tile=Tile(w,h,seed)
        if name=='helmet':
            helmet(tile, palette_reference=True)
            clean_helmet=Tile(w,h,seed)
            helmet(clean_helmet)
            helmet_box=(x,y,x+w,y+h)
        elif name in painters:
            painters[name](tile)
        else:
            garment(name,tile)
        canvas.paste(tile.im,(x*S,y*S))
    # Keep the original adaptive palette and assignments for untouched texels.
    reference=canvas.resize(base.size,Image.LANCZOS)
    indexed=reference.quantize(colors=256,dither=Image.NONE)
    img=indexed.convert('RGB')
    hx,hy=helmet_box[:2]
    canvas.paste(clean_helmet.im,(hx*S,hy*S))
    clean=np.asarray(canvas.resize(base.size,Image.LANCZOS).crop(helmet_box))
    changed=np.any(clean != np.asarray(reference.crop(helmet_box)),axis=2)
    palette=np.array(indexed.getpalette(),dtype=np.int32).reshape(-1,3)
    distances=((clean[changed,None,:]-palette)**2).sum(axis=2)
    patch=np.array(img.crop(helmet_box))
    patch[changed]=palette[distances.argmin(axis=1)]
    img.paste(Image.fromarray(patch),(hx,hy))
    # The neck geometry is the charcoal pressure seal beneath the collar.
    neck=next(e['rect'] for e in islands if e['part']=='neck')
    x,y,w,h=neck
    seal=img.crop((x,y,x+w,y+h))
    img=paint_head(MODEL_DIR,img,skin='#a87050',iris='#5a3a1a',hair='#3a2418',
                   brow_tilt=.4,smile=0,contrast=1.2,lash=1.1)
    img.paste(seal,(x,y))
    for e in islands:
        if e['uv']=='tube':
            x,y,w,h=e['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()

"""Repaint the bunny streamer's 256 x 128 atlas from the original UV layout."""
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
SKIN = '#d7a07c'
HAIR = '#c8a0a8'
DENIM = '#4a6a8a'
CREAM = '#dfd5c5'
PINK = '#c6909c'
TAU = 2 * np.pi


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def raster(values):
    return Image.fromarray(np.clip(values, 0, 255).astype('uint8'))


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5) / S, (y + .5) / S


def material(w, h, fn, colour, **kwargs):
    panel = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, panel, big=S, **kwargs)


def line(panel, points, colour, width=1):
    ImageDraw.Draw(panel).line([(round(x*S), round(y*S)) for x, y in points],
                               fill=colour, width=max(1, round(width*S)), joint='curve')


def seam(panel, points, stitch='#a09d90'):
    line(panel, points, '#2e4356', 1.5)
    for a, b in zip(points, points[1:]):
        a, b = np.array(a), np.array(b)
        length = np.linalg.norm(b-a)
        direction = (b-a)/length
        for t in np.arange(0, length, 2.35):
            offset = np.array([-.45, -.38])
            line(panel, [a+direction*t+offset, a+direction*min(length,t+1.35)+offset], stitch, .55)


def striped(w, h, seed, period, phase=0, sock=False):
    cloth = material(w, h, folds, CREAM, seed=seed, direction=57, n=3, round_=.40, strength=.85 if seed == 21 else 1.3)
    if sock:
        yarn = material(w, h, weave, CREAM, seed=seed, cell=3)
        cloth = Image.blend(cloth, yarn, .18)
    x, y = grid(w, h)
    wave = np.sin(TAU*(y+phase+.2*np.cos(TAU*x/w))/period)
    band = (.5 + .5*np.tanh(3*wave))[...,None]
    out = np.asarray(cloth) * (1 + band*(rgb(PINK)/rgb(CREAM)-1))
    if sock:
        rib = 1 - .11*(.5+.5*np.cos(TAU*x/2)) * (y < 3)
        for cable in (.28, .34):
            rib -= .045*np.exp(-((x-w*cable-.3*np.sin(y))/.4)**2)
        out *= rib[...,None]
    return raster(out)


def torso():
    panels = []
    for back in (False, True):
        w, h = 34, 52
        shirt = striped(w, h, 17+back, 7)
        denim = material(w, h, folds, DENIM, seed=6+back, n=5, direction=78, drop=.25)
        x, y = grid(w,h)
        shape = 1-.15*np.exp(-((y-28)/4)**2) * np.exp(-((x-17)/12)**4)
        if back:
            shape = .91-.16*np.exp(-((x-17)/3.4)**2)
        denim = raster(np.asarray(denim)*shape[...,None])
        mask = Image.new('L', shirt.size)
        left = [(9,15),(8,22),(6,30),(0,37)]
        right = [(34-a,b) for a,b in left]
        edge = left[::-1]+right
        if back:
            edge = [(0,36),(7,32),(17,30),(27,32),(34,36)]
        polygon = edge + [(35,53),(-1,53)]
        ImageDraw.Draw(mask).polygon([(a*S,b*S) for a,b in polygon], fill=255)
        for start,end in ((9,24 if back else 10),(25,10 if back else 24)):
            points = [(start,-1),(end,33 if back else 17)]
            line(mask,points,255,4)
            for offset in (-1.7,1.6):
                line(denim,[(a+offset,b) for a,b in points],'#728392',.6)
        seam(denim,edge)
        if not back:
            pocket = [(11.8,20),(22.4,20),(22.4,29.8),(11.8,29.8)]
            pm = Image.new('L', shirt.size)
            ImageDraw.Draw(pm).polygon([(a*S,b*S) for a,b in pocket], fill=255)
            denim.paste(material(w,h,folds,'#566f87',seed=33,n=4,strength=.25),mask=pm)
            seam(denim,pocket+[pocket[0]])
            line(denim,[(12,21.5),(22,21.5)],'#82929b',.7)
        shirt.paste(denim,mask=mask.filter(ImageFilter.GaussianBlur(.65)))
        panels.append(shirt)
    out = Image.new('RGB',(68*S,52*S))
    for i,panel in enumerate(panels):
        out.paste(panel,(34*S*i,0))
    return out


def skirt(w,h):
    panel = material(w,h,folds,DENIM,seed=29,n=6,spread=15,strength=1.55,drop=.28)
    x,y = grid(w,h)
    weight = 1-.26*(y>h-5)-.14*(y<4)
    panel = raster(np.asarray(panel)*weight[...,None])
    for u in (.12,.36,.64,.88):
        seam(panel,[(w*u,4),(w*u+.55,24),(w*u,h-5)],'#87909a')
    for v in (3.8,h-4.5):
        seam(panel,[(0,v),(w,v)])
    return panel


def skin(w,h,hand=False):
    x,y = grid(w,h)
    u,v = x/w,y/h
    light = .66+.34*np.sin(np.pi*u)**1.4
    if hand:
        light *= 1-.15*np.exp(-((v-.54)/.075)**2)-.12*v
    else:
        light *= .98-.25*np.exp(-((v-.43)/.17)**2)-.08*v
        light += .06*np.exp(-((v-.89)/.09)**2-((u-.48)/.17)**2)
    panel = raster(rgb(SKIN)*light[...,None]**[1,1.32,1.7])
    if hand:
        for i in range(3):
            a = 4+i*2.5
            line(panel,[(a,12+i%2),(a-.2,16),(a-.7,21)],'#90674f',.85)
        for i in range(4):
            a = 3+i*2.45
            line(panel,[(a,18.6),(a-.1,19.6)],'#d9aa92',.7)
    return panel


def bun(w,h):
    x,y = grid(w,h)
    u,v = x/w,y/h
    angle = TAU*u
    strand = TAU*(2.5*v+u+.70*np.sin(angle+.2)+.14*np.sin(2*angle+.8))
    light = .74+.23*np.cos(angle-3.85)+.14*np.exp(-((v-.28)/.22)**2)-.20*v
    light += .09*np.sin(strand)+.045*np.sin(2*strand+.8)+.035*np.sin(3*strand)
    return raster(rgb(HAIR)*light[...,None]**[1,1.13,1.03])


def bunny_ears(w,h):
    fur = material(w,h,folds,'#e0d8dc',seed=46,n=2,strength=.30,round_=.34)
    x,y = grid(w,h)
    rng = np.random.RandomState(29)
    strands = Image.new('L',fur.size,128)
    for i in range(165):
        a,b = rng.uniform(0,w),rng.uniform(-5,h)
        line(strands,[(a,b),(a+.8*np.sin(TAU*a/w),b+rng.uniform(3,5))],
             int(rng.uniform(51,205)),.48)
    illumination = (.98-.15*np.exp(-(y/3.2)**2)-.16*(y/h)**4+
                    (np.asarray(strands.filter(ImageFilter.GaussianBlur(.65)),float)-128)/420)
    # Both ears share this front quad. Its centre is 3/8 around the four-sided tube.
    radius = ((x/w-.375)/.079)**2 + ((y/h-.51)/.409)**2
    inner = (.5-.5*np.tanh((radius-1)*3))[...,None]
    pink = rgb('#d69faa')*(.88+.13*(x/w))[...,None]
    return raster((np.asarray(fur)*(1-inner)+pink*inner)*illumination[...,None])


def shoe(w,h):
    panel = material(w,h,leather,'#513b35',seed=13)
    x,y = grid(w,h)
    opening = np.clip(1-((x-19)/8)**2,0,1)*4.8
    sock = material(w,h,weave,'#cabeb0',seed=4,cell=3)
    panel.paste(sock,mask=raster(255.0*((y<opening)&(opening>0))))
    line(panel,[(16,0),(21,5.7)],'#322526',3.6)
    line(panel,[(15.7,0),(20.8,5.7)],'#775a4e',1.7)
    values = np.asarray(panel,dtype=float)
    values[y>8] *= .48
    values[(y>7.6)&(y<8.2)] *= 1.4
    return raster(values)


def paint():
    info = json.loads((MODEL_DIR/'islands.json').read_text())
    rect = {i['part']: i['rect'] for i in info['islands']}
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize(tuple(n*S for n in base.size),Image.NEAREST)
    for name, fn in {
        'torso': lambda w,h: torso(), 'skirt': skirt, 'bun_L': bun, 'bunny_band': bunny_ears,
        'hips': lambda w,h: material(w,h,folds,DENIM,seed=42),
        'uparm_L': lambda w,h: striped(w,h,5,7.4),
        'forearm_L': lambda w,h: striped(w,h,21,7.4,2),
        'shin_L': lambda w,h: striped(w,h,36,9.4,1,True),
        'hand_L': lambda w,h: skin(w,h,True), 'thigh_L': skin, 'foot_L': shoe,
    }.items():
        x,y,w,h = rect[name]
        part = fn(w,h)
        if name == 'forearm_L':
            cuff = material(w,h,weave,CREAM,cell=3,seed=23)
            part.paste(cuff.crop((0,23*S,w*S,h*S)),(0,23*S))
            line(part,[(0,23.4),(w,23.4)],'#a78888',.75)
        canvas.paste(part,(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for name in ('hips','skirt','thigh_L','bun_L','bunny_band','shin_L','uparm_L','forearm_L'):
        x,y,w,h = rect[name]
        img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    # Native-sized hardware stays legible on the bib and shoe strap.
    draw = ImageDraw.Draw(img)
    for name,dx,dy in [('torso',10,15),('torso',24,15),('foot_L',21,4)]:
        x,y,_,_ = rect[name]
        a,b = x+dx,y+dy
        steel = metal(3,3,'#b39b78')
        draw.ellipse((a-2,b-2,a+1,b+1),fill='#38373a')
        img.paste(steel.crop((0,0,2,2)),(a-1,b-1))
        draw.point((a-1,b-1),fill='#e8d6aa')
    img = paint_head(MODEL_DIR,img,skin=SKIN,hair=HAIR,iris='#5a3a2a',contrast=1.0,
                     brow_weight=1.5,brow_tilt=-.2,smile=1,grin=.3,blush=.6,lash=1.4,
                     hairline=.20,fringe=5)
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    paint()



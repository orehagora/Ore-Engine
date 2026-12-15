"""Repaint the mascot atlas from the UV layout and kit material painters."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = '#a8704a'
GOLD = '#d0a030'
TEAL = '#2a8a7a'
NAVY = '#2e3c66'
CREAM = '#e0e0d8'


def material(w, h, painter, color, seed, **settings):
    tile = Image.new('RGB', (w*S, h*S))
    on_canvas(painter, 0, 0, w, h, color, tile, big=S, seed=seed, **settings)
    return np.asarray(tile).astype(float)


def line(im, points, color, width):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=color, width=max(1, round(width*S)), joint='curve')


def raster(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def jacket(w, h, palette_sample=False):
    panels = []
    for back, width in enumerate((w//2, w-w//2)):
        a = material(width, h, folds, GOLD, 14+back, n=5, direction=65,
                     strength=1.3, round_=.44, drop=.2)
        y, x = np.mgrid[:h*S, :width*S] / S
        u = (x / width - .5)*2
        light = 1 - .24*np.exp(-((abs(u)-.94)/.25)**2-((y-10)/6)**2)
        if back:
            light -= .10*np.exp(-(u/.20)**2-((y-15)/10)**2)
        for level in (12, 23):
            d = y - (level + 1.15*(1-u*u))
            light *= 1 - .36*np.exp(-(d/1.05)**2) + .12*np.exp(-((d-1.5)/1.15)**2)
        hem = .47 + .05*np.cos(np.pi*x) - .07*(y >= h-1)
        if palette_sample:
            light *= np.where(y > h-3, .70, 1)
        else:
            light *= np.where(y >= h-3, hem, 1)
        im = raster(a * light[..., None])
        if not back:
            center = width/2
            line(im, [(center, 0), (center, h)], '#443a2b', 1.7)
            line(im, [(center+.65, 0), (center+.65, h)], '#ad9769', .45)
            pull = raster(material(3, 5, metal, '#a4a498', 40))
            im.paste(pull, (round((center-1.5)*S), 2*S))
            line(im, [(center, 4), (center, 5.6)], '#48443c', .9)
        panels.append(im)
    im = Image.new('RGB', (w*S, h*S))
    im.paste(panels[0])
    im.paste(panels[1], (panels[0].width, 0))
    return im


def island(name, w, h, palette_sample=False):
    y, x = (np.mgrid[:h*S, :w*S] + .5) / S
    u, v = x/w, y/h
    if name == 'torso':
        return jacket(w, h, palette_sample)
    if name.startswith('hat'):
        cap = name == 'hat'
        seed = {'hat': 22, 'hat_tail_L': 31, 'hat_tail_R': 32}[name]
        a = material(w, h, folds, TEAL, seed, direction=24 if cap else 74,
                     n=5 if cap else 2, drop=.28 if cap else .48)
        if cap:
            a *= np.where(y >= 26.5, .67, 1)[..., None]
            if palette_sample:
                for px, py in [(4,11),(10,22),(16,7),(22,18),(30,10),(37,22)]:
                    dot = .65*np.exp(-(((x-px)/1.18)**2+((y-py)/1.5)**2)**2)
                    a += dot[..., None] * [132,90,80]
                return raster(a)
            for px, py in [(5.5,11.5),(16.5,21.5),(27.5,9.5),(38.5,19.5)]:
                radius_sq = (x-px)**2 + (y-py)**2
                dot = np.exp(-(radius_sq/.5**2)**2)[..., None]
                a += dot * (np.array([212,218,190]) - a)
        return raster(a)
    if name in ('hips', 'thigh_L', 'uparm_L', 'collar'):
        shorts = name in ('hips','thigh_L')
        seed = {'hips':5, 'thigh_L':9, 'uparm_L':18, 'collar':23}[name]
        a = material(w,h,folds,NAVY if shorts else GOLD,seed,n=4 if shorts else 3,
                     direction=65 if shorts else 25, strength=1.4)
        if name in ('thigh_L','uparm_L'):
            a *= np.where(y >= h-(3 if shorts else 1.5), .62, 1)[...,None]
        im = raster(a)
        if shorts:
            line(im, [(w*.74,0),(w*.77,h)], '#1b233d', 1)
            if name == 'thigh_L':
                pocket = [(w*.55,.7),(w*.61,4),(w*.70,6),(w*.75,6.2)]
                line(im, [(px,py+.8) for px,py in pocket], '#536079', 1)
                line(im, pocket, '#151b30', 1.25)
        elif name == 'collar':
            line(im, [(w*.5,0),(w*.5,h)], '#6c5027', 1)
        return im
    if name in ('forearm_L','shin_L'):
        light = (.58+.42*np.sin(np.pi*u))*(.98-.17*v)
        light -= .17*np.exp(-(v/.18)**2)
        light += .09*np.exp(-((u-.47)/.21)**2-((v-.27)/.19)**2)
        a = np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.16,1.34]
        sock = name == 'shin_L'
        knit = material(w,h,weave,CREAM,61 if sock else 62,cell=3)
        if sock:
            knit *= np.where((y>14.8)&(y<16.0),.38,1)[...,None]
        return raster(np.where((y >= (13.5 if sock else 13.6))[...,None],knit,a))
    if name == 'hand_L':
        a = material(w,h,leather,CREAM,37,round_=.4,worn=.28)
        shade = np.clip(1 - a.mean(axis=2)/224,0,1)
        a += shade[...,None]*[-22,-4,20]
        for cx in (3.4,6.8,10.2):
            a *= (1-.21*np.exp(-((x-cx)/1.7)**2-((y-13)/1.6)**2))[...,None]
        im = raster(a)
        for i, cx in enumerate((4.1,7.2,10.1)):
            line(im, [(cx-.5,14+i%2),(cx,17),(cx-.3,21.5)], '#646974', .9)
        return im
    if name == 'foot_L':
        a = material(w,h,leather,'#c04a2a',51,worn=.3)
        # Side projection: toe on the left, tongue slopes up towards the ankle.
        rubber = np.array([225,216,193])*(1-.20*v-.12*u)[...,None]
        toe = x < 8.5-(y-8)*.65
        a = np.where(toe[...,None],rubber,a)
        sole = rubber*(1-.24*np.clip((y-11.4)/3.6,0,1))[...,None]
        a = np.where((y>=10.2)[...,None],sole,a)
        im = raster(a)
        for i in range(3):
            px, py = 11+4.2*i, 3.7-.92*i
            points = [(px,py),(px+1.3,py+2.7),(px+2.5,py+3.2)]
            line(im,points,'#713e31',2.3)
            line(im,points,'#dedac9',1.35)
        return im
    raise ValueError(name)


def shrink(canvas, size, tubes):
    img = canvas.resize(size, Image.LANCZOS)
    for x,y,w,h in tubes:
        edge = Image.blend(img.crop((x,y,x+1,y+h)),img.crop((x+w-1,y,x+w,y+h)),.5)
        img.paste(edge,(x,y))
        img.paste(edge,(x+w-1,y))
    return img


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    tubes = []
    revised = []
    for part in layout['islands']:
        name = part['part']
        if part['shares'] or name in ('head','mouth','neck','ears','hair'):
            continue
        x,y,w,h = part['rect']
        canvas.paste(island(name,w,h,palette_sample=True),(x*S,y*S))
        if name in ('hat', 'torso'):
            revised.append((name,x,y,w,h))
        if part['uv'] == 'tube':
            tubes.append((x,y,w,h))
    # Derive the established cloth palette from its original material samples.
    # Quantizing the revised canvas globally would recolor unrelated islands.
    samples = shrink(canvas, base.size, tubes)
    palette = samples.quantize(colors=256,dither=Image.NONE)
    img = palette.convert('RGB')
    for name,x,y,w,h in revised:
        canvas.paste(island(name,w,h),(x*S,y*S))
    painted = shrink(canvas, base.size, tubes)
    for name,x,y,w,h in revised:
        box = (x, y if name == 'hat' else y+h-3, x+w, y+h)
        detail = painted.crop(box)
        changed = np.any(np.asarray(detail) != np.asarray(samples.crop(box)), axis=2)
        ink = detail.quantize(palette=palette, dither=Image.NONE).convert('RGB')
        img.paste(ink, box, Image.fromarray(changed))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#3a2414',hair='#2a201c',
                     brow_tilt=-.1,smile=1,grin=1,blush=.3)
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()

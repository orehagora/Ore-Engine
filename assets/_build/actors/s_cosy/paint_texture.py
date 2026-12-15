"""Paint the cosy streamer's atlas from the model's original UV layout."""
import json

import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN, HAIR, WOOL = '#d09a74', '#5a3a22', '#6a7a4a'
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {i['part']: i for i in layout['islands'] if not i['shares']}


def rgb(hexcode):
    return np.array(ImageColor.getrgb(hexcode), dtype=float)


def pixels(a):
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))


def coords(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5) / S, (y + .5) / S


def material(fn, w, h, colour, **kwargs):
    tile = Image.new('RGB', (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **kwargs)
    return np.asarray(tile, dtype=float)


def knit(w, h, name, seed):
    x, y = coords(w, h)
    u, v = x/w, y/h
    body = name in ('front', 'back')
    yarn = material(weave, w, h, WOOL, cell=3, round_=0, seed=seed)
    creases = material(folds, w, h, WOOL, n=5 if body else 3,
                       direction=65 if body else 32, spread=32, seed=seed,
                       strength=1.05 if body else 1.3, drop=.22)
    shade = yarn[:, :, 1] / (122 * (1.06 - .18*v))
    rib = np.cos(2*np.pi*x/2.7)
    if body:
        if name == 'front':
            shade *= 1 + .23*np.exp(-((u-.48)/.35)**2 - ((v-.48)/.32)**2) - .22*v**3
        else:
            shade *= .94 - .16*np.exp(-((u-.5)/.12)**2) * np.sin(np.pi*v)
        cable = np.zeros_like(x)
        for offset in (.26, .5, .74):
            phase = y * 2*np.pi/9 + offset*5
            for sign in (-1, 1):
                dist = x-offset*w-sign*1.45*np.sin(phase)
                depth = .68 + .32*sign*np.cos(phase)
                cable += depth*(.41*np.exp(-((dist+.34)/.82)**2)
                                - .32*np.exp(-((dist-1)/.77)**2))
        hem = h-4 if name == 'front' else h-7
        shade *= np.where(y < hem, 1+cable, .83+.19*rib)
    elif name == 'collar':
        shade *= (.65 + .44*np.sin(np.pi*v)**.8) * (1+.19*rib)
    elif name == 'forearm_L':
        shade *= .84 + .16*np.clip(v/.25, 0, 1)
        shade *= np.where(y >= h-2.6, .82+.19*rib, 1)
    return pixels(creases*shade[..., None])


def curls(w, h):
    x, y = coords(w, h)
    u, v = x/w, y/h
    light = .77 + .26*np.cos(np.pi*u)**2 + .24*(1-v) - .24*v*v
    tile = pixels(rgb(HAIR)*(.78*light[..., None]))
    pen = ImageDraw.Draw(tile)
    rng = random.Random(312)
    for row, cy in enumerate(np.arange(-2, h+5, 4.3)):
        for col in range(16):
            cx = ((col+.48*(row%2))*w/16 + rng.uniform(-1.9, 1.9))%w
            yy = cy+rng.uniform(-1.5, 1.5)
            r = rng.uniform(2.7, 4.3)
            ry = r*rng.uniform(.64, 1.02)
            tilt = rng.uniform(-1.1, 1.1)
            start = rng.uniform(-2, 2)
            angles = np.linspace(start, start+rng.uniform(3.7, 6.9), 32)
            radii = np.linspace(1, .52, len(angles))
            dx = r*radii*np.cos(angles)
            dy = ry*radii*np.sin(angles)
            X = dx*np.cos(tilt)-dy*np.sin(tilt)
            Y = dx*np.sin(tilt)+dy*np.cos(tilt)
            val = light[min(h*S-1,max(0,int(yy*S))), int(cx*S)]
            for wrap in (-w, 0, w):
                pts = list(zip((cx+wrap+X)*S, (yy+Y)*S))
                pen.line(pts, fill=tuple((rgb(HAIR)*val*.58).astype(int)), width=9)
                for j in range(len(pts)-1):
                    ridge = .96 + .72*max(0,-Y[j]/ry)
                    pen.line(pts[j:j+2], fill=tuple((rgb(HAIR)*val*ridge).astype(int)), width=7)
    return tile.filter(ImageFilter.GaussianBlur(.7))


def limbs(name, w, h, colour, seed):
    x, y = coords(w, h)
    u, v = x/w, y/h
    if name == 'hand_L':
        value = .96-.31*(2*u-1)**2-.17*v-.13*np.exp(-(v/.14)**2)
        taper = np.clip((v-.53)/.47, 0, 1)
        for finger in (.285, .485, .685):
            centre = finger + (.48-finger)*.23*taper-.025*taper
            value -= .33*np.exp(-((u-centre)/.033)**2)*taper**.46
            value += .08*np.exp(-((u-centre-.09)/.072)**2-((v-.56)/.09)**2)
        return pixels(rgb(SKIN)*value[..., None]**np.array([1, 1.32, 1.7]))
    if name == 'foot_L':
        base = material(leather, w, h, colour, seed=seed, worn=.22)
        grain = np.random.default_rng(seed).normal(1,.045,x.shape)
        base *= (grain*(1+.2*np.exp(-((u-.26)/.31)**2-((v-.48)/.23)**2)))[...,None]
        base[y>h-2.3] *= .65
        sole = (y>h-1.65)&(y<h-.58)
        base[sole] = rgb('#b89c79')*(.83+.17*np.sin(np.pi*u[sole,None]))
        return pixels(base)
    base = material(folds, w, h, colour, seed=seed, n=5, direction=64, spread=32, strength=1.35)
    cord = 1+.095*np.cos(2*np.pi*(u*round(w/2.6)+.14*np.sin(v*4)))
    if name == 'shin_L':
        cord *= .82 + .18*np.clip(v/.19, 0, 1)
    if name == 'hips':
        cord *= .72+.23*np.sin(np.pi*v)
    return pixels(base * cord[..., None])


def beard(img):
    part = parts['head']
    left, top, w, h = part['rect']
    marks = part['face_marks']
    mx, my = marks['mouth']
    ny = marks['nose'][1]
    yy, xx = np.mgrid[top:top+h, left:left+w]
    dx = abs(xx-mx)
    edge = my+5-19*(dx/(w*.5))**1.12
    rng = np.random.default_rng(111)
    strands = rng.normal(0, .5, (h,w))
    jaw = np.clip((yy-edge+strands)/2.3, 0, 1)
    moustache = np.clip(1.6-abs(yy-(ny+4+.029*dx**2))/1.35, 0, 1)*np.clip((10-dx)/2,0,1)
    mask = np.maximum(jaw, moustache)
    mask *= np.clip((yy-ny)/2, 0, 1)
    shade = .88-.27*(dx/(w*.5))**2-.21*np.clip((yy-my-5)/9,0,1)+strands*.17
    base = np.array(img.crop((left,top,left+w,top+h)))
    img.paste(pixels(base*(1-mask[...,None])+rgb(HAIR)*(shade*mask)[...,None]), (left,top))


def paint():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)
    for seed, (name, part) in enumerate(parts.items(), 41):
        x,y,w,h = part['rect']
        if name in ('head','mouth','neck'):
            continue
        if name == 'torso':
            tile = Image.new('RGB',(w*S,h*S))
            half = w//2
            tile.paste(knit(half,h,'front',seed), (0,0))
            tile.paste(knit(w-half,h,'back',seed+16), (half*S,0))
        elif name == 'hair':
            tile = curls(w,h)
        elif name in ('collar','uparm_L','forearm_L'):
            tile = knit(w,h,name,seed)
        else:
            tile = limbs(name,w,h,part['color'],seed)
        canvas.paste(tile,(x*S,y*S))
    atlas = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for part in parts.values():
        if part['uv']=='tube':
            x,y,w,h = part['rect']
            seam = Image.blend(atlas.crop((x,y,x+1,y+h)), atlas.crop((x+w-1,y,x+w,y+h)), .5)
            atlas.paste(seam,(x,y))
            atlas.paste(seam,(x+w-1,y))
    # The kit paints straight hair on every named hair part. Keep the custom curly coat.
    x,y,w,h = parts['hair']['rect']
    mop = atlas.crop((x,y,x+w,y+h))
    atlas = paint_head(MODEL_DIR,atlas,skin=SKIN,iris='#5a4a2a',hair=HAIR,
                       contrast=1.05,brow_tilt=-.2,brow_weight=1.4,smile=1,grin=.4,blush=.5,lash=.8)
    atlas.paste(mop,(x,y))
    beard(atlas)
    sync_mouth_frames(MODEL_DIR,atlas).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    paint()



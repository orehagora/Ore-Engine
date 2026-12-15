"""Paint the p_crop donor atlas from its final UV layout."""
import json
from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = '#d09a74'
HAIR = '#5a4636'


def bitmap(array):
    return Image.fromarray(np.uint8(np.clip(np.rint(array), 0, 255)))


def coords(w, h):
    return np.meshgrid(np.linspace(0, 1, w*S), np.linspace(0, 1, h*S))


def crop_hair(island):
    x, y, w, h = island['rect']
    u, v = coords(w, h)
    front = np.sin(np.pi*u)**2
    # Follow the uneven silhouette of the UV shell, including the high front tips.
    vertices = np.array([p for poly in island['polys'] for p in poly])
    tip = []
    for column in np.linspace(x+.5, x+w-.5, w):
        near = vertices[np.abs(vertices[:, 0]-column) < 2.1, 1]
        tip.append(max(near)-y if len(near) else h)
    depth = np.minimum(v*h / np.interp(u*(w-1), np.arange(w), tip), 1)
    sheen = np.exp(-((depth-.32-.05*np.sin(6*np.pi*u))/.27)**2)
    value = .64 + .22*front + .43*sheen - .29*depth**2
    # Stagger overlapping short locks. Each has a groove, rounded ridge and
    # tapering filaments that converge towards its tip.
    rng = np.random.default_rng(238)
    for row in range(-1, 8):
        for start in np.arange(0, w, 3.8):
            center = (start+rng.uniform(-1.8, 1.8)) % (w-1)
            face = np.sin(np.pi*center/(w-1))**2
            length = rng.uniform(6, 11)*(0.78+.45*face)
            phase = (v*(h-1) - row*5.8-rng.uniform(-2, 2))/length
            t = np.clip(phase, 0, 1)
            envelope = np.sin(np.pi*t)**.75
            lean = rng.uniform(-3.8, 3.8)*(.6+.6*face)
            axis = center + lean*t + .7*np.sin(np.pi*t)*np.sign(lean)
            offset = (u*(w-1)-axis+(w-1)/2) % (w-1)-(w-1)/2
            width = (.85+1.05*face)*(1-.68*t)
            amplitude = rng.uniform(.22, .65)
            value += envelope * (1-.58*depth**3) * (
                amplitude*np.exp(-((offset+.35*width)/width)**2)
                - .42*np.exp(-((offset-1.1*width)/(.54+.18*face))**2))
    for root, start, length, sweep in [(27,2,6,-2.1),(36,1,4,1.4),
                                       (48,1,4,-1.7),(58,3,6,2.4)]:
        t = np.clip((v*(h-1)-start)/length, 0, 1)
        distance = u*(w-1) - (root+sweep*t**1.4)
        value += .64*np.sin(np.pi*t)*np.exp(-(distance/.72)**2)
    value -= .16*np.clip((depth-.82)/.18, 0, 1)
    # Reduce value alone, then tint. Every sample stays on the same RGB ramp.
    levels = bitmap(value*100).resize((w,h), Image.LANCZOS)
    samples = np.array(levels, dtype=float)
    seam = (samples[:, 0] + samples[:, -1]) / 2
    samples[:, 0] = samples[:, -1] = seam
    value = np.round(samples/3)*.03
    return bitmap(value[...,None]*np.array(ImageColor.getrgb(HAIR)))


def garment(part):
    name = part['part'].split('_')[0]
    _, _, w, h = part['rect']
    u, v = coords(w, h)
    panel = Image.new('RGB', (w*S,h*S))
    colour = part['color']
    if name == 'torso':
        split = w//2
        for x, width, seed in [(0,split,36),(split,w-split,27)]:
            on_canvas(folds,x,0,width,h,colour,panel,n=6,seed=seed,direction=65,strength=1.3)
        center = 2*((2*u)%1)-1
        collar = 2.1 + 3.6*np.exp(-(center/.43)**2)*(u<.5)
        shade = 1-.36*(v*h<collar)+.10*np.exp(-((v*h-collar-.5)/.6)**2)
        shade -= .14*(u>.5)*np.exp(-(center/.18)**2)*np.sin(np.pi*v)
    elif name == 'foot':
        on_canvas(leather,0,0,w,h,colour,panel,seed=21)
        shade = 1-.48*(v>.83)+.17*np.exp(-((v-.79)/.055)**2)
    elif name == 'hand':
        light = (.69+.31*np.sin(np.pi*u)**.8)*(.96-.12*v)
        light += .08*np.exp(-((v-.55)/.09)**2)
        for center in [.26,.49,.72]:
            axis = center+.07*(1-v)
            light -= .34*np.exp(-((u-axis)/.031)**2)*np.clip((v-.52)*5,0,1)
        return bitmap(ImageColor.getrgb(SKIN)*light[...,None]**np.array([1,1.25,1.45]))
    else:
        seed = dict(hips=9,thigh=15,shin=17,uparm=8,forearm=3)[name]
        on_canvas(folds,0,0,w,h,colour,panel,seed=seed,n=5 if name=='hips' else 3,
                  direction=65,spread=28,strength=1.3)
        shade = np.ones_like(u)
        if name == 'forearm':
            shade -= .31*(v*h>=27)
            shade += .13*np.exp(-((v*h-27.5)/.42)**2)
        if name == 'hips':
            shade -= .18*np.exp(-(v/.09)**2)
    return bitmap(np.asarray(panel)*shade[...,None])


def bare_scalp(img, rect):
    x,y,w,h = rect
    a = np.array(img.crop((x,y,x+w,y+h)),float)
    # Continue the adjacent temple skin through the helper's sideburns.
    for row in range(53):
        coverage = np.clip((53-row)/4,0,1)
        for side in (a,a[:,::-1]):
            for col in range(10):
                blend = coverage*np.clip((10-col)/2,0,1)
                side[row,col] += blend*(side[row,10]*(.86+.014*col)-side[row,col])
    for row in range(9):
        a[row] = a[9]*(.88+.12*row/9)
    img.paste(bitmap(a),(x,y))


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    parts = {p['part']:p for p in layout['islands'] if not p['shares']}
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    big = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name, part in parts.items():
        if name in ('head','neck','hair','mouth'):
            continue
        x,y,w,h = part['rect']
        big.paste(garment(part),(x*S,y*S))
    img = big.resize(base.size, Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for p in parts.values():
        if p['uv']=='tube':
            x,y,w,h = p['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img = paint_head(MODEL_DIR,img,skin=SKIN,hair=HAIR,iris='#4a3a2a',contrast=1.05,
                     brow_tilt=0,brow_weight=1.1,smile=.3,grin=0,lash=.8,hairline=0,fringe=0)
    bare_scalp(img,parts['head']['rect'])
    img.paste(crop_hair(parts['hair']),tuple(parts['hair']['rect'][:2]))
    img = sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()

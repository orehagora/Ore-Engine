"""Paint the bed-head donor atlas using its final UV layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
SKIN = "#d09a74"
HAIR = "#5a4636"
S = 4


def rgb(hex_code):
    return np.array(ImageColor.getrgb(hex_code))


def pixels(values):
    return Image.fromarray(np.rint(np.clip(values, 0, 255)).astype("uint8"))


def gaussian(t):
    return np.exp(-t * t)


def grid(w, h):
    return np.meshgrid(np.linspace(0, 1, w), np.linspace(0, 1, h))


def skin(value):
    return rgb(SKIN) * value[..., None] ** np.array([1, 1.32, 1.7])


def donor_hair(tile):
    # Bend the kit's lock shading around the crown, with finer strands turning
    # along each lock. Use only its luminance so the tint stays consistent.
    w, h = tile.size
    u, v = grid(w*S, h*S)
    angle = 2*np.pi*u
    sweep = (4*np.sin(angle + .6)*np.sin(v*3.5)
             + 2.5*np.cos(3*angle - 4*v)*np.sin(np.pi*v)
             + 1.8*np.sin(6*angle + 2*v)*v)
    track = u*(w-1) + sweep
    source = np.asarray(tile.resize((w*S, h*S), Image.BICUBIC))[:, :, 0]
    sample = np.mod(track/(w-1)*(w*S-1), w*S-1)
    base = source[np.arange(h*S)[:, None], sample.astype(int)] / 90
    value = .91 + 1.48*(base-.85)
    rng = np.random.default_rng(27)
    for i, root in enumerate(np.arange(.8, w-1, 2.35)):
        phase, width, bend, length = rng.uniform([0, .38, -.95, .18], [6.28, .85, .95, .44])
        path = root + .65*np.sin(phase+4*v) + bend*v*1.8
        distance = (track-path + (w-1)/2) % (w-1) - (w-1)/2
        shine = gaussian((v-rng.uniform(.17,.5))/length)
        strength = .80 if i in (4, 13, 20, 31, 36) else rng.uniform(.13,.36)
        value += strength*shine*gaussian(distance/width)
        value -= .19*gaussian((distance+width)/(.9*width))*(.35+.65*shine)
    # Stagger the lower shadows to suggest short locks over longer ones.
    overlap = .53 + .12*np.cos(3*angle+.3) + .09*np.sin(7*angle)
    value *= 1-.22*v**2-.17*gaussian((v-overlap)/.11)
    for root, drift, peak in ((15,-3.4,.40),(39,3.8,.27),(67,-4.2,.49),(88,3,.33)):
        path = root + drift*np.sin(np.pi*v) + 1.6*v
        value += .65*gaussian((track-path)/.62)*gaussian((v-peak)/.21)
    levels = pixels(100*np.clip(value,.23,2)).resize((w,h), Image.LANCZOS)
    levels = np.asarray(levels).copy()
    levels[:, -1] = levels[:, 0]
    return pixels(levels[..., None]/100 * rgb(HAIR))


def clear_scalp(tile):
    w,h = tile.size
    u,v = grid(w,h)
    edge = np.minimum(u,1-u)
    temple = np.clip((.16-edge)/.045,0,1)*np.clip((.72-v)/.07,0,1)
    crown = np.clip((.34-v)/.13,0,1)
    mask = np.maximum(temple,crown)[...,None]
    form = (1-.42*abs(2*u-1)**2)*(1-.12*gaussian(v/.22))
    return pixels(skin(form)*mask + np.asarray(tile)*(1-mask))


def garment(name, w,h, colour, seed):
    panel = Image.new("RGB",(w*S,h*S))
    u,v = grid(*panel.size)
    x,y = u*w,v*h
    if name == "foot_L":
        on_canvas(leather,0,0,w,h,colour,panel,seed=seed)
        light = 1-.47*(y>8.3)+.26*gaussian((y-7.8)/.5)
    else:
        on_canvas(folds,0,0,w,h,colour,panel,seed=seed,
                  n=5 if name in ("front","back","hips") else 3,
                  direction=56,spread=30,strength=1.25,round_=.44,drop=.23)
        light = np.ones_like(x)
        if name in ("front","back"):
            collar = (4.9 if name=="front" else 4.3) - ((x-w/2)/6.2)**2
            light *= 1-.33*(y<collar)+.12*gaussian((y-collar-.55)/.55)
            if name=="back":
                light *= 1-.13*gaussian((u-.5)/.1)*gaussian((v-.52)/.35)
        elif name=="forearm_L":
            light *= 1-.33*(y>25.7)+.18*gaussian((y-26.7)/.46)
        elif name=="hips":
            light *= 1-.24*gaussian(v/.12)
    return pixels(np.asarray(panel)*light[...,None])


def hand(w,h):
    u,v = grid(w*S,h*S)
    x = u*w
    value = .98-.34*abs((u-.54)*1.8)**2-.12*v**3
    for i in range(3):
        centre = 6.1+4.2*i + (v-.55)*(-1.8-i*.8)
        value -= .43*gaussian((x-centre)/.6)*np.clip((v-.48-i*.025)/.17,0,1)
        value += .07*gaussian((x-centre-1.8)/1.3)*gaussian((v-.55)/.09)
    return pixels(skin(value))


def main():
    data = json.loads((MODEL_DIR/"islands.json").read_text())
    islands = {e["part"]:e for e in data["islands"] if not e["shares"]}
    atlas = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    large = atlas.resize((atlas.width*S,atlas.height*S),Image.NEAREST)
    painted = []
    for seed,(name,e) in enumerate(islands.items(),3):
        x,y,w,h = e["rect"]
        if name in ("head","mouth","neck","hair"):
            continue
        if name=="hand_L":
            panel = hand(w,h)
        elif name=="torso":
            panel = Image.new("RGB",(w*S,h*S))
            half = w//2+1
            for side,offset,width in (("front",0,half),("back",half,w-half)):
                panel.paste(garment(side,width,h,e["color"],seed+offset),(offset*S,0))
        else:
            panel = garment(name,w,h,e["color"],seed)
        large.paste(panel,(x*S,y*S))
        painted.append((panel,e))
    reduced = large.resize(atlas.size,Image.LANCZOS)
    # Sample each packed island in isolation at borders to avoid colour bleed.
    for panel,e in painted:
        x,y,w,h = e["rect"]
        small = reduced.crop((x,y,x+w,y+h))
        isolated = panel.resize((w,h),Image.LANCZOS)
        for box in ((0,0,w,3),(0,h-3,w,h),(0,0,3,h),(w-3,0,w,h)):
            small.paste(isolated.crop(box),box)
        if e["uv"]=="tube":
            small.paste(small.crop((0,0,1,h)),(w-1,0))
        atlas.paste(small,(x,y))
    atlas = atlas.quantize(colors=256,dither=Image.NONE).convert("RGB")
    atlas = paint_head(MODEL_DIR,atlas,skin=SKIN,iris="#4a3a2a",hair=HAIR,
                       contrast=1.05,brow_tilt=0,brow_weight=1.1,smile=.3,
                       grin=0,lash=.8,blush=.18,hairline=0,fringe=0)
    for name,painter in (("hair",donor_hair),("head",clear_scalp)):
        x,y,w,h = islands[name]["rect"]
        atlas.paste(painter(atlas.crop((x,y,x+w,y+h))),(x,y))
    sync_mouth_frames(MODEL_DIR,atlas).save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()

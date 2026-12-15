"""Paint the p_braid donor's final UV layout."""
import json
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
SKIN = "#d09a74"
HAIR = "#5a4636"
pi = np.pi


def rgb_image(array):
    return Image.fromarray(np.clip(array, 0, 255).round().astype(np.uint8))


def grid(w, h, scale=S):
    y, x = np.mgrid[:h * scale, :w * scale]
    return (x + .5) / (w * scale), (y + .5) / (h * scale)


def bell(t):
    return np.exp(-t ** 2)


def skin_value(light):
    return np.array(ImageColor.getrgb(SKIN)) * light[..., None] ** [1, 1.32, 1.7]


def donor_hair(island):
    x, y, w, h = island["rect"]
    u, v = grid(w, h)
    distance = abs(2 * u - 1)
    # Fan out from the central part, straightening towards the ears.
    flow = distance - .48 * (1 - np.exp(-3.6 * v)) * np.sin(pi * distance) ** .65
    t = flow * 2 * pi
    fibre = .105 * np.cos(9*t + .9*np.sin(3*t)) + .10*np.sin(19*t + np.sin(5*t))
    sheen = bell((v - .24 - .18*distance) / .17)
    crown = .76 - .28*v + .65*sheen + fibre*(.9 + sheen)
    crown -= .34 * bell(distance / .032)
    crown += .42 * bell((np.sin(6*t + .4) - .98) / .14) * sheen

    # Four broad overlaps with an offset across the middle crossing.
    side = np.sin(2*pi*u)
    slope = 2 * abs(2 * ((2*u + .5) % 1) - 1) - 1
    phase = 4*v - .48*slope + .15*np.tanh(8*side)
    p = phase % 1
    plait = .58 + .69*bell((p - .42)/.27) - .27*bell((p - .84)/.13)
    plait += .14*np.cos(6*pi*phase + .35*np.sin(t)) * bell((p - .4)/.35)
    plait *= .76 + .24*np.sin(pi*u)**2

    shell = Image.new("L", (w*S, h*S))
    d = ImageDraw.Draw(shell)
    for poly in island["polys"]:
        d.polygon([((a-x)*S, (b-y)*S) for a,b in poly], fill=255)
    coverage = np.array(shell.filter(ImageFilter.GaussianBlur(S*1.3))) / 255
    braid_mix = 1 - .72*coverage
    value = crown*(1-braid_mix) + plait*braid_mix
    # The narrow constant-radius ring before the tapered loose ends.
    tie = np.clip((v*h-30.1)*4, 0, 1)*np.clip((32.1-v*h)*4, 0, 1)
    value = np.where(v*h > 31.8, .70 + fibre - .28*(v*h-31.8)/3.2, value)
    value = value*(1-tie) + (.28+.12*np.sin(pi*u)**2)*tie
    # Resample only the value channel so every shade has the same tint.
    gray = Image.fromarray(np.float32(value)).resize((w,h), Image.LANCZOS)
    level = np.round(np.array(gray)*48)/48
    level[:, -1] = level[:, 0]
    return rgb_image(level[...,None]*ImageColor.getrgb(HAIR))


def garment(part, w, h, colour, seed):
    u, v = grid(w,h)
    size = (w*S,h*S)
    fabric = Image.new("RGB", size)
    if part == "torso":
        for i, (start, end) in enumerate(((0,w//2),(w//2,w))):
            on_canvas(folds,start,0,end-start,h,colour,fabric,seed=seed+i,n=5,
                      direction=67,spread=32,strength=.85,drop=.26)
        across = abs((u*2)%1-.5)*2
        neckline = np.where(u < .5, .086, .066) - .13*across**2
        gain = 1 - .35*(v < neckline) + .12*bell((v-neckline)/.009)
        gain -= .14*(u>.5)*bell(across/.14)*bell((v-.45)/.34)
    elif part == "foot":
        on_canvas(leather,0,0,w,h,colour,fabric,seed=seed)
        gain = 1 - .49*(v>.82) + .20*bell((v-.79)/.055)
    else:
        on_canvas(folds,0,0,w,h,colour,fabric,seed=seed,n=4 if part=="hips" else 3,
                  direction=60,spread=27,strength=1.2)
        gain = np.ones_like(v)
        if part == "forearm":
            gain += -.38*(v*h>27) + .12*bell((v*h-28.3)/.45)
        if part == "hips":
            gain *= 1 - .21*np.exp(-v/.11)
    if part == "torso":
        fabric = fabric.filter(ImageFilter.GaussianBlur(S*.8))
    return rgb_image(np.array(fabric)*gain[...,None])


def hand(w,h):
    u,v = grid(w,h)
    light = .97-.29*(2*u-1)**2-.12*v + .075*bell((v-.55)/.12)
    drift = .12*(v-.52)
    for line in (.31,.52,.74):
        light -= .35*bell((u+drift-line)/.031)*np.clip((v-.50)*5,0,1)
        light += .06*bell((u+drift-line-.095)/.055)*bell((v-.89)/.065)
    return rgb_image(skin_value(light))


def bare_scalp(img, rect):
    x,y,w,h = rect
    box = (x,y,x+w,y+h)
    u,v = grid(w,h,1)
    side = abs(2*u-1)
    # Cover the top band and sideburn polygons, feathering into cheek skin.
    side_mask = np.clip((side-.65)/.09,0,1)*np.clip((.78-v)/.075,0,1)
    mask = np.maximum(np.clip((.30-v)/.10,0,1),side_mask)
    value = 1-.42*side**2-.10*bell(v/.16)-.18*side**2*np.clip((v-.5)*2,0,1)
    img.paste(rgb_image(skin_value(value)),box,Image.fromarray(np.uint8(255*mask)))


def paint():
    layout = json.loads((MODEL_DIR/"islands.json").read_text())
    islands = {e["part"]:e for e in layout["islands"] if not e["shares"]}
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    big = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for seed,(name,e) in enumerate(islands.items(),11):
        x,y,w,h = e["rect"]
        if name in ("head","mouth","neck","hair"):
            continue
        part = name.split("_")[0]
        patch = hand(w,h) if part=="hand" else garment(part,w,h,e["color"],seed)
        big.paste(patch,(x*S,y*S))
    # Isolate the filter at packed borders, preserving the base in spare pixels.
    small = base.copy()
    for e in islands.values():
        x,y,w,h = e["rect"]
        tile = big.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
        if e["uv"]=="tube":
            tile.paste(tile.crop((0,0,1,h)),(w-1,0))
        small.paste(tile,(x,y))
    img = small.quantize(colors=256,dither=Image.NONE).convert("RGB")
    img = paint_head(MODEL_DIR,img,skin=SKIN,hair=HAIR,iris="#4a3a2a",contrast=1.05,
                     brow_tilt=0,brow_weight=1.1,smile=.3,grin=0,lash=.8,blush=.16,
                     hairline=0,fringe=0)
    bare_scalp(img,islands["head"]["rect"])
    hair = islands["hair"]
    img.paste(donor_hair(hair),tuple(hair["rect"][:2]))
    img = sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    paint()



"""Paint the final p_buzz atlas from its immutable UV layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor, ImageDraw
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#d09a74"
HAIR = "#5a4636"
TOP = "#4a4a50"
PANTS = "#3a3a42"


def raster(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255).round()))


def grid(w, h):
    return np.meshgrid((np.arange(w*S)+.5)/S, (np.arange(h*S)+.5)/S)


def buzz(entry):
    x, y, w, h = entry["rect"]
    columns = np.arange(w) + .5
    rows = np.arange(h)[:, None]
    rng = np.random.default_rng(1729)
    grain = Image.new("L", (w, h))
    draw = ImageDraw.Draw(grain)
    for _ in range(w*h//3):
        px, py = int(rng.integers(w)), int(rng.integers(h))
        value = int(rng.integers(5, 15))
        if rng.random() < .25:
            slant = int(np.sign(np.sin(2*np.pi*px/w)))
            draw.line((px, py, px+slant, py+1), fill=value)
        else:
            draw.point((px, py), fill=value)

    crown = 9*np.exp(-((rows-1)/3.2)**2)
    base = np.array(ImageColor.getrgb(entry["color"]))
    hair = base + (np.asarray(grain) + crown)[:, :, None]

    # Trace the lower UV contour at texel centres, including the back seam.
    sample_x = x + columns
    edge = np.zeros(w)
    for poly in entry["polys"]:
        for a, b in zip(poly, poly[1:] + poly[:1]):
            if a[0] == b[0]:
                continue
            inside = (sample_x >= min(a[0], b[0])) & (sample_x <= max(a[0], b[0]))
            height = a[1]-y + (sample_x[inside]-a[0])*(b[1]-a[1])/(b[0]-a[0])
            edge[inside] = np.maximum(edge[inside], height)

    distance = np.floor(edge-.5) - rows
    sides = np.clip((abs(columns-w/2)/w-.16)/.06, 0, 1)
    fade = sides*np.where(distance == 0, .85, np.where(distance == 1, .4, 0))
    edge_color = np.array(ImageColor.getrgb("#51392d"))
    hair += (edge_color-hair)*fade[:, :, None]
    hair[:, -1] = hair[:, 0]
    return raster(hair)


def garment(part, w, h):
    tile = Image.new("RGB",(w*S,h*S))
    xx, yy = grid(w,h)
    if part == "torso":
        for index, (left,right) in enumerate(((0,w//2),(w//2,w))):
            on_canvas(folds,left,0,right-left,h,TOP,tile,seed=12+index,n=6,
                      direction=67,spread=30,strength=1.05)
        u = (xx % (w/2))/(w/2)-.5
        back = xx >= w/2
        collar = np.where(back,3.8,5.5) - (u/.22)**2*3.7
        light = 1-.39*np.exp(-((yy-collar+1)/1.15)**2)
        light += .12*np.exp(-((yy-collar-.35)/.6)**2)
        light -= back*.15*np.exp(-(u/.075)**2-((yy-30)/24)**2)
    elif part == "foot":
        on_canvas(leather,0,0,w,h,"#644633",tile,seed=6)
        light = 1-.52*np.clip((yy-h+2)/1.1,0,1)
        light += .18*np.exp(-((yy-h+2.4)/.42)**2)
    else:
        sleeve = part in ("uparm","forearm")
        seed = {"hips":7,"thigh":3,"shin":9,"uparm":16,"forearm":22}[part]
        on_canvas(folds,0,0,w,h,TOP if sleeve else PANTS,tile,
                  n=5 if part=="hips" else 3,seed=seed,direction=64,strength=1.35)
        light = np.ones_like(xx)
        if part == "forearm":
            light[yy >= h-1.6] *= .64
        if part == "hips":
            light *= 1-.24*np.exp(-yy/3)-.12*np.exp(-((xx-w/2)/3)**2)*yy/h
    return raster(np.asarray(tile)*light[:,:,None])


def hand(w,h):
    xx, yy = grid(w,h)
    light = .99-.28*((xx-w*.52)/(w*.55))**2-.11*yy/h
    for i, end in enumerate((.88,.98,.93)):
        axis = w*(.32+i*.158)+.32*np.sin(yy/5)
        line = np.clip((yy/h-.52-i*.018)*12,0,1)*np.clip((end-yy/h)*25,0,1)
        light -= .41*np.exp(-((xx-axis)/.55)**2)*line
        light += .08*np.exp(-((xx-axis-1.25)/.9)**2-((yy/h-.56)/.10)**2)
    return raster(np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.32,1.7])


def bare_scalp(img,entry):
    x,y,w,h = entry["rect"]
    yy,xx = np.mgrid[:h,:w]+.5
    side = abs(2*xx/w-1)
    light = (1-.525*side**2)*(1-.10*np.exp(-(yy/11)**2))
    skin = np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.32,1.7]
    # Remove the helper's one-pixel top band and both painted sideburns.
    mask = np.maximum(np.clip((9-yy)/4,0,1),
                      np.clip((side-.72)/.06,0,1)*np.clip((55-yy)/5,0,1))
    old = np.asarray(img.crop((x,y,x+w,y+h)))
    img.paste(raster(old+(skin-old)*mask[:,:,None]),(x,y))


def main():
    layout = json.loads((MODEL_DIR/"islands.json").read_text())
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    islands = {e["part"]:e for e in layout["islands"] if not e["shares"]}
    for name, entry in islands.items():
        part = name.split("_")[0]
        x,y,w,h = entry["rect"]
        if part in ("head","hair","mouth","neck"):
            continue
        tile = hand(w,h) if part=="hand" else garment(part,w,h)
        canvas.paste(tile,(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert("RGB")
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris="#4a3a2a",hair=HAIR,
                     contrast=1.05,brow_tilt=0,brow_weight=1.1,smile=.3,
                     grin=0,lash=.8,hairline=0,fringe=0)
    bare_scalp(img,islands["head"])
    img.paste(buzz(islands["hair"]),tuple(islands["hair"]["rect"][:2]))
    for entry in islands.values():
        if entry["uv"] == "tube":
            x,y,w,h = entry["rect"]
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()



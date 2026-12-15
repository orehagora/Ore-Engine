"""Paint the headphone donor atlas from the base and the kit's UV metadata."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

MODEL_DIR = Path(__file__).resolve().parent
sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

S = 4
SKIN = "#c8916c"
KIT_PARTS = {"head", "neck", "hair", "ears", "mouth"}


def bell(distance, width):
    return np.exp(-(distance / width) ** 2)


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def pixels(values):
    return Image.fromarray(np.clip(values, 0, 255).round().astype("uint8"))


def coat(fn, w, h, colour, **params):
    tile = Image.new("RGB", (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **params)
    return np.asarray(tile, dtype=float)


def cloth(part, w, h, colour, u, v):
    if part == "torso":
        panels = [coat(folds, w//2, h, colour, seed=seed, n=6, direction=angle,
                       spread=32, strength=1.17, round_=.46, drop=.24)
                  for seed, angle in [(11, 77), (17, 105)]]
        base = np.concatenate(panels, axis=1)
        across = (2*u % 1 - .5)*2
        collar = (.12 - .28*across**2) * np.where(u < .5, 1, .46)
        shade = 1 - .32*bell(v-collar, .029) + .11*bell(v-collar-.03, .013)
        shade -= .11*(u>.5)*bell(across,.14)*bell(v-.37,.38)
        shade -= .16*bell(v-.96,.015)
    else:
        seed, angle, count = {"hips": (9, 15, 2), "uparm_L": (23, 64, 3),
                              "forearm_L": (37, 58, 3), "thigh_L": (13, 75, 5),
                              "shin_L": (29, 108, 5)}[part]
        base = coat(folds, w,h,colour, seed=seed, direction=angle, n=count)
        shade = np.ones_like(u)
        if part == "forearm_L":
            shade -= .32 * (v > .92)
        if part in ("shin_L", "thigh_L"):
            shade -= .17*bell(u-.24,.014)
            shade += .09*bell(u-.26,.013)
        if part == "hips":
            shade -= .25*bell(v-.16,.12)
    return pixels(base*shade[...,None])


def headset(part, w, h, colour, u, v):
    # U wraps around the tube. V runs cup-to-cup on the band,
    # head-to-outside on each cup, and mount-to-tip on the boom.
    around = np.sin(np.pi*u)**2
    if part == "mic":
        value = .72 + .30*around + .42*bell(v-.9,.18)
    else:
        grain = coat(leather,w,h,colour,seed=8,worn=.12)[:,:,0]/42
        if part == "hat":
            cushion = bell(u-.5,.22)
            value = .68 + .27*around + .35*grain*cushion
            value += .68*bell(u-.21,.060) - .14*bell(u-.31,.044)
            value *= .78 + .22*np.sin(np.pi*v)
        else:
            cushion = bell(v-.22,.17)
            value = .69 + .34*around + (.55 + .30*grain)*cushion
            value -= .22*bell(v-.44,.035)
            value += (.18+.48*around)*bell(v-.78,.055)
            value += .16*bell(v-.97,.07)
    return pixels(rgb(colour)*value[...,None])


def paint_tile(part,w,h,colour):
    v,u = np.mgrid[0:h*S,0:w*S]
    u = (u+.5)/(w*S)
    v = (v+.5)/(h*S)
    if part in ("hat","hat_cups","mic"):
        return headset(part,w,h,colour,u,v)
    if part == "hand_L":
        shade = .71+.30*bell(u-.55,.42)-.18*bell(v,.12)
        for i,center in enumerate((.24,.46,.66,.85)):
            finger = center + (.5-center)*.38*v**2
            shade += .08*bell(u-finger,.07)*bell(v-.53-i*.012,.074)
            if i < 3:
                shade -= .26*bell(u-finger-.085,.032)*np.clip((v-.59)*5,0,1)
        return pixels(rgb(SKIN)*shade[...,None]**np.array([1,1.25,1.45]))
    if part == "foot_L":
        base = coat(leather,w,h,colour,seed=34,worn=.35)
        shade = 1-.44*(v>.83)+.23*bell(v-.78,.04)
        shade -= .23*bell(u-(.63-.13*v),.027)
        for offset in (0,.1,.2):
            shade += .32*bell(u+.15*v-.34-offset,.025)*bell(v-.31,.14)
        return pixels(base*shade[...,None])
    return cloth(part,w,h,colour,u,v)


def main():
    layout = json.loads((MODEL_DIR/"islands.json").read_text())
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    canvas = base.resize(tuple(k*S for k in base.size),Image.Resampling.NEAREST)
    islands = [e for e in layout["islands"] if not e["shares"]]
    for e in islands:
        part = e["part"]
        if part in KIT_PARTS:
            continue
        x,y,w,h = e["rect"]
        canvas.paste(paint_tile(part,w,h,e["color"]), (x*S,y*S))
    # Clamp the Lanczos footprint at UV boundaries: these islands have no gutters.
    img = base.copy()
    for e in islands:
        x,y,w,h = e["rect"]
        box = tuple(k*S for k in (x,y,x+w,y+h))
        tile = canvas.crop(box).resize((w,h),Image.Resampling.LANCZOS)
        if e["uv"] == "tube":
            tile.paste(tile.crop((0,0,1,h)),(w-1,0))
        img.paste(tile,(x,y))
    # Reserve 48 of the 256 material tones for the two headset hues. A shared
    # median-cut palette otherwise borrows red shirt colours for the cushion.
    hardware = img.copy()
    img = img.quantize(colors=208,dither=Image.Dither.NONE).convert("RGB")
    for e in islands:
        if e["part"] not in ("hat", "hat_cups", "mic"):
            continue
        x,y,w,h = e["rect"]
        colour = rgb(e["color"])
        values = np.asarray(hardware.crop((x,y,x+w,y+h)))[:,:,0]
        levels = 16 if e["part"] == "mic" else 32
        ramp = np.linspace(.42,1.78,levels)
        nearest = np.abs(values[...,None]/colour[0] - ramp).argmin(axis=2)
        img.paste(pixels(colour*ramp[nearest,None]),(x,y))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris="#5a422c",hair="#3a2a1e",
                     brow_tilt=0,smile=.45,lash=.9,contrast=1,hairline=.15,fringe=4)
    img.save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()



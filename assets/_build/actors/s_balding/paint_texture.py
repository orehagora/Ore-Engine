"""Paint the finished s_balding UV atlas in place."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, strands, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#d09a74"
HAIR = "#5a3a22"
layout = json.loads((MODEL_DIR / "islands.json").read_text())
parts = {p["part"]: p for p in layout["islands"] if not p["shares"]}


def rgb(color):
    return np.array(ImageColor.getrgb(color), dtype=float)


def bitmap(colors):
    return Image.fromarray(np.uint8(np.clip(colors, 0, 255)))


def bell(value, centre, radius):
    return np.exp(-((value - centre) / radius) ** 2)


def mix(base, coat, mask):
    return base + (coat - base) * np.clip(mask, 0, 1)[..., None]


def paint_material(name, w, h):
    color = parts[name]["color"]
    tile = Image.new("RGB", (w*S, h*S))
    y, x = np.indices((h*S, w*S), dtype=float) / S
    u, v = (x + .125)/w, (y + .125)/h
    if name == "hand_L":
        light = .68 + .32*bell(u, .54, .42) - .18*v**2
        for centre in (.32, .51, .69):
            ridge = centre - .048*v
            light -= .32*bell(u, ridge, .034)*np.clip((v-.55)*6, 0, 1)
            light += .10*bell(u, ridge+.075, .055)*bell(v, .61, .10)
            light += .08*bell(u, ridge+.075, .045)*bell(v, .91, .05)
        light -= .18*bell(u, .26-.14*v, .06)*bell(v, .39, .15)
        return bitmap(rgb(SKIN)*light[..., None]**[1, 1.32, 1.7])
    if name == "torso":
        split = w//2
        for offset, width, seed in ((0, split, 13), (split, w-split, 29)):
            on_canvas(folds, offset, 0, width, h, color, tile, seed=seed,
                      n=5, direction=74, spread=32, strength=1.3, drop=.27)
        front = x < split
        centre = np.where(front, split/2, split+(w-split)/2)
        side = (x-centre)/(split/2)
        light = np.where(front, 1 + .28*bell(side, -.10, .77)*bell(v, .58, .24)
                         - .32*bell(v, .95, .15), .91-.16*bell(side, 0, .18)*bell(v, .38, .33))
        light -= .17*bell(abs(side), .9, .19)*bell(v, .23, .15)
        cloth = np.asarray(tile)*light[..., None]
        collar = np.where(front, 5.1, 3.9) - 7.5*side**2
        rib = .61 + .10*np.cos(x*np.pi) + .12*bell(y, collar-.85, .5)
        return bitmap(mix(cloth, rgb(color)*rib[..., None], collar-y+.5))
    if name == "foot_L":
        on_canvas(leather, 0, 0, w, h, color, tile, seed=10)
        hide = np.asarray(tile)*(1+.23*bell(v,.48,.25))[...,None]
        welt = .80+.17*bell(u,.42,.44)
        hide = mix(hide, rgb("#a08d74")*welt[...,None], bell(y,h-2.3,.60))
        return bitmap(mix(hide, rgb("#292725"), (y-(h-1.6))*2))
    # Garment folds follow the hanging fabric or the bend of a loose sleeve.
    seed, angle, count = {"hips": (19,36,5), "thigh_L": (27,67,5),
                          "shin_L": (23,61,4), "uparm_L": (7,61,3),
                          "forearm_L": (37,37,3)}[name]
    on_canvas(folds, 0, 0, w, h, color, tile, seed=seed, direction=angle,
              spread=25, n=count, strength=1.3)
    cloth = np.asarray(tile, dtype=float)
    if name == "hips":
        cloth *= (1-.28*bell(v,0,.26)-.16*bell(u,.5,.12)*v)[...,None]
    if name == "forearm_L":
        rib = .57+.15*bell(u,.5,.38)+.065*np.cos(x*np.pi)
        cloth = mix(cloth, rgb(color)*rib[...,None], (y-26.25)*2)
    return bitmap(cloth)


def finish_head(img):
    hx, hy, w, h = parts["head"]["rect"]
    marks = parts["head"]["face_marks"]
    mx, my = marks["mouth"]
    _, ny = marks["nose"]
    y, x = np.indices((h, w), dtype=float)
    dx = x - (mx-hx)
    face = np.array(img.crop((hx,hy,hx+w,hy+h)), dtype=float)
    # Remove the kit's residual top row and the upper ends of its sideburns.
    side = abs((x+.5)/w*2-1)
    light = 1-.525*side**2 + .07*bell(dx,0,11)*bell(y,25,5.5)
    scalp = rgb(SKIN)*light[...,None]**[1,1.32,1.7]
    scalp += np.array([28,30,29])*bell(dx,-3.5,11)[...,None]*bell(y,8,6)[...,None]
    face = mix(face, scalp, (24 + 5*side**3 - y)/5)
    # A soft cheek edge descends into the moustache beside the smile.
    nose_y, mouth_y = ny-hy, my-hy
    cheek = nose_y + 13 - .032*dx**2
    moustache = nose_y + 3.7 + .034*(abs(dx)-2.8)**2
    edge = np.maximum(nose_y+1.5, np.minimum(cheek, moustache))
    rng = np.random.default_rng(35)
    grain = rng.normal(0,.34,(h,w))
    beard = np.clip((y-edge+grain)/2.1+.45,0,1)
    # Keep the closed lips and both raised corners fully visible.
    lip_y = mouth_y-.85*(dx/7)**2
    aperture = (dx/7.9)**2 + ((y-lip_y)/2.6)**2
    beard *= np.clip((aperture-.87)*2.8,0,1)
    light = (.82+.31*bell(dx,-2,12)*bell(y,mouth_y+5,4.4)
             -.24*side**1.4-.18*np.clip((y-mouth_y-6)/8,0,1))
    # Short irregular tufts follow the jaw inward; keep the chin one solid mass.
    grain = .07*grain + .07*np.roll(grain,1,axis=0)
    grain += .055*bell(abs(dx),12,5)*bell(y,mouth_y,6)
    face = mix(face, rgb(HAIR)*(light+grain)[...,None], beard)
    img.paste(bitmap(face), (hx,hy))


def main():
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name, part in parts.items():
        if name in ("head","hair","neck","mouth"):
            continue
        x,y,w,h = part["rect"]
        canvas.paste(paint_material(name,w,h),(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS)
    # Clamp filtering at island boundaries to prevent colour leaking across UVs.
    for part in parts.values():
        x,y,w,h = part["rect"]
        tile = canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S))
        img.paste(tile.resize((w,h),Image.LANCZOS),(x,y))
    img = img.quantize(colors=256,dither=Image.NONE).convert("RGB")
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris="#4a3a2a",hair=HAIR,
                     contrast=1.05,brow_tilt=0,brow_weight=1.4,smile=.5,
                     grin=.2,lash=.8,hairline=0,fringe=0)
    finish_head(img)
    x,y,w,h = parts["hair"]["rect"]
    # The custom horseshoe uses a tube shared by the back and both temple locks.
    hair = np.asarray(strands(w,h,HAIR),dtype=float)
    hair[-1] *= .77
    img.paste(bitmap(hair),(x,y))
    for part in parts.values():
        if part["uv"] == "tube":
            x,y,w,h = part["rect"]
            img.paste(img.crop((x+1,y,x+2,y+h)), (x,y))
            img.paste(img.crop((x,y,x+1,y+h)), (x+w-1,y))
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()

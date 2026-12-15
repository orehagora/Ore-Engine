"""Repaint the p_blindfold atlas from its UV layout with Python, Pillow and NumPy."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#c8916c"
CLOTH = "#9a9890"


def soft(distance, radius):
    return np.exp(-(distance / radius) ** 2)


def coordinates(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5) / S, (y + .5) / S


def material(fn, w, h, colour, **options):
    tile = Image.new("RGB", (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **options)
    return np.asarray(tile, dtype=float)


def garment(part, w, h, colour):
    x, y = coordinates(w, h)
    u, v = x/w, y/h
    if part == "torso":
        panels = []
        for back in (False, True):
            panels.append(material(folds, w//2, h, colour, seed=42 if back else 14,
                                   n=5, direction=73, spread=31, strength=.95, round_=.37))
        paint = np.concatenate(panels, axis=1)
        side = u >= .5
        middle = (u % .5 - .25) * 4
        collar = np.where(side, 2, 5) * np.exp(-(middle/.42)**4)
        shade = 1 - .32*soft(y-collar, 1.1) + .09*soft(y-collar-1.6, .8)
        shade -= np.where(side, .16*soft(middle,.19)*soft(v-.35,.32),
                          .09*soft(v-.32+.07*middle**2,.09))
        shade -= .16*soft(y-h+2, .9)
    elif part == "foot_L":
        paint = material(leather, w, h, colour, seed=6)
        shade = 1 - .42*(v>.82) + .18*soft(v-.79,.06)
        shade -= .25*soft(x-(w*.54+y*.27),.75)
        shade += .18*soft(x-w*.2,5)*soft(v-.46,.15)
    elif part == "hand_L":
        knuckles = .52 + .065*np.cos(u*6)
        shade = 1-.28*(2*u-1)**2-.13*v+.09*soft(v-knuckles,.075)
        for i in (1,2,3):
            shade -= .26*soft(x-(i*w/4+.7*np.sin(v*4)),.58)*np.clip((v-knuckles)*5,0,1)
        return ImageColor.getrgb(SKIN)*shade[:,:,None]**np.array([1,1.25,1.45])
    else:
        seed, count, angle = {"hips":(7,3,12),"thigh_L":(11,5,74),"shin_L":(12,4,113),
                              "uparm_L":(16,3,67),"forearm_L":(29,3,116)}[part]
        paint = material(folds,w,h,colour,n=count,seed=seed,direction=angle,strength=1.1)
        shade = np.ones_like(v)
        if part in ("forearm_L","shin_L","hips"):
            hem = h-3 if part != "hips" else 2
            shade += .10*soft(y-hem+1,.7)-.24*soft(y-hem,.8)
        if part == "thigh_L":
            shade -= .14*soft(np.abs(u-.5)-.25,.018)
    return paint * shade[:,:,None]


def blindfold(part, w, h):
    x,y = coordinates(w,h)
    u,v = x/w,y/h
    if part == "acc_blindfold":
        base = material(folds,w,h,CLOTH,n=6,seed=14,direction=88,spread=16,
                        strength=.82,round_=.13,drop=.08)
        light = base[:,:,0]/154
        back = np.abs(2*u-1)**2
        light -= .09*back*soft(v-.70,.20)
        light += .085*soft(v-.48,.22)-.075*v
        hem = (y<1)|(y>h-1)
        light -= hem*(.16+.035*np.cos(2*np.pi*x/3.1))
    elif part.endswith("knot"):
        # Fan a folded strip around the pinched centre of the knot.
        strip = material(folds,24,12,CLOTH,n=6,seed=6,spread=8,strength=1.1,
                         round_=0,drop=0)
        angle = np.arctan2(v-.48,u-.52)/(2*np.pi) % 1
        radius = np.hypot(u-.52,v-.48)
        light = strip[np.minimum((radius*47).astype(int),47),(angle*96).astype(int),0]/154
        light = .85 + 1.7*(light-light.mean())-.13*soft(radius,.24)-.055*v
    else:
        base = material(folds,w,h,CLOTH,n=2,seed=17 if part.endswith("L") else 11,
                        direction=89,spread=11,strength=1.18,round_=.06,drop=.06)
        light = base[:,:,0]/154-.20*soft(v,.30)
        light -= .20*((x<1)|(abs(x-4.5)<.5)|(x>w-1))
        light -= .19*(y>h-1)
    return light[:,:,None]*ImageColor.getrgb(CLOTH)


def paint():
    layout = json.loads((MODEL_DIR/"islands.json").read_text())
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    tiles = []
    for island in layout["islands"]:
        part = island["part"]
        if island["shares"] or part in ("hair","head","neck","ears","mouth"):
            continue
        x,y,w,h = island["rect"]
        pixels = (blindfold(part,w,h) if part.startswith("acc_")
                  else garment(part,w,h,island["color"]))
        tile = Image.fromarray(np.clip(pixels,0,255).astype("uint8"))
        canvas.paste(tile,(x*S,y*S))
        tiles.append((island,tile))
    img = canvas.resize(base.size,Image.LANCZOS)
    # Clamp the downsampling kernel at island boundaries to avoid atlas bleed.
    for island,tile in tiles:
        x,y,w,h = island["rect"]
        small = tile.resize((w,h),Image.LANCZOS)
        if island["uv"] == "tube":
            seam = Image.blend(small.crop((0,0,1,h)),small.crop((w-1,0,w,h)),.5)
            small.paste(seam,(0,0))
            small.paste(seam,(w-1,0))
        img.paste(small,(x,y))
    # Reserve a tonal ramp for the tintable fabric. A global median cut
    # otherwise borrows green from the shirt for the darker stitches.
    accessory = []
    for island, _ in tiles:
        if island["part"].startswith("acc_"):
            x,y,w,h = island["rect"]
            red = np.asarray(img.crop((x,y,x+w,y+h)))[:,:,0].astype(float)
            level = np.clip(np.round((red-78)/4),0,31)*4+78
            rgb = level[:,:,None]*np.array(ImageColor.getrgb(CLOTH))/154
            accessory.append(((x,y),Image.fromarray(np.round(rgb).astype("uint8"))))
    img = img.quantize(colors=224,dither=Image.NONE).convert("RGB")
    for position, tile in accessory:
        img.paste(tile,position)
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris="#57422c",hair="#4a3626",
                     brow_tilt=0,smile=.06,contrast=1.29,lash=.75,
                     eye_open=.91,socket_depth=1.12,hairline=.15,fringe=2)
    head = next(i for i in layout["islands"] if i["part"] == "head")
    nx,ny = head["face_marks"]["nose"][:2]
    mx,my = head["face_marks"]["mouth"][:2]
    # Shallow nasolabial lines taper into the cheeks, clear of the lips.
    x,y,w,h = head["rect"]
    yy,xx = np.mgrid[y:y+h,x:x+w]
    t = np.clip((yy-ny-1)/max(1,my-ny),0,1)
    cheek = np.abs(xx-nx)-(4+4*np.sin(t*1.4))
    shade = 1-.13*soft(cheek,.92)*np.sin(np.pi*t)
    face = np.asarray(img.crop((x,y,x+w,y+h)))*shade[:,:,None]
    img.paste(Image.fromarray(np.rint(face).astype("uint8")),(x,y))
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    paint()

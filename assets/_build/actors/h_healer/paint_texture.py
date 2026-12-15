"""Repaint the travelling healer's 256 x 128 atlas from its authored UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, strands, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / "islands.json").read_text())
parts = {p["part"]: p for p in layout["islands"] if not p["shares"]}
S = 4
SAGE, LINEN, SKIN = "#4a5a4a", "#8a7a62", "#6e4630"


def points(path):
    return [(round(x*S), round(y*S)) for x, y in path]


def stroke(im, path, color, width):
    ImageDraw.Draw(im).line(points(path), fill=color, width=max(1, round(width*S)), joint="curve")


def stitches(im, path, color, pitch=2.6):
    vertices = np.array(path, float)
    lens = np.r_[0, np.cumsum(np.linalg.norm(np.diff(vertices, axis=0), axis=1))]
    for t in np.arange(.4, lens[-1]-.5, pitch):
        ends = [t, min(t+pitch*.46, lens[-1])]
        stroke(im, np.stack([np.interp(ends, lens, c) for c in vertices.T], axis=1), color, .55)


def material(w, h, fn, color, **kw):
    im = Image.new("RGB", (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, im, big=S, **kw)


def grid(im):
    y, x = np.indices((im.height, im.width))
    return (x+.5)/S, (y+.5)/S


def shade(im, factor):
    return Image.fromarray(np.clip(np.asarray(im)*factor[..., None], 0, 255).astype("uint8"))


def patch(im, path, fn, color, seed, **kw):
    mask = Image.new("L", im.size)
    ImageDraw.Draw(mask).polygon(points(path), fill=255)
    coat = material(im.width//S, im.height//S, fn, color, seed=seed, **kw)
    im.paste(coat, mask=mask)


def herb(im, root, tip, leaves, colors):
    a, b = np.array(root), np.array(tip)
    axis = b-a
    side = np.array([-axis[1], axis[0]]) / np.linalg.norm(axis)
    stroke(im, [a, b], colors[0], .65)
    for i in range(leaves):
        t = .22 + .63*i/max(1, leaves-1)
        start = a+axis*t
        reach = side*(-1 if i%2 else 1)*(2.4-1.1*t)
        end = start+reach+axis*.23
        mid = (start+end)/2
        ImageDraw.Draw(im).polygon(points([start, mid+side*.65, end, mid-side*.7]), fill=colors[1+i%2])


def apron():
    im = material(30, 51, folds, "#c8bc9c", seed=13, n=5, round_=0, strength=1.65, spread=15)
    x, y = grid(im)
    edge = np.minimum(x, 30-x) - (3.1-2.8*y/51)
    light = 1-.21*np.exp(-(edge/1.1)**2)-.13*np.exp(-((50-y)/1.4)**2)
    for cx, cy, rx, ry in [(7,36,2.8,1.7),(8,38,1.4,2.3),(20,42,3.2,2.1)]:
        light -= .075*np.exp(-((x-cx)/rx)**2-((y-cy)/ry)**2)
    im = shade(im, light)
    herb(im,(18,23),(12,9),6,("#53553a","#586849","#73815a"))
    herb(im,(17,23),(21,12),4,("#585737","#65764b","#869063"))
    pocket = [(8,20),(22,19),(21.3,29.8),(18,32),(10,31),(8.6,28)]
    stroke(im,pocket+[pocket[0]],"#70644e",1.4)
    patch(im,pocket,folds,"#b2a588",22,round_=0,n=2)
    stroke(im,pocket[:2],"#796d53",1.5)
    stitches(im,pocket[1:]+[pocket[0]],"#cabe9c")
    return im


def satchel():
    im = material(64,17,leather,"#6a4426",seed=8)
    flap = [(31.5,0),(48.2,0),(47.6,6.3),(45,8.4),(36.5,9.6),(32.5,7.8)]
    for tip in [(29.7,13.2),(32,15.5),(34.6,14.5)]:
        herb(im,(37,7.3),tip,4,("#ac935f","#97905b","#c1a575"))
    stroke(im,[(32.8,9.5),(35.3,11.2)],"#c2aa81",.9)
    stroke(im,flap[2:],"#34271c",2.2)
    patch(im,flap,leather,"#855b37",12)
    stitches(im,flap[2:],"#bea07a",2.0)
    stroke(im,[(40.8,6),(41,12)],"#50331f",2.8)
    patch(im,[(39,8),(43,8),(43,11.2),(39,11.2)],metal,"#b29459",4)
    stroke(im,[(39.9,9.6),(42.1,9.6)],"#523f29",.9)
    for seam in (16,32,48):
        stitches(im,[(seam,10),(seam+.3,15.4)],"#aa8763")
    return im


def torso():
    im = material(33,44,folds,LINEN,seed=19,n=5,spread=24)
    back = material(33,44,folds,LINEN,seed=71,n=4)
    x,y = grid(back)
    back = shade(back,1-.2*np.exp(-((x-16)/2.3)**2)*np.exp(-((y-21)/18)**2))
    panels = Image.new("RGB",(66*S,44*S))
    panels.paste(im)
    panels.paste(back,(33*S,0))
    x,y = grid(panels)
    mantle_edge = 15 + 4*(1-np.abs((x % 33)-16.5)/16.5)
    panels = shade(panels,1-.2*np.exp(-((y-mantle_edge)/2.6)**2))
    panels.paste(material(66,7,leather,"#533b29",seed=37),(0,37*S))
    stitches(panels,[(0,38),(66,38)],"#95795a",3.5)
    strap = [(24,-1),(28,-1),(5,44),(.5,44)]
    stroke(panels,[strap[1],strap[2]],"#473928",2)
    patch(panels,strap,leather,"#69482f",7)
    stroke(panels,[strap[0],strap[-1]],"#9c7d56",.7)
    return panels


def palette_reference_mantle(w,h):
    # Recreate the original palette input and Lanczos border for adjacent islands.
    im = material(w,h,folds,SAGE,seed=26,n=6,spread=12,strength=1.55)
    x,y = grid(im)
    sample = (w/2+(x-w/2)/(1+.52*y/h))*S
    im = Image.fromarray(np.asarray(im)[np.indices(sample.shape)[0],np.clip(sample.astype(int),0,w*S-1)])
    im = shade(im,1-.28*np.exp(-((y-2)/4.5)**2)-.22*(y>39))
    stitches(im,[(0,39.7),(w,39.7)],"#c0b99a")
    return im


def wool(name,w,h):
    if name == "mantle":
        im = material(w,h,folds,SAGE,seed=2145,n=4,direction=90,spread=40,
                      strength=1.2,round_=0,drop=.32)
        stitches(im,[(0,h-.5),(w,h-.5)],"#c0b99a")
    else:
        im = material(w,h,folds,SAGE,seed=41,n=5,strength=1.45,drop=.30,round_=.22)
        x,y = grid(im)
        # UV opening spans x=12.2..27.8 below the second crown ring.
        dx = np.maximum(0,np.maximum(12.2-x,x-27.8))
        dist = np.hypot(dx,np.maximum(5.3-y,0))
        im = shade(im,1-.48*np.exp(-(dist/2.15)**2)-.19*np.exp(-((35-y)/2.9)**2))
        stitches(im,[(11,35),(11,4.3),(29,4.3),(29,35)],"#c7c0a4",2.15)
    return im


def body(name,w,h):
    if name == "apron":
        return apron()
    if name == "satchel":
        return satchel()
    if name == "torso":
        return torso()
    if name in ("hood","mantle"):
        return wool(name,w,h)
    if name == "skirt":
        # Stretch the cloth study to the full skirt circumference. The valleys
        # broaden over the hips while still running the length of the dress.
        im = material(68,32,folds,LINEN,n=6,seed=35,strength=1.45,spread=8,drop=.35)
        im = im.resize((w*S,h*S),Image.BICUBIC)
        x,y = grid(im)
        im = shade(im,1-.29*(y>58)-.12*np.exp(-(y/3)**2))
        stitches(im,[(0,59.4),(w,59.4)],"#91826b",3.1)
        return im
    if name in ("hips","thigh_L","shin_L"):
        seed = {"hips":7,"thigh_L":30,"shin_L":16}[name]
        return material(w,h,folds,"#524234",seed=seed,n=3,direction=72,spread=23)
    if name.startswith(("uparm","forearm")):
        im = material(w,h,folds,LINEN,seed=45 if name=="uparm_L" else 21,n=3,direction=68,strength=1.5)
        if name=="forearm_L":
            im.paste(material(w,2,folds,"#a89578",seed=24,direction=0,n=2),(0,20*S))
            stroke(im,[(0,20.1),(w,20.1)],"#685944",.6)
        return im
    if name=="foot_L":
        im = material(w,h,leather,"#654c36",seed=4)
        x,y = grid(im)
        return shade(im,1-.53*(y>7)-.18*np.exp(-((y-5.8)/1.1)**2))
    if name=="pouch":
        im = material(w,h,leather,"#735034",seed=16)
        stroke(im,[(0,2),(2.8,2.9),(6,2)],"#443021",.9)
        return im
    if name=="hand_L":
        im = Image.new("RGB",(w*S,h*S),SKIN)
        x,y = grid(im)
        light = .62+.38*np.exp(-((x-7.3)/5.7)**2-((y-8)/14)**2)
        light -= .08*np.exp(-((y-11-.1*x)/1.2)**2)
        im = Image.fromarray((np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.25,1.45]).astype("uint8"))
        for i,px in enumerate([4.2,6.8,9.4]):
            stroke(im,[(px+.4,11+i%2),(px+.15,15),(px-.4,19)],"#4a3024",.65)
        return im
    raise KeyError(name)


def smile_lines(img):
    marks = parts["head"]["face_marks"]
    mask = Image.new("L",img.size)
    draw = ImageDraw.Draw(mask)
    for side, key in [(-1,"eye_on_image_left"),(1,"eye_on_image_right")]:
        x,y,w,h = marks[key]
        outer = x-1 if side<0 else x+w
        draw.line([(outer,y+2),(outer+side,y+3),(outer+3*side,y+3)],fill=76)
        mx,my=marks["mouth"]
        draw.line([(mx+side*6,my-3),(mx+side*7,my-2),(mx+side*8,my)],fill=80)
    dark = Image.fromarray((np.asarray(img)*.28).astype("uint8"))
    return Image.composite(dark,img,mask.filter(ImageFilter.GaussianBlur(.42)))


def main():
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name,p in parts.items():
        if name in ("head","mouth","hair","neck"):
            continue
        x,y,w,h = p["rect"]
        tile = palette_reference_mantle(w,h) if name == "mantle" else body(name,w,h)
        canvas.paste(tile,(x*S,y*S))
    indexed = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE)
    img = indexed.convert("RGB")
    x,y,w,h = parts["mantle"]["rect"]
    mantle = wool("mantle",w,h).resize((w,h),Image.LANCZOS)
    img.paste(mantle.quantize(palette=indexed,dither=Image.NONE).convert("RGB"),(x,y))
    bx,by,_,_ = parts["satchel"]["rect"]
    img.putpixel((bx+39,by+8),(197,173,117))
    used = Image.new("L",base.size)
    for p in parts.values():
        x,y,w,h = p["rect"]
        used.paste(255,(x,y,x+w,y+h))
    img = Image.composite(img,base,used)
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris="#2a1a10",hair="#6a6660",
                     brow="#5a5650",brow_tilt=-.2,lash=.9,smile=.7,contrast=1.3,
                     fringe=0,hairline=.06)
    # Preserve the original atlas's centered parting with the updated kit painter.
    x,y,w,h = parts["hair"]["rect"]
    img.paste(strands(w,h,"#6a6660",parting_u=.5),(x,y))
    # The first and last texel columns share one edge on wrapped meshes.
    for p in parts.values():
        if p["uv"]=="tube":
            x,y,w,h = p["rect"]
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img = smile_lines(img)
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()

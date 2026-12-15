"""Repaint the civilian atlas in its existing UV layout. Run with Python 3.9+."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / "islands.json").read_text())
parts = {i["part"]: i for i in layout["islands"] if not i["shares"]}
skin, canvas, jersey, denim = "#d7a07c", "#6a5a3a", "#5a5e66", "#3a4a62"
S = 4


def material(w, h, fn, color, **kw):
    im = Image.new("RGB", (S*w, S*h))
    return on_canvas(fn, 0, 0, w, h, color, im, big=S, **kw)


def coords(points):
    return [(round(x*S), round(y*S)) for x, y in points]


def line(im, points, color, width=1):
    ImageDraw.Draw(im).line(coords(points), fill=color, width=max(1, round(width*S)), joint="curve")


def polygon(im, points, fill):
    ImageDraw.Draw(im).polygon(coords(points), fill=fill)


def grid(im):
    y, x = np.indices((im.height, im.width))
    return (x+.5)/S, (y+.5)/S


def blob(x, y, cx, cy, rx, ry):
    return np.exp(-((x-cx)/rx)**2 - ((y-cy)/ry)**2)


def rgb(a):
    return Image.fromarray(np.clip(a, 0, 255).astype("uint8"))


def tint(im, color, amount):
    a = np.asarray(im, dtype=float)
    return rgb(a + (np.array(ImageColor.getrgb(color))-a)*amount[..., None])


def torso():
    front = material(41, 60, folds, canvas, seed=31, n=5, strength=1.4, direction=66)
    hood = material(41, 60, folds, jersey, seed=44, n=5, direction=35)
    left = [(7, 0), (11, 11), (14, 24), (17, 40), (16, 60)]
    right = [(34, 0), (31, 11), (27.5, 26), (25, 41), (26, 60)]
    m = Image.new("L", front.size)
    polygon(m, left+right[::-1], 255)
    front.paste(hood, mask=m)
    line(front, [(13, 1), (17, 5), (21, 7), (26, 4), (29, 1)], "#343438", 2)
    for cord in [[(17, 5), (17.7, 11), (17, 17)], [(24, 5), (23, 10), (24, 15)]]:
        line(front, cord, "#363538", 1.6)
        line(front, cord, "#b1aa96", .8)
        x, y = cord[-1]
        line(front, [(x, y-.4), (x, y+1)], "#54504a")
    for edge, direction in [(left, -1), (right, 1)]:
        line(front, edge, "#312d25", 2.2)
        line(front, [(x+.9*direction, y) for x, y in edge], "#9a8866", .8)
        for y in range(3, 60, 3):
            x = np.interp(y, [p[1] for p in edge], [p[0] for p in edge])
            line(front, [(x-.35, y), (x+.35, y+.2)], "#897e68", .6)
    for x, y, slope in [(3.8, 18, .8), (29, 19, -.6)]:
        outline = [(x,y), (x+8,y+slope), (x+7.6,y+10), (x+4,y+11), (x+.8,y+9.5), (x,y)]
        line(front, outline, "#403826", 1.4)
        line(front, outline[2:5], "#8c7856", .65)
        flap = [(x-.5,y), (x+8.4,y+slope), (x+8,y+3), (x+4,y+4.2), (x,y+3)]
        polygon(front, flap, "#706043")
        line(front, flap[2:], "#383325", 1.2)
        line(front, flap[:2], "#a18c64", .8)
        line(front, [(x+3.8,y+2), (x+5,y+2)], "#39362b", 1.5)
        line(front, [(x+4,y+1.7), (x+4.7,y+1.7)], "#b6ac90", .6)
    back = material(41, 60, folds, canvas, seed=56, n=6, strength=1.4, direction=114, drop=.34)
    x,y = grid(back)
    back = tint(back, "#302c23", .26*blob(x,y,20,33,4,19))
    seam = [(0,12), (8,15), (20,17), (32,15.6), (41,12.5)]
    line(back, seam, "#453d2e", 1.7)
    line(back, [(x,y-.9) for x,y in seam], "#948362", .8)
    im = Image.new("RGB", (82*S,60*S))
    im.paste(front)
    im.paste(back, (41*S,0))
    return im


def paint_part(name, w, h):
    if name == "torso":
        return torso()
    if name in ("jacket", "uparm_L", "forearm_L"):
        seed, direction, count = {"jacket":(10,71,4), "uparm_L":(13,52,3), "forearm_L":(9,36,3)}[name]
        im = material(w,h,folds,canvas,seed=seed,direction=direction,n=count,strength=1.4)
        x,y = grid(im)
        if name == "jacket":
            im = tint(im, "#383126", .53*np.clip((y-h+6)/5,0,1))
            line(im, [(0,h-4),(w,h-4)], "#7b6a4e", .8)
            for edge in (13,22):
                line(im, [(edge,0),(edge,h)], "#3c3528", 1.8)
                line(im, [(edge-.7,0),(edge-.7,h)], "#907d60", .6)
        if name == "forearm_L":
            stain = blob(x,y,28,16+.9*(x-28),3.1,1.25)
            stain += .5*blob(x,y,29,19+.65*(x-29),1.9,.65)
            im = tint(im,"#482622",np.minimum(.88,stain))
            cuff = material(w,2,weave,"#493f31",cell=3,seed=47)
            for px in (9,19,30):
                line(cuff,[(px,0),(px+.25,2)],"#645647",.65)
            im.paste(cuff.crop((0,S,w*S,2*S)),(0,(h-1)*S))
        return im
    if name == "collar":
        im = material(w,h,folds,"#554331",seed=34,direction=82,n=3,strength=1.4)
        x,y = grid(im)
        return rgb(np.asarray(im)*(1+.13*np.cos((x+.08*y)*3.9))[...,None])
    if name == "hoodie_hood":
        im = material(w,h,folds,jersey,seed=16,n=5,direction=23,spread=36)
        x,y = grid(im)
        return tint(im,"#26282c",.81*blob(x,y,w*.51,h*.49,5,11))
    if name in ("hips","shin_L","thigh_L"):
        seed = {"hips":27,"shin_L":35,"thigh_L":4}[name]
        im = material(w,h,folds,denim,seed=seed,n=5,direction=68,spread=25,drop=.23)
        x,y = grid(im)
        knee = {"thigh_L":h-2,"shin_L":2,"hips":-100}[name]
        im = tint(im,"#8b9096",.36*blob(x,y,w*.49,knee,9,10))
        for side in (.23,.77):
            points = [(w*side,0),(w*side+.7,h*.48),(w*side,h)]
            line(im,points,"#273242",1.2)
            line(im,[(px+.9,py) for px,py in points],"#646871",.65)
        if name == "shin_L":
            im = tint(im,"#544b40",.4*np.clip((y-h+12)/11,0,1))
            line(im,[(0,h-3),(w,h-3)],"#292c32",1.4)
            line(im,[(0,h-2),(w,h-2)],"#686762",.7)
        if name == "hips":
            line(im,[(w*.54,2),(w*.54,12),(w*.49,15)],"#293340",1.1)
            for side in (-1,1):
                line(im,[(w*(.5+side*.15),4),(w*(.5+side*.19),9),(w*(.5+side*.27),12)],"#737574")
        return im
    if name == "foot_L":
        im = material(w,h,leather,"#4a3a2c",seed=7,worn=.83)
        x,y = grid(im)
        im = tint(im,"#968675",.52*blob(x,y,6,8,6,2.5))
        line(im,[(0,10.4),(12,11),(28,10),(41,10)],"#82725d",1.2)
        polygon(im,[(0,11),(12,12),(29,11),(41,11),(41,13),(0,13)],"#302c28")
        line(im,[(10,9.8),(13,6.6),(18,5)],"#40332b",1)
        for px in (19,22.5,26):
            line(im,[(px,5.7),(px+2,3.7)],"#292621",1.8)
            line(im,[(px,5.4),(px+1.6,4)],"#94806a",.75)
        return im
    if name == "hand_L":
        x,y = grid(Image.new("L",(w*S,h*S)))
        light = .99-.27*((x-w*.5)/(w*.56))**2-.19*(y/h)-.17*np.exp(-(y/4)**2)
        im = rgb(np.array(ImageColor.getrgb(skin))*light[...,None]**[1,1.25,1.45])
        for i,px in enumerate((3.1,6.2,9.2,12)):
            im = tint(im,"#644b3c",.43*blob(x,y,px,16+abs(1-i),1.2,2))
            if i:
                line(im,[(px-1.4,16.8),(px-1.7,21),(px-2.4,25)],"#89624d",.85)
        return im
    if name == "torch":
        im = material(w,h,metal,"#37383b",seed=17)
        x,y = grid(im)
        grip = (y>1.5)&(y<9.2)
        teeth = np.cos(2.6*(x+y))*np.cos(2.6*(x-y))
        im = rgb(np.asarray(im)*(1+.32*grip*teeth)[...,None])
        line(im,[(0,13.8),(w,13.8)],"#252629",1)
        lens = np.clip((y-14.45)*1.5,0,1)
        return tint(im,"#e6dfb8",lens*(.94+.06*np.cos(2*np.pi*x/w)))
    raise ValueError(name)


def finish_face(img):
    img = paint_head(ROOT,img,skin=skin,iris="#4a5a4a",hair="#4a4440",brow_tilt=-.4,
                     brow_weight=1.3,smile=-.2,eye_open=.85,contrast=1.4,lash=.7,seed=19)
    head = parts["head"]
    ox,oy,w,h = head["rect"]
    marks = head["face_marks"]
    y,x = np.mgrid[oy:oy+h,ox:ox+w]
    nx,ny = marks["nose"]
    mx,my = marks["mouth"]
    side = abs(x-mx)/(w/2)
    jaw = np.clip((y-(my+4-13*side**1.2))/4,0,1)
    upper = blob(x,y,mx,my-3.8,6.3,1.55)
    lips = blob(x,y,mx,my+.1,7.4,2)
    fuzz = np.random.RandomState(12).uniform(.89,1,(h,w))
    alpha = .25*np.maximum(jaw,upper)*(1-lips)*fuzz*(y>ny+1)
    face = img.crop((ox,oy,ox+w,oy+h))
    img.paste(tint(face,"#302b29",alpha),(ox,oy))
    ox,oy,w,h = parts["hair"]["rect"]
    y,x = np.mgrid[:h,:w]
    temples = (blob(x,y,.28*w,.56*h,.09*w,.31*h)+blob(x,y,.72*w,.56*h,.09*w,.31*h))
    strands = np.asarray(img.crop((ox,oy,ox+w,oy+h)),dtype=float)
    weight = np.clip((strands[:,:,0]-35)/72,.12,1)
    img.paste(rgb(strands+temples[...,None]*weight[...,None]*[39,42,44]),(ox,oy))
    return sync_mouth_frames(ROOT,img)


def main():
    base = Image.open(ROOT/"texture_base.png").convert("RGB")
    big = base.resize(tuple(v*S for v in base.size),Image.NEAREST)
    painted = []
    for name,part in parts.items():
        if name in ("head","ears","mouth","neck","hair"):
            continue
        x,y,w,h = part["rect"]
        panel = paint_part(name,w,h)
        big.paste(panel,(x*S,y*S))
        painted.append(part)
    sheet = big.resize(base.size,Image.LANCZOS)
    # Isolate the Lanczos kernels at touching island boundaries.
    for part in painted:
        x,y,w,h = part["rect"]
        patch = big.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
        if part["uv"] == "tube":
            edge = Image.blend(patch.crop((0,0,1,h)),patch.crop((w-1,0,w,h)),.5)
            patch.paste(edge,(0,0))
            patch.paste(edge,(w-1,0))
        sheet.paste(patch,(x,y))
    # Retain the base sheet outside declared islands.
    atlas = base.copy()
    for part in painted:
        x,y,w,h = part["rect"]
        atlas.paste(sheet.crop((x,y,x+w,y+h)),(x,y))
    atlas = atlas.quantize(colors=256,dither=Image.NONE).convert("RGB")
    finish_face(atlas).save(ROOT/"texture.png")


if __name__ == "__main__":
    main()

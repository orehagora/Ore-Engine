"""Paint the cooking streamer's atlas from its original UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / "islands.json").read_text())
rects = {i["part"]: i["rect"] for i in layout["islands"] if not i["shares"]}
S = 4
WHITE = "#d0ccc4"
SKIN = "#c98f6a"
base = Image.open(ROOT / "texture_base.png").convert("RGB")
canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S] / S
    return x, y


def raster(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 249)))


def cloth(w, h, colour=WHITE, **options):
    panel = Image.new("RGB", (w*S, h*S))
    on_canvas(folds, 0, 0, w, h, colour, panel, big=S, **options)
    tones = np.asarray(panel).astype(float)
    if colour == WHITE:
        depth = np.maximum(0, 1 - tones[:,:,0:1]/208)
        tones += depth * [-14, 14, 47]
        tones = np.maximum(tones, [120, 127, 135])
    return tones


def bell(t):
    return np.exp(-t*t)


def stain(a, x, y, spots):
    for cx, cy, rx, ry in spots:
        mask = bell((x-cx)/rx)*bell((y-cy)/ry)
        a -= mask[:,:,None]*[12, 24, 29]


def line(im, points, colour, width=.65):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x,y in points],
                            fill=colour, width=max(1,round(width*S)), joint="curve")


def place(name, im):
    x,y,w,h = rects[name]
    assert im.size == (w*S,h*S)
    canvas.paste(im, (x*S,y*S))


def jacket():
    _,_,width,h = rects["torso"]
    w = width//2
    x,y = grid(w,h)
    panels = []
    for back in (False, True):
        a = cloth(w,h,seed=32 if back else 9,n=5,strength=1.3,
                  direction=64 if back else 114,round_=.32,drop=.27)
        if back:
            a *= (1-.23*bell((x-w*.5)/4)*bell((y-26)/24))[:,:,None]
        else:
            stain(a,x,y,[(8,38,1.5,2),(10,40,.8,1),(24,47,2,1)])
        im = raster(a)
        if back:
            # Follow the projected waist ring to carry the apron ties around.
            waist = [(0,54),(11,53),(29,53),(40,56)]
            line(im,waist,"#83888a",3.4)
            line(im,[(px,py-.6) for px,py in waist],"#c3c2bb",2.2)
            line(im,[(19,53),(16,55),(14,54),(17,52),(20,53),
                     (23,51.5),(25,52.5),(21,54)],"#a4a6a4",1.5)
            line(im,[(20,53),(18,55),(17,58)],"#d1cec4",1.2)
        if not back:
            edge = [(19,0),(26,5),(30,10),(30,27),(29,43),(28,59)]
            line(im,edge,"#787c7c",1)
            line(im,[(px-.8,py) for px,py in edge],"#d5d1c8",.55)
            # The modelled knot sits inside the chest. Project its silk
            # wrap and short tucked ends onto the visible jacket neckline.
            scarf = raster(cloth(15,11,"#a83030",seed=30,n=3,
                                 direction=32,round_=.25,drop=.24))
            mask = Image.new("L",scarf.size)
            silhouette = [(0,0),(4,0),(7,2),(11,0),(15,0),(12,3),
                          (8,5),(10,8),(9,10),(6,7),(4,9),(5,5),(2,3)]
            ImageDraw.Draw(mask).polygon([(x*S,y*S) for x,y in silhouette],fill=255)
            line(scarf,[(4,3),(7,4),(9,2)],"#762d30",.8)
            im.paste(scarf,(13*S,0),mask)
        line(im,[(3,10),(10,7),(14,3)],"#a1a19c")
        line(im,[(36,10),(30,7),(26,3)],"#a1a19c")
        panels.append(im)
    im = Image.new("RGB",(width*S,h*S))
    im.paste(panels[0])
    im.paste(panels[1],(w*S,0))
    place("torso",im)


def toque():
    _,_,w,h = rects["hat"]
    x,y = grid(w,h)
    u = x/(w-1)
    phase = 2*np.pi*(15*u+.18*np.sin(6*np.pi*u)+.09*np.sin(2*np.pi*u+y/13))
    pleat = (.5+.5*np.cos(phase))**2
    light = 1.06-.28*pleat-.17*bell((y-23.5)/2)-.12*bell(y/2.6)
    a = cloth(w,h,n=5,seed=19,direction=90,spread=5,strength=.45,drop=.06,round_=.23)
    a *= light[:,:,None]
    band = cloth(w,h,seed=25,n=2,strength=.05,round_=.23,drop=.06)
    band *= (1-.23*bell((y-24.4)/.95)-.13*bell((y-29)/.8))[:,:,None]
    a = np.where((y>=24.25)[:,:,None],band,a)
    a += np.maximum(0,1-a[:,:,0:1]/208)*[-8,8,21]
    place("hat",raster(a))


def apron():
    _,_,w,h = rects["apron"]
    x,y = grid(w,h)
    a = cloth(w,h,n=6,seed=14,direction=88,spread=10,strength=1.65,round_=0,drop=.35)
    a *= (1-.14*((x-w*.5)/(w*.5))**2)[:,:,None]
    stain(a,x,y,[(12,19,2.3,3),(13,22,1,1.6),(16,23,.8,1),(30,34,2,1)])
    strap = cloth(w,4,n=2,seed=21,direction=0,strength=.3,drop=.2)
    a[:4*S] = strap
    im = raster(a)
    line(im,[(0,4),(w,4)],"#898b8b")
    line(im,[(1,47),(16,46.7),(31,46.8),(42,47)],"#aaa9a3")
    place("apron",im)


def trousers(name,seed):
    _,_,w,h = rects[name]
    x,y = grid(w,h)
    a = cloth(w,h,"#4a4a50",n=5,seed=seed,direction=66,spread=24,strength=1.65)
    # Offset adjacent yarns and fray one corner of each dark check.
    u = x/2.65+.17*np.sin(y/6)+.08*np.sin(x/5)
    v = y/2.55+.18*np.sin(x/6)
    warp = np.tanh(2.8*np.sin(np.pi*u))
    weft = np.tanh(2.8*np.sin(np.pi*v))
    broken = .75+.25*np.sin(x/3.4+y/3.8)*np.cos(y/2.1)
    pattern = 1+.34*broken*warp*weft+.08*np.cos(np.pi*(u+v)*2)
    place(name,raster(a*pattern[:,:,None]))


def arms():
    _,_,w,h = rects["uparm_L"]
    place("uparm_L",raster(cloth(w,h,seed=24,n=3,direction=56,strength=1.65,drop=.3)))
    for name in ("forearm_L","hand_L"):
        _,_,w,h = rects[name]
        x,y = grid(w,h)
        light = .74+.26*bell((x-w*.48)/(w*.33))-.09*y/h
        if name=="forearm_L":
            light -= .15*bell((y-5.8)/1.5)
        else:
            light += .08*bell((y-13)/2)*np.cos((x-3)*1.9)
        a = np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.27,1.42]
        im = raster(a)
        if name=="forearm_L":
            rng = np.random.RandomState(54)
            for px,py in rng.uniform((1,8),(w-1,h-2),(48,2)):
                line(im,[(px,py),(px+.5,py+1.1)],"#a47659",.3)
            roll = cloth(w,6,seed=6,n=2,direction=0,spread=6,drop=.24)
            _,cy = grid(w,6)
            roll *= (1-.16*bell(cy/.8)-.14*bell((cy-5.5)/.6))[:,:,None]
            im.paste(raster(roll))
        else:
            for px in (5,8.6,12):
                line(im,[(px,14),(px-.45,18),(px-.8,24.7)],"#764b3a",.75)
                line(im,[(px+1,21),(px+.8,22.5)],"#c88e72",.85)
        place(name,im)


jacket()
toque()
apron()
arms()
for part,seed in [("hips",3),("thigh_L",16),("shin_L",11)]:
    trousers(part,seed)
for part,colour,seed in [("collar",WHITE,23),("neckerchief","#a83030",29)]:
    _,_,w,h = rects[part]
    a = cloth(w,h,colour,seed=seed,n=2,direction=35,drop=.28)
    place(part,raster(a))
_,_,w,h = rects["foot_L"]
shoe = leather(w,h,"#29282b",seed=7).resize((w*S,h*S),Image.BICUBIC)
line(shoe,[(0,7.6),(8,7.2),(18,7.9),(31,7.7)],"#555252",1)
line(shoe,[(0,8.8),(9,8.4),(20,9),(31,8.8)],"#161619",1.4)
place("foot_L",shoe)

img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert("RGB")
# Sampling across packed islands can contaminate the outermost texel.
for island in layout["islands"]:
    if island["uv"]=="tube" and not island["shares"]:
        x,y,w,h = island["rect"]
        edge = Image.blend(img.crop((x+1,y,x+2,y+h)),img.crop((x+w-2,y,x+w-1,y+h)),.5)
        img.paste(edge,(x,y))
        img.paste(edge,(x+w-1,y))

draw = ImageDraw.Draw(img)
tx,ty,_,_ = rects["torso"]
for bx in (13,26):
    for by in (12,22,32,42):
        x,y = tx+bx,ty+by
        draw.ellipse((x-1,y-1,x+1,y+1),fill="#6d6d68")
        draw.point((x,y),fill="#ccc7ba")
        draw.point((x,y-1),fill="#e4e0d5")
img = paint_head(ROOT,img,skin=SKIN,iris="#4a3424",hair="#4a3424",contrast=1.15,
                 brow_tilt=-.2,brow_weight=1.3,smile=1,grin=.5,blush=.6,lash=.8)
img.save(ROOT / "texture.png")

"""Paint the night-owl streamer atlas in the actor's original UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

ROOT = Path(__file__).resolve().parent
S = 4
SKIN = "#d7a07c"
PARTS = {i["part"]: i for i in json.loads((ROOT / "islands.json").read_text())["islands"]}
PI = np.pi


def rgb(color):
    return np.array(ImageColor.getrgb(color), dtype=float)


def bitmap(colors):
    return Image.fromarray(np.clip(colors, 0, 255).astype("uint8"))


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5)/S, (y + .5)/S


def cloth(w, h, color, **kwargs):
    tile = Image.new("RGB", (w*S, h*S))
    on_canvas(folds, 0, 0, w, h, color, tile, big=S, **kwargs)
    return tile


def stroke(im, points, color, width):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=color, width=max(1, round(width*S)), joint="curve")


def gaussian(q):
    return np.exp(-q*q)


def shirt(w, h):
    panel = w//2
    result = Image.new("RGB", (w*S, h*S))
    for back in (False, True):
        x, y = grid(panel, h)
        fabric = np.asarray(cloth(panel, h, "#6a5a8a", seed=11 if back else 35,
                                  strength=1.4, n=5, direction=77, spread=28)).astype(float)
        if back:
            fabric *= (1 - .12*gaussian((x-panel*.51)/4)*gaussian((y-21)/18))[..., None]
        hem = 1 - .25*(y>h-4) + .12*gaussian((y-h+3)/.5) - .13*gaussian((y-h+1)/.45)
        fabric *= hem[..., None]
        # The neckline continues around the back at a shallower depth.
        r = np.hypot((x-panel*.5)/11, y/(4 if back else 7))
        fabric *= (1-.45*gaussian((r-.95)/.17)+.12*gaussian((r-1.19)/.07))[..., None]
        skin = rgb(SKIN) * (.69+.19*x/panel)[..., None]
        fabric = np.where((r<.84)[..., None], skin, fabric)
        if not back:
            # Waning moon in profile, with a closed eye and a small smile.
            mask = Image.new("L", (panel*S, h*S))
            pen = ImageDraw.Draw(mask)
            pen.ellipse((8*S, 18*S, 30*S, 42*S), fill=229)
            pen.ellipse((18*S, 13*S, 36*S, 35*S), fill=0)
            stroke(mask, [(11,28),(12.4,29.3),(14.1,29.7),(16,28.6)], 30, 1.05)
            stroke(mask, [(14,34),(15.8,34.9),(18,33.9)], 35, .9)
            for cx, cy, rad in [(27,23,2.2),(31,29,1.15),(23,16,1.15)]:
                pen.polygon([(int((cx+dx)*S),int((cy+dy)*S)) for dx,dy in
                             [(0,-rad),(.32*rad,-.32*rad),(.8*rad,0),(.32*rad,.32*rad),
                              (0,rad),(-.32*rad,.32*rad),(-.8*rad,0),(-.32*rad,-.32*rad)]],fill=205)
            alpha = np.asarray(mask.filter(ImageFilter.GaussianBlur(1.2)))[..., None]/255
            ink = rgb("#d9c9ab")*(.60+.41*fabric[...,1:2]/90)
            fabric += alpha*(ink-fabric)
        result.paste(bitmap(fabric), (panel*S*int(back), 0))
    return result


def sweats_or_sleeve(part, w, h):
    x, y = grid(w, h)
    sleeve = part == "uparm_L"
    seed, direction, n = {"hips":(19,20,4), "thigh_L":(16,66,5),
                          "shin_L":(40,43,5), "uparm_L":(29,68,3)}[part]
    tile = cloth(w, h, "#6a5a8a" if sleeve else "#5a5a62", seed=seed,
                 direction=direction, spread=34, strength=1.4, n=n)
    a = np.asarray(tile).astype(float)
    if not sleeve:
        rng = np.random.default_rng(seed)
        fleck = bitmap(rng.normal(128,17,(h*S,w)).repeat(S, axis=1))
        grain = np.asarray(fleck.filter(ImageFilter.GaussianBlur(1))).astype(float)-128
        a += grain[...,None]*.35
        a *= (1-.14*gaussian((x-w*.23)/.58)+.08*gaussian((x-w*.23-.9)/.55))[...,None]
    if part in ("thigh_L", "shin_L"):
        # Both rings meet at the knee. Carry the same rounded light over the joint.
        knee = rgb("#5a5a62")*(.59+.34*np.sin(PI*x/w)**1.3)[...,None]
        distance = h-y if part=="thigh_L" else y
        fade = gaussian(distance/6)[...,None]
        a += fade*(knee-a)
    if part == "shin_L":
        cuff = (.71+.08*np.cos(x*2.5))*(1-.23*gaussian((y-h+4.8)/.6))
        a *= np.where(y>h-5,cuff,1)[...,None]
    if sleeve:
        a *= (1-.23*(y>h-3)+.16*gaussian((y-h+2.3)/.45))[...,None]
    if part == "hips":
        a *= (1-.25*(y<6)+.13*gaussian((y-5)/.55))[...,None]
    tile = bitmap(a)
    if part == "hips":
        for points in [[(27,4),(29,6),(28,11),(27,15)],[(33,4),(30,6),(32,9),(33,13)]]:
            stroke(tile, points, "#38353e", 2.2)
            stroke(tile, points, "#b2a9a2", 1)
    return tile


def limb(part,w,h):
    x,y=grid(w,h)
    shade=.63+.37*np.sin(PI*x/w)**1.4
    if part=="forearm_L":
        shade *= 1-.21*gaussian(y/3)-.07*y/h
    else:
        shade *= 1-.15*gaussian((y-12)/2)-.17*(y/h)**3
    tile=bitmap(rgb(SKIN)*shade[...,None]**np.array([1,1.32,1.7]))
    if part=="hand_L":
        for i in range(3):
            px=4.3+i*2.75
            stroke(tile, [(px,12.4+i*.35),(px-.1,16.5),(px-.55,21)],"#855746",.7)
        for px in (3.9,6.4,8.8,11.1):
            stroke(tile,[(px,18.3),(px-.15,19.7)],"#c8917b",.75)
    return tile


def slippers(w,h):
    x,y=grid(w,h)
    light=.97-.34*(y/h)**1.4+.08*gaussian((x-w*.36)/9)
    tile=bitmap(rgb("#d0c4c8")*light[...,None])
    rng=np.random.default_rng(64)
    for sy in np.sort(rng.uniform(-4,h-1,240)):
        sx=rng.uniform(-2,w+2)
        dx=(sx/w-.55)*3.8+rng.normal(0,.55)
        length=rng.uniform(2.8,4.6)
        tone=np.clip(1-.33*sy/h+rng.uniform(-.23,.15),.5,1.13)
        stroke(tile,[(sx,sy),(sx+dx*.45,sy+length*.65),(sx+dx,sy+length)],
               tuple((rgb("#d0c4c8")*tone).astype(int)), rng.uniform(.38,.82))
    stroke(tile,[(0,h-1.6),(w*.45,h-1.15),(w,h-1.75)],"#786a74",2)
    return tile


def headset(w,h):
    x,y=grid(w,h)
    u=x/w
    light=.84+.13*np.cos(2*PI*(u-.4))+.13*gaussian((u-.42)/.06)-.10*y/h
    a=rgb("#d8d0d4")*light[...,None]
    cushion=gaussian((y-2.5)/2.6)[...,None]
    a += cushion*(rgb("#514b55")-a)
    # Both caps sample a single UV row. Place the LED just outside the cap.
    led=gaussian((y-(h-3.65))/1.15)[...,None]
    a+=led*(rgb("#629e9d")-a)
    for center in (.125,.375,.625,.875):
        t=(y/h-.21)/.56
        inset=np.clip((t*.075-abs(u-center))*w*3,0,1)*np.clip((.78-y/h)*h,0,1)
        a+=inset[...,None]*(rgb("#c28399")-a)*.83
    return bitmap(a)


def tousle(img):
    # Bend the strands made by paint_head in alternating directions on adjacent clumps.
    x,y,w,h=PARTS["hair"]["rect"]
    hair=np.asarray(img.crop((x,y,x+w,y+h))).astype(float)
    row,col=np.mgrid[:h,:w]
    u=col/(w-1)
    v=row/(h-1)
    shift=4.7*np.sin(4*PI*u+.7)*np.sin(v*4.8)+2.1*np.cos(8*PI*u-v*5)
    source=(col+shift)%w
    left=source.astype(int)
    f=(source-left)[...,None]
    hair=hair[row,left]*(1-f)+hair[row,(left+1)%w]*f
    hair*= (1+.22*gaussian((v-.72-.10*np.cos(6*PI*u))/.13)-.10*gaussian(v/.09))[...,None]
    # Catch the crown light on individual locks, including the lifted tips.
    glint = (.26*gaussian((v-.25-.10*np.cos(4*PI*u))/.14)
             +.22*gaussian((v-.64-.14*np.cos(2*PI*u))/.10))
    local_value = hair.mean(axis=2)
    hair *= (1+glint*np.clip((local_value-25)/29,0,1))[...,None]
    hair[:,-1]=hair[:,0]
    img.paste(bitmap(hair),(x,y))


def main():
    base=Image.open(ROOT/"texture_base.png").convert("RGB")
    canvas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    painted=[]
    for part,e in PARTS.items():
        if e["shares"] or part in ("hair","head","neck","mouth"):
            continue
        x,y,w,h=e["rect"]
        if part=="torso":
            tile=shirt(w,h)
        elif part in ("hips","thigh_L","shin_L","uparm_L"):
            tile=sweats_or_sleeve(part,w,h)
        elif part=="headphones":
            tile=headset(w,h)
        elif part=="foot_L":
            tile=slippers(w,h)
        else:
            tile=limb(part,w,h)
        canvas.paste(tile,(x*S,y*S))
        painted.append((e,tile))
    img=canvas.resize(base.size,Image.LANCZOS)
    # Clamp the resampling kernel at the outermost texels of each packed island.
    for e,tile in painted:
        x,y,w,h=e["rect"]
        clean=tile.resize((w,h),Image.LANCZOS)
        if e["uv"]=="tube":
            seam=Image.blend(clean.crop((0,0,1,h)),clean.crop((w-1,0,w,h)),.5)
            clean.paste(seam,(0,0))
            clean.paste(seam,(w-1,0))
        for box in [(0,0,w,2),(0,h-2,w,h),(0,0,2,h),(w-2,0,w,h)]:
            img.paste(clean.crop(box),(x+box[0],y+box[1]))
    # Reserve a dedicated group of palette entries for the small headset accents.
    hx,hy,hw,hh=PARTS["headphones"]["rect"]
    hp=img.crop((hx,hy,hx+hw,hy+hh)).quantize(24)
    palette=img.quantize(232).getpalette()[:232*3]+hp.getpalette()[:24*3]
    swatch=Image.new("P",(1,1))
    swatch.putpalette(palette)
    img=img.quantize(palette=swatch,dither=Image.NONE).convert("RGB")
    img=paint_head(str(ROOT),img,skin=SKIN,iris="#4a3a4a",hair="#3a2a3a",
                   contrast=1.0,brow_weight=1.5,brow_tilt=-.1,smile=.8,grin=.2,
                   eye_open=.85,blush=.4,lash=1.3)
    tousle(img)
    img.save(ROOT/"texture.png")


if __name__=="__main__":
    main()



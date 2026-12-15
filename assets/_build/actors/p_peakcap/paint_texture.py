"""Paint the p_peakcap atlas in place from its original UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

MODEL_DIR = Path(__file__).resolve().parent
sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, metal, on_canvas
from ps1face import paint_head

S = 4
SKIN = "#c8916c"


def rgb(array):
    return Image.fromarray(np.clip(array, 0, 255).astype("uint8"))


def material(fn, w, h, colour, **options):
    panel = Image.new("RGB", (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, panel, big=S, **options)


def stroke(im, points, colour, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=colour, width=max(1, round(width*S)), joint="curve")


def torso(w, h, colour):
    panels = Image.new("RGB", (w*S, h*S))
    for index in range(2):
        p = material(folds, w//2, h, colour, n=6, direction=64,
                     spread=40, strength=1.25, seed=31+index, round_=.36, drop=.28)
        if index == 0:
            # Matched collar leaves, fly front and tonal buttons.
            for side in (-1, 1):
                path = [(24+side*x, y) for x, y in [(0,8),(9,2),(13,7),(7,15),(0,9)]]
                ImageDraw.Draw(p).polygon([(x*S,y*S) for x,y in path], fill="#363c52")
                stroke(p,path[2:],"#242839",1.15)
                stroke(p,path[3:],"#535971",.7)
            stroke(p,[(24,10),(24,62)],"#262b3d",1.2)
            stroke(p,[(22.8,12),(22.8,60)],"#464d66",.65)
            for y in [19,31,43,55]:
                d=ImageDraw.Draw(p)
                d.ellipse((22.5*S,(y-1.3)*S,25.4*S,(y+1.6)*S),fill="#1d2231")
                d.ellipse((23*S,(y-1)*S,24.9*S,(y+.8)*S),fill="#505870")
            stroke(p,[(30,24),(39,23.5)],"#23283b",1.3)
            stroke(p,[(30,23),(39,22.5)],"#4a516b",.7)
        else:
            y,x=np.mgrid[:h*S,:w*S//2]/S
            spine=1-.18*np.exp(-((x-24)/4)**2)*np.exp(-((y-30)/24)**2)
            p=rgb(np.asarray(p)*spine[:,:,None])
            stroke(p,[(2,13),(13,15),(24,16),(35,15),(46,13)],"#303548",1)
        panels.paste(p,(index*w*S//2,0))
    return panels


def paint_part(part):
    name=part["part"]
    _,_,w,h=part["rect"]
    colour=part["color"]
    y,x=(np.mgrid[:h*S,:w*S]+.5)/S
    u,v=x/w,y/h
    front=np.sin(np.pi*u)**2
    base=np.array(ImageColor.getrgb(colour))
    if name=="torso":
        return torso(w,h,colour)
    if name=="hat":
        cloth=np.asarray(material(folds,w,h,colour,n=3,seed=14,strength=.36,drop=.14))
        crown=cloth*(.94+.31*front)[:,:,None]
        top=base*(1.20+.07*front)[:,:,None]
        band=base*(.57+.23*front+.06*np.sin(np.pi*(y-20)/14))[:,:,None]
        paint=np.where((y<5.74)[:,:,None],top,crown)
        paint=np.where((y>=19.76)[:,:,None],band,paint)
        rim=.44*np.exp(-((y-5.6)/1.05)**2)
        piping=.62*np.exp(-((y-20.50)/.66)**2)
        return rgb(paint+base*(rim+piping)[:,:,None])
    if name=="visor":
        p=np.asarray(material(leather,w,h,colour,seed=7,worn=0))
        curve=np.interp(x,[0,5.7,11.8,19.3,25.5,31],[2,8.2,11,11,8.2,2])
        distance=y-curve
        light=np.exp(-((u-.40)/.32)**4)
        shine=light*(158*np.exp(-(distance/.73)**2)+30*np.exp(-(distance/1.8)**2))
        return rgb(p+shine[:,:,None]*np.array([.96,.96,1.06]))
    if name=="badge":
        p=np.asarray(material(metal,w,h,colour,streak=.37))
        dx=(x-w/2)/(w/2)
        dy=(y-h/2)/(h/2)
        radius=np.hypot(dx,dy)
        bevel=np.exp(-((radius-.81)/.17)**2)
        level=.99-.14*v+.30*bevel*(-.58*dx-.9*dy)-.34*np.clip((radius-.89)/.16,0,1)
        return rgb(.16*p+.84*base*level[:,:,None])
    if name=="hand_L":
        level=.80+.21*np.sin(np.pi*u)-.10*v
        for finger in (4.5,7.4,10.5):
            line=x-finger-(.47-v)*1.9
            level-=.22*np.exp(-(line/.48)**2)*np.clip((v-.51)*6,0,1)
            level+=.09*np.exp(-((line-1.2)/1.0)**2-((v-.54)/.09)**2)
        level-=.20*np.exp(-((v-.04)/.09)**2)
        return rgb(base*level[:,:,None]**np.array([1,1.22,1.42]))
    if name=="foot_L":
        p=material(leather,w,h,colour,seed=7,worn=.25)
        stroke(p,[(0,9.6),(17,10.3),(40,9.4)],"#211812",2.6)
        stroke(p,[(0,8.8),(17,9.5),(40,8.6)],"#594236",.75)
        return p
    settings={
        "hips":(3,10,12,.78), "thigh_L":(5,68,53,1.35),
        "shin_L":(4,62,26,1.35), "uparm_L":(3,68,7,1.3),
        "forearm_L":(3,64,16,1.25)}
    n,angle,seed,strength=settings[name]
    p=material(folds,w,h,colour,n=n,direction=angle,seed=seed,strength=strength)
    if name=="forearm_L":
        stroke(p,[(0,h-2.7),(w,h-2.7)],"#272d40",1.2)
    if name=="hips":
        stroke(p,[(0,2),(w,2)],"#2c2c32",1.2)
    return p


def main():
    layout=json.loads((MODEL_DIR/"islands.json").read_text())
    base=Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    atlas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    skin_parts={"head","mouth","neck","ears","hair"}
    for part in layout["islands"]:
        if part["shares"] or part["part"] in skin_parts:
            continue
        x,y,w,h=part["rect"]
        atlas.paste(paint_part(part),(x*S,y*S))
    # Reserve shades for small materials. With these budgets the packed sheet
    # fits in one palette before the face painter adds its animated frames.
    budgets = {"torso":38,"hat":36,"visor":24,"badge":18,"foot_L":16,
               "hand_L":24,"hips":8,"thigh_L":20,"shin_L":18,
               "forearm_L":18,"uparm_L":18}
    # Filter each rectangle independently so touching islands cannot bleed.
    for part in layout["islands"]:
        if part["shares"] or part["part"] in skin_parts:
            continue
        x,y,w,h=part["rect"]
        tile=atlas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
        tile=tile.quantize(colors=budgets[part["part"]],dither=Image.NONE).convert("RGB")
        if part["uv"]=="tube":
            tile.paste(tile.crop((0,0,1,h)),(w-1,0))
        base.paste(tile,(x,y))
    img=base.quantize(colors=256,dither=Image.NONE).convert("RGB")
    img=paint_head(MODEL_DIR,img,skin=SKIN,iris="#503923",hair="#3a2a1e",
                   brow_tilt=.13,smile=-.10,lash=.75,contrast=1.14,blush=.10,
                   eye_open=1.10,brow_weight=1.12,sclera="#ccc0ac",fringe=0,hairline=.14)
    # The kit paints strand variation to both cut edges of the hair shell.
    hair = next(part for part in layout["islands"] if part.get("hair_shell"))
    x, y, w, h = hair["rect"]
    img.paste(img.crop((x, y, x+1, y+h)), (x+w-1, y))
    img.save(MODEL_DIR/"texture.png")


if __name__=="__main__":
    main()

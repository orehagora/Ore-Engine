"""Repaint the old woman's PS1 atlas from the original island layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
LAYOUT = json.loads((ROOT / "islands.json").read_text())
PARTS = {p["part"]: p for p in LAYOUT["islands"]}
SKIN = "#d8a888"
PLUM = "#7a5a6a"
S = 4


def stroke(tile, points, color, width):
    ImageDraw.Draw(tile, "RGBA").line([(round(x*S), round(y*S)) for x,y in points],
                                      fill=color, width=max(1, round(width*S)), joint="curve")


def knit(w, h, seed, n):
    wool = weave(w,h,PLUM,cell=3,seed=seed)
    drape = folds(w,h,PLUM,n=n,seed=seed,strength=1.35,direction=78)
    # Let the stitch pattern inherit the local lighting of the folds.
    yarn = np.asarray(wool).mean(axis=2)
    factor = 1 + .23 * (yarn / yarn.mean() - 1)
    return Image.fromarray(np.clip(np.asarray(drape)*factor[:,:,None],0,255).astype("uint8"))


def clothing(name, w, h):
    tile = Image.new("RGB",(w*S,h*S))
    if name == "torso":
        half = w//2
        for side in range(2):
            tile.paste(knit(half,h,23+side,5).resize((half*S,h*S),Image.BICUBIC),(side*half*S,0))
        cx = half/2
        # A small warm-grey blouse insert shows inside the cardigan.
        inset = folds(24,14,"#ac9c97",seed=12,n=2,strength=.68)
        insert_mask = Image.new("L",(24*S,14*S))
        ImageDraw.Draw(insert_mask).polygon([(1*S,0),(23*S,0),(21*S,5*S),
            (17*S,10*S),(12*S,13*S),(7*S,10*S),(3*S,5*S)],fill=255)
        tile.paste(inset.resize(insert_mask.size,Image.BICUBIC),
                   (round((cx-12)*S),0),insert_mask)
        # A curved band follows the neckline down to the button placket.
        for side in [-1,1]:
            path = [(cx+side*11,0),(cx+side*9,5),(cx+side*5,10),(cx,13)]
            stroke(tile,path,(58,38,48,230),3.2)
            stroke(tile,path,(181,141,152,215),1.3)
        stroke(tile,[(cx,13),(cx,64)],(54,34,44,230),3.3)
        stroke(tile,[(cx-1,14),(cx-1,64)],(184,143,155,205),.8)
        for y in (17,27,37,47,57):
            d = ImageDraw.Draw(tile)
            d.ellipse(((cx-1.7)*S,(y-1.7)*S,(cx+1.7)*S,(y+1.7)*S),fill="#362c32")
            d.ellipse(((cx-1.1)*S,(y-1.2)*S,(cx+.9)*S,(y+.8)*S),fill="#b08b77")
            stroke(tile,[(cx-.6,y-.7),(cx,y-.8)],(235,205,173,255),.65)
        for x in [10,36]:
            stroke(tile,[(x-3,43),(x,44),(x+3,43)],(65,45,58,220),1.5)
        for x in [8,39,half+13,half+34]:
            ys = np.linspace(10,59,160)
            for phase in [0,np.pi]:
                stroke(tile,[(x+.66*np.sin(y*.92+phase),y) for y in ys],(185,147,157,95),.65)
        stroke(tile,[(half+half/2,9),(half+half/2,h)],(58,37,51,66),1.2)
        stroke(tile,[(0,61),(w,61)],(54,34,46,170),1.2)
    elif name in ("forearm_L","uparm_L"):
        seed = 7 if name == "uparm_L" else 3
        tile = knit(w,h,seed,3).resize(tile.size,Image.BICUBIC)
        if name == "forearm_L":
            stroke(tile,[(0,28.5),(w,28.5)],(58,39,49,220),1)
            stroke(tile,[(0,29.6),(w,29.6)],(171,130,145,160),.8)
    elif name == "foot_L":
        on_canvas(leather,0,0,w,h,"#533d35",tile,seed=8)
        stroke(tile,[(0,10.2),(27,10),(43,10.2)],(25,22,26,255),2.7)
        stroke(tile,[(0,9.1),(27,9),(43,9.1)],(155,116,91,210),.8)
        stroke(tile,[(19,3),(21,5),(24,7),(30,7)],(43,31,30,230),2.6)
        stroke(tile,[(19,2.3),(21,4.3),(24,6.3),(30,6.3)],(174,135,109,190),.75)
    else:
        seed = {"shin_L":13,"thigh_L":11,"hips":12}[name]
        on_canvas(folds,0,0,w,h,"#393740",tile,seed=seed,n=4,direction=82,strength=1.45)
        if name == "shin_L":
            stroke(tile,[(0,h-3),(w,h-3)],(29,26,34,185),1)
    return tile


def hand(w,h):
    y,x = np.mgrid[:h*S,:w*S]/S
    light = .62+.37*np.exp(-((x-10+.09*y)/8)**2)-.11*(y/h)**2
    light -= .08*np.exp(-((y-15-.13*x)/1.3)**2)
    rgb = ImageColor.getrgb(SKIN)*light[:,:,None]**np.array([1,1.24,1.4])
    tile = Image.fromarray(rgb.astype("uint8"))
    for x in (6.5,10.3,14.2):
        stroke(tile,[(x+.8,15),(x,20),(x-.5,27)],(105,71,61,170),.8)
    for x in (4.8,8.5,12.4,16):
        stroke(tile,[(x-.7,15),(x,14.6),(x+.8,15)],(232,189,157,170),1)
        stroke(tile,[(x-1,23.6),(x-.2,24)],(216,171,151,180),1.5)
    return tile


def age_face(img):
    # Curves are defined relative to the landmark centres in native UV pixels.
    hx,hy,w,h = PARTS["head"]["rect"]
    fm = PARTS["head"]["face_marks"]
    yy,xx = np.mgrid[hy:hy+h,hx:hx+w]
    shade = np.zeros_like(xx,dtype=float)
    def crease(a,b,c,depth,width=.68):
        t = np.linspace(0,1,51)
        points = ((1-t)**2)[:,None]*a + (2*t*(1-t))[:,None]*b + (t*t)[:,None]*c
        field = np.zeros_like(shade)
        rim = field.copy()
        for (x,y),s in zip(points,t):
            taper = np.sin(np.pi*s)**.6
            field = np.maximum(field,taper*np.exp(-((xx-x)**2+(yy-y)**2)/width**2))
            rim = np.maximum(rim,taper*np.exp(-((xx-x)**2+(yy-y-.95)**2)/(width*1.15)**2))
        shade[:] += depth*(.34*rim-field)
    bx,by = fm["brow"]
    for y,span,bend in [(by-13,10,1.8),(by-9,14,2.4),(by-5.5,9,1.8)]:
        crease((bx-span,y),(bx-2,y+bend),(bx+span,y-.7),.18)
    nx,ny = fm["nose"]
    mx,my = fm["mouth"]
    for sign,key in [(-1,"eye_on_image_left"),(1,"eye_on_image_right")]:
        ex,ey,ew,eh = fm[key]
        edge = ex if sign<0 else ex+ew-1
        # Low cheek pad catches the light above the soft jowl.
        shade += .095*np.exp(-((xx-(mx+sign*12))/4.1)**2-((yy-(my-.4))/6.8)**2)
        shade -= .11*np.exp(-((xx-(mx+sign*13))/4.5)**2-((yy-(ny+1))/4.3)**2)
        crease((edge+sign,ey+1),(edge+sign*3,ey+.7),(edge+sign*5,ey-2),.23,1.0)
        for rise in (1.2,4.8):
            crease((edge+sign,ey+2),(edge+sign*3,ey+2+rise*.4),(edge+sign*6,ey+2+rise),.25,.92)
        crease((ex,ey+eh+.4),(ex+ew*.45,ey+eh+5),(ex+ew,ey+eh+.4),.16,.95)
        crease((nx+sign*4,ny-.6),(mx+sign*9,ny+4),(mx+sign*10,my+3),.24,1.15)
        crease((mx+sign*14,ny+3),(mx+sign*16,my+2),(mx+sign*10,my+9),.15,1.65)
        crease((mx+sign*6,my+2),(mx+sign*7,my+5),(mx+sign*6,my+7),.16,.75)
    crease((bx-2,by-1),(bx-2.8,by-3),(bx-3,by-6),.16,.8)
    crease((bx+.7,by-1),(bx+1,by-3),(bx+1.8,by-5),.17,.75)
    crease((mx-4,my-4),(mx-3,my-3),(mx-3,my-2),.18,.7)
    crease((mx+3,my-4.5),(mx+2.7,my-3),(mx+3,my-2),.16,.65)
    crease((mx-4,my+5),(mx,my+7),(mx+4,my+4.8),.14,.92)
    for x,y,r in [(10,47,.9),(13,46,.7),(15,50,1),(41,49,1.1),(44,47,.7),(37,23,.8),(18,26,.65)]:
        shade -= .17*np.exp(-((xx-x)**2+(yy-y)**2)/r**2)
    crop = np.asarray(img.crop((hx,hy,hx+w,hy+h)))
    shade = np.clip(shade,-.25,.1)
    img.paste(Image.fromarray(np.clip(crop*(1+shade[:,:,None]),0,255).astype("uint8")),(hx,hy))


def main():
    base = Image.open(ROOT/"texture_base.png").convert("RGB")
    large = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name in ("torso","uparm_L","forearm_L","hips","thigh_L","shin_L","foot_L","hand_L"):
        x,y,w,h = PARTS[name]["rect"]
        tile = hand(w,h) if name=="hand_L" else clothing(name,w,h)
        large.paste(tile,(x*S,y*S))
    img = large.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert("RGB")
    img = paint_head(ROOT,img,skin=SKIN,hair="#a8a4a0",iris="#526777",brow="#72665d",
                     lips="#bc9386",brow_tilt=-.15,smile=.56,contrast=1.33,
                     eye_open=.87,socket_depth=1.13,lash=.74,brow_weight=1.2,
                     hairline=.15,fringe=0,blush=.10)
    # Restore the glint on each horn button after palette reduction.
    x,y,w,h = PARTS["torso"]["rect"]
    for row in (17,27,37,47,57):
        img.putpixel((x+w//4-1,y+row-1),(214,181,151))
    # Shallow neck creases fade before reaching the back seam.
    x,y,w,h = PARTS["neck"]["rect"]
    neck = np.asarray(img.crop((x,y,x+w,y+h))).astype(float)
    row,col = np.mgrid[:h,:w]
    u = (col-(w-1)/2)/(w/2)
    relief = np.ones((h,w))
    for height,depth in [(6.6,.16),(10.8,.12)]:
        distance = row-height+3.8*u**2+.42*u
        fade = np.exp(-(u/.69)**4)
        relief += depth*fade*(.3*np.exp(-((distance-.95)/.85)**2)
                              -np.exp(-(distance/.85)**2))
    img.paste(Image.fromarray((neck*relief[:,:,None]).astype("uint8")),(x,y))
    age_face(img)
    for p in PARTS.values():
        if p["uv"]=="tube" and not p["shares"]:
            x,y,w,h = p["rect"]
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    # Keep the sampled perimeter identical even where an antialiased lip
    # reaches the last texel of this 16 by 9 animation patch.
    frames = LAYOUT["mouth_anim"]["frames"]
    cx,cy,w,h = frames["closed"]
    for name,(fx,fy,_,_) in frames.items():
        if name == "closed":
            continue
        for l,t,r,b in [(0,0,w,1),(0,h-1,w,h),(0,1,1,h-1),(w-1,1,w,h-1)]:
            img.paste(img.crop((cx+l,cy+t,cx+r,cy+b)),(fx+l,fy+t))
    sync_mouth_frames(ROOT,img).save(ROOT/"texture.png")


if __name__ == "__main__":
    main()

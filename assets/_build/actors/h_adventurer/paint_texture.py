"""Paint the adventurer atlas in native UV coordinates, supersampled fourfold."""
import json
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
layout = json.loads((MODEL_DIR / "islands.json").read_text())
islands = {e["part"]: e for e in layout["islands"] if not e["shares"]}
base = Image.open(MODEL_DIR / "texture_base.png").convert("RGB")
atlas = base.resize((base.width*S, base.height*S), Image.Resampling.NEAREST)


def rgb_image(values):
    return Image.fromarray(np.clip(values, 0, 255).astype(np.uint8))


def material(fn, w, h, color, **kwargs):
    tile = Image.new("RGB", (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, tile, big=S, **kwargs)


def line(tile, points, color, width=1):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x, y in points],
                              fill=color, width=max(1, round(width*S)), joint="curve")


def coords(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x+.5)/S, (y+.5)/S


def torso(w, h, color):
    panels = []
    for back in (False, True):
        pw = w//2
        x, y = coords(pw, h)
        tile = material(folds, pw, h, color, seed=12 if back else 9, n=6,
                        direction=68 if back else 116, strength=1.5)
        gain = 1 - .32*np.exp(-((x-16)/3.2)**2-((y-25)/21)**2) if back else (
            1 - .18*np.exp(-((y-24)/4)**2)*np.exp(-((x-16)/12)**2))
        tile = rgb_image(np.asarray(tile)*gain[..., None])
        if not back:
            # Two folded linen points above a deep laced opening.
            draw = ImageDraw.Draw(tile)
            for points, fill in [
                ([(8,-1),(25,-1),(16.6,21)], "#43291f"),
                ([(8,-1),(16.6,3),(13,8)], "#d1bd90"),
                ([(16.6,3),(25,-1),(20,8)], "#aa9775")]:
                draw.polygon([(int(a*S),int(b*S)) for a,b in points], fill)
            for top in (6,10,14):
                r = (21-top)*.41
                for sign in (-1,1):
                    lace = [(16.5+sign*r,top),(16.5-sign*(r-1.5),top+3.6)]
                    line(tile, lace, "#30211c", 1.65)
                    line(tile, lace, "#d6ba89", .9)
        line(tile, [(0,55),(pw,55)], "#48251f", 3)
        for a in range(1,pw,4):
            line(tile, [(a,54.4),(a+1.8,54.1)], "#b37654", .65)
        # Both projections meet around the right shoulder and opposite waist.
        front_x = pw-x if back else x
        dist = front_x-(6.2 + .49*y)
        strap = np.asarray(material(leather,pw,h,"#684629",seed=21),float)
        edge = np.abs(dist)
        a = np.asarray(tile,dtype=float)*(1-.28*np.exp(-((dist-2.7)/1.6)**2))[...,None]
        strap *= (1+.33*np.exp(-((dist+1.75)/.42)**2)-.39*np.exp(-((dist-1.85)/.55)**2))[...,None]
        panels.append(rgb_image(np.where((edge<2.6)[...,None],strap,a)))
    tile = Image.new("RGB",(w*S,h*S))
    for i,panel in enumerate(panels):
        tile.paste(panel,(i*panel.width,0))
    return tile


def skirt(w,h,color):
    tile = material(folds,w,h,color,n=6,seed=18,direction=85,strength=1.55)
    tile.paste(material(leather,w,8,"#64432c",seed=8),(0,0))
    line(tile,[(0,7.8),(w,7.8)],"#38251c",1)
    line(tile,[(0,1),(w,1)],"#986d47",.65)
    buckle = [(27,1.4),(34,1.4),(34,6.8),(27,6.8),(27,1.4)]
    line(tile,buckle,"#38251a",2.5)
    line(tile,buckle,"#ac8d51",1.4)
    line(tile,[(28,1.4),(32,1.4)],"#d4be87",.8)
    line(tile,[(31,4),(34.5,4)],"#c5a667",1)
    a=np.array(tile,dtype=float)
    a[42*S:] *= .61
    tile=rgb_image(a)
    for i in range(-2,w,5):
        line(tile,[(i,45),(i+1.8,43.7),(i+3.5,45)],"#99664c",.8)
    return tile


def shield(w,h,color):
    x,y=coords(w,h)
    dx,dy=(x-w/2)/23,(y-h/2)/23.65
    angle=np.arctan2(dy,dx)
    radius=np.hypot(dx,dy)
    sector=2*math.pi/10
    # Distance to the actual ten-sided rim, including its horizontal upper facet.
    r=radius*np.cos((angle % sector)-sector/2)/math.cos(sector/2)
    board=np.floor((angle+.14)/sector)
    along=radius*23
    across=along*np.sin((angle+.14)%sector-sector/2)
    phase=across*3.5+.65*np.sin(along*.31+board)+board*2
    grain=.065*np.sin(phase)+.04*np.sin(2.3*phase+.15*along)
    # Uneven, tapering grain follows the length of each split board.
    knot=across-1.3*np.sin(along*.22+board)
    grain-=.16*np.exp(-((knot-.65)/.36)**2-((along-14-2*np.sin(board))/5)**2)
    joint=along*np.sin(np.minimum((angle+.14)%sector,sector-(angle+.14)%sector))
    light=1.02-.19*dy-.11*dx-.20*radius**2+.075*np.sin(board*8.5)+grain
    light-=.36*np.exp(-(joint/.37)**2)+.23*np.exp(-((r-.84)/.045)**2)
    wood=np.array([138,106,64])*light[...,None]
    iron=np.asarray(material(metal,w,h,"#92948d",seed=16),float)
    rim=(.85-.32*dy-.16*dx+.30*np.exp(-((r-.94)/.027)**2))
    surface=np.where((r>.86)[...,None],iron*.27+np.array([82,83,79])*rim[...,None],wood)
    boss=radius/.235
    dome=.43+.64*np.sqrt(np.clip(1-boss**2,0,1))-.42*dy/.235-.24*dx/.235
    surface=np.where((boss<1.16)[...,None],iron*.26+27,surface)
    surface=np.where((boss<1)[...,None],iron*.17+np.array([123,124,116])*dome[...,None],surface)
    tile=rgb_image(surface)
    for i in range(10):
        theta=(i+.5)*sector
        cx=w/2+20.1*math.cos(theta)
        cy=h/2+20.6*math.sin(theta)
        line(tile,[(cx,cy-.4),(cx+.3,cy+.6)],"#323431",2)
        line(tile,[(cx-.3,cy-.45),(cx+.25,cy-.45)],"#c3bda7",1)
    for a,b in [((6,21),(11,18)),((9,21),(12,19)),((29,35),(32,31)),((32,12),(35,10))]:
        line(tile,[a,b],"#b29973",.65)
    return tile


def limb(name,w,h,color):
    if name in ("hips","thigh_L","uparm_L","headband"):
        tile=material(folds,w,h,color,n=3 if name!="hips" else 2,
                      seed={"hips":1,"thigh_L":13,"uparm_L":29,"headband":5}[name],
                      direction=15 if name=="headband" else 67,
                      strength=1.65 if name=="uparm_L" else 1.35)
        if name=="headband":
            x,y=coords(w,h)
            edge=np.minimum(y,h-y)
            tile=rgb_image(np.asarray(tile)*(.64+.36*np.minimum(edge/2,1))[...,None])
        return tile
    tile=material(leather,w,h,color,seed=7)
    if name=="shin_L":
        tile.paste(material(leather,w,18,"#a27c52",seed=3,worn=.2),(0,0))
        line(tile,[(0,17),(w,17)],"#573c29",1.5)
        line(tile,[(0,15.9),(w,15.9)],"#ac855e",.8)
        for ax,ay,bx,by in [(5,38,19,40),(13,43,26,39),(9,32,17,34)]:
            line(tile,[(ax,ay),(bx,by)],"#53351f",1.2)
            line(tile,[(ax+1,ay+.9),(bx,by+.8)],"#956f4b",.8)
    elif name=="foot_L":
        line(tile,[(0,9),(15,8.6),(w,9)],"#a17c57",1)
        line(tile,[(0,10.5),(15,10),(w,10.5)],"#392d24",2.6)
    elif name=="forearm_L":
        line(tile,[(7,1),(8,20)],"#33271e",3)
        for yy in (3,8,13):
            for sign in (-1,1):
                line(tile,[(7.5-2*sign,yy),(7.5+2*sign,yy+3.5)],"#bb9970",.95)
        tile.paste(material(leather,w,4,"#80593b",seed=20),(0,20*S))
        line(tile,[(0,24),(w,24)],"#37261c",1)
    elif name=="hand_L":
        x,y=coords(w,h)
        gain=np.ones_like(x)
        for i,cx in enumerate([3.5,6.5,9.4,12]):
            gain+=.42*np.exp(-((x-cx)/1.2)**2-((y-13-i*.35)/2.4)**2)
        tile=rgb_image(np.asarray(tile)*gain[...,None])
        for cx in (5,8,10.8):
            line(tile,[(cx,15),(cx-.25,19),(cx-.65,24)],"#32241c",.9)
    elif name=="sword":
        # Side projection packs the grip and crossguard into the first three texels.
        steel=material(metal,w,h,"#acaca2",seed=2)
        tile.paste(steel.crop((0,12*S,w*S,h*S)),(0,12*S))
        line(tile,[(1,2),(9,13)],"#ae8357",.65)
        line(tile,[(0,0),(2,2)],"#352921",2.2)
        line(tile,[(.2,1),(1,.35)],"#97775a",.7)
        line(tile,[(1.4,3.1),(3.6,1.6)],"#aeb0a5",1.25)
    return tile


def main():
    for name,e in islands.items():
        if name in ("head","neck","hair","mouth"):
            continue
        x,y,w,h=e["rect"]
        painter={"torso":torso,"tunic":skirt,"shield":shield}.get(name)
        tile=painter(w,h,e["color"]) if painter else limb(name,w,h,e["color"])
        atlas.paste(tile,(x*S,y*S))
    img=atlas.resize(base.size,Image.Resampling.LANCZOS)
    img=img.quantize(colors=256,dither=Image.Dither.NONE).convert("RGB")
    # Restore matched tube edge texels after the atlas-wide reconstruction filter.
    for e in islands.values():
        if e["uv"]=="tube":
            x,y,w,h=e["rect"]
            img.paste(img.crop((x+1,y,x+2,y+h)),(x,y))
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    # Pick out the top lip of the brass frame and two worn rim fasteners at 1x.
    x,y,_,_=islands["tunic"]["rect"]
    img.putpixel((x+28,y+1),(207,184,131))
    x,y,_,_=islands["shield"]["rect"]
    for theta in (-math.pi/2,-math.pi/2-math.tau/10):
        img.putpixel((x+int(23.5+20.1*math.cos(theta)),
                      y+int(23+20.6*math.sin(theta))), (176,173,154))
    # Preserve unused atlas space exactly, including the gutters between islands.
    covered=Image.new("1",base.size)
    mask=ImageDraw.Draw(covered)
    for e in islands.values():
        x,y,w,h=e["rect"]
        mask.rectangle((x,y,x+w-1,y+h-1),fill=1)
    img=Image.composite(img,base,covered)
    img=paint_head(MODEL_DIR,img,skin="#c99470",iris="#4a5030",hair="#5a3420",
                   brow_tilt=.2,brow_weight=1.5,smile=.5,contrast=1.0,hairline=.16,fringe=5)
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/"texture.png")


if __name__=="__main__":
    main()



"""Repaint the maid headband donor's RGB atlas using the exported UV layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageDraw
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#e0a88a"
LACE = np.array([232, 228, 220])
LAYOUT = json.loads((MODEL_DIR / "islands.json").read_text())


def material(w, h, color, fn=folds, **params):
    tile = Image.new("RGB", (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, tile, big=S, **params)


def shade(tile, factor):
    return Image.fromarray(np.clip(np.asarray(tile) * factor[..., None], 0, 255).astype("uint8"))


def grid(tile):
    y, x = np.indices((tile.height, tile.width))
    return (x+.5)/S, (y+.5)/S


def stroke(tile, points, color, width):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x, y in points],
                              fill=color, width=max(1, round(width*S)), joint="curve")


def bodice(w, h, color):
    halves = []
    for back in (False, True):
        tile = material(w//2, h, color, seed=12 if back else 8, n=6,
                        direction=72 if back else 106, strength=1.05)
        x, y = grid(tile)
        u = x/(w/2)-.5
        if back:
            hollow = .19*np.exp(-(u/.10)**2-((y-30)/22)**2)
        else:
            hollow = .19*np.exp(-((abs(u)-.18)/.16)**2-((y-27)/4.8)**2)
        neck_y = 1.2+(2 if back else 4.8)*np.exp(-(u/.21)**2)
        tile = shade(tile, 1-hollow-.27*np.exp(-((y-neck_y)/.9)**2)
                     -.21*np.exp(-((y-61.6)/.8)**2))
        halves.append(tile)
    joined = Image.new("RGB", (w*S, h*S))
    joined.paste(halves[0])
    joined.paste(halves[1], (w*S//2, 0))
    return joined


def hand(w, h):
    tile = Image.new("RGB", (w*S, h*S), SKIN)
    x, y = grid(tile)
    light = .70+.32*np.exp(-((x-8)/7)**2-((y-12)/19)**2)
    light -= .13*np.exp(-((y-1)/2.4)**2)
    for k in range(4):
        center = 4.0+3*k+.06*(23-y)
        light += .065*np.exp(-((x-center)/1.0)**2-((y-16)/1.4)**2)
        light += .08*np.exp(-((x-center)/.75)**2-((y-23.8)/1.1)**2)
        if k<3:
            light -= .23*np.exp(-((x-center-1.45)/.56)**2)/(1+np.exp(16.8-y))
    return shade(tile, light**1.16)


def headband(entry):
    x, y, w, h = entry["rect"]
    tile = material(w, h, "#e8e4dc", seed=5, n=2, strength=.15, round_=.10, drop=.07)
    for start in range(0,h,3):
        stroke(tile, [(5,start), (5,start+1.65)], "#aaa8a2", .65)

    # The tube occupies the whole rect. Its last sixteen quads are the two
    # sides of the projecting frill. Average corresponding front/back UVs.
    panels = np.asarray(entry["polys"][-16:])
    aligned = []
    for i, (front, back) in enumerate(zip(panels[:8], panels[8:])):
        # Exported faces can have different starting vertices on either side.
        nearest = np.linalg.norm(front[:,None]-back[None,:],axis=2).argmin(axis=1)
        quad = (front+back[nearest])/2 - [x,y]
        aligned.append(quad if i in (0,7) else quad[[0,3,2,1]])
    panels = aligned
    lace = material(40, 8, "#e8e4dc", n=10, seed=21, round_=0,
                    drop=.13, strength=1.45, direction=90, spread=13)
    u, v = grid(lace)
    phase = (u % 10)/10
    arc = 2.25-1.65*np.sin(np.pi*phase)
    value = np.asarray(lace)[:,:,0].astype(float)/232
    value = np.clip(value,.68,1.04)
    value -= .36*np.exp(-((v-arc)/1.0)**2)
    hole = ((phase-.5)/.20)**2+((v-4.1)/1.18)**2
    value -= .46*np.exp(-hole**2)
    lace = Image.fromarray(np.uint8(np.clip(value[...,None]*LACE,0,255)))
    # Rasterize two UV triangles per panel, sampling the flat lace pattern.
    tx, ty = grid(tile)
    pixels = np.asarray(tile).copy()
    for i, panel in enumerate(panels):
        src = np.array([[i*5,8], [(i+1)*5,8], [(i+1)*5,0], [i*5,0]])
        for tri in ([0,1,2], [0,2,3]):
            a,b,c = panel[tri]
            basis = np.column_stack((b-a,c-a))
            s,t = np.linalg.solve(basis,np.stack((tx-a[0],ty-a[1])).reshape(2,-1)).reshape(2,*tx.shape)
            mask = (s>=0)&(t>=0)&(s+t<=1)
            p,q,r = src[tri]
            uv = (p+s[mask,None]*(q-p)+t[mask,None]*(r-p))*S
            ix, iy = np.clip(uv.astype(int),0,[lace.width-1,lace.height-1]).T
            pixels[mask] = np.asarray(lace)[iy,ix]
    # Preserve a single warm-white hue for all game tints.
    return Image.fromarray(np.uint8(np.clip(pixels[:,:,:1]/232*LACE,0,255)))


def paint():
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    atlas = base.resize((base.width*S, base.height*S), Image.Resampling.NEAREST)
    tiles = []
    for index, e in enumerate(LAYOUT["islands"]):
        part, color = e["part"], e["color"]
        if e["shares"] or part in {"head","hair","neck","ears","mouth"}:
            continue
        x,y,w,h = e["rect"]
        if part == "hat":
            tile = headband(e)
        elif part == "hand_L":
            tile = hand(w,h)
        elif part == "torso":
            tile = bodice(w,h,color)
        elif part == "foot_L":
            tile = material(w,h,color,leather,seed=14)
            _, yy = grid(tile)
            tile = shade(tile, 1-.50/(1+np.exp(-(yy-9.7)*3)))
            stroke(tile, [(0,9.8),(20,9.8),(40,9.5)],"#655044",.65)
        else:
            sleeve = "arm" in part
            tile = material(w,h,color,seed=index+8,n=3 if sleeve else 5,
                            direction=66 if sleeve else 102,strength=1.4)
            if part=="forearm_L":
                _, yy = grid(tile)
                tile = shade(tile,1-.28*np.exp(-((yy-28.7)/.65)**2))
        atlas.paste(tile,(x*S,y*S))
        tiles.append((e,tile))
    small = atlas.resize(base.size,Image.Resampling.LANCZOS)
    occupied = Image.new("1",base.size)
    for island in LAYOUT["islands"]:
        x,y,w,h = island["rect"]
        occupied.paste(1,(x,y,x+w,y+h))
    small = Image.composite(small,base,occupied)
    # Isolated filtering prevents adjacent skin or black gutters bleeding
    # into the narrow white band, sleeves and other packed rectangles.
    for e,tile in tiles:
        x,y,w,h = e["rect"]
        cut = tile.resize((w,h),Image.Resampling.LANCZOS)
        if e["uv"]=="tube":
            edges = Image.blend(cut.crop((0,0,1,h)),cut.crop((w-1,0,w,h)),.5)
            cut.paste(edges,(0,0))
            cut.paste(edges,(w-1,0))
        small.paste(cut,(x,y))
    # Reserve 32 values for lace so small grey eyelets survive palette reduction.
    hat = next(e for e in LAYOUT["islands"] if e["part"]=="hat")
    x,y,w,h = hat["rect"]
    red = np.asarray(small.crop((x,y,x+w,y+h)))[:,:,0].astype(float)
    levels = np.linspace(95,247,32)
    tone = levels[np.abs(red[...,None]-levels).argmin(axis=2)]
    tinted = Image.fromarray(np.rint(tone[...,None]*LACE/232).astype("uint8"))
    small = small.quantize(colors=224,dither=Image.Dither.NONE).convert("RGB")
    small.paste(tinted,(x,y))
    result = paint_head(MODEL_DIR,small,skin=SKIN,iris="#59402e",hair="#3a2a22",
                        smile=.78,brow_tilt=-.08,lash=1.12,contrast=1.0,
                        hairline=.15,fringe=5)
    result.save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    paint()




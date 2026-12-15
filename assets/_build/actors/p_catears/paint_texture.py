"""Repaint the p_catears atlas from its UV layout. Run with Python and Pillow/numpy."""
import json
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#e0a88a"
HAIR = "#6a3a22"


def toned(color, value, powers=(1, 1, 1)):
    rgb = ImageColor.getrgb(color) * np.maximum(.1, value[..., None]) ** powers
    return Image.fromarray(np.clip(rgb, 0, 255).astype("uint8"))


def coordinates(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x+.5)/S, (y+.5)/S


def stitch(tile, points, colour, width=.6):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x, y in points],
                              fill=colour, width=max(1, round(width*S)), joint="curve")


def cloth(name, w, h, color):
    x, y = coordinates(w, h)
    tile = Image.new("RGB", (w*S, h*S))
    if name == "torso":
        for side, seed in enumerate((24, 31)):
            pw = w//2
            on_canvas(folds, side*pw, 0, pw, h, color, tile, seed=seed,
                      n=5, direction=69+side*36, spread=31, strength=.85, round_=.32, drop=.25)
        u = (x % pw - pw/2)/(pw/2)
        back = x >= pw
        collar = (np.where(back, 2., 6.) * (1-(u/.55)**2))
        shade = 1-.32*np.exp(-((y-collar)/1.15)**2) * (abs(u)<.56)
        shade -= .12*back*np.exp(-(u/.19)**2-((y-24)/18)**2)
        shade -= .16*abs(u)**4*np.exp(-((y-15)/10)**2)
        tile = Image.fromarray((np.asarray(tile)*shade[...,None]).astype("uint8"))
    else:
        seed, count, angle = {"hips":(7,2,10), "thigh_L":(9,5,67),
            "shin_L":(15,5,111), "uparm_L":(13,3,73), "forearm_L":(29,3,116)}[name]
        on_canvas(folds, 0, 0, w, h, color, tile, seed=seed, n=count,
                  direction=angle, spread=27, strength=.95)
    if name in ("torso", "forearm_L", "shin_L"):
        # Narrow turned hem inside the last ring.
        a = np.asarray(tile).astype(float)
        a *= (1-.23*np.exp(-((y-h+2.2)/.65)**2))[...,None]
        tile = Image.fromarray(a.astype("uint8"))
    return tile


def ears(w, h, color, inner):
    # UVs place the two tips at the upper outside corners. Work in the
    # left ear's native texel coordinates, then reflect across the sheet.
    half = w//2
    x, y = coordinates(half, h)
    v = y/h
    # The outer wedge has a shoulder halfway down and an angled root.
    if inner:
        near = .5 + .03*y
        far = .5 + 1.27*(y-.5)
        base_y = 7.55 - .25*x
    else:
        near = .55 + .19*np.maximum(0,y-6)
        far = np.interp(y,[.5,4.65,9.2,12],[.5,5.56,9.65,11.8])
        base_y = 11.9 - .28*x
    edge_dist = np.minimum(abs(x-near),abs(x-far))
    rim = np.exp(-(edge_dist/(.72 if inner else 1.15))**2)
    v = np.clip(y/base_y,0,1)
    value = .98-.48*v**2.4 + (.16 if inner else .36)*rim*(1-.6*v)
    tile = toned(color, value)
    rng = random.Random(63 if inner else 37)
    for i in range(4 if inner else 42):
        sy = rng.uniform(1,h+2)
        sx = rng.uniform(.1,half) if not inner else (.96*sy if i%2 else .85)
        length = rng.uniform(1.2,1.8) if inner else rng.uniform(2.6,4.4)
        tint = rng.uniform(1.14,1.24) if inner else rng.uniform(.70,1.35)
        ink = tuple(min(255,int(c*tint*(1-.2*sy/h))) for c in ImageColor.getrgb(color))
        stitch(tile, [(sx,sy),(sx-.48*length,sy-length)], ink, .65)
    if not inner:
        # A few tapered guard hairs along each contour survive the 1x reduction.
        for y0, x0, dx in [(4,1.1,-.6),(7,1.55,-.75),(10,2.3,-.9),
                           (5,5.2,-2.3),(7.7,7.1,-2.1),(9.1,8.1,-1.7)]:
            stitch(tile,[(x0,y0),(x0+dx,y0-2.8)],"#98603e",.78)
    both = Image.new("RGB",(w*S,h*S))
    both.paste(tile,(0,0))
    both.paste(tile.transpose(Image.FLIP_LEFT_RIGHT),(half*S,0))
    return both


def material(name, w, h, color):
    x, y = coordinates(w, h)
    u, v = x/w, y/h
    if name in ("hat_ears","pink_inner"):
        return ears(w, h, color, name == "pink_inner")
    if name == "hat":
        value = .66+.32*np.sin(np.pi*u)**2+.69*np.exp(-((u-.41)/.105)**2)
        return toned(color, value*(.86+.14*np.sin(np.pi*v)))
    if name == "hand_L":
        value = .93-.26*abs(2*u-1)**2-.18*v**2-.15*np.exp(-(v/.16)**2)
        for k in (.29,.49,.68):
            value -= .20*np.exp(-((u-k-.055*(1-v))/.031)**2)*np.clip((v-.57)*5,0,1)
            value += .08*np.exp(-((u-k+.075)/.07)**2-((v-.58)/.075)**2)
        return toned(SKIN, value,(1,1.22,1.42))
    if name == "foot_L":
        tile = Image.new("RGB",(w*S,h*S))
        on_canvas(leather,0,0,w,h,color,tile,seed=21,worn=.25)
        stitch(tile, [(0,10.4),(12,10.8),(26,10.4),(41,10.4)], "#251b15",1.6)
        stitch(tile, [(0,9.7),(12,10.1),(26,9.7),(41,9.7)], "#574034",.6)
        stitch(tile, [(14,4),(20,6.5),(28,6.6),(34,3.5)], "#31231b",.8)
        return tile
    return cloth(name,w,h,color)


def main():
    layout = json.loads((MODEL_DIR/"islands.json").read_text())
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    assert list(base.size) == layout["texture"]
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    # Disjoint material palettes reserve colours for the small accessories.
    budgets = {"torso":46,"uparm_L":17,"forearm_L":17,"hips":8,"shin_L":22,
               "thigh_L":22,"hand_L":26,"foot_L":17,"hat":10,"hat_ears":24,"pink_inner":17}
    regions = []
    for island in layout["islands"]:
        name = island["part"]
        if name not in budgets or island["shares"]:
            continue
        x,y,w,h = island["rect"]
        tile = material(name,w,h,island["color"])
        canvas.paste(tile,(x*S,y*S))
        regions.append((name,x,y,w,h,island["uv"]))
    atlas = base.copy()
    for name,x,y,w,h,uv in regions:
        # Clip the reduction kernel at each UV boundary to avoid colour bleed.
        local = canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S))
        tile = local.resize((w,h),Image.LANCZOS)
        tile = tile.quantize(colors=budgets[name], dither=Image.NONE).convert("RGB")
        if uv == "tube":
            tile.paste(tile.crop((0,0,1,h)),(w-1,0))
        atlas.paste(tile,(x,y))
    atlas = paint_head(MODEL_DIR,atlas,skin=SKIN,hair=HAIR,iris="#513723",
                       smile=.35,brow_tilt=0,contrast=1,lash=1.04,eye_open=1,
                       blush=.28,hairline=.22,fringe=5)
    atlas.save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()



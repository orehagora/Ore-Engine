"""Paint the footballer's 256 x 128 atlas from its UV layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor, ImageDraw
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / "islands.json").read_text())
parts = {p["part"]: p for p in layout["islands"] if not p["shares"]}
base = Image.open(MODEL_DIR / "texture_base.png").convert("RGB")
S = 4
canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)
green, ivory, skin = "#2a7a5a", "#e0ddd0", "#5a3824"


def material(w, h, colour, fn=folds, **kwargs):
    tile = Image.new("RGB", (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **kwargs)


def coords(w, h):
    v, u = np.mgrid[:h*S, :w*S]
    return (u+.5)/S, (v+.5)/S


def colour_image(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255)))


def tint(tile, mask, colour, light):
    paint = np.array(ImageColor.getrgb(colour)) * np.asarray(light)[..., None]
    return colour_image(np.where(mask[..., None], paint, np.asarray(tile)))


def put(name, tile):
    x, y, w, h = parts[name]["rect"]
    assert tile.size == (w*S, h*S)
    canvas.paste(tile, (x*S, y*S))


def line(tile, points, colour, width):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x,y in points],
                              fill=colour, width=round(width*S), joint="curve")


def bare(w, h, knee=False, overlap=False):
    u, v = coords(w, h)
    u, v = u/w, v/h
    front = np.sin(np.pi*u)**2
    light = .58 + .32*front - .065*v
    light += .14*np.exp(-((u-.44-.09*v)/.17)**2 - ((v-.42)/.44)**2)
    if knee:
        light += .18*np.exp(-((u-.51)/.15)**2 - ((v-.81)/.16)**2)
    if overlap:
        light -= .22*np.exp(-v/.14)
    return colour_image(np.array(ImageColor.getrgb(skin))*light[..., None]**[1,1.22,1.45])


def jersey(back):
    w, h = (47 if back else 46), 59
    tile = material(w,h,green,n=6,seed=18 if back else 34,strength=1.1,drop=.32)
    u,v = coords(w,h)
    # Follow the projected outside edges through shoulder, ribs, waist and hip.
    edge = np.interp(v,[9,27,47,59],[.5,2.3,6.7,5.4])
    dist = np.minimum(u,w-u)-edge
    shade = np.asarray(tile)[:,:,1]/122
    if back:
        tile = colour_image(np.asarray(tile)*(1-.13*np.exp(-((u-w/2)/2.9)**2-((v-28)/18)**2))[...,None])
    tile = tint(tile,(dist<1.9)&(v>13),ivory,np.clip(shade,.52,.88))
    if back:
        # Single screen-printed numeral with an open tail and a squared counter.
        mask = Image.new("1",tile.size)
        d = ImageDraw.Draw(mask)
        def polygon(points, fill):
            d.polygon([(x*S,y*S) for x,y in points],fill=fill)
        polygon([(17,10),(29,10),(32,13),(32,29),(24,37),(18,37),
                 (18,33),(22,33),(27,28),(27,26),(17,26),(14,23),(14,13)],1)
        polygon([(20,14),(26,14),(27,15),(27,21),(26,22),(20,22),(19,21),(19,15)],0)
        tile = tint(tile,np.asarray(mask),ivory,np.clip(.71+.25*shade,.78,1.0))
    else:
        line(tile,[(15,-1),(23.4,7),(31.5,-1)],"#d9d7c8",1.8)
    return tile


shirt = Image.new("RGB",(93*S,59*S))
shirt.paste(jersey(False))
shirt.paste(jersey(True),(46*S,0))
put("torso",shirt)
u,v = coords(13,16)
collar = material(13,16,green,n=2,seed=13,direction=0)
put("collar",tint(collar,v<7,ivory,.68+.30*np.sin(np.pi*u/13)**2))

hips = material(55,35,ivory,n=6,seed=7,strength=1.65,round_=.4)
u,v = coords(55,35)
hips = tint(hips,(abs(u-10.6)<1.6)|(abs(u-37.6)<1.6),green,np.asarray(hips)[:,:,1]/225)
# The shirt overlaps the top of the waistband. Let the cord ends hang below it.
for points in [[(23,4),(24,8),(22,15)],[(25,4),(24,8),(26,13)]]:
    line(hips,points,"#756e62",1.6)
    line(hips,[(x-.35,y-.3) for x,y in points],"#dbd7c5",.8)
put("hips",hips)

leg = material(61,51,ivory,n=5,seed=41,strength=1.7)
u,v = coords(61,51)
leg = tint(leg,abs(u-40.5)<2,green,np.asarray(leg)[:,:,1]/225)
leg = colour_image(np.asarray(leg)*np.where(v>=25,.67,1)[...,None])
leg.paste(bare(61,24,knee=True,overlap=True),(0,27*S))
put("thigh_L",leg)

sleeve = material(40,37,green,n=3,direction=68,seed=31)
u,v = coords(40,37)
sleeve = tint(sleeve,v>=24,ivory,.60+.38*np.sin(np.pi*u/40)**2)
sleeve.paste(bare(40,12,overlap=True),(0,round(25.5*S)))
put("uparm_L",sleeve)
u,v = coords(31,28)
arm = bare(31,28)
put("forearm_L",tint(arm,v>=25,ivory,.62+.36*np.sin(np.pi*u/31)**2))

hand = bare(16,26)
for x in (4.8,8,11.3):
    line(hand,[(x+1,14),(x,19),(x-.6,25)],"#352015",.9)
for x in (3.4,6.7,10,13):
    line(hand,[(x,13.7),(x+1,13.1)],"#714b34",1.2)
put("hand_L",hand)

sock = material(46,55,green,n=3,seed=20,direction=16,strength=.62)
knit = material(46,55,green,weave,cell=3,seed=19)
u,v = coords(46,55)
pad = np.exp(-((u-23)/11)**4-((v-28)/18)**4)
light = .74 + .39*np.sin(np.pi*u/46)**2 - .22*v/55
sock = colour_image((np.asarray(sock)*.77+np.asarray(knit)*.23)*(1-pad[...,None]*.83)
                    + np.array(ImageColor.getrgb(green))*light[...,None]*pad[...,None]*.83)
sock = tint(sock,v<5,ivory,.60+.38*np.sin(np.pi*u/46)**2)
put("shin_L",sock)

boot = material(44,11,"#29272a",leather,seed=14)
line(boot,[(7,7.6),(14,7.4),(23,6.5),(32,4.6),(36,3.4)],"#b6b4a9",1.35)
line(boot,[(0,9.1),(12,9.4),(28,8.8),(44,8.6)],"#565250",.8)
for x in (4,10,16,29,37,41):
    line(boot,[(x,9.5),(x-.35,11)],"#89847a",1.7)
put("foot_L",boot)
put("hairband",material(16,4,ivory,n=2,seed=10,direction=0,strength=.3))

img = canvas.resize(base.size,Image.LANCZOS)
# Adjacent atlas rectangles have no gutters. Filter each border in isolation.
for p in parts.values():
    x,y,w,h = p["rect"]
    box = (x,y,x+w,y+h)
    tile = canvas.crop(tuple(n*S for n in box)).resize((w,h),Image.LANCZOS)
    if p["uv"] == "tube":
        tile.paste(tile.crop((0,0,1,h)),(w-1,0))
    img.paste(tile,(x,y))
img = img.quantize(colors=256,dither=Image.NONE).convert("RGB")
def box(rect):
    x,y,w,h = rect
    return x,y,x+w,y+h

band_box = box(parts["hairband"]["rect"])
band = img.crop(band_box)
img = paint_head(MODEL_DIR,img,skin=skin,iris="#2a1a10",hair="#141010",
                 brow_tilt=.1,smile=1,grin=.5,contrast=1.1,lash=.8,fringe=0)
# The face helper treats every part named hair* as hair, including the elastic.
img.paste(band,band_box)
# Catch overhead light on the extruded twist tips, retaining the kit strand coat.
hair_box = box(parts["hair"]["rect"])
hair = np.asarray(img.crop(hair_box)).astype(float)
yy,xx = np.mgrid[:hair.shape[0],:hair.shape[1]]
for tx,ty in [(10.4,5),(30.1,5),(49.9,5),(69.6,5),(43.9,10.3),
              (69.6,10.9),(49.9,10.9),(10.4,10.9),(30.1,10.9)]:
    glow = np.exp(-((xx+.5-tx+.28*(yy+.5-ty))/1.45)**2-((yy+.5-ty)/1.85)**2)
    hair += glow[...,None]*[32,28,23]
hair[:,-1] = hair[:,0]
img.paste(colour_image(hair),hair_box)
mouth = layout["mouth_anim"]
assert img.crop(box(mouth["target"])).tobytes() == img.crop(box(mouth["frames"]["closed"])).tobytes()
img.save(MODEL_DIR / "texture.png")

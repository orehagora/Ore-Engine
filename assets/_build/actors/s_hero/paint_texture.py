"""Paint the s_hero atlas from its UV manifest. Run with Python and Pillow/numpy."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
BLUE, RED = '#2a4a8a', '#a82a2a'
seam_masks = {}
manifest = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in manifest['islands'] if not p.get('shares')}
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)


def gauss(distance):
    return np.exp(-distance**2)


def material(fn, w, h, colour, **kw):
    tile = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **kw)


def coords(tile):
    y, x = np.indices((tile.height, tile.width))
    return x/(tile.width-1), y/(tile.height-1)


def tone(tile, light):
    colour = np.asarray(tile, dtype=float)
    # Pale, slightly desaturated planes face the overhead light.
    rgb = colour * light[..., None] + np.maximum(0, light-1)[..., None]*[27, 24, 12]
    return Image.fromarray(np.uint8(np.clip(rgb, 0, 255)))


def body(w, h):
    sides = []
    masks = []
    for back in (False, True):
        tile = material(folds, w//2, h, BLUE, seed=13+back, n=4, strength=.42, round_=.24)
        x, y = coords(tile)
        a = abs(2*x-1)
        light = .87 - .16*a**2 - .14*y
        if back:
            light += .45*gauss((a-.36+.26*y)/.25)*gauss((y-.31)/.37)
            light -= .24*gauss(a/.08)*gauss((y-.48)/.42)
        else:
            # Clavicle, broad pectoral shelf and its cast shadow.
            shelf = .46 - .12*a**2 - .045*gauss(a/.16)
            chest = gauss((a-.45)/.47)
            light += .47*chest*gauss((y-shelf+.14)/.13)
            light -= .40*chest*gauss((y-shelf)/.041)
            light += .26*gauss((y-.155+.08*a)/.038)*gauss((a-.44)/.34)
            light -= .20*gauss(a/.07)*gauss((y-.35)/.16)
            for height, width in ((.54,.15),(.665,.14),(.80,.12)):
                light += .37*gauss((a-width)/.121)*gauss((y-height+.032*a)/.064)
            light += .30*gauss((a-.65+.34*y)/.11)*gauss((y-.63)/.22)
        # Tapered raised side panels slide around the rib cage.
        panel = .49+.38*gauss((y-.32)/.29)-.08*y
        light -= .30*gauss((a-panel)/.032)
        light += .20*gauss((a-panel+.045)/.032)
        masks.append(np.maximum(gauss((a-panel)/.032), gauss((a-panel+.045)/.032)))
        sides.append(tone(tile, light))
    seam_masks['torso'] = np.hstack(masks)
    out = Image.new('RGB', (w*S,h*S))
    for i, side in enumerate(sides):
        out.paste(side,(i*side.width,0))
    return out


def cape(w,h):
    tile = material(folds,w,h,RED,seed=1,n=6,direction=90,spread=7,strength=1.5,round_=.36,drop=.30)
    x,y = coords(tile)
    # Map the kit's folds from a narrower shoulder span to the full hem.
    u = np.clip(.5+(x-.5)/(.57+.44*y),0,1)
    pixels = np.asarray(tile)
    source_y = np.rint((.40+.26*y)*(tile.height-1)).astype(int)
    warped = pixels[source_y,np.rint(u*(tile.width-1)).astype(int)]
    return tone(Image.fromarray(warped), 1.00-.34*y+.20*gauss((y-.024)/.024)-.16*gauss((y-.98)/.044))


def quiff(w,h):
    tile = Image.new('RGB',(w*S,h*S))
    x,y = coords(tile)
    phase = 2*np.pi*(x+.048*np.sin(np.pi*y)+.014*np.sin(4*np.pi*x+4*y))
    strands = .55*np.cos(7*phase)+.35*np.cos(13*phase+.4)+.16*np.cos(20*phase)
    crest = gauss((y-.51-.09*np.sin(phase))/.23)
    value = 24+9*(1-y)+9*strands+crest*(43+19*strands)-7*y**3
    return Image.fromarray(np.uint8(np.clip(value[...,None]+[5,2,0],0,255)))


def suit_limb(name,w,h):
    seed = {'uparm':9,'forearm':11,'thigh':12,'hips':17}[name]
    tile = material(folds,w,h,BLUE,n=3,seed=seed,strength=.65,direction=70)
    x,y = coords(tile)
    ridge = .48+.11*np.sin(np.pi*y)
    light = .80+.49*gauss((x-ridge)/.17)*gauss((y-.46)/.47)
    light += .26*gauss((x-.32+.05*y)/.10)*gauss((y-.69)/.30)
    if name == 'uparm':
        light += .38*gauss((x-.48)/.27)*gauss((y-.19)/.15)
    if name == 'thigh':
        seam = abs(x-.5)-(.295-.055*np.sin(np.pi*y))
        light -= .29*gauss(seam/.021)
        light += .15*gauss((seam+.029)/.018)
        seam_masks['thigh'] = np.maximum(gauss(seam/.021), gauss((seam+.029)/.018))
    tile = tone(tile,light)
    if name == 'forearm':
        tile.paste(material(leather,w,2,RED,seed=22),(0,(h-2)*S))
    if name == 'hips':
        top = 6
        tile.paste(material(leather,w,5,'#937444',seed=14),(0,top*S))
        left = (w-6)//2
        ImageDraw.Draw(tile).rectangle((left*S,(top-1)*S,(left+6)*S-1,(top+5)*S-1), fill='#493722')
        tile.paste(material(metal,4,4,'#c7a36a',seed=15),((left+1)*S,top*S))
    return tile


def red_leather(name,w,h):
    tile = material(leather,w,h,RED,seed={'hand':4,'shin':6,'foot':7}[name])
    x,y = coords(tile)
    light = .74+.39*gauss((x-.46)/.24)-.10*y
    if name == 'shin':
        edge = .12+.053*gauss((x-.5)/.17)
        light += .29*gauss((y-edge+.032)/.028)-.41*gauss((y-edge)/.025)
        light += .23*gauss((x-.44-.05*y)/.07)*gauss((y-.47)/.34)
    elif name == 'foot':
        light += .22*gauss((x-.26)/.29)*gauss((y-.47)/.31)
        light -= .55*np.clip((y-.76)/.10,0,1)
    else:
        for i in range(4):
            centre = .22+.19*i
            light += .36*gauss((x-centre)/.09)*gauss((y-.53-.021*i)/.065)
            light -= .39*gauss((x-centre-.096+.045*y)/.033)*gauss((y-.84)/.21)
    return tone(tile,light)


for part, data in parts.items():
    x,y,w,h = data['rect']
    name = part.split('_')[0]
    if name in ('torso','cape','quiff'):
        tile = {'torso':body,'cape':cape,'quiff':quiff}[name](w,h)
    elif name in ('uparm','forearm','thigh','hips'):
        tile = suit_limb(name,w,h)
    elif name in ('hand','foot','shin'):
        tile = red_leather(name,w,h)
    else:
        continue
    canvas.paste(tile,(x*S,y*S))

img = canvas.resize(base.size, Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
# Match both samples of each painted tube's rear seam after atlas filtering.
for part in ('quiff','hips','uparm_L','forearm_L','thigh_L','shin_L'):
    x,y,w,h = parts[part]['rect']
    for row in range(y,y+h):
        colour = img.getpixel((x+1,row))
        for column in (x,x+w-1):
            img.putpixel((column,row),colour)
x,y,w,h = parts['hips']['rect']
img.putpixel((x+w//2-2,y+6),(204,179,124))

# Remap the finished paint so every fold, glint and quantised shade comes from
# the original atlas. The knots are luminances in that source painting.
def ramp(value, knots, colours):
    channels = zip(*colours)
    return np.stack([np.interp(value, knots, channel) for channel in channels], axis=-1)


def charcoal(value):
    return ramp(value, (0, 48, 100), [(5, 5, 8), (58, 58, 66), (112, 113, 120)])


for part, data in parts.items():
    name = part.split('_')[0]
    if name not in ('torso', 'uparm', 'forearm', 'hips', 'thigh', 'cape', 'hand', 'shin', 'foot'):
        continue
    x, y, w, h = data['rect']
    value = np.asarray(img.crop((x, y, x+w, y+h))) @ [.2126, .7152, .0722]
    if name == 'cape':
        colour = ramp(value, (0, 24, 42, 100),
                      [(37, 11, 7), (104, 44, 23), (168, 96, 42), (205, 141, 88)])
    elif name in ('hand', 'shin', 'foot'):
        colour = charcoal(value)
    else:
        knots = (0, 52, 100)
        colour = ramp(value, knots, [(3, 12, 17), (42, 90, 88), (133, 177, 177)])
        if name in seam_masks:
            coverage = seam_masks[name].reshape(h, S, w, S).mean(axis=(1, 3))[..., None]
            slate = ramp(value, knots, [(5, 12, 17), (43, 57, 65), (95, 117, 128)])
            colour += coverage * (slate - colour)
        if name == 'forearm':
            colour[-2:] = charcoal(value[-2:])
        if name == 'hips':
            colour[6:11] = ramp(value[6:11], (0, 95, 190),
                                [(24, 26, 30), (136, 138, 140), (196, 197, 197)])
            left = (w-6)//2
            buckle = np.s_[5:11, left:left+6]
            colour[buckle] = ramp(value[buckle], (0, 95, 190),
                                  [(12, 14, 17), (48, 51, 56), (96, 100, 105)])
    img.paste(Image.fromarray(np.rint(colour).astype(np.uint8)), (x, y))

img = paint_head(MODEL_DIR,img,skin='#c99470',contrast=1.2,iris='#3a4a6a',hair='#2a2420',
                 brow_tilt=.2,brow_weight=1.4,smile=1,grin=.5,lash=.8,fringe=0)
img.save(MODEL_DIR/'texture.png')



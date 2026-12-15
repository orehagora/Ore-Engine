"""Paint the race driver atlas from its packed island layout."""
import json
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
SKIN = '#c8916c'


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def raster(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255).round()))


def coords(w, h):
    v, u = np.mgrid[:h*S, :w*S]
    return (u + .5)/(w*S), (v + .5)/(h*S)


def helmet(w, h, colour):
    u, v = coords(w, h)
    angle = 2*np.pi*(u - .44)
    facing = (1 + np.cos(angle)) / 2
    diffuse = .52 + .38*facing + .25*(1-v) - .19*v**2
    seam_y = .365 + .07*((u-.5)/.23)**2
    opening = np.clip((.235-abs(u-.5))/.04, 0, 1)
    diffuse -= .26*opening*np.exp(-((v-seam_y)/.018)**2)
    shell = np.minimum(255, diffuse[..., None]*rgb(colour))
    offset = (u-.405)/.125
    distance = offset**2 + ((v-.17-.045*offset)/.12)**2
    gloss = .36*np.exp(-distance*.62) + .47*np.exp(-distance*2.8)
    shell += (251-shell)*gloss[..., None]
    rubber = (14+8*facing+5*(v < 1-1/h))[..., None]
    return raster(np.where((v >= 1-2/h)[..., None], rubber, shell))


def glass(w, h, colour):
    u, v = coords(w, h)
    value = .48 + .6*np.sin(np.pi*u) + .2*(1-v)
    tint = value[..., None]*rgb(colour)
    path = .30 + .16*(u-.25)**2 + .08*(1-u)
    streak = .91*np.exp(-((v-path)/.14)**2-((u-.42)/.36)**4)
    return raster(tint + (rgb('#dce5ef')-tint)*streak[..., None])


def stroke(tile, points, colour, width=1):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x,y in points],
                              fill=colour, width=round(width*S), joint='curve')


def torso(w, h, colour):
    tile = Image.new('RGB', (w*S,h*S))
    for side in range(2):
        on_canvas(folds, side*w//2, 0, w//2, h, colour, tile, seed=5+side,
                  n=6, direction=65, strength=1.45)
    u,v = coords(w,h)
    spine = .24*np.exp(-((u-.75)/.045)**2)*np.sin(np.pi*v)
    tile = raster(np.asarray(tile)*(1-spine[...,None]))
    for offset in (0, 48):
        for side in (-1, 1):
            pts = [(offset+24+side*x,y) for x,y in [(8,1),(13,8),(20,12),(18,24),(15,35),(17,55)]]
            stroke(tile, pts, '#26262e', 1.3)
            stroke(tile, [(x-side*.9,y) for x,y in pts], '#4c4c59', .6)
    stroke(tile, [(24,0),(24,60)], '#1f1f26', 2)
    stroke(tile, [(24.8,3),(24.8,59)], '#50505d', .8)
    stroke(tile, [(24,4),(24,8),(22.8,8)], '#81818c', 1.2)
    for offset in (0,48):
        stroke(tile, [(offset+11,0),(offset+17,4),(offset+24,6),(offset+31,4),(offset+37,0)], '#24242c', 2)
    stroke(tile, [(0,57),(96,57)], '#24242c', 1.5)
    return tile


def hand(w,h):
    u,v = coords(w,h)
    light = .68+.31*np.sin(np.pi*u)-.12*v+.08*np.exp(-((v-.53)/.1)**2)
    for edge in (.28,.52,.76):
        light -= .28*np.exp(-((u-edge-.06*(1-v))/.036)**2)*np.clip((v-.53)*4,0,1)
    return raster(rgb(SKIN)*light[...,None]**np.array([1,1.16,1.26]))


def garment(name,w,h,colour):
    tile = Image.new('RGB',(w*S,h*S))
    if name == 'foot_L':
        on_canvas(leather,0,0,w,h,colour,tile,seed=7)
        stroke(tile, [(0,9.7),(14,10),(28,9.8),(40,9.4)], '#201811', 3)
        stroke(tile, [(0,8.8),(14,9),(28,8.8),(40,8.4)], '#604938', .8)
        stroke(tile, [(12,4),(16,6),(24,6),(31,1)], '#241a14', 1.1)
        return tile
    seed,angle,n = {'hips':(12,12,3),'thigh_L':(17,76,5),'shin_L':(34,105,4),
                    'forearm_L':(19,60,3),'uparm_L':(27,68,3)}[name]
    on_canvas(folds,0,0,w,h,colour,tile,seed=seed,n=n,direction=angle,strength=1.22)
    for x in (.23*w,.77*w):
        stroke(tile, [(x,0),(x+.8,h*.35),(x-.5,h)], '#2c2c33', .8)
    if name == 'forearm_L':
        stroke(tile, [(0,h-1.5),(w,h-1.5)], '#27272e', 1.6)
    return tile


def main():
    data = json.loads((MODEL_DIR/'islands.json').read_text())
    img = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    for entry in data['islands']:
        name, colour = entry['part'], entry['color']
        if entry['shares'] or name in ('head','neck','hair','mouth'):
            continue
        x,y,w,h = entry['rect']
        if name == 'hat':
            tile = helmet(w,h,colour)
        elif name == 'visor':
            tile = glass(w,h,colour)
        elif name == 'torso':
            tile = torso(w,h,colour)
        elif name == 'hand_L':
            tile = hand(w,h)
        elif name == 'hood_hidehair':
            tile = helmet(w,h+2,colour).crop((0,0,w*S,h*S))
        else:
            tile = garment(name,w,h,colour)
        # Isolate the Lanczos kernel at touching island borders.
        small = tile.resize((w,h),Image.LANCZOS)
        if name == 'hat':
            # Treat the gasket edge as a material boundary at native resolution.
            for row, tone in ((h-2,22), (h-1,14)):
                for col in range(w):
                    level = round(tone + 6*np.sin(np.pi*col/(w-1))**2)
                    small.putpixel((col,row),(level,level,level))
        img.paste(small,(x,y))
    # Reserve close lacquer and glass tones even though the visor is tiny.
    crops = []
    for name, count in [('hat',96), ('visor',28)]:
        x,y,w,h = next(e['rect'] for e in data['islands'] if e['part']==name)
        box = (x,y,x+w,y+h)
        crops.append((img.crop(box).quantize(count,dither=Image.NONE).convert('RGB'), (x,y)))
        img.paste((0,0,0),box)
    img = img.quantize(colors=132,dither=Image.NONE).convert('RGB')
    for crop, origin in crops:
        img.paste(crop, origin)
    img = paint_head(str(MODEL_DIR), img, skin=SKIN, iris='#514333', hair='#3a2a1e',
                     brow_tilt=0, smile=0, contrast=1, fringe=2)
    for entry in data['islands']:
        if entry['uv']=='tube' and not entry['shares']:
            x,y,w,h = entry['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()



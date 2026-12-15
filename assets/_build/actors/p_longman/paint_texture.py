"""Paint the p_longman donor atlas from its final UV layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
SKIN = '#d09a74'
HAIR = '#5a4636'
S = 4


def pixels(values):
    return Image.fromarray(np.uint8(np.clip(np.rint(values), 0, 255)))


def garment(part, w, h, color):
    tile = Image.new('RGB', (w*S, h*S))
    y, x = np.mgrid[:h*S, :w*S] / S
    if part == 'torso':
        for start, width, seed in [(0, w//2, 31), (w//2, w-w//2, 18)]:
            on_canvas(folds, start, 0, width, h, color, tile, n=6, seed=seed,
                      direction=68, spread=40, strength=1.35, drop=.31)
        center = np.where(x < w//2, 30.5, 91.5)
        front = x < w//2
        collar = np.where(front, 5.2, 4.2) - .014*(x-center)**2
        shade = np.where(y < collar, .60, 1.) + .13*np.exp(-((y-collar-.6)/.55)**2)
        shade -= .13*np.exp(-((x-91.5)/6)**2 - ((y-29)/24)**2)
    elif part == 'foot_L':
        on_canvas(leather, 0, 0, w, h, color, tile, seed=19)
        shade = np.where(y > h-2, .51, 1.) + .22*np.exp(-((y-h+2.4)/.45)**2)
    else:
        seed, n, angle = {'hips': (8,5,64), 'thigh_L': (16,2,63),
                          'shin_L': (22,2,108), 'uparm_L': (14,3,58),
                          'forearm_L': (32,3,116)}[part]
        on_canvas(folds, 0, 0, w, h, color, tile, seed=seed, n=n,
                  direction=angle, spread=25, strength=1.3)
        shade = np.ones_like(x)
        if part == 'forearm_L':
            shade[y >= 27] = .64
            shade += .16*np.exp(-((y-27.8)/.42)**2)
        if part == 'hips':
            shade *= 1 - .23*np.exp(-(y/4)**2)
    return pixels(np.asarray(tile)*shade[..., None])


def hand(w, h):
    y, x = np.mgrid[:h*S, :w*S] / S
    value = .76 + .25*np.exp(-((x-9)/6)**2) - .10*(y/h)**2
    for finger in (5.5, 9.1, 12.8):
        track = finger - .055*(y-15)
        value -= .39*np.exp(-((x-track)/.60)**2)*np.clip((y-14)/4, 0, 1)
        value += .08*np.exp(-((x-track-1.3)/1.1)**2 - ((y-15)/2)**2)
    return pixels(ImageColor.getrgb(SKIN)*value[..., None]**[1,1.32,1.7])


def bare_scalp(tile):
    # Extend clean forehead skin over the kit's top band and temple sideburns.
    a = np.asarray(tile).astype(float)
    h, w = a.shape[:2]
    for row in range(54):
        blend = min(1, (54-row)/4)
        for col in range(10):
            for edge, step in ((0,1), (w-1,-1)):
                sample = a[row, edge+step*10] * (.83+.017*col)
                i = edge+step*col
                a[row,i] = sample*blend + a[row,i]*(1-blend)
    for row in range(9):
        a[row] = a[9]*(.85+.15*row/9)
    return pixels(a)


def donor_hair(tile, part):
    # Preserve the kit's irregular locks. Shape the light using a single value
    # channel so tinting cannot pick up different hues at roots and tips.
    w, h = tile.size
    u, v = np.meshgrid(np.linspace(0,1,w), np.linspace(0,1,h))
    part_dist = u-part
    value = np.asarray(tile)[:,:,0].astype(float)/90
    value = .94 + 1.65*(value-.84)
    value *= (1-.37*v**2)*(1-.17*np.cos(np.pi*u)**4)
    value += .16*np.exp(-((abs(part_dist)-.043-.035*v)/.026)**2 - (v/.23)**2)
    value -= .32*np.exp(-(part_dist/.018)**2 - (v/.30)**2)
    for strand, length in [(-.31,.31), (-.10,.38), (.066,.32), (.254,.25)]:
        track = strand*(1-.24*np.exp(-v*8))
        value += .53*np.exp(-((part_dist-track)/.009)**2 - ((v-.28)/length)**2)
    value[:, -1] = value[:, 0]
    return pixels(ImageColor.getrgb(HAIR)*np.clip(value,.23,1.8)[...,None])


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    parts = {i['part']: i for i in layout['islands'] if not i['shares']}
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)
    tiles = {}
    for part, info in parts.items():
        if part in ('head', 'mouth', 'hair', 'neck'):
            continue
        x,y,w,h = info['rect']
        tile = hand(w,h) if part == 'hand_L' else garment(part,w,h,info['color'])
        canvas.paste(tile, (x*S,y*S))
        tiles[part] = tile
    img = canvas.resize(base.size, Image.LANCZOS)
    # Filter each painted border in isolation because the atlas has no gutters.
    for part, tile in tiles.items():
        x,y,w,h = parts[part]['rect']
        tile = tile.resize((w,h), Image.LANCZOS)
        if parts[part]['uv'] == 'tube':
            tile.paste(tile.crop((0,0,1,h)), (w-1,0))
        img.paste(tile,(x,y))
    img = img.quantize(colors=256, dither=Image.NONE).convert('RGB')
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#4a3a2a',hair=HAIR,
                     contrast=1.05,brow_tilt=0,brow_weight=1.1,smile=.3,
                     grin=0,lash=.8,hairline=0,fringe=0)
    for part in ('head','hair'):
        x,y,w,h = parts[part]['rect']
        tile = img.crop((x,y,x+w,y+h))
        tile = bare_scalp(tile) if part == 'head' else donor_hair(tile,parts[part]['parting_u'])
        img.paste(tile,(x,y))
    img = sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()


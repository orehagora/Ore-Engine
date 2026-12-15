"""Repaint the p_spacehelm atlas from its original layout at four times native size."""
from pathlib import Path
import json
import sys

import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

S = 4
SKIN = '#e0a88a'


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5)/S, (y + .5)/S


def bitmap(values):
    return Image.fromarray(np.clip(values, 0, 255).astype('uint8'))


def line(tile, points, colour, width):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x, y in points],
                              fill=colour, width=max(1, round(width*S)), joint='curve')


def material(fn, w, h, colour, **params):
    tile = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **params)


def helmet(w, h):
    x, y = grid(w, h)
    u, v = x/w, y/h
    around = .5 - .5*np.cos(2*np.pi*u)
    light = 1.02 - .38*v - .25*(1-around)*(.35+.65*v)
    light += .13*np.exp(-((u-.43)/.17)**2-((v-.25)/.20)**2)
    tile = bitmap(light[..., None] * np.array(ImageColor.getrgb('#d8d6d0')))
    # Fine inset mould lines on the lateral panels.
    for flip in (False, True):
        pts = [(12, 5), (14, 12), (15, 22), (19, 28), (19, 36)]
        pts = [(w-px if flip else px, py) for px, py in pts]
        line(tile, [(px+.6, py) for px, py in pts], '#cbc9c3', .8)
        line(tile, pts, '#888782', .65)
    # The absent side-wall sectors run from local x=27.5 through x=54.5.
    for edge, direction in [(27.5, -1), (54.5, 1)]:
        line(tile, [(edge+direction, 9), (edge+direction, 37)], '#676864', 2.7)
        line(tile, [(edge, 9), (edge, 37)], '#4b4d4a', 1)
    brow = [(26.6,12),(27.5,9),(30,8),(38,7.4),(49,7.6),(53,8.3),(55.4,10),(55.4,12)]
    line(tile, [(px,py-.9) for px,py in brow], '#c8c7c1', 1.1)
    line(tile, brow, '#696a66', 1.9)
    collar_y = 35
    collar = material(metal, w, h-collar_y, '#8a8c90', streak=.39)
    m = np.asarray(collar)*.52 + np.array([138,140,144])*.48
    profile = np.interp(np.arange(collar.height)/S, [0,.9,2,3.2,6.1,7.2,9],
                        [.45,1.37,1.13,.96,1.03,.67,.5])
    tile.paste(bitmap(m*profile[:, None, None]), (0, collar_y*S))
    for cx in (23, 59):
        line(tile, [(cx,37.5),(cx,42.4)], '#444646', 5)
        line(tile, [(cx,38),(cx,40.6)], '#a5a6a4', 3.2)
        line(tile, [(cx-.8,39.4),(cx+.8,39.4)], '#5f6060', .85)
        line(tile, [(cx-1,38),(cx+1,38)], '#d5d5d1', .8)
    return tile


def garment(name, w, h, colour, seed):
    if name == 'torso':
        tile = Image.new('RGB', (S*w,S*h))
        for side in range(2):
            half = material(folds,w//2,h,colour,seed=seed+side,n=6,direction=62,
                            strength=1.04,round_=.28,drop=.22)
            x,y = grid(w//2,h)
            shade = 1-.18*np.exp(-((x-w/4)/8)**2-(y/8)**2)
            if side:
                shade -= .12*np.exp(-((x-w/4)/4)**2-((y-32)/22)**2)
            half = bitmap(np.asarray(half)*shade[...,None])
            line(half, [(0,9),(9,13),(16,15),(31,15),(38,13),(47,9)], '#a09f9b', .8)
            if not side:
                line(half, [(15,1),(17,4),(21,5.8),(26,5.8),(30,4),(32,1)], '#95948f', 1.25)
                line(half, [(23.5,6),(23.5,54)], '#888883', 1)
                line(half, [(24.4,6),(24.4,53)], '#c9c8c3', .7)
            tile.paste(half,(side*w//2*S,0))
        line(tile, [(0,h-3.4),(w,h-3.4)], '#9b9a95', .7)
        return tile
    tile = material(folds,w,h,colour,seed=seed,n=3 if 'arm' in name else 5,
                    direction=59,spread=32,strength=1.08,round_=.3)
    if name == 'hips':
        line(tile, [(0,2),(w,2)], '#969591', 1)
    else:
        line(tile, [(w*.2,0),(w*.22,h*.56),(w*.2,h)], '#92928f', .8)
        if name == 'forearm_L':
            line(tile, [(0,h-1.4),(w,h-1.4)], '#8e8e8a', 1.8)
    return tile


def paint():
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    atlas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    islands = json.loads((ROOT/'islands.json').read_text())['islands']
    tiles = []
    for seed, part in enumerate(islands, 12):
        name, colour = part['part'], part['color']
        if part['shares']:
            continue
        left,top,w,h = part['rect']
        x,y = grid(w,h)
        if name == 'hat':
            tile = helmet(w,h)
        elif name == 'glass':
            # One soft highlight centred along each narrow reflection polygon.
            peaks = np.zeros_like(x)
            for poly in part['polys']:
                pts = np.array(poly)-[left,top]
                middle = pts.mean(axis=0)
                delta = (pts.max(axis=0)-pts.min(axis=0))*.38
                peaks = np.maximum(peaks,np.exp(-((x-middle[0])/delta[0])**2
                                                -((y-middle[1])/delta[1])**2))
            tile = bitmap(np.array([155,185,201])+peaks[...,None]*[85,62,50])
        elif name == 'hand_L':
            light = .98-.25*((x-w*.54)/(w*.58))**2-.14*y/h
            light -= .1*np.exp(-((y-11)/1.4)**2)
            tile = bitmap(np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.25,1.45])
            for px in (4.3,7.1,9.8):
                line(tile, [(px,14),(px-.35,18),(px-.65,22)], '#a66e53', .8)
        elif name == 'foot_L':
            tile = material(leather,w,h,colour,seed=seed)
            line(tile, [(9,4),(12,5.5),(14,8.5)], '#424248', .9)
            line(tile, [(0,9),(11,9.5),(22,9),(w,8.7)], '#79797c', 1)
            line(tile, [(0,10.4),(12,11),(w,10)], '#35353a', 1.9)
        elif name in ('torso','hips','uparm_L','forearm_L','thigh_L','shin_L'):
            tile = garment(name,w,h,colour,seed)
        else:
            continue
        atlas.paste(tile,(left*S,top*S))
        tiles.append((part,tile))
    small = atlas.resize(base.size,Image.LANCZOS)
    # Refilter packed island boundaries in isolation to exclude neighbouring hues.
    for part,tile in tiles:
        left,top,w,h = part['rect']
        patch = tile.resize((w,h),Image.LANCZOS)
        if part['uv'] == 'tube':
            seam = Image.blend(patch.crop((0,0,1,h)),patch.crop((w-1,0,w,h)),.5)
            patch.paste(seam,(0,0))
            patch.paste(seam,(w-1,0))
        small.paste(patch,(left,top))
    # Preserve packed atlas gutters exactly.
    clean = base.copy()
    for part,_ in tiles:
        x,y,w,h = part['rect']
        clean.paste(small.crop((x,y,x+w,y+h)),(x,y))
    # Reserve entries for the tiny glass and skin islands before mapping the sheet.
    palette = list(clean.quantize(colors=216).getpalette()[:216*3])
    for part,tile in tiles:
        if part['part'] in ('glass','hand_L'):
            n = 16 if part['part'] == 'glass' else 24
            palette.extend(tile.quantize(colors=n).getpalette()[:n*3])
    swatches = Image.new('P',(1,1))
    swatches.putpalette(palette)
    img = clean.quantize(palette=swatches,dither=Image.NONE).convert('RGB')
    img = paint_head(ROOT,img,skin=SKIN,iris='#58412d',hair='#5a3a26',smile=.48,
                     brow_tilt=0,contrast=1.0,lash=1.12,hairline=.15,fringe=5)
    img.save(ROOT/'texture.png')


if __name__ == '__main__':
    paint()

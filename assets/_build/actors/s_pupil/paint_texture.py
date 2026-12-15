"""Repaint the complete s_pupil atlas from its UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
NAVY, GREY, WHITE, SKIN = '#2a3a5a', '#55565a', '#d8d8d2', '#d7a07c'
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)


def coords(points):
    return [(round(x*S), round(y*S)) for x, y in points]


def line(im, points, colour, width=1):
    ImageDraw.Draw(im).line(coords(points), fill=colour, width=max(1, round(width*S)), joint='curve')


def polygon(im, points, colour):
    ImageDraw.Draw(im).polygon(coords(points), fill=colour)


def coat(w, h, colour, seed, painter=folds, **kw):
    im = Image.new('RGB', (w*S, h*S))
    return on_canvas(painter, 0, 0, w, h, colour, im, big=S, seed=seed, **kw)


def inset(im, fabric, shape, origin):
    mask = Image.new('L', im.size)
    polygon(mask, shape, 255)
    layer = im.copy()
    layer.paste(fabric, coords([origin])[0])
    im.paste(layer, mask=mask)


def jacket(w, h, skirt):
    half = w//2
    im = coat(half, h, NAVY, 32, n=4 if skirt else 5, direction=72, strength=1.18 if skirt else 1.4)
    back = coat(w-half, h, NAVY, 15, n=4 if skirt else 6, direction=111, strength=1.18 if skirt else 1.45, drop=.30)
    # Cast shadow in the small of the back and the pressed centre seam.
    yy, xx = np.mgrid[:back.height, :back.width] / S
    hollow = np.exp(-((xx-(w-half)/2)/4)**2 - ((yy/h-.69)/.44)**2)
    back = Image.fromarray((np.array(back)*(1-.23*hollow[..., None])).astype('uint8'))
    centre = (w-half)/2
    line(back, [(centre, 0), (centre, h)], '#1a2539', .8)
    if skirt:
        for x, slope in [(4, 1), (25, -1)]:
            flap = [(x, 4), (x+10, 4+slope), (x+9, 8+slope), (x+1, 8)]
            polygon(im, flap, '#1a263c')
            line(im, flap[:2], '#536078', .85)
        opening = [(19.8, 0), (20, 6), (19.3, 12), (17, 18), (24, 18), (21.2, 12)]
        polygon(im, opening, '#161d2a')
        line(im, opening[:4], '#45516a', .7)
    else:
        for panel in (im, back):
            for c, sign in [(0, 1), (44, -1)]:
                line(panel, [(c, 11), (c+sign*5, 7), (c+sign*12, 3)], '#536078', .65)
        inset(im, coat(18, 32, WHITE, 6, strength=1.8, drop=.39),
              [(13, 0), (31, 0), (22.1, 31)], (13, 0))
        tie = coat(6, 28, '#273453', 4, n=2)
        for y in range(-3, 31, 5):
            line(tie, [(0, y+3), (6, y)], '#b29b65', 1.35)
        inset(im, tie, [(21, 0), (23, 0), (24.4, 20), (22, 27), (19.8, 20)], (19, 0))
        line(im, [(22, 31), (22.8, 39), (22.8, 53)], '#152034', 1.1)
        pocket = [(29, 15), (36.5, 14.3), (36, 21.5), (33, 23), (29.6, 21.8)]
        polygon(im, pocket, '#202d46')
        line(im, pocket[:2], '#647082')
        polygon(im, [(30.5, 16.5), (35.5, 16), (35.1, 19.8), (33.1, 21.4), (31, 20)], '#c2a065')
        polygon(im, [(31.4, 17.1), (34.6, 16.9), (34.3, 19.2), (33, 20.3), (31.8, 19.4)], '#874b45')
        line(im, [(32, 19), (34, 17.7)], '#cbb475', .65)
    whole = Image.new('RGB', (w*S, h*S))
    whole.paste(im)
    whole.paste(back, (half*S, 0))
    return whole


def hand(w, h):
    y, x = np.mgrid[:h*S, :w*S]/S
    light = .98-.25*((x-6.5)/7.5)**2-.15*(y/h)-.14*np.exp(-(y/3)**2)
    for k in [4, 6.6, 9.2, 11.7]:
        light += .08*np.exp(-((x-k)/1.05)**2-((y-13)/1.4)**2)
    im = Image.fromarray(np.uint8(np.array(ImageColor.getrgb(SKIN))*light[..., None]**[1, 1.32, 1.7]))
    for k in [4.6, 7.3, 10]:
        line(im, [(k, 14), (k+.25, 16.8), (k-.4, 21)], '#97654d', .65)
        line(im, [(k+.7, 19), (k+.8, 20.4)], '#d2a38a', .65)
    return im


def joint_shadow(im, depth):
    """Carry the shadow at the end of the upper limb onto the next ring."""
    rows = np.arange(im.height)[:, None, None] / S
    factor = 1 - depth * np.exp(-rows / 6)
    return Image.fromarray(np.uint8(np.asarray(im) * factor))


def paint(name, w, h):
    if name in ('torso', 'jacket_hem'):
        return jacket(w, h, name == 'jacket_hem')
    if name == 'lapels':
        im = coat(w, h, '#364663', 10, n=3, drop=.32)
        for sign in [-1, 1]:
            edge = [(10+sign*x, y) for x, y in [(6.5, 0), (9.4, 4.8), (6.5, 8), (7.7, 7.9), (1.3, 27)]]
            line(im, edge, '#a5a497', .85)
        return im
    if name == 'collar':
        im = coat(w, h, WHITE, 31, n=2, strength=1.8, drop=.36)
        polygon(im, [(8.5, 3), (14.5, 3), (13.2, 10.8), (10.3, 10.8)], '#293450')
        line(im, [(9.8, 7), (13.8, 5)], '#a99361', 1.1)
        return im
    if name in ('uparm_L', 'forearm_L'):
        upper = name == 'uparm_L'
        im = coat(w, h, NAVY, 12 if upper else 7, n=3, direction=52, strength=1.3)
        if not upper:
            im = joint_shadow(im, .25)
            cuff = coat(w, 3, WHITE, 22, n=2, strength=1.6)
            im.paste(cuff.crop((0, S, w*S, 2*S)), (0, (h-1)*S))
        return im
    if name in ('hips', 'thigh_L', 'shin_L'):
        seed = {'hips': 11, 'thigh_L': 16, 'shin_L': 25}[name]
        im = coat(w, h, GREY, seed, n=5, direction=73, strength=1.23)
        if name == 'shin_L':
            im = joint_shadow(im, .25)
            gathered = coat(w, 14, GREY, 14, n=5, direction=8, spread=20, strength=1.75, drop=.39)
            fade = np.broadcast_to(np.clip(np.arange(14*S)/16, 0, 1)[:, None], (14*S, w*S))
            im.paste(gathered, (0, (h-14)*S), Image.fromarray(np.uint8(255*fade)))
        return im
    if name == 'foot_L':
        im = coat(w, h, '#29282c', 14, painter=leather)
        y, x = np.mgrid[:h*S, :w*S]/S
        shine = np.exp(-((x-6)/6.5)**2-((y-5.7)/1.25)**2)
        im = Image.fromarray(np.uint8(np.array(im)+shine[..., None]*[58, 57, 57]))
        line(im, [(0, 8), (7, 8.4), (19, 8.2), (32, 8.2)], '#585556', .7)
        line(im, [(0, 9.4), (32, 9.4)], '#161619', 1.4)
        return im
    if name == 'hand_L':
        return hand(w, h)


for island in layout['islands']:
    if island['shares']:
        continue
    x, y, w, h = island['rect']
    tile = paint(island['part'], w, h)
    if tile is not None:
        if island['uv'] == 'tube':
            tile.paste(tile.crop((0, 0, S, tile.height)), (tile.width-S, 0))
        canvas.paste(tile, (x*S, y*S))

small = canvas.resize(base.size, Image.LANCZOS)
# Reserve the embroidery shades: its red stitches cover only a few texels.
palette = small.quantize(colors=252, dither=Image.NONE)
accents = ['#874b45', '#ab6554', '#c2a065', '#cbb475']
palette.putpalette(palette.getpalette()[:252*3] +
                   [channel for colour in accents for channel in ImageColor.getrgb(colour)])
img = small.quantize(palette=palette, dither=Image.NONE).convert('RGB')
# The tiny domed buttons need a single hard glint after palette reduction.
draw = ImageDraw.Draw(img)
for y in [33, 41]:
    draw.ellipse((89, y, 91, y+2), fill='#594a37')
    draw.point((90, y+1), fill='#ab905b')
    draw.point((90, y), fill='#e2c995')

img = paint_head(MODEL_DIR, img, skin=SKIN, iris='#4a3424', hair='#2a2220',
                 contrast=.95, brow_tilt=-.3, smile=.6, blush=.5, lash=.9, fringe=0)
img.save(MODEL_DIR / 'texture.png')

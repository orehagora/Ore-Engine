"""Repaint the s_flat atlas from the build's UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
LAYOUT = json.loads((MODEL_DIR / 'islands.json').read_text())
PARTS = {i['part']: i for i in LAYOUT['islands'] if not i['shares']}
S = 4
SKIN = '#c48c68'
TWEED = '#6a5a3e'


def rgb(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5) / S, (y + .5) / S


def material(fn, w, h, color, **options):
    im = Image.new('RGB', (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, color, im, big=S, **options)
    return im


def wool(w, h, color, seed, n, direction=74, drop=.32):
    fabric = material(weave, w, h, color, cell=3, seed=seed)
    creases = material(folds, w, h, color, seed=seed, n=n, direction=direction, drop=drop)
    cloth = Image.blend(creases, fabric, .37)
    if color in (TWEED, '#827052'):
        x, y = grid(w, h)
        # Short paired twill ribs follow the warp of the jacket cloth.
        warp = np.floor(x/3.3)
        phase = y + (-1)**warp * (x % 3.3)*.72
        yarn = np.cos(phase*2*np.pi/3.6)*np.sin(np.pi*(x%3.3)/3.3)**2
        cloth = rgb(np.asarray(cloth)*(1+.105*yarn)[...,None])
    return cloth


def stroke(im, pts, color, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in pts], fill=color,
                            width=max(1, round(width*S)), joint='curve')


def insert(im, layer, pts):
    mask = Image.new('L', im.size)
    ImageDraw.Draw(mask).polygon([(round(x*S), round(y*S)) for x, y in pts], fill=255)
    im.paste(layer, (0, 0), mask)


def tailoring(w, h, skirt):
    half = w // 2
    im = Image.new('RGB', (w*S, h*S))
    for i, width in enumerate([half, w-half]):
        panel = wool(width, h, TWEED, 41+i+int(skirt)*8, 5)
        x, y = grid(width, h)
        if i:
            panel = rgb(np.asarray(panel)*(1-.23*np.exp(-((x-width/2)/3.4)**2))[..., None])
            stroke(panel, [(width/2, 0), (width/2, h)], '#443a2a', .65)
        im.paste(panel, (i*half*S, 0))
    hide = material(leather, w, h, '#654731', seed=7)
    if skirt:
        for left in [3, 22]:
            flap = [(left, 7), (left+11, 6), (left+10.5, 10.7), (left+2, 12)]
            insert(im, hide, flap)
            stroke(im, flap[1:]+[flap[0]], '#433625', .8)
            stroke(im, [(left+.5, 7), (left+10, 6.3)], '#917957', .75)
            stroke(im, [(left+1, 11), (left+2, 17), (left+10, 16), (left+10, 11)], '#51432e', .65)
        stroke(im, [(half/2, 0), (half/2, 11), (half/2-1, h)], '#483a29', 1.1)
        return im

    knit = wool(w, h, '#ae8549', 5, 4)
    for column in (20, 28):
        pts = [(column+.6*np.sin(y*1.55), y) for y in np.arange(0, h, .3)]
        stroke(knit, pts, '#92703e', .8)
    stroke(knit, [(24, 20), (24, h)], '#71582f', .8)
    opening = [(13, 0), (36, 0), (32, 21), (31, 36), (33, h), (16, h), (18, 33)]
    insert(im, knit, opening)
    shirt = material(folds, w, h, '#c5b6a0', n=4, seed=32)
    for i in range(0, 40, 4):
        stroke(shirt, [(i, 0), (i+.5, 23)], '#696658', .65)
        stroke(shirt, [(10, i), (38, i+1)], '#765745', .7)
    insert(im, shirt, [(14, 0), (35, 0), (24, 24)])
    tie = wool(w, h, '#40523b', 13, 3)
    insert(im, tie, [(21, 2), (27, 2), (25, 7), (26.6, 19), (24, 24), (21.8, 19), (23, 7)])
    for sign in (-1, 1):
        shape = [(24+sign*dx, y) for dx, y in [(10, 0), (16, 7), (12, 10), (15, 11), (6, 34), (7, 18)]]
        insert(im, wool(w, h, '#827052', 19, 4), shape)
        stroke(im, shape[1:5], '#493e2d', 1)
        stroke(im, shape[2:5], '#a08a68', .45)
    stroke(im, [(35, 23), (42, 21.5)], '#4e3829', 1.9)
    stroke(im, [(35, 22), (42, 20.5)], '#927956', .7)
    return im


def hat(w, h, peak):
    im = wool(w, h, '#5a5040', 8 if peak else 15, 4, direction=64)
    x, y = grid(w, h)
    row = np.floor(y/2.7)
    diagonal = x + (-1)**row * (y % 2.7)
    yarn = np.cos(diagonal*2*np.pi/3.2) * (.4+.6*np.sin(np.pi*(y%2.7)/2.7)**2)
    light = 1.16 + .20*yarn - .33*(y/h)**1.8
    if peak:
        im = material(weave, w, h, '#5a5040', cell=3, seed=8)
        light = .83 + .032*yarn - .30*y/h
        edge = h*.94 - .035*(x-w/2)**2
        light -= .24*(y > edge)
        light += .20*np.exp(-((y-edge+1)/.45)**2)*(.65+.35*np.cos(x*2.6))
    else:
        light -= .32*np.exp(-((y-h*.77)/1.7)**2) * (.45+.55*np.sin(np.pi*x/w)**2)
        light += .13*np.exp(-((y-h*.71)/1.3)**2)
    return rgb(np.asarray(im)*light[..., None])


def limb(name, w, h):
    x, y = grid(w, h)
    if name in ('thigh_L', 'shin_L', 'hips'):
        seed = {'thigh_L': 14, 'shin_L': 18, 'hips': 20}[name]
        im = material(folds, w, h, '#4a3a2a', seed=seed, direction=61, n=5, strength=1.35, drop=.18)
        cords = np.cos(2*np.pi*(x*w**-1*round(w/2.45)+.1*np.sin(y/h*4)))
        return rgb(np.asarray(im)*(1+.105*cords)[..., None])
    if name == 'foot_L':
        im = material(leather, w, h, '#65452f', seed=17)
        light = 1+.38*np.exp(-((x-6)/6)**2-((y-4)/1.6)**2)
        im = rgb(np.asarray(im)*light[..., None])
        stroke(im, [(0, 8.2), (17, 8.7), (w, 8.2)], '#291f1a', 2)
        stroke(im, [(0, 7.5), (17, 8), (w, 7.5)], '#856747', .65)
        stroke(im, [(6, 2), (10.5, 4.2), (12.5, 7)], '#37291e', .8)
        for px, py in [(2,5),(4,4.7),(6,5.4),(8,5.9),(9,4),(10.6,5.2)]:
            stroke(im, [(px, py), (px+.35, py)], '#291e18', .85)
        return im
    if name == 'hand_L':
        value = (.96-.36*((x-w/2)/(w/2))**2-.14*y/h
                 +.13*np.exp(-((y-12)/2)**2)-.19*np.exp(-y/3))
        im = rgb(np.array(ImageColor.getrgb(SKIN))*value[..., None]**[1,1.32,1.7])
        for pos in [4.8, 8, 11.2]:
            stroke(im, [(pos, 12), (pos+.4, 17), (pos-.4, 25)], '#86593e', .75)
            stroke(im, [(pos+.7, 19), (pos+1.8, 19.2)], '#a47453', .7)
            stroke(im, [(pos+.6, 22), (pos+1.7, 22)], '#cb9e7c', 1)
        return im
    im = wool(w, h, TWEED, {'forearm_L':7,'uparm_L':17,'collar':6}[name], 3)
    if name == 'collar':
        return rgb(np.asarray(im)*(1.15-.52*(y/h)**2)[..., None])
    if name == 'forearm_L':
        hide = material(leather, w, h, '#765139', seed=34, round_=.12)
        radius = (np.minimum(x, w-x)/7.4)**2+((y-4.4)/8.2)**2
        mask = rgb(255*np.clip((1-radius)*4, 0, 1))
        im.paste(hide, (0, 0), mask)
        insert(im, hide, [(0,h-1),(w,h-1),(w,h),(0,h)])
    return im


def age_face(img):
    head = PARTS['head']
    x, y, w, h = head['rect']
    area = (x,y,x+w,y+h)
    skin = np.asarray(img.crop(area)).astype(float)
    yy, xx = np.mgrid[y:y+h, x:x+w]
    marks = head['face_marks']
    nx, ny = marks['nose']
    mx, my = marks['mouth']
    # Preserve lip pixels and carry the cheek's modelling through the whiskers.
    distance = abs(xx-mx)
    boundary = ny+2+7*np.exp(-(distance/9)**2)
    beard = np.clip((yy-boundary)/4, 0, 1)
    beard *= np.clip(((distance/8.6)**2+((yy-my)/3.4)**2-1)*2, 0, 1)
    grey = skin.mean(2)[...,None]*[.90,.84,.78]
    skin += (grey-skin)*(.78*beard[...,None])
    warmth = np.exp(-((xx-nx)/3.6)**2-((yy-ny+1.2)/2.2)**2)
    skin += warmth[...,None]*[10,-21,-17]
    for start, width, offset in [(18,18,7.8),(15,22,4.2)]:
        t = (xx-start)/width
        curve = marks['brow'][1]-offset+1.3*np.sin(t*np.pi)
        wrinkle = np.exp(-((yy-curve)/.64)**2)*np.sin(np.pi*np.clip(t,0,1))
        skin *= 1-.16*wrinkle[...,None]
    for side, key in [(-1,'eye_on_image_left'),(1,'eye_on_image_right')]:
        ex, ey, ew, eh = marks[key]
        run = side*(xx-(ex if side<0 else ex+ew))
        for slope in [-.25,.42]:
            line = np.exp(-((yy-ey-eh*.65-slope*run)/.62)**2)*np.clip(1-run/5,0,1)*(run>0)
            skin *= 1-.16*line[...,None]
    img.paste(rgb(skin), (x,y))
    return img


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize(tuple(s*S for s in base.size), Image.NEAREST)
    for name, part in PARTS.items():
        x,y,w,h = part['rect']
        if name in ('head','ears','neck','mouth','hair'):
            continue
        if name in ('torso','jacket_hem'):
            tile = tailoring(w,h,name=='jacket_hem')
        elif name in ('hat','hat_peak'):
            tile = hat(w,h,name=='hat_peak')
        else:
            tile = limb(name,w,h)
        canvas.paste(tile,(x*S,y*S))
    img = canvas.resize(base.size, Image.LANCZOS).quantize(colors=256, dither=Image.NONE).convert('RGB')
    for part in PARTS.values():
        if part['uv']=='tube':
            x,y,w,h = part['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    x,y,_,_ = PARTS['torso']['rect']
    draw = ImageDraw.Draw(img)
    for row in [28,35,42,49]:
        draw.ellipse((x+23,y+row,x+25,y+row+2), fill='#443728')
        draw.point((x+24,y+row+1),fill='#937955')
        draw.point((x+24,y+row),fill='#c0a37b')
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#4a5a6a',hair='#8a8680',brow='#8a8680',
                     brow_weight=1.7,brow_tilt=-.1,smile=.7,grin=.2,lash=.7,contrast=1.4)
    img = sync_mouth_frames(MODEL_DIR, age_face(img))
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()



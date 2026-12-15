"""Paint the royal streamer's atlas from the model's island manifest."""
import json
import math
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
WINE = '#5a1e3a'
SKIN = '#d7a07c'
GOLD = '#b8902a'
THREAD = '#ba9151'
LIGHT = '#ead3a0'
DARK = '#553528'


def line(im, points, colour, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=colour, width=max(1, round(width*S)), joint='curve')


def oval(im, x, y, rx, ry, colour):
    ImageDraw.Draw(im).ellipse(((x-rx)*S, (y-ry)*S, (x+rx)*S, (y+ry)*S), fill=colour)


def material(w, h, fn=folds, colour=WINE, **options):
    return on_canvas(fn, 0, 0, w, h, colour, Image.new('RGB', (w*S, h*S)), big=S, **options)


def skin_panel(w, h):
    v, u = np.mgrid[0:h*S, 0:w*S]
    u = 2*u/(w*S-1)-1
    v = v/(h*S-1)
    light = (1-.36*u*u)*(.81+.19*np.sin(np.pi*v))
    rgb = ImageColor.getrgb(SKIN)*light[..., None]**np.array([1, 1.32, 1.7])
    return Image.fromarray(rgb.astype('uint8'))


def gold_cord(im, points, width):
    line(im, points, DARK, width+1)
    line(im, points, THREAD, width)
    line(im, [(x-.2, y-.25) for x, y in points], LIGHT, .4)


def skirt(w, h):
    im = material(w, h, seed=91, n=6, spread=5, direction=90, strength=1.5, drop=.32, round_=.42)
    # A running vine of facing palm leaves between two couched cords.
    for y in (h-10, h-2):
        gold_cord(im, [(0,y), (w,y)], 1)
    repeat = (w-1)/12
    for i in range(-1, 13):
        x, y = i*repeat, h-5.8
        path = [(x+t*repeat, y+1.45*math.sin(2*math.pi*t)) for t in np.linspace(0,1,21)]
        line(im, path, THREAD, .85)
        for sign, dx in ((1,0), (-1,repeat/2)):
            line(im, [(x+dx,y),(x+dx+1.1,y-2.2*sign),(x+dx+3,y-2.5*sign),
                      (x+dx+1.8,y-.8*sign),(x+dx,y)], THREAD,.65)
        oval(im,x,y,.55,.6,LIGHT)
    # Let the same painted light fall on the metallic embroidery.
    arr = np.asarray(im).copy()
    u = np.linspace(-1,1,w*S)
    arr[(h-11)*S:] = arr[(h-11)*S:]*(.94-.32*u*u)[None,:,None]
    return Image.fromarray(arr)


def bodice(w,h):
    im = Image.new('RGB',(w*S,h*S))
    for panel in range(2):
        side = material(w//2,h,seed=13+panel,n=3,strength=.65,round_=.44)
        im.paste(side,(panel*(w//2)*S,0))
    im.paste(skin_panel(13,12),(5*S,0))
    gold_cord(im,[(5,0),(5,11.7),(17.75,11.7),(17.75,0)],1.45)
    for sign in (-1,1):
        points=[(11+sign*offset,y) for offset,y in [(4,12),(3,17),(1.2,29),(0,35)]]
        gold_cord(im,points,.85)
        for y in range(15,28,3):
            oval(im,11+sign*(28-y)/7,y,.55,.7,THREAD)
    line(im,[(33,5),(33,36)],'#361425',4)
    for y in range(6,34,4):
        for sign in (-1,1):
            line(im,[(33-2*sign,y),(33+2*sign,y+3)],'#bb8763',.8)
            oval(im,33+2*sign,y,.55,.55,THREAD)
    return im


def cape(w,h):
    im = material(w,h,seed=17,n=4,strength=1.1,spread=33,round_=.4)
    rng = random.Random(31)
    # Short hairs overlap from root to tip. Shadow the return around the shoulders.
    for row in np.arange(h-11,h+2,1.1):
        for x in np.arange(-2,w+2,.55):
            u = 2*x/w-1
            y = row+rng.uniform(-.7,.7)+.85*math.cos(x*1.1)
            k = (.96-.28*min(1,u*u))*(1-.32*max(0,(row-h+5)/6))*rng.uniform(.78,1.06)
            colour = tuple(round(k*c) for c in (229,224,213))
            line(im,[(x,y),(x+.9*u+rng.uniform(-.45,.45),y+rng.uniform(2.8,4.3))],colour,.8)
    for x in (2,7,12,19,24,30):
        y = h-5.5+rng.uniform(-1,1)
        line(im,[(x-.3,y-.5),(x+.35,y+1.8)],'#493e42',1.2)
    # Paired rosettes sit on the two surviving edges of the open front.
    for x in (12.1,17.2):
        oval(im,x,12,1.65,2.1,DARK)
        oval(im,x,11.6,1.35,1.8,THREAD)
        oval(im,x-.3,11.1,.6,.65,LIGHT)
    return im


def crown(w,h):
    im = material(w,h,metal,GOLD,seed=2,streak=.46)
    for y in (8.6,13):
        gold_cord(im,[(0,y),(w,y)],.75)
    for i,x in enumerate((1.5,5.5,9.5,13.5)):
        oval(im,x,10.9,1.45,1.6,DARK)
        oval(im,x,10.7,.95,1.1,('#983b4a','#38567e')[i%2])
        oval(im,x-.3,10.25,.35,.4,LIGHT)
    for x in np.linspace(.5,w-.5,7):
        oval(im,x,.65,.65,.8,'#e0d3ac')
    return im


def paint_part(name,w,h):
    if name == 'skirt': return skirt(w,h)
    if name == 'torso': return bodice(w,h)
    if name == 'capelet': return cape(w,h)
    if name == 'crown': return crown(w,h)
    if name == 'hand_L':
        im = skin_panel(w,h)
        for x in (2.8,4.4,6):
            oval(im,x+.5,8.4,.55,.65,'#ce9576')
            line(im,[(x,9),(x-.25,14)],'#925c49',.55)
        gold_cord(im,[(4.6,10),(5.8,9.8)],1)
        return im
    if name == 'foot_L':
        im = material(w,h,leather,'#39272c',seed=19)
        line(im,[(0,h-1.25),(w,h-1.25)],'#796151',.85)
        return im
    if name in ('forearm_L','uparm_L'):
        im = material(w,h,seed=27 if name=='forearm_L' else 21,n=3,spread=24,strength=1.05)
        if name=='forearm_L':
            line(im,[(0,h-.55),(w,h-.55)],'#29131e',1)
            gold_cord(im,[(0,h-1.6),(w,h-1.6)],.7)
        return im
    return material(w,h,n=1,strength=.12,seed=w+h)


def main():
    manifest = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    tubes = []
    for island in manifest['islands']:
        name = island['part']
        if island['shares'] or name in ('head','hair','mouth','neck'): continue
        x,y,w,h = island['rect']
        canvas.paste(paint_part(name,w,h),(x*S,y*S))
        if island['uv']=='tube': tubes.append((x,y,w,h))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for x,y,w,h in tubes:
        img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    cx, cy, cw, ch = next(i['rect'] for i in manifest['islands'] if i['part']=='crown')
    for dx in np.linspace(0,cw-1,7):
        img.putpixel((cx+round(dx),cy),(226,210,177))
    # Preserve the minute ruby and sapphire facets through palette reduction.
    for index, dx in enumerate((2,6,10,14)):
        gem = ('#963448','#315a80')[index % 2]
        img.putpixel((cx+dx,cy+10),ImageColor.getrgb(gem))
        img.putpixel((cx+dx,cy+11),ImageColor.getrgb(gem))
        img.putpixel((cx+dx-1,cy+10),ImageColor.getrgb(('#e1a99c','#abc8d8')[index % 2]))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#4a3020',hair='#3a2014',contrast=1.05,
                     brow_weight=1.6,brow_tilt=.05,smile=.5,lash=1.4,lips='#8a3a3a',fringe=0)
    img.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()

"""Repaint the pirate from the kit materials and the original UV layout."""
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
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {entry['part']: entry for entry in layout['islands']}
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
S = 4
canvas = base.resize(tuple(n*S for n in base.size), Image.NEAREST)
skin, hair, red = '#a87450', '#2a2018', '#6a1e22'
buttons = []


def points(coords):
    return [(round(x*S), round(y*S)) for x, y in coords]


def line(tile, coords, color, width=1):
    ImageDraw.Draw(tile).line(points(coords), fill=color, width=max(1, round(width*S)), joint='curve')


def material(fn, w, h, colour, **options):
    tile = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **options)


def braid(tile, path, width=1.5):
    line(tile, path, '#492f22', width+1)
    line(tile, path, '#ac8950', width)
    line(tile, path, '#d0af72', .45)


def save_part(name, tile):
    x, y, w, h = parts[name]['rect']
    if parts[name]['uv'] == 'tube':
        tile.paste(tile.crop((0, 0, S, h*S)), ((w-1)*S, 0))
    canvas.paste(tile, (x*S, y*S))


def torso():
    t = material(folds, 41, 50, red, seed=11, n=5, direction=75)
    linen = material(folds, 23, 50, '#c7beab', seed=21, n=6, strength=1.8, direction=67, drop=.36)
    opening = [(10,0),(12,11),(14,27),(13,50),(28,50),(27,27),(30,10),(31,0)]
    mask = Image.new('L', t.size)
    ImageDraw.Draw(mask).polygon(points(opening), fill=255)
    shirt = t.copy()
    shirt.paste(linen, (9*S,0))
    t.paste(shirt, mask=mask)
    for path in (opening[:4], opening[4:]):
        line(t, path, '#441e20', 1.3)
    ImageDraw.Draw(t).polygon(points([(14,0),(27,0),(21,19)]), fill='#82563d')
    for y, reach in [(7,4),(11,3),(15,2)]:
        for sign in (-1,1):
            path = [(20.5-sign*reach,y),(20.5+sign*(reach-.6),y+3)]
            line(t,path,'#46372e',1.9)
            line(t,path,'#d2c2a3',.85)
    for y, x in [(11,9),(21,10),(31,11),(41,10)]:
        buttons.extend([(132+x,y),(132+40-x,y)])
    back = material(folds,41,50,red,seed=48,n=6,strength=1.7,drop=.36)
    line(back, [(20,0),(21,16),(20,50)], '#521a1c', 2)
    line(back, [(21,0),(22,16),(21,50)], '#7a3030', .65)
    both = Image.new('RGB',(82*S,50*S))
    both.paste(t)
    both.paste(back,(41*S,0))
    save_part('torso', both)


def garments():
    torso()
    t = material(folds,89,60,red,seed=19,n=6,strength=1.8,drop=.43,spread=12)
    # The wrap closes at the spine. Give each visible skirt panel a long fall.
    for panel_x, seed, angle in [(0,34,84),(55,29,97)]:
        panel = material(folds,34,60,red,seed=seed,n=6,direction=angle,spread=10,
                         strength=1.7,round_=.24,drop=.46)
        t.paste(panel,(panel_x*S,0))
    # Two welted side pockets sit below the waistband.
    for x, slope in [(21, 3),(67, -3)]:
        lip = [(x-5,12-slope),(x+5,12+slope)]
        line(t,lip,'#3c191e',2.6)
        line(t,[(a,b-.8) for a,b in lip],'#904344',1.1)
    for x in (32,57):
        braid(t,[(x,0),(x,57)])
    braid(t,[(0,57),(89,57)],2)
    save_part('coat',t)
    t = material(folds,25,25,red,seed=7,n=3,drop=.3)
    t.paste(material(folds,25,6,'#422027',seed=4,n=2),(0,0))
    braid(t,[(0,23),(25,23)])
    save_part('collar',t)
    t = material(folds,50,44,'#1e1a1a',seed=31,n=5,strength=.55)
    t.paste(material(folds,50,22,'#1a1719',seed=3,n=3,strength=.45),(0,19*S))
    line(t,[(0,43.65),(50,43.65)],'#a98b56',.8)
    save_part('hat',t)
    for part,w,h,seed in [('uparm_L',39,31,5),('forearm_L',31,24,8),('thigh_L',48,42,4)]:
        t = material(folds,w,h,parts[part]['color'],seed=seed,n=5 if part=='thigh_L' else 3,
                     direction=64,spread=24,strength=1.65)
        if part=='forearm_L':
            t.paste(material(folds,31,8,'#903c3b',seed=13,n=2,direction=12),(0,14*S))
            braid(t,[(0,14.5),(31,14.5)],1)
            line(t,[(0,23),(31,23)],'#2c1719',2.5)
            buttons.extend([(74,122),(81,122)])
        save_part(part,t)
    t = material(folds,53,28,'#aa904f',seed=9,n=4,direction=6,strength=1.4)
    t.paste(material(leather,53,11,'#2d2523',seed=7),(0,3*S))
    buckle = material(metal,11,10,'#b48a46',seed=2)
    cutout = Image.new('L',buckle.size,255)
    ImageDraw.Draw(cutout).rectangle((2*S,2*S,9*S,8*S),fill=0)
    t.paste(buckle,(21*S,3*S),cutout)
    line(t,[(25,8),(30,8)],'#c8a867')
    save_part('hips',t)
    t = material(leather,40,45,'#2a1e16',seed=12)
    t.paste(material(leather,40,12,'#51392a',seed=10))
    line(t,[(0,12),(40,12)],'#1c1716',1.5)
    for y, tilt in [(35,2),(39,-1)]:
        p=[(9,y),(19,y+tilt),(29,y-.8)]
        line(t,p,'#533f30',1.2)
        line(t,[(x,y+.8) for x,y in p],'#201815',.8)
    save_part('shin_L',t)
    t = material(leather,27,9,'#2a1e16',seed=3)
    line(t,[(0,7),(13,7.3),(17,6),(26,6)],'#564335',.85)
    line(t,[(18,8),(27,8)],'#191515',2.8)
    save_part('foot_L',t)


def hair_and_hands():
    y,x = np.mgrid[:36*S,:39*S]/S
    phase = y*1.45 + x*4*np.pi/38 + .35*np.sin(y*.55)
    ridge = (.82+.3*np.cos(phase)+.12*np.cos(phase*2-.65))
    shade = ridge*(.78+.25*np.cos((x-19)*2*np.pi/38))*(1-.16*y/36)
    t = Image.fromarray((shade[:,:,None]*np.array([63,48,36])).astype('uint8'))
    t.paste(material(folds,39,4,'#973934',seed=9,n=2,direction=8))
    t.paste(material(metal,10,3,'#b38c50',seed=8),(2*S,24*S))
    save_part('dreads',t)
    y,x = np.mgrid[:21*S,:13*S]/S
    shade = (1-.37*((x-6.5)/7)**2)*(.97-.20*y/21)
    shade -= .16*np.exp(-((y-2)/2.4)**2)
    shade += .09*np.exp(-((y-10)/1.7)**2)
    rgb = np.array(ImageColor.getrgb(skin))*shade[:,:,None]**[1,1.32,1.7]
    t = Image.fromarray(np.clip(rgb,0,255).astype('uint8'))
    for x,y in [(4.5,12),(7.1,11),(9.7,12.5)]:
        line(t,[(x+.6,y),(x,y+3),(x-.2,20)],'#594032',.8)
    save_part('hand_L',t)


def portrait(img):
    img = paint_head(MODEL_DIR,img,skin=skin,hair=hair,iris='#3a2a1a',contrast=1.35,
                     brow_tilt=.4,brow_weight=1.4,smile=1,grin=.5,lash=.7,fringe=0)
    head = parts['head']
    hx,hy,w,h = head['rect']
    face = img.crop((hx,hy,hx+w,hy+h))
    fm = head['face_marks']
    nx,ny = fm['nose']
    y,x = np.mgrid[hy:hy+h,hx:hx+w]
    edge = ny+12-.51*abs(x-nx)
    beard = np.clip((y-edge+1.5)/3,0,1)*(.65+.055*np.random.RandomState(14).normal(size=(h,w)))
    beard[y<=ny] = 0
    tint = np.array([50,36,28])
    arr = np.asarray(face)*(1-beard[:,:,None])+tint*beard[:,:,None]
    img.paste(Image.fromarray(arr.astype('uint8')),(hx,hy))
    bx,by,bw,bh = fm['eye_on_image_right']
    d = ImageDraw.Draw(img)
    d.line([(hx,by-10),(hx+8,by-12),(bx+3,by),(hx+w-1,by+5)],fill='#281e1b',width=2)
    d.ellipse((bx-2,by-2,bx+bw+1,by+bh+2),fill='#191719',outline='#211a19')
    d.arc((bx-2,by-2,bx+bw+1,by+bh+2),205,297,fill='#392e29')
    # A worn brass hoop catches the light just below the ear lobe.
    ex,ey,_,_ = parts['ears']['rect']
    hoop = (ex+4,ey+8,ex+8,ey+13)
    d.ellipse(hoop,outline='#785833')
    d.arc(hoop,105,240,fill='#c9a367')
    return sync_mouth_frames(MODEL_DIR,img)


garments()
hair_and_hands()
img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
draw = ImageDraw.Draw(img)
draw.line([(198,72),(198,63),(206,63)],fill='#c8a76c')
draw.line([(206,64),(206,71),(199,71)],fill='#977240')
draw.point((198,63),fill='#e5c992')
for x,y in buttons:
    draw.ellipse((x-1,y-1,x+1,y+1),fill='#b28b50',outline='#543a28')
    draw.point((x,y-1),fill='#dcc188')
portrait(img).save(MODEL_DIR / 'texture.png')

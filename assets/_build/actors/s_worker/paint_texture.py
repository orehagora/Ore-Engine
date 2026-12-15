"""Paint the construction worker's 256 x 128 texture from its UV layout."""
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
S = 4
SKIN = '#b88458'
SHIRT = '#4a5a6a'
TROUSERS = '#4a4a44'


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def coat(fn, w, h, colour, **options):
    tile = Image.new('RGB', (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **options)
    return np.asarray(tile).astype(float)


def blend(base, colour, coverage):
    alpha = np.clip(coverage, 0, 1)[..., None]
    return base * (1-alpha) + colour * alpha


def soft(distance, edge=.5):
    return np.clip(.5 + distance / edge, 0, 1)


def band(coord, start, end):
    return soft(np.minimum(coord-start, end-coord))


def blob(x, y, cx, cy, rx, ry):
    return np.exp(-((x-cx)/rx)**2 - ((y-cy)/ry)**2)


def tone(colour, light):
    return rgb(colour) * light[..., None]


def line(image, pts, colour, width):
    ImageDraw.Draw(image).line([(round(x*S), round(y*S)) for x,y in pts],
                               fill=colour, width=max(1,round(width*S)), joint='curve')


def pixels(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def vest(w, h, x, y):
    panels = [coat(folds, w//2, h, '#d0a020', n=5, seed=seed, strength=1.5,
                   direction=73, drop=.32) for seed in (4, 16)]
    a = np.concatenate(panels, axis=1)
    local = x % 45
    offset = abs(local-22.75)
    a = blend(a, rgb('#998665'), .13 + .12*blob(local,y,14,50,10,7))
    a *= (1-.19*(x>45)*blob(local,y,22,24,3.3,23))[...,None]
    light = .68 + .33*np.cos((local-22.5)/45*np.pi)**2 - .08*y/h
    # Tape follows the shoulder taper, then hangs straight to the waist tape.
    rail = 8.5 + 2.4*np.clip(y/11, 0, 1)
    vertical = band(offset,rail-2,rail+2)*soft(50-y)
    horizontal = np.maximum(band(y,19,23.5),band(y,48.2,52.7))
    tape = np.maximum(vertical,horizontal)
    silver = tone('#bac0b8', light * (.9+.1*a[:,:,0]/180))
    a = blend(a, silver, tape)
    for edge in (23.8,53):
        a *= (1-.25*band(y,edge,edge+.65))[...,None]
    opening = soft((9.3-offset)*1.45-y)*(x < 45)
    a = blend(a,coat(folds,w,h,SHIRT,n=4,seed=10),opening)
    zip_mask = band(local,21.7,23.9)*(x<45)*soft(y-12)
    a = blend(a,rgb('#453d31'),zip_mask)
    a = blend(a,tone('#b5ad91',.7+.22*np.cos(y*2.8)),band(local,22.45,23.25)*zip_mask)
    im = pixels(a)
    line(im,[(22.8,13),(24,15),(23.4,17)],'#b4b5a7',1.4)
    for cx in (10,34):
        line(im,[(cx-4,36),(cx+4,35)],'#795c2b',1.4)
        line(im,[(cx-4,35),(cx+4,34)],'#b99048',.7)
    return im


def helmet(w,h,x,y):
    a = coat(metal,w,h,'#d8a020',streak=.36,seed=9)
    light = .66 + .31*blob(x,y,20,7,15,24) - .13*y/h
    a = a*.22 + tone('#d8a020',light)*.78
    a += blob(x,y,19,8,6.3,3.8)[...,None]*np.array([39,44,40])
    a += blob(x,y,18.5,7.8,3.4,1.35)[...,None]*np.array([38,40,46])
    # The ridge crosses the crown and returns along the wrapped back seam.
    dist = (x-19.4+10.5)%21-10.5
    extent = soft(24-y,3)
    a += (np.exp(-((dist+.65)/1.0)**2)*extent)[...,None]*[46,40,22]
    a -= (np.exp(-((dist-1.2)/.8)**2)*extent)[...,None]*[40,34,15]
    for cx in (10.6,32.4):
        cut = ((x-cx)/2.1)**2+((y-17)/.9)**2
        a = blend(a,rgb('#504638'),soft(1-cut))
    a = blend(a,tone('#484a45',light),band(y,27.3,28.7))
    a += band(y,29.8,30.6)[...,None]*[39,31,19]
    return pixels(a)


def hips(w,h,x,y):
    a = coat(folds,w,h,TROUSERS,n=4,direction=58,seed=17)
    hide = coat(leather,w,h,'#78543a',seed=8)
    a = blend(a,hide,band(y,8.8,15.8))
    im = pixels(a)
    for cx in (17.5,34.5):
        pts = [(cx-3.8,11),(cx+3.8,11),(cx+3.6,22),(cx+1.5,23),(cx-3.5,22)]
        draw = ImageDraw.Draw(im)
        draw.polygon([(u*S,v*S) for u,v in pts],fill='#684831')
        line(im,[(cx-2.5,16),(cx-2.4,20.7),(cx+2,21)],'#977352',.75)
        line(im,pts[2:]+[pts[0]],'#896748',.8)
        line(im,[(cx-3.8,15),(cx,17),(cx+3.7,15)],'#a07a53',1.1)
        line(im,[(cx,16),(cx+.6,16)],'#b6b2a3',1)
    line(im,[(23,10),(28,10),(28,14.5),(23,14.5),(23,10)],'#b5aa8e',1.2)
    line(im,[(38.3,13),(38.7,19),(41,21),(43,19),(43,14)],'#302924',2.4)
    line(im,[(38.7,18.5),(41,20.5),(43,18.5)],'#a7a298',1.15)
    return im


def limb(part,w,h,x,y):
    sleeve = part in ('forearm_L','uparm_L','collar')
    a = coat(folds,w,h,SHIRT if sleeve else TROUSERS,
             n=3 if sleeve else 5, direction=65,spread=30,
             strength=1.6, seed={'forearm_L':8,'uparm_L':3,'collar':11,
                                 'thigh_L':14,'shin_L':7}[part])
    if part == 'thigh_L':
        # Reflected light across the quadriceps, with occlusion under the belt.
        light = .88 + .27*blob(x,y,22,21,10,30) - .24*blob(x,y,29,1,19,7)
        a *= light[...,None]
    if part == 'shin_L':
        straps = np.maximum(band(y,3.5,6.2),band(y,14.4,17.2))
        a = blend(a,tone('#30302d',.7+.35*np.sin(np.pi*x/w)),straps)
        radius = (abs((x-25.5)/10)**3+abs((y-10)/9.5)**3)**(1/3)
        a = blend(a,rgb('#343635'),soft(1-radius,.08))
        pad = coat(leather,w,h,'#777974',seed=4)*(.68+.4*blob(x,y,22,6,8,8))[...,None]
        a = blend(a,pad,soft(.84-radius,.08))
    if part == 'forearm_L':
        a = blend(a,tone('#81909a',.63+.34*np.sin(np.pi*x/w)),band(y,26.5,28.3))
    im = pixels(a)
    if part == 'thigh_L':
        line(im,[(10,6),(13,8),(16,9),(19,9.4)],'#34342f',1.35)
        line(im,[(10,5.4),(13,7.2),(16,8.1),(19,8.5)],'#747164',.75)
        line(im,[(w*.24,0),(w*.23,17),(w*.25,h)],'#393934',.8)
        line(im,[(w*.25,0),(w*.24,17),(w*.26,h)],'#5b5b51',.65)
    if part == 'collar':
        line(im,[(7,2),(11.8,11.5),(13.5,4),(16,11.5),(20,2)],'#303e4a',1.2)
    return im


def hand(w,h,x,y):
    light = .62+.37*blob(x,y,9,10,9.5,17)-.13*blob(x,y,10,0,9,3)
    light += .065*blob(x,y,9,14,7,2)
    for i in (5.6,9.1,12.9):
        light -= .25*blob(x,y,i+.08*(y-17),21,.53,6.4)
        light += .07*blob(x,y,i+1.4,21,1,1.8)
    light -= .1*blob(x,y,13,12,3,1.5)
    return pixels(rgb(SKIN)*light[...,None]**np.array([1,1.32,1.7]))


def boot(w,h,x,y):
    a = coat(leather,w,h,'#614533',seed=9)
    cap = coat(metal,w,h,'#756453',seed=8,streak=.16)
    a = blend(a,cap,soft(13-x+.35*(y-7)))
    a = blend(a,rgb('#292827'),soft(y-10.4))
    a += band(y,10,10.7)[...,None]*[29,26,18]
    im = pixels(a)
    line(im,[(12,5),(14,10)],'#3f342c',.8)
    line(im,[(3,7.4),(7,7),(8,7.3)],'#a59883',.75)
    for i in range(3):
        line(im,[(16+i*2.6,5-i*.48),(18+i*2.6,6.3-i*.48)],'#b09a7b',.85)
    return im


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    painters = {'torso':vest,'hat':helmet,'hips':hips,'hand_L':hand,'foot_L':boot}
    for island in layout['islands']:
        part = island['part']
        if island['shares'] or part in ('head','ears','neck','mouth','hair'):
            continue
        left,top,w,h = island['rect']
        y,x = (np.indices((h*S,w*S))+.5)/S
        tile = painters[part](w,h,x,y) if part in painters else limb(part,w,h,x,y)
        canvas.paste(tile,(left*S,top*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for island in layout['islands']:
        if island['uv']=='tube' and not island['shares']:
            left,top,w,h = island['rect']
            img.paste(img.crop((left,top,left+1,top+h)),(left+w-1,top))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#3a2a1e',hair='#3a2418',
                     brow_weight=1.5,brow_tilt=.1,smile=1,grin=.3,lash=1.1,contrast=1.15)
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()

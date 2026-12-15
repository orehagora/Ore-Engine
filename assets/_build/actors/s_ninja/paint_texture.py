"""Repaint the s_ninja atlas from the model's own UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames, feather

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
GI, GREY, RED = '#2a2c36', '#6a6a70', '#7a2a2a'
SKIN, HAIR = '#c99470', '#1e1a1c'


def coords(w, h, scale=S):
    return np.meshgrid(np.linspace(0, 1, w * scale), np.linspace(0, 1, h * scale))


def pigment(colour):
    return np.array(ImageColor.getrgb(colour), float)


def pixels(values):
    return Image.fromarray(np.clip(values, 0, 255).astype('uint8'))


def coat(w, h, colour, fn=folds, **settings):
    tile = Image.new('RGB', (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **settings)
    return np.asarray(tile, float)


def bell(distance, width):
    return np.exp(-(distance / width)**2)


def bindings(w, h, turns):
    x, y = coords(w, h)
    base = coat(w, h, GREY, seed=7, n=3, direction=12, strength=.65)
    phase = (turns*y - x + .15*np.sin(2*np.pi*x) + .13*np.sin(7*y)) % 1
    value = .80 + .22*(1-phase) + .19*bell(phase-.13, .12) - .32*bell(phase-.9, .14)
    return base * value[..., None]


def torso(w, h):
    panels = []
    for back in (False, True):
        width = w//2
        x, y = coords(width, h)
        base = coat(width, h, GI, n=5, direction=51 if not back else 79,
                    seed=14 if back else 6, strength=1.65, drop=.31)
        if back:
            value = 1 - .36*bell(x-.5, .08)*bell(y-.43, .42)
            value += .31*bell(abs(x-.5)-.24, .16)*bell(y-.24, .25)
        else:
            seam = x - (.72 - .82*y + .075*np.sin(4.5*y))
            underlap = x - (.32 + .56*y)
            value = 1 - .32*bell(seam+.044, .066) + .58*bell(seam, .034)
            value += .22*bell(seam-.055, .065) - .21*bell(seam-.085, .012)*(.65+.35*np.cos(y*125))
            value += (seam < 0)*(.24*bell(underlap, .029) - .28*bell(underlap+.04, .045))
            value -= .17*bell(y-.41, .12)*bell(abs(x-.5)-.22, .18)
        panels.append(base*value[..., None])
    return np.concatenate(panels, axis=1)


def sash(w, h):
    x, y = coords(w, h)
    base = coat(w, h, RED, n=4, direction=4, seed=8)
    woven = coat(w, h, RED, weave, cell=3, seed=8)
    base = .76*base + .24*woven
    # Both belt and hanging fabric share this tube. A tapered split reads along the tail.
    split = x - (.47 + .065*np.sin(3*y))
    turn = (y*2.9 + .22*np.sin(2*np.pi*x)) % 1
    value = 1 + .13*bell(turn-.12,.10) - .23*bell(turn-.94,.13)
    value -= .62*bell(split,.018+.022*y)*y
    knot = ((x-.68)/.14)**2 + ((y-.43 + .27*(x-.68))/.18)**2
    value += .30*np.exp(-2*knot) - .25*bell(knot-1,.42)
    return base*value[..., None]


def paint_part(name, w, h):
    x, y = coords(w, h)
    if name == 'torso':
        return torso(w, h)
    if name == 'sash':
        return sash(w, h)
    if name in ('shin_L', 'forearm_L'):
        return bindings(w, h, 6 if name == 'shin_L' else 4)
    if name == 'ponytail':
        tail = np.asarray(feather(w,h,HAIR,seed=13).resize((w*S,h*S),Image.BICUBIC),float)
        cord = coat(w,h,RED,n=2,direction=0,seed=17)
        cord *= (.77 + .28*np.cos(2*np.pi*(17*y+.18*np.sin(2*np.pi*x))))[...,None]
        return np.where((y < .127)[...,None],cord,tail)
    if name == 'hand_L':
        light = .82+.18*bell(x-.52,.38)-.16*y
        light += .10*bell(y-.58,.065)*(.55+.45*np.cos(2*np.pi*(4*x-.1)))
        for centre in (.33,.53,.73):
            light -= .43*bell(x-centre+.04*y,.034)*np.clip((y-.56)*5,0,1)
        skin = pigment(SKIN)*light[...,None]**np.array([1,1.22,1.42])
        return np.where((y < .23+.23*x)[...,None],bindings(w,h,3),skin)
    if name == 'foot_L':
        base = coat(w,h,'#25252a',leather,seed=21)
        toe = y-(.66-.62*x)
        value = 1-.65*bell(toe,.07)*bell(x,.25)+.30*bell(toe+.10,.09)*bell(x,.25)
        value += .28*bell(y-.77,.06)-.44*bell(y-.9,.085)
        return base*value[...,None]
    args = {'thigh_L':(6,72,19), 'uparm_L':(3,66,11),
            'hips':(5,104,22), 'neck':(3,12,9)}
    count, angle, seed = args[name]
    base = coat(w,h,GI,n=count,direction=angle,seed=seed,strength=1.6,drop=.3)
    if name == 'thigh_L':
        # Broad top light describes the leg under loose cloth.
        base *= (.90+.34*bell(x-.44,.23)*bell(y-.32,.44)
                 -.19*bell(x-.72,.15)*bell(y-.12,.32))[...,None]
    if name == 'neck':
        base *= (.7+.22*y)[...,None]
    return base


def mask_face(img):
    head = parts['head']
    left, top, w, h = head['rect']
    fm = head['face_marks']
    nx, ny = fm['nose']
    eye = fm['eye_on_image_left']
    eye_bottom = eye[1]+eye[3]
    yy, xx = np.mgrid[top:top+h,left:left+w]
    offset = (xx-nx)/(w*.5)
    edge = eye_bottom + 4 - 2*bell(offset,.23) + 2*bell(abs(offset)-.48,.26)
    depth = yy-edge
    start = int(edge.min())-top-1
    mask_h = h-start
    cloth_panel = folds(w,mask_h,GI,direction=-13,spread=19,n=5,
                        seed=31,strength=1.45,drop=.31)
    fabric = np.pad(np.asarray(cloth_panel,float), ((start,0),(0,0),(0,0)), mode='edge')
    ridge = .46*bell(offset,.18)*bell(yy-ny,8)
    value = 1 + ridge + .16*bell(depth,.95) - .38*np.clip(depth/29,0,1)
    cloth = pixels(fabric*value[...,None])
    img.paste(cloth,(left,top),Image.fromarray((np.clip(depth+.5,0,1)*255).astype('uint8')))
    # Opaque fabric hides lip motion. Clear the kit's lip differences before sync.
    anim = layout['mouth_anim']
    tx,ty,tw,th = anim['target']
    covered = img.crop((tx,ty,tx+tw,ty+th))
    for fx,fy,_,_ in anim['frames'].values():
        img.paste(covered,(fx,fy))


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name, part in parts.items():
        if name in ('head','ears','hair','mouth'):
            continue
        x,y,w,h = part['rect']
        tile = paint_part(name,w,h)
        if part['uv'] == 'tube':
            seam = (tile[:,:S].mean(1)+tile[:,-S:].mean(1))*.5
            tile[:,:S] = tile[:,-S:] = seam[:,None]
        canvas.paste(pixels(tile),(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for part in parts.values():
        if part['uv'] == 'tube' and part['part'] != 'hair':
            x,y,w,h = part['rect']
            edge = Image.blend(img.crop((x,y,x+1,y+h)),
                               img.crop((x+w-1,y,x+w,y+h)), .5)
            img.paste(edge,(x,y))
            img.paste(edge,(x+w-1,y))
    nx,ny,nw,nh = parts['neck']['rect']
    neck = img.crop((nx,ny,nx+nw,ny+nh))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#2a2020',hair=HAIR,contrast=1.15,
                     brow_tilt=.4,brow_weight=1.5,smile=0,lash=1.3,fringe=0)
    img.paste(neck,(nx,ny))
    mask_face(img)
    img = sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()

"""Paint the girl's atlas from her projection and the ps1kit material studies."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

ROOT = Path(__file__).resolve().parent
S = 4
SKIN = '#b97a50'
LINEN = '#c8a878'


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def pixels(array):
    return Image.fromarray(np.clip(array, 0, 255).astype('uint8'))


def material(fn, w, h, colour, **settings):
    canvas = Image.new('RGB', (S*w, S*h))
    on_canvas(fn, 0, 0, w, h, colour, canvas, big=S, **settings)
    return np.asarray(canvas, float)


def mix(a, b, weight):
    weight = np.asarray(weight)[..., None]
    return a * (1-weight) + b * weight


def underpaint(base, ref, confidence, strength, radius):
    # Feather the valid sample field with normalized convolution. Rejected
    # markings cannot bleed into the reconstructed colour at its boundary.
    def blur(values):
        layer = Image.fromarray(np.clip(values*255,0,255).astype('uint8'))
        return np.asarray(layer.filter(ImageFilter.GaussianBlur(radius*S)),float)/255
    weight = blur(confidence)
    smooth = np.stack([blur(confidence*channel/255)*255 for channel in ref.transpose(2,0,1)],axis=2)
    smooth /= np.maximum(weight[...,None],.006)
    return mix(base,smooth,strength*weight)


def paint_part(name, rect, projected, mask):
    x, y, w, h = rect
    box = (x, y, x+w, y+h)
    size = (w*S, h*S)
    ref = np.asarray(projected.crop(box).filter(ImageFilter.MedianFilter(3)).resize(size, Image.BICUBIC), float)
    coverage = np.asarray(mask.crop(box).resize(size, Image.BILINEAR), float)/255
    Y, X = (np.indices((size[1], size[0])) + .5)/S
    u, v = X/w, Y/h
    def spot(cx, cy, rx, ry):
        return np.exp(-((u-cx)/rx)**2-((v-cy)/ry)**2)
    if name in ('torso', 'skirt', 'hips'):
        panels = 1 if name == 'hips' else 2
        widths = [w//panels, w-w//panels] if panels == 2 else [w]
        cloth = np.concatenate([material(folds, pw, h, LINEN, seed=8+i*6, n=5,
                               strength=1.4, spread=17, round_=.23, drop=.15)
                               for i, pw in enumerate(widths)], axis=1)
        cloth = mix(cloth, material(weave,w,h,LINEN,cell=2.5,seed=14), .19)*.89
        # Projected skin, accessories, skirt tails and existing trim fall outside
        # the clean linen sample. Restore those areas from the shaded cloth.
        good = (ref[:,:,0]-ref[:,:,1]<59) & (ref[:,:,1]>86) & (ref[:,:,2]>49)
        if name == 'skirt':
            good &= (v<.82)
        a = underpaint(cloth,ref,coverage*good,.65,1.45)
        # A few slubs interrupt the horizontal and vertical linen yarns.
        warp = np.cos(2*np.pi*(X/2.4+.09*np.sin(Y*.83)))
        weft = np.cos(2*np.pi*(Y/2.9+.11*np.sin(X*.65)))
        a *= (1+.023*warp+.026*weft)[...,None]
        if name == 'skirt':
            a *= (.97-.10*v**3-.28*np.exp(-(v/.27)**2))[...,None]
            hem = 50.2 + 1.05*np.cos(2*np.pi*u*2+.4)
            period = (X + .3*np.sin(Y*.22)) % 8
            step = np.where(period<4,hem-1.4,hem+.7)
            border = (abs(Y-step)<.68) | ((np.minimum(abs(period-4),np.minimum(period,8-period))<.64)&(Y>hem-1.4)&(Y<hem+.7))
            a = mix(a,rgb('#a65b37')*(.9+.15*warp[...,None]), border*.96)
        if name == 'torso':
            a *= (.79-.15*v**2)[...,None]
            cx = np.where(u<.5,.25,.75)
            collar = 6.2-(abs(u-cx)/.15)**2*5.7 - (u>.5)*2.1
            a = mix(a,rgb(SKIN)*(.68+.16*v[...,None]),Y<collar)
            a = mix(a,a*.65,abs(Y-collar-.6)<.68)
            stitches = (abs(Y-collar-1.65)<.55)&((X+Y*.44)%2.6<1.4)
            a = mix(a,rgb('#b69a70'),stitches*.92)
    elif name == 'sash':
        a = material(weave,w,h,'#a45734',cell=2,round_=.18)
        tails = Y<15.8
        phase = (Y*np.where(tails,1.45,.92)+.35*np.sin(2*np.pi*u*3)) % 6.2
        a = mix(a,rgb('#4b2e24'),(phase<2)*.85)
        a = mix(a,rgb('#ddba81'),((phase>2)&(phase<2.7))*.74)
        a *= (.99-.18*((X+.3*np.sin(Y))%7<2))[...,None]
        fringe = tails & (Y>13+1.6*np.cos(X*1.5))
        a = mix(a,rgb('#573827'),fringe*(.5+.35*np.cos(X*3)))
    else:
        shade = .86+.16*np.cos((u-.5)*2*np.pi)
        if name.startswith('shin'):
            shade += .11*spot(.48,.12,.20,.13)+.12*spot(.53,.54,.13,.36)-.12*spot(.47,.27,.24,.07)
        elif name.startswith('forearm'):
            shade += .10*spot(.5,.4,.20,.38)-.11*spot(.5,.08,.3,.09)
        elif name.startswith('uparm'):
            shade += .1*spot(.5,.2,.24,.16)-.10*spot(.45,.90,.25,.12)
        elif name.startswith('thigh'):
            shade -= .24*(1-v)
        a = rgb(SKIN)*np.power(shade[...,None],[1,1.22,1.45])
        valid = (ref[:,:,0]>110)&(ref[:,:,0]-ref[:,:,1]>40)&(ref[:,:,1]-ref[:,:,2]>24)
        a = underpaint(a,ref,coverage*valid,.63,1.35)
        if name.startswith(("uparm","forearm","shin","thigh")):
            a *= .93
        if name.startswith('hand'):
            for k in range(1,4):
                t = u-(.18+k*.16+.045*np.sin(4*v+k))
                a *= (1-.37*np.exp(-(t/.031)**2)*np.clip((v-.54)*4,0,1))[...,None]
            a *= (1+.08*np.sin(u*29)*np.exp(-((v-.63)/.10)**2))[...,None]
        if name.startswith('foot'):
            sole = v>.76+.025*np.cos(5*u)
            toe = abs(u-(.33+.14*(v-.5)))<.088
            back = abs(u-(.76-.44*(v-.3)))<.066
            a = mix(a, material(leather,w,h,'#633a26',seed=7),sole|toe|back)
            a *= (1-.27*(v>.92))[...,None]
        if name.startswith('shin'):
            a = mix(a,material(leather,w,h,'#69402b',seed=3), (v>.864)&(v<.968))
    if name.endswith('_L') and name.split('_')[0] in ('shin','uparm','forearm','thigh') or name in ('sash','hips'):
        seam = (a[:,:S]+a[:,-S:][:,::-1])*.5
        a[:,:S] = seam
        a[:,-S:] = seam[:,::-1]
    # Expand value differences without shifting the dye or skin hues.
    value = a.mean(axis=2)
    a *= np.clip(1 + (.27 if name == 'sash' else .64)*(value-105)/np.maximum(value,1), .54, 1.22)[...,None]
    return pixels(a)


def main():
    layout = json.loads((ROOT/'islands.json').read_text())
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize(tuple(d*S for d in base.size),Image.NEAREST)
    projected = Image.open(ROOT/'texture_projected.png').convert('RGB')
    mask = Image.open(ROOT/'texture_projected_mask.png').convert('L')
    for island in layout['islands']:
        name, rect = island['part'], island['rect']
        if island['shares'] or name in ('head','hair','neck','mouth'):
            continue
        canvas.paste(paint_part(name,rect,projected,mask),(rect[0]*S,rect[1]*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    img = paint_head(ROOT,img,skin=SKIN,iris='#4a2a1a',hair='#2a2020',
                     smile=0,brow_tilt=0,brow_weight=.82,contrast=1,lash=.73,
                     blush=0,eye_open=1.19,socket_depth=.78,sclera='#dfceae')
    img.save(ROOT/'texture.png')


if __name__ == '__main__':
    main()

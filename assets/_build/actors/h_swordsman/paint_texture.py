"""Paint the wandering swordsman's 256 x 128 atlas from the kit's UV layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = '#8a5a3c'
WOOL = '#3e5040'


def material(fn, w, h, colour, **options):
    tile = Image.new('RGB', (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **options)
    return np.asarray(tile, dtype=float)


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def mix(base, paint, coverage):
    return base + (paint-base)*np.clip(coverage, 0, 1)[..., None]


def ridge(distance, width):
    return np.exp(-(distance/width)**2)


def paint_blade(w, h):
    y, x = (np.indices((S*h, S*w))+.5)/S
    # Long edges in local UV pixels, from the guard to their shared tip.
    left = np.interp(y, [1.75, 32.76, 39.93, 42.5], [.5, 10.68, 13.78, 15.5])
    right = np.interp(y, [.5, 31.55, 39.28, 42.5], [3.5, 13.57, 15.33, 15.5])
    centre = (left+right)/2
    length = np.clip((y-1.13)/(42.5-1.13), 0, 1)
    steel = mix(rgb('#b6bcc0'), rgb('#727b84'), length)
    fuller = ridge(x-centre, .64)*np.clip((2/3-length)/.06, 0, 1)
    steel -= 24*fuller[..., None]
    edges = np.maximum(ridge(x-left, .60), ridge(x-right, .60))
    steel += 20*edges[..., None]
    tile = Image.fromarray(steel.round().astype('uint8'))
    return tile.resize((w, h), Image.LANCZOS)


def buckle(base, x, y, cx, cy, w, h):
    # Raised rectangular iron frame with an open centre and a single tongue.
    dx, dy = x-cx, y-cy
    outline = np.maximum(abs(dx)-w/2, abs(dy)-h/2)
    base = mix(base, rgb('#201d1b'), ridge(outline, 1.1))
    iron = rgb('#878780') * (0.92-0.23*dy[..., None]/h)
    base = mix(base, iron, ridge(outline, .52))
    return mix(base, rgb('#a4a095'), ridge(dy, .44)*(dx >= -.4)*(dx <= w/2))


def paint(part):
    name = part['part']
    _, _, w, h = part['rect']
    y, x = (np.indices((S*h, S*w))+.5)/S
    u, v = x/w, y/h
    colour = part['color']
    if name == 'torso':
        split = 42
        front = material(folds, split, h, WOOL, seed=12, n=5, strength=1.6)
        back = material(folds, w-split, h, WOOL, seed=31, n=5, strength=1.5)
        tex = np.concatenate((front, back), axis=1)
        centre = 21
        half_open = 1.0 + 7.1*np.maximum(1-y/47, 0)**1.3
        edge = abs(x-centre)-half_open
        shirt = material(folds, w, h, '#2e2c30', seed=17, direction=35)
        tex = mix(tex, shirt, .5-edge)
        tex = mix(tex, rgb('#272c24'), ridge(edge-.8, 1.4))
        tex = mix(tex, rgb('#96825b')*(1-.24*v[..., None]), ridge(edge, .76))
        spine = x-62
        tex *= (1-.38*ridge(spine, 2.8))[..., None]
        tex = mix(tex, rgb('#232f26'), ridge(spine, .52))
        # Back projection is read as a back view, with the right shoulder on the right.
        strap = x-(75-.52*y)
        hide = material(leather, w, h, '#634832', seed=11)
        tex *= (1-.45*ridge(strap-2.7, 1.2))[..., None]
        tex = mix(tex, hide, 3.35-abs(strap))
        tex = mix(tex, rgb('#927152'), .72*ridge(strap+2.1, .50))
        belt = material(leather, w, h, '#493426', seed=24)
        tex = mix(tex, belt, y-45.4)
        tex *= (1-.34*ridge(y-45.5, .8)-.24*ridge(y-52.8,.7))[..., None]
        tex = mix(tex, rgb('#82644a'), .65*ridge(y-46.6,.5))
        return buckle(tex, x, y, centre, 49.5, 7.2, 4.3)

    if name in ('coat','collar','uparm_L','hips','thigh_L'):
        # Fold direction is measured from horizontal in the material painter.
        seed, direction, n, drop = {
            'coat': (8, 93, 6, .41), 'collar': (21, 78, 3, .34),
            'uparm_L': (6, 52, 3, .28), 'hips': (14, 24, 3, .23),
            'thigh_L': (47, 62, 6, .32)
        }[name]
        tex = material(folds, w,h,colour, seed=seed, direction=direction,
                       spread=14, strength=1.65, n=n, drop=drop)
        if name == 'coat':
            # The missing segments are 3 and 4 of eight around the tube.
            # Give each visible panel its own long folds. The central quarter
            # belongs to the opening and never appears on the mesh.
            for start, seed in [(0, 39), (51, 16)]:
                panel = material(folds,32,h,colour,seed=seed,n=5,direction=87,
                                 spread=10,strength=1.58,round_=.17,drop=.39)
                tex[:,start*S:(start+32)*S] = panel
            edge = np.minimum(abs(x-30.9), abs(x-52.1))
            tex *= (1-.33*(y>53.5)-.2*ridge(edge,1.7))[..., None]
            tex = mix(tex, rgb('#97845a')*(1-.42*v[..., None]), ridge(edge,.93))
        if name == 'collar':
            tex = mix(tex, rgb('#a18c60')*(.74+.26*np.sin(np.pi*u))[..., None],
                      ridge(y-.78,.85))
        return tex

    if name in ('shin_L','foot_L'):
        tex = material(leather,w,h,colour,seed=18)
        if name == 'foot_L':
            tex *= (1-.50*np.clip(y-7.7,0,1))[...,None]
            return tex
        tex *= (1+.32*ridge(x-17,4.5)*ridge(y-22,18))[...,None]
        for cy, slope, span in [(34,.16,10),(39,-.19,8),(45,.11,13)]:
            crease = y-cy-slope*(x-21)-.009*(x-21)**2
            tex *= (1+ridge(x-21,span)*(.35*ridge(crease+1,.8)
                                        -.53*ridge(crease,.72)))[..., None]
        strap = material(leather,w,h,'#584031',seed=4)
        tex = mix(tex,strap,3.1-abs(y-8))
        tex *= (1-.37*ridge(y-11,.86))[...,None]
        return buckle(tex,x,y,28,8,5.4,3.9)

    if name in ('forearm_L','sword_hilt'):
        linen = name == 'forearm_L'
        fn = folds if linen else leather
        tex = material(fn,w,h,colour,seed=9)
        pitch = 5.55 if linen else 3.45
        phase = (y/pitch-u+.12*np.sin(2*np.pi*u)+.06*np.sin(y*.36)) % 1
        tex *= (.76+.29*phase-.35*ridge(phase-.09,.15)
                +.12*ridge(phase-.81,.13))[...,None]
        if not linen:
            guard = material(metal,w,h,'#55565a',seed=23)
            tex = mix(tex, guard, (y>=20.1))
            cap = material(metal,w,h,'#797a79',seed=7)
            cap *= (.72+.42*ridge(y-1.8,1.15))[...,None]
            tex = mix(tex, cap, (y<4.15))
        return tex

    if name == 'hand_L':
        value = (.75+.25*ridge(x-7,5))*(1-.17*v)-.22*ridge(y,2)
        for finger in range(4):
            cx = 3.05+2.68*finger-.10*np.maximum(y-13,0)
            cy = 12.6+.32*abs(finger-1)
            value += .19*ridge(x-cx,1.08)*ridge(y-cy,1.7)
            if finger < 3:
                value -= .38*ridge(x-cx-1.3,.5)*np.clip((y-cy)/3,0,1)
        return rgb(SKIN)*np.maximum(value,.25)[...,None]**np.array([1,1.25,1.45])

    if name == 'sword':
        # Retain the original steel sample for the atlas-wide adaptive palette.
        # Changing its histogram would recolour the other islands.
        left = np.interp(y,[1.75,32.76,39.93,42.5],[.5,10.68,13.78,15.5])
        right = np.interp(y,[.5,31.55,39.28,42.5],[3.5,13.57,15.33,15.5])
        centre = (left+right)/2
        tex = material(metal,w,h,colour,seed=29)
        tex = mix(tex,rgb(colour), .42+0*u)
        tex *= (1-.57*ridge(x-centre,.56)*np.clip((40-y)/4,0,1))[...,None]
        for boundary,light in [(left,'#cad0d2'),(right,'#e1ded5')]:
            tex = mix(tex,rgb(light),ridge(x-boundary,.82))
        for cy, offset in [(7,-1.2),(17,.57),(24,1.4),(30,-.8)]:
            tex *= (1-.62*ridge(y-cy,.65)*ridge(x-centre-offset,.68))[...,None]
        return tex
    raise ValueError(name)


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize(tuple(S*n for n in base.size), Image.NEAREST)
    tiles = []
    face_parts = {'head','neck','hair','mouth','ears'}
    for part in layout['islands']:
        if part['shares'] or part['part'] in face_parts:
            continue
        x,y,w,h = part['rect']
        tile = Image.fromarray(np.clip(paint(part),0,255).astype('uint8'))
        canvas.paste(tile,(x*S,y*S))
        tiles.append((part,tile))
    img = canvas.resize(base.size,Image.LANCZOS)
    # Restore padding from the base after filtering the full atlas.
    coverage = Image.new('1',base.size)
    for entry in layout['islands']:
        px,py,pw,ph = entry['rect']
        coverage.paste(1,(px,py,px+pw,py+ph))
    img = Image.composite(img,base,coverage)
    for part,tile in tiles:
        x,y,w,h = part['rect']
        # Filter borders locally so a packed neighbour cannot tint an edge.
        reduced = tile.resize((w,h),Image.LANCZOS)
        if part['uv'] == 'tube':
            reduced.paste(reduced.crop((0,0,1,h)),(w-1,0))
        img.paste(reduced,(x,y))
    img = img.quantize(colors=256,dither=Image.NONE).convert('RGB')
    sword = next(p for p in layout['islands'] if p['part'] == 'sword')
    sx, sy, sw, sh = sword['rect']
    img.paste(paint_blade(sw, sh), (sx, sy))
    # Pin a corner highlight on each plain buckle at the final sampling size.
    img.putpixel((147,47),(169,166,151))
    img.putpixel((237,6),(150,147,135))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#3a2a1a',hair='#221e1e',
                     brow_tilt=.6,brow_weight=1.4,smile=0,contrast=1.2,lash=.8)
    hair = next(p for p in layout['islands'] if p['part']=='hair')
    x,y,w,h = hair['rect']
    img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()

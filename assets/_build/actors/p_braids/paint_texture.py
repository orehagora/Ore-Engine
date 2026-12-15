"""Paint the twin-braid donor's fixed UV atlas using its read-only PS1 kit."""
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
TAU = 2 * np.pi


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5) / (w*S), (y + .5) / (h*S)


def pixels(a):
    return Image.fromarray(np.clip(a.round(), 0, 255).astype('uint8'))


def bell(x):
    return np.exp(-x*x)


def hair_patch(w, h):
    u, v = grid(w, h)
    # The shell maps its short fringe to the centre and its nape to the seam.
    # Curve fine locks away from the part, then straighten them by the ears.
    distance = abs(u - .5)
    sweep = distance - .19 * (1 - np.exp(-4*v)) * np.sin(TAU*distance)
    lock = 24*sweep + .14*np.sin(31*sweep)
    filaments = .12*np.cos(TAU*lock) + .08*np.cos(TAU*(49*sweep + .16*np.sin(33*sweep)))
    sheen = bell((v - .24 - .23*np.sin(TAU*distance))/.18)
    smooth = .87 - .31*v + .38*sheen + filaments*(.8 + sheen)
    smooth -= .41*bell(distance/.012)*np.exp(-3*v)
    smooth += .25*bell((distance-.025)/.013)*np.exp(-4*v)

    # At game scale each diagonal represents a bundle. Offset the two halves
    # of a crossing so one lock appears to pass under the next.
    side = np.tanh((u-.5)/.025)
    phase = v*4.1 + 1.88*np.sin(np.pi*distance) + .17*side + .04*np.sin(11*v)
    lobe = (.5 + .5*np.cos(TAU*(phase-.12)))**1.4
    groove = (.5 + .5*np.cos(TAU*(phase-.63)))**4
    plait = .71 + .64*lobe - .32*groove + .12*np.sin(TAU*(3*phase+.3*sweep))
    plait += .22*lobe*bell((distance-.105)/.07)*(.6+.4*np.sin(19*v+side))
    plait *= 1 - .27*(1-np.cos(TAU*distance))/2
    blend = np.clip((v-.16)/.23, 0, 1) * (.32 + .68*bell((distance/.27)**2))
    value = smooth*(1-blend) + plait*blend
    value += .19*bell((lock - np.round(lock))/.13)*sheen
    # The penultimate pair of braid rings encloses the dark tie.
    value = np.where((v >= 30/35) & (v < 32/35), .32+.12*bell(distance/.24), value)
    value = np.where(v >= 32/35, .82-.42*(v-32/35)*35/3+filaments, value)
    return pixels(value[..., None]*ImageColor.getrgb(HAIR))


def cloth_patch(part, w, h, colour, seed):
    big = Image.new('RGB', (w*S, h*S))
    u, v = grid(w, h)
    if part == 'torso':
        split = w//2
        for i, (x, width) in enumerate(((0, split), (split, w-split))):
            on_canvas(folds, x, 0, width, h, colour, big, n=5, seed=seed+i,
                      direction=72+25*i, spread=24, strength=1.05)
        # Elliptical ribbed crew neck follows the projected neck opening.
        dx = ((u*2) % 1 - .5)*2
        edge = np.where(u < .5, 5.3, 4.4) - 17*dx**2
        depth = v*h - edge
        shade = np.where(depth < 0, .60, 1.) + .12*bell(depth/.55)
        shade *= 1 - .13*(u>.5)*bell(dx/.18)*bell((v-.44)/.33)
    elif part == 'foot_L':
        on_canvas(leather, 0, 0, w, h, colour, big, seed=seed)
        shade = np.where(v>.83, .51, 1.) + .21*bell((v-.81)/.045)
    else:
        on_canvas(folds, 0, 0, w, h, colour, big, seed=seed,
                  n=5 if part=='hips' else 3, direction=68, spread=23,
                  strength=1.05 if w>20 else .72)
        shade = np.ones_like(v)
        if part == 'forearm_L':
            shade = np.where(v*h>27, .67, 1.) + .10*bell((v*h-28)/.45)
        if part == 'hips':
            shade *= 1 - .22*np.exp(-v*11)
    return pixels(np.asarray(big)*shade[..., None])


def hand(w, h):
    u, v = grid(w, h)
    light = .73 + .27*bell((u-.53)/.40) - .11*bell(v/.14)
    light -= .09*bell((v-.49-.045*u)/.06)
    for i, centre in enumerate((.21,.42,.63)):
        track = centre + .17*(1-v)
        light -= .36*bell((u-track)/.031)*np.clip((v-.48-i*.025)*5,0,1)
        light += .07*bell((u-track-.09)/.05)*bell((v-.83)/.08)
    return pixels(ImageColor.getrgb(SKIN)*light[...,None]**np.array([1.,1.25,1.45]))


def bare_scalp(img, rect):
    x, y, w, h = rect
    yy, xx = np.mgrid[:h,:w]
    side = np.minimum(xx, w-1-xx)
    original = np.array(img.crop((x,y,x+w,y+h)), float)
    # Cover the helper's sideburn polygons and its antialiased top edge.
    weight = np.maximum(np.clip((11-side)/3,0,1)*np.clip((57-yy)/4,0,1),
                        np.clip((9-yy)/4,0,1))
    light = .97 - .17*(1-2*side/w)**2 - .12*np.exp(-yy/10)
    skin = ImageColor.getrgb(SKIN)*light[...,None]**np.array([1.,1.25,1.45])
    # Continue the surrounding temple and cheek tones into the sideburns.
    # Sampling outside the eye boxes keeps the lash line clear.
    adjacent = original[yy, np.clip(xx, 9, w-10)]
    temple = adjacent * (1 - .09*np.clip((9-side)/9,0,1))[...,None]
    forehead = np.clip((14-yy)/7,0,1)[...,None]
    repaired = temple*(1-forehead) + skin*forehead
    img.paste(pixels(original+(repaired-original)*weight[...,None]), (x,y))


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S), Image.NEAREST)
    entries = {e['part']: e for e in layout['islands'] if not e['shares']}
    patches = {}
    for seed, (part, e) in enumerate(entries.items(), 7):
        x,y,w,h = e['rect']
        if part in ('head','mouth','neck'):
            continue
        if part == 'hair':
            patch = hair_patch(w,h)
        elif part == 'hand_L':
            patch = hand(w,h)
        else:
            patch = cloth_patch(part,w,h,e['color'],seed)
        patches[part] = patch
        canvas.paste(patch,(x*S,y*S))
    small = canvas.resize(base.size, Image.LANCZOS)
    # Clamp filter taps at each island edge to avoid sampling adjacent skin or cloth.
    for part, patch in patches.items():
        x,y,w,h = entries[part]['rect']
        tile = patch.resize((w,h), Image.LANCZOS)
        if entries[part]['uv']=='tube' or part=='hair':
            tile.paste(tile.crop((0,0,1,h)),(w-1,0))
        small.paste(tile,(x,y))
    img = small.quantize(colors=256, dither=Image.NONE).convert('RGB')
    img = paint_head(MODEL_DIR,img,skin=SKIN,hair=HAIR,iris='#4a3a2a',
                     contrast=1.05,brow_tilt=0,brow_weight=1.1,smile=.3,
                     grin=0,lash=.8,blush=.19,hairline=0,fringe=0)
    bare_scalp(img, entries['head']['rect'])
    x,y,w,h = entries['hair']['rect']
    # Quantize brightness alone so the kit's cap pass and atlas palette cannot
    # introduce a second hue into either braid.
    values = patches['hair'].convert('L').resize((w,h),Image.LANCZOS)
    gray = np.asarray(values.quantize(colors=64,dither=Image.NONE).convert('L'))
    tone = np.array(ImageColor.getrgb(HAIR))
    hair = pixels(gray[...,None]*tone/tone.dot([.299,.587,.114]))
    hair.paste(hair.crop((0,0,1,h)),(w-1,0))
    img.paste(hair,(x,y))
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()



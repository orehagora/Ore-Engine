"""Paint the donor's final UV layout. Run with Python, Pillow and NumPy."""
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
S = 4
SKIN = '#d09a74'
HAIR = '#5a4636'
TAU = 2 * np.pi


def rgb(colour):
    return np.array(ImageColor.getrgb(colour))


def bitmap(a):
    return Image.fromarray(np.uint8(np.clip(np.rint(a), 0, 255)))


def bell(offset, width):
    return np.exp(-(offset / width) ** 2)


def hair_values(u, v):
    # Smoothly sweep the shafts sideways near the crown. Periodic distances
    # keep every lock continuous around the back of both wrapped surfaces.
    shaft = (u + .080 * np.sin(TAU * u) * (1-v)**1.5
             + .024 * np.sin(TAU * (u + .6*v)) * v)
    front = .5 - .5 * np.cos(TAU * u)
    sheen = bell(v - .32 - .09*np.cos(TAU*(u-.1)), .21)
    value = .64 + .37*front + .44*sheen - .24*v + .10*np.cos(5*TAU*shaft)*(.4+.6*sheen)
    rng = np.random.RandomState(29)
    for i in range(29):
        centre = (i + rng.uniform(-.33, .33)) / 29
        d = (shaft - centre + .5) % 1 - .5
        width = rng.uniform(.0045, .011)
        value -= rng.uniform(.20, .41) * bell(d, width)
        value += (.09 + .21*sheen) * bell(d + width*1.4, width*.9)
        if i in (4, 10, 13, 19, 23):
            value += .65 * bell(d + width*1.3, .010) * bell(v-(.32+.12*np.sin(i)), .24)
    # The tie shares the whole unwrap. A narrow band at the ponytail root
    # and a dark terminal row also shade the two ends of the tie.
    value *= 1 - .51*bell(v-.036, .045) - .34*bell(v-1, .12)
    return value


def tile(part, rect, colour):
    _, _, w, h = rect
    W, H = w*S, h*S
    yy, xx = np.mgrid[:H, :W]
    u, v = (xx+.5)/W, (yy+.5)/H
    if part == 'hair':
        return bitmap(hair_values(u, v)[..., None] * rgb(HAIR))
    if part == 'hand_L':
        value = .98 - .29*(2*u-1)**2 - .13*v + .10*bell(v-.52, .12)
        for centre in (.32, .51, .71):
            path = centre + .045*(.7-v)
            value -= .33*bell(u-path, .028)*np.clip((v-.47)*6, 0, 1)
        for centre in (.24, .42, .61, .78):
            value += .10*bell(u-centre, .046)*bell(v-.86, .06)
        return bitmap(rgb(SKIN) * value[..., None]**[1, 1.32, 1.7])
    material = Image.new('RGB', (W, H))
    if part == 'torso':
        half = w//2
        for x, width, seed in ((0, half, 12), (half, w-half, 39)):
            on_canvas(folds, x, 0, width, h, colour, material,
                      n=5, strength=.79, direction=67, spread=31, seed=seed)
        panel = np.where(xx<half*S, u*w/half, (u*w-half)/(w-half))
        neckline = 2 + np.where(xx<half*S, 4, 2)*bell(panel-.5, .24)
        tone = np.where(yy/S < neckline, .67, 1.) + .12*bell(yy/S-neckline, .55)
        tone -= .09*bell(panel-.5, .12)*bell(v-.53, .36)*(xx>=half*S)
    elif part == 'foot_L':
        on_canvas(leather, 0, 0, w, h, colour, material, seed=9)
        tone = 1 + .33*bell(u-.23, .18)*bell(v-.53, .18)
        tone *= np.where(v>.84, .52, 1) + .21*bell(v-.80, .04)
    else:
        seed = {'hips':7, 'thigh_L':22, 'shin_L':27, 'forearm_L':20, 'uparm_L':9}[part]
        on_canvas(folds, 0, 0, w, h, colour, material,
                  strength=.94, n=5 if part=='hips' else 3, direction=69, spread=28, seed=seed)
        tone = np.ones_like(u)
        if part == 'hips':
            tone *= 1 - .25*bell(v-.05, .09) - .16*bell(u-.5,.055)*v
        if part == 'forearm_L':
            tone *= np.where(yy/S >= h-3, .67, 1.) + .14*bell(yy/S-h+2.3, .4)
    return bitmap(np.asarray(material)*tone[..., None])


def clear_scalp(img, rect):
    x, y, w, h = rect
    yy, xx = np.mgrid[:h, :w] + .5
    side = np.abs(2*xx/w-1)
    # Replace the helper's top line and temple polygons, feathering into
    # its own skin shading outside the eyes and calm arched brows.
    top = np.clip((.30-yy/h)/.15, 0, 1)
    temples = np.clip((side-.65)/.12, 0, 1)*np.clip((.80-yy/h)/.09, 0, 1)
    mask = np.maximum(top, temples)[..., None]
    value = (1-.42*side**2) * (1-.12*bell(yy/h, .19))
    colour = rgb(SKIN) * value[..., None]**[1, 1.32, 1.7]
    old = np.asarray(img.crop((x,y,x+w,y+h)))
    img.paste(bitmap(mask*colour + (1-mask)*old), (x,y))


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    entries = {e['part']: e for e in layout['islands'] if not e['shares']}
    atlas = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    for part, entry in entries.items():
        if part in ('head', 'mouth', 'neck'):
            continue
        x,y,w,h = entry['rect']
        # Shrink each region with clamped borders to exclude adjacent islands.
        small = tile(part, entry['rect'], entry['color']).resize((w,h), Image.LANCZOS)
        if part == 'hair':
            # Reserve a one-hue ramp so palette reduction cannot borrow skin or cloth.
            level = np.rint(np.asarray(small)[:,:,0].astype(float)/3)*3
            hair = bitmap(level[...,None]*rgb(HAIR)/rgb(HAIR)[0])
            small = hair
        atlas.paste(small, (x,y))
    atlas = atlas.quantize(colors=256, dither=Image.NONE).convert('RGB')
    atlas = paint_head(MODEL_DIR, atlas, skin=SKIN, iris='#4a3a2a', hair=HAIR,
                       contrast=1.05, brow_tilt=0, brow_weight=1.1, smile=.3,
                       grin=0, lash=.8, blush=.19, hairline=0, fringe=0)
    clear_scalp(atlas, entries['head']['rect'])
    atlas.paste(hair, tuple(entries['hair']['rect'][:2]))
    for entry in entries.values():
        if entry['uv']=='tube' or entry.get('hair_shell'):
            x,y,w,h = entry['rect']
            atlas.paste(atlas.crop((x,y,x+1,y+h)), (x+w-1,y))
    atlas = sync_mouth_frames(MODEL_DIR, atlas)
    atlas.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()



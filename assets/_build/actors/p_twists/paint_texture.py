"""Paint the p_twists atlas at its final UV coordinates."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
DATA = json.loads((ROOT / 'islands.json').read_text())
ISLAND = {i['part']: i for i in DATA['islands'] if not i['shares']}
S = 4
SKIN = '#d09a74'
HAIR = '#5a4636'
TAU = 2 * np.pi


def rgb(array):
    return Image.fromarray(np.clip(np.rint(array), 0, 255).astype('uint8'))


def grid(w, h):
    v, u = np.mgrid[0:h*S, 0:w*S]
    return u / (w*S-1), v / (h*S-1)


def twists(entry):
    x, y, w, h = entry['rect']
    u, v = grid(w, h)
    # The cap uses only the crown and side polygons. The lock tubes use
    # the entire rectangle, so both scales of curl coexist in those polygons.
    shell = Image.new('L', (w*S, h*S))
    pen = ImageDraw.Draw(shell)
    for poly in entry['polys']:
        pen.polygon([((a-x)*S, (b-y)*S) for a, b in poly], fill=255)
    cap = np.asarray(shell.filter(ImageFilter.GaussianBlur(2*S))) / 255
    wind = 3*u + 3.8*v + .17*np.sin(TAU*(u+v)) + .07*np.sin(TAU*(4*u-v))
    ridge = (.5 + .5*np.cos(TAU*wind))**.8
    fibre = (23*u + .45*np.sin(TAU*wind) + .28*np.sin(TAU*(3*u-v))
             + .30*np.sin(TAU*(5*u+.3*v)))
    strands = (.5 + .5*np.cos(TAU*fibre))**3
    light = .38 + .62*(.5-.5*np.cos(TAU*(u+.09)))**.65
    sheen = np.exp(-((v-.25)/.38)**2)
    value = .30 + light*(.20 + .69*ridge + (.21+.36*sheen)*strands)
    curl = np.sin(TAU*(9*u + .72*np.sin(TAU*(4*v+2*u))))
    value *= 1 + cap*(-.20 + .14*curl)
    for center, height in ((.29,.21), (.43,.39), (.56,.23), (.64,.53)):
        glint = np.exp(-((u-center-.022*np.sin(TAU*v))/.022)**2
                       - ((v-height)/.16)**2)
        value += .52*glint*strands*(.35+.65*ridge)
    value *= (.84+.16*sheen) * (1-.50*v**5)
    return rgb(value[..., None]*np.array(ImageColor.getrgb(HAIR)))


def cloth(name, w, h):
    tile = Image.new('RGB', (w*S, h*S))
    u, v = grid(w, h)
    gain = np.ones_like(u)
    if name == 'torso':
        half = w//2
        for start, width, seed in [(0, half, 12), (half, w-half, 27)]:
            on_canvas(folds, start, 0, width, h, '#4a4a50', tile,
                      seed=seed, n=6, direction=67, spread=35)
        cx = np.where(u<.5, .25, .75)
        collar = (v/.075)**2 + ((u-cx)/.12)**2
        gain *= (1 - .17*np.exp(-collar/.65)
                 - .32*np.exp(-((collar-.72)/.26)**2)
                 + .14*np.exp(-((collar-1.13)/.22)**2))
        gain *= 1-.13*np.exp(-((u-.75)/.035)**2 - ((v-.49)/.38)**2)
    elif name == 'headband':
        on_canvas(weave, 0, 0, w, h, '#3c3c78', tile, cell=2)
        x, y, _, _ = ISLAND[name]['rect']
        pen = ImageDraw.Draw(tile)
        for quad in ISLAND[name]['polys'][12:24]:
            q = np.array(quad)
            ends = .47*q[:2] + .53*q[3:1:-1]
            pen.line([tuple((p-[x,y])*S) for p in ends], fill='#77779b', width=3)
    elif name == 'foot_L':
        on_canvas(leather, 0, 0, w, h, '#654732', tile, seed=7)
        gain *= 1-.47*(v>.84) + .23*np.exp(-((v-.79)/.06)**2)
    else:
        sleeve = name in ('uparm_L', 'forearm_L')
        seed = ['hips','thigh_L','shin_L','uparm_L','forearm_L'].index(name)+6
        on_canvas(folds, 0, 0, w, h, '#4a4a50' if sleeve else '#3a3a42',
                  tile, seed=seed, n=5 if name=='hips' else 3, direction=66, spread=23)
        if name == 'forearm_L':
            gain *= 1-.39*(v>.962)
        if name == 'hips':
            gain *= 1-.16*np.exp(-v/.07)
    return rgb(np.asarray(tile)*gain[..., None])


def hand(w, h):
    u, v = grid(w, h)
    light = .74+.26*np.sin(np.pi*u)-.13*v
    for i, divider in enumerate((.28,.49,.69)):
        line = divider + .07*(1-v)
        light -= .40*np.exp(-((u-line)/.032)**2)*np.clip((v-.51+i*.025)*5,0,1)
    for cx in (.19,.4,.6,.8):
        light += .11*np.exp(-((u-cx)/.085)**2-((v-.58)/.08)**2)
        light += .07*np.exp(-((u-cx)/.05)**2-((v-.90)/.045)**2)
    return rgb(np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.25,1.45])


def bare_scalp(img):
    x,y,w,h = ISLAND['head']['rect']
    face = np.array(img.crop((x,y,x+w,y+h)), dtype=float)
    # Extend adjacent clean temple skin through the painter's sideburns.
    for row in range(53):
        for side in (face, face[:, ::-1]):
            fade = np.clip((53-row)/3, 0, 1)
            for col in range(9):
                amount = fade*np.clip((9-col)/2, 0, 1)
                skin = side[row,9]*(.82+.18*col/9)
                side[row,col] += amount*(skin-side[row,col])
    for row in range(6):
        face[row] = face[6]*(.88+.12*row/6)
    img.paste(rgb(face), (x,y))


def main():
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    big = base.resize((base.width*S, base.height*S), Image.NEAREST)
    tiles = {}
    for name, entry in ISLAND.items():
        x,y,w,h = entry['rect']
        if name in ('head','neck','mouth'):
            continue
        if name == 'hair':
            tile = twists(entry)
        elif name == 'hand_L':
            tile = hand(w,h)
        else:
            tile = cloth(name,w,h)
        big.paste(tile,(x*S,y*S))
        tiles[name] = tile.resize((w,h), Image.LANCZOS)
    img = big.resize(base.size,Image.LANCZOS)
    # Clamp resampling at island boundaries to keep neighbours out of hems.
    for name,tile in tiles.items():
        x,y,w,h = ISLAND[name]['rect']
        if ISLAND[name]['uv']=='tube':
            tile.paste(tile.crop((0,0,1,h)), (w-1,0))
        img.paste(tile,(x,y))
    img = img.quantize(colors=256,dither=Image.NONE).convert('RGB')
    img = paint_head(ROOT,img,skin=SKIN,hair=HAIR,iris='#4a3a2a',contrast=1.05,
                     brow_tilt=0,brow_weight=1.1,smile=.3,grin=0,lash=.8,hairline=0,fringe=0)
    bare_scalp(img)
    # Keep the donor's palette on one RGB ray, even in the deepest grooves.
    value = np.round(np.asarray(tiles['hair'])[:,:,0].astype(float)/3)*3/90
    img.paste(rgb(value[...,None]*ImageColor.getrgb(HAIR)),tuple(ISLAND['hair']['rect'][:2]))
    sync_mouth_frames(ROOT,img).save(ROOT/'texture.png')


if __name__ == '__main__':
    main()

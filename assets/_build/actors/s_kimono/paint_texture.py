"""Paint s_kimono from its generated UV layout. Run with Python and Pillow/numpy."""
import json
import math
from pathlib import Path
import random
import sys

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

ROOT = Path(__file__).resolve().parent
BIG = 4
INDIGO = '#3a5a7a'
CREAM = '#d0ccc4'
SKIN = '#d7a07c'
RED = '#a83a3a'


def rgb(value):
    return np.array(ImageColor.getrgb(value), dtype=float)


class Panel:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.y, self.x = (np.mgrid[:h*BIG, :w*BIG] + .5) / BIG
        self.u, self.v = self.x / w, self.y / h
        self.light = .64 + .36 * np.sin(np.pi * self.u)
        self.color = np.zeros((*self.x.shape, 3))

    def material(self, fn, color, **kw):
        tile = Image.new('RGB', (self.w*BIG, self.h*BIG))
        on_canvas(fn, 0, 0, self.w, self.h, color, tile, big=BIG, **kw)
        return np.asarray(tile, dtype=float)

    def wash(self, color, mask):
        mask = np.clip(mask, 0, 1)[..., None]
        self.color = self.color * (1-mask) + color * mask

    def dye(self, color, mask):
        self.wash(rgb(color) * self.light[..., None], mask)

    def flower(self, x, y, size, color, opacity, phase, aspect=(1,1)):
        petals = 0
        for i in range(5):
            a = phase + math.tau * i/5
            dx, dy = (self.x-x)/aspect[0], (self.y-y)/aspect[1]
            along = dx*math.cos(a) + dy*math.sin(a)
            across = dy*math.cos(a) - dx*math.sin(a)
            petals = np.maximum(petals, np.exp(-((along/size-.53)/.52)**2
                                               -(across/(size*.35))**2))
        self.dye(color, petals * opacity)
        core = np.exp(-(dx**2 + dy**2)/(size*.24)**2)
        self.dye('#705c4f', core)

    def pattern(self, seed, width, height):
        rng = random.Random(seed)
        for row, top in enumerate(range(2, height, 11)):
            for left in range(2, width, 14):
                x = left + (row%2)*4 + rng.uniform(0, 4)
                y = top + rng.uniform(0, 5)
                if x > width-2 or y > height-2:
                    continue
                if rng.random() < .54:
                    self.flower(x, y, rng.uniform(2, 3), '#c8bda6', .73, rng.random()*3)
                else:
                    # Paired broken wave crests with tapering brush ends.
                    dx = (self.x-x)/4
                    for offset in (0, 1.65):
                        dy = self.y-y-offset+1.2*np.cos(dx*2.1)
                        self.dye('#a7bdc8', .68*np.exp(-(dy/.67)**2-dx**4))


def garment(p, part):
    if part == 'torso':
        mid = p.w*BIG//2
        for index, section in enumerate((slice(0,mid), slice(mid,None))):
            # Make each projected half a separately lit panel.
            panel = Panel((p.color[:,section].shape[1]+BIG-1)//BIG, p.h)
            base = panel.material(folds, INDIGO, seed=7+index, n=4, direction=65, strength=1.5)
            p.color[:,section] = base[:, :p.color[:,section].shape[1]]
        p.pattern(19, 26, 34)
        for center, valid in ((7+.37*p.y, p.y<17), (20-.40*p.y, p.y<37)):
            dist = p.x-center
            for color, width in (('#1d3047', 2.4), ('#62788b', 1.75), (CREAM, .8)):
                p.dye(color, np.clip(width+.5-abs(dist), 0, 1)*valid)
    else:
        skirt = part == 'robe'
        p.color = p.material(folds, INDIGO, n=6 if skirt else 3, direction=87 if skirt else 63,
                             seed={'robe':24,'uparm_L':5,'forearm_L':15}[part],
                             spread=10 if skirt else 23, drop=.36, strength=1.55)
        p.pattern({'robe':23,'uparm_L':6,'forearm_L':21}[part], p.w, p.h-(7 if skirt else 3))
        if skirt:
            distance = p.x-(p.w*.56-2*p.v)
            p.color *= (1-.44*np.exp(-((distance-1)/1.25)**2)
                        +.15*np.exp(-((distance+.65)/.65)**2))[...,None]
            p.color *= (1-.45*np.clip(p.y-(p.h-5),0,1))[...,None]
        if part == 'forearm_L':
            p.dye(CREAM, np.clip(1-abs(p.y-20.2),0,1))
            p.dye('#192432', np.clip(p.y-20.65,0,1))


def braid(p):
    # Interlocking diagonals on both visible halves of the tube.
    angle = math.tau*p.u
    across = np.sin(angle)
    phase = (p.y/7.7-.48*np.abs(across)-.23*(across>0)) * math.tau
    lobe = (.5+.5*np.cos(phase))**1.4
    strands = 2*np.sin(3*phase+4*across)
    sheen = (.65+.35*np.cos(angle))*(1-.2*p.v)
    value = 13 + (12+44*lobe+strands)*sheen
    brush = 18 + (13+10*np.cos(9*angle+1.7*p.v))*sheen
    value = np.where(p.y>53,brush*(1-.38*np.clip((p.y-55)/8,0,1)),value)
    p.color = value[...,None]*np.array([1.07,.99,.96])
    tie = p.y-.45*np.sin(angle)
    p.dye('#662e34', (tie>50.2)&(tie<53.3))
    p.dye('#a15050', np.exp(-((tie-51.3)/.58)**2))


def crown(p):
    # Retain the original underpainting as input to the shared atlas palette.
    p.color = rgb('#354437')*(p.light*(1-.3*p.v))[...,None]
    for i in range(10):
        x = (i*3.7)%p.w
        y = 3+i%3 if i%2 else 11+i%4
        dx = (p.x-x+p.w/2)%p.w-p.w/2
        dy = p.y-y
        leaf = np.exp(-((dx+.45*dy)/1.1)**2-(dy/2.45)**2)
        p.dye('#84916b',leaf)
    # Circumference is compressed into just sixteen texels. Stagger the
    # blossoms vertically and give each flower a shadow between its petals.
    for x,y,size,col in [(1.3,8.4,2.4,'#d8a0b0'),(4.5,6.2,2.2,'#ddd2bb'),
                         (7.6,9.1,2.4,'#c5b5ce'),(10.5,6.3,2.4,'#d8a0b0'),
                         (13.6,8.8,2.2,'#e3d6be')]:
        for offset in (-p.w,0,p.w):
            p.flower(x+offset,y,size,col,1.8,x,aspect=(.7,2.35))


def crown_pixels(w, h):
    tile = Image.new('RGB', (w, h), '#2e4a2a')
    pixels = tile.load()
    for y in range(h):
        for x in range(w):
            row = y % 5
            col = (x + 2 * (y // 5)) % 5
            if (row, col) in ((0, 3), (1, 2), (1, 3), (2, 1), (2, 2), (3, 0)):
                pixels[x, y] = ImageColor.getrgb('#3b5832' if col % 2 else '#4a6a3a')

    # Each stamp is tall in UV space to compensate for the thin front projection.
    blossom = ('.r..', '.p..', '.pr.', 'pyp.',
               'rypr', '.pp.', '..p.', '..r.')
    pink = ('#d890a8', '#945b70')
    cream = ('#e0d8c0', '#99896e')
    lilac = ('#b8a0d0', '#796688')
    for i, (petal, rim) in enumerate((pink, cream, lilac, pink)):
        colors = {'r': rim, 'p': petal, 'y': '#c8a040'}
        top = h // 2 - 3 - i % 2
        for dy, row in enumerate(blossom):
            for dx, mark in enumerate(row):
                if mark in colors:
                    pixels[4*i + dx, top + dy] = ImageColor.getrgb(colors[mark])
    return tile


def paint(part, p):
    if part in ('torso','robe','uparm_L','forearm_L'):
        garment(p, part)
    elif part == 'braid':
        braid(p)
    elif part == 'flower_crown':
        crown(p)
    elif part == 'sash':
        p.color = .75*p.material(folds, RED, seed=12, n=5, direction=12, spread=15) + .25*p.material(weave, RED, cell=3)
        cord = p.y-11.6-.28*np.cos(math.tau*p.u)
        p.dye('#593c32',np.exp(-((cord-.8)/1.1)**2))
        p.dye('#c5a060',np.exp(-(cord/.76)**2))
    elif part == 'collar':
        p.color = p.material(folds, CREAM, seed=13, n=3, round_=.45, drop=.39)
        p.wash(p.material(folds, INDIGO, seed=11, n=2),np.clip(p.y-6.5,0,1))
    elif part == 'foot_L':
        p.color = p.material(folds, '#d4d0c9', n=2, seed=9, strength=1.65, round_=.16, drop=.42)
        strap = np.abs(p.x-(8+1.65*(p.y-2)))
        p.wash(p.material(leather, '#463535',seed=6),np.clip(1.8-strap,0,1))
        p.dye('#76685e',.75*np.exp(-((p.x-3-.55*p.y)/.72)**2))
        p.dye('#9d7853',np.clip(p.y-3.65,0,1))
        p.dye('#4d392e',np.clip(p.y-4.9,0,1))
    elif part == 'hand_L':
        light = (.64+.36*np.sin(np.pi*p.u))*(1-.17*p.v-.16*np.exp(-(p.y/3)**2))
        light += .08*np.exp(-((p.y-8)/1.6)**2)
        for x in (4.9,7.5,10.1):
            light -= .36*np.exp(-((p.x-x+.09*(p.y-9))/.53)**2)*np.clip((p.y-8)/4,0,1)
        p.color = rgb(SKIN)*light[...,None]**np.array([1,1.25,1.45])
    else:
        p.color = p.material(folds, INDIGO, n=2, strength=.45,seed=18)


def main():
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*BIG,base.height*BIG),Image.NEAREST)
    data = json.loads((ROOT/'islands.json').read_text())
    tubes = []
    for island in data['islands']:
        part = island['part']
        if island['shares'] or part in ('head','hair','ears','mouth','neck'):
            continue
        x,y,w,h = island['rect']
        p = Panel(w,h)
        paint(part,p)
        tile = Image.fromarray(np.clip(p.color,0,255).astype('uint8'))
        canvas.paste(tile,(x*BIG,y*BIG))
        if island['uv']=='tube':
            tubes.append((x,y,w,h))
    small = canvas.resize(base.size,Image.LANCZOS)
    crown_rect = next(i['rect'] for i in data['islands'] if i['part']=='flower_crown')
    x,y,w,h = crown_rect
    flowers = small.crop((x,y,x+w,y+h))
    palette = small.quantize(colors=228,dither=Image.NONE)
    accents = flowers.quantize(colors=28,dither=Image.NONE)
    palette.putpalette(palette.getpalette()[:228*3]+accents.getpalette()[:28*3])
    img = small.quantize(palette=palette,dither=Image.NONE).convert('RGB')
    for x,y,w,h in tubes:
        img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    x, y, w, h = crown_rect
    img.paste(crown_pixels(w, h), (x, y))
    img = paint_head(ROOT,img,skin=SKIN,iris='#2a2020',hair='#221c1c',contrast=1.0,
                     brow_weight=1.5,brow_tilt=0,smile=.7,grin=.2,lash=1.3,fringe=2,hairline=.13)
    img.save(ROOT/'texture.png')


if __name__ == '__main__':
    main()

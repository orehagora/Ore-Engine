"""Paint the h_agent atlas in native UV coordinates, supersampled fourfold."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

ROOT = Path(__file__).resolve().parent
LAYOUT = json.loads((ROOT / 'islands.json').read_text())
S = 4
SUIT, PAD, GEAR = '#3a3e44', '#262a2e', '#4a4638'


def scaled(points):
    return [(round(x*S), round(y*S)) for x, y in points]


class Tile:
    def __init__(self, w, h, material, colour, seed, **options):
        self.img = Image.new('RGB', (w*S, h*S))
        on_canvas(material, 0, 0, w, h, colour, self.img, seed=seed, **options)
        self.draw = ImageDraw.Draw(self.img)

    def line(self, points, colour, width):
        self.draw.line(scaled(points), fill=colour, width=max(1, round(width*S)), joint='curve')

    def panel(self, points, colour=PAD):
        # A soft bevel and an offset pool of overhead light inside the sewn edge.
        mask = Image.new('L', self.img.size)
        ImageDraw.Draw(mask).polygon(scaled(points), fill=255)
        xs, ys = np.transpose(points)
        w, h = max(np.ptp(xs), 1), max(np.ptp(ys), 1)
        y, x = np.indices((mask.height, mask.width)) / S
        u, v = (x-xs.min())/w, (y-ys.min())/h
        bevel = np.asarray(mask.filter(ImageFilter.GaussianBlur(S*1.2)))/255
        light = .45 + .36*bevel + .63*np.exp(-((u-.45)/.48)**2-((v-.22)/.49)**2) - .13*v
        rgb = light[..., None] * ImageColor.getrgb(colour)
        self.img.paste(Image.fromarray(np.uint8(np.clip(rgb, 0, 255))), mask=mask)
        self.line(points + [points[0]], '#1b1d20', .65)

    def seam(self, points):
        self.line([(x+.8, y+.4) for x, y in points], '#515458', .65)
        self.line(points, '#202327', 1)

    def strap(self, points, width):
        self.line([(x+.4, y+1) for x, y in points], '#1a1c1b', width+1.4)
        self.line(points, '#595746', width)
        self.line([(x+.45, y+.35) for x, y in points], '#454535', width-1.2)

    def clasp(self, x, y, w, h):
        self.panel([(x,y), (x+w,y), (x+w,y+h), (x,y+h)], '#62625a')
        self.line([(x+.6,y+.6), (x+w-.5,y+.6)], '#929385', .8)
        self.line([(x+.8,y+h*.6), (x+w-.7,y+h*.6)], '#2a2b26', 1)


def torso(back):
    t = Tile(44, 57, folds, SUIT, 32+back, strength=1.1, n=5, direction=66)
    for sign in (-1, 1):
        def side(points):
            return [(22+sign*x,y) for x,y in points]
        t.panel(side([(6,0),(14,-1),(23,8),(21,15),(13,13),(7,7)]))
        t.panel(side([(2,11),(11,8),(18,13),(17,20),(12,25),(3,24),(1.5,19)]))
        for y in (26,33):
            t.panel(side([(9,y+1),(20,y-4),(18,y+3),(11,y+7),(6,y+7)]))
        t.seam(side([(18,36),(12,42),(9,56)]))
        t.strap(side([(9,-2),(12,8),(13,14),(10,24),(8,30)]), 3.5)
        for y in (14,17,20):
            t.line(side([(4,y),(4.2,y+1)]), '#5a5b5c', .55)
    t.line([(22,0),(22,57)], '#191c20', 3 if back else 2.4)
    if back:
        t.seam([(22,0),(22,57)])
    else:
        for y in range(0,57,2):
            t.line([(21.4,y+.5),(22.4,y)], '#72726b', .75)
        t.clasp(20.8,4,2.6,4)
    t.strap([(-1,26),(12,29),(22,29.5),(32,29),(45,26)], 3.3)
    if not back:
        t.clasp(25,27.6,4,3.4)
    return t.img


def equipment(name, w, h):
    t = Tile(w,h,weave,GEAR,45,cell=2.6)
    if name == 'goggles':
        housing = leather(w,11,'#252629',seed=12).resize((w*S,11*S), Image.BICUBIC)
        t.img.paste(housing)
        # End caps collapse onto the top sample row. Carry the glass up to it.
        for x in (0,9):
            t.panel([(x+.4,-2),(x+8.2,-2),(x+8,2),(x+6.5,4),(x+2,4),(x+.5,2)], '#4a8a6a')
            t.line([(x+1.8,.4),(x+3,.4)], '#c3dbca', 1)
    elif name == 'belt':
        for x in (.3,9.8):
            t.panel([(x,4),(x+3.3,4),(x+3.5,27),(x+.5,26)], GEAR)
            t.line([(x,11),(x+1.7,13),(x+3.4,10)], '#25271d', 1.6)
        t.clasp(5.3,6,3.3,19)
    else:
        t.panel([(0,0),(w,0),(w-1,h*.34),(w*.62,h*.46),(w*.22,h*.43),(1,h*.34)], '#555141')
        if name == 'backpack':
            for x in (5,16):
                t.strap([(x,9),(x,20)], 3)
                t.clasp(x-2,14,4,3)
            t.seam([(2,18),(3,27),(8,29),(18,28)])
        else:
            t.clasp(5,3,3,2)
    return t.img


def clothing(name, w, h):
    seeds = dict(hips=3, collar=8, thigh_L=17, shin_L=24, uparm_L=13, forearm_L=6)
    t = Tile(w,h,folds,SUIT,seeds[name],n=3 if w<40 else 5,
             direction=12 if name=='collar' else 66, strength=1.1)
    if name == 'collar':
        t.seam([(0,4),(9,4),(18,5.5),(27,4),(36,4)])
        t.line([(18,5),(18,16)], '#23262a', 1.4)
    elif name == 'hips':
        for sign in (-1,1):
            t.seam([(28+sign*x,y) for x,y in [(22,2),(18,9),(9,15),(5,26),(1,31)]])
    elif name in ('thigh_L','shin_L'):
        for sign in (-1,1):
            t.seam([(w/2+sign*w*x,y) for x,y in [(.35,0),(.28,16),(.25,37),(.19,51)]])
        if name == 'thigh_L':
            t.panel([(17,50),(17,44),(21,40),(33,39),(39,44),(39,50)])
        else:
            t.panel([(14,-2),(33,-2),(34,5),(31,12),(25,15),(19,14),(14,8)])
            t.seam([(15,5),(19,9),(26,10),(31,7)])
    else:
        # Elbow padding wraps over the rear seam between sleeve sections.
        for x in (0,w):
            y = h if name=='uparm_L' else 0
            t.panel([(x-8,y-5),(x-5,y-9),(x+4,y-9),(x+8,y-5),
                     (x+7,y+6),(x+2,y+10),(x-4,y+9),(x-8,y+5)])
        t.seam([(w*.73,0),(w*.68,h*.48),(w*.74,h)])
        if name=='uparm_L':
            t.panel([(7,0),(28,-1),(30,6),(24,11),(13,10),(7,6)])
        else:
            t.line([(0,26.4),(w,26.4)], '#292b2e', 1.4)
    return t.img


def extremity(name,w,h):
    t = Tile(w,h,leather,PAD if name=='hand_L' else '#1e1e22',53)
    if name=='hand_L':
        for i in range(4):
            x = 2.5+3*i
            t.panel([(x,11),(x+.8,9.8),(x+2,10.3),(x+2.6,12.5),(x+.5,13.5)])
            if i:
                t.line([(x,14),(x-.6,18),(x-1.2,24)], '#141519', 1)
    else:
        t.seam([(8,3),(10,5),(14,8),(24,8),(31,3),(37,3)])
        t.panel([(-1,8.4),(13,8.9),(27,8.7),(40,8),(40,12),(-1,12)], '#3c3c40')
    return t.img


def main():
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S), Image.NEAREST)
    tiles = []
    for island in LAYOUT['islands']:
        name = island['part']
        if island['shares'] or name in ('head','neck','hair','mouth'):
            continue
        x,y,w,h = island['rect']
        if name=='torso':
            tile = Image.new('RGB',(w*S,h*S))
            for back in (0,1):
                tile.paste(torso(back),(back*w*S//2,0))
        elif name in ('backpack','thigh_pouch','belt','goggles'):
            tile = equipment(name,w,h)
        elif name in ('hand_L','foot_L'):
            tile = extremity(name,w,h)
        else:
            tile = clothing(name,w,h)
        canvas.paste(tile,(x*S,y*S))
        tiles.append((island,tile))
    img = canvas.resize(base.size,Image.LANCZOS)
    # Resize the touching islands with independent edge extension to avoid bleed.
    for island,tile in tiles:
        x,y,w,h = island['rect']
        small = tile.resize((w,h),Image.LANCZOS)
        if island['uv']=='tube':
            edge = Image.blend(small.crop((0,0,1,h)),small.crop((w-1,0,w,h)),.5)
            small.paste(edge,(0,0))
            small.paste(edge,(w-1,0))
        img.paste(small,(x,y))
    img = img.quantize(colors=256,dither=Image.NONE).convert('RGB')
    img = paint_head(ROOT,img,skin='#9a6444',iris='#2a1a10',hair='#161416',
                     brow_tilt=.3,brow_weight=1.4,smile=0,lash=1.2,contrast=1.1)
    img.save(ROOT/'texture.png')


if __name__ == '__main__':
    main()

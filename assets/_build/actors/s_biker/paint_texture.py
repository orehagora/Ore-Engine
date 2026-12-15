"""Repaint the racer from the build's UV layout. Coordinates are local atlas pixels."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
BLACK, RED, IVORY = '#2a2a30', '#ad3939', '#dbd7cc'
RUBBER, SEAM, EDGE = '#19191e', '#202027', '#625f64'
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
atlas = base.resize((base.width*S, base.height*S), Image.NEAREST)
parts = json.loads((MODEL_DIR / 'islands.json').read_text())['islands']


class Panel:
    def __init__(self, part, seed):
        self.name = part['part']
        self.x, self.y, w, h = part['rect']
        self.w, self.h = w, h
        self.tube = part['uv'] == 'tube'
        paint = self.name in ('helmet', 'chinbar', 'visor')
        colour = part['color'] if paint else BLACK
        self.img = Image.new('RGB', (w*S, h*S))
        on_canvas(metal if paint else leather, 0, 0, w, h, colour, self.img,
                  seed=seed, **({'streak': .22} if paint else {'worn': .42}))
        self.pen = ImageDraw.Draw(self.img)
        y, x = np.mgrid[:h*S, :w*S]
        u, v = x/(w*S-1), y/(h*S-1)
        middle = (np.sin(np.pi*u*(2 if self.name == 'torso' else 1))**2)
        grain = np.asarray(self.img).mean(axis=2) / np.mean(ImageColor.getrgb(colour))
        self.light = (.68 + .34*middle) * (1.13-.35*v) * (.75+.33*grain)
        if self.name == 'torso':
            self.light *= 1-.19*np.exp(-((u-.75)/.024)**2)
        if self.name == 'hips':
            # Raised seat panels flank the curved centre seam on the back.
            seat = np.exp(-((np.minimum(u,1-u)-.115)/.075)**2-((v-.44)/.32)**2)
            self.light *= .96+.43*seat
        if self.name == 'helmet':
            self.light *= 1-.36*np.sin(2*np.pi*u)**2
        self.gloss = np.zeros_like(u)
        self.u, self.v = u, v

    def pts(self, points):
        return [(round(x*S), round(y*S)) for x,y in points]

    def poly(self, points, colour):
        self.pen.polygon(self.pts(points), fill=colour)

    def line(self, points, colour, width=1):
        self.pen.line(self.pts(points), fill=colour, width=max(1,round(width*S)), joint='curve')

    def oval(self, box, colour):
        self.pen.ellipse(tuple(round(n*S) for n in box), fill=colour)

    def pad(self, points, colour):
        self.poly(points, colour)
        self.line(points+[points[0]], SEAM, 1.1)
        self.line(points[:3], EDGE, .7)

    def finish(self):
        pigment = np.asarray(self.img,dtype=float)
        if self.name in ('helmet','chinbar'):
            red = pigment[:,:,0] > pigment[:,:,1]*1.8
            pigment[red] = .53*pigment[red] + .47*np.array([176,42,42])
        a = pigment*self.light[:,:,None] + self.gloss[:,:,None]
        # The positive-X limb's outermost vertex is two thirds along its UV ring.
        if self.name in ('uparm_L','forearm_L','thigh_L','shin_L'):
            a = np.roll(a[:,::-1],-round(self.w*.09*S),axis=1)
        if self.tube:
            margin = S
            seam = (a[:,margin:margin+1]+a[:,-margin-1:-margin])/2
            for i in range(margin):
                t = i/margin
                for j in (i,-1-i):
                    a[:,j] = seam[:,0]*(1-t)+a[:,j]*t
        atlas.paste(Image.fromarray(np.uint8(np.clip(a,0,249))), (self.x*S,self.y*S))


def headgear(p):
    u,v = p.u,p.v
    if p.name == 'helmet':
        for centre in (-2.5,25.5,53.5):
            for width,colour in [(5.3,RUBBER),(3.1,IVORY)]:
                p.poly([(centre-width,0),(centre+width,0),(centre+width*.55,40),(centre-width*.55,40)],colour)
        p.gloss = 86*np.exp(-((v-.285-.06*np.cos(2*np.pi*u))/.045)**2-((u-.43)/.29)**2)
        p.line([(16,40),(16,18),(33.5,18),(33.5,40)], RUBBER,2.3)
        p.line([(0,38.5),(56,38.5)],RUBBER,2)
        # Mounting recess behind the raised shield, including the small exposed apex.
        p.poly([(17,0),(33,0),(30,8),(20,8)],'#303039')
        for x in (3,45):
            p.line([(x,18),(x+3,17),(x+6,15.5)],'#612b30',1.7)
            p.line([(x,17),(x+3,16),(x+6,15)],RUBBER,1.1)
    elif p.name == 'chinbar':
        p.pad([(4,9),(8,8.5),(13,10),(12,16),(5,16)],'#424047')
        for x in (6,8.5,11):
            p.line([(x,10),(x-1,14.5)],'#100f14',1.3)
    else:
        p.gloss = 110*np.exp(-((v-.31-.12*np.cos(5*u))/.13)**2-((u-.45)/.34)**2)
        p.line([(0,7),(16,7.6),(31,6.8)],RUBBER)
        for x in (2,28):
            p.oval((x-1.7,4,x+1.7,7.4),RUBBER)
            p.oval((x-1,4.3,x+.8,6),'#a29d9c')


def torso(p):
    for half in (0,32):
        for sign in (-1,1):
            def side(points):
                return [(half+16+sign*x,y) for x,y in points]
            p.poly(side([(16,6),(10,12),(9,23),(12,36),(7,51),(8,60),(16,60)]),RED)
            p.poly(side([(15,10),(11,15),(10,24),(13,38),(9,56),(11,60),(16,40)]),IVORY)
            p.poly(side([(0,12),(8,11),(16,6),(16,11),(9,17),(0,20)]),RED)
            p.poly(side([(0,16),(9,13),(16,9),(16,12),(10,16),(0,21)]),IVORY)
            if half == 0:
                for y,length in [(20,10),(34,8)]:
                    p.pad(side([(1.5,y+2),(length,y-1),(length+1,y+4),(length-2,y+11),(2,y+12)]),'#38383e')
                    for dy in (4,7):
                        p.line(side([(2,y+dy+2),(length-1,y+dy-1)]),'#202025',.8)
            else:
                p.line(side([(11,17),(8,29),(9,40),(5,53),(1,54)]),EDGE,.65)
    p.line([(16,0),(16,60)],RUBBER,2.3)
    p.line([(16.4,2),(16.4,59)],'#918d87',.8)
    p.pad([(15,4),(18,4),(17.5,8),(15,8)],'#b1aea4')
    # Simple printed racing digits. The back UV is checked in the turnaround.
    p.line([(40,32),(41,30),(46,30),(47,32),(46,34),(41,39),(47,39)],IVORY,2)
    p.line([(49,30),(56,30),(51,40)],IVORY,2.1)


def arms(p):
    w,h = p.w,p.h
    p.poly([(w*.13,0),(w*.43,0),(w*.34,h*.4),(w*.21,h),(w*.1,h),(w*.22,h*.45)],RED)
    p.line([(w*.43,0),(w*.34,h*.4),(w*.21,h)],IVORY,.95)
    if p.name == 'uparm_L':
        p.pad([(3,4),(9,2),(15,5),(13,11),(8,13),(4,10)],'#504f55')
        p.pad([(1,28),(5,24),(9,26),(8,35),(2,36)],'#45454c')
    else:
        p.pad([(2,0),(7,0),(9,3),(6,9),(2,8)],'#56565d')
        p.line([(0,28.8),(27,28.8)],'#656268',1.4)


def lower(p):
    if p.name == 'hips':
        for c in (12,39):
            p.poly([(c-4,0),(c+3,0),(c+1,32),(c-2,32)],RED)
            p.line([(c,0),(c-1,32)],IVORY,2.2)
        p.line([(0,5),(11,4),(25,7),(40,4),(51,5)],EDGE,.9)
        p.line([(25,7),(26,22),(25,31)],SEAM,1.3)
        for sign in (-1,1):
            edge = 0 if sign == 1 else 51
            p.line([(edge,22),(edge+sign*4,24),(edge+sign*9,20),(edge+sign*11,15)],'#4a454b',.8)
    elif p.name == 'thigh_L':
        p.pad([(9,5),(15,3),(22,8),(24,16),(19,32),(12,39),(8,32)],'#35353c')
        for y in (13,19,25):
            p.line([(11,y+4),(15,y+3),(20,y-1)],'#24242b')
        p.poly([(5,0),(11,0),(10,19),(7,32),(6,46),(3,46),(4,25)],IVORY)
        p.line([(11,0),(10,19),(7,32)],RED,1.4)
        p.pad([(9,44),(13,40),(21,41),(25,45),(22,51),(12,52),(8,49)],'#8e8c8d')
        p.line([(11,45),(15,42),(20,43)],'#bab6ae',1.2)
    elif p.name == 'shin_L':
        p.poly([(0,2),(34,2),(34,32),(27,36),(24,46),(11,48),(8,36),(0,31)],'#b4b2ad')
        p.pad([(10,5),(17,3),(24,6),(23,21),(19,32),(14,33),(10,24)],IVORY)
        p.line([(12,7),(14,20),(17,27)],'#a6a5a3',1.3)
        for y in (12,29,39):
            p.poly([(0,y),(9,y+1),(10,y+4),(0,y+3)],RUBBER)
            p.pad([(4,y-.5),(9,y),(9,y+4),(4,y+3.5)],'#99999c')
            p.line([(5,y+.7),(8,y+1)],'#e4dfcf',.85)
        p.line([(0,48),(34,48)],EDGE,1.4)
    else:
        p.poly([(0,4),(6,3),(13,6),(20,4),(24,1),(34,0),(36,4),(29,6),(18,8),(0,8)],IVORY)
        p.line([(0,8.6),(13,9),(25,8),(36,8.6)],'#817e7e',1)
        p.line([(0,10),(36,10)],RUBBER,1.8)


for seed,part in enumerate(parts,1):
    n = part['part']
    if part['shares'] or n in ('hair','mouth','head'):
        continue
    p = Panel(part,seed)
    if n in ('chinbar','helmet','visor'):
        headgear(p)
    elif n == 'torso':
        torso(p)
    elif n == 'neck':
        p.line([(0,2),(25,2)],EDGE,.8)
        p.poly([(10,4),(15,4),(15,8),(10,8)],'#3f3d43')
    elif n == 'hump':
        for x in (0,31):
            p.poly([(x-4,0),(x+4,0),(x+2,30),(x-2,30)],RED)
    elif n in ('uparm_L','forearm_L'):
        arms(p)
    elif n == 'hand_L':
        p.pad([(3,3),(9,2),(13,5),(12,11),(6,12),(3,8)],'#48484e')
        for i in range(4):
            x = 2.6+i*2.8
            p.oval((x,9,x+2.5,13-i*.38),'#858287')
            p.line([(x,14),(x-.8,19),(x-1,25)],RUBBER,.9)
    else:
        lower(p)
    p.finish()

img = atlas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
collar = next(e['rect'] for e in parts if e['part']=='neck')
x,y,w,h = collar
neck = img.crop((x,y,x+w,y+h))
img = paint_head(MODEL_DIR,img,skin='#d7a07c',iris='#4a5a4a',hair='#4a2a1c',
                 contrast=1.05,brow_weight=1.6,brow_tilt=.2,smile=.6,grin=.2,lash=1.3)
img.paste(neck,(x,y))
img.save(MODEL_DIR/'texture.png')

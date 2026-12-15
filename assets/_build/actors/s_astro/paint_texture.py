"""Repaint the astronaut's atlas in the supplied layout."""
import json
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

ROOT = Path(__file__).resolve().parent
S = 4
SUIT = '#d0ccc4'
STEEL = '#8a9098'
SKIN = '#c9906a'
GLOVE = '#b8b4ac'


def rgb(array):
    return Image.fromarray(np.uint8(np.clip(array, 0, 255)))


def line(tile, points, colour, width=1):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x, y in points],
                              fill=colour, width=max(1, round(width*S)), joint='curve')


def box(tile, bounds, fill, radius=.4):
    ImageDraw.Draw(tile).rounded_rectangle([round(p*S) for p in bounds],
                                           radius=round(radius*S), fill=fill)


def stitch(tile, points):
    line(tile, [(x, y+.7) for x, y in points], '#c7c8c1', .7)
    line(tile, points, '#787e80', .65)


def bearing(tile, w, start, end):
    height = end-start
    on_canvas(metal, 0, start, w, height, STEEL, tile)
    line(tile, [(0,start+.25),(w,start+.25)], '#c2c4bf', .65)
    line(tile, [(0,end-.6),(w,end-.6)], '#444b53', 1)


def cloth(w, h, seed, direction, count):
    tile = Image.new('RGB', (w*S,h*S))
    on_canvas(folds, 0, 0, w, h, SUIT, tile, seed=seed, strength=1.8,
              n=count, direction=direction, spread=24, round_=.37, drop=.27)
    light = np.asarray(tile)[:,:,0:1].astype(float)/208
    light = .55 + np.logaddexp(0, (light-.55)*14)/14
    # Keep the warm canvas highlight and shift its shaded fibres toward slate.
    return rgb(np.array([208,204,196])*np.power(light,[1.16,.99,.77]))


def torso(w, h):
    tile = Image.new('RGB', (w*S,h*S))
    split = (w+1)//2
    for start, width, seed in [(0,split,17),(split,w-split,24)]:
        panel = cloth(width,h,seed,36,4)
        # Each quilt cell swells between its stitched channels.
        yy,xx = np.mgrid[:h*S,:width*S]/S
        channels = np.minimum(abs(xx-11),abs(xx-36))
        across = np.minimum.reduce([abs(yy-row) for row in (7,20,32,42)])
        padded = 1-.09*np.exp(-(channels/2.2)**2)-.10*np.exp(-(across/2.2)**2)
        panel = rgb(np.asarray(panel)*padded[...,None])
        for y in [7,20,32,42]:
            stitch(panel, [(0,y-2),(10,y),(24,y+1.5),(38,y),(48,y-2)])
        for x in [11,36]:
            stitch(panel, [(x-2,4),(x,12),(x,31),(x+1,42)])
        if start:
            stitch(panel, [(23,1),(23,43)])
        a = np.array(panel)
        a[(h-5)*S:(h-1)*S] = a[(h-5)*S:(h-1)*S]*[.34,.49,.63]
        tile.paste(rgb(a),(start*S,0))
    # Hoses dip below the box, then rise to meet the flank couplings.
    for side in [-1,1]:
        path = [(24+side*(5+17*t),24+14*np.sin(t*2.35)) for t in np.linspace(0,1,35)]
        line(tile,path,'#424953',2.6)
        line(tile,[(x,y-.45) for x,y in path],'#858a8b',.8)
    box(tile,(8,12,19,15.8),'#707678')
    box(tile,(8.7,12.4,18.4,14.8),'#c3c0b0')
    d = ImageDraw.Draw(tile)
    cx, cy, radius = 34,13,4.7
    d.ellipse(tuple(round(k*S) for k in (cx-radius,cy-radius,cx+radius,cy+radius)),
              fill='#314d66',outline='#a26154',width=S)
    star = []
    for i in range(10):
        angle = i*math.pi/5-math.pi/2
        r = 3.5 if i%2 == 0 else 1.4
        star.append(((cx+r*math.cos(angle))*S,(cy+r*math.sin(angle))*S))
    d.polygon(star,fill='#d7c9aa')
    return tile


def helmet(entry, *, palette_pass=False):
    x,y,w,h = entry['rect']
    # The first incomplete band of quads gives the brow and both jambs.
    bands = {}
    for poly in entry['polys']:
        if len(poly) == 4:
            top = min(py for px,py in poly)-y
            bands.setdefault(top,[]).append((min(px for px,py in poly)-x,
                                             max(px for px,py in poly)-x))
    for brow, spans in sorted(bands.items()):
        spans.sort()
        gaps = [(a[1],b[0]) for a,b in zip(spans,spans[1:]) if b[0]-a[1]>1]
        if gaps:
            left,right = gaps[0]
            break
    v,u = np.mgrid[:h*S,:w*S]/np.array([h*S-1,w*S-1])[:,None,None]
    tile = Image.new('RGB',(w*S,h*S))
    on_canvas(metal,0,0,w,h,SUIT,tile)
    front = .5-.5*np.cos(2*np.pi*u)
    if not palette_pass:
        # A continuous enamel coat wraps around the seam and into the opening.
        shade = .47*v**1.5 + .22*(1-front)
        shell = np.array([238,235,226]) - shade[...,None]*[99,83,60]
        glint = np.exp(-((u-.45)/.11)**2-((v-.14)/.13)**2)
        tile = rgb(.98*shell + .02*np.asarray(tile) + 9*glint[...,None])
        line(tile,[(left-1,brow-.7),(right+1,brow-.7)],'#af9260',2)
        line(tile,[(left,brow-1.5),(right,brow-1.5)],'#dcc496',.6)
        for edge,sign in [(left,-1),(right,1)]:
            for dy,colour in [(0,'#934f43'),(2,'#475d74')]:
                line(tile,[(edge+sign*3,brow+6+dy),(edge+sign*7,brow+6+dy)],colour,1.6)
        tile = tile.resize((w,h),Image.LANCZOS).quantize(colors=128,dither=Image.NONE).convert('RGB')
        # Snap the narrow seals to texels so the downsample cannot widen them.
        gasket = ImageDraw.Draw(tile)
        for edge,sign in [(left,-1),(right,1)]:
            for dy,colour in [(0,'#a35648'),(2,'#466684')]:
                row = round(brow+6+dy)
                gasket.line((round(edge+sign*3),row,round(edge+sign*7),row),fill=colour)
        for start in [math.ceil(left)-2,math.floor(right)]:
            gasket.rectangle((start,round(brow),start+1,h-1),fill='#41474e')
        gasket.line((0,h-1,w-1,h-1),fill='#41474e')
        return tile
    # The original underpainting supplies the global palette and filter
    # footprint that the neighbouring suit islands were painted with.
    light = .99-.42*v+.17*front*np.exp(-((v-.19)/.28)**2)
    light += .12*np.exp(-((u-.45)/.09)**2-((v-.14)/.10)**2)
    lining = np.clip((.77-front)/.49,0,1)*np.clip((v-.19)/.22,0,1)
    light -= .41*lining
    shell = light[...,None]**[1.12,1,.88]*[207,207,202]
    tile = rgb(.95*shell+.05*np.asarray(tile))
    box(tile,(left-1.4,brow-1.3,right+1.4,h),'#353a40',1)
    line(tile,[(left-1.3,brow-.7),(right+1.3,brow-.7)],'#ad9060',2.1)
    line(tile,[(left,brow-1.5),(right,brow-1.5)],'#dcc496',.6)
    for edge,sign in [(left,-1),(right,1)]:
        def rail(offset):
            return edge+sign*offset
        stitch(tile,[(rail(4),brow-2),(rail(5),brow+1),(rail(5),h-6),(rail(8),h-3)])
        for dy,colour in [(0,'#934f43'),(2,'#475d74')]:
            line(tile,[(rail(2.2),brow+6+dy),(rail(6.2),brow+6+dy)],colour,1.6)
    line(tile,[(0,h-1),(left,h-1)],'#41474e',1.2)
    line(tile,[(right,h-1),(w,h-1)],'#41474e',1.2)
    return tile


def equipment(name,w,h):
    tile = Image.new('RGB',(w*S,h*S))
    on_canvas(metal,0,0,w,h,STEEL,tile)
    if name == 'backpack':
        yy,xx = np.mgrid[:h*S,:w*S]
        profile = .88+.12*np.cos(2*np.pi*xx/(w*S))-.24*yy/(h*S)
        tile = rgb(.23*np.asarray(tile)+.77*profile[:,:,None]*[222,221,212])
        for x in [(i+.5)*(w-1)/4 for i in range(4)]:
            for side in [-1,1]:
                stitch(tile,[(x+side*10,2),(x+side*10,23),(x+side*8,28),(x+side*8,36)])
            box(tile,(x-8,7,x+8,18),'#747c80',1.8)
            for y in [9,12,15]:
                line(tile,[(x-6,y),(x+6,y)],'#353e46',1.7)
                line(tile,[(x-6,y+1),(x+6,y+1)],'#b7b9b5',.7)
            stitch(tile,[(x-9,24),(x+9,24)])
    elif name == 'chestbox':
        box(tile,(.7,.55,13.2,7.4),'#535d64')
        box(tile,(1.5,1,7,4.3),'#283e44')
        line(tile,[(2,3),(3,3),(4,2),(6,2)],'#92afa7',.8)
        for x,c in [(2,'#ae685f'),(6,'#839b7d'),(10,'#b69863')]:
            box(tile,(x,5,x+2.3,6.6),c)
    else:
        bearing(tile,w,10,21)
        for x in [3,9,15,21]:
            box(tile,(x-1.5,12,x+1.5,16),'#454c51',1)
            box(tile,(x-1,12.3,x+.7,14.2),'#c6c7bd',.6)
    return tile


def limb(name,w,h):
    settings = {'hips':(5,25,4),'thigh_L':(13,67,5),'shin_L':(22,52,4),
                'uparm_L':(8,31,3),'forearm_L':(31,40,3)}
    tile = cloth(w,h,*settings[name])
    if name == 'hips':
        for side in [-1,1]:
            stitch(tile,[(w*.5+side*4,h),(w*.5+side*9,18),(w*.5+side*21,8)])
    else:
        for x in [w*.23,w*.77]:
            stitch(tile,[(x,0),(x+1,h*.43),(x-1,h)])
        if name == 'thigh_L':
            # Overlapping padded thigh pocket with a short stitched flap.
            pocket = cloth(17,18,19,36,2)
            tile.paste(pocket,(int(w*.49)*S,8*S))
            left = int(w*.49)
            stitch(tile,[(left,8),(left,24),(left+2,26),(left+16,26),(left+17,24),(left+17,8)])
            stitch(tile,[(left,12),(left+7,14),(left+17,12)])
            bearing(tile,w,h-5,h)
        elif name == 'uparm_L':
            bearing(tile,w,h-4,h)
        elif name == 'forearm_L':
            bearing(tile,w,h-2,h)
        else:
            stitch(tile,[(w*.23,6),(w*.30,12),(w*.65,12),(w*.77,6)])
    return tile


def extremity(name,w,h):
    tile = Image.new('RGB',(w*S,h*S))
    on_canvas(leather,0,0,w,h,GLOVE,tile,seed=18)
    if name == 'foot_L':
        box(tile,(-1,h-4,w,h),'#464b50')
        line(tile,[(0,h-4),(w,h-4)],'#969b99',1)
        for x in range(0,w+3,3):
            line(tile,[(x,h-3),(x-1,h)],'#2e353d',1)
        stitch(tile,[(10,3),(13,8),(20,10),(27,9)])
        for y in [3,6]:
            line(tile,[(15,y+2),(23,y)],'#72797a',1.2)
    else:
        stitch(tile,[(3,11),(6,12),(13,12),(16,10)])
        for x in [5.5,9,12.5]:
            line(tile,[(x,14),(x-.6,19),(x-.4,26)],'#555b5e',1)
            line(tile,[(x+.85,14),(x+.55,20)],'#c0bfb7',.65)
    return tile


def undercut(img, entry):
    x,y,w,h = entry['rect']
    long_hair = np.asarray(img.crop((x,y,x+w,y+h))).astype(float)
    v,u = np.mgrid[0:h,0:w]/np.array([h-1,w-1])[:,None,None]
    # The painter supplies the swept strands. Clip the far temple and nape
    # following the shell, leaving the three foremost locks at full length.
    depth = .04+.84*np.exp(-((u-.46)/.23)**4)
    blend = np.clip((v-depth)*14+.5,0,1)[:,:,None]
    tone = .83-.20*v-.13*np.cos(2*np.pi*u)
    grain = np.random.default_rng(82).random((h,w))
    tone -= .16*(grain>.73)+.035*grain
    # Follow the parting across the crown with a warm, tapered sheen.
    flow = u+.29*v-.14*v*v
    sheen = np.exp(-((v-.21-.32*(u-.4))/.16)**2)
    long_hair *= (1+.42*sheen+.14*np.sin(flow*145)*(.4+sheen))[:,:,None]
    cropped = tone[:,:,None]*[185,141,117]
    hair = rgb(long_hair*(1-blend)+cropped*blend)
    hair.paste(hair.crop((0,0,1,h)),(w-1,0))
    img.paste(hair,(x,y))


def main():
    data = json.loads((ROOT/'islands.json').read_text())
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    entries = {p['part']:p for p in data['islands'] if not p['shares']}
    for name,p in entries.items():
        x,y,w,h = p['rect']
        if name == 'helmet':
            tile = helmet(p, palette_pass=True)
        elif name == 'torso':
            tile = torso(w,h)
        elif name in ('backpack','neck_ring','chestbox'):
            tile = equipment(name,w,h)
        elif name in ('foot_L','hand_L'):
            tile = extremity(name,w,h)
        elif name in ('hips','thigh_L','shin_L','uparm_L','forearm_L'):
            tile = limb(name,w,h)
        else:
            continue
        canvas.paste(tile,(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    p = entries['helmet']
    img.paste(helmet(p),tuple(p['rect'][:2]))
    # Restore the instrument lamp colours at native resolution; their tiny
    # coverage otherwise lets the suit greys consume their palette entries.
    x,y,w,h = entries['chestbox']['rect']
    draw = ImageDraw.Draw(img)
    for offset,colour in [(2,'#b3766b'),(6,'#899e80'),(10,'#c3a16b')]:
        draw.line((x+offset,y+h-2,x+offset+1,y+h-2),fill=colour)
    draw.line((x+3,y+2,x+5,y+2),fill='#9db6ad')
    for p in entries.values():
        if p['uv']=='tube':
            x,y,w,h = p['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img = paint_head(ROOT,img,skin=SKIN,hair='#3a2620',iris='#4a5560',contrast=1.1,
                     brow_weight=1.6,brow_tilt=.1,smile=.7,grin=.2,lash=1.2)
    undercut(img,entries['hair'])
    img.save(ROOT/'texture.png')


if __name__ == '__main__':
    main()



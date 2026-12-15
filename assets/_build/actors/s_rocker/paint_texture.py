"""Paint the rocker atlas from its UV layout. Run with Python 3.9."""
import json
import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import numpy as np
from PIL import Image, ImageColor, ImageDraw
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = '#d7a07c'
DENIM = '#4a6a8a'
TEE = '#2a2a2e'
JEANS = '#26262c'
THREAD = '#a2a397'
SEAM = '#263342'


def coords(points):
    return [(round(x*S), round(y*S)) for x, y in points]


def line(im, points, colour, width=1):
    ImageDraw.Draw(im).line(coords(points), fill=colour, width=max(1, round(width*S)), joint='curve')


def polygon(im, points, colour):
    ImageDraw.Draw(im).polygon(coords(points), fill=colour)


def cloth(w, h, colour, seed, material=folds, **kwargs):
    im = Image.new('RGB', (w*S, h*S))
    return on_canvas(material, 0, 0, w, h, colour, im, seed=seed, **kwargs)


def skin(w, h, shadow):
    v, u = np.mgrid[0:h*S, 0:w*S]
    u = 2*u/(w*S-1)-1
    v = v/(h*S-1)
    light = (1-.38*u**2)*(1-.12*v-shadow*np.exp(-((v-.24)/.16)**2))
    rgb = ImageColor.getrgb(SKIN)*light[..., None]**[1, 1.25, 1.45]
    return Image.fromarray(rgb.astype('uint8'))


def button(im, x, y, r=1.35):
    box = coords([(x-r,y-r),(x+r,y+r)])
    ImageDraw.Draw(im).ellipse(box, fill='#20242a')
    ImageDraw.Draw(im).ellipse(coords([(x-r+.3,y-r+.2),(x+r-.35,y+r-.7)]), fill='#8c8c85')
    line(im, [(x-.55,y-.55),(x+.2,y-.6)], '#d5cec0', .65)


def torso(w, h):
    front = cloth(33,h,TEE,4,n=5,direction=70)
    back = cloth(w-33,h,TEE,9,n=5)
    # Worn screen print: two interrupted arcs and a splintered bolt.
    for start, stop in [(18,112),(130,228),(246,346)]:
        pts = [(16.5+5.7*math.cos(math.radians(a)),21+6.4*math.sin(math.radians(a)))
               for a in range(start,stop,3)]
        line(front,pts,'#a6a29a',1.25)
    polygon(front,[(20,12),(14,21),(17,20),(13,30),(21,18),(17.7,19)],'#b7b2a6')
    polygon(front,[(12,16),(10.5,19),(12,18),(10,23),(14,17)],'#827f78')
    for mirror in [False,True]:
        def panel(points):
            return [(33-x if mirror else x,y) for x,y in points]
        boundary = panel([(0,0),(12.8,0),(10.6,9),(9.4,20),(9,37.4),(0,37.4)])
        mask = Image.new('L',front.size)
        polygon(mask,boundary,255)
        front.paste(cloth(33,h,DENIM,12+mirror,n=5,round_=.38), (0,0),mask)
        line(front,panel([(12.8,0),(10.6,9),(9.4,20),(9,37.4)]),SEAM,1.6)
        line(front,panel([(11.7,0),(9.7,9),(8.6,20),(8.2,37.2)]),THREAD,.55)
        pocket = panel([(1.7,12),(8,12.8),(7.6,19.7),(5,21.7),(2.4,19.6),(1.7,12)])
        line(front,pocket,'#87949a',.7)
        flap = panel([(1.3,11.5),(8.3,12.1),(8,14.5),(5.3,16),(1.7,14)])
        polygon(front,flap,'#526f89')
        line(front,flap[2:],SEAM,1)
        button(front,27.7 if mirror else 5.3,14.2,1.1)
        if not mirror:
            for y in (23,31):
                button(front,7.4,y)
    jacket = cloth(w-33,38,DENIM,17,n=6,strength=1.65,direction=70,drop=.36)
    # The centre-back seam sits in a soft hollow below the yoke.
    a = np.asarray(jacket)
    yy,xx = np.indices(a.shape[:2])
    hollow = 1-.24*np.exp(-((xx/S-15.7)/3.3)**2)*np.clip((yy/S-8)/8,0,1)
    jacket = Image.fromarray((a*hollow[...,None]).astype('uint8'))
    for y,c,lw in [(0,SEAM,1.6),(-.9,THREAD,.6)]:
        line(jacket,[(0,9+y),(15.8,14+y),(32,9+y)],c,lw)
    for x in (6,25):
        line(jacket,[(x,12),(x+(.9 if x<16 else -.9),37)],'#7e8b91',.6)
    back.paste(jacket,(0,0))
    im = Image.new('RGB',(w*S,h*S))
    im.paste(front)
    im.paste(back,(33*S,0))
    return im


def limbs(name,w,h):
    if name=='hand_L':
        im = skin(w,h,.04)
        for x in (4.7,7,9.4):
            line(im,[(x+.7,11),(x,16),(x-.3,21)],'#79513e',.8)
        for x in (3.8,6,8.3,10.4):
            line(im,[(x+.2,11.4),(x+1,11)],'#ac7659',.9)
            line(im,[(x,18.8),(x-.2,20.2)],'#242023',1.4)
        line(im,[(1.2,9),(1,10.3)],'#292427',1)
        return im
    if name=='forearm_L':
        im = skin(w,h,.25)
        im.paste(cloth(w,6,DENIM,32,n=3,direction=7,spread=13,drop=.35))
        line(im,[(0,5.4),(10,5.6),(21,5.1),(30,5.4)],SEAM,.8)
        for y in (21,23.4):
            line(im,[(0,y),(12,y+.6),(23,y-.4),(w,y)],'#292428',1.15)
        return im
    im = cloth(w,h,DENIM,19,n=3,direction=48,spread=23,strength=1.7,drop=.34)
    cap_seam = [(0,4.6),(5,5.1),(12,6.4),(17,6.7),(24,5.8),(32,4.6)]
    line(im,cap_seam,'#374956',1)
    line(im,[(x,y-.8) for x,y in cap_seam],'#90999a',.55)
    line(im,[(2,0),(3.7,7),(4.4,20),(3,34)],'#818c90',.7)
    return im


def trousers(name,w,h):
    im = cloth(w,h,JEANS,{'hips':35,'thigh_L':42,'shin_L':48}[name],n=5,
               direction=57,spread=29,strength=1.65)
    if name=='hips':
        im.paste(cloth(w,6,'#312c2c',52,leather),(0,6*S))
        for x in range(2,w,5):
            button(im,x,8.8,1.35)
        line(im,[(22,7),(28,7),(28,11),(22,11),(22,7)],'#b2aba1',1.1)
        for sign in (-1,1):
            line(im,[(25+sign*8,12),(25+sign*11,16),(25+sign*15,18)],'#615c5a',.9)
            pocket = [(x if sign==1 else w-x,y) for x,y in
                      [(1.4,14.2),(8,15.1),(7.5,22.2),(4.1,24),(1.8,22.6),(1.4,14.2)]]
            line(im,pocket,'#625c5c',.9)
            line(im,[(x,y+.9) for x,y in pocket[:2]],'#807771',.7)
        return im
    line(im,[(4,0),(4.8,20),(4,h)],'#494548',.7)
    # A ripped opening with uneven lips and a few surviving warp threads.
    if name=='thigh_L':
        pts=[(9,43),(15,40.8),(19,41),(27,38.6),(31,39),(27,41.2),(30,41),
             (24,45),(19,44.8),(15,46),(11,45.5),(13,43.5)]
    else:
        pts=[(8,5),(12,3.9),(21,2.6),(24,2),(22,4),(25,3.5),
             (19,6),(13,7),(10,6.7)]
    mask=Image.new('L',im.size)
    if name=='thigh_L':
        pts=[(x,y+2.4+.15*(x-19)) for x,y in pts]
    else:
        pts=[(x,y-2.4-.07*(x-16)) for x,y in pts]
    polygon(mask,pts,255)
    im.paste(skin(w,h,.12),(0,0),mask)
    line(im,pts[:5],'#685950',1.1)
    line(im,pts[6:10],'#96918b',.7)
    x,y=pts[0]
    line(im,[(x+2,y+.6),(x+8,y+.25),(x+13,y-1.2)],'#99908b',.55)
    return im


def boots(w,h):
    im=cloth(w,h,'#322e31',63,leather)
    for x in (13,24):
        line(im,[(x-2,0),(x+2,7.8)],'#181619',3.2)
        line(im,[(x,2),(x+3,1.6),(x+4,5),(x+.8,5.5),(x,2)],'#9c9890',1)
    im.paste(cloth(w,4,'#252426',65,leather),(0,8*S))
    line(im,[(0,8.2),(12,8.5),(24,8),(w,8)],'#595557',1)
    for x in range(3,w,5):
        line(im,[(x,10.3),(x-.7,12)],'#121316',1.2)
    return im


def paint(name,w,h):
    if name=='torso':
        return torso(w,h)
    if name in ('hips','thigh_L','shin_L'):
        return trousers(name,w,h)
    if name=='foot_L':
        return boots(w,h)
    if name in ('collar','jacket_hem'):
        im = cloth(w,h,DENIM,71 if name=='collar' else 73,n=3,drop=.34)
        for y in (2,h-3):
            line(im,[(0,y),(w/2,y+.6),(w,y)],THREAD,.85)
        if name=='jacket_hem':
            button(im,3,15,.95)
        return im
    return limbs(name,w,h)


def main():
    atlas=json.loads((MODEL_DIR/'islands.json').read_text())
    base=Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    tubes=[]
    for part in atlas['islands']:
        name=part['part']
        if part['shares'] or name in ('head','mouth','hair','neck'):
            continue
        x,y,w,h=part['rect']
        canvas.paste(paint(name,w,h),(x*S,y*S))
        if part['uv']=='tube':
            tubes.append((x,y,w,h))
    img=canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for x,y,w,h in tubes:
        img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    # Restore a single lit corner on snaps and buckles at native resolution.
    origins={p['part']:p['rect'][:2] for p in atlas['islands']}
    for name,offsets in [('torso',[(5,13),(27,13),(7,22),(7,30)]),
                         ('foot_L',[(13,2),(24,2)]),('hips',[(22,7)])]:
        x,y=origins[name]
        for dx,dy in offsets:
            img.putpixel((x+dx,y+dy),(192,187,176))
    img=paint_head(MODEL_DIR,img,skin=SKIN,iris='#3a3030',hair='#1e1a1c',
                   contrast=1.1,brow_weight=1.6,brow_tilt=.15,smile=.4,lash=1.5,
                   lips='#7a3a40',fringe=0)
    img.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()

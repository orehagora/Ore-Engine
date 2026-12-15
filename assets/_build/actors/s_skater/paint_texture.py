"""Paint the s_skater atlas from its UV layout, in native texel coordinates."""
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN, TEE, CAP, SHORTS = '#d7a07c', '#c8a030', '#2a3a6a', '#4a5a6a'


def coat(w, h, material, color, **options):
    im = Image.new('RGB', (w*S, h*S))
    return on_canvas(material, 0, 0, w, h, color, im, big=S, **options)


def coords(points):
    return [(round(x*S), round(y*S)) for x, y in points]


def line(im, points, color, width=1):
    ImageDraw.Draw(im).line(coords(points), color, width=max(1, round(width*S)), joint='curve')


def oval(im, box, color):
    ImageDraw.Draw(im).ellipse(tuple(round(p*S) for p in box), fill=color)


def poly(im, points, color):
    ImageDraw.Draw(im).polygon(coords(points), fill=color)


def light(im, factor):
    return Image.fromarray(np.clip(np.asarray(im)*np.asarray(factor)[..., None], 0, 255).astype('uint8'))


def grid(w, h):
    return np.meshgrid(np.linspace(0, 1, w*S), np.linspace(0, 1, h*S))


def bare(w, h, shadow=0):
    u, v = grid(w, h)
    m = .70 + .27*np.cos((u-.47)*np.pi)**2 + .06*np.exp(-((v-.30)/.19)**2)
    m -= .08*v + shadow*np.exp(-(v/.18)**2)
    rgb = ImageColor.getrgb(SKIN)*m[..., None]**np.array([1, 1.25, 1.45])
    return Image.fromarray(rgb.clip(0, 255).astype('uint8'))


def shirt():
    panels = []
    for back in (False, True):
        im = coat(44, 62, folds, TEE, seed=17 if back else 8, strength=1.4,
                  n=6, direction=69, spread=32, round_=.32, drop=.28)
        u, v = grid(44, 62)
        factor = .93 - .11*np.exp(-((v-.32)/.19)**2)*(abs(u-.5)*2)**2
        if back:
            factor -= .12*np.exp(-((u-.50)/.13)**2 - ((v-.32)/.35)**2)
        im = light(im, factor - .14*(v>.95))
        # Curved ribbing wraps around the mapped neck opening.
        edge = [(9,0),(12,2),(17,4),(22,4.8),(27,4),(32,2),(35,0)]
        line(im, edge, '#806529', 2.8)
        line(im, edge, '#afa052', .65)
        for x,y in edge[1:-1]:
            line(im, [(x,y-1),(x+.4,y+.5)], '#76602e', .45)
        line(im, [(0,59),(44,59)], '#aa893d', .55)
        if not back:
            ink = im.copy()
            poly(ink, [(18,22),(20,16),(24,15),(34,10),(32,15),(27,18),(33,16),
                       (28,21),(24,22),(28,21.9),(24,25),(18,26)], '#585e4d')
            line(ink,[(19.5,20.8),(23,17.8),(30,14.8)],'#b4a177',1.15)
            line(ink,[(21,22),(26.8,19.6),(29.4,18.4)],'#b4a177',1)
            oval(ink,(12,19,22,29),'#655c43')
            oval(ink,(12.4,18.6,20.4,27.5),'#c8b985')
            oval(ink,(14.4,20.5,18.6,25.6),'#777357')
            oval(ink,(15.6,21.7,17.6,24.3),'#514e3f')
            im = Image.blend(im, ink.filter(ImageFilter.GaussianBlur(.28*S)), .78)
        panels.append(im)
    both = Image.new('RGB',(88*S,62*S))
    for i, panel in enumerate(panels):
        both.paste(panel,(44*S*i,0))
    return both


def cap():
    im = coat(55,26,folds,CAP,seed=51,n=3,strength=.35,round_=0,drop=.28)
    u,v = grid(55,26)
    im = light(im, .82+.20*np.cos(2*np.pi*u)-.09*v)
    for x in np.linspace(4.5,49.5,6):
        seam = [(x-.5,1),(x+.3,8),(x,17),(x-.6,21)]
        line(im,seam,'#27334c',1)
        line(im,[(a+.65,b) for a,b in seam],'#435171',.5)
    line(im,[(0,20.6),(55,20.6)],'#273248',.8)
    # Every fan triangle meets the same button at its top texel.
    line(im,[(0,.4),(55,.4)],'#526080',1)
    for cx in (0,54):
        oval(im,(cx-6,15,cx+6,30),'#3d3028')
        line(im,[(cx-7,22.6),(cx+7,22.6)],'#222b3d',4.5)
        line(im,[(cx-7,22),(cx+7,22)],'#78818d',3.1)
        for dx in (-4.5,-1.5,2,5.4):
            oval(im,(cx+dx-.8,21.15,cx+dx+.8,22.85),'#1f2734')
    return im


def peak():
    im = coat(27,12,folds,CAP,seed=11,n=2,strength=.38,drop=.38)
    edge=[(0,11.7),(5.4,4),(13.3,.8),(21.7,4),(27,11.7)]
    line(im,edge,'#596581',1.1)
    line(im,[(0,11.8),(8,7.6),(19,7.6),(27,11.8)],'#1d253e',1.7)
    return im


def cargos(w,h,leg):
    im = coat(w,h,folds,SHORTS,seed=26 if leg else 32,n=6, strength=1.48,
              direction=72 if leg else 10,round_=.38,drop=.25)
    if leg:
        x=51
        line(im,[(x+1,0),(x,12),(x+1,35)],'#3b4859',1.4)
        pocket=[(x-7,12),(x+6,11),(x+6,24),(x+3,26),(x-6,25),(x-7,12)]
        line(im,pocket,'#313e4a',1.7)
        line(im,[(x-5.8,17),(x-5.4,24),(x+2,25)],'#667581',.7)
        poly(im,[(x-7.8,11),(x+6.5,10.5),(x+6,15),(x,17),(x-7,16)],'#52616d')
        line(im,[(x-7,16),(x,17),(x+6,15)],'#32404f',1.1)
        oval(im,(x-1,13,x+1,15),'#303941')
        oval(im,(x-.65,13,x+.1,13.7),'#989b92')
        u,v=grid(w,h)
        im=light(im,1-.20*(v>.92))
        line(im,[(0,33),(w,33)],'#64727c',.55)
    else:
        line(im,[(27,6),(27,17),(25,19)],'#36414c',1)
    return im


def upper_arm():
    im=bare(33,33)
    sleeve=coat(33,17,folds,TEE,n=3,seed=22,strength=1.35,direction=56)
    line(sleeve,[(0,15.9),(33,15.9)],'#725925',1.2)
    im.paste(sleeve,(0,0))
    return im


def forearm():
    im=bare(24,27)
    band=coat(24,4,weave,'#514957',cell=3,seed=9)
    line(band,[(0,1),(24,1)],'#968663',.8)
    im.paste(band,(0,23*S))
    return im


def hand():
    im=bare(18,24,.09)
    for x,y in [(5.6,13.5),(9.1,12.8),(12.7,14.1)]:
        line(im,[(x-1,y-1),(x+.7,y-.6)],'#bb8669',.8)
        line(im,[(x,y),(x+.4,16),(x-.5,23.5)],'#895f4c',.85)
        line(im,[(x-1.5,20),(x-1.7,21.3)],'#d4a687',.8)
    return im


def shin():
    im=bare(36,63,.21)
    sock=coat(36,17,folds,'#d0ccc4',n=3,seed=48,direction=14,round_=.42,strength=1.3)
    knit=coat(36,17,weave,'#d0ccc4',cell=3,seed=10,round_=.44)
    sock=Image.blend(sock,knit,.18)
    a=np.asarray(sock).copy()
    for y in (3,7):
        rows=slice(y*S,(y+2)*S)
        a[rows]=a[rows]*np.array([.72,.34,.34])
    im.paste(Image.fromarray(a),(0,46*S))
    return im


def shoes():
    im=coat(37,13,leather,'#424248',seed=20,round_=.22)
    line(im,[(0,10),(6,10.9),(22,11),(37,10.5)],'#bdb8a9',2)
    line(im,[(0,12),(37,12)],'#555459',1.2)
    line(im,[(1,7.7),(8,8.1),(12,5.8),(22,3.1),(27,7.6),(35,6.8)],'#242830',1.6)
    line(im,[(11,7),(16,6.2),(22,4.4),(26.4,8.5),(34,7.8)],'#666468',.75)
    for x in (10,14,18,22):
        y=5.7-.17*(x-10)
        line(im,[(x-1,y+.7),(x+1.3,y-2.3)],'#232630',2.2)
        line(im,[(x-1,y+.1),(x+1.3,y-2.3)],'#bcb7a6',1.05)
    return im


def main():
    layout=json.loads((MODEL_DIR/'islands.json').read_text())
    parts={e['part']:e for e in layout['islands']}
    base=Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    panels={'torso':shirt(),'hat':cap(),'hat_peak':peak(),'hips':cargos(56,31,False),
            'thigh_L':cargos(69,36,True),'uparm_L':upper_arm(),'forearm_L':forearm(),
            'hand_L':hand(),'shin_L':shin(),'foot_L':shoes()}
    for name, panel in panels.items():
        x,y,w,h=parts[name]['rect']
        assert panel.size==(w*S,h*S)
        canvas.paste(panel,(x*S,y*S))
    img=canvas.resize(base.size, Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    # Make the two samples at the tube seam identical after filtering.
    for name in panels:
        if parts[name]['uv']=='tube':
            x,y,w,h=parts[name]['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img=paint_head(MODEL_DIR,img,skin=SKIN,iris='#4a5a3a',hair='#8a5a2a',
                   contrast=1.0,brow_tilt=-.1,smile=1,grin=.5,lash=.9)
    nx,ny=parts['head']['face_marks']['nose']
    freckles=[(-16,-4),(-14,-7),(-13,-2),(-11,-5),(-9,-8),(-8,-3),(-6,-6),
              (-4,-5),(-2,-8),(0,-6),(2,-9),(4,-5),(7,-7),(8,-3),(10,-6),
              (12,-8),(13,-4),(15,-6),(17,-3),(11,-1),(-10,-1)]
    for i,(dx,dy) in enumerate(freckles):
        pos=(nx+dx,ny+dy)
        tint=np.array([.77,.71,.67])+.03*(i%3)
        img.putpixel(pos,tuple((img.getpixel(pos)*tint).astype(int)))
    img=sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()



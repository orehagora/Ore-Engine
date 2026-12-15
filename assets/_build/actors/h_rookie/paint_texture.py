"""Paint the h_rookie atlas from the mesh's original island layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import numpy as np
from PIL import Image, ImageColor, ImageDraw
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
S = 4
canvas = base.resize(tuple(v*S for v in base.size), Image.NEAREST)
skin, shirt, pants = '#5e3a26', '#8a9ab0', '#262a36'


def material(fn, w, h, color, **kwargs):
    tile = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, tile, big=S, **kwargs)


def line(tile, points, color, width=1):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x,y in points],
                              fill=color, width=max(1,round(width*S)), joint='curve')


def panel(tile, points, color):
    ImageDraw.Draw(tile).polygon([(round(x*S), round(y*S)) for x,y in points], fill=color)


def field(tile):
    return np.meshgrid(np.linspace(0,1,tile.width), np.linspace(0,1,tile.height))


def shade(tile, light):
    a = np.asarray(tile) * light[...,None]
    return Image.fromarray(np.clip(a,0,255).astype('uint8'))


def flesh(w,h):
    tile = Image.new('RGB',(w*S,h*S),skin)
    u,v = field(tile)
    light = (.65+.35*np.sin(np.pi*u)**.8)*(.98-.12*v)
    light += .09*np.exp(-((u-.39-.09*v)/.15)**2-((v-.36)/.35)**2)
    return Image.fromarray((np.array(ImageColor.getrgb(skin))*light[...,None]**
                            np.array([1,1.25,1.45])).astype('uint8'))


def torso(w,h):
    tile = Image.new('RGB',(w*S,h*S))
    for side in range(2):
        cloth = material(folds,w//2,h,shirt,n=6,seed=43+side,strength=1.3,drop=.30)
        u,v = field(cloth)
        hollow = np.exp(-((u-.5)/.13)**2-((v-.48)/.38)**2) if side else (
            np.exp(-((v-.45)/.10)**2)*(1-np.exp(-((u-.5)/.19)**2)))
        # Subtle ground-in dirt at the tucked waist and lower side seam.
        soil = np.exp(-((u-.15)/.17)**2-((v-.84)/.13)**2)
        cloth = shade(cloth,1-.16*hollow-.13*soil*(.8+.2*np.sin(38*u+19*v)))
        tile.paste(cloth,(side*w*S//2,0))
    line(tile,[(20.6,5),(20.6,59)],'#536173',1)
    line(tile,[(17.7,5),(17.7,59)],'#a0adbb',.7)
    for x in (6,23):
        outline=[(x,17),(x+9,17),(x+8.6,26),(x+5,27.5),(x+.5,26)]
        line(tile,outline+[outline[0]],'#606e7f',.8)
        flap=[(x-.4,16.4),(x+9.4,16.4),(x+9,19.6),(x+4.6,21.1),(x,19.6)]
        panel(tile,flap,'#8393a7')
        line(tile,flap[2:],'#435265',1.1)
        line(tile,flap[:2],'#a9b5c3',.7)
    for edge,sgn in [(0,1),(38,-1),(38,1),(76,-1)]:
        pts=[(edge+sgn*2,8),(edge+sgn*10,1.2),(edge+sgn*13,2),(edge+sgn*12,4.6),(edge+sgn*4,10)]
        panel(tile,pts,'#627388')
        line(tile,pts[:2],'#a1afbf',.8)
    yoke=[(38,12),(45,13.6),(56.5,15),(66,14),(76,12)]
    line(tile,[(x,y-.8) for x,y in yoke],'#97a6b7',.8)
    line(tile,yoke,'#55657a',1)
    return tile


def paint(name,w,h):
    if name=='torso':
        return torso(w,h)
    if name=='collar':
        tile=material(folds,w,h,shirt,n=2,seed=9,drop=.32)
        line(tile,[(0,15.6),(13,15.6)],'#616e80',1)
    elif name in ('hips','thigh_L','shin_L'):
        tile=material(folds,w,h,pants,n=6,seed={'hips':19,'thigh_L':23,'shin_L':31}[name],direction=65)
        u,v=field(tile)
        if name=='hips':
            tile=shade(tile,1-.35*np.exp(-((u-.5)/.09)**2)*v)
            line(tile,[(31,6),(31,20),(29.6,22)],'#1b1e28')
        else:
            # Pressed centre crease tapers into the knee or trouser break.
            taper=np.sin(np.pi*v)**.65
            tile=shade(tile,1+taper*(.26*np.exp(-((u-.49)/.026)**2)-.20*np.exp(-((u-.526)/.028)**2)))
            if name=='shin_L':
                line(tile,[(0,48.5),(w,48.5)],'#171921',.8)
    elif name=='uparm_L':
        tile=flesh(w,h)
        cloth=material(folds,w,23,shirt,n=3,seed=15,direction=57,strength=1.3)
        tile.paste(cloth,(0,0))
        line(tile,[(0,21.5),(w,21.5)],'#9aa7b7',.6)
        line(tile,[(0,22.4),(w,22.4)],'#505d6b',.9)
        line(tile,[(0,23.3),(w,23.3)],'#41281c',1)
    elif name=='forearm_L':
        tile=flesh(w,h)
        tile.paste(material(leather,w,3,'#202024',seed=14),(0,23*S))
        line(tile,[(8,23.6),(12,23.6)],'#4d4c4a',.7)
    elif name=='hand_L':
        tile=flesh(w,h)
        for x in (5.4,8.5,11.8):
            line(tile,[(x,14),(x-.2,18.4),(x-.7,21.4),(x-.5,25)],'#342019',.9)
        for i,x in enumerate((3.7,7,10.3,13.2)):
            y=14.2+abs(i-1)*.65
            line(tile,[(x-1,y),(x,y-.4),(x+.7,y)],'#79523b',1.1)
            line(tile,[(x-.8,22.7),(x+.3,23.1)],'#815945',.8)
    elif name=='bun':
        tile=Image.new('RGB',(w*S,h*S),'#1e1816')
        u,v=field(tile)
        phase=2*np.pi*(u+3.4*v+.18*np.sin(2*np.pi*u))
        tile=shade(tile,.70+.63*np.sin(np.pi*v)+.30*np.cos(phase)+.13*np.cos(2*phase+.3))
    elif name=='hat':
        tile=material(folds,w,h,'#22263a',n=2,seed=33,strength=.32)
        tile.paste(material(leather,w,7,'#171923',seed=5),(0,21*S))
        line(tile,[(0,21.4),(w,21.4)],'#353644',.7)
    elif name=='hat_peak':
        tile=material(leather,w,h,'#1e2026',seed=42)
        edge=[(1,3),(3.4,8),(7,10),(9.6,11),(15.6,8.3),(17.5,4)]
        line(tile,edge,'#414650',1.3)
        line(tile,[(4.1,8.4),(7.3,10),(9.6,10.7)],'#92959a',.85)
    elif name=='dutybelt':
        tile=material(leather,w,h,'#222225',seed=17)
        for x in (4,7,14,17):
            line(tile,[(x,1),(x,35)],'#111319',1.1)
            line(tile,[(x-.55,2),(x-.55,33)],'#434348',.55)
        # The belt UV compresses its circumference into just 21 columns.
        tile.paste(material(metal,3,23,'#a1a3a1'),(9*S,6*S))
        panel(tile,[(9.8,10),(11.4,10),(11.4,24),(9.8,24)],'#222428')
        line(tile,[(10,17),(11.6,17)],'#a3a6a8',1.4)
    elif name=='belt_gear':
        tile=material(leather,w,h,'#232326',seed=7)
        line(tile,[(3,6),(4.5,11.5),(10.9,11.4)],'#454347',.8)
        panel(tile,[(1,2.7),(5.1,2.8),(5,4.7),(1,4.4)],'#36373c')
        line(tile,[(1,4.5),(5,4.8)],'#101217',.9)
        line(tile,[(2,.7),(5.3,1.4)],'#484649',.75)
        tile.paste(material(metal,4,2,'#90979a'),(13*S,9*S))
    elif name=='foot_L':
        tile=material(leather,w,h,'#202126',seed=27)
        u,v=field(tile)
        tile=shade(tile,1+.85*np.exp(-((u-.18)/.18)**2-((v-.57+.24*u)/.15)**2))
        line(tile,[(.7,6.5),(3.5,5.8),(7,5.2),(9,5.4)],'#8a8c91',.9)
        line(tile,[(0,9),(12,9.2),(19,8.9),(32,9)],'#0f1115',1.6)
        for x in (13,15.5,18):
            line(tile,[(x,3.8),(x+2,4.5)],'#4b4b50',.8)
    else:
        raise ValueError(name)
    return tile


face_parts={'head','hair','mouth','ears','neck'}
for name,p in parts.items():
    if name in face_parts:
        continue
    x,y,w,h=p['rect']
    canvas.paste(paint(name,w,h),(x*S,y*S))

small=canvas.resize(base.size,Image.LANCZOS)
# Clamp the filter at island boundaries to avoid pulling adjacent materials into the edge.
for name,p in parts.items():
    x,y,w,h=p['rect']
    tile=canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
    if p['uv']=='tube':
        tile.paste(tile.crop((0,0,1,h)),(w-1,0))
    small.paste(tile,(x,y))
img=small.quantize(colors=256,dither=Image.NONE).convert('RGB')
draw=ImageDraw.Draw(img)
x,y,_,_=parts['torso']['rect']
for bx,by in [(19,i) for i in (10,21,32,43,53)]+[(10,19),(27,19)]:
    draw.ellipse((x+bx-1,y+by-1,x+bx+1,y+by+1),fill='#425063')
    draw.point((x+bx,y+by-1),fill='#bac3cb')
img=paint_head(MODEL_DIR,img,skin=skin,iris='#2a1a10',hair='#1e1816',
               brow_tilt=-.6,smile=-.2,contrast=1.1,fringe=0)
img.save(MODEL_DIR/'texture.png')

"""Paint the gentleman's atlas from its build-generated UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, metal, weave, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
SUIT = '#2e3038'
SKIN = '#c99470'
HAIR = '#2e2622'


def pixels(array):
    return Image.fromarray(np.clip(array, 0, 255).astype('uint8'))


def paint_panel(name):
    part = parts[name]
    ox, oy, w, h = part['rect']
    size = (w*S, h*S)
    y, x = np.mgrid[:h*S, :w*S] / S
    u, v = x/w, y/h
    def blob(a, b, rx, ry):
        return np.exp(-((x-a)/rx)**2 - ((y-b)/ry)**2)

    def cloth(width, height, color, **kw):
        return folds(width, height, color, **kw).resize((width*S, height*S), Image.BICUBIC)

    panel = cloth(w, h, SUIT, seed=ox+7, strength=.85, drop=.38)
    def line(points, color, width=1):
        ImageDraw.Draw(panel).line([(a*S, b*S) for a,b in points], fill=color,
                                   width=max(1, round(width*S)), joint='curve')

    def inset(points, fabric):
        mask = Image.new('L', size)
        ImageDraw.Draw(mask).polygon([(a*S,b*S) for a,b in points], fill=255)
        panel.paste(fabric, (0,0), mask)

    if name in ('torso','jacket_hem'):
        half = w//2+1
        for start, width in [(0,half),(half,w-half)]:
            panel.paste(cloth(width,h,SUIT,seed=start+5,drop=.26,strength=.68), (start*S,0))
        spine = half + (w-half)/2
        value = 1-.36*np.exp(-((x-spine)/3)**2)+.27*blob(spine-8,6,6,12)+.22*blob(spine+8,6,6,12)
        panel = pixels(np.asarray(panel)*value[:,:,None])
        line([(spine,1),(spine-.4,h*.58),(spine,h)], '#222329', .7)

    if name == 'torso':
        for start in (0,42):
            for sign in (-1,1):
                line([(start+21+sign*8,1),(start+21+sign*14,4),(start+21+sign*20,9)], '#202128', .8)
        shirt = cloth(w,h,'#c9c6bd',seed=8, strength=.65)
        shirt = pixels(np.asarray(shirt)*(.64+.53*blob(19,10,8,16))[:,:,None])
        inset([(12,-1),(31,-1),(26,15),(21.5,34),(17,18)],shirt)
        tie = cloth(w,h,'#8c334b',seed=9, strength=.3)
        tie = pixels(np.asarray(tie)* (.78+.47*np.exp(-((x-21)/1.4)**2))[:,:,None])
        ImageDraw.Draw(tie).line([(18*S,16*S),(25*S,12*S)],fill='#ad7a78',width=3)
        inset([(19,-1),(24,-1),(23,5),(22,7),(24.6,18),(21.5,32),(18.4,18),(21,7)],tie)
        line([(21.5,33),(20,40),(20,58)],'#18191e',1)
        inset([(31,18),(32,14.5),(34,16),(36,13.8),(37,17)],cloth(w,h,'#ded9ce',seed=15,round_=.12,drop=.20))
        line([(30.7,18.8),(38,17.4)],'#15161c',1.6)
        line([(30.7,18),(38,16.6)],'#505059',.8)
    elif name == 'jacket_hem':
        for left, slope in [(3,1),(24,-1)]:
            pts=[(left,5),(left+10,5+slope),(left+9,9+slope),(left+1,9)]
            inset(pts,cloth(w,h,'#3b3c43',seed=17))
            line(pts[2:]+[pts[0]],'#202126',.9)
        cut=[(18.5,0),(18.5,10),(17.7,15),(16,20),(13,24),
             (24,24),(21,20),(19.5,15),(19,10)]
        inset(cut,cloth(w,h,'#202128',seed=41))
        line(cut[:5],'#43434a',.7)
        line([(56,9),(56,17),(53.8,24)],'#191a20',1.2)
    elif name == 'lapels':
        panel = cloth(w,h,'#41434a',seed=13,drop=.4,strength=.4)
        for polygon in part['polys']:
            pts=[(a-ox,b-oy) for a,b in polygon]
            line(pts+[pts[0]],'#56575c',1.0)
        line([(16.2,6.6),(18.8,5.3)],'#202126',1)
    elif name == 'collar':
        panel=cloth(w,h,'#cccac2',seed=21,round_=.5,drop=.48,strength=.4)
        inset([(6,1),(12.8,1),(12,7),(10.5,12),(8.3,12),(7,7)],
              cloth(w,h,'#733946',seed=12,drop=.5))
        line([(6,1),(7.2,7)],'#e5dfd0',.8)
    elif name == 'hat':
        panel=metal(w,h,'#1c1c20',streak=.40).resize(size,Image.BICUBIC)
        panel=pixels(np.asarray(panel)+((14+13*(1-v))*np.exp(-((u-.40)/.12)**2))[:,:,None])
        band=weave(w,6,'#333238',cell=2,seed=19).resize((w*S,6*S),Image.BICUBIC)
        panel.paste(band,(0,round(23.5*S)))
        line([(0,29.6),(w,29.6)],'#19181b',.7)
        line([(0,.4),(w,.4)],'#424148',.7)
    elif name in ('hips','thigh_L','shin_L'):
        centers=[w*.38,w*.62] if name=='hips' else [w*.5]
        value=1.02-.18*np.exp(-((v-.01)/.08)**2)
        for c in centers:
            ridge=x-c-.45*np.sin(v*4)
            value=value+.52*np.exp(-((ridge+1)/2.1)**2)-.40*np.exp(-((ridge-1)/1.35)**2)
        panel=pixels(np.asarray(panel)*value[:,:,None])
    elif name in ('uparm_L','forearm_L'):
        elbow=h-3 if name=='uparm_L' else 3
        value=1+.30*blob(w*.45,6,8,10)
        for a,b in [(w*.26,elbow-3),(w*.69,elbow+2)]:
            axis=y-b-(x-a)*.32
            span=np.exp(-((x-a)/7)**2)
            value+=span*(.29*np.exp(-((axis+1.6)/1.5)**2)-.48*np.exp(-(axis/1.2)**2))
        panel=pixels(np.asarray(panel)*value[:,:,None])
        if name=='forearm_L':
            panel.paste(cloth(w,3,'#d0cdc3',seed=5,round_=.48,drop=.23),(0,25*S))
    elif name=='hand_L':
        value=.67+.37*blob(7,8,6,13)-.12*v
        for a in (3.5,6,8.5,11):
            value+=.16*blob(a,15.5,1.1,1.7)
        panel=pixels(np.array(ImageColor.getrgb(SKIN))*value[:,:,None]**np.array([1,1.25,1.5]))
        for a in (4.4,7,9.7):
            line([(a,15.7),(a-.4,19),(a-.6,24)],'#724a39',.65)
    elif name=='foot_L':
        panel=leather(w,h,'#18161a',seed=19,worn=.18).resize(size,Image.BICUBIC)
        panel=pixels(np.asarray(panel)+(86*blob(5,5.1,5,1.25)+22*blob(23,2.1,6,1.5))[:,:,None])
        line([(8,4),(9,5.8),(10,8.6)],'#131318',.75)
        for a in (12,14.5,17):
            line([(a,3.4),(a+2,4.3)],'#494448',.65)
        line([(0,8.3),(17,8.4),(32,8.2)],'#4b4545',.7)
        line([(0,9.4),(32,9.4)],'#141316',1)
    return panel


def paint():
    base=Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    painted=[]
    for name,p in parts.items():
        if name in ('neck','head','mouth','hair','ears'):
            continue
        x,y,w,h=p['rect']
        canvas.paste(paint_panel(name),(x*S,y*S))
        painted.append(p)
    img=canvas.resize(base.size,Image.LANCZOS)
    # Border columns meet directly on tube meshes. Sample just inside each edge
    # to avoid borrowing an unrelated island's colour through the shrink filter.
    for p in painted:
        if p['uv']=='tube':
            x,y,w,h=p['rect']
            edge=Image.blend(img.crop((x+1,y,x+2,y+h)),img.crop((x+w-2,y,x+w-1,y+h)),.5)
            img.paste(edge,(x,y))
            img.paste(edge,(x+w-1,y))
    img=img.quantize(colors=256,dither=Image.NONE).convert('RGB')
    draw=ImageDraw.Draw(img)
    for name,dx,dy,mid,glint in [('torso',20,39,'#545055','#b9afa1'),
                                 ('forearm_L',22,26,'#ad8852','#ebd8a0')]:
        x,y,_,_=parts[name]['rect']
        a,b=x+dx,y+dy
        draw.ellipse((a-1,b-1,a+1,b+1),fill='#272327')
        draw.point((a,b),fill=mid)
        draw.point((a,b-1),fill=glint)
    img=paint_head(MODEL_DIR,img,skin=SKIN,hair=HAIR,iris='#4a5a4a',contrast=1.25,
                   brow_tilt=-.1,brow_weight=1.3,smile=.5,lash=.8,fringe=0,hairline=.12)
    # Silver at the temples follows the existing locks and lighting.
    x,y,w,h=parts['hair']['rect']
    yy,xx=np.mgrid[:h,:w]
    silver=np.exp(-((xx/w-.25)/.095)**2)+np.exp(-((xx/w-.75)/.095)**2)
    gain=silver*np.clip(yy/h*2.4-.18,0,1)*(1+.55*np.cos(xx*2.8+yy*.34))
    hair=np.asarray(img.crop((x,y,x+w,y+h)))
    img.paste(pixels(hair+gain[:,:,None]*np.array([63,66,67])),(x,y))
    draw=ImageDraw.Draw(img)
    x,y,w,h=parts['head']['rect']
    for side in (0,1):
        for offset,length,tone in [(1,15,'#69615a'),(2,10,'#514b46'),(0,18,'#69655e')]:
            a=x+(w-1-offset if side else offset)
            draw.line([(a,y+21),(a,y+21+length)],fill=tone)
    marks=parts['head']['face_marks']
    ex,ey,ew,eh=marks['eye_on_image_left']
    cx=ex+ew//2
    top=max(ey-2,marks['brow'][1]+1)
    box=(cx-5,top,cx+5,top+10)
    draw.ellipse(box,outline='#ba9252')
    draw.arc(box,190,290,fill='#ecd59a')
    draw.arc(box,15,85,fill='#a88342')
    draw.point((cx-3,top+2),fill='#ebe5c9')
    draw.line([(cx-5,top+6),(cx-6,top+13),(cx-8,top+19),(cx-10,top+21)],fill='#af844c')
    draw.point((cx-7,top+16),fill='#dfbd7c')
    img=sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    paint()



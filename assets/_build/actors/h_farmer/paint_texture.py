"""Paint h_farmer's original costume in native UV coordinates at 4x scale."""
import json
import math
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / 'islands.json').read_text())
parts = {i['part']: i for i in layout['islands'] if not i['shares']}
S = 4
DENIM, SHIRT = '#5a6a4a', '#8a4a3a'
base = Image.open(ROOT / 'texture_base.png').convert('RGB')
sheet = base.resize(tuple(n*S for n in base.size), Image.NEAREST)


def material(w, h, fn, color, **kw):
    im = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, im, big=S, **kw)


def coords(pts):
    return [(round(x*S), round(y*S)) for x, y in pts]


def stroke(im, pts, color, width=1):
    ImageDraw.Draw(im).line(coords(pts), fill=color, width=max(1, round(width*S)), joint='curve')


def grid(im):
    y, x = np.indices((im.height, im.width), dtype=float)
    return (x+.5)/S, (y+.5)/S


def shade(im, factor):
    return Image.fromarray(np.clip(np.asarray(im)*factor[..., None], 0, 255).astype('uint8'))


def check(w, h, seed):
    im = material(w, h, folds, SHIRT, seed=seed, n=3, direction=58)
    x, y = grid(im)
    warp = x + .65*np.sin(y*.18) + .25*np.sin(y*.47)
    weft = y + .75*np.cos(x*.16)
    tau = 2*math.pi
    a = np.cos(warp*tau/(w/5))
    b = np.cos(weft*tau/8.6)
    return shade(im, 1.08-.16*(a+1)/2-.19*(b+1)/2
                 + .10*np.exp(-((a+.63)/.25)**2)+.09*np.exp(-((b+.5)/.28)**2))


def applique(im, cloth, pts, thread=True):
    mask = Image.new('L', im.size)
    ImageDraw.Draw(mask).polygon(coords(pts), fill=255)
    edge = pts+[pts[0]]
    stroke(im, [(x+.3,y+.7) for x,y in edge], '#383a2c', 1.6)
    im.paste(cloth, (0,0), mask)
    if thread:
        for (x,y),(u,v) in zip(edge, edge[1:]):
            length = max(1, math.hypot(u-x,v-y))
            for k in np.arange(.65,length-.3,2.15):
                t, s = k/length, min(1,(k+1)/length)
                stroke(im, [(x+t*(u-x),y+t*(v-y)),(x+s*(u-x),y+s*(v-y))], '#ada483', .55)


def torso_panel(back):
    im = check(40,48,7+back)
    denim = material(40,48,folds,DENIM,seed=14+back,n=5,strength=1.3)
    x,y = grid(im)
    if back:
        denim = shade(denim,.94-.18*np.exp(-((x-20)/4)**2))
        for a,b in [(11,31),(29,9)]:
            applique(im,denim,[(a-2,-2),(a+2,-2),(b+3,32),(b-3,32)])
        bib = [(-1,37),(7,32),(16,25),(24,25),(33,32),(41,37),(41,49),(-1,49)]
    else:
        for a in (10,30):
            applique(im,denim,[(a-2,-2),(a+2,-2),(a+3,18),(a-2,18)])
        bib = [(-1,37),(5,29),(8,15),(32,15),(35,29),(41,37),(41,49),(-1,49)]
    applique(im,denim,bib)
    if not back:
        pocket = material(40,48,folds,'#697756',seed=22,n=4)
        applique(im,pocket,[(11,23),(29,23),(28,32),(21,35),(13,33)])
        stroke(im,[(11,24.5),(29,24.5)],'#49533d',.8)
        brass = material(4,4,metal,'#c6a15f')
        for cx in (10,30):
            mask = Image.new('L', brass.size)
            ImageDraw.Draw(mask).ellipse((1,1,14,14),fill=255)
            ImageDraw.Draw(im).ellipse(coords([(cx-2,15),(cx+2,19)]),fill='#42392c')
            im.paste(brass,((cx-2)*S,15*S),mask)
    return im


def paint(name):
    _,_,w,h = parts[name]['rect']
    if name == 'torso':
        im = Image.new('RGB',(w*S,h*S))
        for back in (0,1):
            im.paste(torso_panel(back),(back*40*S,0))
    elif name == 'hat':
        im = material(w,h,weave,'#c8a860',cell=3)
        x,y = grid(im)
        im = shade(im, 1.12-.15*y/h+.08*np.exp(-((y-5)/6)**2)
                   -.19*np.exp(-((y-46)/2.7)**2))
        band = material(w,8,folds,'#a26757',direction=5,seed=15,n=3)
        im.paste(band,(0,40*S))
        stroke(im,[(0,47.4),(w,47.4)],'#674736',.9)
        # The thin brim is sampled across its entire radius in rows 48-50.
        stroke(im,[(0,48.6),(w,48.6)],'#d0ae71',.8)
        stroke(im,[(0,50.4),(w,50.4)],'#76603d',1.2)
        rng=random.Random(84)
        for k in np.arange(0,w,1.45):
            stroke(im,[(k,48.2),(k+rng.uniform(-.6,.6),rng.uniform(49.5,51))],
                   rng.choice(['#ae8a51','#917346','#d9b979']),.65)
    elif name == 'plait':
        im=Image.new('RGB',(w*S,h*S),'#a8a49c')
        x,y=grid(im)
        twist=y/6.6 - .45*np.cos(2*np.pi*x/w)
        lobe=(1+np.cos(2*np.pi*twist))*.5
        shine=.71+.32*lobe-.17*(2*x/w-1)**2+.08*np.cos(2*np.pi*twist*4)
        im=shade(im,shine-.12*y/h)
        tie=material(w,3,folds,'#a16b4e',seed=4,direction=12,n=2)
        im.paste(tie,(0,22*S))
    elif name in ('hips','thigh_L'):
        im=material(w,h,folds,DENIM,seed=32 if name=='hips' else 41,
                    n=6,direction=66,spread=27,strength=1.3)
        for k in (.25,.75):
            stroke(im,[(w*k,0),(w*k-1,h*.6),(w*k,h)],'#42503a',1)
            stroke(im,[(w*k+1,0),(w*k,h*.6),(w*k+1,h)],'#858b67',.55)
        if name=='hips':
            for k in (0,1):
                path=[(21,3),(19,7),(16,10),(12,11)]
                stroke(im,[(w-x if k else x,y) for x,y in path],'#3d4836',1.4)
            loop=[(9,8),(10,13),(14,17),(18,16),(20,13)]
            stroke(im,[(x,y+1.2) for x,y in loop],'#343c2e',3.4)
            stroke(im,loop,'#778163',2.8)
            stroke(im,loop,'#a2a183',.6)
        else:
            patch=material(w,h,folds,'#737861',seed=44,direction=69,n=4)
            applique(im,patch,[(22,27),(36,26),(38,36),(23,38)])
    elif name in ('uparm_L','forearm_L'):
        im=check(w,h,48 if name=='uparm_L' else 51)
        if name=='forearm_L':
            im.paste(material(w,3,folds,'#784639',n=2,direction=0,seed=54),(0,22*S))
            stroke(im,[(0,22.7),(w,22.7)],'#ab7860',.55)
    elif name=='neckerchief':
        im=material(w,h,folds,'#c8a040',seed=61,direction=18,n=3)
        draw=ImageDraw.Draw(im)
        for j in range(2,h,4):
            for i in range(1+2*((j//4)%2),w,5):
                draw.ellipse(coords([(i,j),(i+.9,j+.9)]),fill='#e9d396')
    elif name=='hand_L':
        im=material(w,h,leather,'#a08a60',seed=67,worn=.85)
        x,y=grid(im)
        im=shade(im,1+.16*np.exp(-((y-11-.9*np.sin(x))/1.5)**2))
        for k in (5.7,8.9,12.1):
            stroke(im,[(k+.7,12.8),(k,17),(k-.5,22)],'#62533c',.8)
            stroke(im,[(k+1,14),(k+.45,20)],'#b29b73',.6)
        stroke(im,[(2.5,10),(4,8.5),(5.2,5.6)],'#766044',.8)
    else:
        im=material(w,h,leather,'#2e3a2a',worn=.12,seed=71)
        x,y=grid(im)
        shin=name=='shin_L'
        if shin:
            gloss=np.exp(-((x-w*(.39+.032*np.sin(y/9)))/1.3)**2-((y-14)/12)**2)
            im=shade(im,1+.98*gloss+.23*np.exp(-((x-22)/5)**2))
            stroke(im,[(0,2.5),(w,2.5)],'#222c22',1)
            stroke(im,[(0,1.4),(w,1.4)],'#68705a',.8)
        else:
            im=shade(im,1+.63*np.exp(-((x-13)/10)**2-((y-5.5)/1.15)**2))
        rng=random.Random(74+shin)
        for i in range(125 if shin else 38):
            cx=rng.uniform(0,w)
            cy=h-rng.expovariate(1/(4.5 if shin else 1.7))-(0 if shin else 2)
            r=rng.uniform(.28,1.8)
            ImageDraw.Draw(im).ellipse(coords([(cx-r,cy-r*.65),(cx+r,cy+r*.7)]),
                                       fill=rng.choice(['#5a503b','#70634a','#4d4937','#857452']))
        if not shin:
            stroke(im,[(0,9.3),(w,9.3)],'#272b23',2.7)
            stroke(im,[(0,8.2),(w,8.2)],'#605a45',.65)
    return im


for name in ('torso','hat','plait','hips','thigh_L','uparm_L','forearm_L',
             'neckerchief','hand_L','shin_L','foot_L'):
    x,y,w,h=parts[name]['rect']
    sheet.paste(paint(name),(x*S,y*S))

# Clamp the resampling kernel at each material boundary.
atlas=sheet.resize(base.size,Image.LANCZOS)
for part in parts.values():
    x,y,w,h=part['rect']
    tile=sheet.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
    if part['uv']=='tube':
        tile.paste(tile.crop((0,0,1,h)),(w-1,0))
    atlas.paste(tile,(x,y))
atlas=atlas.quantize(colors=256,dither=Image.NONE).convert('RGB')
tx,ty,_,_=parts['torso']['rect']
for bx in (10,30):
    atlas.putpixel((tx+bx-1,ty+16),(223,197,137))
atlas=paint_head(ROOT,atlas,skin='#c89068',iris='#4a3020',hair='#a8a49c',
                 brow='#8a8680',brow_tilt=-.3,smile=1,grin=.3,blush=.5,
                 contrast=1.3,lash=.9)
# Four soft creases just outside the eyes and alongside the lifted cheeks.
marks=parts['head']['face_marks']
mask=Image.new('L',atlas.size)
draw=ImageDraw.Draw(mask)
for sign in (-1,1):
    eye=marks['eye_on_image_left' if sign==-1 else 'eye_on_image_right']
    ex=eye[0] if sign==-1 else eye[0]+eye[2]-1
    ey=eye[1]+eye[3]-2
    draw.line([(ex+sign,ey),(ex+2*sign,ey),(ex+4*sign,ey-1)],fill=56)
    nx,ny=marks['nose']
    draw.line([(nx+sign*5,ny+1),(nx+sign*8,ny+3),(nx+sign*9,ny+6),
               (nx+sign*9,ny+8)],fill=68)
depth=np.asarray(mask.filter(ImageFilter.GaussianBlur(.56)))/255
atlas=shade(atlas,1-depth*.83)
atlas=sync_mouth_frames(ROOT,atlas)
atlas.save(ROOT/'texture.png')
print('Painted woven straw, checked cotton, sage denim, worn gloves and muddy rubber boots.')
print('Painted the smiling face, grey plait and synchronized mouth frames.')
print('Shared thigh UVs repeat the knee patch. On-model review awaits the rebuild.')

"""Paint the miner-builder atlas from its original UV layout."""
import json
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
SKIN, HAIR = '#9a6a46', '#2a201a'
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
atlas = base.resize(tuple(n*S for n in base.size), Image.NEAREST)


def pigment(array):
    return Image.fromarray(np.clip(array, 0, 255).astype('uint8'))


def paint(name):
    x, y, w, h = parts[name]['rect']
    color = parts[name]['color']
    tile = Image.new('RGB', (w*S, h*S), color)
    yy, xx = np.mgrid[:h*S, :w*S] / S
    u, v = xx/w, yy/h
    def coat(fn, c=color, **kw):
        on_canvas(fn, 0, 0, w, h, c, tile, big=S, **kw)

    def shade(value):
        tile.paste(pigment(np.asarray(tile) * value[..., None]))

    def line(points, c, width=1):
        ImageDraw.Draw(tile).line([(round(a*S), round(b*S)) for a,b in points],
                                  fill=c, width=max(1, round(width*S)), joint='curve')

    def stitch(a, b, c, pitch=2.5):
        a, b = np.array(a), np.array(b)
        count = max(1, round(np.linalg.norm(b-a)/pitch))
        for i in range(count):
            line([a+(b-a)*(i+.12)/count, a+(b-a)*(i+.62)/count], c, .55)

    def panel(fn, c, points, seed):
        layer = fn(w, h, c, seed=seed).resize(tile.size, Image.BICUBIC)
        mask = Image.new('L', tile.size)
        ImageDraw.Draw(mask).polygon([(round(a*S),round(b*S)) for a,b in points], fill=255)
        tile.paste(layer, mask=mask)

    # Two broad forward planes catch different amounts of overhead light.
    planes = np.choose(np.minimum((u*4).astype(int), 3), [.81, 1.09, .98, .77])
    if name == 'torso':
        for i in range(2):
            on_canvas(folds, i*50, 0, 50, h, color, tile, seed=13+i, n=4, strength=.85)
        local = xx % 50
        column = (local+1.5+.55*np.sin(yy/10)) % 10
        row = (yy+.8*np.cos(local/7)) % 10
        def trough(t):
            return np.exp(-(np.minimum(t,10-t)/.78)**2)
        puff = np.sin(np.pi*column/10)*np.sin(np.pi*row/10)
        lighting = 1.08+.22*puff-.21*trough(column)-.24*trough(row)
        lighting -= .18*(xx>50)*np.exp(-((local-25)/4)**2)
        lighting -= .16*((local<10)|(local>39))+.27*(yy>44)
        shade(lighting)
        for side in (0,50):
            for row_y in (10,20,30,40):
                for col in range(2,49,4):
                    py=row_y-.8*np.cos(col/7)
                    line([(side+col,py+.6),(side+col+1,py+.6)], '#748068', .45)
        neckline=[(12,-1),(17,4),(25,9),(33,4),(38,-1)]
        panel(folds,'#a89a7a',neckline,19)
        line(neckline,'#324635',2)
        line([(25,9),(25,44)],'#354936',1.5)
        for py in (15,27,39):
            line([(25,py),(25,py+1)],'#998c65',1.3)
        strap=[(53,-2),(60,-2),(97,49),(90,49)]
        panel(leather,'#745539',strap,16)
        line([strap[0],strap[3]],'#392b22',1.1)
        stitch((59,0),(93,46),'#ae8a60',3)
    elif name in ('hips','thigh_L','shin_L','uparm_L'):
        sleeve = name=='uparm_L'
        coat(folds,n=3 if sleeve else 5, seed={'hips':4,'thigh_L':28,'shin_L':32,'uparm_L':9}[name],
             direction=63 if name!='hips' else 22, strength=1.55 if sleeve else 1.35)
        shade(planes*(1-.12*v))
        seam=w*.25
        line([(seam,0),(seam,h)],'#716954' if sleeve else '#373743',.9)
        stitch((seam+1,0),(seam+1,h),'#b0a485' if sleeve else '#74707a',3)
        if name in ('thigh_L','shin_L'):
            top = name=='thigh_L'
            left, right = w*.36,w*.66
            pts = ([(left-1,h+2),(left,h-9),(left+3,h-11),(right-2,h-10),(right,h+2)] if top
                   else [(left,-2),(left+1,8),(left+4,10),(right-2,9),(right,-2)])
            panel(folds,'#575767',pts,40)
            line(pts,'#393944',1.2)
            for a,b in zip(pts,pts[1:]):
                stitch(a,b,'#89838a')
    elif name=='forearm_L':
        light=(.73+.27*np.sin(np.pi*u)**.9)*(1-.12*v)*np.minimum(1,planes+.03)
        light-=.14*np.exp(-((yy-4.5)/1.5)**2)
        tile.paste(pigment(np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.25,1.45]))
        on_canvas(folds,0,0,w,4,'#a89a7a',tile,direction=5,n=2,seed=10)
        line([(0,3.7),(w,3.7)],'#655944',.8)
    elif name=='apron':
        coat(leather,seed=42,round_=.18,worn=.8)
        shade(1.06-.25*v-.26*np.exp(-np.minimum(xx,w-xx)/1.6)-.29*np.exp(-yy/3))
        pocket=[(6,10),(24,9),(24,21),(20,24),(9,23),(6,20)]
        panel(leather,'#866447',pocket,72)
        line(pocket+[pocket[0]],'#493423',1.1)
        line([(6,11),(24,10)],'#b7946b',.9)
        for a,b in zip(pocket[1:],pocket[2:]+[pocket[0]]):
            stitch(a,b,'#ac8860')
        stitch((2,30),(29,30),'#947452')
    elif name=='toolbelt':
        coat(leather,seed=23)
        for offset in (0,18):
            on_canvas(leather,offset,0,18,23,'#805d3d',tile,seed=34+offset)
            flap=[(offset,0),(offset+18,0),(offset+18,6),(offset+10,9),(offset,6)]
            panel(leather,'#95704e',flap,21+offset)
            line(flap[2:],'#443324',1.3)
            line([(offset+9,5),(offset+9,7)],'#bca074',1.5)
        for py in (25,43):
            stitch((0,py),(36,py),'#a38058')
        rim=[(15.5,27),(20.5,27),(20.5,42),(15.5,42),(15.5,27)]
        line(rim,'#352e28',2.8)
        line(rim,'#838781',1.45)
        line(rim[:2],'#c0bdb0',1)
        line([(17.7,35),(20.7,35)],'#a5a59a',1.4)
    elif name=='hat':
        coat(metal,seed=5)
        shade((1.35-.25*v)*np.where((yy>=10.25)&(yy<22),.71,1)*(.91+.13*np.sin(np.pi*u)))
        line([(0,10.8),(36,10.8)],'#555547',.9)
        line([(0,22.5),(36,22.5)],'#9a9780',1)
        for a,b in [((6,8),(9,6)),((23,7),(24.5,6)),((28,18),(31,17)),((13,13),(15,12))]:
            line([a,b],'#a09c83',.7)
    elif name=='headlamp':
        coat(metal,'#aa8751',seed=11)
        line([(0,4),(10,4)],'#b09a66',1)
        line([(0,5.5),(10,5.5)],'#e0d090',1.5)
    elif name=='hand_L':
        coat(leather,seed=18)
        shade((1.1-.3*v+.17*np.exp(-((yy-12)/1.7)**2)))
        line([(0,4),(15,5)],'#584630',1.5)
        stitch((1,3),(15,4),'#c2a47e')
        for k in (6.1,8.8,11.6):
            line([(k,13),(k+.2,16),(k-.55,21)],'#463526',.95)
            line([(k+.6,12),(k+1.75,12.3)],'#b69b76',.9)
    elif name=='foot_L':
        coat(leather,seed=12)
        shade(1.12-.22*v)
        line([(0,8.6),(28,8.6)],'#28231f',2.7)
        line([(0,7.5),(28,7.5)],'#806243',.65)
        line([(8,3),(10,5),(10,7)],'#3e2c21',1)
        for k in (14,17,20):
            line([(k,2.9),(k+2.6,4.8)],'#322720',1.6)
            line([(k,2.6),(k+2.5,4.35)],'#baa180',.9)
    elif name=='pickaxe':
        grain=np.sin(3.6*xx+.48*np.sin(yy/4)+.03*yy)
        shade(.64+.47*np.sin(np.pi*u)+.115*grain-.10*v)
        panel(leather,'#664631',[(0,18),(9,18),(9,25),(0,25)],31)
        line([(0,24),(9,22)],'#a07a52',.85)
    elif name=='pickaxe_head':
        coat(metal,'#5d6061',seed=6)
        shade(1.15-.28*v)
        line([(0,1.6),(4.8,6.8),(10.8,1.4)],'#a3a59e',1.15)
    else:
        raise ValueError(name)
    atlas.paste(tile,(x*S,y*S))


def add_beard(img):
    x,y,w,h=parts['head']['rect']
    marks=parts['head']['face_marks']
    mx,my=marks['mouth']
    ny=marks['nose'][1]
    yy,xx=np.mgrid[y:y+h,x:x+w]
    dx=abs(xx-mx)
    # The cheek line rises towards the ears. Leave an opening around the lips.
    cheek=np.interp(dx,[0,6,9,13,18,24],[my+4,my+3,my-.3,my-1.6,ny+1.8,ny+.5])
    beard=np.clip((yy-cheek+.2)/1.15,0,1)
    upper=ny+1.7+.027*dx**2
    lower=my-1.65+.018*dx**2
    moustache=np.minimum.reduce([np.clip((yy-upper+.65)/.85,0,1),
        np.clip((lower-yy+.4)/.8,0,1),np.clip(9-dx,0,1)])
    alpha=np.maximum(beard,moustache)
    tone=.78+.48*np.exp(-((yy-51)/4.1)**2)*np.exp(-(dx/22)**2)+.18*moustache
    hair=np.array(ImageColor.getrgb(HAIR))*tone[...,None]
    rng=random.Random(32)
    for _ in range(130):
        i,j=rng.randrange(w),rng.randrange(ny+1-y,h)
        if alpha[j,i]>.8:
            hair[j,i]*=rng.choice([.72,1.4,1.55])
    original=np.asarray(img.crop((x,y,x+w,y+h)))
    img.paste(pigment(original*(1-alpha[...,None])+hair*alpha[...,None]),(x,y))


for part in parts:
    if part not in {'head','hair','neck','ears','mouth'}:
        paint(part)

# Filter each island border independently so neighbouring materials cannot bleed.
small = atlas.resize(base.size, Image.LANCZOS)
for part in parts.values():
    x, y, w, h = part['rect']
    patch = atlas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h), Image.LANCZOS)
    if part['uv'] == 'tube':
        patch.paste(patch.crop((0,0,1,h)), (w-1,0))
    small.paste(patch, (x,y))

quantized = small.quantize(colors=256, dither=Image.NONE).convert('RGB')
img = base.copy()
for part in parts.values():
    x, y, w, h = part['rect']
    img.paste(quantized.crop((x,y,x+w,y+h)), (x,y))
x,y,w,h = parts['headlamp']['rect']
for col in range(w):
    img.putpixel((x+col,y+h-1), ImageColor.getrgb('#e0d090'))
img.putpixel((x+w//2,y+h-1), (246,233,177))

img=paint_head(MODEL_DIR,img,skin=SKIN,iris='#2a1a10',hair=HAIR,brow_tilt=0,
               brow_weight=1.6,smile=1,grin=.25,contrast=1.2,lash=.7)
add_beard(img)
x,y,w,h=parts['hair']['rect']
img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


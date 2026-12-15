"""Repaint the h_explorer atlas at its original UV coordinates."""
import json
import math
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
skin, shirt, vest = '#b07a50', '#b8a888', '#6a5a3a'
hemp, pants, hide = '#a08a5a', '#7a6a4a', '#4a3020'
base = Image.open(MODEL_DIR / 'texture_base.png').convert('RGB')
canvas = base.resize((base.width*S, base.height*S), Image.Resampling.NEAREST)
tiles = {}


def coords(points):
    return [(round(x*S), round(y*S)) for x, y in points]


def line(im, points, color, width=1):
    ImageDraw.Draw(im).line(coords(points), fill=color, width=max(1,round(width*S)), joint='curve')


def seam(im, points, light='#a28e67', dark='#473d2c'):
    line(im, points, dark, 1.6)
    line(im, [(x,y-.6) for x,y in points], light, .65)


def material(fn, w, h, color, **kw):
    im = Image.new('RGB', (w*S,h*S))
    return on_canvas(fn, 0, 0, w, h, color, im, big=S, **kw)


def tile(part, fn, **kw):
    _, _, w, h = parts[part]['rect']
    im = material(fn, w, h, parts[part]['color'], **kw)
    tiles[part] = im
    return im


def panel(im, points, fn, color, **kw):
    xs, ys = zip(*points)
    x,y = math.floor(min(xs)),math.floor(min(ys))
    w,h = math.ceil(max(xs))-x+1, math.ceil(max(ys))-y+1
    mask = Image.new('L',(w*S,h*S))
    ImageDraw.Draw(mask).polygon(coords([(a-x,b-y) for a,b in points]),fill=255)
    im.paste(material(fn,w,h,color,**kw),(x*S,y*S),mask)


def band(im, y, h, fn, color, **kw):
    im.paste(material(fn, im.width//S,h,color,**kw),(0,y*S))


def buckle(im,x,y,w,h):
    points = [(x,y),(x+w,y),(x+w,y+h),(x,y+h),(x,y)]
    line(im,points,'#32291d',2.3)
    line(im,points,'#ae9461',1.15)
    line(im,[(x,y),(x+w-.8,y)],'#e0c492',.8)
    line(im,[(x+w/2,y+h+.2),(x+w/2,y+h*.4)],'#cab583',.85)


def pocket(im,x,y,w,h,color):
    body = [(x+.4,y+1),(x+w-.5,y+1),(x+w,y+h-1),(x+w-2,y+h),(x+1,y+h-.2)]
    line(im,body+[body[0]],'#3e3627',2)
    panel(im,body,folds,color,n=2,seed=int(x+y),drop=.3)
    seam(im,[(x+1,y+3),(x+1.3,y+h-1),(x+w-1,y+h-.7)],'#a08e68')
    seam(im,[(x+w*.6,y+3),(x+w*.55,y+h-1.5)],'#998663','#5a4d34')
    flap=[(x-.3,y),(x+w+.4,y-.3),(x+w,y+3),(x+w*.55,y+4.3),(x,y+3)]
    line(im,flap+[flap[0]],'#3d3223',1.7)
    panel(im,flap,folds,'#897751',seed=17,n=1,drop=.29)
    line(im,[flap[2],flap[3],flap[4]],'#ad9870',.6)
    line(im,[(x+w*.53,y+2.2),(x+w*.53,y+3)],'#51442d',1.3)


def dust(im,seed):
    w,h=im.size
    rng=np.random.default_rng(seed)
    clouds=Image.fromarray(rng.integers(0,255,(6,10),dtype=np.uint8)).resize((w,h),Image.Resampling.BICUBIC)
    v=np.linspace(0,1,h)[:,None]
    amount=(np.asarray(clouds)/255)**3*(.07+.23*v**3)
    grain=rng.normal(0,1.4,(h,w,1))
    a=np.asarray(im)*(1-amount[:,:,None])+np.array([181,156,116])*amount[:,:,None]+grain
    return Image.fromarray(np.clip(a,0,255).astype('uint8'))


torso=tile('torso',folds,n=5)
for side,seed in [(0,11),(47,13)]:
    torso.paste(material(folds,47,55,vest,n=6,seed=seed,strength=1.65,drop=.32),(side*S,0))
# Back shoulder yoke, double-stitched above a shallow central pleat.
panel(torso,[(47,0),(94,0),(94,14),(72,18),(66,17),(47,13)],folds,'#786747',n=4,seed=14)
seam(torso,[(47,13),(68,17.5),(72,18),(94,14)])
line(torso,[(70,18.4),(70,24),(69.5,35)],'#514732',1.2)
# The open vest narrows from a shirt V into a slim visible placket.
opening=[(13,-1),(34,-1),(29,10),(26,23),(26,40),(28,55),(20,55),(21,33),(20,21),(16,10)]
panel(torso,opening,folds,shirt,n=4,seed=22,drop=.34)
for edge in [[(13,0),(16,10),(20,21),(21,33),(20,54)],[(34,0),(29,10),(26,23),(26,40),(28,54)]]:
    seam(torso,edge,'#a28c61','#443925')
for side in [-1,1]:
    collar=[(23.5+side*a,b) for a,b in [(1,0),(8,0),(10,5),(5,12),(4,6)]]
    panel(torso,collar,folds,'#cbba94',n=1,seed=4)
    line(torso,collar[2:],'#756547',.8)
line(torso,[(24,12),(23,54)],'#7a6b50',.7)
for y in (16,29,40,50):
    line(torso,[(24,y),(24,y+.6)],'#554935',1.2)
for x in (5.5,28.5):
    pocket(torso,x,16,12,10,'#7c6a46')
for x in (6.5,28):
    pocket(torso,x,36,12.5,13,'#786641')
for x in (0,47):
    seam(torso,[(x,51),(x+19,52),(x+33,51.5),(x+46,51)],'#897650')
# Anchor the leather sling to the same shoulder and satchel on both projections.
for a,b in [((13,-1),(39.5,55)),((81,-1),(54.5,55))]:
    x,y=a
    X,Y=b
    strip=[(x-2,y),(x+2,y),(X+2,Y),(X-2,Y)]
    line(torso,strip+[strip[0]],'#32281c',2)
    panel(torso,strip,leather,'#735036',seed=4)
    line(torso,[strip[0],strip[3]],'#aa8054',.7)
    line(torso,[strip[1],strip[2]],'#482e20',.8)
seam(torso,[(18.4,16.4),(22.7,14.4)],'#c7ac73','#423720')

hat=tile('hat',folds,n=3,strength=.4,seed=21,round_=.29,drop=.28)
for x in (5,15,25,35,45):
    seam(hat,[(x,1),(x+.4,7),(x,16),(x-.4,28)],'#d3c399','#8e805f')
    for y in range(5,27,3):
        line(hat,[(x+1,y),(x+1,y+.7)],'#baab87',.55)
band(hat,27,8,folds,'#998662',direction=0,n=3,seed=17)
for y in (28.4,32,34.6):
    seam(hat,[(0,y),(18,y-.4),(36,y+.3),(50,y)],'#b2a079','#796949')
band(hat,36,2,folds,'#757866',n=1,seed=13)
line(hat,[(0,35.6),(50,35.6)],'#c4b691',1)
colar=tile('collar',folds,n=2,seed=12,drop=.36)
seam(colar,[(0,14),(6,15),(12,14)],'#c1ae87','#887652')

bag=tile('satchel',folds,n=4,seed=34,strength=1.4)
# First quarter wraps the outward-facing broad wall of the left hip bag.
flap=[(-1,-1),(24,-1),(22,7),(18,11),(15,12),(4,12),(0,10),(-1,8)]
panel(bag,flap,leather,'#775336',seed=23)
panel(bag,[(54,-1),(75,-1),(75,10),(73,10),(61,8),(55,6)],leather,'#775336',seed=23)
seam(bag,[(0,9.5),(4,11.5),(15,11.5),(18,10.5),(21,7)],'#ae8960','#3b2b21')
for x in (3.5,13):
    panel(bag,[(x,7),(x+2.8,7),(x+3,17),(x+1,18),(x,17)],leather,'#775337',seed=6)
    buckle(bag,x-.3,12,3.5,3)
for x in (19,36,55):
    seam(bag,[(x,10),(x+.5,15),(x,21)],'#9e8357','#413523')
for x in range(1,74,3):
    line(bag,[(x,19.7),(x+1.3,19.7)],'#9d855d',.65)
rope=tile('rope',weave,cell=3,seed=7)
for x in range(-6,15,4):
    seam(rope,[(x,7),(x+2,4),(x+4.2,0)],'#bca675','#6b5836')

hips=tile('hips',folds,n=5,direction=70,seed=47)
band(hips,3,7,leather,'#65472e',seed=26)
for x in (6,17,34,45):
    panel(hips,[(x,2),(x+2.6,2),(x+2.2,11),(x,10)],folds,pants,n=1,seed=12)
buckle(hips,22,4,6.3,4.5)
seam(hips,[(26,11),(26,20),(24,23)],'#897958','#5c4e36')
thigh=tile('thigh_L',folds,n=6,direction=68,strength=1.6,seed=37)
seam(thigh,[(14,0),(13,18),(14,45)],'#a08e69','#564b36')
pocket(thigh,7,12,14,17,'#847351')
seam(thigh,[(40,0),(36,7),(31,10)],'#a5936b','#564831')

boot=tile('shin_L',leather,seed=43,worn=.75)
band(boot,0,4,leather,'#644936',seed=9)
seam(boot,[(0,3.4),(47,3.4)],'#91745a','#34271e')
panel(boot,[(17,5),(30,5),(28,39),(25,46),(20,43)],leather,'#39291e',seed=18)
for side in (-1,1):
    seam(boot,[(23.5+side*7,4),(23.5+side*6,22),(23.5+side*4,39)],'#957251','#39271c')
for i in range(6):
    y=6+i*5.2
    dx=5.7-.27*i
    for s in (-1,1):
        x=23.5+s*dx
        line(boot,[(x-.5,y),(x+.5,y)],'#ae926e',1.8)
        pts=[(x,y),(23.5-s*(dx-.27),y+5.2)]
        line(boot,pts,'#2e241d',2)
        line(boot,pts,'#af916b',1)
for x,y in [(4,36),(26,42),(10,39)]:
    seam(boot,[(x,y),(x+4,y+1),(x+8,y+.3)],'#76553b','#3c2a20')
foot=tile('foot_L',leather,seed=57)
seam(foot,[(9,2),(10,6),(9,9)],'#937052','#38291e')
band(foot,9,3,leather,'#342b22',seed=18)
seam(foot,[(0,9),(17,9.4),(32,8.8)],'#8d7053','#30261d')
arm=tile('uparm_L',folds,n=3,direction=59,strength=1.7,seed=41)
band(arm,28,6,folds,'#ac9b79',direction=0,n=2,seed=35)
seam(arm,[(0,28),(17,28.5),(38,28)],'#d2c09a','#796b50')


def bare(part):
    _,_,w,h=parts[part]['rect']
    v,u=np.mgrid[0:h*S,0:w*S]
    u=u/(w*S-1)
    v=v/(h*S-1)
    strength=(.59+.4*np.sin(np.pi*u)**.9)*(.99-.13*v)
    strength+=.08*np.exp(-((u-.44-.08*v)/.14)**2-((v-.45)/.35)**2)
    rgb=ImageColor.getrgb(skin)*strength[:,:,None]**np.array([1,1.25,1.45])
    tiles[part]=Image.fromarray(np.uint8(rgb))
    return tiles[part]


arm=bare('forearm_L')
band(arm,0,5,folds,shirt,n=2,direction=0,seed=24)
seam(arm,[(0,4.7),(18,4.8),(36,4.7)],'#a08c69','#75543d')
band(arm,19,4,leather,'#563b2a',seed=52)
panel(arm,[(8,18),(12,18),(13,20),(12,23),(8,23),(7,21)],metal,'#988975',seed=4)
line(arm,[(9,19.5),(11,19.5),(11,21.5),(9,21.5)],'#403e35',1.2)
hand=bare('hand_L')
for i in range(4):
    x=2.9+i*2.75
    y=13+abs(i-1.2)*.8
    seam(hand,[(x-.7,y),(x,y-.5),(x+.8,y)],'#bc8a62','#8c6040')
    if i<3:
        line(hand,[(x+1.2,y+1.3),(x+1.5,19),(x+1,24)],'#785035',.85)
    line(hand,[(x,21),(x+.7,22.2)],'#b5835e',1)

for seed,(part,im) in enumerate(tiles.items(),1):
    x,y,w,h=parts[part]['rect']
    if part not in ('hand_L','forearm_L'):
        im=dust(im,seed)
    canvas.paste(im,(x*S,y*S))
img=canvas.resize(base.size,Image.Resampling.LANCZOS)
# Downsample each packed edge in isolation to exclude the adjacent island's colour.
for part in tiles:
    x,y,w,h=parts[part]['rect']
    crop=canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.Resampling.LANCZOS)
    if parts[part]['uv']=='tube':
        edge=Image.blend(crop.crop((0,0,1,h)),crop.crop((w-1,0,w,h)),.5)
        crop.paste(edge,(0,0))
        crop.paste(edge,(w-1,0))
    img.paste(crop,(x,y))
img=img.quantize(colors=256,dither=Image.Dither.NONE).convert('RGB')
for x,y in [(174,71),(4,117),(13,117),(165,6)]:
    img.putpixel((x,y),(211,186,143))

img=paint_head(MODEL_DIR,img,skin=skin,iris='#4a5a6a',brow='#8a847c',hair='#9a948c',
               brow_tilt=.2,brow_weight=1.4,smile=.5,grin=.25,contrast=1.5,
               socket_depth=1.3,lash=.7,hairline=.16,fringe=1)
head=parts['head']
fm=head['face_marks']
x,y,w,h=head['rect']
face=img.crop((x,y,x+w,y+h))
mx,my=fm['mouth']
nx,ny=fm['nose']
# Use the jaw silhouette as the beard boundary, leaving a shaped opening for the lips.
outline=[(-26,-9),(-20,-7),(-17,-3),(-13,1),(-10,1),(-7,-3),(-3,-5),
         (0,-4.6),(3,-5),(7,-3),(10,.7),(13,0),(17,-4),(20,-8),(25,-10),
         (26,17),(-26,17)]
mask=Image.new('L',(w*S,h*S))
md=ImageDraw.Draw(mask)
md.polygon(coords([(mx-x+a,my-y+b) for a,b in outline]),fill=255)
opening=[(-8,0),(-5,-1.5),(0,-1),(5,-1.7),(8,-1),(6,2),(2,3),(-2,3),(-6,2)]
md.polygon(coords([(mx-x+a,my-y+b) for a,b in opening]),fill=0)
mask=mask.filter(ImageFilter.GaussianBlur(1.9)).resize((w,h),Image.Resampling.LANCZOS)
yy,xx=np.mgrid[0:h,0:w]
u=(xx-(mx-x))/22
v=(yy-(my-y))/13
light=.80-.25*np.minimum(1,abs(u))-.23*np.maximum(0,v)+.1*np.exp(-((v-.4)/.36)**2)
strands=np.random.default_rng(83).normal(0,.036,(h,w))
beard=np.array([151,144,132])*np.clip(light+strands,.34,.94)[:,:,None]
beard=Image.fromarray(np.uint8(beard))
brush=ImageDraw.Draw(beard)
rng=np.random.default_rng(13)
for i in range(100):
    a=int(rng.integers(1,w-1))
    b=int(rng.integers(ny-y+1,h-1))
    delta=int(rng.choice([-14,17,23]))
    tone=tuple(np.clip(np.array(beard.getpixel((a,b)))+delta,0,255))
    brush.line([(a,b),(a+int(np.sign(mx-x-a)),b+1)],fill=tone)
face.paste(beard,(0,0),mask)
for key,s in [('eye_on_image_left',-1),('eye_on_image_right',1)]:
    ex,ey,ew,eh=fm[key]
    corner=ex-x-1 if s<0 else ex-x+ew
    for dy,end in [(.2,-1.2),(1.6,2.4),(3,5)]:
        wrinkle=Image.new('L',(w*S,h*S))
        line(wrinkle,[(corner,ey-y+1.5+dy),(corner+s*2,ey-y+1.4+dy),(corner+s*4.3,ey-y+1.5+end)],160,.85)
        opacity=wrinkle.filter(ImageFilter.GaussianBlur(1.5)).resize((w,h),Image.Resampling.LANCZOS)
        shadow=Image.fromarray((np.asarray(face)*.73).astype('uint8'))
        face.paste(shadow,(0,0),opacity)
img.paste(face,(x,y))
img=sync_mouth_frames(MODEL_DIR,img)
img.save(MODEL_DIR/'texture.png')

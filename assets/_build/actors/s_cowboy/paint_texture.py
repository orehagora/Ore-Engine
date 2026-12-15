"""Repaint the s_cowboy atlas from its authored UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
LAYOUT = json.loads((MODEL_DIR / 'islands.json').read_text())
PARTS = {i['part']: i for i in LAYOUT['islands']}
SKIN, HAIR = '#c08a5c', '#4a3220'
HIDE, DENIM = '#5a3420', '#34425a'
S = 4


def grid(im):
    return np.meshgrid(np.linspace(0, 1, im.width), np.linspace(0, 1, im.height))


def shade(im, gain):
    return Image.fromarray(np.clip(np.asarray(im) * gain[..., None], 0, 255).astype('uint8'))


def coat(w, h, fn, color, **kw):
    im = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, im, big=S, **kw)


def coords(points):
    return [(round(x*S), round(y*S)) for x, y in points]


def line(im, pts, color, width=.8):
    ImageDraw.Draw(im).line(coords(pts), fill=color, width=max(1, round(width*S)), joint='curve')


def overlay(im, material, pts):
    mask = Image.new('L', im.size)
    ImageDraw.Draw(mask).polygon(coords(pts), fill=255)
    im.paste(material, (0, 0), mask)


def seam(im, pts, light='#95664a', dark='#342219'):
    line(im, [(x,y+.9) for x,y in pts], dark, 1.2)
    line(im, pts, light, .65)


def snap(im, x, y):
    box = coords([(x-1.45,y-1.45),(x+1.45,y+1.45)])
    d = ImageDraw.Draw(im)
    d.ellipse(box, fill='#39291e', outline='#805d46')
    d.ellipse(coords([(x-.85,y-.85),(x+.7,y+.65)]), fill='#aa9174')


def jacket(w,h,hem):
    panels = []
    for side,pw in enumerate([w//2,w-w//2]):
        im = coat(pw,h,leather,HIDE,seed=21+side,round_=.30)
        u,v = grid(im)
        spine = np.exp(-((u-.50)/.095)**2) if side else 0
        shoulders = np.exp(-((abs(u-.5)-.22)/.16)**2-((v-.20)/.37)**2)
        im = shade(im, 1.14-.26*v+.25*shoulders-.34*spine)
        c = pw/2
        if hem:
            im = shade(im, 1-.30*np.clip((v-.71)*10,0,1))
            seam(im, [(0,h-3),(pw,h-3)], '#714a33')
        else:
            yoke = [(0,8),(pw*.22,11),(c,16 if side else 10),(pw*.78,11),(pw,8)]
            seam(im, yoke)
        if not side:
            if not hem:
                shirt = coat(pw,h,folds,'#8a7a62',seed=6,n=4,strength=1.3)
                seam(shirt,[(c-.5,0),(c+.2,20)],'#ad997b','#635741')
                for sy in [5,12]:
                    line(shirt,[(c-.4,sy),(c+.5,sy)],'#554b39',1)
                overlay(im,shirt,[(c-8,0),(c+7,0),(c,20)])
                seam(im,[(c-8,0),(c,20)],'#9b7556')
                seam(im,[(c+7,0),(c,20)],'#81593d')
                for px in [c-10,c+10]:
                    pocket = [(px-5,16),(px+5,16),(px+4.6,25),(px,27),(px-4.5,25)]
                    overlay(im,shade(im,1.12+.0*u),pocket)
                    seam(im,pocket[1:]+[pocket[0]],'#76513c')
                    flap = [(px-5.5,16),(px+5.5,16),(px+5,19),(px,21),(px-5,19)]
                    overlay(im,shade(im,1.27+.0*u),flap)
                    seam(im,flap[1:],'#a07553')
                    snap(im,px,18.7)
            start = 0 if hem else 19
            line(im,[(c,start),(c,h)],'#2a1c17',2.4)
            line(im,[(c+1.4,start),(c+1.4,h)],'#8c6246',.75)
            for y in ([8] if hem else [23,33,43,53]):
                snap(im,c,y)
        panels.append(im)
    result=Image.new('RGB',(w*S,h*S))
    result.paste(panels[0])
    result.paste(panels[1],(panels[0].width,0))
    return result


def hat(w,h):
    im=coat(w,h,folds,'#6a5238',seed=38,n=4,strength=.28,round_=.22,drop=.09)
    u,v=grid(im)
    im=shade(im,1.13+.13*np.cos(4*np.pi*(u-.47))-.17*v-.27*(v>.94))
    band=coat(w,9,leather,'#38291e',seed=9)
    im.paste(band,(0,38*S))
    seam(im,[(0,38.2),(w,38.2)],'#7e6248')
    buckle=coat(5,7,metal,'#aaa494',seed=4)
    im.paste(buckle,(33*S,39*S))
    ImageDraw.Draw(im).rectangle(coords([(33,39),(38,46)]),outline='#392e24',width=S//2)
    line(im,[(34.5,41.2),(34.5,44),(36.5,44),(36.5,41.2),(34.5,41.2)],'#493b29',1.3)
    return im


def jeans(w,h,part):
    thigh=part=='thigh_L'
    im=coat(w,h,folds,DENIM,seed=14 if thigh else 62,direction=59,spread=25,n=6,strength=1.18)
    u,v=grid(im)
    knee=np.exp(-((u-.49)/.225)**2-((v-(.91 if thigh else .015))/.23)**2)
    im=shade(im,1.10+.39*knee-.18*(1-v)**6*thigh)
    joint=np.exp(-((v-(1 if thigh else 0))/.15)**2)
    knee_color=np.array([56,68,87])*(.70+.48*np.sin(np.pi*u))[...,None]
    im=Image.fromarray((np.asarray(im)*(1-joint[...,None])+knee_color*joint[...,None]).astype('uint8'))
    seam(im,[(w*.75,0),(w*.744,h*.48),(w*.75,h)],'#646773','#202637')
    if not thigh:
        im=shade(im,1-.32*(v>.934))
        seam(im,[(0,46.4),(w,46.4)],'#5a5861','#252737')
    return im


def hips(w,h):
    im=coat(w,h,folds,DENIM,seed=42,direction=36,n=4)
    belt=coat(w,8,leather,'#503925',seed=55)
    im.paste(belt,(0,20*S))
    seam(im,[(0,20.5),(w,20.5)],'#977455')
    line(im,[(0,27.5),(w,27.5)],'#2b211c')
    for x in [8,18,32,42]:
        line(im,[(x,19.5),(x+.4,28.5)],'#373d4b',2)
    plate=coat(10,7,metal,'#aaa999',seed=12)
    mask=Image.new('L',plate.size)
    ImageDraw.Draw(mask).ellipse((1,1,plate.width-2,plate.height-2),fill=255)
    im.paste(plate,(20*S,20*S),mask)
    ImageDraw.Draw(im).ellipse(coords([(20,20),(29.7,26.8)]),outline='#332b25',width=S)
    line(im,[(22,23),(23.5,21.8),(26,21.6)],'#d7ccaf',.9)
    return im


def sleeve(w,h,upper):
    im=coat(w,h,leather,HIDE,seed=17 if upper else 37)
    crease=coat(w,h,folds,HIDE,seed=8 if upper else 5,n=3,direction=23,spread=19,strength=1.7,round_=0,drop=0)
    u,v=grid(im)
    elbow=np.exp(-((v-(.84 if upper else .1))/.36)**2)
    relief=np.asarray(crease)[:,:,0]/90-1
    im=shade(im,1.10+.15*np.sin(np.pi*u)-.19*v+elbow*relief)
    seam(im,[(w*.78,0),(w*.74,h*.6),(w*.72,h)],'#77503a')
    if not upper:
        line(im,[(0,25),(w,25)],'#39271c',1)
    return im


def hand(w,h):
    im=Image.new('RGB',(w*S,h*S),SKIN)
    u,v=grid(im)
    gain=(.73+.27*np.sin(np.pi*u))*(1-.22*v-.24*np.exp(-(v/.18)**2))
    gain-=.12*np.exp(-((v-.55-.08*(u-.5))/.065)**2)
    im=Image.fromarray((np.array(ImageColor.getrgb(SKIN))*gain[...,None]**[1,1.25,1.45]).astype('uint8'))
    for x in [3.6,6.4,9.3]:
        line(im,[(x,13),(x+.6,16),(x+.4,21.5)],'#755039',.75)
        line(im,[(x+.8,12),(x+1.7,11.7)],'#c59168',1.2)
        line(im,[(x+.8,19.8),(x+1.8,19.5)],'#b88968',1)
    return im


def boot(w,h):
    im=coat(w,h,leather,'#3e2616',seed=25,round_=.2)
    u,v=grid(im)
    im=shade(im,1.14+.34*np.exp(-((u-.25)/.23)**2-((v-.5)/.24)**2)-.35*(u>.78)*v)
    seam(im,[(2,6.8),(7,5.4),(12,6.2),(17,2.5),(15,6),(18,4.9)],'#a07a53')
    seam(im,[(0,8.7),(8,9),(18,8.6),(w,8.6)],'#7a5841','#271d18')
    line(im,[(0,10.2),(w,10.2)],'#231c1a',1.7)
    return im


def moustache(w,h):
    im=Image.new('RGB',(w*S,h*S),HAIR)
    u,v=grid(im)
    side=abs(2*u-1)
    depth=(v-.78*side**2)/(1-.50*side)
    strand=np.sin(38*side-6*v+2*np.sin(15*side))
    return shade(im,.58+.68*np.exp(-((depth-.20)/.24)**2)+.31*strand-.12*side)


def face_marks(img):
    marks=PARTS['head']['face_marks']
    mx,my=marks['mouth']
    nx,ny=marks['nose']
    x,y,w,h=PARTS['head']['rect']
    a=np.asarray(img.crop((x,y,x+w,y+h))).astype(float)
    yy,xx=np.mgrid[y:y+h,x:x+w]
    side=abs(xx-mx)
    # Stubble climbs the far jaw, leaving the lips and moustache clear.
    boundary=my+5-8*np.clip((side-8)/12,0,1)
    alpha=.23*np.clip((yy-boundary)/3,0,1)*(yy>ny+2)
    a=a*(1-alpha[...,None])+np.array(ImageColor.getrgb(HAIR))*alpha[...,None]
    wrinkles=Image.new('L',(w*S,h*S))
    for key,sgn in [('eye_on_image_left',-1),('eye_on_image_right',1)]:
        ex,ey,ew,eh=marks[key]
        end=ex+(ew if sgn==1 else -1)
        for dy,rise in [(1,-1.3),(3,1.8)]:
            line(wrinkles,[(end+sgn-x,ey+dy-y),(end+2.5*sgn-x,ey+dy+.4*rise-y),(end+4.5*sgn-x,ey+dy+rise-y)],190,.85)
    mask=np.asarray(wrinkles.filter(ImageFilter.GaussianBlur(1)).resize((w,h),Image.LANCZOS))/255
    img.paste(Image.fromarray((a*(1-.23*mask[...,None])).astype('uint8')),(x,y))


def main():
    base=Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    makers={'torso':lambda w,h:jacket(w,h,False),'jacket_hem':lambda w,h:jacket(w,h,True),
            'hat':hat,'hips':hips,'hand_L':hand,'moustache':moustache,'foot_L':boot,
            'uparm_L':lambda w,h:sleeve(w,h,True),'forearm_L':lambda w,h:sleeve(w,h,False)}
    for name,i in PARTS.items():
        x,y,w,h=i['rect']
        if name in makers:
            tile=makers[name](w,h)
        elif name in ('shin_L','thigh_L'):
            tile=jeans(w,h,name)
        elif name=='collar':
            tile=coat(w,h,leather,HIDE,seed=31)
            u,v=grid(tile)
            tile=shade(tile,.65+.55*np.sin(np.pi*v)**.7)
            seam(tile,[(0,h-2),(w,h-2)],'#9a7151')
        else:
            continue
        canvas.paste(tile,(x*S,y*S))
    img=canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for i in PARTS.values():
        if i['uv']=='tube' and not i['shares']:
            x,y,w,h=i['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    for part,px,py in [('hat',34,40),('hips',23,22)]:
        x,y,_,_=PARTS[part]['rect']
        img.putpixel((x+px,y+py),(196,188,164))
    img=paint_head(MODEL_DIR,img,skin=SKIN,hair=HAIR,iris='#5a4a2a',contrast=1.3,
                   brow_tilt=.5,brow_weight=1.4,smile=.2,lash=.7)
    face_marks(img)
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()



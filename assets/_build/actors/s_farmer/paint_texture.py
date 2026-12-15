"""Paint the farmer from the build's original atlas and UV layout."""
import json
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageColor, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN, DENIM, RED = '#b8804e', '#3a5070', '#a83a30'
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
rects = {e['part']: e['rect'] for e in layout['islands'] if not e['shares']}


def material(fn, w, h, color, **kw):
    im = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, im, big=S, **kw)


def grid(im):
    y, x = np.indices((im.height, im.width))
    return (x+.5)/S, (y+.5)/S


def rgb(array):
    return Image.fromarray(np.clip(array, 0, 255).astype('uint8'))


def line(im, points, color, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=color, width=max(1, round(width*S)), joint='curve')


def patch(im, cloth, points):
    mask = Image.new('L', im.size)
    ImageDraw.Draw(mask).polygon([(x*S, y*S) for x,y in points], fill=255)
    im.paste(cloth, mask=mask)


def flannel(w, h, seed, period=9, direction=67):
    im = material(folds,w,h,RED,seed=seed,n=3,direction=direction,strength=1.45)
    x,y = grid(im)
    # Warp the warp and weft separately. Flecks of dyed yarn interrupt the pale threads.
    warp = (x+.65*np.sin(y*.24)+.32*np.sin(x*.41+y*.16))/period
    weft = (y+.70*np.sin(x*.29)+.48*np.cos(y*.27-x*.11))/period
    def band(t):
        return np.clip((.20-np.abs((t+.5)%1-.5))*10,0,1)
    a,b = band(warp),band(weft)
    fade = .86+.14*np.sin(x*1.1+y*.85)
    thread = np.exp(-((warp%1-.30)/.065)**2) + np.exp(-((weft%1-.30)/.065)**2)
    yarn = np.clip((.36*(a+b)+.31*a*b+.30*thread)*fade,0,1)
    pin = np.exp(-((weft%1-.34)/.055)**2)
    tone = np.array(ImageColor.getrgb(RED)) + yarn[:,:,None]*np.array([38,122,112])
    shade = np.asarray(im)[:,:,0]/168
    return rgb(tone*(shade*(1-.19*pin))[:,:,None])


def torso(back):
    w,h = 44,53
    im = flannel(w,h,11+back)
    x,y=grid(im)
    if back:
        im=rgb(np.asarray(im)*(1-.21*np.exp(-((x-22)/4.4)**2-((y-23)/20)**2))[:,:,None])
    cloth=material(folds,w,h,DENIM,n=5,seed=38+back,direction=70)
    if back:
        straps=[[(12,-2),(17,-2),(35,46),(29,46)],[(28,-2),(33,-2),(15,46),(9,46)]]
        bib=[(0,47),(11,41),(22,32),(33,41),(44,47),(44,53),(0,53)]
    else:
        straps=[[(12,-2),(17,-2),(15,20),(10,20)],[(27,-2),(32,-2),(34,20),(29,20)]]
        bib=[(0,47),(7,39),(10,18),(34,18),(37,39),(44,47),(44,53),(0,53)]
    for p in straps+[bib]:
        patch(im,cloth,p)
        line(im,p[:2] if p is not bib else p[:-2],'#728092',.75)
        if p is not bib:
            line(im,[p[1],p[2]],'#80909b',.65)
            line(im,[p[0],p[3]],'#233244',1)
    if not back:
        pocket=[(15,25),(29,25),(29,37),(25,39),(17,38),(15,36)]
        patch(im,material(folds,w,h,'#485f77',n=4,seed=53),pocket)
        line(im,pocket+[pocket[0]],'#253448',1.15)
        line(im,[(16,26),(28,26)],'#ae9b74',1)
        line(im,[(16,28),(16.5,35.5),(18,37),(25,38),(28,36),(28,28)],'#999786',.7)
        for cx in (12.5,31.5):
            button=material(metal,4,4,'#c8a05f',seed=6)
            disk=Image.new('L',button.size)
            ImageDraw.Draw(disk).ellipse((0,0,15,15),fill=255,outline=95,width=3)
            im.paste(button,(round((cx-2)*S),17*S),disk)
    return im


def hat(w,h):
    im=material(weave,w,h,'#c8a860',cell=3,seed=7,round_=.27)
    x,y=grid(im)
    rings=np.cos((y+.22*np.sin(x*.43))*2*np.pi/2.8)
    im=rgb(np.asarray(im)*(.99+.13*rings-.15*np.clip((y-60)/5,0,1))[:,:,None])
    band=material(folds,w,18,'#a25547',direction=8,seed=32,n=3)
    im.paste(band,(0,41*S))
    brim = im.crop((0,60*S,w*S,h*S))
    im.paste(Image.blend(brim,brim.filter(ImageFilter.GaussianBlur(.9*S)),.60),(0,60*S))
    rng=random.Random(44)
    for i in range(w*2):
        px=rng.uniform(0,w)
        line(im,[(px,65.8),(px+rng.uniform(-1.2,.7),rng.uniform(64.4,65.6))],
             rng.choice(['#776138','#c8aa71','#a48b54']),.55)
    return im


def trousers(name,w,h):
    seed={'hips':22,'thigh_L':65,'shin_L':47}[name]
    im=material(folds,w,h,DENIM,seed=seed,n=6,direction=65,spread=36,strength=1.10 if name=='hips' else 1.50)
    x,y=grid(im)
    if name!='hips':
        knee=h-1 if name=='thigh_L' else 0
        wear=np.exp(-((x-w*.50)/9)**2-((y-knee)/8)**2)
        joint=np.exp(-((y-knee)/6)**2)[:,:,None] * .93
        common=np.array([53,70,93])*(1-.34*((x-w/2)/(w/2))**2)[:,:,None]
        im=rgb(np.asarray(im)*(1-joint)+common*joint)
        im=rgb(np.asarray(im)+wear[:,:,None]*(.85+.15*np.sin(x*2+y*.7))[:,:,None]*[29,30,25])
    for sx in (w*.25,w*.75):
        line(im,[(sx,0),(sx+.35,h*.5),(sx,h)],'#263445',1.1)
        for yy in np.arange(0,h,2.7):
            line(im,[(sx+1,yy),(sx+1,yy+1.3)],'#848783',.65)
    if name=='thigh_L':
        loop=[(35,11),(37,10),(42,16),(44,15),(43,19),(40,19)]
        patch(im,material(folds,w,h,'#586981',seed=44),loop)
        line(im,loop[2:]+[loop[0]],'#242f40',1)
        line(im,loop[:3],'#909083',.8)
    elif name=='hips':
        for side in (-1,1):
            line(im,[(25+side*7,2),(25+side*10,9),(25+side*13,12)],'#898777',.9)
    else:
        line(im,[(0,h-2),(w,h-2)],'#303d4b',1)
    return im


def skin_part(w,h,hand):
    im=Image.new('RGB',(w*S,h*S))
    x,y=grid(im)
    light=(1-.38*((x-w/2)/(w/2))**2)*(1-.14*y/h)
    if hand:
        light+=.085*np.cos((x-3)*1.9)*np.exp(-((y-12)/3)**2)
        light-=.18*np.exp(-((y-21)/2.2)**2)*(.7+.3*np.sin(x*2))
    else:
        light-=.17*np.exp(-((y-5)/2)**2)
    im=rgb(np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.32,1.7])
    if hand:
        for i in range(3):
            xx=4.2+2.8*i
            line(im,[(xx+.7,12.4+i%2),(xx,17),(xx-.55,22.3)],'#815234',.85)
        for i in range(4):
            xx=3+2.45*i
            line(im,[(xx,19.6),(xx+.7,19.5)],'#c59266',.8)
    else:
        im.paste(flannel(w,5,17,7,5),(0,0))
    return im


def boot(w,h):
    im=material(leather,w,h,'#65432e',seed=28)
    x,y=grid(im)
    mud=np.exp(-(x/11)**2)*np.clip((y-3+.9*np.sin(x*2))/4,0,1)
    im=rgb(np.asarray(im)*(1-.68*mud[:,:,None])+np.array([110,87,55])*.68*mud[:,:,None])
    line(im,[(0,8),(w,8)],'#9a7852',.9)
    line(im,[(0,9.4),(w,9.4)],'#302720',1.7)
    return im


def main():
    base=Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    atlas=base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name,(x,y,w,h) in rects.items():
        if name=='torso':
            im=Image.new('RGB',(w*S,h*S))
            for back in (False,True):
                im.paste(torso(back),(int(back)*w*S//2,0))
        elif name=='hat':
            im=hat(w,h)
        elif name in ('hips','shin_L','thigh_L'):
            im=trousers(name,w,h)
        elif name in ('uparm_L','collar'):
            im=flannel(w,h,19 if name=='collar' else 28,7 if name=='collar' else 9)
        elif name in ('hand_L','forearm_L'):
            im=skin_part(w,h,name=='hand_L')
        elif name=='foot_L':
            im=boot(w,h)
        else:
            continue
        if name not in ('hand_L','foot_L','torso'):
            # The cylinder wraps at the back. Feather its two edges into one sample.
            a=np.asarray(im).astype(float)
            common=(a[:,0]+a[:,-1])/2
            for i in range(S*2):
                blend=1-i/(S*2)
                for j in (i,-1-i):
                    a[:,j]=a[:,j]*(1-blend)+common*blend
            im=rgb(a)
        atlas.paste(im,(x*S,y*S))
    img=atlas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    x,y,_,_=rects['torso']
    for xx in (12,31):
        img.putpixel((x+xx,y+18),(230,196,124))
    img=paint_head(MODEL_DIR,img,skin=SKIN,hair='#b08a4a',iris='#4a5a3a',
                   contrast=1.1,brow_tilt=-.1,smile=1,grin=.5,blush=.4,lash=.8)
    img.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()



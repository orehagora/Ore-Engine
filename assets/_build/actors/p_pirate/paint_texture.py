"""Paint the pirate from the base atlas and its exported UV layout."""
from pathlib import Path
import json
import random
import sys

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
SKIN = '#b87e5a'
BEARD = np.array(ImageColor.getrgb('#3a2818'))
LANCZOS = Image.LANCZOS


def line(tile, points, color, width=1):
    ImageDraw.Draw(tile).line([(round(x*S), round(y*S)) for x, y in points],
                              fill=color, width=max(1, round(width*S)), joint='curve')


def strand_field(w, h):
    yy, xx = np.mgrid[:h*S, :w*S] / S
    side = (xx - w/2) / (w/2)
    # Sideburns fall inward. The whiskers above the lip sweep outward.
    whiskers = np.exp(-((yy-6)/2.3)**2)
    direction = -.38*side + 1.2*np.tanh(side*5)*whiskers
    phase = xx - direction*yy + .38*np.sin(yy*.55 + xx*.31)
    value = (.85 + .23*np.exp(-((yy-14)/3.4)**2) - .25*side**2
             - .24*np.exp(-((yy-10)/2.2)**2) - .16*np.clip((yy-16)/5,0,1)
             + .13*np.cos(phase*2.5) + .10*np.cos(phase*4.8))
    tile = Image.fromarray((value[:,:,None]*BEARD).astype('uint8'))
    rng = random.Random(91)
    for _ in range(140):
        x, y = rng.uniform(0,w), rng.uniform(-2,h)
        dx = float(direction[min(h*S-1,max(0,int(y*S))),min(w*S-1,int(x*S))])
        length = rng.uniform(1.1,3.4)
        tone = rng.uniform(1.24,1.78) if rng.random()<.6 else rng.uniform(.45,.72)
        line(tile, [(x,y),(x+length*dx,y+length)], tuple((BEARD*tone).astype(int)), .55)
    return tile


def material(name):
    _, _, w, h = parts[name]['rect']
    tile = Image.new('RGB',(w*S,h*S))
    color = parts[name]['color']
    if name == 'beard':
        return strand_field(w,h)
    if name == 'hand_L':
        yy, xx = np.mgrid[:h*S,:w*S]/S
        light = .71+.32*np.exp(-((xx-8)/7)**2)-.16*(yy/h)**2
        light += .09*np.exp(-((yy-14-.1*xx)/1.4)**2)
        rgb = ImageColor.getrgb(SKIN)*light[:,:,None]**np.array([1,1.25,1.45])
        tile = Image.fromarray(rgb.astype('uint8'))
        for x in (4.4,7.7,11.1):
            line(tile,[(x,16),(x+.25,20),(x+.8,26)],'#785039',.72)
        line(tile,[(4.8,6),(3.8,10),(2.2,13)],'#85573f',.8)
        return tile
    if name == 'torso':
        for i in range(2):
            on_canvas(folds,i*48,0,48,h,color,tile,seed=21+i,n=5,
                      strength=1.45,direction=72+32*i,round_=.51,drop=.27)
        for cx,depth in [(24,8),(72,3.3)]:
            curve=[(cx+t,depth*(1-(t/11)**2)) for t in np.linspace(-11,11,44)]
            line(tile,curve,'#48392d',2.1)
            line(tile,[(x,y+1.2) for x,y in curve],'#806d55',.65)
        back = np.asarray(tile).copy()
        yy, xx = np.mgrid[:h*S,:w*S] / S
        hollow = .19 * np.exp(-((xx-72-.9*np.sin(yy/14))/4.4)**2) * np.sin(np.pi*yy/h)
        tile = Image.fromarray((back*(1-hollow[:,:,None])).astype('uint8'))
        line(tile,[(24,8),(24,14)],'#4a3d31',1)
        for x in (11,37,60,84):
            line(tile,[(x,1),(x-2,4),(x-4,7)],'#645340',.65)
        line(tile,[(0,62),(95,62)],'#514434',.9)
    elif name == 'foot_L':
        on_canvas(leather,0,0,w,h,color,tile,seed=6,worn=.72)
        line(tile,[(0,10.2),(14,10.3),(28,9.9),(43,9.8)],'#211b17',2.4)
        line(tile,[(0,9),(14,9.4),(28,9),(43,8.8)],'#786049',.7)
        line(tile,[(15,3),(17,5),(18,8.7)],'#30251e',.85)
    else:
        seeds={'thigh_L':15,'shin_L':6,'hips':12,'uparm_L':14,'forearm_L':9}
        on_canvas(folds,0,0,w,h,color,tile,seed=seeds[name],
                  n=3 if 'arm' in name else 5,direction=68,spread=36,strength=1.38)
        if name=='forearm_L':
            line(tile,[(0,28.5),(w,28.5)],'#483c31',1.3)
            line(tile,[(0,29.4),(w,29.4)],'#816e58',.65)
        if name=='shin_L':
            on_canvas(leather,0,23,w,h-23,'#443226',tile,seed=17,worn=.58)
            line(tile,[(0,24.2),(w,24.2)],'#715741',1.2)
            line(tile,[(0,27),(w,27)],'#2c211a',1)
    return tile


def strap_height(u):
    return np.minimum(37, 19 + .47*u)


def hair_strap(img):
    # Project the shell's vertices into the face's orthographic UV space.
    # The same physical band then crosses the two independently unwrapped parts.
    mesh=json.loads((ROOT/'mesh.json').read_text())
    head=np.array([t for t,p in zip(mesh['tris'],mesh['parts']) if p=='head']).reshape(-1,5)
    head=head[head[:,4]>4]  # back faces use a collapsed strip at the crown
    projection=np.linalg.lstsq(np.c_[head[:,:3],np.ones(len(head))],head[:,3:],rcond=None)[0]
    x,y,w,h=parts['hair']['rect']
    mask=Image.new('L',(w*S,h*S))
    draw=ImageDraw.Draw(mask)
    for tri,part in zip(mesh['tris'],mesh['parts']):
        if part!='hair':
            continue
        tri=np.array(tri)
        u,v=(np.c_[tri[:,:3],np.ones(3)]@projection).T
        offsets=v-strap_height(u)
        polygon=list(zip(tri[:,3:],offsets))
        for limit,sign in [(-1.05,1),(1.05,-1)]:
            clipped=[]
            for (a,da),(b,db) in zip(polygon,polygon[1:]+polygon[:1]):
                if (da-limit)*sign>=0:
                    clipped.append((a,da))
                if (da-limit)*(db-limit)<0:
                    clipped.append((a+(b-a)*(limit-da)/(db-da),limit))
            polygon=clipped
        if len(polygon)>=3:
            draw.polygon([tuple((pt-[x,y])*S) for pt,_ in polygon],fill=255)
    img.paste((24,21,19),(x,y,x+w,y+h),mask.resize((w,h),LANCZOS))


def face_marks(img):
    x,y,w,h=parts['head']['rect']
    overlay=Image.new('RGBA',(w*S,h*S))
    # Slightly broken sun pigmentation on the forehead and cheek planes.
    rng = random.Random(46)
    for _ in range(120):
        u, v = rng.uniform(7,45), rng.uniform(15,54)
        if 30<v<41 or (21<u<31 and v>35):
            continue
        size=rng.uniform(.25,.85)*S
        ImageDraw.Draw(overlay).ellipse((u*S,v*S,u*S+size*1.4,v*S+size),fill=(89,48,26,55))
    for path in [[(8,29),(13,27.8),(18,27.6),(21,28)],
                 [(6,41.6),(9,40.6),(11,40.3)],
                 [(8.5,48),(10.3,45.5),(13.2,43.8),(15.2,42.5)],
                 [(20.4,50.8),(18,53.5),(16.5,57.5)]]:
        line(overlay,path,(64,35,23,115),1.05)
    # Bridge the mesh cutout below the nose, leaving the lip pixels visible.
    mx, my = parts['head']['face_marks']['mouth']
    for side in (-1, 1):
        wing = [(0,-4.9),(2.2,-6.4),(4.2,-6.1),(8,-4.6),
                (10.5,-1.3),(11,1.1),(7.6,-1.7),(4.2,-2.7),(0,-2.9)]
        ImageDraw.Draw(overlay).polygon([((mx+side*a)*S,(my+b)*S) for a,b in wing],
                                         fill=tuple(BEARD)+(255,))
        for k in range(21):
            u=rng.uniform(.2,8.2)
            v=-5.3+.045*u*u+rng.uniform(-.45,.65)
            tone=rng.uniform(.66,1.52)
            line(overlay,[(mx+side*u,my+v),(mx+side*(u+1.6),my+v+1.1)],
                 tuple((BEARD*tone).astype(int))+(255,),.55)
    line(overlay,[(i,strap_height(i)) for i in range(w+1)],'#211d1a',2.1)
    ex,ey,ew,eh=parts['head']['face_marks']['eye_on_image_right']
    # A cupped hide shield with a rolled upper edge and a worn ridge.
    shape=[(-1,-2.3),(2,-2.8),(9.5,-1.9),(11,-.7),(10,3.9),
           (8.1,6.2),(5.4,6.8),(2,5.6),(.1,3.4)]
    mask=Image.new('L',overlay.size)
    ImageDraw.Draw(mask).polygon([((ex+a)*S,(ey+b)*S) for a,b in shape],fill=255)
    hide=leather(15,12,'#282320',worn=.78,seed=5).resize((15*S,12*S),Image.BICUBIC)
    patch=Image.new('RGBA',overlay.size)
    patch.paste(hide,((ex-2)*S,(ey-4)*S))
    overlay.paste(patch,(0,0),mask)
    line(overlay,[(ex-.5,ey-2),(ex+3,ey-2.3),(ex+8.6,ey-1.6)],'#51443b',.8)
    img.paste(overlay.resize((w,h),LANCZOS),(x,y),overlay.getchannel('A').resize((w,h),LANCZOS))
    hair_strap(img)


def main():
    base=Image.open(ROOT/'texture_base.png').convert('RGB')
    big=base.resize((base.width*S,base.height*S),Image.NEAREST)
    tiles={}
    for name in ('torso','hips','thigh_L','shin_L','foot_L','uparm_L','forearm_L','hand_L','beard'):
        x,y,w,h=parts[name]['rect']
        tile=material(name)
        big.paste(tile,(x*S,y*S))
        tiles[name]=tile
    img=big.resize(base.size,LANCZOS)
    # Isolate the filter footprint where islands touch, and close the tube seams.
    for name,tile in tiles.items():
        x,y,w,h=parts[name]['rect']
        small=tile.resize((w,h),LANCZOS)
        if parts[name]['uv']=='tube':
            small.paste(small.crop((0,0,1,h)),(w-1,0))
        img.paste(small,(x,y))
    img=img.quantize(colors=256,dither=Image.NONE).convert('RGB')
    # Recolourable whiskers use only the beard ramp, including the antialiased tips.
    x,y,w,h=parts['beard']['rect']
    beard=np.asarray(tiles['beard'].resize((w,h),LANCZOS))[:,:,0]
    ramp=np.round(beard[:,:,None]* (BEARD / BEARD[0])).astype('uint8')
    img.paste(Image.fromarray(ramp),(x,y))
    img=paint_head(ROOT,img,skin=SKIN,hair='#2e2218',iris='#504634',
                   contrast=1.36,eye_open=.7,brow_weight=1.4,socket_depth=1.32,
                   brow_tilt=.65,smile=-.22,sclera='#a39882',eye_glint='#b6a68e',lash=.72,blush=.08,hairline=.15,fringe=2)
    face_marks(img)
    sync_mouth_frames(ROOT,img).save(ROOT/'texture.png')


if __name__=='__main__':
    main()

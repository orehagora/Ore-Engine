"""Repaint the s_strong atlas from its UV layout at four times native size."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {part['part']: part for part in layout['islands']}
SKIN = '#b07850'
OLIVE = '#5a5a3e'
S = 4


def grid(w, h, scale=S):
    y, x = np.mgrid[:h*scale, :w*scale]
    return (x + .5)/scale, (y + .5)/scale


def bell(t):
    return np.exp(-t*t)


def rgb(array):
    return Image.fromarray(np.uint8(np.clip(array, 0, 255)))


def skin(light):
    return ImageColor.getrgb(SKIN) * np.clip(light, .35, 1.15)[..., None] ** [1, 1.32, 1.7]


def coat(fn, w, h, colour, **options):
    panel = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, panel, big=S, **options)


def stroke(panel, points, colour, width=1):
    points = [(round(x*S), round(y*S)) for x, y in points]
    ImageDraw.Draw(panel).line(points, fill=colour, width=max(1, round(width*S)), joint='curve')


def tank(w, h, back):
    panel = coat(folds, w, h, '#d0ccc4', n=5, seed=19 if back else 7,
                 strength=1.8, direction=65, spread=34, round_=.32, drop=.17)
    x, y = grid(w, h)
    a = abs(x-w/2)
    level = np.asarray(panel)[:,:,0]/208
    if back:
        level += .11*bell((a-10)/6)*bell((y-23)/10)
        level -= .25*bell(a/2.6)*bell((y-29)/21)
        level -= .14*bell((y-37+.9*a)/3)*bell((a-10)/8)
    else:
        level += .14*bell((a-10)/8)*bell((y-20)/6)
        level -= .24*bell((y-29+.025*(a-9)**2)/2.2)*bell((a-10)/10)
        level -= .10*bell(a/1.9)*bell((y-31)/15)
        for row in (34, 41, 48):
            level += .14*bell((a-5)/4)*bell((y-row+.12*a)/2.7)
            level -= .07*bell((a-5)/5)*bell((y-row-3+.12*a)/1.5)
        # Moisture spreads from the sternum into the knit.
        level -= .24*bell((x-24+.7*np.sin(y/3))/(4+5*bell((y-22)/6)))*bell((y-23)/12)
    level += .029*np.cos((x+.045*(y-28)*np.sin(x/8))*np.pi*.94)
    level = np.clip(level, .58, 1.10)
    cloth = (np.array([208,204,196])*level[...,None] +
             np.maximum(0,1-level)[...,None]*[-8,6,30])
    scoop = (22 if back else 19) - .113*a*a
    armhole = 23-np.maximum(0,25-a)**1.6*.53
    depth = y-np.maximum(scoop,armhole)
    binding = bell((depth-1)/.65)*.10 - bell(depth/ .5)*.18
    # 26 Nov 2026: the whole torso is the tank top. Skin painted above the scoop took the top's colour (a dark
    # triangle under a black top); the bare shoulders and arms are their own parts, tinted as skin (sidecar "skin").
    return rgb(cloth)


def anatomy(name,w,h):
    x,y = grid(w,h)
    u,v = x/w,y/h
    light = .63+.27*np.sin(np.pi*u)**2-.07*v
    if name == 'traps':
        light += .18*bell((abs(u-.5)-.25)/.18)*bell((v-.45)/.46)
        light -= .12*bell((abs(u-.5)-.20*v)/.065)
    elif name == 'uparm_L':
        light += .26*bell((u-.67)/.22)*bell((v-.17)/.23)
        light -= .20*bell((v-.34-.18*np.sin(2*np.pi*u))/.09)*bell((u-.66)/.25)
        light += .24*bell((u-.52+.10*v)/.14)*bell((v-.61)/.30)
        light += .21*bell((u-.83+.05*v)/.115)*bell((v-.53)/.36)
        light += .17*bell((np.minimum(u,1-u)-.06*v)/.095)*bell((v-.54)/.32)
        light -= .13*bell((u-.66+.09*v)/.055)*bell((v-.65)/.25)
    elif name == 'forearm_L':
        light += .20*bell((u-.62+.16*v)/.105)*bell((v-.34)/.41)
        light += .12*bell((u-.37+.09*v)/.072)*bell((v-.50)/.46)
        light -= .09*bell((u-.54+.16*v)/.045)*bell((v-.57)/.37)
    else:
        light += .10*bell((v-.36)/.28)
        for knuckle in (3.2,6.8,10.1,13.3):
            cx = knuckle+(v-.55)*1.6
            light += .19*bell((x-cx)/1.35)*bell((v-.55)/.075)
            light -= .27*bell((x-cx-1.5)/.48)*np.clip((v-.55)*7,0,1)
            light += .12*bell((x-cx)/.88)*bell((v-.87)/.065)
    panel = rgb(skin(light))
    if name == 'forearm_L':
        stroke(panel, [(27,8),(26,11),(24.7,12),(24,14.5)], '#89583f', .8)
        stroke(panel, [(25.5,11),(24,10)], '#986248', .65)
        on_canvas(folds,0,h-4,w,4,'#332e2b',panel,n=2,seed=34,direction=7)
        stroke(panel,[(0,h-2),(w*.47,h-2.8),(w,h-2)],'#544b40',.65)
    return panel


def trousers(name,w,h):
    seed,angle = {'hips':(11,64),'thigh_L':(9,68),'shin_L':(22,52)}[name]
    panel = coat(folds,w,h,OLIVE,n=6,seed=seed,direction=angle,spread=36,strength=1.65)
    if name == 'hips':
        on_canvas(leather,0,9,w,8,'#282522',panel)
        on_canvas(metal,27,9,9,8,'#9b9787',panel)
        stroke(panel,[(29,15),(33,15),(33,11),(29,11),(29,15)],'#312e26',1.3)
        for sx in (12,21,42,51):
            stroke(panel,[(sx,8),(sx+.3,17)],'#68654c',2)
        stroke(panel,[(30,15),(30,26),(28,30)],'#3a3a2a')
    elif name == 'thigh_L':
        sx = 35
        on_canvas(folds,sx,15,16,19,OLIVE,panel,n=2,seed=27,round_=.18)
        stroke(panel,[(sx,15),(sx+.5,33),(sx+14,34),(sx+16,16)],'#363629',1.4)
        stroke(panel,[(sx+2,21),(sx+2,31),(sx+12,32)],'#77765a',.85)
        on_canvas(folds,sx-1,14,18,6,'#65654b',panel,n=2,seed=8)
        stroke(panel,[(sx-1,19),(sx+8,21),(sx+16,19)],'#343429',1.5)
        stroke(panel,[(sx+7,18),(sx+9,18)],'#a19b7b',1)
    else:
        on_canvas(folds,0,38,w,11,OLIVE,panel,n=4,direction=8,spread=18,seed=14,strength=1.8)
        on_canvas(leather,0,49,w,4,'#342e28',panel)
    return panel


def boot(w,h):
    panel = coat(leather,w,h,'#352e29',worn=.7)
    stroke(panel,[(0,8),(8,7),(13,8.8)],'#5a4f43',.85)
    stroke(panel,[(27,2),(29,7),(39,8)],'#584d40',.8)
    for x in (12,16,20,24):
        y = 6-.17*x
        stroke(panel,[(x,y),(x+2,y+2)],'#191715',2.3)
        stroke(panel,[(x,y),(x+2,y+2)],'#968976',.95)
    stroke(panel,[(0,11),(14,11.6),(29,10.8),(41,10.8)],'#1b1918',3.3)
    stroke(panel,[(0,9.6),(15,10.1),(29,9.5),(41,9.5)],'#685b4b',.8)
    return panel


def facial_hair_and_scalp(img):
    part = parts['head']
    ox,oy,w,h = part['rect']
    face = np.asarray(img.crop((ox,oy,ox+w,oy+h))).astype(float)
    x,y = grid(w,h,1)
    marks = part['face_marks']
    mx,my = marks['mouth']
    ny = marks['nose'][1]
    dx = abs(x-mx)
    # Remove the kit's compulsory sideburns as well as its very first hair row.
    scalp_mask = np.maximum(np.clip((22-y)/7,0,1),
                            np.clip((dx-17)/2,0,1)*np.clip((46-y)/3,0,1))
    light = 1-.53*(dx/(w/2))**2+.11*bell((x-20)/11)*bell((y-10)/9)
    light -= .06*bell((y-3)/5)
    light += .075*bell((x-19)/7)*bell((y-10)/6)
    face += scalp_mask[...,None]*(skin(light)-face)
    cheek = np.interp(dx,[0,7,12,18,23],[my+4,my+1,ny+4,ny-1,ny-7])
    beard = np.clip((y-cheek)/2+.5,0,1)
    moustache_top = ny+2.6+.06*dx**1.7+.9*bell(dx/1.8)
    moustache = np.clip(y-moustache_top+.6,0,1)*np.clip((12-dx)/1.5,0,1)
    beard = np.maximum(beard,moustache)
    # Leave the lips and the teeth painted by paint_head intact.
    aperture = ((x-mx-.5)/7.8)**2+((y-my-.6)/2.65)**2
    beard *= np.clip((aperture-.8)*2.5,0,1)
    phase = x+(x-mx)*.014*(y-my)+.27*np.sin(.43*x+.38*y)
    strand = np.sin(3.3*phase+.7*np.sin(x*.74)) * (.5+.5*np.sin(.63*y+.79*x))
    sheen = bell((y-cheek-3)/5)
    value = .83+.29*sheen+.13*strand+.19*bell(dx/7)*bell((y-my-8)/4)
    hairs = np.array([53,37,28])*value[...,None]
    img.paste(rgb(face+(hairs-face)*beard[...,None]),(ox,oy))


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    tubes = []
    for name,part in parts.items():
        x,y,w,h = part['rect']
        if part['shares'] or name in ('head','neck','ears','mouth'):
            continue
        if name == 'torso':
            panel = Image.new('RGB',(w*S,h*S))
            for back in (False,True):
                panel.paste(tank(w//2,h,back),(int(back)*w*S//2,0))
        elif name in ('hips','shin_L','thigh_L'):
            panel = trousers(name,w,h)
        elif name == 'foot_L':
            panel = boot(w,h)
        else:
            panel = anatomy(name,w,h)
        canvas.paste(panel,(x*S,y*S))
        if part['uv']=='tube':
            tubes.append((x,y,w,h))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for x,y,w,h in tubes:
        img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#3a2a1e',hair='#2a1e18',
                     contrast=1.3,brow_weight=1.5,brow_tilt=.2,smile=1,grin=.5,
                     lash=.7,fringe=0,hairline=0)
    facial_hair_and_scalp(img)
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()



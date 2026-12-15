"""Repaint the bare-bone atlas from the UV layout at four times native size."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / 'islands.json').read_text())
S = 4
ramp = np.array([[32, 27, 25], [58, 52, 48], [106, 96, 80],
                 [164, 152, 128], [200, 192, 168], [219, 211, 187]])
levels = [0, .16, .42, .7, .9, 1.05]


def gauss(t):
    return np.exp(-np.minimum(t*t, 100))


def oval(x, y, cx, cy, rx, ry):
    return gauss((x-cx)/rx) * gauss((y-cy)/ry)


def skull(x, y, marks):
    nx, ny = marks['nose']
    a = abs(x-nx)
    tone = .86 - .32*(a/32)**1.8 - .19*(y/86)**2
    tone += .12*oval(x,y,25,25,20,16)
    # The occipital UVs are compressed into the very first few rows.
    tone -= .23*gauss((x-29-.75*np.sin(y*4))/.65)*gauss(y/3)
    for key, side in [('eye_on_image_left', -1), ('eye_on_image_right', 1)]:
        ex, ey, ew, eh = marks[key]
        cx, cy = ex+ew/2, ey+eh/2
        dx = (x-cx)/(ew*.76)
        dy = (y-cy+.95*dx*side)/(eh*1.62)
        radius = (abs(dx)**2.5+abs(dy)**2.5)**.4
        tone -= .3*oval(x,y,cx+side*10,cy-3,4.8,10)
        tone += .18*gauss((radius-1.10)/.28)*np.clip(-dy+.3,0,1)
        mask = np.clip((1.13-radius)/.36,0,1)
        tone = tone*(1-mask) + mask*(.023+.07*np.clip(dy+.3,0,1))
        tone -= .48*oval(x,y,cx+side*3,60,6,9)
        tone += .3*oval(x,y,cx+side*3,53+(x-cx)*side*(-.25),7.5,2.7)
    # Aperture widens towards its base, leaving a single triangular opening.
    width = np.clip((y-ny+6)*.50,0,4.2)
    hole = np.minimum(width-a, np.minimum(y-ny+6,ny+2.6-y))
    tone += .13*oval(x,y,nx-1,ny-9,2.5,7)
    tone = tone*(1-np.clip(hole+.45,0,1))+.07*np.clip(hole+.45,0,1)
    jaw = 78-.044*np.minimum(a,21)**2
    tone -= .26*gauss((y-jaw+2)/2.2)*gauss((a/22)**4)
    tone += .19*gauss((y-jaw-1)/2.8)*gauss((a/22)**4)
    tone -= .23*oval(x,y,nx,68,11,3.5)
    return tone


def torso(x,y,w):
    back = x>=w/2
    a = abs((x % (w/2))-w/4)
    t = np.minimum(a/26,1.25)
    tone = .11+.09*gauss(a/22)
    for i in range(7):
        # Sternal ends lift progressively to form the subcostal arch.
        end = 8+i*5.85-max(i-3,0)*1.7
        center = end+(1.9+i*1.28)*np.sin(t*np.pi*.82) - 4.0*t
        center = np.where(back,7+i*5.7+4*t+2*t*t,center)
        d = y-center
        rib = .64*gauss((d+.28)/1.72)+.16*gauss((d+.88)/.74)
        tone += rib*(1-.22*t)*np.clip((51-y)/5,0,1)
    clavicle = 4.5+1.2*np.sin(t*6)-1.2*t
    tone += .78*gauss((y-clavicle)/1.85)*np.clip(a/3,0,1)
    sternum = gauss(a/(2.35+1.55*gauss((y-9)/5)))*np.clip((35-y)/5,0,1)
    tone = tone*(1-sternum)+(.86-.12*y/35)*sternum
    # Flat triangular scapula with a slanted raised spine.
    blade = np.minimum.reduce([a-4-.24*y, 28-.42*y-a, y-4-.16*a])
    blade = np.clip(blade/1.5,0,1)*back
    tone = tone*(1-blade)+blade*(.44+.28*gauss((a-12-.10*y)/6)+.28*gauss((y-21+.57*a)/1.65))
    spine = gauss((a/(3.5+.65*np.cos(y*1.4)))**2)
    spine *= np.where(back,1,np.clip((y-40)/7,0,1))
    disc = .53+.29*np.cos((y+.2*a)*1.38)+.12*gauss(a/1.7)
    return tone*(1-spine)+disc*spine


def pelvis(x,y,w):
    a = abs(x-w/2)
    tone = .41+.27*gauss((a-17)/11)-.12*y/41
    crest = 8.5+6*np.cos((a+1)*np.pi/18)
    tone += .31*gauss((y-crest)/3.2)
    tone -= .34*oval(a,y,12,17,8,6)
    tone += .24*gauss((a-5-.78*(22-y))/2.5)*gauss((y-17)/11)
    hole = ((a-10-.32*(y-28))/(5.6+.10*(y-20)))**2+((y-28)/7)**2
    tone += .29*gauss((hole-1.23)/.54)
    mask = np.clip((1.06-hole)/.34,0,1)
    tone = tone*(1-mask)+.08*mask
    sacrum = np.clip((8-.15*y-(40-a))/2,0,1)
    return tone*(1-sacrum)+sacrum*(.61+.15*np.cos(.83*y)-.27*gauss((40-a-3)/1.1))


def limb(x,y,w,h,part):
    u, v = (x-w/2)/(w/2), y/h
    shaft = .32+.51*np.cos(u*np.pi/2)**2-.09*v
    shaft += .12*gauss((u+.24-.15*np.sin(v*5))/.17)
    if part == 'forearm_L':
        shaft -= .64*gauss((u+.16*np.cos(v*3))/.15)*np.sin(v*np.pi)**.5
    if part == 'shin_L':
        shaft -= .23*gauss((abs(u)-.51-.13*v)/.1)
    ends = gauss(v/.15)+gauss((1-v)/.12)
    shaft -= .32*gauss((abs(u)-.30)/.23)*gauss((v-.86)/.12)
    shaft += .21*oval(u,v,-.12,.90,.22,.055)
    shaft += ends*(.16-.32*gauss((u+.05)/.18)+.11*gauss((abs(u)-.45)/.27))
    joint = .039+.035*u*u
    return shaft-.28*(gauss((v-joint)/.018)+gauss((1-v-joint)/.018))


def digits(x,y,foot):
    if foot:
        # Side projection: toes on left, calcaneus at right.
        tone = .27+.61*oval(x,y,28,6.5,5,4)+.43*oval(x,y,22,3,4,2.7)
        for i in range(3):
            line = 8.1+i*1.45-.16*x
            tone += .62*gauss((y-line)/.85)*gauss((x-11)/12)*(1-.82*gauss(np.sin((x+i)*.55)/.25))
        return tone
    tone = .22+.5*oval(x,y,9,3,6,3)
    for i in range(4):
        line = 8.8+(i-1.5)*(2.5+.045*y)-.055*y
        joints = 13.2+.7*abs(i-1.4)
        tone += gauss((x-line)/1.26)*(.69-.46*gauss((y-joints-1.7)/.65)
             -.42*gauss((y-21+.55*i)/.8))
        tone += .23*oval(x,y,line,joints,1.65,1.25)
    return tone+.55*oval(x,y,5-.26*y,10,1.35,5)


def main():
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)
    islands = {e['part']:e for e in layout['islands'] if not e['shares']}
    for name,e in islands.items():
        ox,oy,w,h = e['rect']
        y,x = (np.indices((h*S,w*S))+.5)/S
        if name=='head':
            marks = e['face_marks']
            tone = skull(x+ox,y+oy,marks)
        elif name=='mouth':
            tone = np.full_like(x,.54)
        elif name=='torso':
            tone = torso(x,y,w)
        elif name=='hips':
            tone = pelvis(x,y,w)
        elif name=='neck':
            tone = .51+.19*np.cos(x/w*2*np.pi-np.pi)+.19*np.cos((y+.8*np.cos(x/w*2*np.pi))*1.46)-.13*gauss(y/5)
        elif name in ('hand_L','foot_L'):
            tone = digits(x,y,name=='foot_L')
        else:
            tone = limb(x,y,w,h,name)
        tone += .009*np.sin(x*.71+y*.39)*np.cos(.53*y-.31*x)
        rgb = np.stack([np.interp(tone,levels,c) for c in ramp.T],axis=-1)
        patch = Image.fromarray(rgb.astype('uint8')).filter(ImageFilter.GaussianBlur(.48))
        canvas.paste(patch,(ox*S,oy*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(256,dither=Image.NONE).convert('RGB')
    palette = np.array([c for count,c in img.getcolors()])
    def colour(t):
        return tuple(palette[np.argmin(np.sum((palette-np.array(t))**2,axis=1))])
    for key in ['eye_on_image_left','eye_on_image_right']:
        x,y,w,h = marks[key]
        img.putpixel((x+w//2-1,y+h//2),colour((213,206,183)))
    for e in islands.values():
        if e['uv']=='tube':
            x,y,w,h = e['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    anim = layout['mouth_anim']
    tx,ty,tw,th = anim['target']
    plain = img.crop((tx,ty,tx+tw,ty+th))
    mx,my,mw,mh = marks['mouth_box']
    left = round(mx)-tx
    right = round(mx+mw)-tx
    for name,gap in [('closed',0),('half',2),('open',4)]:
        frame = plain.copy()
        for x in range(left,right):
            side = abs((x+.5-(tw/2))/(mw/2))
            bite = round(my)-ty+1-int(side>.70)
            groove = (x-left)%3==2
            for y in range(max(0,bite-2),bite):
                frame.putpixel((x,y),colour((115,102,86) if groove else (214-19*side,206-19*side,181-19*side)))
            for y in range(bite,bite+gap):
                frame.putpixel((x,y),colour((48,40,35)))
            frame.putpixel((x,bite+gap),colour((83,73,62) if groove else (137,125,102)))
            frame.putpixel((x,bite+gap+1),colour((105,93,78) if groove else (194,183,157)))
        if name=='closed':
            img.paste(frame,(tx,ty))
            frame = img.crop((tx,ty,tx+tw,ty+th))
        fx,fy,fw,fh = anim['frames'][name]
        assert frame.size==(fw,fh)
        img.paste(frame,(fx,fy))
    img.save(ROOT/'texture.png')


if __name__=='__main__':
    main()



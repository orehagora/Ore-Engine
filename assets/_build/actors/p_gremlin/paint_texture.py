"""Repaint the gremlin from the base atlas and the UV metadata."""
import json
import math
from pathlib import Path
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
SKIN = '#6a7a34'


def rgb(array):
    return Image.fromarray(np.clip(array, 0, 255).astype('uint8'))


def coords(points):
    return [(round(x*S), round(y*S)) for x, y in points]


def line(im, points, color, width):
    ImageDraw.Draw(im).line(coords(points), color, width=max(1, round(width*S)), joint='curve')


def polygon(im, points, color):
    ImageDraw.Draw(im).polygon(coords(points), color)


def grain(w, h, seed, cell):
    rng = np.random.default_rng(seed)
    noise = rng.integers(0, 256, (max(3, round(h/cell)), max(3, round(w/cell))), dtype=np.uint8)
    return np.asarray(Image.fromarray(noise).resize((w, h), Image.BICUBIC)).astype(float)/255 - .5


def bare_skin(name, w, h, seed):
    y, x = np.mgrid[:h*S, :w*S]
    u, v = x/(w*S), y/(h*S)
    ridge = .46 + .12*np.sin(v*3 + seed)
    light = (.56 + .31*np.sin(np.pi*u)**2 + .16*np.exp(-((u-ridge)/.17)**2))
    light *= 1 - .15*np.exp(-(v/.18)**2) - .12*v**3
    light += .16*grain(w*S, h*S, seed, 3*S)
    if name in ('shin_L','forearm_L','uparm_L','thigh_L'):
        tendon = .35 + (.16 if name in ('shin_L','uparm_L') else -.12)*(v-.4)
        light += .13*np.exp(-((u-tendon)/.085)**2-((v-.54)/.4)**2)
        light -= .14*np.exp(-((u-tendon-.1)/.058)**2-((v-.58)/.33)**2)
    im = rgb(np.array(ImageColor.getrgb(SKIN))*light[..., None]**np.array([1, 1.27, 1.5]))
    if name == 'hand_L':
        for i, cx in enumerate((4.3, 7.7, 11.2, 14.2)):
            tip = cx + (.6 if i == 0 else -.8)
            line(im, [(cx-1.6,15+i%2), (cx-1.7,20), (tip-1.2,26)], '#434920', .8)
            line(im, [(cx-1,14+i%2),(cx+.6,13.8+i%2)], '#939d56', 1.1)
            polygon(im, [(cx-1,21.5),(cx+.8,21),(tip+.8,24),(tip-.5,26)], '#383b22')
    if name == 'foot_L':
        polygon(im, [(0,4.2),(5,3),(7,4),(3,5.5),(0,7)], '#373b22')
    return im


def cloth(name, w, h, seed):
    im = Image.new('RGB', (w*S,h*S))
    panels = [(0,w)] if name != 'torso' else [(0,w//2),(w//2,w-w//2)]
    for start, width in panels:
        on_canvas(folds,start,0,width,h,'#6a5a3e',im,big=S,n=4,seed=seed+start,strength=1.35)
    if name == 'torso':
        line(im, [(6,1),(10,5),(16,10),(20,5),(23,1)], '#3d3223', 2.4)
        line(im, [(6,0),(10,4),(16,8.8),(20,4),(23,0)], '#948061', 1)
        for dy in (0,3):
            line(im, [(14,8+dy),(17.6,10+dy)], '#ae976d', .9)
        line(im, [(44,4),(43,14),(44,25),(43,36)], '#4c402e', .8)
    if name != 'hips':
        px, py = (7,19) if name == 'torso' else (32,20)
        corners = [(px,py+1),(px+8,py),(px+9,py+8),(px+2,py+10)]
        patch = folds(10,11,'#86724e',n=2,seed=12).resize((10*S,11*S), Image.BICUBIC)
        mask = Image.new('L', im.size)
        ImageDraw.Draw(mask).polygon(coords(corners),fill=255)
        layer = im.copy()
        layer.paste(patch,(px*S,py*S))
        im.paste(layer,(0,0),mask)
        line(im,corners+[corners[0]],'#463a28',.8)
        for dx in (2,5,7):
            line(im,[(px+dx,py-.6),(px+dx+.5,py+1.6)],'#b09c72',.7)
        for dy in (3,6):
            line(im,[(px,py+dy),(px+2,py+dy-.7)],'#a18e67',.7)
    if name == 'tunic_hem':
        for x in (4,14,22,39,49):
            polygon(im,[(x-1,h),(x+.4,h-4-(x%3)),(x+1,h)],'#413524')
        path = [(x,4+.65*math.cos(x*2*math.pi/w)) for x in range(w+1)]
        line(im, path, '#34291c', 4.8)
        line(im, [(x,y-.4) for x,y in path], '#99805a', 3)
        for x,y in path[::3]:
            line(im, [(x-1,y+.7),(x+.5,y-1.25)], '#57442c', .9)
        line(im,[(26,4),(28,7),(26.5,10),(27,13)],'#58432b',2)
        line(im,[(26,4),(28,7),(27,10)],'#ad9162',.9)
    return im


def ears(w,h):
    # Work in distance from the outer tip. Both silhouettes use the same profile.
    x0,y0,_,_ = parts['ears']['rect']
    pairs = {}
    for poly in parts['ears']['polys']:
        for x,y in poly:
            if x < x0+w/2:
                pairs.setdefault(x-x0,[]).append(y-y0)
    stations = sorted(pairs)
    y,x = np.mgrid[:h*S,:w*S]/S + .5/S
    s = np.minimum(x,w-x)
    top = np.interp(s,stations,[min(pairs[k]) for k in stations])
    bottom = np.interp(s,stations,[max(pairs[k]) for k in stations])
    t = (y-top)/(bottom-top)
    rim = np.minimum(y-top,bottom-y)
    membrane = np.clip((rim-1.1)/1.6,0,1)*np.clip((stations[-1]-s)/5,0,1)
    fiber = grain(w*S,h*S,71,3*S)
    skin = np.array([106,122,52])*(.68+.32*np.exp(-((t-.07)/.12)**2)+.1*fiber)[...,None]
    tone = .66+.34*np.sin(np.pi*np.clip(t,0,1))+.18*fiber
    for notch in stations[2:5:2]:
        tone -= .19*np.exp(-((s-notch)/2.8)**2-((t-.85)/.36)**2)
    for root, end in [(5,15),(18,31),(32,47)]:
        along = np.clip((s-root)/(end-root),0,1)
        dist = t-(.87-.55*along+.06*np.sin(along*np.pi))
        tone -= .27*np.exp(-(dist/.07)**2)*np.sin(along*np.pi)
    inner = np.array([168,106,90])*tone[...,None]
    return rgb(skin*(1-membrane[...,None])+inner*membrane[...,None])


def face_marks(img):
    x,y,w,h = parts['head']['rect']
    a = np.array(img.crop((x,y,x+w,y+h)),float)
    yy,xx = np.mgrid[:h,:w]
    marks = parts['head']['face_marks']
    nx,ny = np.subtract(marks['nose'],[x,y])
    # Extend adjacent skin over paint_head's crown line and tapered sideburns
    # before applying the same mottling pass as the rest of the face.
    edge = np.minimum(xx, w-1-xx)
    temple_width = np.interp(yy, [0, 41, 48], [7, 6, 2])
    temple = np.clip((temple_width+2-edge)/2, 0, 1)
    temple *= np.clip((53-yy)/5, 0, 1)
    crown = np.clip((5-yy)/3, 0, 1)
    blend = np.maximum(temple, crown)[..., None]
    sample_x = np.clip(xx, 8, w-9)
    scalp = a[np.maximum(yy, 5), sample_x].copy()
    scalp *= (1-.09*np.maximum(1-edge/8, 0))[..., None]
    a += blend*(scalp-a)
    patch = np.minimum(0,grain(w,h,14,4.3)+.04)
    protection = np.ones((h,w))
    for key in ('eye_on_image_left','eye_on_image_right'):
        ex,ey,ew,eh = marks[key]
        protection[ey-y-5:ey-y+eh+1,ex-x-1:ex-x+ew+1] = 0
    a *= (1+.50*patch*protection)[...,None]
    muzzle = np.exp(-((abs(xx-nx)-5)/8)**2-((yy-ny-4)/3.6)**2)
    a += muzzle[...,None]*[28,20,8]
    # Paired bony shelves over the sockets and oblique planes under the cheek.
    lateral = np.abs(xx-nx)
    across = np.exp(-((lateral-11)/7.8)**4)
    shelf = marks['brow'][1]-y - 2.2 - .31*(lateral-10)
    a += (across*np.exp(-((yy-shelf)/1.8)**2))[...,None]*[38,36,14]
    cheek = ny-2-.39*(lateral-10)
    a += (across*np.exp(-((yy-cheek)/1.65)**2))[...,None]*[25,23,9]
    head = rgb(a)
    d = ImageDraw.Draw(head)
    for side in (-1,1):
        d.line([(nx+side*3,ny-1),(nx+side*2,ny+1)],fill='#302d15')
    # The cheek creases and outer fangs sit beyond the animated rectangle.
    for side in (-1,1):
        corner = nx+side*18
        inner = nx+side*11
        d.polygon([(corner,54),(inner,57),(inner,60)],fill='#372a1c')
        d.line([(nx+side*15,56),(nx+side*14,58)],fill='#b9aa7f')
    img.paste(head,(x,y))


def teeth(img,rect,opening,skin):
    x,y,w,h = rect
    patch = img.crop((x,y,x+w,y+h)).resize((w*S,h*S),Image.NEAREST)
    def arch(u):
        return 1.05+1.85*(1-((u-w/2)/(w/2))**2)
    def jaw(u):
        span = max(0,1-((u-w/2)/(w/2))**2)
        return arch(u)+(4.0+opening)*span**.60
    us = np.linspace(.2,w-.2,33)
    polygon(patch,[(u,arch(u)-.4) for u in us]+[(u,jaw(u)) for u in us[::-1]],'#291a17')
    for i,c in enumerate((2.6,5.8,9,12,15.1,18.3,21.5)):
        v = arch(c)
        depth = (1.9,3.8,2.55,2.35,2.6,3.8,1.9)[i]
        polygon(patch,[(c-1.3,v-.1),(c+1.1,v),(c+.25,v+depth)],'#e1ce9c')
    for c in (4.2,7.4,10.5,13.6,16.7,20):
        v = jaw(c)-.3
        polygon(patch,[(c-1,v),(c+.9,v),(c-.15,v-1.5)],'#bdac80')
    # Use the closed frame's surrounding muzzle right up to the moving jaw.
    silhouette = Image.new('L',patch.size)
    polygon(silhouette,[(u,arch(u)-.5) for u in us]+[(u,jaw(u)+.3) for u in us[::-1]],255)
    result = Image.composite(patch,skin.resize(patch.size,Image.NEAREST),silhouette)
    img.paste(result.resize((w,h),Image.LANCZOS),(x,y))


def main():
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for seed,(name,p) in enumerate(parts.items()):
        x,y,w,h = p['rect']
        if name in ('tunic_hem','hips','torso'):
            tile = cloth(name,w,h,seed)
        elif name == 'ears':
            tile = ears(w,h)
        elif name.endswith('_L'):
            tile = bare_skin(name,w,h,seed)
        else:
            continue
        canvas.paste(tile,(x*S,y*S))
    # Isolate each filter footprint where islands share an edge.
    img = base.copy()
    for p in parts.values():
        x,y,w,h = p['rect']
        tile = canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
        img.paste(tile,(x,y))
    img = img.quantize(colors=256,dither=Image.NONE).convert('RGB')
    x,y,w,h = parts['ears']['rect']
    ear_membranes = img.crop((x,y,x+w,y+h))
    img = paint_head(ROOT,img,skin=SKIN,iris='#bf501f',hair='#2a2420',brow='#32331b',
                     lips='#625336',hairline=0,fringe=0,brow_tilt=1.2,brow_weight=1.7,
                     smile=1,grin=.85,eye_open=.68,socket_depth=1.65,contrast=1.24,
                     sclera='#665839',eye_glint='#ffac53',blush=0)
    img.paste(ear_membranes,(x,y))
    x,y,w,h = parts['hair']['rect']
    horn = np.asarray(img.crop((x,y,x+w,y+h)),float)
    v,u = np.mgrid[:h,:w]
    horn += (np.exp(-v/3.5)*(.65+.35*np.sin(u*np.pi/5)**2))[...,None]*[57,48,34]
    img.paste(rgb(horn),(x,y))
    face_marks(img)
    sync_mouth_frames(ROOT,img)
    anim = layout['mouth_anim']
    tx,ty,tw,th = anim['target']
    skin = img.crop((tx,ty,tx+tw,ty+th))
    teeth(img,anim['target'],0,skin)
    for pose,rect in anim['frames'].items():
        teeth(img,rect,{'closed':0,'half':1,'open':2.1}[pose],skin)
    for p in parts.values():
        if p['uv']=='tube':
            x,y,w,h = p['rect']
            edge = Image.blend(img.crop((x,y,x+1,y+h)),img.crop((x+w-1,y,x+w,y+h)),.5)
            img.paste(edge,(x,y))
            img.paste(edge,(x+w-1,y))
    img.save(ROOT/'texture.png')


if __name__ == '__main__':
    main()

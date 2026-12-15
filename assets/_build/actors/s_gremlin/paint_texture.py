"""Paint the gremlin's packed FF8-style atlas from its generated UV layout."""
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
SKIN, CLOTH, ROPE = '#6a8a3a', '#6a5a3e', '#a08a5a'
S = 4


def bitmap(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def grid(w, h):
    return np.meshgrid(np.linspace(0, 1, w), np.linspace(0, 1, h))


def bump(u, v, x, y, width, height):
    return np.exp(-((u-x)/width)**2 - ((v-y)/height)**2)


def pigment(value):
    return np.array(ImageColor.getrgb(SKIN)) * np.maximum(.1, value[..., None]) ** [1, 1.17, 1.32]


def skin(w, h, part, seed):
    u, v = grid(w*S, h*S)
    light = .66 + .34*np.sin(np.pi*u)**2 - .12*v
    rng = np.random.RandomState(seed)
    for _ in range(33):
        light -= rng.uniform(.04, .13)*bump(u,v,*rng.rand(2),rng.uniform(.02,.09),rng.uniform(.025,.09))
    joint = .86 if part in ('thigh','uparm') else .12
    light += .20*bump(u,v,.51,joint,.18,.12) - .18*bump(u,v,.52,joint+.13,.24,.065)
    light += .11*bump(u,v,.42,.44,.13,.27) - .12*bump(u,v,.72,.48,.11,.29)
    if part == 'neck':
        light *= .65 + .35*v
    return bitmap(pigment(light))


class Brush:
    """Draw with texture-pixel coordinates on an isolated supersampled island."""
    def __init__(self, tile):
        self.d = ImageDraw.Draw(tile)

    def points(self, pts):
        return [(round(x*S), round(y*S)) for x,y in pts]

    def line(self, pts, color, width=1):
        self.d.line(self.points(pts), fill=color, width=max(1,round(width*S)), joint='curve')

    def poly(self, pts, color):
        self.d.polygon(self.points(pts), fill=color)


def patch(tile, x, y, w, h, seed):
    pts = [(x+1,y),(x+w,y+1.4),(x+w-1,y+h),(x-1,y+h-1)]
    mask = Image.new('L',tile.size)
    Brush(mask).poly(pts,255)
    fabric = weave(w+4,h+4,'#81704f',cell=3,seed=seed,round_=.12)
    layer = tile.copy()
    layer.paste(fabric.resize(((w+4)*S,(h+4)*S),Image.BICUBIC),((x-2)*S,(y-1)*S))
    tile.paste(layer,(0,0),mask)
    b = Brush(tile)
    b.line(pts+[pts[0]], '#453b2c', .8)
    for a,c in zip(pts,pts[1:]+pts[:1]):
        delta = np.subtract(c,a)
        for t in np.arange(.14,.98,2.8/np.linalg.norm(delta)):
            px,py = a+t*delta
            b.line([(px-.55,py+.85),(px+.65,py-.8)],'#b09a6d',.65)


def sack(w,h,seed,back=False):
    tile = Image.new('RGB',(w*S,h*S))
    on_canvas(weave,0,0,w,h,CLOTH,tile,cell=3,seed=seed,round_=0)
    fold = folds(w,h,CLOTH,n=5,direction=68,spread=35,seed=seed,strength=1.65,drop=.32)
    shade = np.asarray(fold.resize(tile.size,Image.BICUBIC),float)
    weave_rgb = np.asarray(tile,float)/ImageColor.getrgb(CLOTH)
    result = shade*(.30 + .70*weave_rgb)
    if back:
        u,v = grid(*tile.size)
        result *= (1-.23*bump(u,v,.52,.48,.12,.46))[...,None]
    return bitmap(result)


def rope(tile, back):
    b = Brush(tile)
    w = tile.width/S
    # The projected lower ring climbs toward the middle of the rear panel.
    def row(x):
        return (34.3 if back else 39.2) + (1 if back else -1)*3.4*(2*x/w-1)**2
    pts = [(x,row(x)) for x in np.arange(-1,w+1,.5)]
    for offset,width,col in [(1.4,4,'#392e20'),(0,3.4,'#716044'),(-.55,1.8,ROPE)]:
        b.line([(x,y+offset) for x,y in pts],col,width)
    for x in np.arange(-2,w+2,3):
        y = row(x)
        b.line([(x,y+1.1),(x+1.4,y-1.1)],'#c0a571',.9)


def garment(w,h,part):
    if part == 'torso':
        tile = Image.new('RGB',(w*S,h*S))
        for i,(start,pw) in enumerate([(0,w//2),(w//2,w-w//2)]):
            panel = sack(pw,h,11+i,bool(i))
            patch(panel,6 if i else 21,17 if i else 21,10,9,20+i)
            b = Brush(panel)
            b.line([(3,7),(4,17),(2,27),(3,40)],'#514332',1)
            b.poly([(10,27),(14,25),(13,28),(9,30)],'#393725')
            b.line([(10,30),(13,28),(14,26)],'#9a8358',.7)
            center = pw*.5
            collar = [(center-7,1.8),(center-5,4.5),(center-2,6.3),
                      (center+1,7.2),(center+4,5.4),(center+7,2.1)]
            if i:
                collar = [(px,py*.45+3.0) for px,py in collar]
            b.poly([(center-7,0),(center+7,0)]+collar[::-1],'#4a5b2b')
            b.line(collar,'#493d2b',1.5)
            b.line([(px,py+1.1) for px,py in collar],'#94805a',.8)
            if not i:
                b.line([(center+1,7),(center+.5,13.4)],'#473d2d',1.1)
                for dy in (8.6,11.3):
                    b.line([(center-1.1,dy),(center+2,dy-1)],'#b29b70',.8)
            rope(panel,bool(i))
            tile.paste(panel,(start*S,0))
        return tile
    tile = sack(w,h,19 if part=='hips' else 41)
    if part == 'tunic_hem':
        patch(tile,13,17,10,11,22)
        patch(tile,41,9,8,6,23)
        b = Brush(tile)
        rng = np.random.RandomState(45)
        for x in range(0,w,2):
            y = h-rng.uniform(1.4,4.5)
            b.poly([(x,h),(x+.6,y),(x+2,h)],'#453b2d')
            b.line([(x+.4,y+1),(x,h-.4)],'#9e8658',.55)
        b.poly([(32,33),(35,27),(34,32),(36,31),(32,36)],'#403a28')
    return tile


def extremity(tile,part):
    b = Brush(tile)
    if part == 'hand':
        for i,x in enumerate([3.7,7.3,11.1,14.8]):
            shift = .45*(1.6-i)
            b.line([(x+1,11+i%2),(x+1.8,16),(x+1.6+shift,23),(x+1.4+shift,29)],'#46542a',.85)
            b.line([(x-.8,15),(x-.2,14.2),(x+1,15)],'#869a51',1)
            b.poly([(x-1+shift,24),(x+1.25+shift,24.5),(x+shift,29)],'#42462a')
            b.poly([(x-.7+shift,25),(x+.8+shift,25),(x+shift,28.5)],'#c0b67c')
        b.line([(2,12.5),(.7,15)],'#bab078',1.2)
    if part == 'foot':
        b.poly([(0,8),(13,8.1),(24,7.7),(35,8.1),(36,10),(0,10)],'#4b492f')
        for x,y in [(0,5.6),(2,7.4)]:
            b.line([(x,y),(6+x,y-.8),(12+x,y-1.7)],'#48542d',.75)
            b.poly([(x,y+.3),(x+4,y-.85),(x+3,y+.4)],'#c0b67c')
    if part == 'ears':
        b.poly([(1,16),(6.5,9.9),(16.8,1.3),(14.2,9.4),(10.6,14),(6.4,16)],'#685048')
        b.poly([(3,15.4),(7,10.4),(15.8,3.0),(11.2,10.6),(8.4,11.8)],'#90695b')
        b.line([(1,15),(6.4,9.5),(13,4.2),(17.5,.3)],'#95a95c',1.2)
        b.line([(3.6,16.5),(7.7,13.0),(10.2,12.2)],'#737e40',1.1)
        b.poly([(14.3,2.0),(15.4,5.4),(16,2.1)],'#4c5732')


def finish_face(img, island):
    x,y,w,h = island['rect']
    face = np.asarray(img.crop((x,y,x+w,y+h)),float).copy()
    u,v = grid(w,h)
    # The kit projects the entire rear cranium onto its first three rows.
    scalp = .62+.40*np.sin(np.pi*u)**.8+.065*np.cos(np.pi*v)
    scalp += .034*np.sin(32*u+9*v)*np.cos(16*u-21*v)
    # Two stretched texel rows span the back. Shade them as crown and nape.
    rear = (.70+.22*np.sin(np.pi*u)**2) * (1.01-.095*np.clip((v*h-.55)/2.5,0,1))
    blend = np.clip((4-v*h)/1.4,0,1)
    scalp = scalp*(1-blend) + rear*blend
    scalp -= .10*bump(u,v,.68,.19,.15,.11)
    sides = np.clip((.16-np.minimum(u,1-u))/.055,0,1)*np.clip((.76-v)/.10,0,1)
    mask = np.maximum(np.clip((.18-v)/.12,0,1), sides)[...,None]
    face = bitmap(face*(1-mask)+pigment(scalp)*mask)
    marks = island['face_marks']
    bx,by = marks['brow']
    nx,ny = marks['nose']
    pixels = face.load()
    def tint(ix,iy,k):
        pixels[ix,iy] = tuple(int(min(255,c*k)) for c in pixels[ix,iy])
    for cx,cy,r in [(bx-16,by-18,1.8),(bx-12,by-21,.9),(bx+18,by-12,1.3),(nx+3,ny-6,1.1)]:
        for iy in range(int(cy-r),int(cy+r)+1):
            for ix in range(int(cx-r),int(cx+r)+1):
                dist = ((ix-cx)/r)**2+((iy-cy)/r)**2
                if dist<=1:
                    tint(ix,iy,1.10 if iy<cy and ix<=cx else .72)
    for left,right,level in [(bx-15,bx+7,by-11),(bx-9,bx+13,by-8),(nx-3,nx+2,ny-8)]:
        for ix in range(left,right+1):
            t = (ix-left)/(right-left)
            iy = round(level+1.8*np.sin(np.pi*t))
            tint(ix,iy,1-.17*np.sin(np.pi*t))
            tint(ix,iy-1,1+.06*np.sin(np.pi*t))
    mx,my = marks['mouth']
    for ix in [mx-7,mx-3,mx+2,mx+6]:
        for iy in range(my-3,my+6):
            r,g,b = pixels[ix,iy]
            if min(r,g,b)>105 and r>g*.99:
                pixels[ix,iy] = (90,70,44) if iy>=my else (148,131,92)
                if iy>my and min(pixels[ix+1,iy])>105:
                    pixels[ix+1,iy] = (111,88,58)
    # Two slightly longer canines give the smile a pointed lower edge.
    for side in (-1,1):
        tooth = mx+side*8
        pixels[tooth,my+1] = (207,196,161)
        pixels[tooth-side,my+1] = (222,211,178)
        pixels[tooth-side,my+2] = (178,165,130)
    img.paste(face,(x,y))


def main():
    spec = json.loads((MODEL_DIR/'islands.json').read_text())
    islands = {e['part']:e for e in spec['islands'] if not e['shares']}
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for seed,(name,e) in enumerate(islands.items(),1):
        if name in ('head','mouth'):
            continue
        x,y,w,h = e['rect']
        part = name.removesuffix('_L')
        if part in ('hips','torso','tunic_hem'):
            tile = garment(w,h,part)
        else:
            tile = skin(w,h,part,seed)
            extremity(tile,part)
        canvas.paste(tile,(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    # Clamp the filter footprint inside each wrapping seam.
    for e in islands.values():
        if e['uv']=='tube':
            x,y,w,h = e['rect']
            img.paste(img.crop((x+1,y,x+2,y+h)),(x,y))
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    def rect(name):
        x,y,w,h = islands[name]['rect']
        return (x,y,x+w,y+h)
    skin_tiles = {n:img.crop(rect(n)) for n in ('neck','ears')}
    img = paint_head(MODEL_DIR,img,skin=SKIN,contrast=1.4,iris='#b08020',eye_open=1.15,
                     brow_tilt=.5,brow='#3a4a1e',brow_weight=1.5,smile=1,grin=1,lash=.6,
                     sclera='#d8d0a0',hair='#3a4a1e',fringe=0,hairline=0)
    for n,tile in skin_tiles.items():
        img.paste(tile,rect(n))
    finish_face(img,islands['head'])
    img = sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()



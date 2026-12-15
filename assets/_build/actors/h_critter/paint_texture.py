"""Paint the scale-backed digger in the coordinate system of its exported UVs."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas

ROOT = Path(__file__).resolve().parent
S = 4
HIDE = '#8a6a48'
CREAM = '#d8c49a'


def rgb(value):
    return np.array(ImageColor.getrgb(value), dtype=float)


def tint(colour, light):
    return rgb(colour) * np.maximum(light, .1)[..., None] ** [1., 1.10, 1.18]


def fade(a):
    t = np.clip(a, 0, 1)
    return t * t * (3 - 2 * t)


def mix(base, colour, mask):
    return base + (colour - base) * np.asarray(mask)[..., None]


def spot(x, y, cx, cy, rx, ry):
    return np.exp(-((x-cx)/rx)**2 - ((y-cy)/ry)**2)


def plates(x, y, width, step, seed):
    """Staggered scutes, with a lifted lip casting a shadow onto the next row."""
    rng = np.random.RandomState(seed)
    relief = np.zeros_like(x)
    for row in range(-2, int(y.max()/step)+2):
        for col in range(-2, int(x.max()/width)+3):
            cx = (col + .5*(row % 2) + rng.uniform(-.12,.12))*width
            cy = (row + rng.uniform(-.15,.15))*step
            dx = (x-cx)/(width*rng.uniform(.49,.63))
            edge = cy + step*(.55-.62*np.abs(dx)**1.65 + .12*dx)
            lip = (y-edge)/step
            weight = fade((1.12-np.abs(dx))*3.6)*rng.uniform(.67,1.)
            relief += weight*(.13*np.exp(-((lip+.32)/.31)**2)
                              -.27*np.exp(-((lip-.06)/.18)**2)
                              +.065*np.exp(-((lip+.12)/.12)**2))
    return relief


def material(fn, w, h, colour, **kw):
    canvas = Image.new('RGB', (w*S,h*S))
    on_canvas(fn, 0, 0, w, h, colour, canvas, big=S, **kw)
    return np.asarray(canvas, dtype=float)


def face(x, y):
    light = .85 + .29*spot(x,y,42,21,61,34) - .27*(y/68)**1.4
    light += .22*spot(x,y,68,43,21,9) + .16*spot(x,y,25,40,20,5)
    crown = fade((28+.24*(x-61)-y)/10)*fade((x-24)/22)
    light += crown*(plates(x+.36*y,y,15,8,9)-.16)
    col = tint(HIDE,light)
    bridge = 46-.52*x
    col += (17*np.exp(-((y-bridge)/3.6)**2)*spot(x,y,25,36,20,19))[...,None]
    cheek = 47+.09*(x-62)-.013*(x-62)**2
    col += (16*np.exp(-((y-cheek)/3.8)**2)*spot(x,y,65,46,16,9))[...,None]
    boundary = 49 + .08*x + 3.6*np.sin(x/17) + 4*fade((x-55)/18)
    col = mix(col,tint(CREAM,.91-.19*fade((y-boundary)/12)),
              fade((y-boundary+1)/2.8)*fade((91-x)/28))
    # Tapering muzzle pad and the small pits over its cream edge.
    for cx,cy in [(17,49),(22,47.5),(25,50),(30,48.7)]:
        col = mix(col,rgb('#71523b'),.75*spot(x,y,cx,cy,1,.78))
    nose = ((x-3)/7.9)**2 + ((y-49)/9.5)**2
    nose_colour = tint('#392d2a',.65+.84*spot(x,y,4,45,6,4))
    nose_colour += 75*spot(x,y,4,44.8,2.3,1.2)[...,None]
    col = mix(col,nose_colour,fade((1.12-nose)*6))
    # Tilt the orbital opening slightly toward the muzzle.
    ex = (x-49 + .14*(y-31))/13.3
    ey = (y-31)/14.1
    radius = np.sqrt(ex**2+ey**2)
    col = mix(col,rgb('#704b32'),.70*np.exp(-((radius-1.08)/.22)**2))
    col = mix(col,rgb('#d0a775'),.75*np.exp(-((radius-1.15)/.09)**2)*fade(ey+.6))
    col = mix(col,rgb('#372820'),fade((1.08-radius)*16))
    sclera = tint('#eee8d3',1-.17*fade(-ey)-.09*radius**2)
    col = mix(col,sclera,fade((.99-radius+.085*ey)*24))
    iris = np.sqrt(((x-46.7)/8.1)**2+((y-30.8)/10.9)**2)
    col = mix(col,rgb('#39271f'),fade((1.02-iris)*19))
    col = mix(col,tint('#755033',.65+.58*fade((y-23)/18)),
              fade((.88-iris)*20))
    pupil = ((x-46.1)/4.8)**2+((y-29.7)/7.2)**2
    col = mix(col,rgb('#291e1c'),fade((1-pupil)*9))
    brow = 13.4 + .028*(x-49)**2 - .14*(x-49)
    col = mix(col,rgb('#65462e'),.78*np.exp(-((y-brow)/1.4)**2)*spot(x,y,49,16,11,9))
    return col


def paint(name,w,h):
    y,x = (np.indices((h*S,w*S))+.5)/S
    u,v = x/w,y/h
    front = np.sin(np.pi*u)**2
    light = .64+.44*front-.17*v+.10*np.sin(np.pi*v)
    col = tint(HIDE,light)
    if name == 'head':
        return face(x,y)
    if name == 'torso':
        side = np.sin(2*np.pi*u)**2
        light = .69+.41*side-.21*v+.13*np.sin(np.pi*v)
        belly = ((u-.25)/.182)**2 + ((v-.79)/.77)**2
        back = fade((.235-abs(u-.75))/.12)
        curved_rows = y + 2.1*np.sin((x-59)/9)**2
        light += back*(plates(x,curved_rows,9,6,23)-.16-.10*spot(u,v,.75,.55,.03,.6))
        return mix(tint(HIDE,light),tint(CREAM,light),fade((1-belly)*5))
    if name == 'hips':
        backdist = np.minimum(u,1-u)
        # Put the middle of a scute at the wrap seam.
        sx = (x+w/2)%w
        light += fade((.25-backdist)/.13)*(plates(sx,y,9,6,27)-.17)
        belly = ((u-.5)/.131)**2 + ((v+.30)/1.08)**2
        return mix(tint(HIDE,light),tint(CREAM,light),fade((1-belly)*5))
    if name == 'tail':
        relief = plates(x,y,11,8,14)
        return tint(HIDE,.55+.48*front-.29*v+.12*np.sin(np.pi*v)+relief*(.51+.49*front))
    if name == 'neck':
        return mix(col,tint(CREAM,light*.85),fade((.23-abs(u-.5))/.09))
    if name == 'ears':
        depth = ((u-.49)/.27)**2+((v-.45)/.39)**2
        return mix(col,tint('#b28068',.76+.33*spot(u,v,.46,.28,.21,.23)),fade((1-depth)*3))
    if name == 'jaw':
        edge = np.interp(x,[0,6,25,49],[3.3,.85,1.55,.8])
        col = tint(CREAM,.78+.23*np.exp(-((y-edge-3)/4)**2)-.11*u)
        col = mix(col,rgb('#b57b70'),.83*fade((x-29)/13)*fade((edge+3.5-y)/1.4))
        return mix(col,rgb('#52372c'),fade((edge+1.25-y)/.85))
    if name == 'hair':
        strand = x*3.4+.75*np.sin(y/6+x*.22)
        return tint('#6a4a30',.68+.37*np.sin(np.pi*v)+.14*np.sin(strand)
                    +.12*np.cos(6*np.pi*(u-.16))+.13*np.exp(-((v-.34)/.12)**2))
    if name.startswith('scarf'):
        flap = name.endswith('flap')
        col = material(folds,w,h,'#b03a2a',direction=63 if flap else 8,
                       n=4,spread=21,seed=6 if flap else 16,round_=.16 if flap else .34)
        hem = (1-abs(2*u-1)-v)*h if flap else (1-v)*h
        return col*(1-.38*np.exp(-((hem-1.35)/.85)**2))[...,None]
    if name == 'goggles':
        strap = material(leather,w,h,'#6a4a2a',seed=12)
        strap *= (1-.38*np.exp(-((y-23)/.75)**2)-.32*np.exp(-((y-34)/.8)**2))[...,None]
        cup = ((x-.5)%11)/11
        rim = material(metal,w,h,'#998977',seed=7)
        rim *= (.8+.23*np.cos(cup*2*np.pi))[...,None]
        glass = tint('#7aa8b0',.68+.43*np.sin(np.pi*cup)**2+.13*fade((y-14)/3))
        glass += 65*spot(cup,y,.36,16.4,.13,1.2)[...,None]
        cups = mix(rim,glass,fade((y-12.5)/1.1))
        return mix(strap,cups,(y<19))
    if name == 'foot_L':
        col = material(leather,w,h,'#5a3a26',seed=4)
        col += 27*spot(x,y,8,9,10,3)[...,None]
        seam = 12.2-.28*x+.009*(x-13)**2
        col *= (1-.34*np.exp(-((y-seam)/.65)**2))[...,None]
        welt = 13.4-.75*np.exp(-x/7)
        col = mix(col,tint('#a98b66',.88+.22*np.cos(x*1.5+y*1.7)),fade((y-welt+1.6)*1.8))
        return mix(col,tint('#302927',.76+.28*np.exp(-((y-welt-1)/.55)**2)),fade((y-welt)*2))
    if name == 'hand_L':
        col = material(leather,w,h,'#4a4038',seed=11)
        fingers = np.cos((x+.08*y)*1.89)
        col += ((10+12*fingers)*np.exp(-((y-13)/2.4)**2))[...,None]
        tips = tint('#c3a17b',.87+.12*fingers-.37*fade((-fingers-.58)/.42))
        return mix(col,tips,fade(y-18-.55*fingers))
    if name.split('_')[0] in ('forearm','uparm','shin','thigh'):
        seed = {'forearm_L':34,'uparm_L':35,'shin_L':36,'thigh_L':37}[name]
        patch = spot(u,v,.75,.40,.145,.42)
        col = tint(HIDE,light+patch*(plates(x,y,6,4.8,seed)-.18))
        if name == 'forearm_L':
            cuff = material(leather,w,h,'#4a4038',seed=30)
            col = mix(col,cuff,fade((y-14.9)*5))
        return col
    raise ValueError(name)


def main():
    spec = json.loads((ROOT/'islands.json').read_text())
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    assert base.size == tuple(spec['texture'])
    parts = [p for p in spec['islands'] if not p['shares']]
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for p in parts:
        x,y,w,h = p['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(p['part'],w,h),0,255)))
        canvas.paste(tile,(x*S,y*S))
    atlas = canvas.resize(base.size,Image.LANCZOS)
    # Clamp the filter at packed borders where the next texel is another material.
    for p in parts:
        x,y,w,h = p['rect']
        tile = canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
        if p['uv'] == 'tube':
            tile.paste(tile.crop((0,0,1,h)),(w-1,0))
        atlas.paste(tile,(x,y))
    occupied = Image.new('L',base.size)
    for p in parts:
        x,y,w,h = p['rect']
        occupied.paste(255,(x,y,x+w,y+h))
    atlas = Image.composite(atlas,base,occupied)
    # Small glass surfaces need several cool values in a mostly earthen palette.
    colours = atlas.quantize(colors=239,dither=Image.NONE).getpalette()[:239*3]
    glass = atlas.crop((81,81,104,87)).quantize(colors=16,dither=Image.NONE)
    palette = Image.new('P',(1,1))
    palette.putpalette(colours + glass.getpalette()[:48] + [255,255,255])
    atlas = atlas.quantize(palette=palette,dither=Image.NONE).convert('RGB')
    atlas.putpixel((44,27),(255,255,255))
    for lens_x in (85,96):
        atlas.putpixel((lens_x,85),(255,255,255))
    atlas.save(ROOT/'texture.png')
    print('Painted warm hide, cream muzzle and belly, one mirrored eye and overlapping scale plates.')
    print('Painted the red neckerchief, leather gear and metal-rimmed teal goggles.')
    print('Front-view eye and goggle readability await the model rebuild.')


if __name__ == '__main__':
    main()

"""Paint the battle mage's atlas in native UV coordinates, at fourfold resolution."""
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
S = 4
SKIN = '#d7a07c'
WINE = '#6a2a3a'
GOLD = '#b89a50'
NAVY = '#2e3448'


def rgb(color):
    return np.array(ImageColor.getrgb(color), dtype=float)


def bitmap(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255)))


def material(fn, w, h, color, **kw):
    tile = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, tile, big=S, **kw)


def paint(part):
    name = part['part']
    _, _, w, h = part['rect']
    y, x = (np.indices((h*S, w*S)) + .5) / S
    u, v = x/w, y/h
    front = np.sin(np.pi*u)**2
    def line(tile, points, color, width):
        ImageDraw.Draw(tile).line([(round(a*S), round(b*S)) for a,b in points],
                                  fill=color, width=max(1, round(width*S)), joint='curve')

    def band(coat, distance, along, halfwidth, light):
        # Two couched edge threads enclosing a running lozenge stitch.
        edge = np.abs(distance)/halfwidth
        stitch = np.abs(np.abs((along/6 % 1)*4-2)-1)
        raised = np.exp(-((edge-.78)/.12)**2)
        silk = .71 + .26*raised + .36*np.exp(-((distance/halfwidth-.53*stitch)/.22)**2)
        silk += .27*np.exp(-((distance/halfwidth+.53*stitch)/.22)**2)
        thread = rgb('#d8bb86')*(silk*light)[...,None]
        return np.where((edge < 1)[...,None], thread, coat)

    if name in ('robe','capelet'):
        robe = name == 'robe'
        # Mirror the slant, with independent creases on each side of the garment.
        halves = []
        for side, width in enumerate((w//2, w-w//2)):
            panel_height = h//2 if robe else h
            panel = material(folds,width,panel_height,WINE if robe else NAVY,
                seed=(26 if robe else 55)+side, direction=(102,76)[side] if robe else (119,62)[side],
                n=6 if robe else 3, spread=9, round_=0, drop=.35, strength=1.45)
            panel = panel.filter(ImageFilter.GaussianBlur(S*.65))
            halves.append(np.asarray(panel.resize((width*S,h*S),Image.BICUBIC)))
        coat = np.concatenate(halves, axis=1).astype(float)
        light = .66+.39*front
        coat *= light[...,None]
        if robe:
            # The front slit begins at x=50.5 on the lowest ring.
            coat = band(coat, x-49, y, 2.1, .96-.19*v)
            coat = band(coat, y-h+4.6, x, 2.7, light*.90)
        else:
            coat = band(coat, y-h+1.45, x, .82, light)
        return bitmap(coat)

    if name == 'torso':
        panels = [material(folds,w//2,h,WINE,n=4,seed=s,direction=d,
                           spread=19,drop=.17) for s,d in ((12,66),(17,101))]
        coat = np.concatenate([np.asarray(p) for p in panels],axis=1).astype(float)
        spine = np.exp(-((x-39)/2.3)**2 - ((y-20)/16)**2)
        shade = 1-.28*spine-.18*np.exp(-((y-12)/4)**2)
        coat *= shade[...,None]
        neck = 10.8-.08*(x-13)**2
        front_trim = band(coat,x-13,y,1.55,.96)
        front_trim = np.where((y>=neck)[...,None], front_trim, coat)
        front_trim = band(front_trim,y-neck,x,1.15,.96)
        coat = np.where((x<26)[...,None],front_trim,coat)
        sash = np.asarray(material(folds,w,8,'#c0a060',n=4,direction=4,
                         spread=12,seed=19,round_=0,drop=.24)).astype(float)
        sash *= (.67+.34*np.sin(2*np.pi*x[:8*S]/w)**2)[...,None]
        coat[-8*S:] = sash
        tile = bitmap(coat)
        # Folded ends meet in a small side knot.
        for pts,col,wd in [([(11,35.7),(8,38),(5,41)],'#6f5337',2.5),
                           ([(9,36.5),(7,38.8),(5,40)],'#d1b580',1),
                           ([(6,35.9),(9,38.6)],'#927048',3),
                           ([(6,35.6),(9,37.8)],'#dfc392',1)]:
            line(tile,pts,col,wd)
        return tile

    if name in ('forearm_L','uparm_L','collar','hips','thigh_L','shin_L'):
        seeds = dict(forearm_L=14,uparm_L=11,collar=3,hips=4,thigh_L=7,shin_L=9)
        tile = material(folds,w,h,part['color'],seed=seeds[name],n=3,
                        direction=63,spread=21,strength=1.5)
        if name in ('forearm_L','collar'):
            return bitmap(band(np.asarray(tile), y-h+1, x, .97, .66+.34*front))
        return tile
    if name == 'hand_L':
        light = .67+.33*np.exp(-((u-.52)/.40)**2)-.10*v
        light += .08*np.exp(-((y-9)/1.55)**2)*np.cos((x-2)*2.1)
        tile = bitmap(rgb(SKIN)*light[...,None]**[.95,1.22,1.35])
        for i in range(3):
            a = 4.6+i*2.6
            line(tile,[(a+1,9.6+abs(i-1)),(a+.25,13.2),(a-.2,17.2)],
                 '#885b49',.72)
        return tile
    if name == 'foot_L':
        tile = material(leather,w,h,'#3a2a20',seed=5)
        line(tile,[(0,6.3),(10,6.5),(18,6.3),(28,6.1)],'#614738',.85)
        line(tile,[(0,7.5),(28,7.2)],'#251d1b',1.2)
        return tile
    if name == 'braid':
        # Two offset bundles pass alternately over the centre of the plait.
        turn = np.cos(2*np.pi*u)
        phase = y/6.9 + .40*turn + .18*np.sin(2*np.pi*u)
        ridge = (.5+.5*np.cos(2*np.pi*phase))**1.45
        sheen = ridge*(.52+.48*np.abs(np.sin(2*np.pi*u)))
        strands = .5+.5*np.cos(2*np.pi*(phase*3+.11*np.sin(y*.49)))
        coat = rgb('#20171d')+sheen[...,None]*(.7+.30*strands[...,None])*rgb('#574b45')
        tie = material(metal,w,3,GOLD,seed=8)
        tile = bitmap(coat)
        tile.paste(tie,(0,38*S))
        return tile
    if name == 'circlet':
        tile = material(metal,w,h,GOLD,seed=8)
        line(tile,[(0,1),(w,1)],'#dbc290',1.4)
        gem = abs(x-4)/1.6 + abs(y-8)/4
        coat = np.asarray(tile)
        return bitmap(np.where((gem<1)[...,None],rgb('#659c9e')*
                       (.64+.59*np.exp(-((x-3.6)/.72)**2))[...,None], coat))
    if name == 'staff':
        grain = .055*np.sin(2*np.pi*(u*3+.18*np.sin(v*9)))
        coat = rgb('#5a3a22')*(.56+.52*front-.09*v+grain)[...,None]
        tile = bitmap(coat)
        tile.paste(material(leather,w,8,'#473127',seed=15),(0,14*S))
        for row in (15,18,21):
            line(tile,[(0,row-.4),(w,row+.4)],'#77604a',.7)
        return tile
    if name == 'staff_head':
        tile = material(metal,w,h,GOLD,streak=.34,seed=21)
        # Reflections move around the brass tube as its centreline curves.
        shine = .88+.24*np.sin((v-.31)*np.pi*2)
        coat = np.asarray(tile)*shine[...,None]
        angle = ((x-.5)/6.4)%1
        facet = np.where(angle < .50,.67,1.04)
        core = np.exp(-((x-w*.5)/2.5)**2-((y-2.8)/2.3)**2)
        crystal = rgb('#6ab0c0')*facet[...,None]+core[...,None]*[145,103,80]
        return bitmap(np.where((y<6)[...,None],crystal,coat))
    raise KeyError(name)


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    boxes = []
    for p in layout['islands']:
        if p['shares'] or p['part'] in ('head','mouth','ears','hair','neck'):
            continue
        x,y,w,h = p['rect']
        tile = paint(p)
        assert tile.size == (w*S,h*S)
        canvas.paste(tile,(x*S,y*S))
        boxes.append((x,y,w,h))
    img = base.copy()
    # Clip Lanczos support to each rectangle so adjoining islands cannot bleed.
    for x,y,w,h in boxes:
        tile = canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
        img.paste(tile,(x,y))
    img = img.quantize(colors=256,dither=Image.NONE).convert('RGB')
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#3a2a20',hair='#2a1c22',
                     brow_tilt=.1,brow_weight=1.5,smile=.3,lash=1.2,contrast=1.,
                     hairline=.13,fringe=0,eye_open=.95)
    for p in layout['islands']:
        if p['uv']=='tube' and not p['shares']:
            x,y,w,h = p['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    # Preserve one bright crystal reflection and the tiny inset circlet stone.
    img.putpixel((174,91),(249,252,246))
    img.putpixel((208,95),(164,200,190))
    img = sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()



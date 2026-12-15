"""Repaint the desert child's UV atlas from the two-view projection."""
import json
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
S = 4
SKIN = '#b5764a'
TAU = np.pi * 2


def material(fn, w, h, colour, **params):
    layer = Image.new('RGB', (S*w, S*h))
    on_canvas(fn, 0, 0, w, h, colour, layer, big=S, **params)
    return np.asarray(layer, dtype=float)


def paint():
    base = Image.open(ROOT / 'texture_base.png').convert('RGB')
    projection = Image.open(ROOT / 'texture_projected.png').convert('RGB')
    coverage = Image.open(ROOT / 'texture_projected_mask.png').convert('L')
    canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)
    layout = json.loads((ROOT / 'islands.json').read_text())
    for i, island in enumerate(layout['islands']):
        name = island['part']
        if island['shares'] or name in ('head', 'mouth', 'hair', 'neck'):
            continue
        x, y, w, h = island['rect']
        box = (x, y, x+w, y+h)
        size = (S*w, S*h)
        yy, xx = np.indices(size[::-1])
        u, v = (xx+.5)/size[0], (yy+.5)/size[1]
        col = island['color']
        ref = np.asarray(projection.crop(box).resize(size, Image.BILINEAR), float)
        mask = np.asarray(coverage.crop(box).resize(size, Image.BILINEAR), float)/255
        red, green, blue = ref.transpose(2, 0, 1)
        # Reject background, skin on cloth, and dark horizontal stretches from hidden surfaces.
        wool = name.startswith('cowl')
        linen = name in ('torso', 'hips', 'skirt')
        if wool or linen:
            widths = [w//2, w-w//2] if island['uv']=='frontback' else [w]
            panels = [material(folds, pw, h, col, n=5, direction=65 if wool else 82,
                               spread=32, seed=13+i+j*19, strength=1.7, drop=.27)
                      for j, pw in enumerate(widths)]
            rgb = np.concatenate(panels, axis=1)
            yarn = material(weave, w, h, col, cell=2.7, round_=0, seed=i)
            rgb += .27*(yarn-yarn.mean(axis=1, keepdims=True))
            valid = ((red>1.95*green)&(red>2.1*blue)) if wool else ((green>.72*red)&(blue>.47*red)&(red>70))
            panel_u = (u*len(widths)) % 1
            edge = np.minimum(panel_u, 1-panel_u)
            trust = .23+.77*np.clip(edge/.16,0,1)
            if name=='skirt':
                # Cord tails were projected onto the garment as well as their own mesh.
                trust *= .28+.72*np.clip((v-.31)*5,0,1)
            weight = .77*mask*valid*trust
            rgb = rgb*(1-weight[...,None])+ref*weight[...,None]
            if linen:
                rgb *= np.array([.98,.93,.87])
            if name=='torso':
                rgb *= (.66+.18*v-.15*np.exp(-(edge/.22)**2))[...,None]
            if name=='skirt':
                rgb *= (1-.21*np.exp(-(v/.19)**2)-.08*np.exp(-(edge/.14)**2))[...,None]
            if name=='cowl_hood':
                rgb *= (1.17-.30*v)[...,None]
                hollow = np.exp(-((u-.25)/.16)**4-((v-.65)/.36)**4)
                rgb *= (1-.57*hollow)[...,None]
            if name=='cowl_cape':
                # The cape hem dips at the middle of each panel.
                hem = .66+.32*(1-np.abs(2*((u*2)%1)-1))
                wear = np.exp(-((v-hem)/.027)**2)*(.5+.5*np.sin(xx*.51+np.sin(xx*.13)))
                rgb += wear[...,None]*[20,12,8]
            if name=='skirt':
                # Continue the cord across the linen where the skirt meets the belt mesh.
                cord = material(weave,w,h,'#765033',cell=3,seed=4)
                cord *= (.85+.16*np.sin(TAU*(u*29+v*7)))[...,None]
                belt = np.clip((.036-np.abs(v-.058))*h,0,1)
                rgb = rgb*(1-belt[...,None])+cord*belt[...,None]
                rgb *= (1-.32*np.exp(-(v/.26)**2)*np.exp(-(edge/.22)**2))[...,None]
                dust = v**5*(.15+.12*np.sin(19*u+2*v)**2)
                rgb = rgb*(1-dust[...,None])+np.array([140,105,70])*dust[...,None]
        elif name=='belt_cord':
            rgb = material(weave,w,h,col,cell=3,seed=21)
            # Individual hemp fibres separate below the knots at the ends.
            fibres = np.sin(TAU*u*19+.6*np.sin(8*v))
            rgb *= (1+.27*fibres*np.clip((v-.45)*26,0,1)*(v<.5))[...,None]
            phase = np.where(v>.5, u*9+v*1.7, v*8+2*u)
            twist = .83+.19*np.sin(TAU*phase)
            knot = np.exp(-((v-.42)/.045)**2)
            rgb *= (twist-.19*knot+.12*np.exp(-((v-.38)/.025)**2))[...,None]
        else:
            light = .74+.25*np.sin(np.pi*u)**2
            light += .05*np.cos(4*v-1)
            if name.startswith('uparm'):
                light -= .2*np.exp(-((v-.2)/.35)**2)
            if name.startswith(('shin','forearm')):
                light += .10*np.exp(-((v-.11)/.12)**2)-.07*np.exp(-((v-.26)/.08)**2)
            rgb = np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.15,1.35]
            weight = .6*mask*(green>.44*red)*(green<.73*red)*(red>77)
            rgb = rgb*(1-weight[...,None])+ref*weight[...,None]
            if name.startswith(('shin','thigh')):
                under_hem = (1-v if name.startswith('shin') else v)
                rgb *= (1-.23*under_hem**3)[...,None]
            if name.startswith(('forearm','uparm')):
                rgb *= (.73+.17*v)[...,None]
            if name.startswith('hand'):
                for finger in (.34,.51,.68):
                    crease = np.exp(-((u-finger-.055*(1-v))/.028)**2)*np.clip((v-.55)*4,0,1)
                    rgb *= (1-.47*crease)[...,None]
                rgb += 11*np.exp(-((v-.58)/.09)**2)[...,None]
            if name.startswith(('foot','shin')):
                hide = material(leather,w,h,'#634127',seed=9)
                if name.startswith('foot'):
                    toe = u-.23-.16*(v-.55)
                    ankle = u-.74+.17*(v-.35)
                    strap = (abs(toe)<.076)|(abs(ankle)<.075)|(v>.83)
                    hide *= (1+.22*(abs(toe+.055)<.018)-.25*(v>.93))[...,None]
                else:
                    strap = (v>.90)
                rgb = np.where(strap[...,None],hide,rgb)
        if island['uv']=='tube':
            seam = (rgb[:,:S].mean(1)+rgb[:,-S:].mean(1))/2
            rgb[:,:S] = rgb[:,-S:] = seam[:,None,:]
        canvas.paste(Image.fromarray(np.uint8(np.clip(rgb,0,255))), (S*x,S*y))
    img = canvas.resize(base.size, Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    marks = next(i['face_marks'] for i in layout['islands'] if i['part'] == 'head')
    marks['style'] = 'anime'
    # Reproduce the parting used when the original hair texture was painted.
    next(i for i in layout['islands'] if i['part'] == 'hair')['parting_u'] = .61
    for eye in ('eye_on_image_left', 'eye_on_image_right'):
        x, y, w, h = marks[eye]
        # Keep the gaze centred. A tall iris behind a lowered lid leaves
        # the sclera visible at the corners and keeps the pupil shaded.
        marks[eye] = [x + 1.5, y - .25, w - 3, h + 1.5]
    marks['brow'][1] -= 1
    x, y, w, h = marks['mouth_box']
    marks['mouth_box'] = [x + w*.15, y + h*.15, w*.70, h*.70]
    with TemporaryDirectory(dir=ROOT) as paint_dir:
        (Path(paint_dir) / 'islands.json').write_text(json.dumps(layout))
        img = paint_head(paint_dir, img, skin=SKIN, iris='#3a2418', hair='#2a2020',
                         brow='#352117', brow_weight=1.28, brow_tilt=.18, eye_open=.87,
                         lash=.92, socket_depth=.25, contrast=.57, blush=.10,
                         sclera='#eee1c8', iris_sheen=.02, eye_glint='#cfaf89',
                         lips='#814732', smile=.08, hairline=.15, fringe=5)
    img = sync_mouth_frames(str(ROOT),img)
    img.save(ROOT / 'texture.png')


if __name__=='__main__':
    paint()

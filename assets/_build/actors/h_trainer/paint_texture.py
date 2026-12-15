"""Paint the trainer's 256 x 128 atlas. Run with Python, Pillow and NumPy."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, strands, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / 'islands.json').read_text())
islands = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
SKIN, HAIR = '#c99470', '#3a2418'
CREAM, GREEN, SLATE = '#d8d0b8', '#3a7a4a', '#4a4a6a'
base = Image.open(ROOT / 'texture_base.png').convert('RGB')
sheet = base.resize(tuple(n*S for n in base.size), Image.NEAREST)


class Panel:
    """Draw at native texel coordinates on an isolated supersampled island."""
    def __init__(self, name):
        self.x, self.y, self.w, self.h = islands[name]['rect']
        self.im = Image.new('RGB', (self.w*S, self.h*S))
        self.draw = ImageDraw.Draw(self.im)

    def coat(self, fn, color, box=None, **kw):
        x, y, w, h = box or (0, 0, self.w, self.h)
        on_canvas(fn, x, y, w, h, color, self.im, big=S, **kw)

    def line(self, points, color, width=1):
        self.draw.line([(round(x*S), round(y*S)) for x, y in points],
                       fill=color, width=max(1,round(width*S)), joint='curve')

    def seam(self, points, shadow, light):
        self.line(points, shadow, 1.25)
        self.line([(x,y-.7) for x,y in points], light, .55)

    def buckle(self, x, y, w, h):
        self.coat(metal, '#d7bc84', (x,y,w,h))
        self.line([(x+w-.5,y),(x+w-.5,y+h),(x,y+h)], '#433228', .7)
        self.line([(x+.7,y+1),(x+w-1,y+1)], '#f2dbab', .8)
        self.line([(x+1,y+h*.55),(x+w-1,y+h*.55)], '#564230', 1)

    def finish(self):
        sheet.paste(self.im, (self.x*S,self.y*S))


def shirt_or_vest(name, color):
    p = Panel(name)
    mid = p.w//2
    for i, (x,w) in enumerate([(0,mid),(mid,p.w-mid)]):
        p.coat(folds,color,(x,0,w,p.h),seed=31+i, n=5,
               direction=65+25*i, strength=1.55)
    if name == 'torso':
        for cx,depth in [(13.5,5.7),(41,3.4)]:
            arc = [(cx+8*np.cos(t), depth*np.sin(t)-.8) for t in np.linspace(0,np.pi,25)]
            p.line(arc,'#897e6e',3)
            p.line([(x,y-.9) for x,y in arc],'#e2dac5',2.5)
        p.seam([(0,44),(14,45),(41,44.5),(55,44)],'#867e72','#c3bba6')
    else:
        for x in (0,30):
            for y in (7,15,23):
                p.seam([(x,y),(x+8,y+2),(x+15,y+3),(x+23,y+2),(x+29,y)],
                       '#315d40','#57845a')
        p.coat(folds,'#305739',(0,30,60,4),direction=0,n=2)
        p.line([(15,0),(15,33)],'#213a30',2.8)
        p.line([(15,0),(15,33)],'#92977c',.8)
        for y in range(4,33,2):
            p.line([(14.6,y),(15.5,y+.5)],'#c4bda1',.6)
        p.buckle(14,3,3,4)
        for x in (3,19):
            edge=[(x,21),(x+8,20),(x+7.5,23),(x+4,24),(x+.4,24)]
            p.draw.polygon([(a*S,b*S) for a,b in edge],fill='#557e50')
            p.seam(edge[1:],'#233f30','#75916b')
            p.line([(x+1,24),(x+1.5,28),(x+7,27)],'#31543d',.8)
        for x,s in [(36,-1),(54,1)]:
            strap=[(x,0),(x-s,7),(x+2*s,19),(x+2.6*s,31)]
            p.line(strap,'#293e30',4.8)
            p.line(strap,'#77583d',3.1)
            p.line([(a-.9,b) for a,b in strap],'#aa8961',.65)
    p.finish()


def pack():
    p=Panel('backpack')
    p.coat(leather,'#8a5a3a',seed=15,round_=.1)
    # The four-sided tube's last facet faces away from the wearer's back.
    p.coat(leather,'#a4774e',(52,1,18,34),seed=5)
    p.coat(folds,'#a87952',(54,20,14,12),n=2,seed=5,round_=.24)
    p.seam([(54,21),(54.5,30),(56,32),(66,32),(68,30),(68,21)],'#543723','#ce9c6c')
    p.seam([(54,22),(61,23),(68,22)],'#513825','#d7aa79')
    p.coat(leather,'#af8055',(52,2,18,14),seed=13)
    p.seam([(52,12),(54,15),(61,16.5),(68,15),(70,12)],'#4e3426','#d2a576')
    for x in (55,64):
        p.line([(x+1.5,12),(x+1.5,20)],'#5c402c',2.8)
        p.buckle(x,15,4,3)
    for x in (17,35,52):
        p.seam([(x,5),(x+.4,33)],'#513626','#ae815c')
    # A coiled cord hangs on the side beside the flap.
    for i in range(3):
        p.line([(45+(4-i*.85)*np.cos(t),12+i*.8+(5-i)*np.sin(t))
                for t in np.linspace(0,2*np.pi,48)],'#593d29',1.6)
        p.line([(45+(4-i*.85)*np.cos(t),11.5+i*.8+(5-i)*np.sin(t))
                for t in np.linspace(.12,5.6,40)],'#cba272',.7)
    p.line([(48,12),(49,17),(48,20)],'#c39967',1.1)
    p.finish()


def cap():
    p=Panel('hat')
    p.coat(folds,'#d89a30',seed=25,n=4,strength=.65,round_=.24,drop=.28)
    # The crown converges in eight UV triangles along the top of the strip.
    for i in range(8):
        x=.5+6*i
        if i%2==0:
            p.seam([(x+3,.4),(x+.5,2.7),(x+.35,19)],'#8b632b','#c6974c')
        p.line([(x+1.9,.65),(x+4,.65)],'#e1b960',1.5)
    p.coat(folds,'#a67530',(0,20,49,6),seed=2,n=2,direction=0)
    p.seam([(0,20.5),(49,20.5)],'#74502a','#cf9b4d')
    p.finish()
    p=Panel('hat_peak')
    p.coat(leather,'#ae7d34',seed=7)
    rim=[(.5,.5),(4.5,6.7),(10,9.3),(15.5,6.7),(19.5,.5)]
    p.seam(rim,'#684a2c','#e3c07e')
    for a,b in zip(rim,rim[1:]):
        for t in (.15,.53,.86):
            x,y=np.array(a)*(1-t)+np.array(b)*t
            p.line([(x,y-.9),(x+.5,y-.8)],'#e7c98f',.65)
    p.finish()


def belt():
    p=Panel('belt')
    p.coat(leather,'#4a3a2a',seed=8)
    for x,w in [(0,5),(5,6),(11,5)]:
        p.coat(leather,'#5d8981',(x,0,w,17),seed=7,round_=.26)
        p.line([(x,8),(x+w-.25,8)],'#bfc3a4',1.7)
        p.line([(x,9.7),(x+w-.25,9.7)],'#304541',1.1)
    p.buckle(6,20,4,9)
    p.finish()


def trousers():
    p=Panel('hips')
    p.coat(folds,SLATE,seed=9,n=5)
    for x,s in [(13,-1),(33,1)]:
        p.seam([(x,3),(x+s,7),(x+4*s,11),(x+6*s,12)],'#29293b','#787589')
    p.seam([(24,3),(24,12),(22,15)],'#303044','#6d6c80')
    p.finish()
    p=Panel('thigh_L')
    p.coat(folds,SLATE,seed=17,n=5,direction=66)
    p.seam([(11,0),(10.5,13),(10,30)],'#393748','#676679')
    p.coat(folds,'#63627a',(0,30,50,5),seed=23,n=2,direction=8)
    p.seam([(0,30),(50,30)],'#302f40','#848293')
    p.finish()


def limbs():
    for name, seed in [('uparm_L', 41), ('forearm_L', 58)]:
        p = Panel(name)
        p.coat(folds, CREAM, seed=seed, n=2, direction=84, spread=10,
               strength=1.1, round_=.26, drop=.08)
        if name == 'forearm_L':
            for x in range(1, p.w - 1, 2):
                cuff_color = p.im.getpixel((x*S, (p.h-1)*S))
                groove = tuple(round(channel * .81) for channel in cuff_color)
                p.line([(x, p.h-1), (x, p.h)], groove, .85)
        p.finish()

    for name in ('shin_L','hand_L','tail_L','tail_R'):
        p=Panel(name)
        v,u=np.mgrid[0:p.h*S,0:p.w*S]
        u=u/(p.w*S-1)
        v=v/(p.h*S-1)
        if name.startswith('tail'):
            phase=u+(.075 if name=='tail_L' else -.075)*np.sin(np.pi*v)
            light=(.72+.42*np.exp(-((v-.32)/.23)**2)-.27*v
                   +.13*np.cos(2*np.pi*phase*6)+.08*np.sin(2*np.pi*phase*11))
            rgb=np.array(ImageColor.getrgb(HAIR))*light[:,:,None]
        else:
            light=.64+.35*np.sin(np.pi*u)**1.4
            light+=.1*np.exp(-((v-.24)/.13)**2)-.15*np.exp(-(v/.1)**2)
            rgb=np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.32,1.7]
        p.im.paste(Image.fromarray(rgb.clip(0,255).astype('uint8')))
        if name=='shin_L':
            p.coat(weave,'#57827a',(0,24,31,11),cell=3)
            p.coat(folds,'#d3c8aa',(0,26,31,2),direction=0,n=2)
            p.coat(folds,'#c9bea5',(0,30,31,2),direction=0,n=2)
        if name=='hand_L':
            for x,end in [(3.1,18),(5.6,19),(8.3,18.3)]:
                p.line([(x,10.8),(x+.45,14),(x+.1,end)],'#895f49',.8)
                p.line([(x+.75,10),(x+1.8,10.3)],'#dbad86',1)
                p.line([(x+.85,end-1),(x+1.7,end-1.1)],'#d3a384',.75)
        p.finish()


def shoes():
    p=Panel('foot_L')
    p.coat(leather,'#d06a30',seed=4)
    p.seam([(1,6),(6,5.2),(10,6.5),(15,6.8),(18,4),(24,3)],'#874c34','#dc9760')
    p.coat(leather,'#d7d2c1',(0,8,26,3),seed=8,round_=.16)
    p.line([(0,10.6),(26,10.6)],'#847e72',1)
    for x,y in [(7,4),(10,3.2),(13,2.4)]:
        p.line([(x,y),(x+2.5,y+1.4)],'#874e37',2)
        p.line([(x,y-.3),(x+2.5,y+1)],'#e5dfca',1.2)
    p.finish()


shirt_or_vest('torso',CREAM)
shirt_or_vest('vest',GREEN)
pack()
cap()
belt()
trousers()
limbs()
shoes()

# Downsample each island with its own edge extension to prevent colour bleeding
# between adjacent rectangles, then quantise the assembled sheet in one palette.
atlas=base.copy()
for part in islands.values():
    x,y,w,h=part['rect']
    tile=sheet.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
    if part['uv']=='tube' and part['part']!='belt':
        tile.paste(tile.crop((0,0,1,h)),(w-1,0))
    atlas.paste(tile,(x,y))
# Keep the trainer's original median-cut palette stable across island edits.
palette = np.frombuffer(bytes.fromhex(
    'eee8d0e8e1c9e4ddc6e1d9c3ded7bfdcd3bcd9d1b9d5cdb6d3cab2cdc7afcdc4accbc1a9c8c0a8c7bda6c5bba5c4baa3'
    'd7b56dc2b8a1c1b79fbfb59ebdb49cbcb29bbbb099b9af97b8ad96b1ae97d5a07cdda137d59830b6ac95b5ab93c59e77'
    'b4aa93b3a992b2a891b2a790b0a68fafa58eaea38cada28baca18aaba089aa9f88a99e87a89c86a79c86a69a84a49984'
    'a49881a19780a0957fca9470c99470d09431a3947ccc913eca8f2ac78f53c38f68a891709c927c9b907b9a8e79988d78'
    '728d7bbd8966b9864ec48a2abe8629c47e2cb78144b38151b47e28af8146ad7e42ad7c47a9794bae7926a77650a47150'
    'a87527a57224968b7694887391877590846d8d836f8b806d897e6b9a764b9d72419c6f4c9f6f2b877c68847a68827764'
    '81735eaa6b3d9a6a3896694695682b9e643f93623db259289855318f673e8d633890603f8d612c8e5d3d8c5b3a8a5939'
    '85603d835b3888593984583386573885563783563784553680562a8354368254358153358153348052347f52327f5133'
    '7e50326085756978694b7e5e507368786c5961695d4a6c5d49665a3c804e397849397045346e42366a4132693e366642'
    '30663d79593e785536625e655c585e455e525555663a60473f574d31613d2f61392f5e3a2d5d372e5a372c5735295633'
    '7c51337c4f327b4e31795027794d30784c2f774b2e764a2e744c2c74492d73482c71472b5a525452516a694a2d4e4f72'
    '4d4d6f4c4c6e4b4b6c4a4a6a4d4c5d49496648486749485d444958304e39285230294a2f264f2e244a2c7645286d4429'
    '674427663f254a465746456356402f52381f45446144436043425d42415b43332a41405b403f593f3e583f404d3e3d56'
    '3d3c563d3c523c3b533b3a513c3a4d3e2e213d25193a37473a24183a24173a231828442d343a4339374c2243291f3c26'
    '38364b37354936354936344936344630333f343245333143333042323043322f41322e37302d3e2f2c3c2b2c3636271a'
    '372317352115321f152c29382e221c28253123202a2d1c1329191122181722150e20140d1c120c190f0a150d08000000'
), dtype=np.uint8).reshape(-1, 3)
colors, inverse = np.unique(np.asarray(atlas).reshape(-1, 3), axis=0, return_inverse=True)
distances = ((colors[:, None].astype(np.int32) - palette) ** 2).sum(axis=2)
mapped = palette[distances.argmin(axis=1)]
# Median-cut can pick either swatch at equal distance. Preserve its original
# choices for these RGB triples (three colour bytes and one swatch index).
ties = bytes.fromhex(
    '1b100bfd21140efb265235ba2c5b359d2c5b369d2d2b3af32e5f389b2e6842902f5a3b9d2f5f389b30593c9d323042e9'
    '3371488c373448e3373449e33c3a52d33d3d56d03e3c54d13f3d57cf413f5acc41415bcb41415ccb42405dcb43415cc9'
    '444463c6454562c647625695496f65874a4968b54c6e648762452ec0694126c16a4128c06a4228c06e4e2dae734a31a9'
    '75492ea9754a2da9754c30a7774a2ea77a4d31a47a4e30a47d5033a07d5132a07f51327f8053337d8053347d8254367a'
    '8355357a8454347a8454357984563776845638768457377689583772895839728959397289593a72895a3972895a3a72'
    '895a3b72895b3a728c633d6a8e836d568f8572569164286c9186715493897854948b7b52965a3c6d96694f63968b7952'
    '968c7852968d7752978e7c3f9790823d988e7a3f9990803d9a6d47639a6e46639c6b205c9d9585329e937e3ca1754b59'
    'a49a8230b1a69024b2a79123b4ab9320b7ac961db7ad951dc0b9a511c2b9a311c3baa111ccc2ab0bcdc8b709cec5ae0a'
    'cfc5ae0ad0c8b109d1c7b009'
)
tie_index = {tuple(row[:3]): row[3] for row in np.frombuffer(ties, np.uint8).reshape(-1, 4)}
for i, color in enumerate(colors):
    index = tie_index.get(tuple(color))
    if index is not None:
        mapped[i] = palette[index]
atlas = Image.fromarray(mapped[inverse].reshape(atlas.height, atlas.width, 3))
atlas=paint_head(ROOT,atlas,skin=SKIN,iris='#4a2a14',hair=HAIR,brow_tilt=-.3,
                 smile=1,grin=.3,blush=.4,lash=1.,contrast=1.,hairline=.14,fringe=5)
# Retain this trainer's original off-centre hair parting.
x, y, w, h = islands['hair']['rect']
atlas.paste(strands(w, h, HAIR, parting_u=.39), (x, y))
nx,ny=islands['head']['face_marks']['nose']
for dx,dy,shade in [(-9,-3,.21),(-7,-4,.30),(-5,-2,.23),(-2,-4,.18),
                    (2,-3,.19),(5,-4,.28),(8,-2,.24),(10,-4,.20)]:
    xy=(nx+dx,ny+dy)
    atlas.putpixel(xy,tuple(round(c*(1-shade)) for c in atlas.getpixel(xy)))
atlas=sync_mouth_frames(ROOT,atlas)
atlas.save(ROOT/'texture.png')
print('Painted the smiling freckled face, twin tails and mustard cap.')
print('Finished the quilted vest, rucksack, capsule pouches, shorts and trainers.')
print('The miniature buckle and cuff details have the least texel space.')

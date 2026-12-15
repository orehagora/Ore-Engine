"""Repaint the s_punk atlas from the kit materials and the actor's UV layout."""
import json
import sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageColor, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands']}
SKIN, RED, BLACK = '#c99470', '#8a2a2a', '#2a2a2e'
JEANS, BOOT, GREEN = '#26262c', '#242329', '#2a6a3a'
base = Image.open(ROOT / 'texture_base.png').convert('RGB')
S = 4
atlas = base.resize((base.width*S, base.height*S), Image.NEAREST)
rng = np.random.default_rng(93)


def skin(w, h):
    v, u = np.mgrid[:h*S, :w*S]
    u, v = (u+.5)/(w*S), (v+.5)/(h*S)
    light = .68 + .31*np.sin(np.pi*u)**1.4 - .10*v
    light += .08*np.exp(-((u-.36-.12*v)/.16)**2-((v-.32)/.42)**2)
    col = np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.32,1.7]
    return Image.fromarray(np.uint8(col))


def material(fn,w,h,color,**kw):
    surface = Image.new('RGB',(w*S,h*S))
    return on_canvas(fn,0,0,w,h,color,surface,big=S,**kw)


class Panel:
    def __init__(self, name, fn, color=None, **kw):
        self.x,self.y,w,h = parts[name]['rect']
        self.im = skin(w,h) if fn is skin else material(fn,w,h,color,**kw)
        self.d = ImageDraw.Draw(self.im)

    def line(self, pts, color, width=1):
        self.d.line([(round(x*S),round(y*S)) for x,y in pts],color,
                    width=max(1,round(width*S)),joint='curve')

    def polygon(self, pts, color):
        self.d.polygon([(round(x*S),round(y*S)) for x,y in pts],color)

    def ellipse(self, box, color, outline=None):
        self.d.ellipse([round(k*S) for k in box],color,outline,width=S)

    def layer(self, image, pts):
        mask = Image.new('L',self.im.size)
        ImageDraw.Draw(mask).polygon([(round(x*S),round(y*S)) for x,y in pts],255)
        self.im.paste(image,(0,0),mask)

    def stud(self,x,y):
        self.polygon([(x,y-1.4),(x+1.5,y),(x,y+1.5),(x-1.5,y)],'#16171c')
        self.polygon([(x,y-1.1),(x+1,y),(x,y+.8),(x-1,y)],'#7a7d7e')
        self.line([(x-.55,y-.35),(x,y-.8)],'#e3dbca',.8)

    def finish(self,tube=False):
        if tube:
            self.im.paste(self.im.crop((0,0,S,self.im.height)),(self.im.width-S,0))
        atlas.paste(self.im,(S*self.x,S*self.y))


t = Panel('torso',folds,BLACK,n=5,seed=17)
for i,w in [(0,48),(48,47)]:
    t.im.paste(material(folds,w,56,BLACK,n=6,seed=10+i,strength=1.6),(i*S,0))
shirt = [(14,0),(32,0),(29,20),(30,39),(33,56),(14,56),(17,39),(18,21)]
t.layer(material(folds,95,56,RED,n=6,seed=2),shirt)
neckline = [(15,0),(32,0),(30,5),(27,6),(26,8),(24,7),(22,9),(19,6),(17,6)]
t.layer(skin(95,56),neckline)
t.line(neckline[2:], '#431e20',.9)
# A broken, screen-printed lightning flash.
bolt = [(27,14),(20,23),(24,23),(21,30),(29,20),(25,20)]
t.polygon(bolt,'#b0a997')
t.line([(21,22),(27,21)],'#762726',.7)
for edge,sign in [(shirt[:1]+shirt[7:6:-1]+[shirt[6],shirt[5]],-1),
                  (shirt[1:5],1)]:
    t.line(edge,'#111217',1.8)
    for a,b in zip(edge,edge[1:]):
        for yy in range(5,55,6):
            if a[1]<=yy<b[1]:
                x=a[0]+(b[0]-a[0])*(yy-a[1])/(b[1]-a[1])
                t.stud(x+2*sign,yy)
for x in [5,9,13,34,38,42]:
    t.stud(x,8-abs(x-24)*.07)
for x,y in [(8,19),(34,28)]:
    t.line([(x,y+2),(x+5,y),(x+5,y+1),(x+.7,y+3),(x,y+2)],'#a2a39d',.8)
for x,y,color in [(6,28,'#595747'),(34,15,'#704643')]:
    t.polygon([(x,y),(x+6,y-1),(x+7,y+4),(x+1,y+5)],color)
    t.line([(x+2,y+3),(x+4,y),(x+5,y+2)],'#b0a18a',.75)
for x in [7,34]:
    t.line([(x,44),(x+5,41)],'#101015',2)
    t.line([(x,43),(x+5,40)],'#57545a',.7)
t.line([(49,11),(61,13),(71,15),(83,13),(94,11)],'#646167',.8)
for x in range(52,94,5): t.stud(x,10+.14*(21-abs(x-71)))
t.ellipse((58,18,84,41),'#26292a','#676257')
t.ellipse((60,20,82,39),'#503838','#a19375')
t.polygon([(75,21),(64,30),(70,30),(66,37),(79,27),(72,28)],'#c2b59a')
t.line([(59,49),(70,51),(84,50)],'#514e51',.8)
t.finish()

c=Panel('collar',leather,BLACK,seed=9)
c.line([(0,19),(7,20),(12,24),(18,20),(24,19)],'#68636a',1.2)
for x in range(2,24,4): c.stud(x,17+(1-abs(x-12)/12)*4)
c.finish(True)

a=Panel('uparm_L',skin)
hem=[(x,17+.6*np.sin(2*x)+.35*np.cos(x)) for x in range(35)]
a.layer(material(folds,34,35,RED,n=3,seed=3,direction=67),[(0,0),(34,0)]+hem[::-1])
a.line(hem,'#502426',.7)
a.finish(True)
a=Panel('forearm_L',skin)
# Warm shadow at the elbow blends the two separately mapped limb pieces.
fore=np.asarray(a.im).astype(float)
falloff=np.exp(-np.arange(a.im.height)[:,None,None]/(S*4))
a.im=Image.fromarray(np.uint8(fore*(1-falloff*np.array([.10,.13,.17]))))
a.d=ImageDraw.Draw(a.im)
a.layer(material(leather,30,28,BOOT,seed=4),[(0,25),(30,25),(30,28),(0,28)])
for x in range(2,30,5): a.stud(x,26.3)
a.finish(True)
a=Panel('hand_L',skin)
for x in (3,6,9,12):
    a.line([(x,13),(x+.6,14)],'#a16c54',1)
    a.line([(x+.7,16),(x,20),(x-.5,24)],'#764937',.65)
    a.line([(x+1,20),(x+1,21.3)],'#cf9779',1)
a.finish()

p=Panel('hips',folds,JEANS,n=4,seed=5)
p.layer(material(leather,55,31,BOOT,seed=8),[(0,2),(55,2),(55,11),(0,11)])
for x in range(2,55,5): p.stud(x,7)
p.line([(23,4),(32,4),(32,9),(23,9),(23,4)],'#b9b7ab',1.4)
p.line([(27,12),(27,20),(24,24)],'#565158',.8)
p.finish(True)
p=Panel('thigh_L',folds,JEANS,n=6,direction=65,strength=1.7,seed=19)
for pocket in [[(1,2),(8,3),(8,9),(4,11),(1,9)],
               [(38,3),(46,2),(46,9),(42,11),(38,9),(38,3)]]:
    p.line(pocket,'#555158',.8)
p.line([(9,0),(10,19),(9,46)],'#504d54',.8)
for x,y,w in [(16,38,16),(20,42,10)]:
    rip=[(x,y+1),(x+4,y),(x+w,y-1),(x+w-3,y+1),(x+6,y+3),(x+4,y+2)]
    p.layer(skin(47,47),rip)
    p.line(rip[:3],'#77706c',.7)
    p.line([(x+4,y+1),(x+w-2,y)],'#58525a',.6)
p.finish(True)
p=Panel('shin_L',folds,JEANS,n=4,seed=14)
p.layer(material(leather,46,49,BOOT,seed=6),[(0,19),(46,19),(46,49),(0,49)])
# Shaped heel counter and double-stitched rear shaft seam.
for seam in [[(4,21),(5,36),(9,43),(12,47)],
             [(42,21),(41,36),(37,43),(34,47)]]:
    p.line(seam,'#111116',1.8)
    p.line([(x+.6,y) for x,y in seam],'#504b50',.65)
p.line([(0,44),(5,43),(12,46)],'#61595a',.7)
p.line([(46,44),(41,43),(34,46)],'#61595a',.7)
p.line([(0,20),(46,20)],'#595258',1.2)
for x in (17,29): p.line([(x,21),(x,48)],'#534d50',.8)
for y in range(23,45,5):
    for x in [18,28]: p.ellipse((x-1,y-1,x+1,y+1),'#a6a39c','#45444a')
    for x,z in [(18,28),(28,18)]:
        p.line([(x,y),(z,y+5)],'#131219',1.8)
        p.line([(x,y),(z,y+5)],'#918982',.8)
p.finish(True)
p=Panel('foot_L',leather,BOOT,seed=11)
p.layer(material(metal,30,13,'#555558',seed=3),[(0,4),(8,5),(6,10),(0,10)])
p.line([(1,7),(5,6)],'#b2aba3',.8)
p.polygon([(0,10),(30,9.5),(30,13),(0,13)],'#141419')
p.line([(0,10),(30,9.5)],'#555052',1)
p.finish()

img=atlas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
img=paint_head(ROOT,img,skin=SKIN,iris='#3a3a3a',hair=GREEN,contrast=1.15,
               brow_tilt=.3,smile=.4,hairline=0,fringe=0,brow='#392d28')
# Replace the helper's green temple hair with adjacent shaded temple skin.
for y in range(0,46):
    for x in range(7):
        for col,sample in [(x,7),(54-x,47)]:
            current=np.array(img.getpixel((col,y)))
            if current[1]>current[0]*.84 or (y<36 and x<5):
                img.putpixel((col,y),img.getpixel((sample,y)))
x,y,w,h=parts['hair']['rect']
hair=img.crop((x,y,x+w,y+h))
v,u=np.mgrid[:h,:w]
stubble=.89-.17*v/h-.10*np.sin(np.pi*u/(w-1))**2+rng.normal(0,.025,(h,w))
scalp=Image.fromarray(np.uint8(np.array(ImageColor.getrgb(SKIN))*stubble[:,:,None]**[1,1.25,1.5]))
crest=Image.fromarray(np.uint8((np.abs(u-(w-1)/2)<5)*255))
# Rear spikes share the back seam. Identify their triangular UV footprints.
mesh=json.loads((ROOT/'mesh.json').read_text())
# Extruded faces reuse one triangular swatch on all sides. Their third
# UV is the tip, even where it falls below the roots on the texture.
swatches = {}
for tri in mesh['tris']:
    if all(x<=pt[3]<x+w and y<=pt[4]<y+h for pt in tri):
        uv = tuple((pt[3]-x,pt[4]-y) for pt in tri)
        swatches[uv] = swatches.get(uv,0)+1
hair = np.array(hair)
for uv,count in swatches.items():
    if count<3:
        continue
    (left,root), (right,_), (tip,tip_y) = uv
    mask = Image.new('L',(w,h))
    ImageDraw.Draw(mask).polygon(uv,255)
    mask = mask.filter(ImageFilter.MaxFilter(3))
    inside = np.asarray(mask)>0
    crest.paste(255,(0,0,w,h),mask)
    height = np.clip((v-root)/(tip_y-root),0,1)
    across = (u-tip)/np.maximum(1.3,(right-left)*(1-height)/2)
    grain = .12*np.cos(across*9+.25*height)+.08*np.cos(across*17)
    intensity = .61+.65*height + grain - .13*np.minimum(1,abs(across))
    dye = np.array(ImageColor.getrgb(GREEN))*intensity[:,:,None]
    dye += height[:,:,None]**2*np.array([19,12,3])
    hair[inside] = np.uint8(np.clip(dye[inside],0,255))
hair=Image.fromarray(hair)
scalp.paste(hair,(0,0),crest)
img.paste(scalp,(x,y))
d=ImageDraw.Draw(img)
marks=parts['head']['face_marks']
for side in ['left','right']:
    ex,ey,ew,eh=marks['eye_on_image_'+side]
    d.rounded_rectangle((ex-2,ey-1,ex+ew+1,ey+eh+1),radius=2,fill='#18181c')
    d.line([(ex+2,ey+2),(ex+4,ey)],fill='#c9c7bd')
d.line([(23,33),(27,32),(32,33)],'#222125')
d.line([(0,31),(10,33)],'#27262b')
d.line([(45,33),(54,31)],'#27262b')
img=sync_mouth_frames(ROOT,img)
img.save(ROOT/'texture.png')

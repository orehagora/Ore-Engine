"""Procedural Moba | hand-authored 3D biome kit. Run python tools/pm_districts.py.
All local axes use metres with Y up. Footprints and profiles are editable below.
No view transforms, depth maps or screenshots are consumed by this exporter.
"""
from pathlib import Path
from math import pi,sin,cos
import random,json,hashlib
import numpy as np
from PIL import Image
from pm_asset import Asset

root=Path(__file__).resolve().parents[1]
art=root/'work/procedural-moba/20261216-1414/expansion/art'
out=root/'assets/games/procedural_moba/regions'
rng=random.Random(742)
rand=rng.uniform
kit=Asset()
# Four hand-selected material boundaries per rectified patch. Sides and
# occluded faces use matching material samples from the same reference.
materials={
 'frostleaf':(1,83,203,118,260),'snow':(1,49,159,66,182),'fir':(1,82,246,111,278),'ice':(1,355,63,396,130),
 'spray':(1,344,138,370,154),'pool':(1,399,135,460,177),'shale':(1,190,123,262,229),
 'slate':(1,468,211,519,242),'blue':(1,303,212,312,222),'pebble':(1,29,353,64,372),
 'grass':(2,273,302,340,330),'leaves':(2,1,2,94,67),'fern':(2,166,276,214,315),
 'bark':(2,423,38,483,137),'moss':(2,278,185,305,211),'jade':(2,210,62,234,113),
 'gold':(3,183,28,241,51),'hay':(3,21,226,66,271),'stream':(3,194,235,277,270),
 'stone':(3,413,242,488,297),'trim':(3,500,135,529,154),'dark':(3,119,89,137,115),
 'brick':(3,326,496,389,538),'red':(3,292,450,320,474),'ivy':(3,11,100,59,153),
 'glaze':(4,598,393,680,438),'sea':(4,352,93,407,143),'jadeLight':(4,179,102,191,152),
 'ivory':(4,379,251,461,291),'lily':(4,387,450,417,473),'rush':(4,41,271,77,318),
 'copper':(5,304,146,318,184),'iron':(5,340,68,356,133),'ash':(5,367,334,452,377),
 'hot':(5,476,181,487,189),'lava':(5,6,180,49,208),'basalt':(5,108,36,154,105),
 'teal':(6,239,308,274,324),'bright':(6,348,285,358,303),'brass':(6,338,320,358,335)
}
materials.update({
 'blueFir':(1,34,28,73,71),'cliff':(1,227,135,267,196),'grassIce':(1,328,256,353,282),
 'deep':(1,406,149,453,178),'glow':(1,304,210,311,217),
 'shade':(2,5,2,55,36),'mould':(2,234,143,259,165),
 'grain':(3,246,63,285,90),'currant':(3,408,437,418,450),'cascade':(3,536,351,582,386),
 'quay':(4,599,375,657,412),'lagoon':(4,460,358,490,383),
 'violet':(5,64,84,105,152),'coal':(5,249,107,256,138),'fissure':(5,557,263,581,286),
 'gem':(6,411,299,421,317),'shine':(6,422,286,429,304),
 'bronze':(6,225,329,234,354),'palace':(6,268,259,288,286)})
sources={k:Image.open(art/f'land-{k}.png').convert('RGB') for k in range(1,7)}
# A single image per kit piece is packed from the patches actually used.
models={}
rock=[(-.95,-.38),(-.36,-.91),(.47,-.78),(.98,-.27),(.73,.52),(.18,.89),(-.69,.74)]
cut=[(-1,-.68),(-.79,-1),(.85,-1),(1,-.76),(1,.69),(.72,1),(-.84,1),(-1,.8)]
flute=[(-.92,-.44),(-.57,-.87),(.16,-.99),(.77,-.67),(.98,.04),(.68,.72),(.12,.93),(-.59,.85),(-.94,.31)]
leaf=[(-.96,-.27),(-.41,-.72),(.04,-.9),(.36,-.67),(.96,-.21),(.65,.45),(.22,.87),(-.58,.76)]
def start():
    global geo
    geo=[]
def face(mat,points):
    geo.append((mat,points))
def close(name):
    mats=list(dict.fromkeys(m for m,_ in geo))
    cols=4
    atlas=Image.new('RGB',(64*cols,64*((len(mats)+cols-1)//cols)))
    for i,mat in enumerate(mats):
        k,*box=materials[mat]
        atlas.paste(sources[k].crop(box).resize((64,64),Image.Resampling.LANCZOS),(i%cols*64,i//cols*64))
    verts=[];norm=[];uv=[];idx=[]
    for mat,poly in geo:
        i=mats.index(mat);base=len(verts)
        pts=np.array(poly,float)
        # Face normals are independent so chamfers and broken surfaces catch light.
        n=np.cross(pts[1]-pts[0],pts[2]-pts[0])
        if np.linalg.norm(n)<1e-7:continue
        n/=np.linalg.norm(n)
        if len(poly)==4:coords=[(0,1),(0,0),(1,0),(1,1)]
        else:
            axes=np.argsort(np.ptp(pts,axis=0))[-2:]
            chart=pts[:,axes]
            coords=(chart-chart.min(0))/np.maximum(np.ptp(chart,axis=0),.0001)
        for p,t in zip(pts,coords):
            verts.append(p);norm.append(n)
            uv.append(((i%cols*64+4+56*t[0])/atlas.width,(i//cols*64+4+56*t[1])/atlas.height))
        for j in range(1,len(poly)-1):idx.extend([base,base+j,base+j+1])
    kit.add(name,np.array(verts),np.array(norm),np.array(uv),np.array(idx),atlas)
    models[name]=dict(triangles=len(idx)//3,patches=mats,low=np.min(verts,axis=0).tolist(),high=np.max(verts,axis=0).tolist())

def link(rows,paint):
    face(paint[0],rows[0])
    for i,(a,b) in enumerate(zip(rows,rows[1:])):
        for j in range(len(a)):
            face(paint[min(i,len(paint)-1)],[a[j-1],b[j-1],b[j],a[j]])
    face(paint[-1],rows[-1][::-1])
def loft(x,z,outline,sections,paint,yaw=0):
    rows=[]
    for h,w,d,*offset in sections:
        dx,dz=offset or (0,0)
        rows.append([(x+dx+u*w*cos(yaw)-v*d*sin(yaw),h,z+dz+v*d*cos(yaw)+u*w*sin(yaw)) for u,v in outline])
    link(rows,paint)
def branch(path,mat,profile=rock):
    # Parallel-transport the asymmetric profiles through bends.
    rows=[];basis=np.array([1.,0.,0.])
    pts=np.array([p[:3] for p in path],float)
    for i,p in enumerate(pts):
        t=pts[min(i+1,len(pts)-1)]-pts[max(0,i-1)]
        t/=np.linalg.norm(t)
        if abs(t@basis)>.98:basis=np.array([0.,1.,0.]) if abs(t[1])<.95 else np.array([0.,0.,1.])
        basis-=t*(t@basis);basis/=np.linalg.norm(basis)
        cross=np.cross(basis,t)
        rows.append([p+(u*basis+v*cross)*path[i][3] for u,v in profile])
    link(rows,[mat] if isinstance(mat,str) else mat)
def stone(x,z,h,w,d,mat,cap,angle=0,y=-.28):
    loft(x,z,rock,[(y,w,d),(y+h*.37,w*1.06,d*.94),(y+h*.87,w*.86,d*.77,-w*.09,d*.1),(y+h,w*.58,d*.57,w*.08,d*.11)], [mat,mat,cap,cap],angle)
def bushes(x,z,y,s,mat):
    for j in range(5):
        a=j*2.39
        dx=cos(a)*s;dz=sin(a)*s
        b=(x,y,z);end=(x+dx,y+s*rand(.35,.95),z+dz)
        c=(x+.49*dx,y+s*.76,z+.49*dz)
        left=(c[0]+dz*.24,c[1]-s*.19,c[2]-dx*.24)
        right=(c[0]-dz*.24,c[1]-s*.19,c[2]+dx*.24)
        face(mat,[b,left,c]);face(mat,[left,end,c]);face(mat,[b,c,right]);face(mat,[right,c,end])
def pillar(x,z,h,w,stoneMat,band,tip,base=0):
    rings=[(-.27,1.14),(.1,1.14),(.15,.82),(.69,.71),(.74,.97),(.81,.94),(.84,.52),(.96,.52),(1,.23)]
    loft(x,z,cut,[(base+a*h,b*w,b*w*.91) for a,b in rings],[stoneMat,band,stoneMat,band,stoneMat,band,tip,tip])
def gate(name,body,edge,cap):
    start()
    for s in [-1,1]:
        pillar(2.14*s,0,4.33,.56,body,edge,cap)
        branch([(s*2.65,-.18,.49,.43),(s*2.16,1.85,.32,.23),(s*2.24,3.5,.43,.09)],edge)
        for j in range(3):
            bushes(s*2.26,.64,j*.28,.67,'fern' if name=='arch' else 'rush')
    branch([(-2.21,3.08,0,.38),(-1.8,3.53,0,.33),(-.83,3.89,0,.36),(0,4.12,0,.49),(.83,3.89,0,.36),(1.8,3.53,0,.33),(2.21,3.08,0,.38)],body,cut)
    loft(0,0,cut,[(3.38,.14,.41),(3.94,.41,.57),(4.51,.31,.52),(4.77,.07,.16)],[edge,cap,edge])
    if name=='arch':
        for j in range(6):
            x=j*.63-1.5
            branch([(x,3.93-.19*abs(x),.37,.082),(x-.1,3.42,.43,.065),(x+.08,rand(2.2,3.21),.5,.025)],'ivy')
    close(name)

for name,m,b,t in [('beacon','cliff','slate','glow'),('jade','jade','brass','jadeLight'),('finial','stone','trim','gold'),('brazer','iron','copper','hot')]:
    start();pillar(0,0,2.03,.41,m,b,t)
    loft(0,0,flute,[(1.7,.19,.22),(2.15,.25,.25),(2.56,.045,.07,.09,0)],[t,t])
    close(name)
gate('arch','jade','bark','gold')
gate('seaGate','jade','brass','jadeLight')
for name,base,cap in [('slate','cliff','pebble'),('moss','moss','ivy'),('wall','brick','stone'),('reef','jade','glaze'),('crag','violet','violet')]:
    start()
    for j in range(5):
        h=rand(1,2.37)*(1 if name!='wall' else .68)
        x=(j-2)*.69;z=rand(-.36,.36)
        stone(x,z,h,rand(.55,1.03),rand(.56,1.2),base,cap,j*.47)
        if name=='slate' and j==1:stone(x,z,h*.28,.74,.74,'pebble','frostleaf',j*.47,h*.78-.28)
        if name=='crag' and j%2==1:
            branch([(x-.22,.03,z+.81,.055),(x+.08,h*.48,z+.74,.07),(x-.09,h*.68,z+.61,.047)],'hot')
    close(name)
start()
loft(0,0,rock,[(-.4,.54,.47),(.69,.28,.27),(4.79,.11,.14,.13,.17)],['bark','bark'])
for j in range(5):
    y=.86+j*.81;r=1.87-.29*j
    for i in range(8):
        a=i*pi*.25+j*.52
        dx,dz=cos(a)*r,sin(a)*r
        peak=(.04,y+1.68,0)
        tip=(dx,y+rand(-.21,.19),dz)
        outer=(dx*.62,y+.55,dz*.62)
        l=(dx*.58-dz*.41,y+.2,dz*.58+dx*.41)
        b=(dx*.58+dz*.41,y+.2,dz*.58-dx*.41)
        face('blueFir',[peak,l,tip,b])
        face('fir',[l,tip,(0,y+.21,0)])
        face('fir',[b,tip,(0,y+.21,0)])
        face('frostleaf' if j>2 or i%3==0 else 'blueFir',[peak,outer,l])
        face('blueFir',[peak,b,outer])
close('fir')
for name in ('oak','orchard'):
    start()
    bark='bark' if name=='oak' else 'shale'
    leafA='shade' if name=='oak' else 'ivy'
    branch([(0,-.36,0,.74),(.16,1.23,-.2,.54),(-.3,2.8,.12,.4),(.28,4.18,.19,.27)],bark)
    for i in range(6):
        a=i*2.39
        x=cos(a);z=sin(a)
        branch([(.12,1.61,0,.23),(.81*x,.56,.86*z,.25),(1.5*x,.12,1.5*z,.19),(2.18*x,-.16,1.89*z,.06)],bark)
        branch([(-.18,2.23,0,.28),(.86*x,2.9,z,.23),(1.6*x,3.57,1.6*z,.14)],bark)
        h=3.5+.57*sin(i);w=rand(1.06,1.62)
        loft(x*1.39,z*1.39,leaf,[(h-.38,.63,.62),(h,w,w*.97),(h+.84,w*.73,w*.86),(h+1.29,.52,.48,.23,.04)], [leafA,leafA,'leaves' if name=='oak' else 'lily'],a)
        if name=='orchard':bushes(x*2.12,z*1.91,h,.43,'red')
        else:bushes(x*1.07,z,.03,.92,'fern')
    loft(0,0,leaf,[(3.84,1.36,1.23),(4.92,1.71,1.82),(5.89,.51,.61,.14,.21)],[leafA,'ivy'])
    close(name)
for name,base,cap in [('frost','fir','snow'),('fern','fern','leaves'),('roses','ivy','currant'),('lotus','lily','bright'),('cinders','basalt','hot')]:
    start()
    for j in range(5):
        a=j*2.4
        x=cos(a)*.88;z=sin(a)*.61
        if name=='lotus':
            loft(x,z,leaf,[(-.12,.29,.23),(.035,.45,.41),(.09,.36,.33)],['lily','lily'])
            if j%2:bushes(x,z,.09,.32,cap)
            else:
                for k in range(4):
                    dx=x+k*.11
                    branch([(dx,-.1,z,.036),(dx,.63,z+.12,.041),(dx+rand(-.2,.2),rand(.89,1.3),z,.015)],'rush',leaf[::2])
        elif name=='cinders':
            stone(x,z,.9,.58,.44,base,'ash',a)
            if j%2:loft(x,z,rock,[(0,.28,.15),(.64,.18,.11),(.93,.03,.03,.18,.05)],['lava',cap])
        else:
            bushes(x,z,-.11,rand(.55,.91),base)
            if name=='roses':
                for k in range(3):
                    bushes(x+.25*cos(k*2.1),z+.22*sin(k*2.1),.49,.26,cap)
            elif name=='frost':stone(x,z,.66,.48,.41,'slate','snow',a)
    close(name)
for name,body,edge in [('ruin','jade','glaze'),('vent','iron','copper')]:
    start()
    for x,h in [(-.55,2.5),(.45,3.94)]:
        if name=='ruin':
            pillar(x,x*.72,h,.52,body,edge,'brass')
            bushes(x,.8,0,.85,'rush')
        else:
            loft(x,0,flute,[(-.34,.65,.65),(.84,.48,.44),(.97,.38,.41),(h-.43,.36,.36),(h-.38,.44,.43),(h-.19,.43,.41),(h-.15,.36,.35),(h-.26,.26,.24)], [body,edge,body,edge,body,edge,'dark','dark'])
    if name=='vent':branch([(-.52,1.66,.06,.18),(-.5,1.66,.74,.21),(.57,1.37,.75,.21),(.58,.16,.67,.16)],edge)
    close(name)

# Curved retaining walls and a set of level bridges with segmented coping and
# a recess on the underside. The deck is held at the match floor.
for name,deck,edge,rail in [('spanIce','slate','pebble','ice'),('spanWood','bark','jade','moss'),('spanStone','stone','trim','stone'),('spanJade','ivory','stone','trim'),('spanIron','ash','iron','copper')]:
    start()
    for j in range(-6,6):
        x=j+.5
        w=2.45+max(0,abs(x)-4)*.23
        loft(x,0,cut,[(-.38,.51,w-.26),(.04,.517,w),(.115,.506,w-.03)],[edge,deck,deck])
        for sign in [-1,1]:
            z=sign*(w-.16)
            loft(x,z,cut,[(-.63,.5,.19),(.31,.49,.18),(.47,.47,.16)],[edge,rail,rail])
            if j in [-5,-2,1,4]:
                pillar(x,z,1.1,.286,edge,rail,rail)
            if name=='spanJade':
                loft(x,z*.86,cut,[(.096,.495,.065),(.122,.49,.056),(.14,.48,.042)],['jade','glaze','jade'])
            if name=='spanIron':
                branch([(j,.44,z,.068),(j+.5,.54,z,.083),(j+1,.44,z,.068)],'copper')
    close(name)
start()
for i in range(-3,4):
    x=i*1.12
    stone(x,-.58,rand(3.6,4.94),1.09,1.22,'shale','snow',i*.48)
    if abs(i)>2:
        stone(x,1.13,rand(1.9,3.27),1.13,1.67,'slate','pebble')
        continue
    for j in range(4):
        x0=x-.56+j*.28
        y=3.51+rand(-.07,.12)
        flicker=rand(-.07,.07)
        rows=[(-1.4,y+.12),(.54,y),(.87,y-.15),(1.02+flicker,y-.63),(1.13,.56),(1.56,.16),(2.23,-.01)]
        for k,((z,h),(zz,hh)) in enumerate(zip(rows,rows[1:])):
            face('spray' if k>=4 else ('ice' if j%3 else 'stream'),[(x0,h,z),(x0,hh,zz),(x0+.305,hh,zz),(x0+.305,h,z)])
        stone(x0,1.53,.55,.4,.47,'ice','spray',x0)
        stone(x0+.15,1.93+.33*sin(x0*8),.41,.32,.57,'stream','spray',x0)
close('falls')
start()
# Waterwheel with an open centre, bent iron rims, spokes and separate paddles.
for i in range(14):
    a=2*pi*i/14;b=2*pi*(i+1)/14
    def spoke(r,angle,z):return (r*cos(angle),r*sin(angle),z)
    for z in [-.46,.46]:
        branch([(*spoke(1.77,a,z),.132),(*spoke(1.82,(a+b)*.5,z),.15),(*spoke(1.77,b,z),.132)],'dark',cut)
        if i%2==0:branch([(*spoke(.18,a,z),.145),(*spoke(.91,a,z),.092),(*spoke(1.78,a,z),.15)],'bark',cut)
    branch([(*spoke(1.86,a,-.62),.17),(*spoke(1.9,a,-.49),.23),(*spoke(1.9,a,.49),.23),(*spoke(1.86,a,.62),.17)],['iron','bark','iron'],cut)
branch([(0,0,-1.42,.23),(0,0,-.47,.35),(0,0,.54,.36),(0,0,.88,.19)],['bark','iron','brass'],flute)
close('wheel')
start()
loft(0,0,cut,[(-.34,2.44,1.76),(.7,2.22,1.61),(.91,2.27,1.65),(3.26,2.16,1.52),(3.41,2.44,1.84)],['brick','trim','stone','bark'])
loft(0,0,cut,[(3.26,2.54,2.05),(3.54,2.59,2.11),(5.12,1.91,.17),(5.32,1.84,.09)],['bark','brick','trim'])
for side in [-1,1]:
    for x in (-1.9,-.71,.71,1.9):
        branch([(x,.65,side*1.57,.106),(x,2.35,side*1.57,.128),(x,3.35,side*1.57,.1)],'bark',cut)
    branch([(-2.19,2.79,side*1.6,.09),(2.19,2.79,side*1.6,.09)],'bark',cut)
    for x in [-1.32,1.32]:
        loft(x,side*1.57,cut,[(1.53,.3,.11),(2.3,.3,.1),(2.57,.13,.08)],['gold','bark'])
pillar(-1.3,.48,5.7,.43,'brick','stone','dark')
close('mill')
start()
loft(0,0,cut,[(-.43,2.64,1.64),(.66,2.51,1.56),(.93,2.28,1.46),(2.38,2.32,1.47),(2.62,2.51,1.59),(2.86,2.01,1.22)],['ash','copper','iron','copper','ash'])
for x,h in [(-1.52,5.63),(-.22,6.94),(1.24,6.26)]:
    loft(x,0,flute,[(2.67,.69,.63),(3.05,.66,.64),(3.17,.54,.54),(h-.55,.44,.47),(h-.49,.54,.54),(h-.22,.54,.55),(h-.14,.36,.37),(h-.46,.25,.29)],['coal','copper','coal','copper','coal','copper','dark','dark'])
    branch([(x,3.79,.34,.146),(x,3.79,1.1,.17),(x+.34,3.34,1.71,.17),(x+.34,1.01,1.71,.18),(x+.59,.65,1.98,.18),(x+.59,.03,2.01,.15)],'copper',flute)
    loft(x-.16,1.48,cut,[(1.28,.18,.111),(1.88,.2,.11),(2.12,.18,.12)],['hot','copper'])
close('kiln')
start()
for j in range(-1,2):
    loft(j*1.52,0,cut,[(-.42,.83,.66),(1.74,.76,.39),(1.84,.78,.54),(2.13,.76,.54)],['stone','brass','trim'])
    for dx in [-.42,.42]:
        loft(j*1.52+dx,0,cut,[(2.05,.22,.51),(2.39,.25,.46),(2.56,.19,.37)],['brick','trim'])
close('parapet')
for name,roof in [('sunTower','copper'),('tideTower','teal')]:
    start()
    loft(0,0,flute,[(-.49,1.83,1.85),(.41,1.74,1.75),(.73,1.37,1.37),(3.88,1.23,1.28),(4.19,1.63,1.67),(4.75,1.56,1.58),(4.86,1.86,1.84),(5.36,1.25,1.21),(6.64,.68,.62),(7.61,.15,.12),(7.96,.05,.06)],['brick','brass','stone','brass',roof,'brass',roof,roof,roof,'brass'])
    for i in range(7):
        x=cos(i*2*pi/7);z=sin(i*2*pi/7)
        pillar(x*1.29,z*1.29,3.97,.22,roof,'brass','gold')
    close(name)
# Limestone weir, furrowed terraces and sunken platform. Each can repeat
# independently of the lane length and the quarter-turn at a junction.
start()
for j in range(7):
    x=j*.76-2.28
    stone(x,-.74,rand(1.1,1.55),.89,1.36,'brick','ivy',j*.49)
    for k in range(3):
        u=x-.38+k*.253;dy=rand(-.067,.096);dz=rand(-.18,.18)
        line=[(-1.64,-.13),(-.71,1.03),(.34,1.11),(.59,.93),(.69,.15),(1.17,.02),(1.45,-.14)]
        for m,((z,y),(b,h)) in enumerate(zip(line,line[1:])):
            face('cascade' if m in (2,3,4) else 'stream',[(u,y+dy,z+dz),(u,h+dy,b+dz),(u+.295,h+dy,b+dz),(u+.295,y+dy,z+dz)])
close('weir')
start()
for j in range(4):
    for k in range(12):
        x=k*.34-2+rand(-.08,.08);z=j*.48-.8
        h=rand(.6,.98)
        loft(x,z,leaf[::2],[(-.26,.13,.18),(.39,.21,.15),(h,.112,.12,.085,0),(h+.11,.018,.02,.13,0)],['ivy','grain','grain'])
close('wheat')
start()
for j in range(8):
    x=j*.57-2
    h=rand(3.8,6.8)
    loft(x,rand(-.36,.36),rock,[(-.6,.97,1.25),(.58,.84,1.13),(h*.87,.72,1.02,.26,.05),(h,.54,.65,.12,.15)],['cliff','cliff','pebble','grassIce'])
    bushes(x,.91,0,.81,'frostleaf')
close('escarpment')
start()
loft(0,0,cut,[(-.55,3.32,3.32),(.15,3.24,3.24),(.22,3.01,3.01),(.24,2.83,2.83)],['jade','brass','glaze','quay'])
for i in (-1,1):
    for j in (-1,1):pillar(i*2.95,j*2.95,1.28,.4,'jade','brass','jadeLight')
close('dais')
start()
loft(0,0,flute,[(-.55,3.64,2.62),(.59,3.5,2.55),(.82,3.62,2.59),(2.41,3.24,2.21),(2.57,3.42,2.28),(2.93,3.19,2.14),(2.98,1.62,.88)],['stone','brass','palace','bronze','teal','palace','teal'])
for x in (-2.97,-1.48,0,1.48,2.97):
    for j in (-1,1):pillar(x,2.21*j,2.99,.28,'bronze','brass','bright')
for x in (-2.83,2.83):
    loft(x,0,flute,[(2.75,.84,.88),(4,.71,.68),(4.3,.94,.94),(5.29,.29,.28),(5.84,.06,.05)],['brass','bronze','teal','brass'])
loft(0,0,flute,[(2.83,1.52,1.36),(3.26,1.54,1.37),(3.44,1.65,1.42),(4.12,1.53,1.27),(4.24,1.6,1.36),(4.33,1.51,1.22)],['brass','bronze','teal','brass','palace','palace'])
pillar(0,0,3.55,.54,'palace','bronze','gold',4.31)
close('hall')
start()
for i in range(6):
    a=i*pi/3
    x,z=cos(a)*1.63,sin(a)*1.63
    pillar(x,z,rand(4.6,6.9),.57,'palace','brass','bronze')
    bushes(x*1.42,z*1.42,.14,.66,'currant')
pillar(0,0,8.5,1.17,'palace','bronze','gold')
close('spireCourt')
# The team colour is applied to the pedestal in Ore. The crystal is
# kept in the same damageable scene node and follows its defeat animation.
core=Asset()
kit,core=core,kit
start()
loft(0,0,cut,[(-.16,2.71,2.71),(.22,2.68,2.68),(.31,2.57,2.57),(.49,2.52,2.52),(.54,2.44,2.44),(.79,1.54,1.54),(.93,1.47,1.47)],['stone','bronze','teal','brass','stone','brass','palace'])
for x,z in cut:
    pillar(1.37*x,1.37*z,1.18,.27,'teal','brass','gold',.48)
close('Sanctum')
start()
for j,(x,z) in enumerate(rock):
    u,v=rock[j-1]
    a=(x*.84,3.55,z*.97);b=(u*.84,3.55,v*.97)
    edge=(1.06*x,2.87,1.07*z);other=(1.06*u,2.87,1.07*v)
    face('gem' if j%2 else 'shine',[(.04,6.41,.04),a,b])
    face('shine' if j%3==1 else 'gem',[b,a,edge,other])
    face('gem' if j%2 else 'shine',[other,edge,(0,1.12,0)])
close('Aether')
kit.save(out/'sanctum.glb')
kit,core=core,kit
kit.save(out/'districts.glb')
floor_samples=[(1,125,404,146,424),(2,258,179,291,221),(3,158,422,220,460),(4,383,103,419,124),(5,374,341,422,379),(6,575,126,639,178),(1,402,147,455,177),(3,222,248,276,274)]
for i,(region,*box) in enumerate(floor_samples):
    sources[region].crop(box).save(out/f'soil-{i}.png')
log=dict(sanctum=hashlib.sha256((out/'sanctum.glb').read_bytes()).hexdigest(),floors=floor_samples,models=models,patches=materials,source={i:dict(file=str((art/f'land-{i}.png').relative_to(root)),job=json.loads((art/f'land-{i}.json').read_text())['prompt_id']) for i in sources},sha256=hashlib.sha256((out/'districts.glb').read_bytes()).hexdigest())
(out/'districts.json').write_text(json.dumps(log,indent=2))
print(len(models),'models',sum(x['triangles'] for x in models.values()),'triangles')



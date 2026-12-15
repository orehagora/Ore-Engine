"""Source-view architectural finishes for the compound solo puzzle rooms."""

from math import ceil, sin
from pathlib import Path
from random import Random

from chamber_views import FOLDER, SetMesh, resource


def cladding(c):
    name=c.row["map_id"]; number=int(c.row["order"])
    asset=name+"_court"
    m=SetMesh();rng=Random(number)
    dark=["292e31","333b3e","41484a","242b30"]
    tile=["9d9e97","c6c6ba","b6b9af","939b96"]
    white=["cdcfc3","d2d3c9","b3b7ad","e0ded2"]
    rusty=["725e4c","4c453c","877968","3c3732"]
    if number in (10,12,19,23): dark=["47443e","484e4b","333633","615a4d"]
    if number==29: tile=white
    c.relay["pitch"]={10:0,12:0,13:-8,19:7,21:-6,22:-3,23:-6,25:-2,26:6,29:0,30:-7}[number]
    if number==19:c.relay["yaw"]=10
    if number==29:c.relay["yaw"]=-8
    if number==10:c.relay.update(yaw=-16,pitch=-9)
    if number==12:c.relay.update(yaw=30,pitch=-12)
    if number==13:c.relay.update(yaw=-15,pitch=-10)
    if number==23:c.relay.update(yaw=-21,pitch=-8)
    if number==26:c.relay.update(yaw=-30,pitch=6)
    if number==30:c.relay.update(yaw=-14,pitch=-5)
    c.items[:]=[v for v in c.items if not(v.get("ghost") and v.get("c") in ("#727a7c","#424e53","#b4b9b1","#939a99"))]
    path=FOLDER/(asset+".glb")
    if not path.exists() or path.stat().st_mtime<max(Path(__file__).stat().st_mtime,Path(__file__).with_name("laser_chambers.py").stat().st_mtime):
        # Use each real deck's bounds, including elevated and lower landings. Do
        # not decorate the void as a walkable surface.
        for obj in c.items:
            if obj.get("c")!="#777b77":continue
            x,y,z=obj["p"];w,h,d=obj["s"];top=y+h/2
            if top<-3.5:continue
            nx,nz=ceil(w/1.52),ceil(d/1.65)
            for ix in range(nx):
                for iz in range(nz):
                    px=x-w/2+(ix+.5)*w/nx;pz=z-d/2+(iz+.5)*d/nz
                    black=(number in (19,22,23,25) and int((px+8)/3)%3==1)
                    mat=dark if black or number in (13,26,30) else tile
                    m.box([px,top+.014,pz],[w/nx-.029,.022,d/nz-.033],rng.choice(mat))
        for side in (-1,0,1):
            for col in range(10 if side else 8):
                for j in range(5):
                    u=-9.38+col*1.90 if side else -6.68+col*1.90
                    y=.68+j*1.43
                    light=(number in (12,21,22,23,25,29) and
                           (side==0 and (j>=2 or number==29) or side and (number==29 or (col//3+(1 if side<0 else 0))%3==0)))
                    p=[side*7.4,y,u] if side else [u,y,-10.10]
                    s=[.09,1.395,1.85] if side else [1.85,1.395,.09]
                    m.box(p,s,rng.choice(white if light else dark))
        if number in (10,12,13,19,25,26,30):
            for z in (-7.4,-3.6,.5,4.7):
                for x in (-6,-3.55,-1.1,1.35,3.80,6.25):
                    if rng.random()<.32:continue
                    m.box([x,6.13+rng.uniform(-.08,.08),z],[2.29,.14,3.58],rng.choice(rusty if number in (10,12,26) else dark))
                for x in (-5.5,-.7,4.9):
                    end=[x+rng.uniform(-1.0,1.0),6.47,z-2.50]
                    low=[x+.3,rng.uniform(4.83,5.78),z-1.30]
                    m.rod([x,6.74,z],low,.034,"232627");m.rod(low,end,.034,"232627")
        def dotted(a,b,n):
            for k in range(n+1):
                f=k/n;p=[a[i]+(b[i]-a[i])*f for i in range(3)]
                m.box(p,[.084,.075,.082],"83d9e4")
        def window(x,y,z,w,h):
            m.box([x,y,z],[w+.26,h+.24,.22],"22292b")
            m.box([x,y,z+.14],[w,h,.055],"6a8185")
            for i in range(1,5):
                m.box([x+w*(i/5-.5),y,z+.18],[.045,h,.04],"374447")
            m.box([x,y-.04,z+.18],[w,.05,.04],"475659")
        if number in (10,12):
            for x,z in [(-6,-2),(-5.1,-4.3),(6,-4.1),(5.5,-7.2)]:
                for k in range(5):
                    m.box([x+rng.uniform(-.64,.64),.06+k*.035,z+rng.uniform(-.75,.75)],
                          [rng.uniform(.28,.72),.09,rng.uniform(.25,.67)],rng.choice(rusty),rng.uniform(-1,1))
            for z in (-6.1,-1.6):m.rod([-7.20,5.85,z],[6.4,4.32,z-1.1],.125,"564d42")
            dotted([c.goal[0],c.goal[1]+2,-8.75],[-4.7,c.goal[1]+2,-8.75],25)
            if number==10:
                m.ring([-4.80,.134,-.20],.61,.652,.03,"83d9e4")
                for z in (-3.88,-1.95,.12):
                    m.rod([7.12,6.32,z],[7.12,.18,z-1.75],.16,"756454")
                m.box([3.90,-1.19,-2.75],[6.85,.04,6.43],"526460")
            if number==12:
                window(-3.35,3.83,-9.88,4.6,1.37)
                m.ring([-6.686,3.60,-2.2],.65,.70,.033,"83d9e4",(1,0,0))
                m.ring([3.44,2.19,.94],.64,.69,.032,"ecb65e")
                for j in range(9):
                    m.box([-1.79+j*.40,(j+1)*.205+.012,4.36],[.058,.024,3.93],"d6e5e2")
        if number==13:
            m.box([0,-1.65,-.9],[14.7,.035,9.19],"364a48")
            for _ in range(65):
                m.box([rng.uniform(-7.0,7.0),-1.621,rng.uniform(-5.4,3.63)],
                      [rng.uniform(.12,1.1),.013,.035],rng.choice(["4b5e56","55615a","6c6760"]))
            window(-3.76,2.49,-9.88,4.52,1.5)
            for x in (-2.84,4.65):m.box([x,-.73,-.87],[.13,.15,9.21],"586464")
        if number==19:
            for h in (2.84,3.12):
                m.rod([-7.12,h,6.8],[-7.12,h,-8.5],.058,"83d9e4")
            window(-2.48,4.06,-9.88,6.15,1.34)
            m.box([3.84,3.82,-8.96],[2.97,.36,2.36],"31393c")
        if number==21:
            m.box([.1,3.45,-8.41],[11.73,1.14,.16],"344349")
            m.box([.1,3.48,-7.91],[11.73,.14,.94],"679ba6")
            m.box([.1,3.56,-7.42],[11.73,.13,.08],"83d9e4")
            dotted([-.88,.11,-6.23],[5.02,.11,-6.23],21)
            window(2.45,4.28,-9.89,3.86,1.25)
        if number in (22,25):
            for i in range(5):
                x=-6.77+i*1.28
                m.box([x,1.45,-2.46],[.060,2.90,.08],"c0ced0")
                m.box([x,.28,-2.46],[.83,.027,.026],"96acb2")
            m.box([-4.21,2.89,-2.46],[5.26,.15,.25],"475359")
            window(-2.55,3.66,-9.89,4.49,1.67)
            dotted([-3.88,.06,1.11],[3.25,.06,1.11],32)
            if number==25:
                dotted([5.62,.06,-1.21],[5.62,.06,-7.1],23)
                for z in (-6.65,-3.91,-1.18):
                    for x in (1.01,6.72):m.box([x,2.85,z],[.12,5.66,.11],"6e7e7d")
                m.box([3.86,3.43,-3.91],[5.90,.26,5.69],"37444a")
                m.box([3.86,3.59,-1.02],[5.93,.08,.10],"8fa4a5")
                for x in (1.05,2.48,3.91,5.34,6.71):
                    m.box([x,4.97,-1.07],[.065,2.77,.08],"8c9a9c")
                    m.box([x,1.39,-1.07],[.045,2.77,.08],"64777b")
                dotted([.82,5.56,-1.00],[.82,.05,-1.00],23)
                dotted([.82,5.56,-1.00],[6.70,5.56,-1.00],23)
                for _ in range(13):
                    m.box([rng.uniform(3.1,6.9),rng.uniform(.065,.13),rng.uniform(2.1,6.6)],
                          [rng.uniform(.45,1.30),.08,rng.uniform(.55,1.28)],rng.choice(tile),rng.uniform(-1,1))
        if number==23:
            for z in (-3.12,-5.24):
                m.ring([-1,.17,z],.24,.43,.10,"5f6967")
                m.ring([-1,.21,z],.24,.30,.04,"83d9e4")
                m.ring([-1,.33,z],.14,.26,.12,"5f6967",(0,0,1))
            m.box([-7.14,.62,-1.45],[.31,1.26,1.52],"494747")
            m.ring([-6.95,.33,-1.45],.22,.37,.12,"775751",(1,0,0))
            m.ring([-6.86,.33,-1.45],.20,.24,.04,"d6e5e2",(1,0,0))
            window(-2.35,3.37,-9.89,5.24,1.1)
            dotted([5.08,.12,-2.55],[5.08,.12,-7.27],18)
        if number==26:
            for x in (-5.46,5.95):m.box([x,3.87,-8.25],[2.42,.45,3.14],"37434a")
            dotted([-2.54,.06,.65],[5.28,.06,.65],25);dotted([5.28,.06,.65],[5.28,.06,-6.4],23)
            dotted([3.58,.18,-6.36],[3.58,3.7,-6.36],11)
            m.box([6.31,2.80,1.82],[.37,1.43,1.50],"28353a")
            m.ring([6.06,2.83,1.82],.35,.54,.18,"677777",(1,0,0))
            dotted([6.02,2.31,1.82],[6.02,.10,1.82],9)
        if number==29:
            dotted([2.31,2.42,-4.33],[4.84,2.42,-4.33],12)
            for z in (-5.30,-4.23,-3.20):m.box([2.076,2.09,z],[.49,.14,.030],"20282b")
            m.box([0,6.02,3.45],[1.55,.22,1.3],"2b3032")
            m.ring([0,5.88,3.45],.15,.27,.08,"d6e5e2")
        if number==30:
            for z in (-5.23,-.71,3.06):
                m.rod([-6.23,5.22,z],[-6.23,5.22,z-3.12],.29,"465452")
                m.box([-6.23,5.31,z],[.84,.74,.18],"5a6668")
            window(3.2,3.29,-9.88,3.68,1.57)
            for z in (-7.79,-6.70):dotted([-4.48,-1.61,z],[5.30,-1.61,z],31)
        m.save(asset,(f"{number:04}","Architectural finish for "+c.row["map"]),source_stage=name)
    c.items.append({"glb":resource(asset),"p":[0,0,0],"ghost":1})

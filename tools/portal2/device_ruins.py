"""Paint the two opening views from source frames 0003 and 0005 around their real geometry."""
import math
import random

import trimesh

from chamber_views import SetMesh
from early_chambers import rubble, wire


def leaves(mesh,x,y,z,length,seed):
    rng=random.Random(seed)
    for i in range(7):
        dx=rng.uniform(-.73,.62);dz=rng.uniform(-.63,.61)
        drop=length*rng.uniform(.48,1.16)
        wire(mesh,[x+dx,y,z+dz],[x+dx*.42,y-drop,z+dz*.74],.13,"49503b")
        for j in range(8):
            f=j/8
            leaf=trimesh.creation.icosphere(subdivisions=0)
            leaf.apply_scale([rng.uniform(.15,.32),rng.uniform(.06,.12),rng.uniform(.10,.19)])
            leaf.apply_transform(trimesh.transformations.rotation_matrix(rng.uniform(-.9,.9),[0,0,1]))
            leaf.apply_translation([x+dx*(1-f*.5)+(-1)**j*.12,y-drop*f,z+dz*(1-.23*f)])
            mesh.add(leaf,rng.choice(("3c4c32","53603b","626c43","78794b")))


def tile(mesh,x,z,y,w,d,nx,nz,palette):
    for i in range(nx):
        for j in range(nz):
            px=x-w/2+(i+.5)*w/nx;pz=z-d/2+(j+.5)*d/nz
            mesh.box([px,y+.014,pz],[w/nx-.045,.027,d/nz-.045],palette[(i*7+j*3+j//2)%len(palette)])


def entry():
    m=SetMesh()
    for side in (-1,1):
        x=side*6.85
        for j in range(7):
            z=6.3-j*2.55
            for k in range(3):
                m.box([x,k*1.75+.1,z],[.21,1.69,2.45],("798079","899087","626b64","4e5952")[(j+k)%4])
            if j%2==0:
                m.rod((x-side*.36,-.90,z-.90),(x-side*.76,5.66,z+.84),.13,"50564c",6)
    for x in (-3.12,2.22):
        m.box([x,4.35,5.85],[.38,3.55,.48],"3b4642")
        leaves(m,x,5.95,5.69,2.94,30+int(x*5))
    m.box([-.45,6.12,5.87],[5.78,.49,.62],"343e3b")
    for x,z,h in [(-4.5,1.3,5.25),(4.59,-2,4.99),(-3.4,-5.75,4.82)]:
        leaves(m,x,h,z,2.01,int(h*101))
    tile(m,-.15,7.62,3.15,13.40,2.10,8,2,("5d625a","707169","7c8075","535950"))
    tile(m,.0,3.20,-1.3,13.4,5.1,8,4,("5d645a","6f6e5b","797867","4d5953"))
    tile(m,0,-9.11,3.65,13.35,6.63,8,4,("7c8277","6b756c","96988a","626b62"))
    for x in (-5.9,-2.3,1.9,5.9):
        m.rod((x,-4.4,-6.53),(x,3.42,-6.53),.24,"5d665d",8)
    m.box([-.85,4.85,-7.07],[3.13,3.46,.29],"727668")
    for j in range(6):
        for side in (-1,1):
            m.box([-.85+side*1.01,3.85+j*.39,-6.84],[.14,.11,.084],"ecb65e")
    for j in range(18):
        m.box([-5.75+(j%9)*.54,-1.20+(j%4)*.04,2.2+(j//9)*.53],
             [.44,.16,.39],"555b50",j*.15)
    for j in range(6):
        wire(m,[-6+j*.62,6.1,-.6],[1.0+j*.42,5.16,-3.73],1.43,"424641")
    m.save("sp_a1_intro3",("0003","Overgrown portal aperture and broken gun plinth"))


def momentum():
    m=SetMesh();palette=("777b70","84877a","676e66","888a7c")
    tile(m,0,4.12,2.70,13.96,5.65,9,4,palette)
    tile(m,3.78,-4.85,.90,4.15,4.52,3,3,palette)
    tile(m,0,-4.30,-1.0,13.9,10.86,8,7,("585c54","696e62","75776b","4c534d"))
    # The low machinery and its oblique deflector make the drop readable from
    # the upper switch. The central shaft and footings connect to the pit floor.
    m.box([-1.94,-.83,-4.21],[2.42,.32,1.91],"444d47")
    for x in (-2.61,-1.27):
        for z in (-4.69,-3.73):
            m.rod([x,-.74,z],[x,.87,z],.12,"6d786e",8)
    hood=trimesh.creation.box(extents=[2.42,.20,1.80])
    hood.apply_transform(trimesh.transformations.rotation_matrix(-.32,[1,0,0]))
    hood.apply_translation([-1.94,.96,-4.21]);m.add(hood,"b6b9a6")
    m.ring([-1.94,1.065,-4.21],.34,.48,.059,"444d45",(0,.95,-.31),16)
    m.rod([-1.94,.89,-4.15],[-1.94,1.10,-4.21],.32,"709aa1",16)
    for j in range(6):
        m.box([-1.94,-.66+j*.24,-3.39],[.12,.10,.06],"83d9e4")
    for x in (2.08,3.21,4.34,5.47):
        m.rod([x,.92,-2.73],[x,1.64,-2.73],.035,"879588",8)
    m.rod([2.08,1.64,-2.73],[5.47,1.64,-2.73],.047,"879588",8)
    for side in (-1,1):
        x=side*6.96
        for j in range(8):
            for k in range(4):
                m.box([x,k*1.53-.20,6.5-j*2.28],[.21,1.49,2.22],
                      ("687067","737a6e","555f59","838676")[(j+k*2)%4])
    for j in range(7):
        for k in range(3):
            m.box([-5.9+j*1.91,-.20+k*1.63,-8.82],[1.86,1.58,.14],
                  ("66716a","596761","798175")[(j+k)%3])
    for j in range(20):
        m.box([-5.98+j*.29,1.75,-8.65],[.13,.15,.08],"83d9e4")
    for k in range(12):
        m.box([-.21,1.84+k*.29,-8.65],[.13,.15,.08],"83d9e4")
    for j in range(11):
        m.box([-.6+j*.32,2.75,1.46],[.15,.055,.10],"83d9e4")
    for j in range(5):
        m.box([-.15,2.31-j*.36,1.19],[.13,.15,.07],"83d9e4")
    for x in (-6.62,-3.38):
        for z in (-2.8,-4.7,-6.5):
            m.rod((x,-.96,z),(x,.92,z),.07,"667269",8)
        m.rod((x,.94,-2.8),(x,.94,-6.5),.065,"86938b",8)
    for j in range(8):
        xx=-6.0+j*1.7
        m.box([xx,1.35,1.20],[1.66,2.7,.14],palette[(j*3)%4])
    for sx in (1,4.8):
        leaves(m,sx,2.88,1.19,1.50,int(sx*93))
    # The mesh lies on the true lower floor. Stagger rubble across the near-right corner.
    rubble(m,3.7,-1.9,4.5,4.8,38,5)
    for colour,pieces in list(m.pieces.items()):
        # rubble() builds at local floor y=0; move just those loose slabs to the sunken floor.
        for geom in pieces:
            centre=geom.bounds.mean(axis=0)
            if 1.3<centre[0]<6.1 and -4.5<centre[2]<.55 and .026<centre[1]<.15:
                geom.apply_translation([0,-1,0])
    m.save("sp_a1_intro5",("0005","Weathered cube shelf and wired upper plate overlooking the rubble court"))


def jazz():
    m=SetMesh()
    palette=("a09f90","909387","85877b","a9aa98","737b72")
    tile(m,0,4.90,1.70,13.90,7.55,8,4,palette)
    tile(m,.03,-5.80,-1.26,13.92,13.26,8,7,("565a53","74776b","686d62"))
    tile(m,4.48,-5.31,2.37,4.16,4.03,3,3,palette)
    for side in (-1,1):
        for i in range(7):
            for k in range(4):
                m.box([side*7.25,k*1.61+.12,6.96-i*2.65],[.15,1.54,2.58],palette[(k+3*i)%5])
    for j in range(8):
        m.box([-6.2+j*1.75,.37,1.04],[1.69,2.52,.18],"6a7067")
    for j in range(4):
        x=2.66+j*.98
        m.rod((x,-1.23,-4.26),(x,2.23,-4.26),.09,"454d47")
    for j in range(12):
        m.box([-3.18+j*.21,1.749,4.10],[.12,.02,.11],"83d9e4")
    for i,x in enumerate((-6.2,-5.35,3.7,4.95)):
        wire(m,[x,5.8,2.25],[x+.66,5.32,-4.12],1.39,"41443c")
        leaves(m,x,5.27,-3.9,1.07,24+i)
    for x in (-6.33,-3.56):
        for i in range(14):
            m.box([x,1.77,4.18+i*.195],[.11,.034,.12],"82d6de")
        for i in range(7):
            m.box([x,1.90+i*.22,6.74],[.13,.14,.05],"82d6de")
        m.box([x,3.59,6.75],[.54,.53,.06],"83cbd2")
        m.rod([x-.17,3.42,6.70],[x+.17,3.76,6.70],.048,"374547")
        m.rod([x+.17,3.42,6.70],[x-.17,3.76,6.70],.048,"374547")
    for i in range(5):
        wire(m,[-6+i*1.14,5.65,6.63],[-3.70+i*1.14,5.45,3.44],.69+i*.12,"3b4039")
    for x,z in ((-5.82,5.0),(-2.75,5.9),(-5.42,2.85),(.31,6.21)):
        m.box([x,1.748,z],[.74,.04,.68],"4a5048",.13)
        m.box([x-.13,1.79,z-.05],[.39,.053,.44],"8b8a7b",.45)
    m.save("smooth_jazz_court",("0004","Rubble pit and separate upper cube shelf in the shared switch room"))
    import json
    from chamber_views import FOLDER
    sidecar=FOLDER/"smooth_jazz_court.json"
    data=json.loads(sidecar.read_text())
    data["source_view"]="library/refs/portal_2_source/captures/maps/0004-sp_a1_intro4.jpg"
    sidecar.write_text(json.dumps(data,indent=2)+"\n")


if __name__=="__main__":
    entry()
    momentum()
    jazz()

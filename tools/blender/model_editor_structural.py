"""Reference-specific geometry for the slower, structural review pass."""
import math
import random

import bpy
from mathutils import Vector
from mathutils.bvhtree import BVHTree

from model_editor import set_uvs
from model_editor_reference_atlas import uv

NEUTRAL = "#bcbcbc"
SUN = Vector((-.46, -.55, .69)).normalized()
FEATURES = {
    "na_tree_round": "Flared roots under one irregular, mottled crown",
    "na_tree_dead": "Bent trunk with uneven forks and angular branch tips",
    "na_rock_small": "Chipped shoulder with a low, offset crown",
    "na_rock_large": "Tall broken block with dark foot and fractured rim",
    "na_rock_flat": "Broad chipped slab with a shallow, uneven top",
    "na_bush": "Five tiers of overlapping leaf tips around a compact canopy",
    "na_flowers": "Four cupped blooms with yellow centres and broad folded leaves",
    "na_cliff": "Uneven grassy lip and broad angled rock faces",
    "na_island": "Tapered floating rock, soil shelf and tree planted into the turf",
    "na_planet": "New spherical UVs and a painted map with distinct coasts",
    "horse": "Deeper chest, jagged mane, layered saddle and square stirrups",
    "cow": "Rounded barrel with distinct hide patches, hooves and udder",
    "sheep": "Continuous scalloped fleece, fuller cap and dark hooves",
    "pig": "Broad round barrel, dark split hooves and a curled tail",
    "c_chest": "Arched plank lid, dark curved straps and a recessed-looking lock",
    "c_crate": "Recessed boards, raised diagonal braces and corner rivets",
    "c_barrel": "Bulging staves, inset plank top and riveted hoops",
    "c_sack": "Square-shouldered canvas, folded mouth and hanging rope ends",
    "c_jar": "Round terracotta belly with ochre bands and thick hollow lip",
    "c_vase": "Flared foot and neck with indigo chevrons around the shoulder",
    "c_locker": "Recessed door, two sets of slats and a deep pull handle",
    "fu_bed": "Thick capped posts, curved headboard and draped red cover",
    "fu_table": "Five separate top boards, thicker legs and inset apron",
    "fu_chair": "Open back, wide upper slat and solid plank seat",
    "fu_sofa": "Separated seat and back cushions with broad padded armrests",
    "fu_bookshelf": "Four shelves of staggered, tilted books with painted spines",
    "fu_desk": "Thick plank top, wide sides and a recessed brass-pull drawer",
    "fu_floor_lamp": "Two-sided paper shade and stepped octagonal iron base",
    "fu_door": "One recessed door slab with raised rails and a brass knob",
    "fu_window": "Square four-pane frame with pale diagonal reflections",
    "fu_clock": "Deep octagonal case, dark hour ticks and two rebuilt hands",
}


class Geometry:
    def __init__(self):
        self.points = []
        self.faces = []
        self.materials = []
        self.explicit_uv = {}

    def face(self, points, color, maps=None):
        vertices = list(range(len(self.points), len(self.points) + len(points)))
        self.points.extend(Vector(p) for p in points)
        if maps is not None:
            self.explicit_uv[len(self.faces)] = maps
        self.faces.append(vertices)
        self.materials.append(color)

    def box(self, centre, size, color, bevel=0):
        x, y, z = centre
        a, b, c = [v / 2 for v in size]
        if bevel <= .014:
            rings = [[(x - a, y - b, z + h), (x + a, y - b, z + h),
                      (x + a, y + b, z + h), (x - a, y + b, z + h)] for h in (-c, c)]
        else:
            k = min(bevel, a * .45, b * .45, c * .45)
            rings = []
            profile = ((-c, k), (-c + k, 0), (c - k, 0), (c, k)) if bevel > .045 else ((-c, 0), (c, 0))
            for h, inset in profile:
                A, B = a - inset, b - inset
                xy = [(-A + k, -B), (A - k, -B), (A, -B + k), (A, B - k),
                      (A - k, B), (-A + k, B), (-A, B - k), (-A, -B + k)]
                rings.append([(x + q, y + r, z + h) for q, r in xy])
        self.shell(rings, color)

    def shell(self, rings, color, caps=True):
        for k, (a, b) in enumerate(zip(rings, rings[1:])):
            for i in range(max(len(a), len(b))):
                j = (i + 1) % max(len(a), len(b))
                face = ([a[0], b[j], b[i]] if len(a) == 1 else
                        [a[i], a[j], b[0]] if len(b) == 1 else [a[i], a[j], b[j], b[i]])
                c = color(k, i) if callable(color) else color
                self.face(face, c)
        if caps:
            if len(rings[0]) > 1:
                self.face(rings[0][::-1], color(0, 0) if callable(color) else color)
            if len(rings[-1]) > 1:
                self.face(rings[-1], color(len(rings)-2, 0) if callable(color) else color)

    def lathe(self, centre, profile, color, n=12, wobble=0, caps=True):
        x, y, z = centre
        rings = []
        for k, row in enumerate(profile):
            h, rx, ry = row[:3]
            shift_x, shift_y = row[3:] if len(row) > 3 else (0, 0)
            if not rx or not ry:
                rings.append([(x + shift_x, y + shift_y, z + h)])
                continue
            ring = []
            for i in range(n):
                a = math.tau * i / n + .13
                jitter = 1 + wobble * math.sin(i * 6.13 + k * 2.14)
                ring.append((x + shift_x + math.cos(a) * rx * jitter,
                             y + shift_y + math.sin(a) * ry * jitter,
                             z + h + wobble * .13 * rx * math.sin(3 * a + .8 * k)))
            rings.append(ring)
        self.shell(rings, color, caps)

    def branch(self, path, color, n=6):
        rings = []
        for i, (centre, radius) in enumerate(path):
            p = Vector(centre)
            if radius == 0:
                rings.append([p])
                continue
            axis = (Vector(path[min(i + 1, len(path) - 1)][0]) -
                    Vector(path[max(i - 1, 0)][0])).normalized()
            guide = Vector((0, 1, 0)) if abs(axis.y) < .86 else Vector((1, 0, 0))
            u = guide.cross(axis).normalized()
            v = axis.cross(u)
            rings.append([p + radius * (u * math.cos(j * math.tau/n) + v * math.sin(j * math.tau/n))
                          for j in range(n)])
        self.shell(rings, color)

    def beam(self, a, b, width, depth, color, across=(0, 1, 0)):
        a, b = Vector(a), Vector(b)
        normal = Vector(across).normalized() * (depth / 2)
        lateral = (b - a).cross(normal).normalized() * (width / 2)
        self.shell([[p + q + r for q, r in ((-lateral, -normal), (lateral, -normal),
                                            (lateral, normal), (-lateral, normal))] for p in (a, b)], color)

    def lump(self, centre, scale, color, n=8, wobble=.15):
        x, y, z = scale
        self.lathe(centre, [(-z, 0, 0), (-z * .51, x * .83, y * .84), (.03 * z, x, y),
                            (.62 * z, x * .78, y * .79), (z, 0, 0)], color, n=n, wobble=wobble)

    def leaf(self, root, end, width, color):
        a, b = Vector(root), Vector(end)
        d = b - a
        t = Vector((-d.y, d.x, 0)).normalized() * width
        middle = a.lerp(b, .49)
        crest = middle + Vector((0, 0, width * .47))
        self.face((a, middle - t, crest), color)
        self.face((middle - t, b, crest), color)
        self.face((b, middle + t, crest), color)
        self.face((middle + t, a, crest), color)

    def write(self, obj, material):
        mesh = obj.data
        inverse = obj.matrix_world.inverted()
        mesh.clear_geometry()
        for name in list(mesh.uv_layers):
            mesh.uv_layers.remove(name)
        mesh.from_pydata([inverse @ p for p in self.points], [], self.faces)
        if not mesh.materials:
            mesh.materials.append(material)
        mesh.update()
        map_layer = mesh.uv_layers.new(name="Reference palette")
        values = {}
        for index, poly in enumerate(mesh.polygons):
            points = [self.points[i] for i in poly.vertices]
            normal = (points[1] - points[0]).cross(points[2] - points[0]).normalized()
            facing = normal.dot(SUN)
            shade = 2 if facing > .48 else 1 if facing > -.27 else 0
            if index in self.explicit_uv:
                for loop, tex in zip(poly.loop_indices, self.explicit_uv[index]):
                    values[loop] = tex
                continue
            drop = max(range(3), key=lambda axis: abs(normal[axis]))
            axes = [axis for axis in range(3) if axis != drop]
            ends = [(min(p[a] for p in points), max(p[a] for p in points)) for a in axes]
            color = self.materials[index]
            for loop, p in zip(poly.loop_indices, points):
                s, t = [(p[a] - low) / max(high-low, .0001) for a, (low, high) in zip(axes, ends)]
                values[loop] = uv(color, shade, s, t)
        set_uvs(map_layer, values)


def faceted_canopy(g, centre, axes, count=18, rows=8):
    x,y,z=centre
    a,b,h=axes
    circles=[]
    for j in range(rows+1):
        pitch=math.pi*(j/rows-.5)
        if j in (0,rows):
            circles.append([Vector((x,y,z+h*math.sin(pitch)))])
            continue
        ring=[]
        for i in range(count):
            theta=math.tau*(i+(j%2)*.25)/count
            ripple=1+.10*math.sin(theta*5+pitch*4)+.062*math.cos(theta*9-pitch*6)
            r=math.cos(pitch)*ripple
            ring.append(Vector((x+a*math.cos(theta)*r,y+b*math.sin(theta)*r,
                                z+h*(math.sin(pitch)+.062*math.sin(theta*7+pitch*4)))))
        circles.append(ring)
    for j,(bottom,top) in enumerate(zip(circles,circles[1:])):
        for i in range(count):
            k=(i+1)%count
            signal=math.sin(i*1.93+j*.77)+math.cos(j*2.4-i*.98)
            color="leafshade" if j<3 and signal<.66 else "leafsun" if j>2 and signal>1.10 else "leaf"
            if len(bottom)==1:
                g.face((bottom[0],top[k],top[i]),color)
            elif len(top)==1:
                g.face((bottom[i],bottom[k],top[0]),color)
            else:
                g.face((bottom[i],bottom[k],top[k]),color)
                g.face((bottom[i],top[k],top[i]),color if signal>.40 else "leaf")


def tree(trunk, crown, root, size):
    x, y, z = root
    a, b, h = size
    trunk.lathe(root, [(0, a*.25, b*.23), (h*.10, a*.16,b*.17),
                       (h*.26, a*.10,b*.105), (h*.43,a*.085,b*.084), (h*.55,a*.070,b*.07)],
                "bark", n=8, wobble=.21)
    for j in range(5):
        angle = j*math.tau/5+.22
        u, v = math.cos(angle), math.sin(angle)
        trunk.branch([((x+u*a*.32,y+v*b*.29,z+h*.035),a*.045),
                      ((x+u*a*.15,y+v*b*.16,z+h*.075),a*.09), ((x,y,z+h*.19),a*.11)], "bark", 4)
    faceted_canopy(crown,(x,y,z+h*.68),(a,b,h*.320))
    for j in range(9):
        t=j*math.tau/9
        u,v=math.cos(t),math.sin(t)
        crown.leaf((x+u*a*.74,y+v*b*.73,z+h*(.69+.053*math.sin(j*2))),
                   (x+u*a*.99,y+v*b*.991,z+h*(.57+.033*math.cos(j*2.3))),
                   a*.086,"leafshade" if j%3==0 else "leaf")


def terrain(name, a, b, h, parts):
    if name == "na_tree_round":
        tree(parts["trunk"], parts["leaf"], (0,0,0), (a*.87,b*.88,h))
    elif name == "na_tree_dead":
        wood = parts["trunk"]
        branch = lambda points: wood.branch([((x*a, y*b, z*h), w*a) for x,y,z,w in points], "drywood")
        branch([(-.18,0,0,.43),(-.13,.02,.10,.26),(.13,.05,.29,.20),(.30,.03,.43,.17),
                (-.11,.01,.59,.145),(-.20,.00,.72,.112),(-.36,.05,.84,.077),(-.52,.10,.88,.056),(-.57,.13,.98,0)])
        branch([(-.14,.01,.62,.13),(.05,.00,.68,.10),(.42,.00,.76,.069),(.58,.09,.81,.05),(.76,.13,.79,.035),(.97,.09,.87,0)])
        branch([(.46,.03,.78,.067),(.52,.10,.92,.045),(.73,.06,1.00,0)])
        branch([(-.11,0,.58,.10),(-.42,-.18,.60,.078),(-.60,-.19,.66,.057),(-.76,-.24,.62,.042),(-.97,-.29,.66,0)])
        branch([(.20,.05,.42,.103),(.47,-.12,.50,.063),(.60,-.19,.51,.044),(.71,-.22,.60,0)])
        branch([(-.33,.04,.83,.066),(-.14,-.02,.96,.042),(-.23,-.05,1.02,0)])
        branch([(.74,.13,.80,.041),(.86,.18,.76,.022),(.96,.20,.75,0)])
    elif name.startswith("na_rock_"):
        n = {"na_rock_small":7, "na_rock_large":8, "na_rock_flat":9}[name]
        flat = name.endswith("flat")
        hi = .98 if flat else .91
        profile = [(0,a*.67,b*.63),(.18*h,a*.94,b*.92),(.49*h,a*1.04,b*.97,-a*.06,b*.04),
                   (hi*h,a*(.89 if flat else .70),b*(.76 if flat else .67),a*.14,-b*.08),
                   (h,a*(.61 if flat else .44),b*.53,a*.16,-b*.13)]
        parts["stone"].lathe((0,0,0), profile,
                            lambda j,i: "darkrock" if j==0 else "granite" if j>=3 or i%5==1 else "rock",
                            n=n, wobble=.24 if not flat else .13)
    elif name == "na_bush":
        leaf = parts["leaf"]
        faceted_canopy(leaf,(0,0,h*.47),(a*.96,b*.96,h*.47),15,6)
        rng = random.Random(874)
        for level,count,radius in ((.32,21,.83),(.52,19,.83),(.73,17,.68),(.88,13,.47),(1.,9,.22)):
            for i in range(count):
                angle=math.tau*(i+rng.uniform(0,.8))/count
                x,y=math.cos(angle)*a,math.sin(angle)*b
                z=h*(level+rng.uniform(-.035,.038))
                leaf.leaf((x*radius*.59,y*radius*.61,z),
                          (x*radius*1.03,y*radius*1.06,z-h*rng.uniform(.09,.21)),
                          min(a,b)*rng.uniform(.075,.145),rng.choice(("leaf","leaf","leafsun")))
    elif name == "na_flowers":
        for j in range(14):
            angle=j*math.tau/14+.18
            x,y=math.cos(angle)*a,math.sin(angle)*b
            parts["leaves"].leaf((x*.08,y*.08,h*.035),
                                 (x*(.70+.23*(j%2)),y*(.79+.16*(j%2)),h*(.19+.18*(j%2))),
                                 min(a,b)*.20,"leafsun" if j%3==0 else "leaf")
        for j,(x,y,z,color) in enumerate(((-.48,-.07,.67,"white"),(.01,.24,.95,"pink"),
                                         (.50,.06,.70,"purple"),(.09,-.42,.47,"pink"))):
            center=Vector((x*a,y*b,z*h))
            parts["stems"].branch([((x*a*.11,y*b*.13,0),.016), ((x*a*.74,y*b*.64,z*h*.48),.019),
                                   (center,.012)],"leafshade",5)
            g=parts["petal_"+color]
            r=.226*h
            shape=Vector((0,.39,.92))
            for k in range(5):
                angle=math.tau*(k/5+j*.027)
                d=Vector((math.cos(angle),0,0))+shape*math.sin(angle)
                tangent=Vector((-math.sin(angle),0,0))+shape*math.cos(angle)
                tip=center+d*r
                root=center+d*(r*.19)
                blend=root.lerp(tip,.62)
                bulge=blend+Vector((0,-.021,.008))
                edge=[root,blend+tangent*r*.51,tip,blend-tangent*r*.51]
                for v,w in zip(edge,edge[1:]+edge[:1]):
                    g.face((v,w,bulge),"cream" if color=="white" else color)
            parts["centre"].lump(center+Vector((0,-.024,.001)),(r*.29,r*.18,r*.28),"pollen",7)
    elif name in ("na_cliff","na_island"):
        floating = name=="na_island"
        n = 12 if floating else 10
        top=h*.57 if floating else h*.96
        rng=random.Random(648)
        ring=[]
        for j in range(n):
            angle=math.tau*j/n+.14
            edge=(.88+rng.random()*.16)
            x,y=a*math.cos(angle)*edge,b*math.sin(angle)*edge
            ring.append(Vector((x,y,top+(0 if floating else x/a*h*.085)+rng.uniform(-.018,.018)*h)))
        lower=[Vector((v.x*(.60 if floating else .96),v.y*(.62 if floating else .95),
                       v.z-h*(.22 if floating else .49))) for v in ring]
        base=[Vector((v.x*(.28 if floating else .94)+a*.075, v.y*(.21 if floating else .97),
                     (.16 if floating else .018)*h)) for v in ring]
        rock=parts["rock"]
        groups=[base,lower,ring]
        if floating:
            groups.insert(0, [Vector((a*.03,-b*.1,0))])
        rock.shell(groups,lambda j,i: ("darkrock" if (i+j)%4==0 else "granite" if i%3==0 else "rock"))
        if floating:
            parts["earth"].shell([lower, [v-Vector((0,0,.018*h)) for v in ring]],
                                 lambda k,i: "soil" if i%4 else "rock", caps=False)
        side=parts["grass_side"]
        side.shell([[v-Vector((0,0,h*(.035+(j%3)*.013))) for j,v in enumerate(ring)],ring],
                   lambda k,i: "leafshade" if i%3 else "soil", caps=False)
        grass=parts["grass_top"]
        inner=[Vector((v.x*.66,v.y*.69,v.z*.65+top*.35+.025*h)) for v in ring]
        # Top fans point upward and follow the exact edges shared with the rock.
        grass.shell([ring,inner,[Vector((0,0,top+.024*h))]],
                    lambda k,i: "leafsun" if i%4==1 else "leaf",caps=False)
        if floating:
            tree(parts["trunk"],parts["crown"],(0,0,top+.017*h),(a*.45,b*.43,h*.37))
    elif name == "na_planet":
        globe=parts["globe"]
        n,m=24,12
        def sphere(i,j):
            angle=math.tau*i/n
            lat=math.pi*(j/m-.5)
            c=math.cos(lat)
            return (a*c*math.cos(angle), b*c*math.sin(angle), h*.5*(1+math.sin(lat)))
        def tex(i,j):
            return (.501 + .497*i/n, .01+.98*j/m)
        for j in range(m):
            for i in range(n):
                corners=[(i,j),(i+1,j),(i+1,j+1),(i,j+1)]
                if j==0: corners.pop(1)
                if j==m-1: corners.pop(2)
                globe.face([sphere(*q) for q in corners],"blue", [tex(*q) for q in corners])


def chest(a,b,h,parts):
    wood,lid,bands,lock=[parts[k] for k in ("wood","lid","bands","lock")]
    wood.box((0,0,h*.285),(a*1.96,b*1.94,h*.56),"deepwood",.012)
    count=4
    for k in range(count):
        z=h*(.09+.115*k)
        shade="deepwood" if k==0 else "wood"
        for side in (-1,1):
            wood.box((0,side*b*.978,z),(a*1.79,b*.085,h*.103),shade,.008)
            wood.box((side*a*.979,0,z),(a*.074,b*1.86,h*.103),shade,.008)
    steps=12
    arch=[(b*math.cos(math.pi*i/steps),h*(.55+.42*math.sin(math.pi*i/steps))) for i in range(steps+1)]
    for (y,z),(Y,Z) in zip(arch,arch[1:]):
        lid.face([(-a,y,z),(a,y,z),(a,Y,Z),(-a,Y,Z)],"wood")
    lid.face([(-a,y,z) for y,z in arch],"deepwood")
    lid.face([(a,y,z) for y,z in arch[::-1]],"deepwood")
    for x in (-a*.69,a*.69):
        width=a*.19
        for (y,z),(Y,Z) in zip(arch,arch[1:]):
            bands.face([(x-width,y*1.010,z+.014),(x+width,y*1.010,z+.014),
                        (x+width,Y*1.010,Z+.014),(x-width,Y*1.010,Z+.014)],"iron")
        for side in (-1,1):
            bands.box((x,side*b*1.03,h*.285),(width*2,b*.10,h*.56),"iron",.009)
            for z in (h*.095,h*.44):
                bands.box((x,side*b*1.095,z),(a*.083,b*.025,h*.047),"rivet",.006)
    for z in (h*.057,h*.55):
        for side in (-1,1):
            bands.box((0,side*b*1.02,z),(a*2.02,b*.105,h*.091),"iron",.009)
    lock.box((0,-b*1.087,h*.50),(a*.48,b*.17,h*.275),"rivet",.027)
    lock.box((0,-b*1.185,h*.531),(a*.135,b*.045,h*.064),"matte")
    lock.box((0,-b*1.185,h*.478),(a*.072,b*.047,h*.092),"matte")


def crate(a,b,h,parts):
    wood,top,frame=[parts[k] for k in ("wood","top","frame")]
    wood.box((0,0,h*.486),(a*1.75,b*1.76,h*.93),"deepwood")
    for k in range(5):
        x=(k-2)*a*.342
        y=(k-2)*b*.342
        for side in (-1,1):
            wood.box((x,side*b*.901,h*.49),(a*.325,b*.095,h*.83),"wood")
            wood.box((side*a*.901,y,h*.49),(a*.095,b*.325,h*.83),"wood")
        top.box((x,0,h*.932),(a*.325,b*1.78,h*.085),"wood",.008)
    for side in (-1,1):
        for sign in (-1,1):
            frame.box((side*a*.91,sign*b*.91,h*.5),(a*.202,b*.205,h),"wood",.013)
        for z in (h*.078,h*.921):
            frame.box((0,side*b*.96,z),(a*1.93,b*.163,h*.164),"wood",.012)
            frame.box((side*a*.96,0,z),(a*.161,b*1.93,h*.164),"wood",.012)
        for j in (-1,1):
            frame.beam((j*a*.75,side*b*.973,h*.15),(-j*a*.75,side*b*.973,h*.85),a*.19,b*.15,"wood")
            frame.beam((side*a*.973,j*b*.75,h*.15),(side*a*.973,-j*b*.75,h*.85),b*.19,a*.15,"wood",(1,0,0))
        for z in (.100*h,.9*h):
            for x in (-.85*a,.85*a):
                frame.box((x,side*b*1.05,z),(a*.094,b*.03,h*.038),"rivet")


def containers(name,a,b,h,p):
    if name == "c_chest":
        return chest(a,b,h,p)
    if name == "c_crate":
        return crate(a,b,h,p)
    if name == "c_barrel":
        n=14
        p["wood"].lathe((0,0,0),[(0,.77*a,.77*b),(.13*h,.90*a,.90*b),(.44*h,a,b),
                                (.57*h,a,b),(.82*h,.92*a,.92*b),(h,.77*a,.77*b),
                                (h,.64*a,.64*b),(.91*h,.64*a,.64*b)],lambda k,i: "deepwood" if i%6==3 else "wood",
                        n=n,wobble=.027,caps=False)
        for j in (-2,-1,0,1,2):
            x=j*a*.24
            p["lid"].box((x,0,.916*h),(.23*a,b*1.28*math.sqrt(1-(x/(.655*a))**2),.034*h),"wood")
        for z,r in ((.24,.960),(.73,.969)):
            p["hoops"].lathe((0,0,0),[(h*(z-.046),a*r,b*r),(h*(z-.032),a*(r+.038),b*(r+.038)),
                                     (h*(z+.047),a*(r+.039),b*(r+.039))],"iron",n=n,caps=False)
            for j in range(n):
                theta=math.tau*(j+.5)/n+.13
                p["hoops"].box((a*(r+.039)*math.cos(theta),b*(r+.039)*math.sin(theta),z*h),
                               (.067*a,.068*b,.032*h),"rivet")
    elif name == "c_sack":
        a,b,h=a*.85,b*.86,h*1.10
        cloth=p["sack"]
        radii=[(0,.77,.77),(.13,.98,.94),(.34,.98,.96),(.61,.77,.75),(.75,.51,.53),
               (.82,.46,.47),(.92,.72,.72),(1.,.81,.75),(.96,.53,.54),(.82,.24,.25)]
        cloth.lathe((0,0,0),[(z*h,x*a,y*b) for z,x,y in radii],lambda j,i:"canvas" if j<8 else "rope",
                    n=12,wobble=.31,caps=False)
        r=.51*min(a,b)
        rope=p["rope"]
        for j in range(14):
            theta=math.tau*j/14
            rope.lump((r*math.cos(theta),r*math.sin(theta),.792*h),(.036,.037,.031),"rope",6,.13)
        rope.branch([((.018,-.98*r,.795*h),.038),((.047,-1.30*r,.69*h),.026),
                     ((.010,-1.49*r,.534*h),.030)],"rope",6)
        rope.branch([((.018,-.97*r,.795*h),.033),((.093,-1.16*r,.715*h),.026),
                     ((.145,-1.31*r,.608*h),.027)],"rope",6)
    elif name in ("c_jar","c_vase"):
        jar=name=="c_jar"
        profile=([(0,.56,.58),(.12,.72,.73),(.31,.94,.95),(.423,.98,.99),(.451,.991,.996),
                  (.53,1,1),(.646,.938,.936),(.674,.92,.919),(.70,.89,.89),(.80,.60,.59),
                  (.89,.53,.53),(.91,.625,.625),(1,.62,.62)] if jar else
                 [(0,.48,.48),(.12,.56,.59),(.30,.72,.73),(.48,.94,.93),(.59,1,1),(.72,.73,.73),
                  (.79,.50,.50),(.88,.45,.45),(.99,.66,.66)])
        body=p["clay" if jar else "vase"]
        body.lathe((0,0,0),[(z*h,ar*a,br*b) for z,ar,br in profile],
                   lambda j,i: ("ochre" if jar and j in (3,6) else "clay" if jar else "pottery"),
                   n=16,wobble=.044,caps=False)
        end=profile[-1]
        r=end[1]
        mouth=p["mouth"]
        mouth.lathe((0,0,0),[(h*(end[0]-.046),a*r,b*r),(h*1.012,a*r*1.06,b*r*1.06),
                             (h*1.018,a*r*.83,b*r*.83),(h*.93,a*r*.70,b*r*.70),
                             (h*.81,a*r*.59,b*r*.59),(h*.78,0,0)],
                    lambda j,i: ("clay" if jar else "pottery") if j<2 else "deepwood",n=16,caps=False)
        if not jar:
            band=p["band"]
            for z,r in ((.469,.938),(.604,.979)):
                band.lathe((0,0,0),[(z*h,a*(r+.012),b*(r+.012)),((z+.024)*h,a*(r+.012),b*(r+.012))],
                           "indigo",n=16,caps=False)
            for j in range(16):
                angle=lambda i: i*math.tau/16+.13
                ring=lambda i,z,r:(a*r*math.cos(angle(i)),b*r*math.sin(angle(i)),z*h)
                band.face((ring(j,.514,.980),ring(j+.5,.578,1.022),ring(j+1,.514,.980),
                           ring(j+.5,.493,.964)),"indigo")
    elif name == "c_locker":
        frame,door,hardware=[p[k] for k in ("metal","door","handle")]
        a,b=a*1.13,b*.92
        frame.box((0,0,h*.519),(a*2,b*2,h*.93),"steel",.025)
        for x in (-a*.76,a*.76):
            for y in (-b*.76,b*.76):
                frame.box((x,y,h*.045),(a*.30,b*.28,.089*h),"matte",.008)
        door.box((0,-b*1.016,h*.522),(a*1.78,b*.20,h*.879),"matte",.012)
        door.box((0,-b*1.145,h*.522),(a*1.67,b*.16,h*.842),"steel",.014)
        for z in (.777,.814,.851,.164,.201,.238):
            door.box((.083*a,-1.230*b,z*h),(a*1.04,b*.08,.023*h),"matte")
            door.box((.083*a,-1.278*b,(z+.010)*h),(a*1.06,b*.051,.009*h),"rivet")
        for z in (.336,.688):
            hardware.box((a*.861,-b*1.22,z*h),(a*.15,b*.18,h*.077),"iron",.009)
        hardware.box((-.53*a,-b*1.26,.529*h),(a*.19,b*.066,h*.134),"matte",.010)
        hardware.box((-.53*a,-b*1.34,.526*h),(a*.12,b*.092,h*.108),"rivet",.015)


def furniture(name,a,b,h,p):
    wood=p.get("wood")
    if name == "fu_bed":
        for x in (-a*.88,a*.88):
            for y in (-b*.91,b*.91):
                top=h*(.96 if y>0 else .51)
                wood.box((x,y,top*.50),(a*.235,b*.124,top),"wood",.015)
                wood.box((x,y,top),(a*.25,b*.139,h*.052),"deepwood",.012)
        for x in (-a*.88,a*.88):
            wood.box((x,0,h*.29),(a*.22,b*1.82,h*.228),"deepwood",.010)
        wood.box((0,-b*.949,h*.318),(a*1.80,b*.114,h*.262),"wood",.016)
        for x in range(9):
            t=(x-4)/4
            up=h*(.897-.080*t*t)
            wood.box((t*a*.78,b*.92,(h*.40+up)/2),(a*.204,b*.098,up-h*.40),"wood")
        p["sheet"].box((0,0,h*.447),(a*1.75,b*1.77,h*.211),"sheet",.058)
        p["sheet"].box((0,b*.61,h*.594),(a*1.39,b*.48,h*.187),"sheet",.069)
        p["blanket"].box((0,-b*.287,h*.515),(a*1.79,b*1.25,h*.163),"redcloth",.066)
        p["blanket"].box((0,-b*.869,h*.439),(a*1.77,b*.105,h*.295),"redcloth",.032)
        for sign in (-1,1):
            p["blanket"].box((sign*a*.883,-b*.278,h*.444),(a*.126,b*1.21,h*.258),"redcloth",.024)
    elif name == "fu_table":
        for x in (-a*.78,a*.78):
            for y in (-b*.78,b*.78):
                wood.box((x,y,h*.43),(a*.261,b*.258,h*.86),"wood",.011)
        for side in (-1,1):
            wood.box((0,side*b*.78,h*.782),(a*1.57,b*.16,h*.116),"deepwood")
            wood.box((side*a*.78,0,h*.782),(a*.16,b*1.57,h*.116),"deepwood")
        for i in range(5):
            wood.box((0,(i-2)*b*.394,h*.934),(a*2,b*.395,h*.137),"wood" if i%3 else "deepwood",.009)
    elif name == "fu_chair":
        for x in (-a*.77,a*.77):
            for y in (-b*.76,b*.76):
                top=h*(1. if y>0 else .46)
                wood.box((x,y,top/2),(a*.29,b*.26,top),"wood",.014)
        for i in range(4):
            wood.box((0,(i-1.5)*b*.479,h*.45),(a*1.99,b*.475,h*.107),"wood",.010)
        wood.box((0,b*.77,h*.861),(a*1.51,b*.196,h*.218),"wood",.016)
        wood.box((0,b*.78,h*.968),(a*1.74,b*.224,h*.058),"wood",.011)
        for side in (-1,1):
            wood.box((side*a*.79,0,h*.361),(a*.17,b*1.52,h*.078),"deepwood")
    elif name == "fu_sofa":
        fabric=p["fabric"]
        fabric.box((0,0,.208*h),(a*1.97,b*1.93,.348*h),"darkolive",.042)
        fabric.box((0,b*.720,.584*h),(a*1.74,b*.434,.724*h),"olive",.056)
        for x in (-a*.865,a*.865):
            fabric.box((x,-b*.064,.47*h),(a*.272,b*1.87,.668*h),"darkolive",.050)
            fabric.box((x,-b*.074,.713*h),(a*.283,b*1.90,.173*h),"olive",.031)
        for x in (-a*.367,a*.367):
            fabric.box((x,-b*.176,.415*h),(a*.715,b*1.448,.241*h),"olive",.059)
            fabric.box((x,b*.438,.734*h),(a*.702,b*.421,.514*h),"olive",.061)
            fabric.box((x,-b*.884,.387*h),(a*.686,b*.054,.044*h),"darkolive")
        for x in (-a*.805,a*.805):
            for y in (-b*.737,b*.737):
                p["feet"].box((x,y,.051*h),(a*.217,b*.243,.102*h),"deepwood",.011)
    elif name == "fu_bookshelf":
        for x in (-a*.933,a*.933):
            wood.box((x,0,.497*h),(a*.138,b*2.09,h*.994),"wood",.012)
        wood.box((0,b*.84,.503*h),(a*1.82,b*.25,h*.928),"deepwood")
        for z in (.041,.274,.505,.735,.975):
            wood.box((0,0,z*h),(a*1.98,b*2.1,h*.054),"wood",.011)
        stock=("red","blue","green","yellow")
        rng=random.Random(84)
        for row in range(4):
            start=a*-.867
            base=h*(.067+.2305*row)
            for j in range(9):
                if j==5 and row%2==0:
                    start+=.1*a
                width=a*rng.uniform(.112,.231)
                tall=h*rng.uniform(.111,.178)
                label=stock[(j+row*3)%4]
                books=p["books_"+label]
                x=start+width*.5
                y=-b*rng.uniform(.21,.37)
                first=len(books.points)
                books.box((x,y,base+tall*.5),(width,b*1.11,tall),label+"book")
                books.box((x,y-b*.05,base+tall*.14),(width*.90,b*1.13,h*.009),"paper")
                if (j+row)%5==3:
                    angle=.13*(-1 if row%2 else 1)
                    for i in range(first,len(books.points)):
                        v=books.points[i]
                        off, dz=v.x-x, v.z-base
                        v.x=x+off*math.cos(angle)+dz*math.sin(angle)
                        v.z=base+dz*math.cos(angle)-off*math.sin(angle)
                start+=width+.024*a
    elif name == "fu_desk":
        for x in (-a*.875,a*.875):
            wood.box((x,0,h*.451),(a*.191,b*1.85,h*.901),"wood",.016)
        wood.box((0,b*.78,h*.636),(a*1.76,b*.225,h*.527),"deepwood")
        for i in range(4):
            wood.box((0,(i-1.5)*b*.499,h*.933),(a*2,b*.509,h*.136),"wood",.013)
        wood.box((a*.455,-b*.738,h*.687),(a*.79,b*.44,h*.302),"deepwood",.012)
        wood.box((a*.455,-b*.968,h*.687),(a*.70,b*.138,h*.234),"wood",.016)
        p["knob"].box((a*.455,-b*1.081,h*.690),(a*.154,b*.165,h*.095),"brass",.012)
    elif name == "fu_floor_lamp":
        p["base"].lathe((0,0,0),[(0,a*.70,b*.70),(.067*h,a*.72,b*.72),(.095*h,a*.57,b*.57)],
                        "iron",8,.028)
        p["pole"].lathe((0,0,0),[(.078*h,a*.109,b*.109),(.776*h,a*.080,b*.080),
                                (.813*h,a*.153,b*.153),(.840*h,a*.120,b*.120)],"matte",8)
        p["shade"].lathe((0,0,0),[(.708*h,a,b),(.732*h,a,b),(.984*h,a*.402,b*.402),
                                 (h,a*.37,b*.37),(h,a*.30,b*.30),(.732*h,a*.89,b*.89)],
                         lambda j,i: "ochre" if j in (0,2) else "cream" if i%3 else "pottery",
                         n=12,caps=False)
    elif name == "fu_door":
        for x in (-a*.902,a*.902):
            wood.box((x,0,h*.504),(a*.197,b*2.02,h*1.007),"wood",.010)
        wood.box((0,0,h*.961),(a*2,b*2.02,h*.086),"wood",.011)
        wood.box((0,b*.07,h*.482),(a*1.598,b*1.01,h*.925),"deepwood")
        wood.box((0,-b*.542,h*.488),(a*.153,b*.22,h*.906),"wood")
        for q in (-1,1):
            wood.box((q*.716*a,-b*.564,h*.488),(a*.147,b*.24,h*.911),"wood")
        for t in (.078,.449,.885):
            wood.box((0,-b*.593,t*h),(a*1.53,b*.24,h*.086),"wood")
        for x in (-a*.385,a*.385):
            for z,height in ((.260,.255),(.665,.320)):
                panel=p["panel"]
                panel.box((x,-b*.488,z*h),(a*.515,b*.18,h*height),"wood",.015)
                panel.box((x,-b*.529,z*h),(a*.405,b*.11,h*(height-.033)),"deepwood",.010)
        p["knob"].box((a*.628,-b*.789,h*.463),(a*.142,b*.22,h*.084),"deepwood",.012)
        p["knob"].lump((a*.628,-b*1.025,h*.463),(a*.078,b*.258,h*.019),"brass",8,.005)
    elif name == "fu_window":
        a*=1.08
        h*=.88
        for x in (-a*.908,0,a*.908):
            width=a*(.153 if x else .128)
            wood.box((x,0,h*.5),(width,b*2.10,h),"wood",.010)
        for z in (.05,.50,.95):
            wood.box((0,0,z*h),(a*2.01,b*2.11,h*(.096 if z!=.50 else .058)),"wood",.010)
        for x in (-a*.48,a*.48):
            for z in (.265,.725):
                glass=p["glass"]
                glass.box((x,0,z*h),(a*.816,b*.91,h*.394),"glass")
                y=-b*.49
                glass.face(((x-a*.367,y,h*(z-.127)),(x-a*.211,y,h*(z-.171)),
                            (x+a*.367,y,h*(z+.115)),(x+a*.367,y,h*(z+.168))),"glint")
    elif name == "fu_clock":
        b*=1.45
        r=min(a,h/2)
        def circle(radius, y):
            return [(radius*math.sin(2*math.pi*(i+.5)/8),y,r+radius*math.cos(2*math.pi*(i+.5)/8))
                    for i in range(8)]
        case=p["case"]
        case.shell([circle(r*.93,b),circle(r*1.03,0),circle(r*1.03,-b*.74),
                    circle(r*.78,-b*.92),circle(r*.76,-b*.39)],"wood",caps=False)
        dial=p["dial"]
        dial.face(circle(r*.81,-b*.42)[::-1],"paper")
        for i in range(12):
            angle=i*math.tau/12
            x,z=r*.664*math.sin(angle),r+r*.664*math.cos(angle)
            dial.box((x,-b*.56,z),(r*.078,b*.062,r*(.111 if i%3==0 else .094)),"matte")
        g=p["hands"]
        for angle,length,width in ((-math.tau/6,.43,.061),(math.tau/6,.525,.045)):
            g.beam((0,-b*.698,r),(r*length*math.sin(angle),-b*.698,r*(1+length*math.cos(angle))),
                   r*width,b*.110,"matte")
        g.box((0,-b*.75,r),(r*.118,b*.105,r*.118),"iron",.004)


def bounds(obj):
    points=[obj.matrix_world@Vector(x) for x in obj.bound_box]
    return tuple(Vector(f(p[i] for p in points) for i in range(3)) for f in (min,max))


def body_sections(g, lo, hi, profile, color, n=10, jitter=0):
    centre=(lo+hi)*.5
    half=(hi-lo)*.5
    rings=[]
    for i,(station,wide,tall,offset) in enumerate(profile):
        y=centre.y+half.y*station
        z=centre.z+half.z*offset
        ring=[]
        for k in range(n):
            angle=k*math.tau/n
            ripple=1+jitter*math.sin(k*4.97+i*2.3)
            ring.append((centre.x+half.x*wide*math.cos(angle)*ripple,
                         y+jitter*half.y*.24*math.sin(k*3.14+i),
                         z-half.z*tall*math.sin(angle)*ripple))
        rings.append(ring)
    g.shell(rings,color)


def shorten_hooves(name,p,nodes):
    color={"horse":"horsehair","cow":"cowcream","sheep":"cowdark","pig":"pighide"}[name]
    for key in ("leg_FL","leg_FR","leg_RL","leg_RR"):
        lo,hi=bounds(nodes[key])
        mid=(hi+lo)*.5
        r=min(hi.x-lo.x,hi.y-lo.y)*.64
        height=hi.z-lo.z
        dy=.07 if key[4]=="R" else -.035
        leg=p[key]
        leg.branch([((mid.x,mid.y,lo.z+height*.101),r*.68),
                    ((mid.x,mid.y+dy,lo.z+height*.366),r*.78),
                    ((mid.x,mid.y,lo.z+height*.718),r*.82),
                    ((mid.x,mid.y,hi.z),r*1.24)], color,6)
        leg.box((mid.x,mid.y-r*.16,lo.z+height*.064),
                (r*1.89,r*2.0,height*.131),"cowdark" if name!="horse" else "mane",.008)
        if name in ("cow","pig"):
            leg.box((mid.x,mid.y-r*1.12,lo.z+height*.038),
                    (r*.19,r*.07,height*.077),"matte")


def cow_patches(p, lo, hi):
    g=p["spots"]
    body=p["body"]
    surface=BVHTree.FromPolygons(body.points,body.faces)
    centre=(lo+hi)*.5
    half=(hi-lo)*.5
    spots=[(-.66,.01,.25,.69),(-.11,.23,.31,.72),(.58,-.13,.28,.69),(-.32,1.50,.28,.47),
           (-.55,math.pi,.27,.69),(.04,math.pi+.37,.28,.67),(.61,math.pi-.21,.24,.61)]
    def on_body(y,angle):
        ray=Vector((math.cos(angle),0,math.sin(angle)))
        origin=Vector((centre.x,y,centre.z))
        hit, *_=surface.ray_cast(origin,ray)
        return (hit if hit is not None else origin+ray*half.x)+ray*.025
    for pos,angle,width,arc in spots:
        z=centre.y+half.y*pos
        rings=[[on_body(z,angle)]]
        for l in range(1,3):
            ring=[]
            for i in range(10):
                t=i*math.tau/10
                scallop=1+.11*math.sin(5*t+pos)+.09*math.cos(3*t+arc)
                ring.append(on_body(z+l/2*half.y*width*math.cos(t)*scallop,
                                    angle+l/2*arc*math.sin(t)*scallop))
            rings.append(ring)
        g.shell(rings,"cowdark",caps=False)


def beasts(name,nodes,p):
    body=p["body"]
    lo,hi=bounds(nodes["body"])
    mid=(lo+hi)*.5
    half=(hi-lo)*.5
    shorten_hooves(name,p,nodes)
    if name == "horse":
        body_sections(body,lo,hi,[(-1,.46,.52,.01),(-.83,.93,.94,0),
                                   (-.47,1.13,1.052,-.04),(-.02,.86,.86,-.047),
                                   (.39,1.01,1.01,.012),(.71,1.05,.96,.034),(1,.48,.52,.045)],
                      "horsehair",12)
        l,h=bounds(nodes["saddle"])
        c=(l+h)*.5
        a=max(.25,(h.x-l.x)*.63)
        b=max(.22,(h.y-l.y)*.70)
        z=max(c.z,hi.z-.022)
        saddle=p["saddle"]
        saddle.box((0,c.y,z+.041),(a*1.85,b*2.17,.107),"leather",.060)
        saddle.box((0,c.y,z+.092),(a*1.48,b*1.66,.087),"leatherlit",.057)
        for t in (-.83,.79):
            saddle.branch([((-a*.65,c.y+b*t,z+.091),.041),((0,c.y+b*t,z+.151),.060),
                           ((a*.65,c.y+b*t,z+.091),.041)],"leather",7)
        for sign in (-1,1):
            saddle.beam((sign*a*.63,c.y-b*.49,z+.054),(sign*a*1.04,c.y-b*.36,z-.25),
                        b*.78,.035,"leather",across=(1,0,0))
            saddle.beam((sign*a*.91,c.y,z-.036),(sign*a*1.37,c.y,z-.44),.047,.024,"leatherlit",across=(1,0,0))
            x=sign*a*1.39
            for y in (-.037,.037):
                p["buckle"].beam((x,c.y+y,z-.443),(x,c.y+y,z-.541),.018,.020,"rivet",across=(1,0,0))
            for zz in (-.443,-.541):
                p["buckle"].beam((x,c.y-.033,z+zz),(x,c.y+.033,z+zz),.017,.022,"rivet",across=(1,0,0))
        neck=p["neck"]
        a0,b0=bounds(nodes["neck"])
        c0=(a0+b0)*.5
        line=[(0,mid.y-half.y*.72,hi.z-.37),(0,c0.y+.15,c0.z-.12),(0,c0.y,c0.z-.023),
              (0,a0.y+.146,b0.z-.116)]
        neck.branch(list(zip(line,(.242,.231,.214,.145))),"horsehair",9)
        mane=p["mane"]
        ridge=[(x,y+.076,z+.105) for x,y,z in line]
        mane.branch(list(zip(ridge,(.10,.12,.112,.096))),"mane",6)
        for j in range(7):
            t=(j+.3)/7
            j0=min(2,int(t*3))
            q=Vector(ridge[j0]).lerp(Vector(ridge[j0+1]),t*3-j0)
            for side in (-1,1):
                mane.face((q+Vector((side*.038,-.070,.026)),q+Vector((side*.119,.094,-.037)),
                           q+Vector((side*.211,.111,-.275-.037*math.sin(j*8)))),"mane")
    elif name == "cow":
        body_sections(body,lo,hi,[(-1,.54,.62,.03),(-.81,.94,.91,.01),
                                   (-.46,1.02,.99,.01),(.08,1.11,1.07,-.03),
                                   (.62,1.06,1.025,-.025),(.86,.88,.88,0),(1,.56,.61,.09)],
                      "cowcream",12)
        cow_patches(p,lo,hi)
        udder=p["udder"]
        point=(mid.x,mid.y+half.y*.53,lo.z+.043)
        udder.lump(point,(half.x*.66,half.y*.30,.13),"pigskin",8,.075)
        for x in (-.094,.094):
            for y in (-.105,.105):
                udder.branch([((point[0]+x,point[1]+y,point[2]-.047),.036),
                              ((point[0]+x*1.04,point[1]+y,point[2]-.201),.022)],"pigskin",6)
    elif name == "sheep":
        head=nodes["head"]
        placement=head.matrix_world.copy()
        placement.translation.y-=.114
        head.matrix_world=placement
        bpy.context.view_layer.update()
        body_sections(body,lo,hi,[(-.95,.46,.54,.04),(-.72,.83,.87,-.025),(-.25,1.05,1.05,.012),
                                   (.37,1.07,1.0,-.04),(.76,.91,.91,-.034),(1,.54,.59,.025)],"wool",14,.085)
        rng=random.Random(254)
        for y,angles in ((-.66,3),(-.28,4),(.29,4),(.73,3)):
            for k in range(angles):
                t=math.tau*(k+.17*y)/angles
                x=half.x*math.cos(t)*.818
                z=half.z*math.sin(t)*.853
                r=rng.uniform(.84,1.17)
                shade="woolsun" if k%4==1 else "wool"
                body.lump((mid.x+x*.91,mid.y+half.y*y,mid.z+z*.91),(half.x*.27*r,half.y*.247*r,half.z*.29*r),
                          shade,5,.2)
        l,h=bounds(nodes["fleece_cap"])
        centre=(l+h)*.5
        span=(h-l)*.5
        cap=p["fleece_cap"]
        cap.lump(centre,(span.x*1.17,span.y*1.08,span.z*.92),"woolsun",8)
        for j in range(7):
            t=math.tau*j/7
            cap.lump(centre+Vector((math.cos(t)*span.x*.77,math.sin(t)*span.y*.61,span.z*.04)),
                     (span.x*.44,span.y*.43,span.z*.72),"wool",6)
    elif name == "pig":
        body_sections(body,lo,hi,[(-1,.57,.47,-.16),(-.76,.87,.82,-.04),
                                   (-.38,.99,1.04,.02),(.17,1.09,1.05,-.036),
                                   (.59,1.06,.98,-.013),(.84,.87,.83,.015),(1,.56,.48,.04)],
                      "pighide",12)
        tail=p["tail"]
        x,y,z=mid.x,hi.y-.022,hi.z-.142
        path=[((x,y,z),.031)]
        for i in range(15):
            t=i/14
            theta=4.96*t-1.37
            r=.102-.072*t
            path.append(((x+.033*t,hi.y+.093+r*math.cos(theta),z+.073+r*math.sin(theta)),.0215*(1-.54*t)))
        tail.branch(path,"pigskin",6)


def rebuild(name, family, meshes, dimensions, material):
    direct={obj.name:obj for obj in meshes}
    parts={key:Geometry() for key in direct}
    if family=="beasts":
        beasts(name,direct,parts)
    else:
        a,h,b=dimensions
        recipe={"terrain":terrain,"containers":containers,"furniture":furniture}[family]
        recipe(name,a/2,b/2,h,parts)
    edited=set()
    for name,built in parts.items():
        if not built.faces:
            for layer in direct[name].data.uv_layers:
                for point in layer.uv:
                    point.vector.x*=.5
            continue
        built.write(direct[name],material)
        edited.add(name)
    return {k:NEUTRAL for k in edited}

"""Reconstruct the lifted test decks and deep support frames seen from the upper entrance."""
from visual_fields import ChamberMesh


def dress_bomb_pit(level):
    mesh = ChamberMesh(luminous={"#a09767"})
    colors = ("#70756b", "#83857a", "#777c71", "#686f68")

    def tile_wall(x, y, z, cols, rows, along_z=False):
        for i in range(cols):
            for j in range(rows):
                pos = [x, y+j*.86, z+i*1.09] if along_z else [x+i*1.09, y+j*.86, z]
                mesh.box(pos, [.07,.84,1.06] if along_z else [1.06,.84,.07], colors[(2*i+j)%4])

    # Extend the already collidable raised laboratory floor down to the pit bed.
    for x in (-.39,3.69):
        tile_wall(x,-4.64,-10.38,8,7,True)
        for z in (-9.8,-7.6,-5.4,-3.3):
            mesh.rod([x,-4.72,z],[x,1.28,z+.05],.07,"#454d47",6)
            mesh.rod([x,-4.65,z],[x,.78,z+1.74],.055,"#575c52",6)
    tile_wall(-.02,-4.62,-2.84,4,7)
    tile_wall(-5.42,-4.63,.60,11,6)
    # Opposite the lip is a lit maintenance recess, with a separate checkered landing.
    for i in range(5):
        for j in range(3):
            mesh.box([-4.93+i*.76,-3.95,-3.75-j*.68],[.735,.12,.65],colors[(i+j)%4])
    tile_wall(-5.16,-3.59,-5.84,4,5)
    mesh.box([-3.55,-.23,-5.75],[3.25,.084,.13],"#a09767")
    for j in range(7):
        mesh.box([1.6,1.353,-3.30-j*.88],[3.99,.016,.86],colors[j%4])
        for x in (-.42,3.72):
            mesh.rod([x,-3.92,-3.0-j*.88],[x,1.22,-3.74-j*.88],.046,"#50554f",6)
    level["relay"].update(yaw=25,pitch=-25)
    level["items"].append(mesh.export("sp_a3_bomb_flings_pit"))

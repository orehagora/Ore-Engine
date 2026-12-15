import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import prop

W, D, H = 1.40, .70, .74


def build(R):
    w = R.part('wood', '#8a4a28')
    w.box((-W / 2, -D / 2, H - .05), (W / 2, D / 2, H), 'top')                      # slab, overhangs the carcass
    w.box((-W / 2 + .03, -D / 2 + .04, 0), (-W / 2 + .07, D / 2 - .03, H - .05), 'leg', faces='lfrb')   # left side panel
    w.box((W / 2 - .45, -D / 2 + .04, .04), (W / 2 - .03, D / 2 - .03, H - .05), 'ped', faces='lfrbu')   # drawer pedestal
    w.box((-W / 2 + .07, D / 2 - .07, .30), (W / 2 - .45, D / 2 - .05, H - .05), 'mod', faces='fb')      # modesty panel at the back
    m = R.part('metal', '#3a3a40')
    for i in range(3):                                                             # drawer handles stick out
        z = H - .05 - .11 - i * .205
        m.box((W / 2 - .30, -D / 2 + .015, z - .012), (W / 2 - .18, -D / 2 + .04, z + .012), 'handle', faces='lfrtu')
    m.box((W / 2 - .44, -D / 2 + .06, 0), (W / 2 - .04, D / 2 - .05, .04), 'plinth', faces='lfrb')


def paint(T):
    f = T('wood', 'ped').col('f')
    for i in range(3): f.frame(.06, .03 + i * .32, .94, .03 + i * .32 + .29, hi=1.12)   # three drawer fronts
    T('wood', 'top').col('f').hline(.5, .8)
    T('wood', 'top_c').frame(0, 0, 1, 1, m=.86, hi=1.06)
    T('wood', 'mod').col('f').mul(.82)


prop('desk', build, paint, tex=(128, 128), budget=(40, 350),
     describe='office writing desk, flat rectangular top slab, drawer pedestal with three drawers and handles on the right, side panel leg on the left, modesty panel at the back',
     tags=['desk', 'table', 'furniture', 'drawers', 'workstation', 'streamer', 'room'])

import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _common import *

R, C = .25, (0, 0, .42)
def sph(lat, lon, r=R): la, lo = math.radians(lat), math.radians(lon); return (C[0] + r * math.cos(la) * math.sin(lo), C[1] - r * math.cos(la) * math.cos(lo), C[2] + r * math.sin(la))
def build(K, M):
    b = K.part('body', None, C, uv='tube', color='#e8d8d0')
    b.tube([((0, -R * math.cos(a), C[2]), R * math.sin(a), R * math.sin(a)) for a in [math.radians(d) for d in (24, 50, 78, 104, 130, 156)]] + [((0, R, C[2]), 0, 0)], n=12, caps=(False, False))
    ir = K.part('glow_iris', 'body', (0, -R, C[2]), uv='front', color='#ff5020')
    ir.tube([((0, -R * 1.07, C[2]), 0, 0), ((0, -R * 1.02, C[2]), R * .25, R * .25), ((0, -R * math.cos(math.radians(24)), C[2]), R * math.sin(math.radians(24)) * 1.02, R * math.sin(math.radians(24)) * 1.02)], n=12, caps=(False, False))
    lid = K.part('lid', 'body', C, uv='front', color='#a04848')
    lats, lons = [28, 50, 70, 90, 112], [-78, -48, -16, 16, 48, 78]
    for i in range(4):  # the upper lid: a quarter shell over the top front of the ball, hinged on the side-to-side axis through the centre
        for j in range(5):
            # shell coordinates: lon swings side to side, lat climbs from the front up over the top
            g = lambda a, o: (C[0] + R * 1.06 * math.sin(math.radians(o)) * (1 if a < 100 else .96), C[1] - R * 1.06 * math.cos(math.radians(o)) * math.cos(math.radians(a)), C[2] + R * 1.06 * math.cos(math.radians(o)) * math.sin(math.radians(a)))
            lid.face([g(lats[i], lons[j]), g(lats[i], lons[j + 1]), g(lats[i + 1], lons[j + 1]), g(lats[i + 1], lons[j])], [(j / 5, i / 4), ((j + 1) / 5, i / 4), ((j + 1) / 5, (i + 1) / 4), (j / 5, (i + 1) / 4)])
    sp = K.part('spikes', 'body', C, uv='tube', color='#b03838')
    for k, a in enumerate((20, 65, 115, 160, 200, 250, 290, 340)):  # a crown of thorns around the ball, in the plane facing the viewer
        ca, sa = math.cos(math.radians(a)), math.sin(math.radians(a)); c0 = (C[0] + ca * R * .93, C[1] + .03, C[2] + sa * R * .93); tip = (C[0] + ca * R * 1.5, C[1] + .05, C[2] + sa * R * 1.5)
        sp.tube([(c0, .05, .05), (tip, 0, 0)], n=4, caps=(False, False), up=(0, -1, 0))
    t = K.part('tail_1', 'body', (0, .05, C[2] - R * .9), uv='tube', color='#b03838')
    t.tube([((0, .05, C[2] - R * .88), .06, .06), ((0, .09, .1), .035, .035), ((0, .05, .04), .02, .02), ((0, -.02, 0), 0, 0)], n=4, caps=(False, False))

def paint(P):
    P.fill('body', 'skin', base=1.15, round=.3, drop=.3, blobs=2)
    x, y, w, h = P.rect('body'); P.on('body'); import random; rnd = random.Random(4)
    for i in range(11):  # veins creeping forward from the back of the ball
        px, py = x + rnd.uniform(0, w), y + h * rnd.uniform(0, .25); pts = [(px, py)]
        for _ in range(4): px += rnd.uniform(-2.5, 2.5); py += h * .12; pts.append((px, py))
        P.line(pts, .6, 95, alpha=.75, blur=.2)
    P.on(None)
    P.fill('glow_iris', 'glow', rim=.2, drop=0); x, y, w, h = P.rect('glow_iris'); c = (x + w / 2, y + h / 2); P.on('glow_iris')
    for k in range(12): a = k * math.pi / 6; P.line([(c[0] + math.cos(a) * w * .12, c[1] + math.sin(a) * h * .12), (c[0] + math.cos(a) * w * .46, c[1] + math.sin(a) * h * .46)], .7, 170, alpha=.7)
    P.ring(c, w * .47, 1.4, 120, ry=h * .47); P.spot(c, w * .075, 20, ry=h * .3, blur=.2); P.on(None); P.px1.append((c[0] - w * .14, c[1] - h * .2, 255))
    P.fill('lid', 'skin', mode='panel', rim=.25, base=.85, drop=.3); P.band('lid', 0, .12, .6, blur=.4)
    for v in (.4, .62, .8): P.band('lid', v, v + .035, .75, blur=.35)
    P.fill('spikes', 'bone', round=.5, drop=.5, base=.95, cracks=0); P.fill('tail_1', 'skin', round=.5, drop=.4, base=.85)

run(__file__, 'floating_eye', 'enemy', build, paint, 'floating eyeball monster: veined ball with a big glowing iris and slit pupil on the front, heavy upper eyelid, crown of eight thorns around it, short nerve tail hanging below',
    ['eye', 'eyeball', 'beholder', 'floating', 'watcher', 'monster', 'enemy', 'magic'], rig='rigid_parts', tex=(128, 64), budget=(200, 600))

# Shared limb builders for this project's s_* streamer characters (ps1kit, FF8 class).
# Every character passes its own measurements; this only saves retyping the ring patterns.
# Parts made: thigh_L, shin_L, foot_L, uparm_L, forearm_L, hand_L (+ mirrored _R by limbs_mirror).
import os, sys
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from mathutils import Vector

PROJECT_OUT = r'assets\_build\actors'


def out(name):
    return os.path.join(PROJECT_OUT, name)


def leg(K, x, top, knee, ankle, r_top, r_knee, r_calf, r_ankle, c_thigh, c_shin, c_foot,
        foot=(.046, .048, .2), hem=None, splay=.016):
    """Hip ring at `top`, knee ring, calf ring (swelling at the back), ankle (or trouser hem) ring.
    r_* = (half width, half depth). hem = (half width, half depth): one extra flared ring just above the ankle ring
    (trousers over shoes). foot = (half width, heel height, length)."""
    kx = x + splay * .75; ax = x + splay
    th = K.part('thigh_L', 'hips', (x, 0, top - .02), uv='tube', color=c_thigh)
    th.tube([((x, 0, top), r_top[0], r_top[1]), ((kx, -.01, knee), r_knee[0], r_knee[1])], n=6, caps=(False, False))
    sh = K.part('shin_L', 'thigh_L', (kx, -.01, knee), uv='tube', color=c_shin)
    mid = knee - (knee - ankle) * .36
    path = [((kx, -.01, knee + .015), r_knee[0] * .97, r_knee[1] * .97),
            ((kx + (ax - kx) * .4, .004, mid), r_calf[0], r_calf[1], [1.14, 1.05, 1, .95, 1, 1.05])]
    if hem: path.append(((ax, .006, ankle + .03), hem[0], hem[1]))
    path.append(((ax, .008, ankle), r_ankle[0], r_ankle[1]))
    sh.tube(path, n=6, caps=(False, False))
    fw, fh, fl = foot
    ft = K.part('foot_L', 'shin_L', (ax, .008, ankle - .01), uv='side', color=c_foot)
    ft.tube([((ax, .05, fh), fw * .9, fh), ((ax + .004, -.05, fh * .9), fw, fh * .9),
             ((ax + .009, .05 - fl, fh * .55), fw * .82, fh * .55)], n=6, sq=.6, up=(0, 0, 1))


def hidden_leg(K, x, top, knee, ankle, r, c_leg, c_foot, foot=(.044, .045, .22)):
    """A leg hidden under a robe or long skirt: two cheap 4-corner tubes with tiny islands, then a real foot."""
    th = K.part('thigh_L', 'hips', (x, 0, top - .02), uv='tube', color=c_leg, island=(8, 8))
    th.tube([((x, 0, top), r, r), ((x + .01, -.01, knee), r * .8, r * .8)], n=4, caps=(False, False))
    sh = K.part('shin_L', 'thigh_L', (x + .01, -.01, knee), uv='tube', color=c_leg, island=(8, 8))
    sh.tube([((x + .01, -.01, knee + .015), r * .8, r * .8), ((x + .014, .008, ankle), r * .6, r * .6)], n=4, caps=(False, False))
    fw, fh, fl = foot; ax = x + .014
    ft = K.part('foot_L', 'shin_L', (ax, .008, ankle - .01), uv='side', color=c_foot)
    ft.tube([((ax, .05, fh), fw * .9, fh), ((ax + .004, -.05, fh * .9), fw, fh * .9),
             ((ax + .009, .05 - fl, fh * .55), fw * .82, fh * .55)], n=6, sq=.6, up=(0, 0, 1))


def arm(K, sh, el, wr, r_sh, r_up, r_el, r_wr, c_up, c_fore, c_hand, cuff=None, hand=1.0, sleeve_end=None, open_cuff=False):
    """sh, el, wr = (x, y, z) of shoulder joint, elbow, wrist on the left side (rest pose, arm hanging).
    r_sh = first (small, inside the torso) ring; r_up = second ring 2-3 cm lower; r_el elbow; r_wr wrist.
    cuff = (half w, half d): a ring stepping out at the wrist (a sleeve cuff). sleeve_end = z where a short sleeve
    ends on the upper arm (then the upper arm continues bare to the elbow)."""
    sh, el, wr = Vector(sh), Vector(el), Vector(wr)
    ua = K.part('uparm_L', 'torso', tuple(sh), uv='tube', color=c_up)
    p0 = sh + Vector((-.03, 0, -.012)); p1 = sh + Vector((.012, 0, -.05))
    path = [(tuple(p0), r_sh[0], r_sh[1]), (tuple(p1), r_up[0], r_up[1])]
    if sleeve_end:
        t = (p1.z - sleeve_end) / (p1.z - el.z); q = p1 + (el - p1) * t
        path.append((tuple(q), r_up[0] * .95, r_up[1] * .95)); path.append((tuple(q + (el - p1).normalized() * .012), r_el[0] * 1.05, r_el[1] * 1.05))
    path.append((tuple(el), r_el[0], r_el[1]))
    ua.tube(path, n=6, caps=(False, True))
    fa = K.part('forearm_L', 'uparm_L', tuple(el), uv='tube', color=c_fore)
    fp = [(tuple(el + Vector((0, 0, .015))), r_el[0] * .97, r_el[1] * .97), (tuple(wr + Vector((0, 0, .025))), r_wr[0], r_wr[1])]
    if cuff: fp.append((tuple(wr + Vector((0, 0, .005))), cuff[0], cuff[1]))
    fa.tube(fp, n=6, caps=(False, not open_cuff))
    k = hand; W = wr
    hd = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=c_hand, density=1.3)
    hd.tube([((W.x, W.y, W.z + .01 * k), .017 * k, .026 * k), ((W.x + .002 * k, W.y - .006 * k, W.z - .06 * k), .017 * k, .045 * k),
             ((W.x + .002 * k, W.y - .009 * k, W.z - .10 * k), .014 * k, .042 * k), ((W.x + .001 * k, W.y - .011 * k, W.z - .135 * k), .009 * k, .03 * k)],
            n=6, sq=.7, caps=(False, True))
    hd.tube([((W.x - .009 * k, W.y - .034 * k, W.z - .025 * k), .01 * k, .011 * k), ((W.x - .014 * k, W.y - .05 * k, W.z - .06 * k), .007 * k, .007 * k)],
            n=4, caps=(False, True))


def mirror_limbs(K):
    for a in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand'): K.mirror(a + '_L', a + '_R')


def relaxed_pose(K, head=(3, -3, -8), arm_out=12, elbow=(14, 26), knee=14):
    """Weight on the left leg, hips and torso tilted opposite ways, right knee bent with the foot out, arms hanging
    a little out with different elbow bends, backs of the hands turned half to the front. Only for the review
    renders: the game actor is exported unposed."""
    K.pose_part('hips', y=-4, z=-5).pose_part('torso', y=5, z=5, x=-1)
    K.pose_part('thigh_L', y=-3).pose_part('foot_L', z=8)
    K.pose_part('thigh_R', x=-7, y=4, z=-6).pose_part('shin_R', x=knee).pose_part('foot_R', x=-6, z=-14)
    K.pose_part('head', x=head[0], y=head[1], z=head[2])
    K.pose_part('uparm_L', y=-arm_out, x=-3).pose_part('forearm_L', x=-elbow[0])
    K.pose_part('uparm_R', y=arm_out + 2, x=2).pose_part('forearm_R', x=-elbow[1])
    for s, sx in (('L', 1), ('R', -1)):
        fa, hd = K.parts['forearm_' + s], K.parts['hand_' + s]
        along = K.where('hand_' + s, hd.pivot) - K.where('forearm_' + s, fa.pivot)
        K.orient('hand_' + s, along=tuple(along), side=(.55 * sx, -.85, 0), side_rest=(sx, 0, 0))

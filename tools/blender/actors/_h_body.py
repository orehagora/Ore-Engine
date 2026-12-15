# Helpers for this project's h_* player characters (ps1kit, FF8 class). The limb builders are shared with the s_*
# characters (imported from _s_body, never edited); this file only adds what the h_ set needs on top.
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, hidden_leg, arm, mirror_limbs, relaxed_pose  # noqa: F401  (re-exported)
from mathutils import Vector


def hring(K, t, o, k=1.0, dy=0.0):
    """A ring round the hair's own outline at height t (0 chin .. 1 crown), o metres off it: for helmets and hoods."""
    L, R, F, B = (Vector(K.hair_point(a, t, o)) for a in (90, -90, 0, 180))
    return ((L.x + R.x) / 2, (F.y + B.y) / 2 + dy, max(L.z, F.z, B.z)), (L.x - R.x) / 2 * k, (B.y - F.y) / 2 * k


def shrink(part, zmin, zmax, cx, cy, k):
    """Scale a part's vertices between two heights towards (cx, cy) by k (a shorts hem stepping in to the bare knee)."""
    for v in part.verts:
        if zmin <= v.z <= zmax: v.x = cx + (v.x - cx) * k; v.y = cy + (v.y - cy) * k


def block_leg(K, x, top, knee, ankle, r_top, r_knee, r_ankle, c_thigh, c_shin, c_foot, foot=(.06, .07, .26)):
    """A squared-off leg (blocky sandbox look): 4-corner boxy rings, a cuffed boot top and a box boot."""
    th = K.part('thigh_L', 'hips', (x, 0, top - .02), uv='tube', color=c_thigh)
    th.tube([((x, 0, top), r_top[0], r_top[1]), ((x, -.004, knee), r_knee[0], r_knee[1])], n=4, sq=.4, caps=(False, False))
    sh = K.part('shin_L', 'thigh_L', (x, -.004, knee), uv='tube', color=c_shin)
    sh.tube([((x, -.004, knee + .015), r_knee[0] * .97, r_knee[1] * .97), ((x, 0, knee - (knee - ankle) * .55), r_ankle[0] * 1.15, r_ankle[1] * 1.15),
             ((x, .002, ankle + .02), r_ankle[0] * 1.15, r_ankle[1] * 1.15), ((x, .002, ankle), r_ankle[0], r_ankle[1])], n=4, sq=.4, caps=(False, False))
    fw, fh, fl = foot
    ft = K.part('foot_L', 'shin_L', (x, .002, ankle - .01), uv='side', color=c_foot)
    ft.tube([((x, .05, fh * .5), fw, fh * .5), ((x, .05 - fl, fh * .5), fw * .95, fh * .5)], n=4, sq=.4, up=(0, 0, 1))
    ft.tube([((x, .05, fh * 1.15), fw * .8, fh * .25), ((x, .05 - fl * .45, fh * .9), fw * .8, fh * .25)], n=4, sq=.4, up=(0, 0, 1), caps=(True, False))


def block_arm(K, sh, el, wr, r_sh, r_up, r_el, r_wr, c_up, c_fore, c_hand, cuff=None, hand=1.0):
    """A squared-off arm with a boxy mitten hand and a box thumb."""
    sh, el, wr = Vector(sh), Vector(el), Vector(wr)
    ua = K.part('uparm_L', 'torso', tuple(sh), uv='tube', color=c_up)
    ua.tube([(tuple(sh + Vector((-.03, 0, -.012))), r_sh[0], r_sh[1]), (tuple(sh + Vector((.012, 0, -.05))), r_up[0], r_up[1]), (tuple(el), r_el[0], r_el[1])],
            n=4, sq=.4, caps=(False, True))
    fa = K.part('forearm_L', 'uparm_L', tuple(el), uv='tube', color=c_fore)
    fp = [(tuple(el + Vector((0, 0, .015))), r_el[0] * .97, r_el[1] * .97), (tuple(wr + Vector((0, 0, .025))), r_wr[0], r_wr[1])]
    if cuff: fp.append((tuple(wr + Vector((0, 0, .005))), cuff[0], cuff[1]))
    fa.tube(fp, n=4, sq=.4, caps=(False, True))
    k = hand; W = wr
    hd = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=c_hand, density=1.3)
    hd.tube([((W.x, W.y, W.z + .01 * k), .022 * k, .034 * k), ((W.x + .002 * k, W.y - .006 * k, W.z - .07 * k), .024 * k, .044 * k),
             ((W.x + .002 * k, W.y - .008 * k, W.z - .125 * k), .02 * k, .036 * k)], n=4, sq=.4, caps=(False, True))
    hd.tube([((W.x - .012 * k, W.y - .036 * k, W.z - .025 * k), .011 * k, .011 * k), ((W.x - .016 * k, W.y - .052 * k, W.z - .065 * k), .009 * k, .009 * k)],
            n=4, sq=.5, caps=(False, True))


def strand(K, name, parent, pts, radii, color, n=5, flat=1.0, up=None):
    """A tapered solid strand (ponytail, bandana tail, tail, ear): pts root first, one radius per point (0 = tip).
    flat < 1 flattens it front-to-back (its depth is radius * flat)."""
    p = K.part(name, parent, tuple(pts[0]), uv='tube', color=color)
    p.tube([(tuple(q), r, r * flat) for q, r in zip(pts, radii)], n=n, caps=(False, radii[-1] > 0), up=up)
    return p

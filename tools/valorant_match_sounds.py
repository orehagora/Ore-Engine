#!/usr/bin/env python3
"""Valorant match run 71207, job S1: the 51 non-voice cues of the realistic_foley plan. numpy only, fixed seed, no playback.

    python tools/valorant_match_sounds.py          render assets/sounds/valorant/valorant_<id>.wav + register in sounds.json
    python tools/valorant_match_sounds.py --check  measure files only

Foley is synthesised (filtered noise, damped metal modes, formant grunts, convolution tails); music is synth pads,
bass, arps and a hybrid kit. Loops are built circular (periodic LFOs, FFT noise) or folded so the seam is continuous.
The 3 voice cues (voice_line, announcer_call, announcer_countdown) belong to job V1 and are not made here.
"""
import json, os, sys, wave
import numpy as np

SR = 44100
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'valorant')
REG = os.path.join(ROOT, 'assets', 'sounds', 'sounds.json')
PLAN = os.path.join(ROOT, 'library', 'matching', 'out', 'valorant.json')
N = lambda s: int(round(s * SR))
mtof = lambda m: 440.0 * 2 ** ((np.asarray(m, dtype=float) - 69) / 12)
rng = np.random.RandomState(71207)

# ---------------------------------------------------------------- building blocks
def S(sec): return np.zeros(N(sec))
def T(n): return np.arange(n) / SR

def bp(x, lo=None, hi=None):
    X = np.fft.rfft(x); f = np.fft.rfftfreq(len(x), 1 / SR); m = np.ones_like(f)
    if lo: m = m / (1 + (lo / np.maximum(f, 1e-9)) ** 4)
    if hi: m = m / (1 + (f / hi) ** 4)
    return np.fft.irfft(X * m, len(x))

def nz(n, lo=None, hi=None):
    x = bp(rng.randn(n), lo, hi); return x / max(abs(x).max(), 1e-9)

def ex(n, tau, a=0.001, r=0.002):
    t = T(n); e = np.minimum(t / a, 1.0) * np.exp(-t / tau)
    k = min(N(r), n); e[-k:] *= np.linspace(1, 0, k); return e

def bell(n, peak=0.4):  # swell envelope peaking at fraction `peak`
    u = np.linspace(0, 1, n); return np.where(u < peak, np.sin(u / peak * np.pi / 2), np.cos((u - peak) / (1 - peak) * np.pi / 2)) ** 2

def swp(f0, f1, n): return f0 * (f1 / f0) ** np.linspace(0, 1, n)
def sinw(f, n=None):
    f = np.full(n, float(f)) if np.isscalar(f) else f
    return np.sin(2 * np.pi * np.cumsum(f) / SR)
def saw(f, n=None, harm=8):
    f = np.full(n, float(f)) if np.isscalar(f) else f
    ph = 2 * np.pi * np.cumsum(f) / SR
    return sum(np.sin(k * ph) / k for k in range(1, harm + 1)) * 0.6

def modes(n, spec):  # spec: (freq, amp, tau)
    t = T(n); return sum(a * np.sin(2 * np.pi * f * t) * np.exp(-t / tau) for f, a, tau in spec)

def put(buf, x, at):
    i = N(at)
    if i >= len(buf): return
    m = min(len(x), len(buf) - i); buf[i:i + m] += x[:m, None] if buf.ndim == 2 else x[:m]

def conv(x, ir):
    n = len(x) + len(ir); X = np.fft.rfft(x, n) * np.fft.rfft(ir, n); return np.fft.irfft(X, n)[:len(x)]

def verb(x, sec, tau, wet, lo=200, hi=6000):
    n = N(sec); ir = nz(n, lo, hi) * np.exp(-T(n) / tau); ir[:N(0.004)] *= np.linspace(0, 1, N(0.004))
    return x + wet * conv(x, ir) / np.sqrt((ir ** 2).sum())

def tone(buf, at, dur, f0, f1=None, vol=0.4, decay=None, harm=1):
    n = N(dur); f = swp(f0, f1 or f0, n)
    w = sinw(f) if harm == 1 else saw(f, harm=harm)
    put(buf, w * ex(n, decay or dur * 4, a=0.003, r=0.01) * vol, at)

def vowel(n, f0, forms, breath=0.15):
    ph = np.cumsum(f0) / SR % 1.0; src = (1 - ph) ** 3 * 2 - 1 + breath * rng.randn(n)
    return sum(a * bp(src, f - w, f + w) for f, w, a in forms)

def click(buf, at, f, vol, tau=0.004, n=0.03):
    put(buf, (modes(N(n), [(f, 1, tau), (f * 1.9, .5, tau * .7)]) + nz(N(n), 2000, 9000) * ex(N(n), tau * .6) * .5) * vol, at)

def metal(buf, at, vol, base=1200, tau=0.05, n=0.3):
    spec = [(base * r, a, tau * s) for r, a, s in ((1, 1, 1), (1.47, .7, .8), (2.09, .5, .6), (2.76, .4, .5), (3.51, .25, .4))]
    put(buf, modes(N(n), spec) * vol, at)

def thump(buf, at, f0, f1, vol, tau=0.06, n=0.4):
    put(buf, sinw(swp(f0, f1, N(n))) * ex(N(n), tau, a=0.002) * vol, at)

def fadeio(x, a=0.0004, r=0.003):
    x = x.copy(); n = len(x); k = min(N(a), n); x[:k] *= np.linspace(0, 1, k); k = min(N(r), n); x[-k:] *= np.linspace(1, 0, k); return x

# ---------------------------------------------------------------- music
def pad(buf, at, dur, midis, vol, harm=5):
    n = N(dur + 0.5); t = T(n)
    env = np.minimum(t / 0.3, 1.0) * np.where(t < dur, 1.0, np.exp(-(t - dur) / 0.12))
    for m in midis:
        for ch, det in ((0, 6), (1, -6)):
            f = mtof(m + det / 100)
            w = sum(np.sin(2 * np.pi * k * f * t) / k ** 1.3 for k in range(1, harm + 1))
            i = N(at); k = min(n, len(buf) - i)
            if k > 0: buf[i:i + k, ch] += (w * env * vol)[:k]

def kick(buf, at, vol=0.8): thump(buf, at, 140, 42, vol, 0.09, 0.25)
def snare(buf, at, vol=0.5):
    n = N(0.18); x = nz(n, 1500, 9000) * ex(n, 0.06) * .8 + sinw(swp(220, 160, n)) * ex(n, 0.04) * .5; put(buf, x * vol, at)
def hat(buf, at, vol=0.2, tau=0.02): n = N(0.08); put(buf, nz(n, 7000, 16000) * ex(n, tau, a=0.0005) * vol, at)

def fold(buf, n):
    out = buf[:n].copy(); tail = buf[n:]; out[:len(tail)] += tail[:n]; return out

def mono2(x): return np.stack([x, x], 1)

def song(nb, bpm, prog, kicks, snares, hats, bass, arp, vols, arp_harm=4, lead=None):
    beat = 60 / bpm; step = beat / 4; total = nb * 4 * beat
    buf = np.zeros((N(total) + N(2.0), 2)); pv, bv, av, dv = vols
    for b in range(nb):
        t0 = b * 4 * beat; root, ch = prog[b % len(prog)]
        pad(buf, t0, 4 * beat, [root + 12 + c for c in ch], pv)
        for s in range(16):
            ts = t0 + s * step
            if kicks[s] == 'x': kick(buf, ts, dv * (.15 if b == 0 and s == 0 else 1))
            if snares[s] == 'x': snare(buf, ts, dv * .6)
            if hats[s] == 'x': hat(buf, ts, dv * .25 * (1 if s % 4 == 0 else .6))
            if bass[s] != '.' and not (b == 0 and s == 0):
                f = mtof(root - 12 + {'1': 0, '2': 12, '5': 7}[bass[s]]); n = N(step * 1.8)
                x = (sinw(f, n) + .4 * sinw(f * 2, n)) * ex(n, 0.3, a=0.004); put_st(buf, x * bv, ts)
            if arp[s] != '.':
                ci = int(arp[s]); m = root + 24 + ch[ci % len(ch)] + (12 if ci >= len(ch) else 0); n = N(step * 1.6)
                x = saw(mtof(m), n, arp_harm) * ex(n, 0.1, a=0.002) * av; put_st(buf, x, ts, pan=(s % 2) * .5 + .25)
        if lead and lead[b % len(lead)]:
            for k, d in enumerate(lead[b % len(lead)]):
                if d:
                    n = N(beat * .9); x = saw(mtof(root + 24 + ch[0] + d - 1 + 12), n, 6) * ex(n, 0.35, a=0.01) * av * 1.2
                    put_st(buf, x, t0 + k * beat, pan=.5)
    return fold(buf, N(total))

def put_st(buf, x, at, pan=.5):
    i = N(at); m = min(len(x), len(buf) - i)
    if m > 0: buf[i:i + m, 0] += x[:m] * (1 - pan) * 1.4; buf[i:i + m, 1] += x[:m] * pan * 1.4

def bgm_menu():  # 100 bpm, 40 bars = 96 s, 8-bar progression x5, ends into bar 1
    prog = [(45, (0, 3, 7, 10)), (41, (0, 4, 7, 11)), (48, (0, 4, 7, 11)), (43, (0, 4, 7, 10)),
            (45, (0, 3, 7, 10)), (41, (0, 4, 7, 11)), (50, (0, 3, 7, 10)), (40, (0, 4, 7, 10))]
    return song(40, 100, prog, 'x.......x.x.....', '....x.......x...', 'x.x.x.x.x.x.x.xx', '1..1..2.1..1..5.',
                '0.2.1.3.0.2.1.3.', (0.07, 0.35, 0.09, 0.5), lead=[(0, 0, 8, 0), (0, 0, 0, 0), (10, 8, 5, 0), (0, 0, 0, 0)])

def bgm_select():  # 120 bpm, 30 bars = 60 s, 6-bar progression x5
    prog = [(40, (0, 3, 7)), (40, (0, 3, 7)), (36, (0, 4, 7)), (43, (0, 4, 7)), (38, (0, 3, 7)), (41, (0, 4, 7))]
    return song(30, 120, prog, 'x...x...x...x...', '....x.......x..x', 'xxxxxxxxxxxxxxxx', '1.1.1.1.1.1.1.5.',
                '0.1.2.1.0.1.2.1.', (0.06, 0.4, 0.1, 0.45), arp_harm=3)

def bgm_danger():  # 140 bpm, 26 bars ~ 44.6 s, no loop: rises, hangs and fades in the last bar
    nb = 26; beat = 60 / 140; step = beat / 4; total = nb * 4 * beat
    buf = np.zeros((N(total) + N(1.0), 2))
    for b in range(nb):
        t0 = b * 4 * beat; u = b / (nb - 1); root = 45 + (b // 4)
        pad(buf, t0, 4 * beat, [root + 12, root + 15, root + 19], 0.05 + .06 * u)
        for s in range(16):
            ts = t0 + s * step; ch = [0, 3, 7, 12][s % 4] + (12 if s % 8 >= 4 else 0)
            n = N(step * 1.4); x = saw(mtof(root + 24 + ch), n, 3 + int(5 * u)) * ex(n, 0.07, a=0.002) * (0.26 + .22 * u)
            put_st(buf, x, ts, pan=.3 + .4 * (s % 2))
            if s % 4 == 0 or (u > .5 and s % 4 == 2): kick(buf, ts, 0.5 + .4 * u)
            if u > .25 and s in (4, 12): snare(buf, ts, .35 + .3 * u)
            if u > .5 or s % 2 == 0: hat(buf, ts, .1 + .15 * u)
            if s % 2 == 0:
                n = N(step * 2.4); put_st(buf, sinw(mtof(root - 12 + (12 if s % 4 else 0)), n) * ex(n, .2, a=.004) * .42, ts)
        if b >= nb - 4:  # riser
            n = N(4 * beat); put_st(buf, nz(n, 1500 + 3000 * 0, 12000) * np.linspace(0, 1, n) ** 2 * .12, t0)
    out = buf[:N(total)].copy(); k = N(1.6); out[-k:] *= np.linspace(1, 0, k)[:, None]; return out

# ---------------------------------------------------------------- jingles
def swell(n, f0, f1, vol=0.35):
    return saw(swp(f0, f1, n), harm=10) * np.linspace(0, 1, n) ** 2 * vol + nz(n, 2000, 12000) * np.linspace(0, 1, n) ** 3 * .25

def chord_stab(buf, at, dur, midis, vol, harm=8, tau=0.8):
    n = N(dur)
    for m in midis:
        for det in (-5, 5): put(buf, saw(mtof(m + det / 100), n, harm) * ex(n, tau, a=.004, r=.05) * vol, at)

def jingle_round_start():
    b = S(3.0); n = N(2.2); put(b, swell(n, 90, 520), 0)
    put(b, sinw(swp(300, 1500, n)) * np.linspace(0, 1, n) ** 3 * .2, 0)
    kick(b, 2.2, 1.0); thump(b, 2.2, 110, 30, .9, .35, 0.8); snare(b, 2.2, .7); put(b, nz(N(.8), 100, 3000) * ex(N(.8), .25) * .5, 2.2)
    return verb(b, .6, .25, .5)

def round_win():
    b = S(3.0); chord_stab(b, 0, 2.9, [60, 64, 67, 71, 74], .09, tau=.9); chord_stab(b, 0.0, 2.9, [48, 52], .08, tau=1.2)
    thump(b, 0, 90, 35, .9, .3, .8); put(b, nz(N(.3), 3000, 12000) * ex(N(.3), .08) * .3, 0)
    return verb(b, .8, .4, .4)

def round_lose():
    b = S(3.0)
    for m, d in ((60, 0), (63, 0), (67, 0)):
        n = N(2.9); f = swp(mtof(m - 12), mtof(m - 12) * 0.82, n); put(b, bp(saw(f, harm=8) * ex(n, 1.2, a=.01, r=.1), None, 900) * .3, 0)
    thump(b, 0, 70, 28, .8, .3, .8); put(b, bp(nz(N(.6), 40, 400), None, 300) * ex(N(.6), .2) * .5, 0)
    return verb(b, 1.0, .5, .4, 80, 2000)

def jingle_victory():
    b = S(6.0)
    for i, (at, ms, d) in enumerate([(0, [55, 59, 62], .55), (.6, [57, 61, 64], .55), (1.2, [59, 62, 66], .55), (1.8, [62, 66, 69], 1.0),
                                      (3.0, [57, 61, 64, 69], .55), (3.6, [59, 62, 66, 71], .55), (4.2, [64, 68, 71, 76], 1.7)]):
        chord_stab(b, at, d + (0 if i < 6 else .0), [m + 12 for m in ms], .07, harm=10, tau=d * 1.5)
        chord_stab(b, at, d, [ms[0] - 12], .1, tau=d * 1.5)
    for at in (0, .6, 1.2, 1.8, 3.0, 3.6): kick(b, at, .8)
    for at in (.3, .9, 1.5, 3.3, 3.9): snare(b, at, .5)
    for k in range(8): thump(b, 2.4 + k * .075, 160 - k * 8, 80, .5, .08, .2)
    kick(b, 4.2, 1.0); thump(b, 4.2, 100, 30, .9, .5, 1.0); snare(b, 4.2, .8); put(b, nz(N(1.5), 2000, 12000) * ex(N(1.5), .5) * .3, 4.2)
    return verb(b, 1.2, .6, .35)

def jingle_defeat():
    b = S(5.0)
    for i, m in enumerate((67, 63, 60, 55)):
        n = N(2.2); put(b, bp(saw(mtof(m), n, 6) + saw(mtof(m + .06), n, 6), None, 1800) * ex(n, 1.2, a=.1, r=.2) * .18, i * 0.8)
    thump(b, 0.0, 90, 40, .5, .15, .5); thump(b, 1.6, 80, 35, .4, .15, .5)
    return verb(b, 2.0, .9, .6, 150, 3500)

# ---------------------------------------------------------------- interface
def menu_move(): b = S(.1); tone(b, 0, .1, 1300, 1100, .35, .03); click(b, 0, 2500, .15, .002); return b
def menu_select():
    b = S(.3); click(b, 0, 3000, .35, .003); tone(b, .04, .26, 880, 1320, .4, .12); tone(b, .04, .26, 1760, 2640, .12, .1); return b
def menu_back(): b = S(.2); tone(b, 0, .2, 700, 300, .35, .08); click(b, 0, 1800, .1, .002); return b
def pause():
    b = S(.3); n = N(.3); x = nz(n, 60, 3000); sweep = np.linspace(1, 0, n) ** 2
    put(b, x * ex(n, .1, a=.002) * .5 * sweep + sinw(swp(130, 55, n)) * ex(n, .12) * .6, 0); return bp(b, None, 1500) * 2
def resume():
    b = S(.3); n = N(.22); put(b, nz(n, 200, 4000) * np.linspace(0, 1, n) ** 2 * ex(n, .5, a=.01) * .5, 0)
    put(b, sinw(swp(80, 200, n)) * np.linspace(0, 1, n) * .4, 0); click(b, .22, 2800, .5, .004); return b
def ui_buy():
    b = S(.3); metal(b, 0, .4, 2300, .05, .25); metal(b, .06, .3, 3400, .04, .22); tone(b, .08, .2, 1760, None, .18, .08); click(b, 0, 4000, .3, .002); return b
def ui_error():
    b = S(.25)
    for at in (0, .12):
        n = N(.1); put(b, bp(np.sign(sinw(95, n)) * 0.6 + sinw(190, n) * .3, None, 700) * ex(n, .2, a=.004, r=.01), at)
    return b
def chat_message(): b = S(.2); tone(b, 0, .09, 720, None, .35, .04); tone(b, .09, .11, 1080, None, .35, .05); return b
def ping_marker():
    b = S(.3); tone(b, 0, .3, 2600, 2500, .5, .045)
    for k, g in ((1, .35), (2, .15)): tone(b, k * .09, .2, 2600, 2500, .5 * g, .04)
    return b

# ---------------------------------------------------------------- movement and body
def footstep():
    b = S(.2); n = N(.1); put(b, bp(nz(n, 60, 700) * ex(n, .02, a=.001) * 1.0, None, 600), 0)
    thump(b, 0, 130, 60, .7, .03, .12); click(b, 0.0, 1500, .15, .003)
    put(b, nz(N(.09), 1500, 7000) * bell(N(.09), .3) * .22, .07); put(b, nz(N(.03), 3000, 9000) * ex(N(.03), .01) * .2, .0); return b
def jump():
    b = S(.2); n = N(.17); put(b, nz(n, 600, 5000) * bell(n, .35) * .35, 0)
    put(b, vowel(N(.12), swp(240, 200, N(.12)), [(900, 200, .2), (1800, 300, .1)], .5) * bell(N(.12), .3) * .35, .05)
    thump(b, .02, 120, 70, .5, .03, .1); click(b, .02, 900, .12, .004); return b
def land():
    b = S(.3); thump(b, 0, 110, 45, .9, .06, .3); put(b, bp(nz(N(.15), 40, 600), None, 600) * ex(N(.15), .04) * .7, 0)
    for at, f in ((.03, 1800), (.08, 2600), (.13, 2100), (.19, 3000)): metal(b, at, .09 * (1 - at * 2), f, .02, .08)
    put(b, nz(N(.12), 2000, 9000) * ex(N(.12), .05) * .12, .02); return b
def hurt():
    b = S(.3); n = N(.22); f = swp(150, 95, n) * (1 + .02 * np.sin(2 * np.pi * 30 * T(n)))
    g = vowel(n, f, [(550, 120, 1.0), (950, 200, .6), (2400, 400, .15)], .1) * ex(n, .12, a=.012, r=.04)
    put(b, g / max(abs(g).max(), 1e-9) * .6, .01); thump(b, 0, 90, 50, .6, .04, .15); put(b, bp(nz(N(.06), 100, 900)) * ex(N(.06), .02) * .4, 0); return b
def death():
    b = S(.8); thump(b, .05, 100, 40, .9, .08, .35); put(b, bp(nz(N(.3), 40, 700), None, 700) * ex(N(.3), .08) * .8, .05)
    for at, f, v in ((.14, 1700, .25), (.2, 2500, .2), (.27, 1300, .22), (.34, 3200, .13), (.45, 2100, .1)): metal(b, at, v, f, .03, .12)
    put(b, nz(N(.25), 500, 8000) * ex(N(.25), .07) * .2, .1)
    n = N(.38); x = vowel(n, swp(130, 80, n), [(500, 150, 1.0), (1000, 250, .5)], 1.2) * np.sin(np.linspace(0, np.pi, n)) ** 1.5
    put(b, x / max(abs(x).max(), 1e-9) * .22, .4); return verb(b, .25, .08, .15)
def heal():
    b = S(1.0); n = N(1.0); t = T(n); e = np.sin(np.linspace(0, np.pi, n)) ** 1.5
    for f, g in ((220, .4), (330, .25), (440, .3), (660, .2), (880, .12), (1320, .08)): put(b, sinw(f * (1 + .15 * t * (f > 400)), n) * e * g * (1 + .3 * np.sin(2 * np.pi * 6 * t)), 0)
    return b
def pickup():
    b = S(.4); metal(b, 0, .3, 1500, .03, .15); click(b, 0.0, 2200, .4, .004); put(b, nz(N(.1), 1000, 8000) * bell(N(.1), .3) * .25, .02)
    click(b, .17, 3500, .55, .003); metal(b, .17, .18, 2600, .015, .1); thump(b, 0, 150, 90, .3, .02, .08); return b
def dash():
    b = S(.3); n = N(.3); u = np.linspace(0, 1, n)
    x = nz(n, 300, 1200) * np.exp(-((u - .25) / .2) ** 2) + nz(n, 1200, 4500) * np.exp(-((u - .4) / .18) ** 2) * .8 + nz(n, 3000, 9000) * np.exp(-((u - .55) / .15) ** 2) * .4
    put(b, x * .6, 0); put(b, nz(N(.14), 200, 2500) * (rng.rand(N(.14)) * .5 + .5) * bell(N(.14), .3) * .3, .08); return b
def ability_cast():
    b = S(.6); n = N(.5); put(b, nz(n, 3000, 10000) * bell(n, .15) * .5, .03)
    thump(b, 0, 220, 90, .5, .03, .1); put(b, nz(N(.02), 500, 6000) * ex(N(.02), .006) * .6, 0)
    tone(b, 0, .35, 440, 435, .3, .12, harm=6); cr = S(.3)
    for t0 in np.sort(rng.rand(14) * .28): click(cr, t0, rng.uniform(2500, 6000), .35, .002, .01)
    put(b, bp(cr, 1500, None), .22); return b
def ability_ready(): b = S(.2); tone(b, 0, .2, 1760, 2093, .4, .08); tone(b, .05, .15, 2637, 3136, .25, .06); return b
def ability_denied():
    b = S(.2); n = N(.2); put(b, bp(np.sign(sinw(80, n)) * .5 + sinw(160, n) * .3, None, 450) * ex(n, .15, a=.006, r=.03), 0); return b

# ---------------------------------------------------------------- weapons and impacts
def melee_swing():
    b = S(.3); n = N(.26); u = np.linspace(0, 1, n)
    x = nz(n, 1500, 5000) * np.exp(-((u - .35) / .2) ** 2) + nz(n, 4000, 11000) * np.exp(-((u - .5) / .12) ** 2) * .6
    put(b, x * .6, .02); tone(b, 0, .25, 2400, 3600, .04, .1); return b
def melee_hit():
    b = S(.3); put(b, bp(nz(N(.16), 800, 5000)) * ex(N(.16), .035, a=.002) * .8, 0)
    put(b, bp(nz(N(.2), 150, 900)) * ex(N(.2), .06, a=.004) * .5, .01); thump(b, .01, 110, 60, .6, .05, .15); click(b, 0, 3000, .2, .003); return b
def gunshot():
    b = S(.4); put(b, nz(N(.05), 1500, 14000) * ex(N(.05), .008, a=.0003) * 1.0, 0)
    put(b, bp(nz(N(.2), 100, 2500)) * ex(N(.2), .045, a=.0005) * .8, 0); thump(b, 0, 170, 45, .9, .05, .25)
    click(b, 0, 2200, .3, .004); return verb(b, .3, .09, .3, 300, 7000)
def reload():
    b = S(1.5); click(b, .05, 1800, .45, .004); metal(b, .05, .2, 1600, .02, .1)
    put(b, bp(nz(N(.18), 800, 6000)) * bell(N(.18), .4) * .3, .15)                                    # magazine slides out
    put(b, bp(nz(N(.3), 500, 4000)) * bell(N(.3), .5) * .15, .45)                                       # pulling the next one
    thump(b, .62, 200, 100, .35, .02, .08); click(b, .62, 1200, .6, .006); metal(b, .64, .25, 1400, .03, .15)     # insert
    put(b, bp(nz(N(.22), 700, 5000)) * bell(N(.22), .6) * .4, .92); click(b, .92, 1000, .4, .003)    # rack back
    click(b, 1.16, 1500, .75, .005); metal(b, 1.16, .3, 1900, .03, .15); thump(b, 1.16, 180, 90, .3, .03, .1)  # release forward
    put(b, nz(N(.05), 1000, 5000) * ex(N(.05), .015) * .25, 1.22); return b
def bullet_impact():
    b = S(.2); put(b, nz(N(.03), 2000, 12000) * ex(N(.03), .006, a=.0003) * .9, 0); put(b, bp(nz(N(.12), 200, 3000)) * ex(N(.12), .02) * .6, 0)
    metal(b, 0, .12, 3300, .02, .12)
    for k in range(5): put(b, nz(N(.01), 3000, 10000) * ex(N(.01), .003) * .3, .02 + rng.rand() * .1)
    return b
def explosion():
    b = S(1.5); n = N(1.4); thump(b, 0, 100, 28, 1.0, .35, 1.0); put(b, bp(nz(n, 30, 1500)) * ex(n, .35, a=.003) * .9, 0)
    put(b, nz(N(.5), 800, 9000) * ex(N(.5), .09, a=.0008) * .7, 0)
    for k in range(60):
        t0 = .12 + rng.rand() ** 1.5 * 1.2; put(b, nz(N(.02), 1500, 9000) * ex(N(.02), .005) * rng.uniform(.1, .35) * np.exp(-t0 * 1.2), t0)
    for k in range(7): metal(b, .15 + rng.rand() * .9, .05 * rng.uniform(.4, 1), rng.uniform(900, 3500), .03, .1)
    return verb(b, 1.3, .5, .35, 80, 4000)
def shield_hit():
    b = S(.2); put(b, nz(N(.1), 1500, 9000) * ex(N(.1), .03, a=.0005) * .8, 0); metal(b, 0, .4, 2000, .05, .18); metal(b, 0, .2, 4200, .03, .15)
    n = N(.18); put(b, nz(n, 6000, 14000) * (np.sin(2 * np.pi * 220 * T(n)) > 0) * ex(n, .07) * .25, .01); return b
def headshot_hit():
    b = S(.2); put(b, nz(N(.04), 1500, 12000) * ex(N(.04), .008, a=.0003) * .9, 0)
    put(b, modes(N(.18), [(3300, 1, .09), (4950, .6, .07), (6600, .3, .05)]) * .5, .005); thump(b, 0, 200, 100, .3, .02, .05); return b
def hit_confirm():
    b = S(.1); put(b, bp(nz(N(.06), 200, 2500)) * ex(N(.06), .015, a=.0008) * .8, 0); thump(b, 0, 260, 150, .4, .02, .06); return b
def kill_confirm():
    b = S(.4); tone(b, 0, .12, 880, None, .4, .05); tone(b, .1, .3, 1320, 1330, .45, .13); tone(b, .1, .3, 2640, None, .15, .1); click(b, 0, 3500, .2, .002); return b
def dry_fire(): b = S(.1); click(b, 0, 2600, .5, .005); metal(b, 0, .12, 900, .015, .08); thump(b, 0, 300, 200, .15, .01, .03); return b
def weapon_draw():
    b = S(.4); put(b, nz(N(.22), 500, 5000) * bell(N(.22), .4) * .3, 0); thump(b, .1, 160, 100, .25, .02, .06)
    click(b, .27, 1700, .55, .004); metal(b, .27, .15, 1700, .02, .1); click(b, .33, 2400, .3, .003); return b

# ---------------------------------------------------------------- map objects
def door_open():
    b = S(2.0); n = N(1.85); t = T(n); e = np.minimum(t / .15, 1) * np.minimum((1.85 - t) / .25, 1)
    put(b, (saw(swp(48, 58, n), harm=10) * .5 + sinw(swp(96, 116, n)) * .2) * e * .5, 0)
    gr = nz(n, 150, 1400) * (.6 + .4 * np.sin(2 * np.pi * 17 * t)) * e; put(b, gr * .55, 0)
    for k in range(10): metal(b, .1 + rng.rand() * 1.5, .06, rng.uniform(300, 900), .04, .12)
    thump(b, 1.85, 90, 40, .9, .1, .35); metal(b, 1.85, .4, 520, .08, .15); click(b, 1.85, 1200, .5, .006, .05); return verb(b, .3, .1, .2)
def switch_press():
    b = S(.3); click(b, 0, 1200, .6, .006, .05); metal(b, 0, .25, 1100, .03, .12); thump(b, 0, 180, 90, .4, .03, .08)
    click(b, .08, 1800, .4, .004); n = N(.06); put(b, bp(np.sign(sinw(100, n)) * .5, 80, 2000) * ex(n, .05) * .5, .1); return b
def door_break():
    b = S(1.0); put(b, nz(N(.6), 100, 8000) * ex(N(.6), .12, a=.001) * .9, 0); thump(b, 0, 120, 45, .8, .09, .3)
    for k in range(26):
        t0 = .03 + rng.rand() ** 1.4 * .85; f = rng.uniform(250, 1100)
        put(b, (modes(N(.07), [(f, 1, .02), (f * 2.3, .5, .015)]) + nz(N(.07), 800, 6000) * ex(N(.07), .01) * .4) * rng.uniform(.15, .5) * np.exp(-t0), t0)
    return verb(b, .5, .2, .3, 100, 5000)
def portal_enter():
    b = S(.8); n = N(.8); u = np.linspace(0, 1, n)
    put(b, nz(n, 300, 6000) * np.exp(-((u - .35) / .22) ** 2) * .5, 0); put(b, sinw(swp(60, 220, n)) * np.sin(np.pi * u) * .5 + sinw(swp(120, 440, n)) * np.sin(np.pi * u) * .2, 0)
    cr = S(.8)
    for t0 in np.sort(rng.rand(30) * .75): click(cr, t0, rng.uniform(2000, 7000), .3, .002, .01)
    put(b, cr * np.sin(np.pi * u) ** .5, 0); return fadeio(verb(b, .4, .15, .25), .001, .05)
def zipline_ride():  # periodic: pitch modulation integrates to a whole number of cycles, noise via circular FFT
    T0 = 1.5; n = N(T0); t = T(n); f0 = 900.0; a = 0.18
    ph = 2 * np.pi * (f0 * t + a * f0 * T0 / (2 * np.pi) * (1 - np.cos(2 * np.pi * t / T0)))
    w = sum(np.sin(k * ph) / k ** 1.5 for k in range(1, 5)) * .25 * (1 + .3 * np.sin(2 * np.pi * 4 * t / T0))
    rat = nz(n, 200, 1800) * (.5 + .5 * np.sin(2 * np.pi * 12 * t / T0)) * .35 + nz(n, 3000, 9000) * .12
    return w + rat

# ---------------------------------------------------------------- the device
def bomb_plant():
    b = S(4.0); t0 = 0.0; k = 0
    while t0 < 3.3:
        f = 1500 + 90 * k; tone(b, t0, .06, f, None, .4, .03); click(b, t0, 3500, .15, .002); t0 += max(.07, .3 - k * .017); k += 1
    thump(b, 3.45, 120, 45, .9, .1, .35); metal(b, 3.45, .5, 700, .12, .5); click(b, 3.45, 900, .6, .006, .06); metal(b, 3.58, .3, 1100, .08, .3)
    return verb(b, .5, .2, .2)
def bomb_defuse():
    b = S(7.0); n = N(6.1); t = T(n)
    put(b, sinw(swp(300, 800, n) * (1 + .012 * np.sin(2 * np.pi * 7 * t))) * .13 * np.minimum(t / .3, 1) + sinw(swp(600, 1600, n)) * .04, 0)
    tt = .25
    while tt < 6.0:
        click(b, tt, rng.uniform(1500, 3200), .3, .004); metal(b, tt, .05, rng.uniform(1500, 2500), .015, .08); tt += rng.uniform(.18, .5)
    tone(b, 3.45, .5, 1568, None, .3, .2); tone(b, 3.45, .5, 2349, None, .15, .2)
    n2 = N(.8); put(b, sinw(swp(900, 50, n2)) * ex(n2, .4, a=.005, r=.05) * .5, 6.15); click(b, 6.15, 800, .4, .005, .05)
    return verb(b, .4, .15, .2)
def bomb_tick():  # loop: beeps with an interval that shrinks from 1.2 s to 0.14 s; both ends silent
    b = S(45.0); t0 = 0.2; u = 0.0
    while t0 < 44.7:
        v = t0 / 45; tone(b, t0, .07, 2000, None, .5, .035); t0 += 1.2 * (0.14 / 1.2) ** (v ** 1.2)
    return b
def ambience_area():  # circular: FFT noise is periodic, every LFO has a whole number of cycles in 60 s
    n = N(60); t = T(n); st = []
    for _ in range(2):
        wind = bp(rng.randn(n), 90, 700) * (.55 + .25 * np.sin(2 * np.pi * 3 * t / 60 + rng.rand() * 6) + .2 * np.sin(2 * np.pi * 11 * t / 60 + rng.rand() * 6))
        hiss = bp(rng.randn(n), 1500, 5000) * (.15 + .1 * np.sin(2 * np.pi * 5 * t / 60 + rng.rand() * 6))
        rum = bp(rng.randn(n), 30, 120) * .7
        city = bp(rng.randn(n), 250, 900) * (.1 + .08 * np.sin(2 * np.pi * 7 * t / 60 + rng.rand() * 6))
        x = wind / abs(wind).max() + hiss / abs(hiss).max() * .5 + rum / abs(rum).max() * .5 + city / abs(city).max() * .25; st.append(x)
    amb = np.stack(st, 1)
    for k in range(7):  # distant bird chirps, kept clear of the seam
        t1 = 4 + rng.rand() * 52; m = N(.12); u = np.linspace(0, 1, m)
        c = sinw(swp(rng.uniform(2800, 3800), rng.uniform(4200, 5200), m)) * np.sin(np.pi * u) ** 2 * .05
        i = N(t1); amb[i:i + m, :] += c[:, None] * rng.uniform(.4, 1, 2)
    return amb

# ---------------------------------------------------------------- ultimate
def ultimate_ready():
    b = S(1.0); n = N(1.0); u = np.linspace(0, 1, n)
    put(b, swell(n, 150, 900, .3) * np.sin(np.pi * u * .9 + .1) ** .6, 0)
    for k, f in enumerate((1320, 1760, 2349, 3136)): tone(b, .4 + k * .08, .4, f, None, .15, .15)
    return fadeio(b, .001, .06)
def ultimate_cast():
    b = S(1.5); thump(b, 0, 130, 32, 1.0, .3, .9); put(b, bp(nz(N(1.2), 30, 800)) * ex(N(1.2), .4) * .5, 0)
    n = N(1.3); u = np.linspace(0, 1, n); put(b, nz(n, 400, 12000) * (np.exp(-((u - .15) / .15) ** 2)) * .5, .05)
    for k, f in enumerate((220, 330, 495, 740)): put(b, sinw(swp(f, f * 2.2, N(1.1))) * ex(N(1.1), .5, a=.02) * .13, .03 * k)
    put(b, nz(N(.6), 3000, 14000) * ex(N(.6), .2, a=.01) * .25, .08); return verb(b, 1.0, .45, .45)

CUES = [('bgm_menu', bgm_menu, True, 'music', 'title menu'), ('bgm_select', bgm_select, True, 'music', 'character select'),
    ('jingle_round_start', jingle_round_start, False, 'jingle', 'buy phase ends and barriers drop'), ('bgm_danger', bgm_danger, False, 'music', 'after the device is planted'),
    ('round_win', round_win, False, 'jingle', "the player's team wins a round"), ('round_lose', round_lose, False, 'jingle', "the player's team loses a round"),
    ('jingle_victory', jingle_victory, False, 'jingle', 'match won'), ('jingle_defeat', jingle_defeat, False, 'jingle', 'match lost'),
    ('menu_move', menu_move, False, 'sfx', 'cursor moves over a button'), ('menu_select', menu_select, False, 'sfx', 'a menu button or pick is confirmed'),
    ('menu_back', menu_back, False, 'sfx', 'leaving a panel'), ('pause', pause, False, 'sfx', 'the game is paused'), ('resume', resume, False, 'sfx', 'the game resumes'),
    ('ui_buy', ui_buy, False, 'sfx', 'an item is bought'), ('ui_error', ui_error, False, 'sfx', 'a buy is refused for lack of credits'),
    ('chat_message', chat_message, False, 'sfx', 'a team chat line or bot answer appears'), ('ping_marker', ping_marker, False, 'sfx', 'a ping is placed'),
    ('footstep', footstep, False, 'sfx', 'a running player steps'), ('jump', jump, False, 'sfx', 'a player jumps'), ('land', land, False, 'sfx', 'a player lands'),
    ('hurt', hurt, False, 'sfx', 'the player takes damage'), ('death', death, False, 'sfx', 'a player dies'), ('heal', heal, False, 'sfx', 'health is restored'),
    ('pickup', pickup, False, 'sfx', 'a weapon or orb is picked up'), ('dash', dash, False, 'sfx', 'a dash ability moves a player'),
    ('ability_cast', ability_cast, False, 'sfx', 'any ability is used'), ('ability_ready', ability_ready, False, 'sfx', 'a signature ability recharges'),
    ('melee_swing', melee_swing, False, 'sfx', 'the knife is swung'), ('melee_hit', melee_hit, False, 'sfx', 'the knife hits a player'),
    ('gunshot', gunshot, False, 'sfx', 'any gun fires'), ('reload', reload, False, 'sfx', 'a gun reloads'), ('bullet_impact', bullet_impact, False, 'sfx', 'a shot hits a wall or floor'),
    ('explosion', explosion, False, 'sfx', 'a grenade, rocket or the device explodes'), ('shield_hit', shield_hit, False, 'sfx', "a shot hits a player's shield"),
    ('headshot_hit', headshot_hit, False, 'sfx', 'a shot hits a head'), ('hit_confirm', hit_confirm, False, 'sfx', "the player's shot hits a body"),
    ('kill_confirm', kill_confirm, False, 'sfx', 'the player gets a kill'), ('dry_fire', dry_fire, False, 'sfx', 'trigger pulled on an empty magazine'),
    ('weapon_draw', weapon_draw, False, 'sfx', 'a weapon is switched in'), ('door_open', door_open, False, 'sfx', 'a site door or rotating door moves'),
    ('switch_press', switch_press, False, 'sfx', 'a door switch is used'), ('door_break', door_break, False, 'sfx', 'a breakable door or wall is shot down'),
    ('portal_enter', portal_enter, False, 'sfx', 'a player uses a map teleporter'), ('zipline_ride', zipline_ride, True, 'sfx', 'a player rides a zip line'),
    ('bomb_plant', bomb_plant, False, 'sfx', 'the device is being planted'), ('bomb_defuse', bomb_defuse, False, 'sfx', 'the device is being defused'),
    ('bomb_tick', bomb_tick, True, 'sfx', 'the planted device counts down'), ('ambience_area', ambience_area, True, 'ambience', 'throughout a round'),
    ('ultimate_ready', ultimate_ready, False, 'sfx', "the player's ultimate is full"), ('ultimate_cast', ultimate_cast, False, 'sfx', 'an ultimate is used'),
    ('ability_denied', ability_denied, False, 'sfx', 'an ability key is pressed with no charge')]


# ---------------------------------------------------------------- batch 2: surfaces, weapon classes, device, countdown
def step_(surf):
    b = S(.2)
    if surf == 'stone':
        put(b, bp(nz(N(.1), 60, 700) * ex(N(.1), .02, a=.001), None, 600), 0); thump(b, 0, 130 * rng.uniform(.93, 1.07), 60, .7, .03, .12); click(b, 0, rng.uniform(1300, 1900), .3, .003)
        put(b, nz(N(.09), 1500, 7000) * bell(N(.09), .3) * .22, .07)
    elif surf == 'metal':
        thump(b, 0, 150, 70, .5, .03, .1); f = rng.uniform(650, 900); metal(b, 0, .6, f, .07, .2); metal(b, .07, .25, f * 1.3, .05, .12); click(b, 0, 2500, .3, .003)
    elif surf == 'sand':
        thump(b, 0, 90, 50, .4, .04, .1); put(b, nz(N(.16), 500, 5000) * bell(N(.16), .25) * .6, 0)
        for k in range(18): put(b, nz(N(.008), 2000, 9000) * ex(N(.008), .002) * rng.uniform(.1, .35), rng.uniform(.0, .15))
    else:  # wood
        thump(b, 0, 190, 100, .7, .04, .12); put(b, modes(N(.15), [(rng.uniform(240, 280), 1, .05), (430, .6, .04), (820, .3, .02)]) * .5, 0)
        click(b, 0, 1100, .35, .004); put(b, nz(N(.06), 800, 4000) * ex(N(.06), .015) * .2, .07)
    return b

def gun(crack, body, boomf, boomtau, tail, tau, wet, boomv=.9, lo=100, hi=2500, tailfloor=300):
    b = S(max(tail, .1)); put(b, nz(N(.05), 1500, 14000) * ex(N(.05), crack, a=.0003) * (1 if crack > 0 else 0), 0)
    put(b, bp(nz(N(.3), lo, hi)) * ex(N(.3), body, a=.0005) * .8, 0); thump(b, 0, boomf, boomf * .3, boomv, boomtau, .25); click(b, 0, 2200, .25, .004)
    return verb(b, tail, tau, wet, tailfloor, 7000)
def gun_pistol(): return gun(.005, .03, 220, .035, .35, .08, .25, .7, 200, 3500)
def gun_smg(): return gun(.004, .022, 260, .025, .3, .06, .2, .6, 300, 4500, 500)
def gun_shotgun(): return gun(.012, .12, 110, .1, .6, .2, .5, 1.0, 80, 2500, 150)
def gun_sniper(): return gun(.004, .08, 90, .15, .9, .4, .7, 1.0, 120, 4000, 120)
def gun_machinegun(): return gun(.007, .05, 140, .05, .3, .09, .25, .95, 120, 2000, 200)
def gun_suppressed():
    b = S(.25); put(b, bp(nz(N(.1), 300, 2500)) * ex(N(.1), .02, a=.002) * .5, 0); thump(b, 0, 150, 80, .35, .03, .1)
    put(b, nz(N(.15), 2500, 8000) * bell(N(.15), .15) * .1, 0); click(b, .0, 1500, .25, .004); return verb(b, .12, .05, .12)
def gunshot_far():
    b = S(1.5); n = N(1.4); put(b, bp(nz(n, 80, 900)) * ex(n, .4, a=.12) * .8, .18); thump(b, .18, 70, 35, .7, .15, .5)
    for at, g in ((.55, .35), (.9, .2), (1.2, .1)): put(b, bp(nz(N(.3), 100, 700)) * ex(N(.3), .1, a=.05) * g, at)
    return verb(b, .6, .3, .3, 80, 900)
def bomb_explode():
    b = S(3.0); thump(b, 0, 80, 22, 1.0, .6, 1.4); put(b, bp(nz(N(2.6), 25, 1200)) * ex(N(2.6), .7, a=.003) * 1.0, 0)
    put(b, nz(N(.9), 600, 9000) * ex(N(.9), .16, a=.0008) * .8, 0); put(b, bp(nz(N(1.2), 40, 400)) * ex(N(1.2), .5, a=.15) * .5, .3)
    for k in range(130):
        t0 = .15 + rng.rand() ** 1.3 * 2.4; put(b, nz(N(.025), 1200, 9000) * ex(N(.025), .006) * rng.uniform(.1, .4) * np.exp(-t0 * .8), t0)
    for k in range(14): metal(b, .2 + rng.rand() * 2, .05 * rng.uniform(.4, 1), rng.uniform(500, 3500), .04, .15)
    return verb(b, 2.0, .9, .45, 60, 3500)
def countdown_beep(): b = S(.15); tone(b, 0, .15, 1760, None, .5, .2, harm=2); click(b, 0, 4000, .12, .002); return b

CUES2 = [('footstep_%s_%s' % (sf, t), (lambda sf=sf: step_(sf)), False, 'sfx', 'a running player steps on %s (take %s)' % (sf, t), .2, .6)
         for sf in ('stone', 'metal', 'sand', 'wood') for t in 'ab']
CUES2 += [('gunshot_pistol', gun_pistol, False, 'sfx', 'a pistol fires', .35, .75), ('gunshot_smg', gun_smg, False, 'sfx', 'an SMG fires', .3, .75),
          ('gunshot_rifle', gunshot, False, 'sfx', 'a rifle fires', .4, .8), ('gunshot_shotgun', gun_shotgun, False, 'sfx', 'a shotgun fires', .6, .9),
          ('gunshot_sniper', gun_sniper, False, 'sfx', 'a sniper rifle fires', .9, .9), ('gunshot_machinegun', gun_machinegun, False, 'sfx', 'a machine gun fires', .3, .85),
          ('gunshot_suppressed', gun_suppressed, False, 'sfx', 'a suppressed gun fires', .25, .4), ('gunshot_far', gunshot_far, False, 'sfx', 'tail layer for a shot heard from far away', 1.5, .5),
          ('bomb_explode', bomb_explode, False, 'sfx', 'the device detonates', 3.0, .9), ('countdown_beep', countdown_beep, False, 'sfx', 'digital beep under announcer_countdown', .15, .5)]

PEAK = {'music': .6, 'jingle': .8, 'ambience': .3, 'sfx': .8}
PEAK_ID = {'menu_move': .35, 'chat_message': .35, 'ability_ready': .4, 'hit_confirm': .5, 'dry_fire': .45, 'footstep': .6, 'ability_denied': .45,
           'pause': .6, 'resume': .6, 'menu_back': .5, 'menu_select': .6, 'zipline_ride': .55, 'heal': .55,
           'ui_error': .4, 'portal_enter': .6, 'bomb_tick': .5, 'kill_confirm': .7}

def write(path, x, peak, loop):
    x = np.asarray(x, dtype=float)
    if not loop and x.ndim == 1: x = fadeio(x)
    if x.ndim == 2 and not loop: x = np.stack([fadeio(x[:, 0]), fadeio(x[:, 1])], 1)
    x = x - x.mean(0) if loop is False else x
    x = x / max(abs(x).max(), 1e-9) * peak
    pcm = np.round(x * 32767).astype('<i2')
    with wave.open(path, 'wb') as w:
        w.setnchannels(1 if x.ndim == 1 else 2); w.setsampwidth(2); w.setframerate(SR); w.writeframes(pcm.tobytes())

def register(rows):
    d = json.loads(open(REG, 'rb').read().decode('utf-8')); d.update(rows)    # only valorant_ keys are passed in
    open(REG, 'wb').write(json.dumps(d, indent=2).replace(chr(10), chr(13) + chr(10)).encode('utf-8')); json.loads(open(REG, 'rb').read().decode('utf-8'))

def measure(p, loop, want):
    w = wave.open(p); n = w.getnframes(); ch = w.getnchannels(); pcm = np.frombuffer(w.readframes(n), '<i2').reshape(n, ch).astype(float); sec = n / SR
    m = pcm.mean(1); act = m[abs(m) > 32767 * .01]; rms = 20 * np.log10(max(np.sqrt((act ** 2).mean()) if len(act) else 1, 1) / 32767)
    w20 = N(.02); seam = abs(m[0]) + abs(m[-1]); jump = abs(np.sqrt((m[:w20] ** 2).mean()) - np.sqrt((m[-w20:] ** 2).mean())) / 32767
    return dict(sec=sec, ch=ch, peak=int(abs(pcm).max()), clip=int((abs(pcm) >= 32767).sum()), rms=rms, seam=seam, rmsjump=jump, ok=abs(sec - want) <= .15 * want)

def main():
    os.makedirs(OUT, exist_ok=True)
    plan = {c['id'].replace('new:', ''): c for c in json.load(open(PLAN))['sound']['cues']}
    rows = {}
    allc = [(c, f, l, k, u, plan[c]['seconds'], None) for c, f, l, k, u in CUES] + CUES2
    for cid, fn, loop, kind, use, secs, pk in allc:
        p = os.path.join(OUT, 'valorant_%s.wav' % cid)
        if '--check' not in sys.argv: write(p, fn(), pk or PEAK_ID.get(cid, PEAK[kind]), loop)
        m = measure(p, loop, secs); assert cid not in plan or plan[cid]['loop'] == loop, cid
        print('%-19s %7.3fs want %-5s %s %dch peak %5d clip %d rms %6.1f dB%s' % (cid, m['sec'], secs, 'ok ' if m['ok'] else 'OFF', m['ch'], m['peak'], m['clip'], m['rms'],
              ('  seam |first|+|last|=%d rmsjump20ms=%.4f' % (m['seam'], m['rmsjump'])) if loop else ''))
        rows['valorant_' + cid] = {'files': ['res://assets/sounds/valorant/valorant_%s.wav' % cid], 'seconds': [round(m['sec'], 3)], 'loop': loop,
                                   'use': 'Valorant: %s (%s)' % (use, kind)}
    if '--check' not in sys.argv: register(rows)

if __name__ == '__main__': main()

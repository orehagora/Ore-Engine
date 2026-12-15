#!/usr/bin/env python3
"""Kilnfall original music + SFX generator (numpy only, headless).
Usage: python tools/kilnfall_sounds.py [id ...]     regenerate listed ids (group id or file stem) or all
Writes assets/sounds/kilnfall/*.wav (44100 Hz, mono, 16-bit), merges new ids into assets/sounds/sounds.json,
prints a measurement table. Everything is synthesized here; no samples, no existing melodies.
"""
import json, os, sys, wave
import numpy as np

SR = 44100
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "assets", "sounds", "kilnfall")
SJ = os.path.join(ROOT, "assets", "sounds", "sounds.json")
T = lambda s: int(round(s * SR))
mf = lambda m: 440.0 * 2 ** ((m - 69) / 12.0)  # midi -> Hz


def tt(n): return np.arange(n) / SR
def rng(seed): return np.random.default_rng(seed)


def shape(n, f, lo=None, hi=None, order=4):
    """FFT-domain smooth band shaping of a signal."""
    X = np.fft.rfft(f, n); fr = np.fft.rfftfreq(n, 1 / SR); fr[0] = 1e-3
    g = np.ones_like(fr)
    if hi: g = g / (1 + (fr / hi) ** order)
    if lo: g = g / (1 + (lo / fr) ** order)
    return np.fft.irfft(X * g, n)


def noise(n, seed, lo=None, hi=None):
    x = rng(seed).standard_normal(n)
    return shape(n, x, lo, hi) if (lo or hi) else x


def decay(n, tau, atk=0.0008):
    t = tt(n); return np.exp(-t / tau) * np.minimum(1, t / atk)


def sine(f, n, ph=0.0): return np.sin(2 * np.pi * f * tt(n) + ph)


def glide(f0, f1, n, curve=1.0):
    t = np.linspace(0, 1, n) ** curve
    return np.sin(2 * np.pi * np.cumsum(f0 + (f1 - f0) * t) / SR)


def marimba(f, n, tau=0.2, v=1.0):
    return v * decay(n, tau) * (sine(f, n) + 0.3 * decay(n, tau * 0.25) * sine(f * 3.98, n) + 0.08 * decay(n, tau * 0.1) * sine(f * 9.9, n))


def bell(f, n, tau=0.5, v=1.0, bright=1.0):
    par = [(0.5, .3, 1.0), (1, 1, 1.0), (1.002, .6, 1.0), (2.0, .55, .7), (2.4, .45, .6), (3.0, .3, .5), (4.07, .22 * bright, .4), (5.4, .13 * bright, .3), (6.8, .07 * bright, .2)]
    return v * sum(a * decay(n, tau * d, 0.001) * sine(f * r, n, i) for i, (r, a, d) in enumerate(par))


def clack(n, f, tau, seed, nz=0.7):
    """clay/wood tick: pinged sine + band noise burst"""
    return decay(n, tau) * (sine(f, n) + nz * noise(n, seed, f * 0.5, f * 2.5))


def thump(n, f0, f1, tau, v=1.0):
    t = tt(n); ph = 2 * np.pi * np.cumsum(f1 + (f0 - f1) * np.exp(-t / (tau * 0.4))) / SR
    return v * np.sin(ph) * decay(n, tau, 0.0005)


def sweep_noise(n, f0, f1, width, seed):
    """noise band whose centre glides f0->f1 (STFT overlap-add)"""
    x = rng(seed).standard_normal(n); W = 1024; H = 512
    out = np.zeros(n + W); win = np.hanning(W); fr = np.fft.rfftfreq(W, 1 / SR)
    for s in range(0, n, H):
        c = f0 * (f1 / f0) ** (s / max(n, 1))
        seg = np.zeros(W); m = min(W, n - s); seg[:m] = x[s:s + m]
        g = np.exp(-0.5 * (np.log2(np.maximum(fr, 1) / c) / width) ** 2)
        out[s:s + W] += np.fft.irfft(np.fft.rfft(seg * win) * g, W) * win
    return out[:n]


def horn(f0, f1, n):
    ph = 2 * np.pi * np.cumsum(np.linspace(f0, f1, n)) / SR
    return sum(np.sin(h * ph) / h ** 1.2 for h in range(1, 8))


def mix(n, *parts):
    y = np.zeros(n)
    for off, s, g in parts:  # (offset seconds, signal, gain)
        o = T(off); m = max(0, min(len(s), n - o)); y[o:o + m] += g * s[:m]
    return y


def finish(x, n, peak_db, fade=0.006, seed_fade=True):
    x = np.asarray(x[:n], float); x = x - x.mean()
    k = min(T(fade), n // 5); x[-k:] *= np.linspace(1, 0, k) ** 1.5 if seed_fade else 1
    x[:12] *= np.linspace(0, 1, 12)
    return x * 10 ** (peak_db / 20) / np.abs(x).max()


# ------------------------------------------------------------------ one-shots (tier peaks: 1:-3 2:-6 3:-9 4:-12 5:-16)
PEN = [74, 77, 79, 81, 84, 86, 89, 91, 93, 96]  # D minor pentatonic D F G A C ... for bell/stoke ladders
CUES = {}  # file stem -> (group id, seconds, tier peak dB, builder(n)->signal)


def cue(stem, group, sec, peak, fn): CUES[stem] = (group, sec, peak, fn)


for i, (L, f, s) in enumerate(zip("abc", (560, 640, 500), (11, 12, 13))):
    cue(f"snd_shift_{L}", "snd_shift", .04, -16, lambda n, f=f, s=s: clack(n, f, .009, s, .9))
for i in range(2):
    cue(f"snd_soft_drop_{'ab'[i]}", "snd_soft_drop", .05, -22,
        lambda n, i=i: decay(n, .02) * (noise(n, 70 + i, 600 + 150 * i, 1500 + 300 * i)) * np.hanning(n) ** .3)
cue("snd_turn", "snd_turn", .06, -12, lambda n: clack(n, 700, .02, 21, .5) + .5 * thump(n, 700, 480, .03))
cue("snd_turn_blocked", "snd_turn_blocked", .09, -12, lambda n: thump(n, 230, 150, .04) + .6 * decay(n, .015) * noise(n, 22, 100, 700))
for L, (f, s) in zip("abc", ((110, 31), (98, 32), (124, 33))):
    cue(f"snd_land_thud_{L}", "snd_land_thud", .12, -12,
        lambda n, f=f, s=s: mix(n, (0, decay(n, .004, .0003) * noise(n, s, 1500, 6000), 1.0), (0, thump(n, f * 1.5, f * .5, .05), 1.1), (0.0, clack(n, 330, .02, s + 5, .3), .4)))
cue("snd_land_soft", "snd_land_soft", .07, -12, lambda n: thump(n, 130, 70, .03) + .3 * decay(n, .01) * noise(n, 34, 300, 1800))
for L, (f, s) in zip("abc", ((2300, 41), (2700, 42), (2000, 43))):
    cue(f"snd_lock_tick_{L}", "snd_lock_tick", .05, -16, lambda n, f=f, s=s: decay(n, .006, .0003) * (noise(n, s, f * .6, f * 1.6) + .5 * sine(f * .7, n)))
cue("snd_hold", "snd_hold", .08, -12, lambda n: sweep_noise(n, 500, 1800, .5, 51) * np.hanning(n) ** .5 + .3 * decay(n, .01) * sine(900, n))
cue("snd_hold_denied", "snd_hold_denied", .11, -12, lambda n: decay(n, .07) * sum(np.sin(h * 2 * np.pi * 120 * tt(n)) / h for h in range(1, 6)) * (1 + .4 * sine(70, n)))


def fire(notes, extra):
    def fn(n):
        y = np.zeros(n)
        for k, (m, o) in enumerate(notes):
            b = marimba(mf(m), T(.3), .09) * .6 + bell(mf(m), T(.3), .12, bright=.5) * .5
            y = y + mix(n, (o, b, 1.0 + .1 * k))
        return y + extra(n)
    return fn


for L, (m, s) in zip("abc", ((86, 61), (89, 62), (91, 63))):
    cue(f"snd_fire_1_{L}", "snd_fire_1", .35, -9, fire([(m, 0)], lambda n, s=s: .15 * decay(n, .01) * noise(n, s, 3000, 9000)))
cue("snd_fire_2", "snd_fire_2", .45, -9, fire([(81, 0), (86, .09)], lambda n: .2 * thump(n, 160, 80, .06) + .15 * decay(n, .01) * noise(n, 64, 3000, 9000)))
cue("snd_fire_3", "snd_fire_3", .55, -9, fire([(77, 0), (81, .09), (86, .18)], lambda n: .35 * thump(n, 140, 60, .09) + .3 * sweep_noise(n, 800, 3000, .6, 65) * np.hanning(n)))
cue("snd_full_firing", "snd_full_firing", 1.2, -3, lambda n: mix(n, (0, bell(mf(50), n, .55, bright=1.3), 1.0), (0, bell(mf(62), n, .35), .5), (0, thump(n, 120, 50, .12), .6),
                                                              (0.05, sweep_noise(n, 500, 5000, .7, 66) * np.sin(np.linspace(0, np.pi * .9, n)) ** 2, 2.5)))
for k in range(7):
    cue(f"snd_stoke_{k + 1}", f"snd_stoke_{k + 1}", .25, -12, lambda n, k=k: marimba(mf(PEN[k]), n, .08) + .25 * bell(mf(PEN[k]), n, .06, bright=.3))
cue("snd_stoke_end", "snd_stoke_end", .3, -12, lambda n: decay(n, .12, .01) * noise(n, 71, 3500, 12000))
cue("snd_heat_up", "snd_heat_up", .12, -16, lambda n: np.sin(np.pi * np.linspace(0, 1, n)) ** 1.5 * glide(700, 1600, n))
cue("snd_heat_full", "snd_heat_full", .5, -6, lambda n: horn(146.8, 174.6, n) * np.minimum(1, tt(n) / .03) * np.where(tt(n) < .4, 1, 1) * (1 - .15 * np.cos(2 * np.pi * 5 * tt(n))))
cue("snd_flash_start", "snd_flash_start", .3, -9, lambda n: sweep_noise(n, 1200, 5500, .45, 81) * np.sin(np.pi * np.linspace(0, 1, n)) ** 1.2 * (1 + .5 * sine(34, n)))
for k in range(4):
    cue(f"snd_flash_bell_{k + 1}", f"snd_flash_bell_{k + 1}", .6, -6, lambda n, k=k: bell(392.0 * 2 ** (2 * k / 12), n, .22))  # exactly one whole tone per step
cue("snd_flash_denied", "snd_flash_denied", .2, -12, lambda n: mix(n, (0, thump(T(.1), 190, 140, .03), 1.0), (.09, thump(T(.1), 190, 140, .03), .85)))
cue("snd_overflow", "snd_overflow", .25, -9, lambda n: decay(n, .08, .001) * noise(n, 91, 2500, 9000) * (.6 + .4 * np.sign(sine(90, n))) + .8 * thump(n, 400, 150, .03))
cue("snd_danger_tick", "snd_danger_tick", .12, -12, lambda n: mix(n, (0, decay(n, .018, .0003) * (sine(1900, n) + .5 * sine(3700, n) + .4 * noise(n, 92, 1500, 5000)), 1.0)))
cue("snd_smothered", "snd_smothered", .9, -3, lambda n: thump(n, 100, 38, .22) + .5 * decay(n, .35, .02) * noise(n, 93, 1800, 9000) * np.linspace(1, 0, n) + .3 * decay(n, .01) * noise(n, 94, 200, 2500))
for k, m in enumerate((86, 93, 98)):
    cue(f"snd_star_{k + 1}", f"snd_star_{k + 1}", .4, -6, lambda n, m=m: bell(mf(m), n, .14))
cue("snd_budget_low", "snd_budget_low", .3, -12, lambda n: mix(n, (0, clack(T(.1), 900, .02, 95), 1.0), (.12, clack(T(.1), 800, .02, 96), .8)))
cue("snd_closing_bell", "snd_closing_bell", .9, -3, lambda n: bell(mf(84), n, .3, bright=1.4) + .5 * decay(n, .01) * noise(n, 97, 3000, 9000))
for k, f in enumerate((780, 1050, 1450)):
    cue(f"snd_mosaic_place_{k + 1}", "snd_mosaic_place", .15, -12, lambda n, f=f, k=k: decay(n, .035) * (sine(f, n) + .5 * sine(f * 2.76, n) * decay(n, .01)) + .3 * clack(n, f * 2, .004, 98 + k))
cue("snd_last_bell", "snd_last_bell", 2.2, -3, lambda n: mix(n, (0, bell(mf(50), n, 1.0, bright=1.2), 1.0), (0, bell(mf(62), n, .6), .45), (0, bell(mf(69), n, .4), .3), (0, thump(n, 100, 50, .1), .3)))
for k in range(10):
    cue(f"snd_level_bell_{k + 1}", f"snd_level_bell_{k + 1}", .5, -6, lambda n, k=k: bell(mf(62 + [0, 3, 5, 7, 10, 12, 15, 17, 19, 22][k]), n, .17))
cue("snd_toast", "snd_toast", .4, -9, lambda n: mix(n, (0, marimba(mf(81), n, .1) + .3 * bell(mf(81), n, .1), 1.0), (.14, marimba(mf(86), n, .12) + .3 * bell(mf(86), n, .12), .9)))
cue("snd_score_tick", "snd_score_tick", .02, -16, lambda n: decay(n, .004, .0002) * (sine(2400, n) + .4 * noise(n, 110, 2000, 8000)))
cue("snd_clean_kiln", "snd_clean_kiln", .9, -6, lambda n: mix(n, *[(.085 * j, bell(mf(m), T(.7), .13 + .1 * (j == 5)), 0.8 + .05 * j) for j, m in enumerate((74, 77, 79, 81, 84, 86))]))
cue("snd_cold_warn", "snd_cold_warn", .5, -12, lambda n: shape(n, (np.sign(sine(34, n) + .6 * sine(5.5, n)) * noise(n, 120, 60, 500)), 50, 700) * np.sin(np.pi * np.linspace(0, 1, n)) ** .7 + .4 * thump(n, 75, 60, .2) * np.sin(np.pi * np.linspace(0, 1, n)))
cue("snd_cold_push", "snd_cold_push", .35, -12, lambda n: shape(n, noise(n, 121) * (.5 + .5 * np.abs(sine(38, n))), 700, 3500) * np.sin(np.pi * np.linspace(0, 1, n)) ** .6 + mix(n, (0, thump(T(.12), 100, 55, .05), 1.0)))
cue("snd_ember_pop", "snd_ember_pop", .2, -12, lambda n: mix(n, (0, decay(n, .006, .0003) * noise(n, 130, 1500, 8000), 1.0), (.05, decay(n, .004, .0003) * noise(n, 131, 2000, 9000), .6), (.11, decay(n, .006, .0003) * noise(n, 132, 1000, 6000), .5), (0, decay(n, .03) * sine(520, n), .5)))
cue("snd_ready", "snd_ready", .25, -9, lambda n: bell(mf(81), n, .09, bright=.5))

SOUNDS = [(k, v) for k, v in CUES.items()]
USE = {
    "snd_shift": "column move (event shift)", "snd_soft_drop": "soft drop step (very quiet clay slide, fun monitor I02.2)", "snd_turn": "turn", "snd_turn_blocked": "turn refused",
    "snd_land_thud": "hard drop land", "snd_land_soft": "gravity land", "snd_lock_tick": "piece lock", "snd_hold": "hold swap", "snd_hold_denied": "hold refused",
    "snd_fire_1": "1 row fired", "snd_fire_2": "2 rows fired", "snd_fire_3": "3 rows fired", "snd_full_firing": "4 rows (Full Firing)", "snd_stoke_end": "Stoke streak broken",
    "snd_heat_up": "Heat gain", "snd_heat_full": "Heat gauge reaches 100", "snd_heat_hum": "gauge full, re-triggered every 60 frames", "snd_flash_start": "Flash ripple starts",
    "snd_flash_denied": "Flash refused", "snd_overflow": "overflow", "snd_danger_tick": "stack above 16, every 45 frames", "snd_smothered": "top-out",
    "snd_budget_low": "under 25% budget", "snd_closing_bell": "Rush 70 s", "snd_mosaic_place": "Last Bell mosaic tile (cycles 1,2,3)", "snd_last_bell": "Last Bell final tile",
    "snd_toast": "achievement / NEW BEST toast", "snd_score_tick": "score digit tick", "snd_clean_kiln": "Clean Kiln", "snd_cold_warn": "cold row preview (G5)",
    "snd_cold_push": "cold row push", "snd_ember_pop": "ember burst", "snd_ready": "READY beat"}
for k in range(7): USE[f"snd_stoke_{k + 1}"] = f"Stoke streak x{k + 2}"
for k in range(4): USE[f"snd_flash_bell_{k + 1}"] = f"Flash firing wave {k + 1} (5+ repeat 4), one whole tone up per step"
for k in range(3): USE[f"snd_star_{k + 1}"] = f"star {k + 1} fill"
for k in range(10): USE[f"snd_level_bell_{k + 1}"] = f"level-up (n-1 mod 10)+1 = {k + 1}"


# ------------------------------------------------------------------ hum (seamless one-shot) and loops
def heat_hum():
    n = SR  # 1000 ms; every partial has an integer number of cycles -> head and tail match
    t = tt(n); x = sine(55, n) + .6 * sine(110, n, 0) + .25 * sine(165, n) + .15 * sine(220, n)
    x *= 1 + .15 * np.sin(2 * np.pi * 3 * t)
    x -= x.mean(); return x * 10 ** (-16 / 20) / np.abs(x).max()


class Loop:
    """event mixer into a circular buffer of N samples: tails wrap onto the start, so the loop is seamless"""
    def __init__(s, n): s.n = n; s.y = np.zeros(n)
    def add(s, at, sig, g=1.0):
        i = int(round(at * SR)) % s.n; k = len(sig)
        while k > 0:
            m = min(k, s.n - i); s.y[i:i + m] += g * sig[len(sig) - k:len(sig) - k + m]; k -= m; i = 0


def drone(L, n, f1, f2, g):
    for f, a in ((f1, 1), (f2, .5), (f1 * 2, .25)):
        fq = max(1, round(f * n / SR)) * SR / n  # integer cycles over the loop
        L.y += g * a * np.sin(2 * np.pi * fq * tt(n)) * (1 + .12 * np.sin(2 * np.pi * 2 * tt(n) / (n / SR)))


def finish_loop(L, rms_db, peak_max=-3):
    y = L.y - L.y.mean(); g = 10 ** (rms_db / 20) / np.sqrt((y ** 2).mean()); y = y * g
    pk = np.abs(y).max()
    if pk > 10 ** (peak_max / 20): y = np.tanh(y / (10 ** (peak_max / 20))) * 10 ** (peak_max / 20) * .999 if False else y * 10 ** (peak_max / 20) / pk
    return y


KICK = lambda: thump(T(.25), 130, 48, .09) + .4 * decay(T(.25), .006) * noise(T(.25), 201, 800, 4000)
TICK = lambda s: decay(T(.06), .008, .0003) * noise(T(.06), s, 1800, 6000)
CLAY = lambda f, s: decay(T(.15), .03) * (sine(f, T(.15)) + .4 * noise(T(.15), s, f, f * 3))
MB = lambda m, d=.35, v=1: marimba(mf(m), T(d * 3 + .3), d, v)
ROOTS = {"Dm": 38, "Bb": 34, "Gm": 43, "A": 33, "F": 41, "C": 36}  # bass midi (D2, Bb1, G2, A1, F2, C2)
CH = {"Dm": (50, 53, 57), "Bb": (46, 50, 53), "Gm": (55, 58, 62), "A": (45, 49, 52), "F": (53, 57, 60), "C": (48, 52, 55)}
PROG = ["Dm", "Bb", "Gm", "A"]
MOTIF = (62, 65, 69, 67)  # D F A G (marimba figure)
# motif rearrangements: plain, in eighths up an octave, retrograde, inversion-ish, augmented
VAR = {
    "plain": lambda b: [(b + i, m + 12) for i, m in enumerate(MOTIF)],
    "eighth": lambda b: [(b + i * .5, m + 12) for i, m in enumerate(MOTIF)] + [(b + 2 + i * .5, m + 19 - 12 * (i > 1)) for i, m in enumerate(MOTIF)],
    "retro": lambda b: [(b + i, m + 12) for i, m in enumerate(MOTIF[::-1])],
    "invert": lambda b: [(b + i, 2 * 74 - (m + 12)) for i, m in enumerate(MOTIF)],
    "long": lambda b: [(b + 2 * i, m + 12) for i, m in enumerate(MOTIF)],
    "echo": lambda b: [(b + i * 1.5, m + 24) for i, m in enumerate(MOTIF)],
}


def bar_chords(L, t0, spb, chord, vel, arp=True, bass=True):
    for i, m in enumerate(CH[chord]):
        if arp: L.add(t0 + (i * .5) * spb, MB(m + 12, .22, vel * .5)); L.add(t0 + (2 + i * .5) * spb, MB(m + 12, .22, vel * .45))
    if bass: L.add(t0, MB(ROOTS[chord] , .5, vel * 1.2))


def music_title():
    bpm = 86; spb = 60 / bpm; bars = 20; n = T(bars * 4 * spb); L = Loop(n)
    drone(L, n, mf(38), mf(45), .22)
    plan = ["plain", None, "eighth", "retro", "long"]
    for ph in range(5):
        for b in range(4):
            bar_chords(L, (ph * 4 + b) * 4 * spb, spb, PROG[b], .5, arp=ph > 0 or b > 1)
        if plan[ph]:
            for beat, m in VAR[plan[ph]](ph * 16 + (4 if plan[ph] == "plain" else 0)): L.add(beat * spb, MB(m, .4, .8))
        if ph == 3: L.add((ph * 16 + 8) * spb, bell(mf(81), T(3), .8), .22)
        if ph == 4: L.add((ph * 16 + 14) * spb, bell(mf(74), T(3), 1.0), .3)  # long bell tail wraps into bar 1
    for ph in range(5): L.add((ph * 16) * spb, clay_hit(), .3)  # soft clay pulse on each phrase
    return finish_loop(L, -24), n


def clay_hit(): return thump(T(.3), 110, 55, .12)


def music_play():
    bpm = 104; spb = 60 / bpm; bars = 32; n = T(bars * 4 * spb); L = Loop(n)
    drone(L, n, mf(38), mf(45), .12)
    order = ["plain", "eighth", "retro", "invert", "long", "eighth", "echo", "plain"]
    for ph in range(8):
        for b in range(4):
            bar = ph * 4 + b; t0 = bar * 4 * spb
            for bt, g in ((0, 1.0), (2, .8)): L.add(t0 + bt * spb, KICK(), .45 * g)
            for q in range(8): L.add(t0 + (q + .5) * .5 * spb * 1.0 if False else t0 + (q * .5 + .25 * (q % 2)) * spb, TICK(300 + q), .12 + .06 * (q % 2 == 0))
            L.add(t0 + 1 * spb, CLAY(420, 300 + bar), .3); L.add(t0 + 3 * spb, CLAY(520, 400 + bar), .3)
            bar_chords(L, t0, spb, PROG[b], .55)
            if bar >= 16: L.add(t0, bell(mf(CH[PROG[b]][2] + 24), T(2.2), .6, bright=.6), .16)  # bell joins on bar 17
        for beat, m in VAR[order[ph]](ph * 16 + (0 if ph else 0) + (8 if order[ph] in ("plain", "echo") else 0)): L.add(beat * spb, MB(m, .4, .75))
        if ph >= 4: L.add((ph * 16 + 8) * spb, bell(mf(81 if ph % 2 else 77), T(2.5), .7), .2)
    return finish_loop(L, -22), n


def music_rush():
    segs = [(132, 38), (145, 12)]; t = 0; starts = []
    for bpm, nb in segs:
        for b in range(nb): starts.append((t, 60 / bpm)); t += 4 * 60 / bpm
    n = T(t); L = Loop(n); drone(L, n, mf(38), mf(45), .1)
    order = ["plain", "eighth", "echo", "eighth", "retro", "eighth", "long", "echo", "eighth", "plain", "echo", "eighth", "eighth"]
    for bar, (t0, spb) in enumerate(starts):
        ch = PROG[bar % 4]; hot = bar >= 38
        for q in range(8): L.add(t0 + q * .5 * spb, MB(ROOTS[ch] + (12 if q % 4 == 3 else 0), .1, .9 if q % 2 == 0 else .55))  # driving eighth bass ostinato
        for bt in range(4): L.add(t0 + bt * spb, KICK(), .5 if bt % 2 == 0 else .3)
        for q in range(8 if not hot else 16):
            st = .5 if not hot else .25; L.add(t0 + q * st * spb, TICK(500 + q + bar), .1 + (.07 if q % 2 else 0))
        L.add(t0 + 2.5 * spb, CLAY(600, 600 + bar), .3)
        if bar % 4 == 0:
            for beat, m in VAR[order[min((bar // 4), len(order) - 1)]](0): L.add(t0 + beat * spb, MB(m + (2 if hot else 0), .25, .8))
        if bar >= 2: L.add(t0 + (.5 if bar % 2 else 0) * spb, MB(CH[ch][2] + 12 + (2 if hot else 0), .15, .5))
        if hot or bar % 8 == 0: L.add(t0, bell(mf(CH[ch][1] + 24), T(1.5), .4, bright=.6), .15)
    return finish_loop(L, -21), n


def amb_kiln():
    n = T(30); r = rng(7)
    x = shape(n, r.standard_normal(n), 60, 500, 2) * 1.0 + .5 * shape(n, r.standard_normal(n), 400, 1800, 2) * (1 + .3 * np.sin(2 * np.pi * 3 * tt(n) / 30 * 1))
    x += .8 * sine(round(52 * 30) / 30, n)  # 52 Hz furnace hum, whole cycles over 30 s
    x *= 1 + .12 * np.sin(2 * np.pi * 7 * tt(n) / 30) + .08 * np.sin(2 * np.pi * 13 * tt(n) / 30)
    L = Loop(n); L.y = x
    for i in range(int(r.integers(55, 70))):  # faint crackle
        L.add(r.uniform(0, 30), decay(T(.02), .003, .0002) * noise(T(.02), 1000 + i, 1500, 9000) * 0.0 + decay(T(.02), .003, .0002) * r.standard_normal(T(.02)), .08 * r.uniform(.3, 1))
    cr = T(1.4); t = tt(cr)  # one distant cart-wheel creak (20-40 s rule: once per 30 s loop)
    creak = np.sin(2 * np.pi * np.cumsum(190 + 25 * np.sin(2 * np.pi * 3.2 * t)) / SR) * np.sin(np.pi * t / 1.4) ** 2 * (.6 + .4 * np.sign(np.sin(2 * np.pi * 22 * t)))
    L.add(17.3, shape(cr, creak, 120, 900), .08 * np.abs(x).max())
    y = L.y - L.y.mean(); return y * 10 ** (-26 / 20) / np.sqrt((y ** 2).mean()), n


LOOPS = {"mus_kiln_title": (music_title, "title and menus (S03-S08), calm marimba + drone, 86 BPM x 20 bars"),
         "mus_kiln_play": (music_play, "Day Shift and Orders music, 104 BPM x 32 bars, bell joins on bar 17"),
         "mus_kiln_rush": (music_rush, "Rush music, 132 BPM x 38 bars then 145 BPM x 12 bars, loops to bar 1"),
         "amb_kiln": (amb_kiln, "kiln roar and crackle ambience on the ambience channel, -26 dBFS RMS")}


def wav_write(path, x):
    d = np.clip(np.round(x * 32767), -32768, 32767).astype("<i2")
    with wave.open(path, "wb") as w: w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes(d.tobytes())


def build(only):
    os.makedirs(OUT, exist_ok=True); made = {}
    for stem, (grp, sec, pk, fn) in CUES.items():
        if only and not ({stem, grp} & only): continue
        n = T(sec); made[stem] = (grp, False, finish(fn(n), n, pk)); 
    if not only or {"snd_heat_hum"} & only: made["snd_heat_hum"] = ("snd_heat_hum", False, heat_hum())
    for lid, (fn, _) in LOOPS.items():
        if only and lid not in only: continue
        made[lid] = (lid, True, fn()[0])
    for stem, (grp, lp, x) in made.items(): wav_write(os.path.join(OUT, stem + ".wav"), x)
    return made


def register(made):
    d = json.load(open(SJ, encoding="utf-8"))
    groups = {}
    for stem, (grp, lp, x) in sorted(made.items()): groups.setdefault(grp, []).append((stem, lp, len(x) / SR))
    added = []
    for g, items in groups.items():
        if g in d and not os.environ.get("KILN_FORCE"):
            if not all("kilnfall" in f for f in d[g]["files"]): continue  # never touch another entry
        use = LOOPS[g][1] if g in LOOPS else USE.get(g, g)
        d[g] = {"files": ["res://assets/sounds/kilnfall/%s.wav" % s for s, _, _ in items], "seconds": [round(sec, 3) for _, _, sec in items], "loop": items[0][1], "use": "Kilnfall: " + use}
        added.append(g)
    json.dump(d, open(SJ, "w", encoding="utf-8"), indent=2, ensure_ascii=False); return added


def report(made):
    print("file | sec | peak dBFS | rms dBFS | peak at ms | seam step / rms step")
    for stem, (grp, lp, x) in sorted(made.items()):
        pk = 20 * np.log10(np.abs(x).max()); rms = 20 * np.log10(np.sqrt((x ** 2).mean()) + 1e-12)
        seam = abs(x[0] - x[-1]) / (np.abs(np.diff(x)).mean() + 1e-12) if lp or stem == "snd_heat_hum" else float("nan")
        print("%s | %.3f | %.1f | %.1f | %.1f | %s | dc=%.1e" % (stem, len(x) / SR, pk, rms, 1000 * np.abs(x).argmax() / SR, "%.2f(%d smp)" % (seam, len(x)) if seam == seam else "-", x.mean()))


if __name__ == "__main__":
    only = set(sys.argv[1:]); made = build(only)
    print("added/updated ids:", register(made)); report(made)

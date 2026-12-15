#!/usr/bin/env python3
"""Synthesises every game sound and music loop from scratch (numpy only, fixed seeds).

    python tools/make_sounds.py            rewrite all files + sounds.json, then self-test
    python tools/make_sounds.py --check    self-test the files on disk only
    python tools/make_sounds.py --spectro  also render the spectrogram contact sheet (needs ffmpeg)

Nothing here reads any audio file: every sample comes from oscillators, noise and envelopes below.
Style targets (measured from the owner's reference sets, numbers only): short and dry, a pitched body
with a small noise click, 5-30 ms attacks, centre of the sound around 1 kHz, bells around 1-3 kHz.
"""
import json, os, struct, subprocess, sys, wave, zlib
import numpy as np

SR = 44100
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds')
SPECTRO = os.path.join(ROOT, 'assets', '_build', 'sounds_spectro')

# ---------------------------------------------------------------- building blocks

def n_(sec): return int(round(sec * SR))
def note(m): return 440.0 * 2 ** ((m - 69) / 12)
def jit(r, pct): return 1 + r.uniform(-pct, pct)

def sweep(f0, f1, sec, curve=1.0):
    """Exponential pitch glide; curve < 1 moves fast at the start."""
    u = np.linspace(0, 1, n_(sec), endpoint=False) ** curve
    return f0 * (f1 / f0) ** u

def osc(f, sec=None, wave='sine', duty=0.5):
    if np.isscalar(f): f = np.full(n_(sec), float(f))
    ph = np.cumsum(f) / SR
    fr = ph % 1.0
    if wave == 'sine': return np.sin(2 * np.pi * ph)
    if wave == 'tri': return 4 * np.abs(fr - 0.5) - 1
    if wave == 'saw': return 2 * fr - 1
    return np.where(fr < duty, 1.0, -1.0)  # pulse

def fm(fc, ratio, index, sec=None):
    if np.isscalar(fc): fc = np.full(n_(sec), float(fc))
    ph = np.cumsum(fc) / SR
    return np.sin(2 * np.pi * ph + index * np.sin(2 * np.pi * ratio * ph))

def ad(n, a, d):
    """Linear attack of a seconds, then exponential decay that is -60 dB after d seconds."""
    t = np.arange(n) / SR
    return np.minimum(t / max(a, 1e-5), 1.0) * np.exp(-6.9 * np.maximum(t - a, 0) / d)

def gate(n, a=0.005, rel=0.02):
    e = np.ones(n); na, nr = n_(a), n_(rel)
    e[:na] = np.linspace(0, 1, na); e[-nr:] *= np.linspace(1, 0, nr)
    return e

def filt(x, lo=None, hi=None, order=2, wrap=False):
    """Zero-phase Butterworth-shaped band filter done in the FFT domain (wrap=True keeps loops seamless)."""
    n0 = len(x)
    if not wrap: x = np.concatenate([x, np.zeros(2048)])
    f = np.fft.rfftfreq(len(x), 1 / SR); f[0] = 1e-9
    h = np.ones(len(f))
    if hi: h /= np.sqrt(1 + (f / hi) ** (2 * order))
    if lo: h /= np.sqrt(1 + (lo / f) ** (2 * order))
    return np.fft.irfft(np.fft.rfft(x) * h, len(x))[:n0]

def noise(r, sec, lo=None, hi=None, order=2, wrap=False):
    x = filt(r.standard_normal(n_(sec)), lo, hi, order, wrap)
    return x / np.abs(x).max()

def svf(x, fc, q=2.0, mode='bp'):
    """State-variable filter with a per-sample cutoff, for swept whooshes (one-shots only)."""
    f = 2 * np.sin(np.pi * np.minimum(np.broadcast_to(fc, x.shape), SR / 6.6) / SR)
    lo = bp = 0.0; damp = 1 / q; out = np.empty(len(x))
    for i in range(len(x)):
        lo += f[i] * bp; hp = x[i] - lo - damp * bp; bp += f[i] * hp
        out[i] = bp if mode == 'bp' else lo
    return out / (np.abs(out).max() + 1e-12)

def verb(x, mix=0.2, rt=0.5, wrap=False, damp=3500):
    """Four parallel feedback combs evaluated in the FFT domain (exactly circular when wrap=True)."""
    if not wrap: x = np.concatenate([x, np.zeros(n_(rt))])
    n = len(x); w = 2 * np.pi * np.fft.rfftfreq(n); h = 0
    for d in (1117, 1361, 1559, 1789):
        h = h + 1 / (1 - 10 ** (-3 * d / (rt * SR)) * np.exp(-1j * w * d)) - 1
    h = h / 4 / np.sqrt(1 + (np.fft.rfftfreq(n, 1 / SR) / damp) ** 4)
    return x + mix * np.fft.irfft(np.fft.rfft(x) * h, n)

def lay(*parts):
    """Mix parts; each is an array or (start_seconds, array[, gain])."""
    parts = [p if isinstance(p, tuple) else (0, p) for p in parts]
    out = np.zeros(max(n_(p[0]) + len(p[1]) for p in parts))
    for p in parts:
        i = n_(p[0]); out[i:i + len(p[1])] += p[1] * (p[2] if len(p) > 2 else 1)
    return out

def put(buf, pos, x, gain=1.0):
    """Add x into a loop buffer, wrapping tails round to the start so the loop has no cut."""
    np.add.at(buf, (int(pos) + np.arange(len(x))) % len(buf), x * gain)

def blip(f0, sec, wave='tri', f1=None, a=0.004, duty=0.5, curve=1.0, d=None):
    f = sweep(f0, f1, sec, curve) if f1 else np.full(n_(sec), float(f0))
    return osc(f, wave=wave, duty=duty) * ad(len(f), a, d or sec)

def bell(f, sec, ratio=3.5, index=2.0, a=0.003):
    n = n_(sec)
    return fm(f, ratio, index * ad(n, 0, sec * 0.5), sec) * ad(n, a, sec)

def click(r, sec, lo, hi, a=0.001):
    x = noise(r, sec, lo, hi)
    return x * ad(len(x), a, sec)

def metal(f, sec, ratios=(1, 2.76, 5.4, 8.93)):
    n = n_(sec)
    return sum(osc(f * q, sec) * ad(n, 0.001, sec / (1 + 0.6 * i)) / (1 + i) for i, q in enumerate(ratios))

def ps1(x, rate, bits, wrap):
    """90s console feel: band-limit, sample-and-hold down to `rate`, optional coarse bit depth."""
    h = int(round(SR / rate))
    if h > 1:
        x = filt(x, hi=0.45 * SR / h, order=6, wrap=wrap)
        x = np.repeat(x[::h], h)[:len(x)]
    if bits:
        q = 2 ** (bits - 1); x = np.round(x * q) / q
    return x

def finalize(x, s):
    x = filt(x, lo=30, order=2, wrap=s['loop'])  # no DC, no sub rumble
    x = ps1(x / np.abs(x).max(), s['rate'], s['bits'], s['loop'])
    if not s['loop']:
        x = x[:np.nonzero(np.abs(x) > 0.002)[0][-1] + n_(0.01)]
        fi, fo = n_(0.001), min(n_(0.012), len(x) // 3)
        x[:fi] *= np.linspace(0, 1, fi); x[-fo:] *= np.linspace(1, 0, fo)
    return x / np.abs(x).max() * 10 ** (s['peak'] / 20)

def write_wav(path, x, loop):
    d = np.round(x * 32767).astype('<i2').tobytes()
    body = b'WAVE' + struct.pack('<4sIHHIIHH', b'fmt ', 16, 1, 1, SR, SR * 2, 2, 16) + struct.pack('<4sI', b'data', len(d)) + d
    if loop:  # 'smpl' loop points, which Godot's default "Detect From WAV" import picks up
        body += struct.pack('<4sI15I', b'smpl', 60, 0, 0, int(1e9 / SR), 60, 0, 0, 0, 1, 0, 0, 0, 0, len(x) - 1, 0, 0)
    with open(path, 'wb') as fh:
        fh.write(b'RIFF' + struct.pack('<I', len(body)) + body)

SOUNDS = []
def sound(id_, count, lo, hi, use, peak=-3.0, loop=False, rate=22050, bits=None):
    """Register a sound: `count` variations, allowed length lo..hi seconds (from the style measurements)."""
    def deco(fn):
        SOUNDS.append(dict(id=id_, count=count, lo=lo, hi=hi, use=use, peak=peak, loop=loop, rate=rate, bits=bits, fn=fn))
        return fn
    return deco

# ---------------------------------------------------------------- UI and stream

@sound('ui_move', 3, 0.04, 0.2, 'menu cursor moves to another item')
def ui_move(r, v):
    f = note(86 + [0, 2, -1][v]) * jit(r, 0.01)
    return lay(blip(f, 0.07, 'tri', d=0.06), (0, blip(f * 2, 0.03, 'pulse', duty=0.25), 0.2), (0, click(r, 0.006, 2000, 6000), 0.15))

@sound('ui_select', 2, 0.1, 0.45, 'menu item confirmed')
def ui_select(r, v):
    a, b = [(81, 88), (79, 86)][v]
    return lay(bell(note(a), 0.09, 2, 1.2), (0.07, bell(note(b), 0.3, 2, 1.5)), (0, click(r, 0.005, 2500, 7000), 0.2))

@sound('ui_back', 2, 0.08, 0.3, 'menu closed or cancelled')
def ui_back(r, v):
    a, b = [(84, 79), (83, 77)][v]
    return lay(blip(note(a), 0.07, 'tri'), (0.06, blip(note(b), 0.12, 'tri', f1=note(b - 2))), (0, click(r, 0.005, 1500, 5000), 0.15))

@sound('ui_denied', 2, 0.15, 0.45, 'action not allowed, invalid choice')
def ui_denied(r, v):
    f = [150, 128][v]
    seg = lambda s: filt(osc(f, s, 'pulse', duty=0.3) + 0.6 * osc(f * 1.02, s, 'saw'), hi=1800) * gate(n_(s), 0.01, 0.03)
    return lay(seg(0.09), (0.12, seg(0.16)))

@sound('game_start', 1, 0.4, 1.2, 'start pressed on the title screen')
def game_start(r, v):
    run = [(i * 0.07, blip(note(m), 0.1, 'pulse', duty=0.25) + blip(note(m), 0.1, 'tri'), 0.5) for i, m in enumerate([72, 76, 79, 84])]
    chord = [(0.28, bell(note(m), 0.65, 2, 1.4), g) for m, g in [(84, 1), (88, 0.6), (91, 0.5)]]
    return verb(lay(*run, *chord), 0.12, 0.3)

@sound('pause', 1, 0.15, 0.5, 'game paused or unpaused')
def pause(r, v):
    p = lambda m, s: blip(note(m), s, 'pulse', duty=0.125) + 0.6 * blip(note(m), s, 'tri')
    return lay(p(81, 0.08), (0.09, p(76, 0.08)), (0.18, p(81, 0.14)))

@sound('chat_pop', 3, 0.03, 0.12, 'a chat message appears in the stream chat', peak=-15.0)
def chat_pop(r, v):
    f = [1500, 1700, 1350][v] * jit(r, 0.02)
    return blip(f, 0.045, 'sine', f1=f * 0.6, a=0.002)

@sound('prompt_accepted', 1, 0.2, 0.8, 'a viewer prompt is accepted and applied')
def prompt_accepted(r, v):
    return lay(bell(note(79), 0.12, 2, 1.2), (0.08, bell(note(83), 0.12, 2, 1.2)), (0.16, bell(note(86), 0.42, 2, 1.5)), (0, click(r, 0.005, 2500, 7000), 0.15))

@sound('prompt_queued', 1, 0.2, 0.8, 'a viewer prompt joins the queue')
def prompt_queued(r, v):
    return lay(blip(note(76), 0.08, 'tri'), (0.11, blip(note(76), 0.08, 'tri')), (0.22, blip(note(79), 0.16, 'tri')), (0.22, blip(note(91), 0.1, 'sine'), 0.2))

@sound('puff', 1, 0.35, 0.55, 'a puff of smoke as the webcam streamer is swapped', peak=-6.0)
def puff(r, v):
    n = n_(0.45); t = np.arange(n) / SR
    body = svf(r.standard_normal(n), 2600 * np.exp(-t / 0.12) + 500, 0.8, 'lp') * np.minimum(t / 0.004, 1) * np.exp(-t / 0.09)
    thump = blip(110, 0.16, 'sine', f1=48, a=0.003)
    air = noise(r, 0.45, 1800, 6000) * np.minimum(t / 0.02, 1) * np.exp(-t / 0.13) * (1 - t / 0.45)
    return lay((0, body, 0.8), (0, thump, 0.7), (0, air, 0.25))

@sound('takeover_on', 1, 0.4, 1.2, 'chat takes control of the game')
def takeover_on(r, v):
    f = sweep(180, 1400, 0.7, 1.6); n = len(f); t = np.arange(n) / SR
    stutter = np.where(t < 0.4, (osc(18, 0.7, 'pulse') > 0) * 0.8 + 0.2, 1.0)
    rise = fm(f, 1.5, 2.5) * stutter * gate(n, 0.02, 0.05) * np.linspace(0.4, 1, n)
    air = svf(r.standard_normal(n), sweep(800, 5000, 0.7), 3) * np.linspace(0, 1, n) ** 2 * gate(n, 0.01, 0.04)
    return verb(lay(rise, (0, air, 0.25), (0.66, bell(note(88), 0.4, 2, 1.5)), (0.66, bell(note(93), 0.4, 2, 1.2), 0.6)), 0.12, 0.3)

@sound('takeover_off', 1, 0.4, 1.2, 'control returns to the streamer')
def takeover_off(r, v):
    f = sweep(1200, 120, 0.55, 0.8); n = len(f)
    fall = fm(f, 1.5, np.linspace(1, 3.5, n)) * (0.75 + 0.25 * osc(22, 0.55)) * gate(n, 0.01, 0.06) * np.linspace(1, 0.5, n)
    return lay(fall, (0.5, blip(95, 0.2, 'sine', f1=50, a=0.004)), (0.5, click(r, 0.02, 500, 3000), 0.3))

@sound('keyboard_click', 5, 0.03, 0.16, "one mechanical key press on the streamer's keyboard")
def keyboard_click(r, v):
    body = [310, 350, 280, 390, 330][v] * jit(r, 0.03)
    down = lay(click(r, 0.012, 1800, 7000), (0, blip(body, 0.035, 'sine', f1=body * 0.8, a=0.001), 0.7), (0, blip(body * 3.1, 0.02, 'sine', a=0.001), 0.25))
    up = lay((0, click(r, 0.008, 2500, 8000), 0.35), (0, blip(body * 1.4, 0.02, 'sine', a=0.001), 0.2))
    return lay(down, (0.055 + r.uniform(0, 0.02), up))

@sound('mouse_click', 3, 0.03, 0.16, "streamer's mouse button press and release")
def mouse_click(r, v):
    f = [2200, 2500, 1950][v]
    tick = lambda g: lay(click(r, 0.004, 3000, 8000), (0, blip(f, 0.009, 'sine', a=0.0005), 0.6)) * g
    return lay(tick(1), (0.065 + r.uniform(0, 0.015), tick(0.55)))

# ---------------------------------------------------------------- movement

@sound('footstep_grass', 4, 0.08, 0.3, 'player step on grass or soil')
def footstep_grass(r, v):
    n = n_(0.16)
    return lay(noise(r, 0.16, 300 * jit(r, 0.2), 1800) * ad(n, 0.012, 0.14),
               (0.03, noise(r, 0.09, 1500, 5000) * ad(n_(0.09), 0.02, 0.08), 0.2),
               (0, blip(95 * jit(r, 0.1), 0.07, 'sine', f1=60), 0.5))

@sound('footstep_stone', 4, 0.06, 0.3, 'player step on stone or tile')
def footstep_stone(r, v):
    j = jit(r, 0.12)
    return lay((0, blip(190 * j, 0.09, 'sine', f1=100, a=0.001), 0.6), (0, click(r, 0.05, 900, 5500), 1.2), (0, blip(1250 * j, 0.07, 'sine', a=0.001), 0.15))

@sound('footstep_wood', 4, 0.06, 0.3, 'player step on wooden floor or bridge')
def footstep_wood(r, v):
    j = jit(r, 0.1)
    return lay((0, blip(210 * j, 0.09, 'sine', a=0.002), 0.6), (0, blip(395 * j, 0.07, 'sine', a=0.002), 0.6), (0, blip(640 * j, 0.05, 'sine', a=0.001), 0.5), (0, click(r, 0.03, 400, 3000), 1.2))

@sound('jump', 3, 0.1, 0.45, 'player jumps')
def jump(r, v):
    k = [1, 1.08, 0.93][v]
    return lay(blip(380 * k, 0.2, 'tri', f1=820 * k, a=0.008, curve=0.8), (0, blip(380 * k, 0.2, 'pulse', f1=820 * k, duty=0.125, a=0.008, curve=0.8), 0.5),
               (0, noise(r, 0.05, 800, 3000) * ad(n_(0.05), 0.004, 0.05), 0.2))

@sound('land', 3, 0.1, 0.35, 'player lands after a jump or fall')
def land(r, v):
    k = [1, 0.9, 1.12][v]
    return lay((0, blip(170 * k, 0.13, 'sine', f1=55, a=0.002), 0.7), (0, noise(r, 0.11, 250, 2500) * ad(n_(0.11), 0.004, 0.11)), (0, click(r, 0.01, 1000, 4000), 0.4))

@sound('bump', 2, 0.08, 0.35, 'player walks into a wall or solid object')
def bump(r, v):
    k = [1, 0.85][v]
    return lay((0, filt(osc(sweep(160 * k, 100 * k, 0.12), wave='pulse', duty=0.4), hi=1500) * ad(n_(0.12), 0.003, 0.12), 0.5),
               (0, click(r, 0.03, 600, 4000), 1.0), (0, blip(320 * k, 0.05, 'tri'), 0.3))

@sound('dash', 2, 0.2, 0.5, 'player dashes or dodges')
def dash(r, v):
    k = [1, 1.2][v]; fc = np.concatenate([sweep(400 * k, 1900 * k, 0.1), sweep(1900 * k, 500, 0.24)])
    return lay(filt(svf(r.standard_normal(len(fc)), fc, 3), hi=2800) * ad(len(fc), 0.07, 0.3), (0, blip(500 * k, 0.3, 'tri', f1=200, a=0.05), 0.15))

@sound('swim_splash', 2, 0.4, 1.2, 'player enters water or strokes at the surface')
def swim_splash(r, v):
    sec = [0.75, 0.6][v]; n = n_(sec)
    parts = [svf(r.standard_normal(n), sweep(500, 3800, sec, 0.5), 1.2) * ad(n, 0.03, sec * 0.9), (0, blip(140, 0.12, 'sine', f1=60), 0.6)]
    for _ in range(7):  # rising bubble blips
        f = r.uniform(500, 1400)
        parts.append((r.uniform(0.08, sec - 0.2), blip(f, 0.05, 'sine', f1=f * 1.8, a=0.004), 0.25))
    return lay(*parts)

@sound('climb', 2, 0.1, 0.35, 'hand or foot grabs a ladder rung or ledge')
def climb(r, v):
    j = [1, 1.15][v]
    scuff = lambda s: noise(r, s, 900, 4000) * ad(n_(s), 0.015, s)
    return lay((0, scuff(0.06), 1.0), (0.035, blip(230 * j, 0.07, 'sine', f1=150 * j, a=0.002), 0.5), (0.11, scuff(0.05), 0.5))

# ---------------------------------------------------------------- items and world

@sound('pickup_coin', 3, 0.15, 0.6, 'coin collected')
def pickup_coin(r, v):
    t = [0, 2, -1][v]
    return lay(bell(note(86 + t), 0.08, 2, 1.0), (0.065, bell(note(90 + t), 0.32, 2, 1.3)), (0, click(r, 0.004, 3000, 8000), 0.15))

@sound('pickup_gem', 2, 0.3, 1.0, 'gem collected')
def pickup_gem(r, v):
    ms = [(88, 93, 100), (86, 93, 98)][v]
    return verb(lay(bell(note(ms[0]), 0.12, 3.01, 1.8), (0.07, bell(note(ms[1]), 0.14, 3.01, 1.8)), (0.14, bell(note(ms[2]), 0.5, 3.01, 2.2)),
                    (0.14, noise(r, 0.2, 5000, 9500) * ad(n_(0.2), 0.01, 0.2), 0.06)), 0.15, 0.3)

@sound('pickup_key', 1, 0.3, 1.0, 'key collected')
def pickup_key(r, v):
    return lay(metal(1900, 0.08), (0.06, metal(2300, 0.08), 0.8), (0.13, metal(1700, 0.1), 0.8), (0.2, bell(note(81), 0.1, 2, 1.2), 0.8), (0.27, bell(note(88), 0.4, 2, 1.4), 0.9))

@sound('pickup_heart', 1, 0.4, 1.2, 'heart collected, health restored')
def pickup_heart(r, v):
    def warm(m, s):
        n = n_(s); t = np.arange(n) / SR; f = note(m) * (1 + 0.006 * np.sin(2 * np.pi * 6 * t))
        return (osc(f) + 0.3 * osc(f * 2) + 0.25 * osc(f, wave='tri')) * ad(n, 0.02, s)
    return verb(lay(warm(72, 0.16), (0.13, warm(79, 0.65)), (0.26, bell(note(96), 0.3, 2, 1.0), 0.15)), 0.15, 0.3)

@sound('powerup', 2, 0.6, 1.6, 'power-up collected')
def powerup(r, v):
    ms = [[60, 64, 67, 72, 76, 79, 84, 88], [60, 67, 64, 72, 67, 76, 72, 84]][v]
    p = lambda m, s: blip(note(m), s, 'pulse', duty=0.25) + 0.7 * blip(note(m + 12), s, 'tri')
    run = [(i * 0.065, p(m, 0.09), 0.6) for i, m in enumerate(ms)]
    return verb(lay(*run, (0.52, bell(note(ms[-1]), 0.5, 2, 1.5)), (0.52, bell(note(ms[-1] + 7), 0.5, 2, 1.0), 0.4)), 0.12, 0.3)

def creak(r, f0, f1, sec):
    n = n_(sec); wob = 1 + 0.05 * filt(r.standard_normal(n), hi=12)
    x = filt(osc(sweep(f0, f1, sec) * wob / np.abs(wob).max(), wave='saw'), 500, 2500)
    return x / np.abs(x).max() * (0.6 + 0.4 * osc(11, sec, 'tri')) * gate(n, 0.06, 0.08)

@sound('door_open', 2, 0.4, 1.2, 'door opens')
def door_open(r, v):
    sec, f0, f1 = [(0.45, 70, 130), (0.6, 55, 105)][v]
    return lay((0, click(r, 0.015, 1200, 5000), 0.5), (0.02, creak(r, f0, f1, sec), 0.7),
               (sec + 0.04, blip(160, 0.12, 'sine', f1=80, a=0.002)), (sec + 0.04, click(r, 0.02, 500, 3000), 0.5))

@sound('door_locked', 1, 0.2, 0.6, 'player tries a locked door')
def door_locked(r, v):
    rattle = lay(click(r, 0.02, 1500, 6000), (0, metal(1400, 0.05), 0.5), (0.01, blip(130, 0.09, 'sine', f1=85, a=0.002), 0.9))
    return lay(rattle, (0.11, rattle, 0.8))

@sound('chest_open', 1, 0.7, 1.8, 'treasure chest opens')
def chest_open(r, v):
    spark = [(0.5 + i * 0.05, bell(note(m), 0.7 - i * 0.05, 2, 1.4), 0.7) for i, m in enumerate([79, 83, 86, 91])]
    return verb(lay((0, metal(1800, 0.05), 0.6), (0, click(r, 0.01, 1500, 6000), 0.5), (0.08, creak(r, 90, 190, 0.4), 0.55), *spark), 0.15, 0.35)

@sound('lever', 1, 0.2, 0.6, 'lever or switch pulled')
def lever(r, v):
    ratchet = [(i * 0.05, lay(click(r, 0.012, 1500, 5000), (0, blip(700, 0.015, 'sine', a=0.001), 0.5)), 0.6) for i in range(3)]
    return lay(*ratchet, (0.17, blip(150, 0.14, 'sine', f1=70, a=0.002)), (0.17, click(r, 0.02, 600, 3500), 0.6), (0.17, metal(900, 0.12), 0.3))

@sound('checkpoint', 1, 0.6, 1.6, 'checkpoint reached and saved')
def checkpoint(r, v):
    return verb(lay(bell(note(76), 0.5, 2, 1.3), (0.15, bell(note(83), 0.9, 2, 1.5)), (0.3, bell(note(88), 0.7, 2, 1.0), 0.4),
                    (0.15, noise(r, 0.5, 5000, 9500) * ad(n_(0.5), 0.02, 0.5), 0.05)), 0.2, 0.4)

def brass(m, s):  # bright pulse plus triangle, the "fanfare" voice
    n = n_(s)
    return (osc(note(m), s, 'pulse', duty=0.25) * 0.6 + osc(note(m), s, 'tri')) * np.minimum(ad(n, 0.006, s * 2.2), gate(n, 0.006, min(0.04, s / 3)))

@sound('goal_reached', 1, 1.0, 2.4, 'player touches the level goal')
def goal_reached(r, v):
    run = [(i * 0.08, brass(m, 0.1), 0.6) for i, m in enumerate([67, 71, 74, 79])]
    chord = [(0.34, brass(m, 0.9), g) for m, g in [(79, 0.6), (83, 0.45), (86, 0.45), (55, 0.6)]]
    return verb(lay(*run, *chord, (0.34, bell(note(91), 0.9, 2, 1.5), 0.6)), 0.18, 0.45)

# ---------------------------------------------------------------- combat

@sound('swing', 3, 0.15, 0.45, 'melee weapon swung')
def swing(r, v):
    k = [1, 1.25, 0.8][v]; fc = np.concatenate([sweep(500 * k, 1800 * k, 0.09), sweep(1800 * k, 350 * k, 0.19)])
    return filt(svf(r.standard_normal(len(fc)), fc, 2.5), hi=2500) * ad(len(fc), 0.075, 0.22)

@sound('hit_light', 4, 0.12, 0.5, 'light melee hit lands')
def hit_light(r, v):
    k = [1, 1.12, 0.9, 1.05][v]
    return lay((0, osc(sweep(520 * k, 200 * k, 0.2, 0.5), wave='tri') * ad(n_(0.2), 0.003, 0.2), 0.6), (0, blip(520 * k, 0.1, 'pulse', f1=200 * k, duty=0.3, a=0.003, curve=0.5), 0.3),
               (0, click(r, 0.018, 1800, 6000), 0.8), (0, noise(r, 0.08, 400, 3500) * ad(n_(0.08), 0.002, 0.08), 1.1))

@sound('hit_heavy', 3, 0.4, 1.1, 'heavy or charged hit lands')
def hit_heavy(r, v):
    k = [1, 0.88, 1.1][v]
    body = np.tanh(2.5 * osc(sweep(180 * k, 55 * k, 0.6, 0.5)) * ad(n_(0.6), 0.004, 0.6))
    mid = filt(osc(sweep(400 * k, 120 * k, 0.35, 0.5), wave='pulse', duty=0.4), hi=3000) * ad(n_(0.35), 0.004, 0.35)
    return verb(lay((0, body, 0.45), (0, mid, 0.8), (0, noise(r, 0.35, 250, 3500) * ad(n_(0.35), 0.004, 0.35), 1.2), (0, click(r, 0.02, 1500, 6000), 0.8)), 0.15, 0.35)

@sound('block', 2, 0.2, 0.6, 'attack blocked by a shield or parried', rate=44100)
def block(r, v):
    f = [980, 860][v] * jit(r, 0.02)
    return lay(metal(f, 0.38), (0, click(r, 0.01, 3000, 9000), 0.5), (0, blip(180, 0.05, 'sine', a=0.001), 0.4))

@sound('shoot', 3, 0.12, 0.6, 'player or enemy fires a projectile')
def shoot(r, v):
    f = [1500, 1750, 1300][v]
    return lay(blip(f, 0.2, 'pulse', f1=260, duty=0.3, a=0.002, curve=0.6), (0, blip(f / 2, 0.2, 'tri', f1=130, a=0.002, curve=0.6), 0.4), (0, click(r, 0.012, 2000, 8000), 0.5))

@sound('projectile_hit', 2, 0.12, 0.5, 'projectile hits a wall or target')
def projectile_hit(r, v):
    k = [1, 1.2][v]
    return lay(noise(r, 0.12, 500, 4000) * ad(n_(0.12), 0.002, 0.12), (0, blip(520 * k, 0.16, 'sine', f1=140, a=0.002)))

@sound('explosion', 2, 0.9, 2.6, 'bomb or barrel explodes', rate=11025)
def explosion(r, v):
    sec, top = [(1.7, 3200), (1.25, 4200)][v]; n = n_(sec)
    body = svf(r.standard_normal(n), sweep(top, 250, sec, 0.55), 0.8, 'lp') * ad(n, 0.025, sec)
    sub = osc(sweep(85, 32, sec * 0.6, 0.6)) * ad(n_(sec * 0.6), 0.01, sec * 0.6)
    crackle = filt((r.random(n) < 0.002) * r.standard_normal(n), 1000, 5000) * ad(n, 0.05, sec * 0.8)
    return verb(np.tanh(1.8 * lay(body, (0, sub, 0.9), (0, crackle / np.abs(crackle).max(), 0.6))), 0.2, 0.6)

@sound('magic_cast', 3, 0.7, 1.8, 'spell cast')
def magic_cast(r, v):
    base = [72, 74, 69][v]; steps = [[0, 4, 7, 11, 12, 16, 19, 24], [0, 3, 7, 10, 12, 15, 19, 24], [0, 2, 7, 9, 12, 14, 19, 24]][v]
    n = n_(0.8); riser = svf(r.standard_normal(n), sweep(600, 5000, 0.8), 4) * np.linspace(0, 1, n) ** 1.5 * gate(n, 0.01, 0.12)
    arp = [(0.05 + i * 0.07, bell(note(base + s), 0.25, 3.5, 1.5), 0.3 + 0.05 * i) for i, s in enumerate(steps)]
    return verb(lay((0, riser, 0.35), *arp, (0.62, bell(note(base + 24), 0.5, 3.5, 2.0), 0.8), (0, blip(400, 0.7, 'sine', f1=1200, a=0.3), 0.15)), 0.25, 0.45)

@sound('hurt', 3, 0.15, 0.5, 'player takes damage (non-vocal)')
def hurt(r, v):
    k = [1, 1.1, 0.9][v]; n = n_(0.26)
    x = filt(osc(sweep(420 * k, 170 * k, 0.26, 0.7), wave='pulse') * (0.65 + 0.35 * osc(38, 0.26, 'pulse')), hi=2500)
    return lay(x * ad(n, 0.004, 0.26), (0, click(r, 0.012, 1500, 5000), 0.4))

@sound('enemy_die', 3, 0.5, 1.3, 'enemy defeated and vanishes')
def enemy_die(r, v):
    f = [700, 820, 600][v]; n = n_(0.85)
    steps = [(i * 0.06, blip(f * 0.84 ** i, 0.08, 'pulse', duty=0.25), 0.9 - 0.08 * i) for i in range(8)]
    poof = svf(r.standard_normal(n), sweep(2500, 300, 0.85), 1.5) * ad(n, 0.03, 0.85)
    return lay(*steps, (0.05, poof, 0.5))

@sound('enemy_alert', 2, 0.25, 1.0, 'enemy notices the player')
def enemy_alert(r, v):
    a, b = [(81, 88), (77, 86)][v]
    p = lambda f, s: osc(f, s, 'pulse', duty=0.25) if np.isscalar(f) else osc(f, wave='pulse', duty=0.25)
    gliss = np.concatenate([sweep(note(b - 4), note(b), 0.05), np.full(n_(0.25), note(b))])
    return lay(p(note(a), 0.07) * ad(n_(0.07), 0.003, 0.07), (0.09, p(gliss, None) * ad(len(gliss), 0.003, 0.3) + 0.5 * osc(gliss, wave='tri') * ad(len(gliss), 0.003, 0.3)),
               (0.09, click(r, 0.008, 2500, 7000), 0.3))

@sound('boss_roar', 1, 0.9, 2.0, 'boss appears or enrages (synthetic, non-vocal)', rate=11025)
def boss_roar(r, v):
    f = np.concatenate([sweep(62, 95, 0.35), sweep(95, 48, 1.25)]); n = len(f); t = np.arange(n) / SR
    growl = (osc(f, wave='saw') + 0.5 * osc(f * 1.5, wave='pulse', duty=0.35)) * (1 + 0.6 * osc(27, n / SR, 'saw'))
    grit = svf(r.standard_normal(n), f * 9, 3) * 1.5
    env = np.minimum(t / 0.14, 1) * np.exp(-6.9 * np.maximum(t - 0.65, 0) / 0.95)
    return verb(filt(np.tanh(3 * (growl / np.abs(growl).max() + grit * 0.5) * env), 40, 2600), 0.25, 0.7)

# ---------------------------------------------------------------- stings (own motifs)

def phrase(voice, notes, unit, gain=1.0, at=0.0):
    out = []; pos = 0
    for m, ln in notes:
        if m: out.append((at + pos * unit, voice(m, ln * unit), gain))
        pos += ln
    return out

@sound('level_clear', 1, 1.5, 3.5, 'level finished, results shown')
def level_clear(r, v):
    lead = phrase(brass, [(67, 1), (72, 1), (76, 1), (79, 1), (84, 2), (79, 1), (84, 1), (88, 13)], 0.09, 0.6)
    harm = [(0.72, brass(m, 1.2), 0.35) for m in (72, 76, 79)] + [(0, brass(48, 0.3), 0.5), (0.72, brass(48, 1.2), 0.5)]
    return verb(lay(*lead, *harm, (0.72, bell(note(100), 1.2, 2, 1.2), 0.3)), 0.2, 0.6)

@sound('game_over', 1, 1.5, 3.5, 'player is out of lives')
def game_over(r, v):
    def sad(m, s, drop=1.0):
        n = n_(s); f = note(m) * np.linspace(1, drop, n)
        return filt(osc(f, wave='tri') + 0.3 * osc(f * 1.005, wave='pulse', duty=0.5), hi=2500) * np.minimum(ad(n, 0.02, s * 1.6), gate(n, 0.02, min(0.3, s / 3)))
    return verb(lay(sad(69, 0.38), (0.36, sad(65, 0.38)), (0.72, sad(62, 0.38)), (1.08, sad(57, 1.5, 0.94)), (1.08, sad(45, 1.5, 0.94), 0.8),
                    (0, sad(50, 1.0), 0.5), (1.08, noise(r, 0.3, 60, 500) * ad(n_(0.3), 0.01, 0.3), 0.4)), 0.25, 0.8)

@sound('new_game_loaded', 1, 1.5, 3.5, 'a newly generated game has finished loading')
def new_game_loaded(r, v):
    def pad(m, s):
        n = n_(s); t = np.arange(n) / SR
        return (osc(note(m), s, 'tri') + osc(note(m) * 1.006, s, 'tri')) * np.minimum(t / 0.4, 1) * np.exp(-6.9 * np.maximum(t - 0.7, 0) / (s - 0.7))
    bells = [(i * 0.12, bell(note(m), 0.4, 2, 1.4)) for i, m in enumerate([62, 69, 74])]
    return verb(lay(*bells, (0.36, bell(note(78), 1.7, 2, 1.5)), (0.36, bell(note(81), 1.7, 2, 1.2), 0.7), *[(0, pad(m, 2.3), 0.18) for m in (50, 57, 62, 66)],
                    (0.36, noise(r, 0.6, 5000, 9500) * ad(n_(0.6), 0.03, 0.6), 0.04)), 0.22, 0.6)

@sound('secret_found', 1, 1.5, 3.5, 'hidden area or secret discovered')
def secret_found(r, v):
    g = lambda m, s: bell(note(m), s, 3.01, 1.6)
    up = [(i * 0.075, g(m, 0.2), 0.7) for i, m in enumerate([76, 79, 83, 86, 90])]
    trill = [(0.375 + i * 0.06, g([95, 90][i % 2], 0.12), 0.7) for i in range(6)]
    return verb(lay(*up, *trill, (0.735, g(91, 1.4)), (0.735, g(83, 1.4), 0.5), (0.735, g(76, 1.4), 0.4)), 0.25, 0.6)

# ---------------------------------------------------------------- ambience loops (8 s, circular everywhere)

LOOP_N = 8 * SR
def cyc(k, ph=0.0):  # k whole cycles across the loop, so every modulation lines up at the seam
    return np.sin(2 * np.pi * (k * np.arange(LOOP_N) / LOOP_N + ph))

@sound('ambience_garden', 1, 8.0, 8.0, 'outdoor garden and field areas', peak=-6.0, loop=True)
def ambience_garden(r, v):
    buf = noise(r, 8, 150, 900, 2, True) * (0.55 + 0.25 * cyc(1) + 0.12 * cyc(3, 0.3) + 0.08 * cyc(5, 0.7))
    buf += noise(r, 8, 2500, 7000, 1, True) * np.clip(0.2 + 0.35 * cyc(2, 0.4) + 0.25 * cyc(3, 0.1), 0, None) ** 2 * 0.25
    for _ in range(7):  # bird phrases: short sine chirps that bend up and back
        pos = r.uniform(0, 8); f0 = r.uniform(2600, 4600); amp = r.uniform(0.12, 0.3); bend = r.choice([0.25, -0.18, 0.4])
        for _ in range(r.integers(2, 6)):
            s = r.uniform(0.06, 0.11); u = np.linspace(0, 1, n_(s))
            put(buf, pos * SR, osc(f0 * (1 + bend * np.sin(np.pi * u))) * np.sin(np.pi * u) ** 2, amp)
            pos += s + r.uniform(0.05, 0.12)
    return verb(buf, 0.15, 0.6, True)

@sound('ambience_room', 1, 8.0, 8.0, "indoor room: the streamer's computer hum and room tone", peak=-12.0, loop=True)
def ambience_room(r, v):
    t = np.arange(LOOP_N) / SR
    hum = sum(a * np.sin(2 * np.pi * f * t + i) for i, (f, a) in enumerate([(50, 0.5), (100, 0.3), (150, 0.12), (250, 0.05), (1187.5, 0.008)]))
    buf = hum * (1 + 0.05 * cyc(1)) + noise(r, 8, 180, 1400, 1, True) * 0.3 * (1 + 0.06 * cyc(2)) + noise(r, 8, 30, 300, 1, True) * 0.3
    for _ in range(5):  # faint drive ticks
        put(buf, r.uniform(0, 8) * SR, click(r, 0.004, 2000, 5000), 0.05)
    return buf

@sound('ambience_dungeon', 1, 8.0, 8.0, 'dungeon and cave areas', peak=-6.0, loop=True)
def ambience_dungeon(r, v):
    t = np.arange(LOOP_N) / SR
    drone = sum(a * np.sin(2 * np.pi * f * t) for f, a in [(55, 1), (55.125, 0.6), (82.5, 0.4), (110.25, 0.3)]) * 0.25 * (1 + 0.2 * cyc(1, 0.3))
    buf = drone + noise(r, 8, 30, 200, 1, True) * 0.4 * (0.6 + 0.4 * cyc(1, 0.2))
    buf += noise(r, 8, 380, 460, 3, True) * np.clip(cyc(1, 0.6), 0, None) ** 2 * 0.15 + noise(r, 8, 560, 640, 3, True) * np.clip(cyc(2, 0.1), 0, None) ** 2 * 0.1
    for _ in range(6):  # water drips
        f = r.uniform(1400, 2400)
        put(buf, r.uniform(0, 8) * SR, blip(f, 0.07, 'sine', f1=f * 1.5, a=0.002, curve=0.4), r.uniform(0.15, 0.3))
    return verb(buf, 0.5, 1.6, True)

# ---------------------------------------------------------------- music loops (original tunes)

CH = {  # chord -> (bass note, triad), MIDI numbers
    'G': (43, (55, 59, 62)), 'Bm': (47, (59, 62, 66)), 'C': (48, (55, 60, 64)), 'D': (50, (57, 62, 66)),
    'Em': (52, (55, 59, 64)), 'Am': (45, (57, 60, 64)), 'G/B': (47, (55, 59, 62)), 'A': (45, (57, 61, 64)),
}

def i_mallet(f, sec):
    n = n_(sec + 0.25); t = np.arange(n) / SR
    ph = np.cumsum(f * (1 + 0.004 * np.sin(2 * np.pi * 5.5 * t) * np.clip((t - 0.15) / 0.2, 0, 1))) / SR
    x = np.sin(2 * np.pi * ph) + 0.4 * np.sin(4 * np.pi * ph) * np.exp(-t / 0.25) + 0.15 * np.sin(8 * np.pi * ph) * np.exp(-t / 0.03)
    return x * np.minimum(t / 0.004, 1) * np.exp(-t / 0.45) * np.clip((sec + 0.25 - t) / 0.25, 0, 1)

def i_bell(f, sec):
    return bell(f, sec + 0.6, 2, 1.2)

def i_bass(f, sec):
    n = n_(sec); t = np.arange(n) / SR
    return osc(f, sec, 'tri') * np.exp(-t / 0.9) * gate(n, 0.006, 0.05)

def i_pluck(f, sec):
    n = n_(sec)
    return filt(osc(f, sec, 'pulse', duty=0.25), hi=2500) * ad(n, 0.003, 0.5) * gate(n, 0.002, 0.02)

def i_pad(f, sec):
    n = n_(sec + 0.5); s = n / SR
    return (osc(f, s, 'tri') + osc(f * 1.006, s, 'tri') + 0.5 * osc(f * 2, s)) * gate(n, 0.35, 0.5)

def song(r, bpm, chords, melody, lead, title):
    bar = SR * 240 // bpm; assert bar * bpm == SR * 240, 'tempo must give whole-sample bars'
    e = bar / 8; buf = np.zeros(bar * len(chords))
    hat = lambda: click(r, 0.035, 6000, 12000)
    for b, name in enumerate(chords):
        root, triad = CH[name]; at = lambda pos: b * bar + round(pos * e)
        if title:  # slow: pad chord, long bass, quarter-note plucks, shaker
            for m in triad: put(buf, at(0), i_pad(note(m), 8 * e / SR), 0.07)
            put(buf, at(0), i_bass(note(root), 4 * e / SR), 0.3); put(buf, at(4), i_bass(note(root + 7), 4 * e / SR), 0.25)
            for q in range(4): put(buf, at(q * 2), i_pluck(note(triad[(q * 2) % 3] + 12), 2 * e / SR), 0.1)
            put(buf, at(0), blip(110, 0.16, 'sine', f1=42, a=0.002), 0.25)
            for k in range(8): put(buf, at(k), hat(), 0.05 if k % 2 else 0.025)
        else:  # walking: bouncing bass, eighth-note arpeggio, kick / rim / hats
            for pos, ln, off in ((0, 3, 0), (3, 1, 0), (4, 2, 7), (6, 2, 0)): put(buf, at(pos), i_bass(note(root + off), ln * e / SR), 0.3)
            for k in range(8): put(buf, at(k), i_pluck(note(triad[(0, 1, 2, 1)[k % 4]]), e / SR), 0.22)
            for k in (0, 4): put(buf, at(k), blip(120, 0.14, 'sine', f1=42, a=0.002), 0.3)
            for k in (2, 6): put(buf, at(k), lay(click(r, 0.05, 1500, 3500), (0, blip(800, 0.02, 'sine', a=0.001), 0.4)), 0.12)
            for k in range(8): put(buf, at(k), hat(), 0.07 if k % 2 else 0.035)
    pos = 0
    for m, ln in melody:
        if m: put(buf, round(pos * e), lead(note(m), ln * e / SR * 0.95), 0.6)
        pos += ln
    assert pos == 8 * len(chords), 'melody must fill the bars exactly'
    return verb(buf, 0.18, 0.9, True)

@sound('music_title', 1, 24.0, 24.0, 'title screen music (8 bars, D mixolydian, 80 BPM)', loop=True)
def music_title(r, v):
    mel = [(78, 4), (81, 2), (78, 2),  (76, 6), (79, 2),  (74, 2), (74, 2), (71, 2), (74, 2),  (78, 6), (None, 2),
           (78, 2), (78, 1), (76, 1), (74, 2), (71, 2),  (74, 4), (79, 4),  (79, 2), (76, 2), (72, 2), (76, 2),  (76, 5), (73, 1), (69, 2)]
    return song(r, 80, ['D', 'C', 'G', 'D', 'Bm', 'G', 'C', 'A'], mel, i_bell, True)

@sound('music_walk', 1, 40.0, 40.0, 'calm walking music while exploring (16 bars, G major, 96 BPM)', loop=True)
def music_walk(r, v):
    mel = [(71, 2), (71, 1), (74, 1), (74, 2), (71, 2),  (69, 1), (71, 1), (74, 2), (71, 2), (None, 2),
           (76, 2), (76, 1), (74, 1), (72, 2), (76, 2),  (74, 3), (72, 1), (69, 2), (None, 2),
           (71, 2), (71, 1), (74, 1), (79, 2), (74, 2),  (76, 1), (74, 1), (71, 2), (67, 2), (71, 2),
           (72, 2), (72, 1), (71, 1), (69, 2), (72, 2),  (69, 1), (71, 1), (74, 4), (None, 2),
           (76, 2), (79, 2), (76, 1), (74, 1), (72, 2),  (74, 2), (74, 1), (71, 1), (67, 4),
           (72, 2), (76, 2), (72, 1), (71, 1), (69, 2),  (66, 2), (69, 2), (74, 2), (None, 2),
           (79, 2), (79, 1), (78, 1), (76, 2), (71, 2),  (76, 1), (74, 1), (72, 2), (76, 2), (67, 2),
           (69, 2), (72, 2), (76, 2), (72, 2),  (74, 3), (72, 1), (69, 2), (None, 2)]
    chords = ['G', 'Bm', 'C', 'D', 'G', 'Em', 'Am', 'D', 'C', 'G/B', 'Am', 'D', 'Em', 'C', 'Am', 'D']
    return song(r, 96, chords, mel, i_mallet, False)

# ---------------------------------------------------------------- build, self-test, spectrograms

def files_of(s): return ['%s_%d.wav' % (s['id'], i + 1) for i in range(s['count'])]

def build():
    os.makedirs(OUT, exist_ok=True); manifest = {}
    for s in SOUNDS:
        secs = []
        for v, name in enumerate(files_of(s)):
            x = finalize(s['fn'](np.random.default_rng(zlib.crc32(name.encode())), v), s)
            write_wav(os.path.join(OUT, name), x, s['loop']); secs.append(round(len(x) / SR, 3))
        manifest[s['id']] = {'files': ['res://assets/sounds/' + f for f in files_of(s)], 'seconds': secs, 'loop': s['loop'], 'use': s['use']}
    with open(os.path.join(OUT, 'sounds.json'), 'w', encoding='utf-8') as fh:
        json.dump(manifest, fh, indent=1)

def check():
    bad = []; total = 0
    with open(os.path.join(OUT, 'sounds.json'), encoding='utf-8') as fh:
        manifest = json.load(fh)
    for s in SOUNDS:
        if manifest.get(s['id'], {}).get('files') != ['res://assets/sounds/' + f for f in files_of(s)]: bad.append((s['id'], 'manifest entry wrong'))
        for name in files_of(s):
            total += 1; fail = lambda why: bad.append((name, why))
            try:
                with wave.open(os.path.join(OUT, name)) as w:
                    fmt = (w.getnchannels(), w.getsampwidth(), w.getframerate())
                    x = np.frombuffer(w.readframes(w.getnframes()), dtype='<i2') / 32768.0
            except (OSError, wave.Error, EOFError) as err:
                fail('unreadable: %s' % err); continue
            if fmt != (1, 2, SR): fail('format %s, want 16-bit mono 44.1 kHz' % (fmt,))
            sec = len(x) / SR; peak = 20 * np.log10(np.abs(x).max() + 1e-9)
            if not s['lo'] - 1e-6 <= sec <= s['hi'] + 1e-6: fail('length %.3f s outside %.2f-%.2f' % (sec, s['lo'], s['hi']))
            if abs(peak - s['peak']) > 0.6: fail('peak %.1f dBFS, want %.1f' % (peak, s['peak']))
            if np.abs(x).max() >= 32766 / 32768: fail('clipping')
            if abs(x.mean()) > 0.004: fail('DC offset %.4f' % x.mean())
            if s['loop']:
                step = np.abs(np.diff(x))
                if abs(x[0] - x[-1]) > max(np.percentile(step, 99.9), 0.004): fail('loop seam jumps %.4f' % abs(x[0] - x[-1]))
            elif max(abs(x[0]), abs(x[-1])) > 0.01: fail('does not start and end near zero')
    for b in bad: print('FAIL', *b)
    print('self-test: %d files, %d problems' % (total, len(bad)))
    return not bad

SHEET = ['ui_move_1', 'ui_select_1', 'keyboard_click_1', 'footstep_grass_1', 'jump_1', 'dash_1', 'pickup_coin_1', 'door_open_1',
         'swing_1', 'hit_heavy_1', 'explosion_1', 'magic_cast_1', 'boss_roar_1', 'level_clear_1', 'ambience_garden_1', 'music_walk_1']

def spectro():
    os.makedirs(SPECTRO, exist_ok=True)
    ff = ['ffmpeg', '-v', 'error', '-y']; ins = []
    for name in SHEET:
        png = os.path.join(SPECTRO, name + '.png'); ins += ['-i', png]
        subprocess.run(ff + ['-i', os.path.join(OUT, name + '.wav'), '-lavfi', 'showspectrumpic=s=420x200:legend=0:scale=log:stop=11025', png], check=True)
    graph = ''.join('[%d:v]' % i for i in range(len(SHEET))) + 'xstack=inputs=%d:layout=%s' % (
        len(SHEET), '|'.join('%d_%d' % (i % 4 * 424, i // 4 * 204) for i in range(len(SHEET))))
    subprocess.run(ff + ins + ['-filter_complex', graph, os.path.join(SPECTRO, 'contact_sheet.png')], check=True)
    print('contact sheet (4 per row, in this order): ' + ', '.join(SHEET))

if __name__ == '__main__':
    if '--check' not in sys.argv: build()
    ok = check()
    if '--spectro' in sys.argv: spectro()
    sys.exit(0 if ok else 1)

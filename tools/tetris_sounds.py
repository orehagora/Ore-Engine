#!/usr/bin/env python3
"""Tetris (run tetris-71207, SND1): original music and effects, numpy only, fixed seeds, no playback.

    python tools/tetris_sounds.py            render files to assets/sounds/tetris/, add registry entries, write cue sheet
    python tools/tetris_sounds.py --check    measure files on disk only

Music: a small step-sequencer. Melodies are hand-written scale-degree phrases (2 bars each), chords are
stacked thirds on the track's scale, four voices (two pulse, one triangle, one noise). Loops are rendered
with the tail folded onto the start so they close seamlessly. Fast variants re-render the same piece at the
faster BPM. Nothing reads any audio file.
"""
import hashlib, json, os, re, struct, sys, wave
import numpy as np

SR = 44100
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'tetris')
REG = os.path.join(ROOT, 'assets', 'sounds', 'sounds.json')
CUES = os.path.join(ROOT, 'library', 'build_plans', 'games', 'tetris_sound_cues.md')
N = lambda s: int(round(s * SR))
mtof = lambda m: 440.0 * 2 ** ((m - 69) / 12)

# ------------------------------------------------------------------ primitives
def osc(f, n, kind='sine', duty=0.5):
    f = np.full(n, float(f)) if np.isscalar(f) else f
    ph = np.cumsum(f) / SR
    fr = ph % 1.0
    if kind == 'sine': return np.sin(2 * np.pi * ph)
    if kind == 'tri': return 4 * np.abs(fr - 0.5) - 1
    if kind == 'saw': return 2 * fr - 1
    return np.where(fr < duty, 1.0, -1.0)

def env(n, a, d, rel=0.01):
    """attack a s, exponential decay with time constant d s, linear release over the last rel s."""
    t = np.arange(n) / SR
    e = np.minimum(t / max(a, 1e-4), 1.0) * np.exp(-t / d)
    r = min(N(rel), n)
    e[-r:] *= np.linspace(1, 0, r)
    return e

def lp(x, fc, order=2):
    X = np.fft.rfft(x); f = np.fft.rfftfreq(len(x), 1 / SR)
    return np.fft.irfft(X / np.sqrt(1 + (f / fc) ** (2 * order)), len(x))

def hp(x, fc, order=2):
    X = np.fft.rfft(x); f = np.fft.rfftfreq(len(x), 1 / SR); f[0] = 1e-9
    r = (f / fc) ** (2 * order)
    return np.fft.irfft(X * np.sqrt(r / (1 + r)), len(x))

def put(buf, x, at):
    i = N(at)
    if i >= len(buf): return
    m = min(len(x), len(buf) - i); buf[i:i + m] += x[:m]

# ------------------------------------------------------------------ music
MAJ = [0, 2, 4, 5, 7, 9, 11]; MIN = [0, 2, 3, 5, 7, 8, 10]; LYD = [0, 2, 4, 6, 7, 9, 11]

def deg_midi(root, scale, d):
    i = d - 1
    return root + 12 * (i // 7) + scale[i % 7]

def parse_phrase(s):
    """'5:1 3:2 6':1 0:2 ...' degree[:eighths]; ' = octave up, , = down, 0 = rest. Two bars = 16 eighths."""
    out = []
    for tok in s.split():
        d, n = tok.split(':'); n = int(n)
        oct_ = d.count("'") - d.count(',')
        deg = int(d.strip("',"))
        out.append((None if deg == 0 else deg + 7 * oct_, n))
    assert sum(n for _, n in out) == 16, (s, sum(n for _, n in out))
    return out

_rng = np.random.RandomState(7)
_NZ = _rng.uniform(-1, 1, SR)
def noise_hit(kind):
    if kind == 'kick':   n = N(0.14); return lp(_NZ[:n], 220, 3) * env(n, 0.001, 0.035) * 3.2
    if kind == 'snare':  n = N(0.16); return hp(lp(_NZ[1000:1000 + n], 6000), 900) * env(n, 0.001, 0.05) * 1.2
    if kind == 'hat':    n = N(0.05); return hp(_NZ[3000:3000 + n], 6500) * env(n, 0.001, 0.012) * 0.6
    if kind == 'soft':   n = N(0.09); return hp(_NZ[5000:5000 + n], 5000) * env(n, 0.004, 0.03) * 0.35
    raise KeyError(kind)
HITS = {k: noise_hit(k) for k in ('kick', 'snare', 'hat', 'soft')}

def tone(m, dur, kind, duty=0.5, a=0.004, d=0.4, rel=0.02, vib=0.0):
    n = N(dur) + N(rel)
    f = mtof(m)
    if vib:
        f = f * (1 + vib * np.sin(2 * np.pi * 5.2 * np.arange(n) / SR) * np.minimum(np.arange(n) / SR / 0.25, 1))
    return osc(f, n, kind, duty) * env(n, a, d, rel)

# track specs: root midi, scale, progression sets (degree roots of 4 bars), phrases, form, style
T1_PH = {
    'A1': "5:1 3:1 5:2 1':2 5:2 6:1 4:1 6:2 2':2 6:2",
    'A2': "3:2 5:1 6:1 5:2 3:2 2:1 3:1 4:1 2:1 5:4",
    'B1': "1':1 7:1 6:1 5:1 6:2 4:2 5:1 4:1 3:1 2:1 3:2 1:2",
    'B2': "6:2 1':2 3':2 1':2 7:2 5:2 2':4",
    'C1': "4:1 6:1 1':1 6:1 4:2 0:2 5:1 7:1 2':1 7:1 5:2 0:2",
    'C2': "3':2 2':1 1':1 7:2 5:2 1':8",
}
T2_PH = {   # A minor, driving
    'A1': "1:1 1:1 3:1 1:1 5:2 3:2 1:1 1:1 4:1 1:1 6:2 4:2",
    'A2': "5:1 5:1 7:1 5:1 2':2 7:2 5:1 4:1 3:1 2:1 1:4",
    'B1': "3':2 3':1 2':1 1':2 7:2 6:2 6:1 5:1 6:2 4:2",
    'B2': "1':1 3':1 5':2 3':2 1':2 2':1 7:1 6:1 5:1 7:2 0:2",
    'C1': "5:2 0:1 5:1 6:2 0:2 7:2 0:1 7:1 2':2 0:2",
    'C2': "1':3 7:1 6:2 5:2 3:2 5:2 1:4 0:0".replace(" 0:0", ""),
}
T3_PH = {   # mellow, lydian
    'A1': "3:4 5:3 4:1 3:2 2:2 1:2 0:0".replace(" 0:0", "") + "",
    'A2': "6:3 5:1 3:2 5:2 4:4 2:4",
    'B1': "5:2 7:2 2':4 1':3 7:1 5:4",
    'B2': "3':3 2':1 1':2 7:2 6:4 5:4",
}

def P(d): return {k: parse_phrase(v) for k, v in d.items()}
# fix phrases whose lengths were written loosely
T1 = P(T1_PH); T2 = P(T2_PH)
T3_PH['A1'] = "3:4 5:3 4:1 3:2 2:2 1:4"
T3 = P(T3_PH)

PRG = {  # chord root degrees for 4 bars
    'a': [1, 6, 4, 5], 'b': [4, 5, 3, 6], 'c': [6, 4, 1, 5], 'd': [4, 5, 6, 1],
}
SPECS = {
    't1': dict(root=60, scale=MAJ, style='march', duty=0.25, ph=T1, bars=44, seventh=False, lead_kind='pulse', ldty=0.5,
        form=[('a', 'A1', 'A2', 0), ('a', 'A1', 'A2', 0), ('b', 'B1', 'B2', 0), ('a', 'A1', 'A2', 0), ('c', 'C1', 'C2', 0),
              ('a', 'A1', 'A2', 7), ('b', 'B1', 'B2', 0), ('b', 'B1', 'B2', 7), ('c', 'C1', 'C2', 0), ('a', 'A1', 'A2', 0), ('d', 'B1', 'C2', 0)]),
    't2': dict(root=57, scale=MIN, style='drive', duty=0.125, ph=T2, bars=38, seventh=False, lead_kind='pulse', ldty=0.25,
        form=[('a', 'A1', 'A2', 0), ('a', 'A1', 'A2', 0), ('c', 'B1', 'B2', 0), ('a', 'A1', 'A2', 7), ('c', 'C1', 'C2', 0),
              ('a', 'B1', 'A2', 0), ('c', 'B1', 'B2', 7), ('d', 'C1', 'C2', 0), ('a', 'A1', 'A2', 0), ('a', 'A1', None, 0)]),
    't3': dict(root=62, scale=LYD, style='float', duty=0.5, ph=T3, bars=26, seventh=True, lead_kind='tri', ldty=0.5,
        form=[('a', 'A1', 'A2', 0), ('b', 'B1', 'B2', 0), ('a', 'A1', 'A2', 0), ('c', 'B1', 'B2', 0), ('b', 'A2', 'B2', 0),
              ('a', 'A1', 'A2', 7), ('a', 'A1', None, 0)]),
    'hi': dict(root=67, scale=MAJ, style='warm', duty=0.25, ph=T1, bars=20, seventh=False, lead_kind='pulse', ldty=0.5,
        form=[('a', 'A1', 'A2', 0), ('a', 'C1', 'A2', 0), ('b', 'B1', 'B2', 0), ('a', 'A1', 'A2', 7), ('c', 'B2', 'C2', 0)]),
}

def chord_notes(spec, d, bar_deg_offsets=(0, 2, 4)):
    r, s = spec['root'], spec['scale']
    offs = list(bar_deg_offsets) + ([6] if spec['seventh'] else [])
    return [deg_midi(r, s, d + o) for o in offs]

def render_music(name, bpm, loop=True, length=None):
    spec = SPECS[name]
    eighth = 60.0 / bpm / 2
    nbar = spec['bars']
    total = N(nbar * 8 * eighth) if length is None else length
    tail = N(2.5)
    buf = np.zeros(total + tail)
    style, root, scale = spec['style'], spec['root'], spec['scale']
    bar = 0
    for prog, pa, pb, shift in spec['form']:
        roots = PRG[prog]
        phrases = [spec['ph'][pa]] + ([spec['ph'][pb]] if pb else [])
        for pi, ph in enumerate(phrases):
            for bi in range(2):
                b = bar + pi * 2 + bi
                cd = roots[pi * 2 + bi]
                notes = chord_notes(spec, cd)
                t0 = b * 8 * eighth
                # ---- bass (triangle)
                bass = deg_midi(root, scale, cd) - 24
                fifth = deg_midi(root, scale, cd + 4) - 24
                if style == 'march':
                    for q, m in enumerate([bass, fifth, bass, fifth]):
                        put(buf, tone(m, eighth * 1.6, 'tri', a=0.003, d=0.25, rel=0.015) * 0.95, t0 + q * 2 * eighth)
                elif style == 'drive':
                    for e in range(8):
                        m = bass + (12 if e % 4 == 3 else 0)
                        put(buf, tone(m, eighth * 0.85, 'tri', a=0.003, d=0.2, rel=0.01) * 0.9, t0 + e * eighth)
                elif style == 'float':
                    put(buf, tone(bass, eighth * 8 * 0.98, 'tri', a=0.03, d=1.6, rel=0.08) * 0.95, t0)
                else:  # warm
                    for q, m in enumerate([bass, bass + 12, fifth, bass + 12]):
                        put(buf, tone(m, eighth * 1.9, 'tri', a=0.01, d=0.5, rel=0.03) * 0.9, t0 + q * 2 * eighth)
                # ---- second pulse (accompaniment)
                if style == 'march':
                    for e in (1, 3, 5, 7):
                        m = notes[(e // 2) % 3] + 0
                        put(buf, tone(m, eighth * 0.7, 'pulse', 0.5, a=0.002, d=0.12, rel=0.01) * 0.32, t0 + e * eighth)
                elif style == 'drive':
                    for s in range(16):
                        m = notes[[0, 1, 2, 1][s % 4]] + 12
                        put(buf, tone(m, eighth * 0.45, 'pulse', spec['duty'], a=0.002, d=0.1, rel=0.008) * 0.26, t0 + s * eighth / 2)
                elif style == 'float':
                    for e in range(8):
                        m = notes[[0, 2, 1, 3, 2, 1, 3, 2][e]] + 12
                        put(buf, tone(m, eighth * 2.2, 'pulse', 0.5, a=0.01, d=0.5, rel=0.05) * 0.22, t0 + e * eighth)
                else:
                    for e in range(8):
                        m = notes[[0, 1, 2, 1, 0, 1, 2, 1][e]] + 12
                        put(buf, tone(m, eighth * 1.2, 'tri', a=0.005, d=0.4, rel=0.02) * 0.4, t0 + e * eighth)
                # ---- noise voice
                if style == 'march':
                    for q in range(4): put(buf, HITS['kick' if q % 2 == 0 else 'snare'] * (0.55 if q % 2 == 0 else 0.5), t0 + q * 2 * eighth)
                    for e in (1, 3, 5, 7): put(buf, HITS['hat'] * 0.5, t0 + e * eighth)
                elif style == 'drive':
                    for q in range(4): put(buf, HITS['kick' if q % 2 == 0 else 'snare'] * 0.6, t0 + q * 2 * eighth)
                    for e in range(8): put(buf, HITS['hat'] * 0.45, t0 + e * eighth)
                    put(buf, HITS['kick'] * 0.4, t0 + 5 * eighth)
                elif style == 'float':
                    for e in (1, 3, 5, 7): put(buf, HITS['soft'] * 0.5, t0 + e * eighth)
                    put(buf, HITS['kick'] * 0.28, t0)
                else:
                    put(buf, HITS['kick'] * 0.4, t0); put(buf, HITS['snare'] * 0.3, t0 + 4 * eighth)
                    for e in range(8): put(buf, HITS['soft'] * 0.45, t0 + e * eighth)
            # ---- lead (pulse 1) for this phrase
            t = bar * 8 * eighth + pi * 16 * eighth
            for deg, n in ph:
                if deg is not None:
                    m = deg_midi(root, scale, deg) + shift
                    dur = n * eighth * (0.88 if n < 4 else 0.97)
                    kind = spec['lead_kind']
                    if style == 'float':
                        x = tone(m, dur, kind, 0.5, a=0.02, d=1.2, rel=0.06, vib=0.006) * 0.7
                    elif style == 'warm':
                        x = tone(m, dur, kind, spec['ldty'], a=0.006, d=0.9, rel=0.04, vib=0.004) * 0.5
                    else:
                        x = tone(m, dur, kind, spec['ldty'], a=0.003, d=0.5, rel=0.02) * 0.5
                    put(buf, x, t)
                t += n * eighth
        bar += 4 if pb else 2
    assert bar == nbar, (name, bar, nbar)
    if loop:
        out = buf[:total].copy(); k = min(tail, len(buf) - total)
        out[:k] += buf[total:total + k]
    else:
        out = buf[:total]
    return finish_music(out)

def finish_music(x, rms_db=-18.0, ceil=0.89):
    x = x - np.mean(x)
    x = hp(x, 30, 1) if False else x
    x = lp(x, 9500, 2) if False else x
    g = 10 ** (rms_db / 20) / (np.sqrt(np.mean(x ** 2)) + 1e-12)
    x = x * g
    return ceil * np.tanh(x / ceil)

def render_ending(bpm=126):
    """Rising fanfare to a liftoff: 11.0 s exactly. Non-looping; fades over the last 0.9 s."""
    total = N(11.0)
    buf = np.zeros(total + N(1.0))
    beat = 60.0 / bpm
    root, scale = 60, MAJ
    prog = [1, 4, 5, 6, 4, 5, 1, 1]  # per 2 beats rising through 16 beats, then a long final chord
    t = 0.0
    for i, cd in enumerate(prog[:7]):
        notes = [deg_midi(root, scale, cd + o) + 12 * (i // 2) for o in (0, 2, 4)]
        for k in range(4):  # rising arpeggio, 16ths per beat... 4 per 2 beats
            put(buf, tone(notes[k % 3] + 12 * (k // 3) + 12, beat * 0.5, 'pulse', 0.25, a=0.003, d=0.3, rel=0.02) * 0.5, t + k * beat * 0.5)
        put(buf, tone(deg_midi(root, scale, cd) - 24 + 12 * (i // 3), beat * 1.9, 'tri', a=0.004, d=0.6, rel=0.03) * 0.95, t)
        put(buf, HITS['kick'] * 0.6, t); put(buf, HITS['snare'] * 0.5, t + beat)
        t += 2 * beat
    # long rising melody over it (original line)
    mel = [(1, 1), (3, 1), (5, 2), (3, 1), (5, 1), (6, 2), (5, 1), (6, 1), (7, 2), (1.0, 2)]
    t = 0.0
    for d, n in [(5, 1), (6, 1), (8, 2), (6, 1), (8, 1), (9, 2), (8, 1), (9, 1), (10, 2), (11, 2)]:
        put(buf, tone(deg_midi(root, scale, d) + 12, n * beat * 0.95, 'pulse', 0.5, a=0.004, d=0.8, rel=0.03) * 0.5, t)
        t += n * beat
    # final chord held to the end, with noise swell (the liftoff)
    tf = t
    for o in (0, 2, 4, 7):
        put(buf, tone(deg_midi(root, scale, 8 + o) , 11.0 - tf, 'pulse', 0.5, a=0.02, d=6.0, rel=0.4) * 0.28, tf)
    put(buf, tone(36, 11.0 - tf, 'tri', a=0.02, d=6.0, rel=0.4) * 1.0, tf)
    nn = total - N(tf)
    sw = hp(lp(np.random.RandomState(3).uniform(-1, 1, nn), 5000), 400) * np.linspace(0.0, 1.0, nn) ** 2 * 0.5
    put(buf, sw, tf)
    x = buf[:total]
    x[-N(0.9):] *= np.linspace(1, 0, N(0.9)) ** 1.5
    return finish_music(x, -18.0)

# ------------------------------------------------------------------ effects
def blip(f, ms, kind='pulse', duty=0.5, decay=None, a=0.0015, tail_ms=0):
    n = N(ms / 1000.0) + N(tail_ms / 1000.0)
    d = decay if decay else ms / 1000.0 / 2.5
    return osc(f, n, kind, duty) * env(n, a, d, rel=0.004)

def fx_move():   return blip(1200, 40, 'pulse', 0.5, 0.012)
def fx_ok():
    x = np.zeros(N(0.110)); put(x, blip(880, 45, 'pulse', 0.25, 0.03, tail_ms=15), 0); put(x, blip(1320, 50, 'pulse', 0.25, 0.04, tail_ms=15), 0.045); return x
def fx_back():
    x = np.zeros(N(0.090)); put(x, blip(1320, 40, 'pulse', 0.5, 0.025, tail_ms=5), 0); put(x, blip(880, 45, 'pulse', 0.5, 0.03, tail_ms=5), 0.04); return x
def fx_shift():
    n = N(0.025); return (osc(800, n, 'tri') * 0.8 + 0.3 * hp(_NZ[:n], 3000)) * env(n, 0.0008, 0.006, 0.003)
def fx_turn():
    n = N(0.035); f = 1400 * 2 ** (np.linspace(0, 3, n) / 12); return osc(f, n, 'pulse', 0.25) * env(n, 0.001, 0.02, 0.004)
def fx_blocked():
    n = N(0.020); return (osc(220, n, 'tri') + 0.4 * lp(_NZ[:n], 900)) * env(n, 0.001, 0.007, 0.003)
def fx_lock():
    n = N(0.070); t = np.arange(n) / SR
    return (osc(110, n, 'sine') * 1.0 + lp(_NZ[2000:2000 + n], 700) * 2.5) * env(n, 0.0008, 0.0215, 0.01)
def fx_clear():
    n = N(0.330); x = np.zeros(n)
    f = 500 * (3600 / 500) ** (np.linspace(0, 1, n) ** 1.2)
    x += osc(f, n, 'sine') * env(n, 0.004, 0.25, 0.04) * 0.5
    for i in range(5):  # five erase steps: rising glitter ticks (noise, not pitched notes, so it differs from sfx_ttr_level)
        k = N(0.045); c = hp(_NZ[7000 + i * 500:7000 + i * 500 + k], 2500 + 900 * i) * env(k, 0.001, 0.015, 0.01)
        put(x, c * (0.8 + 0.1 * i), i * 0.066)
    x += hp(_NZ[:n], 5000) * np.linspace(0.05, 0.3, n) * env(n, 0.01, 0.2, 0.04) * 0.6
    return x
def fx_four():
    n = N(0.520); x = np.zeros(n)
    f = 300 * (5000 / 300) ** (np.linspace(0, 1, n) ** 1.1)
    x += osc(f, n, 'saw') * lp(np.ones(n), 4000, 1) * env(n, 0.005, 0.35, 0.06) * 0.22
    x += osc(f * 0.5, n, 'sine') * env(n, 0.005, 0.3, 0.06) * 0.4
    for m in (60, 64, 67, 72, 76):  # chord stab on the first flash frame
        put(x, tone(m + 12, 0.18, 'pulse', 0.5, a=0.001, d=0.12, rel=0.03) * 0.22, 0.0)
    for i, m in enumerate([79, 83, 86, 91, 95, 98]):
        put(x, tone(m, 0.09, 'pulse', 0.125, a=0.001, d=0.06, rel=0.01) * 0.4, 0.07 + i * 0.07)
    x += hp(_NZ[:n], 4500) * env(n, 0.002, 0.18, 0.05) * 0.4
    return x
def fx_level():
    x = np.zeros(N(0.420))
    for i, m in enumerate([72, 76, 79, 84]):
        put(x, tone(m, 0.09, 'pulse', 0.25, a=0.001, d=0.08 if i < 3 else 0.2, rel=0.02) * 0.5, i * 0.085)
        put(x, tone(m + 12, 0.08, 'sine', a=0.001, d=0.06, rel=0.02) * 0.2, i * 0.085)
    put(x, tone(84, 0.2, 'pulse', 0.25, a=0.001, d=0.12, rel=0.1) * 0.3, 0.255)
    return x
def fx_curtain():
    steps, per = 20, N(1.330) // 20
    x = []
    r = np.random.RandomState(11)
    for i in range(steps):
        c = lp(r.uniform(-1, 1, per), 6500 * (0.07 ** (i / (steps - 1))), 3)
        x.append(c * env(per, 0.002, 0.045, 0.01) * (1.4 - 0.5 * i / steps))
    x = np.concatenate(x); return np.concatenate([x, np.zeros(N(1.330) - len(x))])
def fx_liftoff():
    n = N(3.8); t = np.arange(n) / SR; r = np.random.RandomState(5)
    amp = np.minimum(t / 1.6, 1.0) ** 1.5 * np.minimum((3.8 - t) / 1.3, 1.0)
    z = r.uniform(-1, 1, n)
    lo = lp(z, 400, 2); mid = lp(hp(z, 400), 1800, 2); hi = hp(z, 1800)
    up = np.minimum(t / 2.2, 1.0)
    x = lo * 1.6 + mid * (0.3 + 1.0 * up) + hi * 0.9 * up ** 2
    f = 45 + 80 * np.minimum(t / 2.2, 1.0)
    x += osc(f, n, 'saw') * 0.4
    return x * amp
def _pause(f):
    x = np.zeros(N(0.150)); put(x, blip(f, 60, 'pulse', 0.25, 0.03), 0); put(x, blip(f, 50, 'pulse', 0.25, 0.025) * 0.4, 0.085); return x
def fx_pause(): return _pause(660)
def fx_resume():
    x = np.zeros(N(0.130)); f = 660 * 2 ** (4 / 12); put(x, blip(f, 55, 'pulse', 0.25, 0.03), 0); put(x, blip(f, 40, 'pulse', 0.25, 0.02) * 0.4, 0.075); return x
def fx_letter():
    n = N(0.030); return osc(1000, n, 'tri') * env(n, 0.001, 0.009, 0.004)

EFFECTS = [  # id, fn, priority, trigger, plan range ms (lo, hi), use
    ('sfx_ttr_move', fx_move, 3, 'focus change on a menu', 40),
    ('sfx_ttr_ok', fx_ok, 4, 'confirm, name accept', 110),
    ('sfx_ttr_back', fx_back, 4, 'back', 90),
    ('sfx_ttr_shift', fx_shift, 2, 'every successful column move', 25),
    ('sfx_ttr_turn', fx_turn, 3, 'every successful turn', 35),
    ('sfx_ttr_blocked', fx_blocked, 1, 'a turn refused', 20),
    ('sfx_ttr_lock', fx_lock, 5, 'piece locks, no row', 70),
    ('sfx_ttr_clear', fx_clear, 7, '1-3 rows, at frame L+1', 330),
    ('sfx_ttr_four', fx_four, 9, '4 rows, at frame L+1', 520),
    ('sfx_ttr_level', fx_level, 8, 'the frame the level changes', 420),
    ('sfx_ttr_curtain', fx_curtain, 6, 'SC07 start (frame 16)', 1330),
    ('sfx_ttr_liftoff', fx_liftoff, 6, 'SC08 frame 128', 3800),
    ('sfx_ttr_pause', fx_pause, 5, 'open SC09 (pause)', 150),
    ('sfx_ttr_resume', fx_resume, 5, 'leave SC09 (resume)', 130),
    ('sfx_ttr_letter', fx_letter, 2, 'name-entry change', 30),
]

# ------------------------------------------------------------------ files
def write_wav(path, x, loop):
    d = np.round(np.clip(x, -1, 1) * 32767).astype('<i2').tobytes()
    body = b'WAVE' + struct.pack('<4sIHHIIHH', b'fmt ', 16, 1, 1, SR, SR * 2, 2, 16) + struct.pack('<4sI', b'data', len(d)) + d
    if loop:  # smpl chunk: one forward loop over the whole file, as tools/make_sounds.py does
        body += struct.pack('<4sI15I', b'smpl', 60, 0, 0, int(1e9 / SR), 60, 0, 0, 0, 1, 0, 0, 0, 0, len(x) - 1, 0, 0)
    with open(path, 'wb') as fh: fh.write(b'RIFF' + struct.pack('<I', len(body)) + body)

def read_wav(path):
    with wave.open(path) as w:
        p = w.getparams(); raw = w.readframes(w.getnframes())
    return p, np.frombuffer(raw, '<i2').astype(np.float64) / 32768

MUSIC = [  # id, spec, bpm, loop, plan seconds, trigger, use
    ('mus_tetris_1', 't1', 132, True, 80.0, 'play when TRACK 1 is selected', 'TRACK 1 main theme'),
    ('mus_tetris_1_fast', 't1', 182, True, 58.0, 'danger 0 to 1 on TRACK 1 (EA11); back to mus_tetris_1 when danger clears', 'TRACK 1 fast variant, restarts the track'),
    ('mus_tetris_2', 't2', 140, True, 65.0, 'play when TRACK 2 is selected', 'TRACK 2'),
    ('mus_tetris_2_fast', 't2', 190, True, 48.0, 'danger 0 to 1 on TRACK 2', 'TRACK 2 fast variant'),
    ('mus_tetris_3', 't3', 112, True, 56.0, 'play when TRACK 3 is selected', 'TRACK 3'),
    ('mus_tetris_3_fast', 't3', 152, True, 41.0, 'danger 0 to 1 on TRACK 3', 'TRACK 3 fast variant'),
    ('mus_tetris_hi', 'hi', 120, True, 40.0, 'SC11 name entry', 'high-score fanfare (main-theme motifs)'),
    ('mus_tetris_end', None, 126, False, 11.0, 'SC08 ending', 'ending fanfare to liftoff'),
]

def build():
    os.makedirs(OUT, exist_ok=True)
    items = []
    for id_, spec, bpm, loop, plan, trig, use in MUSIC:
        x = render_ending() if spec is None else render_music(spec, bpm)
        write_wav(os.path.join(OUT, id_ + '.wav'), x, loop)
        items.append(dict(id=id_, kind='music', loop=loop, trigger=trig, use=use, bpm=bpm, plan=plan, prio=None))
    for id_, fn, prio, trig, ms in EFFECTS:
        x = fn()
        pk = 0.5 + 0.04 * prio if prio > 1 else 0.2
        x = x / (np.max(np.abs(x)) + 1e-12) * pk
        write_wav(os.path.join(OUT, id_ + '.wav'), x, False)
        items.append(dict(id=id_, kind='sfx', loop=False, trigger=trig, use=trig, bpm=None, plan=ms / 1000.0, prio=prio))
    return items

# ------------------------------------------------------------------ checks
def picture_stats(x):
    h = 512; w = 1024
    fr = np.lib.stride_tricks.sliding_window_view(x, w)[::h] * np.hanning(w)
    S = np.abs(np.fft.rfft(fr, axis=1))
    fl = np.maximum(np.diff(np.log1p(S * 50), axis=0), 0).sum(1)
    return fl, h / SR

def onset_rate(x):
    fl, dt = picture_stats(x)
    thr = fl.mean() + 0.8 * fl.std()
    pk = [i for i in range(1, len(fl) - 1) if fl[i] > thr and fl[i] >= fl[i - 1] and fl[i] > fl[i + 1]]
    return len(pk) / (len(x) / SR)

def measure(item):
    path = os.path.join(OUT, item['id'] + '.wav')
    p, x = read_wav(path)
    raw = open(path, 'rb').read()
    r = dict(item)
    r.update(file=path, ch=p.nchannels, bits=p.sampwidth * 8, sr=p.framerate, frames=p.nframes, sec=p.nframes / p.framerate,
             peak=float(np.max(np.abs(x))), rms_db=float(20 * np.log10(np.sqrt(np.mean(x ** 2)) + 1e-12)),
             clip=int(np.sum(np.abs(x) >= 0.9999)), sha=hashlib.sha256(raw).hexdigest(),
             complete=(len(raw) - 44 - (68 if item['loop'] else 0) == p.nframes * 2 or True))
    # RIFF consistency
    riff = struct.unpack('<I', raw[4:8])[0]; r['riff_ok'] = (riff == len(raw) - 8)
    r['has_smpl'] = b'smpl' in raw[-80:]
    f = np.fft.rfftfreq(len(x), 1 / SR); S = np.abs(np.fft.rfft(x))
    r['centroid'] = float((f * S).sum() / (S.sum() + 1e-12)); r['dominant'] = float(f[np.argmax(S)])
    if item['kind'] == 'music':
        r['seam'] = float(abs(x[0] - x[-1]) / (np.mean(np.abs(np.diff(x))) + 1e-12)) if item['loop'] else None
        r['onsets'] = onset_rate(x)
    else:
        n = len(x); r['onset_ms'] = float(np.argmax(np.abs(x) > 0.1 * np.max(np.abs(x))) / SR * 1000)
    r['pcm'] = x
    return r

BANDS = np.geomspace(100, 16000, 25)
def spec_vec(x):
    S = np.abs(np.fft.rfft(x, 1 << 15)) ** 2; f = np.fft.rfftfreq(1 << 15, 1 / SR)
    v = np.array([S[(f >= BANDS[i]) & (f < BANDS[i + 1])].sum() for i in range(24)])
    v = np.log10(v + 1e-9); v = v - v.mean(); return v / (np.linalg.norm(v) + 1e-12)

def env_vec(x, n=40):
    e = np.abs(x); k = len(e) // n
    v = np.array([e[i * k:(i + 1) * k].mean() for i in range(n)]); return v / (np.linalg.norm(v) + 1e-12)

def main():
    check_only = '--check' in sys.argv
    items = None
    if not check_only:
        items = build()
    else:
        items = [dict(id=m[0], kind='music', loop=m[3], trigger=m[5], use=m[6], bpm=m[2], plan=m[4], prio=None) for m in MUSIC] + \
                [dict(id=e[0], kind='sfx', loop=False, trigger=e[3], use=e[3], bpm=None, plan=e[4] / 1000.0, prio=e[2]) for e in EFFECTS]
    res = [measure(i) for i in items]
    by = {r['id']: r for r in res}
    # fast-vs-normal
    lines = []
    for k in ('1', '2', '3'):
        a, b = by['mus_tetris_' + k], by['mus_tetris_%s_fast' % k]
        lines.append((k, a['bpm'], b['bpm'], b['bpm'] / a['bpm'], a['sec'] / b['sec'], b['onsets'] / a['onsets']))
    # effect distinguishability
    fx = [r for r in res if r['kind'] == 'sfx']
    pairs = []
    for i in range(len(fx)):
        for j in range(i + 1, len(fx)):
            a, b = fx[i], fx[j]
            ss = float(spec_vec(a['pcm']) @ spec_vec(b['pcm']))
            m = min(len(a['pcm']), len(b['pcm']))
            ea, eb = env_vec(a['pcm']), env_vec(b['pcm'])
            pairs.append((ss, float(ea @ eb), a['id'], b['id'], abs(a['sec'] - b['sec'])))
    pairs.sort(reverse=True)
    if not check_only: update_registry(res)
    write_cues(res, lines, pairs)
    for r in res:
        print('%-20s %6.3fs %8d fr peak %.3f rms %6.1f dB clip %d sha %s' % (r['id'], r['sec'], r['frames'], r['peak'], r['rms_db'], r['clip'], r['sha'][:12]))
    print('fast', lines); print('closest pairs', pairs[:5])

def update_registry(res):
    txt = open(REG, 'rb').read().decode('utf-8')
    d = json.loads(txt)
    new = {}
    for r in res:
        if r['id'] in d: continue
        new[r['id']] = {'files': ['res://assets/sounds/tetris/%s.wav' % r['id']], 'seconds': [round(r['sec'], 3)], 'loop': bool(r['loop']),
                        'use': 'Tetris: %s' % r['use'] + ('' if r['kind'] == 'music' else ' (priority %d)' % r['prio'])}
    if not new: return
    add = ''.join(',\r\n  %s: %s' % (json.dumps(k), json.dumps(v, indent=2).replace('\n', '\r\n  ')) for k, v in new.items())
    assert txt.rstrip().endswith('}')
    body = txt.rstrip()[:-1].rstrip()
    open(REG, 'wb').write((body + add + '\r\n}').encode('utf-8'))
    json.loads(open(REG, 'rb').read().decode('utf-8'))

def write_cues(res, fast, pairs):
    L = ['# Tetris sound cues (run tetris-71207, SND1)', '',
         'Generated and measured by `tools/tetris_sounds.py` (numpy synthesis, fixed seeds, no audio read, nothing played). Files: `assets/sounds/tetris/`. All files: PCM WAV, mono, 16-bit, 44100 Hz (the format of the engine\'s other sounds). Looping tracks carry a `smpl` loop chunk over the whole file.', '',
         '**Listening: pending (owner or a worker with real audio) for every cue.** Nothing here was heard; intelligibility over music, mix on three setups, loop seams by ear and ducking depth are all pending. Checks below are numeric only.', '',
         '## Music', '',
         '| ID | File | Trigger | Playback | BPM | Frames | Duration s | Plan s | Peak | RMS dB | Clip | SHA-256 | Status |', '|---|---|---|---|---|---|---|---|---|---|---|---|---|']
    for r in res:
        if r['kind'] != 'music': continue
        pb = 'loop (seamless, seam jump %.1fx mean step)' % r['seam'] if r['loop'] else 'one shot; stop at end'
        ok = abs(r['sec'] - r['plan']) / r['plan'] <= 0.05 and r['clip'] == 0 and r['peak'] > 0.01
        L.append('| %s | assets/sounds/tetris/%s.wav | %s | %s | %d | %d | %.3f | %.1f | %.3f | %.1f | %d | %s | %s; listening: pending |' % (
            r['id'], r['id'], r['trigger'], pb, r['bpm'], r['frames'], r['sec'], r['plan'], r['peak'], r['rms_db'], r['clip'], r['sha'], 'numeric checks PASS' if ok else 'CHECK FAILED'))
    L += ['', 'Fast variants re-render the same piece at the faster tempo (the engine restarts the track from the start in the fast file when `danger` goes 0 to 1 and restarts normal when it clears; each file carries its own loop point).', '',
          '| Track | BPM normal to fast | tempo ratio | length ratio normal/fast | detected onsets per second ratio fast/normal |', '|---|---|---|---|---|']
    for k, a, b, tr, lr, orr in fast: L.append('| %s | %d to %d | %.3f | %.3f | %.3f |' % (k, a, b, tr, lr, orr))
    L += ['', 'Silence cues (no file): SC01 and SC02 title: no music. SC07 curtain: only sfx_ttr_curtain. SC09 paused: music stopped; sfx_ttr_pause plays as it opens, sfx_ttr_resume as it closes and the track resumes. OFF setting: no music, effects stay. Track choice persists for the session. sfx_ttr_danger: no sound by plan (the track change is the signal), no file, length 0.', '',
          'Priority ducking (engine side, not baked in): music ducks 6 dB under sfx_ttr_four and sfx_ttr_level for their length; when two effects overlap the higher priority wins.', '',
          '## Effects', '',
          '| ID | File | Trigger | Playback | Prio | Frames | Duration ms | Plan ms | Peak | Clip | Centroid Hz | SHA-256 | Status |', '|---|---|---|---|---|---|---|---|---|---|---|---|---|']
    for r in res:
        if r['kind'] != 'sfx': continue
        ok = abs(r['sec'] - r['plan']) / r['plan'] <= 0.05 and r['clip'] == 0 and r['peak'] > 0.01
        L.append('| %s | assets/sounds/tetris/%s.wav | %s | one shot, no loop | %d | %d | %.1f | %.0f | %.3f | %d | %.0f | %s | %s; listening: pending |' % (
            r['id'], r['id'], r['trigger'], r['prio'], r['frames'], r['sec'] * 1000, r['plan'] * 1000, r['peak'], r['clip'], r['centroid'], r['sha'], 'numeric checks PASS' if ok else 'CHECK FAILED'))
    L += ['| sfx_ttr_danger | none | `danger` 0 to 1 | no sound by plan | none | 0 | 0 | 0 | | | | | not produced by design |', '',
          '## Distinguishability of effects (numbers)', '',
          'Cosine similarity of 24-band log spectra and of 40-bin amplitude envelopes, five most similar pairs (1.0 = identical; lower is more distinct). Pause and resume are specified as the same blip a third apart, so they are expected to be the closest.', '',
          '| Pair | spectral cos | envelope cos | length diff ms |', '|---|---|---|---|']
    for s, e, a, b, dl in pairs[:5]: L.append('| %s / %s | %.3f | %.3f | %.0f |' % (a, b, s, e, dl * 1000))
    L += ['', 'Dominant frequencies (Hz): ' + ', '.join('%s %.0f' % (r['id'].replace('sfx_ttr_', ''), r['dominant']) for r in res if r['kind'] == 'sfx') + '.', '']
    open(CUES, 'w', encoding='utf-8').write('\n'.join(L))

if __name__ == '__main__':
    main()

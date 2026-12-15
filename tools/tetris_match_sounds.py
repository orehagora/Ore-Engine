#!/usr/bin/env python3
"""Tetris match run 71207, job S1: the 26 approved 8-bit cues. numpy only, fixed seed, no playback.

    python tools/tetris_match_sounds.py          render assets/sounds/tetris/tetris_<id>.wav + register in sounds.json
    python tools/tetris_match_sounds.py --check  measure files only

Channels: pulse (duty 12.5/25/50%), triangle (quantised to 32 levels), noise (held random). Melodies are original.
"""
import json, os, sys, wave
import numpy as np

SR = 44100
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'tetris')
REG = os.path.join(ROOT, 'assets', 'sounds', 'sounds.json')
N = lambda s: int(round(s * SR))
mtof = lambda m: 440.0 * 2 ** ((np.asarray(m, dtype=float) - 69) / 12)
rng = np.random.RandomState(71207)

def wave_(f, n, w='p', duty=0.5):
    f = np.full(n, float(f)) if np.isscalar(f) else f
    fr = (np.cumsum(f) / SR) % 1.0
    if w == 'p': return np.where(fr < duty, 1.0, -1.0)
    return np.round((4 * np.abs(fr - 0.5) - 1) * 15.5) / 15.5          # triangle

def noise(n, rate=8000):
    k = int(n * rate / SR) + 2
    return np.repeat(rng.choice([-1.0, 1.0], k), int(np.ceil(SR / rate)))[:n]

def shape(n, vol, decay=None, a=0.002, r=0.006):
    t = np.arange(n) / SR
    e = np.minimum(t / a, 1.0) * (np.exp(-t / decay) if decay else 1.0)
    rr = min(N(r), n); e[-rr:] *= np.linspace(1, 0, rr)
    return e * vol

def tone(buf, t, dur, f0, f1=None, w='p', duty=0.5, vol=0.5, decay=None, vib=0.0):
    n = N(dur)
    f = np.linspace(f0, f1 if f1 else f0, n)
    if vib: f = f * (1 + vib * np.sin(2 * np.pi * 24 * np.arange(n) / SR))
    put(buf, wave_(f, n, w, duty) * shape(n, vol, decay), t)

def hit(buf, t, dur, vol, rate=8000, decay=0.03):
    n = N(dur); put(buf, noise(n, rate) * shape(n, vol, decay, a=0.001), t)

def put(buf, x, at):
    i = N(at)
    if i < len(buf): m = min(len(x), len(buf) - i); buf[i:i + m] += x[:m]

# ---------------------------------------------------------------- music
def bars(spec):  # 'deg:eighths ...' per bar, ' = octave up; 0 = rest
    out = []
    for bar in spec:
        row = []
        for tok in bar.split():
            d, n = tok.split(':'); row.append((int(d.strip("'")) , d.count("'"), int(n)))
        assert sum(x[2] for x in row) == 8, bar
        out.append(row)
    return out

MIN = [0, 2, 3, 5, 7, 8, 10]; MAJ = [0, 2, 4, 5, 7, 9, 11]
def dm(tonic, scale, d, o): return tonic + scale[(d - 1) % 7] + 12 * o

def music(nbars, bpm, lead, chords, tonic, scale, drums, arp_kind, vols=(0.34, 0.2, 0.4)):
    """lead: list of bars; chords: (root_midi, 'm'|'M') per bar. Returns looped, seam-folded buffer."""
    beat = 60 / bpm; e = beat / 2; total = nbars * 4 * beat
    buf = np.zeros(N(total) + N(1.0))
    for b in range(nbars):
        t0 = b * 4 * beat; root, q = chords[b]; tri = [0, 3 if q == 'm' else 4, 7]
        t = t0
        for d, o, n in lead[b % len(lead)] if lead else []:
            if d:
                tone(buf, t, n * e * 0.92, mtof(dm(tonic, scale, d, o)), vol=vols[0], decay=0.5)
            t += n * e
        for s in range(16 if arp_kind == 16 else 8):                    # harmony arpeggio (pulse 25%)
            st = arp_kind == 16 and 0.25 or 0.5
            tone(buf, t0 + s * st * beat, st * beat * 0.85, mtof(root + 12 + tri[[0, 1, 2, 1][s % 4]]), duty=0.25, vol=vols[1], decay=0.25)
        for s in range(8):                                               # triangle bass
            tone(buf, t0 + s * e, e * 0.9, mtof(root - 12 + (12 if s % 2 and drums else 0)), w='t', vol=vols[2])
        if drums:
            for s in range(16):
                hit(buf, t0 + s * beat / 4, 0.03, 0.12 if s % 2 else 0.2, 16000, 0.008)     # hats
            for s in (1, 3): hit(buf, t0 + s * beat, 0.12, 0.35, 5000, 0.035)               # snare
            for s in (0, 2): hit(buf, t0 + s * beat, 0.09, 0.4, 1500, 0.03)                 # kick
    return fold(buf, N(total))

def fold(buf, n):
    out = buf[:n].copy(); tail = buf[n:]; out[:len(tail[:n])] += tail[:n]
    return out

# ---------------------------------------------------------------- the music cues
def bgm_main():
    A = bars(["5:2 3:1 1:1 3:2 5:2", "6:2 5:1 3:1 2:4", "6:2 1':1 6:1 4:2 6:2", "5:1 6:1 5:2 4:2 3:2",
              "3':2 5':1 3':1 1':2 7:2", "7:2 2':1 7:1 5:2 7:2", "4:2 6:1 1':1 6:2 4:2", "3:1 5:1 7:1 3':1 2':2 5:2"])
    B = bars(["1':2 6:2 1':2 3':2", "5':3 3':1 5':2 3':2", "2':2 7:2 2':2 4':2", "3':4 1':2 7:2",
              "6:1 1':1 3':2 6':2 3':2", "5':2 3':2 1':2 5:2", "4':2 2':2 6:2 4:2", "5:2 7:2 2':2 5:2"])
    # A B A B A over Am F C G Am F Dm Em / F C G Am F C Dm Em ; chord roots as midi (A2=45)
    ca = [(45, 'm'), (45, 'm'), (41, 'M'), (41, 'M'), (48, 'M'), (43, 'M'), (50, 'm'), (52, 'm')]
    cb = [(41, 'M'), (48, 'M'), (43, 'M'), (45, 'm'), (41, 'M'), (48, 'M'), (50, 'm'), (52, 'm')]
    lead = A + B + A + B + A
    return music(40, 150, lead, ca + cb + ca + cb + ca, 69, MIN, True, 16)

def bgm_danger():
    n = 24; beat = 60 / 180; total = n * 4 * beat
    buf = np.zeros(N(total) + N(1.0))
    for b in range(n):
        r = 57 + b % 8; t0 = b * 4 * beat
        for s in range(16):                                              # climbing minor arpeggio
            tone(buf, t0 + s * beat / 4, beat / 4 * 0.8, mtof(r + [0, 3, 7, 12][s % 4]), duty=0.25 if s % 8 < 4 else 0.5, vol=0.3, decay=0.2)
            hit(buf, t0 + s * beat / 4, 0.025, 0.12, 16000, 0.006)
        for s in range(8): tone(buf, t0 + s * beat / 2, beat / 2 * 0.85, mtof(r - 24 + (12 if s % 2 else 0)), w='t', vol=0.4)
        for s in range(4): hit(buf, t0 + s * beat, 0.11, 0.45 if s % 2 else 0.35, 6000 if s % 2 else 1500, 0.03)   # snare on 2,4 / kick on 1,3
    return fold(buf, N(total))

def bgm_menu():
    P1 = bars(["1:2 3:2 5:2 3:2", "6:2 5:2 3:4", "4:2 6:2 1':2 6:2", "5:4 2:2 4:2"])
    P2 = bars(["3:2 5:2 1':2 5:2", "6:2 1':2 3':4", "1':2 6:2 4:2 6:2", "5:2 7:2 2':4"])
    P3 = bars(["3:2 5:2 1':2 5:2", "6:2 1':2 3':4", "1':2 6:2 4:2 6:2", "5:2 7:2 2':2 7:2"])
    cp = [(48, 'M'), (45, 'm'), (41, 'M'), (43, 'M')]
    return music(16, 110, P1 + P2 + P1 + P3, cp * 4, 72, MAJ, False, 8, vols=(0.3, 0.14, 0.35))

# ---------------------------------------------------------------- jingles and effects
def S(sec): return np.zeros(N(sec))

def jingle_game_over():
    b = S(3.0)
    for i, (f, d) in enumerate([(659, .5), (523, .5), (494, .5), (392, .5), (330, 1.0)]):
        tone(b, i * .5, d * .94, f, vol=.4, decay=.9 if i == 4 else 0.5)
        tone(b, i * .5, d * .94, f * 0.5, duty=0.25, vol=.15, decay=.6)
    tone(b, 0, 3.0, 165, 82, w='t', vol=.5)
    return b

def new_high_score():
    b = S(1.5); notes = [523, 659, 784, 1047, 1319, 1568]
    for i, f in enumerate(notes): tone(b, i * .07, .09, f, vol=.35, duty=.25)
    tone(b, .42, 1.08, 2093, vol=.35, vib=0.006, decay=1.2); tone(b, .42, 1.08, 1047, duty=.25, vol=.18, decay=1.2)
    tone(b, 0, 1.5, 262, w='t', vol=.4, decay=1.5)
    return b

def menu_move(): b = S(.06); tone(b, 0, .06, 660, vol=.4, decay=.05); return b
def menu_select():
    b = S(.25); tone(b, 0, .11, 523, vol=.4); tone(b, .11, .14, 784, vol=.4, decay=.1)
    tone(b, 0, .11, 1047, duty=.25, vol=.15); tone(b, .11, .14, 1568, duty=.25, vol=.15, decay=.1); return b
def ready_go():
    b = S(1.2); tone(b, 0, .22, 440, vol=.4); tone(b, .45, .22, 440, vol=.4)
    tone(b, .9, .3, 880, vol=.4, decay=.4); tone(b, .9, .3, 440, w='t', vol=.3); return b
def pause(): b = S(.3); tone(b, 0, .14, 660, vol=.4); tone(b, .15, .15, 440, vol=.4, decay=.12); return b
def resume(): b = S(.3); tone(b, 0, .14, 440, vol=.4); tone(b, .15, .15, 660, vol=.4, decay=.12); return b
def piece_move(): b = S(.04); tone(b, 0, .04, 220, vol=.18, decay=.015); return b
def piece_rotate(): b = S(.08); tone(b, 0, .08, 520, 880, duty=.25, vol=.38); return b
def rotate_blocked():
    b = S(.06); tone(b, 0, .06, 110, vol=.4); tone(b, 0, .06, 110.7, duty=.25, vol=.2); return b
def soft_drop(): b = S(.05); hit(b, 0, .05, .3, 1800, .02); return b
def hard_drop():
    b = S(.2); tone(b, 0, .1, 1000, 110, vol=.45, duty=.25)
    hit(b, .07, .13, .75, 2500, .04); tone(b, .07, .13, 70, 40, w='t', vol=.7, decay=.06); return b
def piece_lock():
    b = S(.08); hit(b, 0, .03, .5, 12000, .006); tone(b, 0, .08, 100, 80, w='t', vol=.55, decay=.03); return b
def hold_swap(): b = S(.15); tone(b, 0, .075, 440, 700, vol=.38); tone(b, .075, .075, 700, 440, vol=.38, decay=.07); return b
def line_clear():
    b = S(.4)
    for i, f in enumerate([523, 659, 784, 1047]): tone(b, i * .07, .09, f, vol=.4, duty=.25)
    tone(b, .28, .12, 1047, vol=.3, decay=.1); hit(b, 0, .4, .22, 12000, .12); return b
def line_clear_4():
    b = S(.9); ns = [523, 659, 784, 1047, 1319, 1568, 2093]
    for i, f in enumerate(ns):
        tone(b, i * .07, .1, f, vol=.35, duty=.5); tone(b, i * .07, .1, f * 0.8, vol=.2, duty=.25)
    tone(b, .5, .4, 2093, vol=.35, decay=.4, vib=.004); tone(b, .5, .4, 1568, vol=.2, duty=.25, decay=.4)
    tone(b, 0, .25, 65, w='t', vol=.5); tone(b, .25, .65, 131, w='t', vol=.5, decay=.5)
    hit(b, .05, .85, .3, 14000, .35); return b
def tspin_clear():
    b = S(.6); n = N(.4); t = np.arange(n) / SR
    f = np.linspace(400, 900, n) * (1 + .05 * np.sin(2 * np.pi * (14 + 40 * t) * t))
    put(b, wave_(f, n, 'p', .25) * shape(n, .4), 0)
    tone(b, .4, .2, 1568, vol=.4, decay=.1); tone(b, .4, .2, 2093, duty=.25, vol=.2, decay=.1); return b
def back_to_back():
    b = S(.5)
    for t0, f in ((0, 1319), (.14, 1760)):
        for k, g in enumerate((1.0, .45, .2)): tone(b, t0 + k * .1, .08, f, vol=.4 * g, duty=.125, decay=.06)
    return b
def combo_tick(): b = S(.15); tone(b, 0, .15, 880, vol=.4, duty=.25, decay=.08); return b
def perfect_clear():
    b = S(1.5); steps = 24
    for i in range(steps): tone(b, i * .04, .04, mtof(72 + i * 1.0), vol=.35, duty=.25 if i % 2 else .5)
    tone(b, .96, .54, 2093, vol=.35, vib=.006, decay=.8); tone(b, .96, .54, 1047, vol=.18, duty=.25, decay=.8)
    tone(b, 0, 1.0, 131, 262, w='t', vol=.45); tone(b, 1.0, .5, 262, w='t', vol=.4, decay=.4)
    for k in range(6): hit(b, .9 + k * .08, .06, .22 - .03 * k, 15000, .02)
    return b
def level_up():
    b = S(.8)
    for i, f in enumerate([392, 494, 587, 784]): tone(b, i * .11, .1, f, vol=.4, duty=.25)
    tone(b, .44, .36, 1175, vol=.4, decay=.4, vib=.004); tone(b, .44, .36, 784, vol=.2, duty=.25, decay=.4)
    tone(b, 0, .8, 98, w='t', vol=.4, decay=.8); return b
def danger_warning():
    b = S(.5)
    for i in range(4): tone(b, i * .125, .115, 880 if i % 2 == 0 else 622, vol=.4)
    return b
def top_out():
    b = S(1.0); tone(b, 0, .75, 800, 60, vol=.45, duty=.25)
    n = N(.5); x = noise(n, 3000) * shape(n, .6, .2, a=.001); x = np.round(x * 4) / 4; put(b, x, .5)
    tone(b, .5, .5, 55, 35, w='t', vol=.5, decay=.3); return b

CUES = [  # id, fn, loop, kind, use
    ('bgm_main', bgm_main, True, 'music', 'during play'), ('bgm_danger', bgm_danger, True, 'music', 'while the stack is near the top'),
    ('bgm_menu', bgm_menu, True, 'music', 'on the title menu'), ('jingle_game_over', jingle_game_over, False, 'jingle', 'after top out on the results screen'),
    ('new_high_score', new_high_score, False, 'sfx', 'results screen when the best score is beaten'), ('menu_move', menu_move, False, 'sfx', 'cursor moves in a menu'),
    ('menu_select', menu_select, False, 'sfx', 'PLAY or PLAY AGAIN pressed'), ('ready_go', ready_go, False, 'sfx', 'run start before the first piece'),
    ('pause', pause, False, 'sfx', 'pause pressed'), ('resume', resume, False, 'sfx', 'unpause'),
    ('piece_move', piece_move, False, 'sfx', 'piece slides one column'), ('piece_rotate', piece_rotate, False, 'sfx', 'piece turns'),
    ('rotate_blocked', rotate_blocked, False, 'sfx', 'a turn is refused'), ('soft_drop', soft_drop, False, 'sfx', 'each row of soft drop'),
    ('hard_drop', hard_drop, False, 'sfx', 'hard drop slams the piece'), ('piece_lock', piece_lock, False, 'sfx', 'piece locks in place'),
    ('hold_swap', hold_swap, False, 'sfx', 'hold used'), ('line_clear', line_clear, False, 'sfx', '1 to 3 rows clear'),
    ('line_clear_4', line_clear_4, False, 'sfx', 'four rows clear at once'), ('tspin_clear', tspin_clear, False, 'sfx', 'T-spin scored'),
    ('back_to_back', back_to_back, False, 'sfx', 'back-to-back bonus applies'), ('combo_tick', combo_tick, False, 'sfx', 'each combo step'),
    ('perfect_clear', perfect_clear, False, 'sfx', 'whole well emptied'), ('level_up', level_up, False, 'sfx', 'level rises'),
    ('danger_warning', danger_warning, False, 'sfx', 'stack enters the top rows'), ('top_out', top_out, False, 'sfx', 'stack tops out'),
]

def write(path, x, peak):
    x = x - 0.0
    x = x / max(abs(x).max(), 1e-9) * peak
    pcm = np.round(x * 32767).astype('<i2')
    with wave.open(path, 'wb') as w: w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes(pcm.tobytes())
    return pcm

def register(rows):
    txt = open(REG, 'rb').read().decode('utf-8'); d = json.loads(txt)
    new = {k: v for k, v in rows.items() if k not in d}
    if not new: return
    add = ''.join(',\r\n  %s: %s' % (json.dumps(k), json.dumps(v, indent=2).replace('\n', '\r\n  ')) for k, v in new.items())
    body = txt.rstrip()[:-1].rstrip()
    open(REG, 'wb').write((body + add + '\r\n}').encode('utf-8')); json.loads(open(REG, 'rb').read().decode('utf-8'))

def main():
    plan = {c['id']: c for c in json.load(open(os.path.join(ROOT, 'library/matching/out/tetris.json')))['sound']['cues']}
    rows = {}
    for cid, fn, loop, kind, use in CUES:
        p = os.path.join(OUT, 'tetris_%s.wav' % cid)
        if '--check' not in sys.argv:
            pcm = write(p, fn(), 0.7 if kind == 'music' else {'piece_move': .3, 'menu_move': .4, 'soft_drop': .3, 'line_clear': .5, 'piece_rotate': .45, 'menu_select': .6, 'piece_lock': .5, 'rotate_blocked': .4, 'line_clear_4': .9, 'hard_drop': .9, 'hold_swap': .55, 'combo_tick': .5}.get(cid, .8))
        w = wave.open(p); n = w.getnframes(); pcm = np.frombuffer(w.readframes(n), '<i2'); sec = n / SR
        want = plan[cid]['seconds']; ok = abs(sec - want) <= .15 * want
        seam = abs(int(pcm[0])) + abs(int(pcm[-1])) if loop else 0
        print('%-18s %7.3fs want %-5s %s peak %5d clip %d seam %d' % (cid, sec, want, 'ok ' if ok else 'OFF', abs(pcm).max(), int((abs(pcm) >= 32767).sum()), seam))
        rows['tetris_' + cid] = {'files': ['res://assets/sounds/tetris/tetris_%s.wav' % cid], 'seconds': [round(sec, 3)], 'loop': loop,
                                 'use': 'Tetris: %s (%s)' % (use, kind)}
    if '--check' not in sys.argv: register(rows)

if __name__ == '__main__': main()

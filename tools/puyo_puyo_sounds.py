import json, os, sys, wave
import numpy as np

SR = 44100
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'puyo_puyo')
REG = os.path.join(ROOT, 'assets', 'sounds', 'sounds.json')
N = lambda s: int(round(s * SR))
mtof = lambda m: 440.0 * 2 ** ((m - 69) / 12)
rng = np.random.RandomState(91209)

def phase(f, n):
    f = np.full(n, float(f)) if np.isscalar(f) else f
    return np.cumsum(f) / SR

def pulse(f, n, duty=0.5):
    return np.where(phase(f, n) % 1.0 < duty, 1.0, -1.0) - (2 * duty - 1)

def tri(f, n):
    return np.round((4 * np.abs(phase(f, n) % 1.0 - 0.5) - 1) * 15.5) / 15.5

def sine(f, n):
    return np.sin(2 * np.pi * phase(f, n))

def fm(f, n, idx=2.0, ratio=1.0, decay=0.25):
    t = np.arange(n) / SR
    p = phase(f, n)
    return np.sin(2 * np.pi * p + idx * np.exp(-t / decay) * np.sin(2 * np.pi * p * ratio))

def noise(n, rate=8000):
    k = int(n * rate / SR) + 2
    return np.repeat(rng.choice([-1.0, 1.0], k), int(np.ceil(SR / rate)))[:n]

def env(n, vol, decay=None, a=0.002, r=0.006):
    t = np.arange(n) / SR
    e = np.minimum(t / a, 1.0) * (np.exp(-t / decay) if decay else 1.0)
    rr = min(N(r), n)
    e[-rr:] *= np.linspace(1, 0, rr)
    return e * vol

def put(buf, x, at, wrap=False):
    i = N(at)
    m = min(len(x), len(buf) - i)
    if m > 0:
        buf[i:i + m] += x[:m]
    if wrap and m < len(x):
        buf[:len(x) - m] += x[m:]

def note(buf, t, dur, f0, f1=None, kind='p', duty=0.5, vol=0.5, decay=None, vib=0.0, wrap=False, r=0.006):
    n = N(dur)
    f = np.linspace(f0, f1 if f1 else f0, n)
    if vib:
        f = f * (1 + vib * np.sin(2 * np.pi * 6 * np.arange(n) / SR))
    w = {'p': lambda: pulse(f, n, duty), 't': lambda: tri(f, n), 's': lambda: sine(f, n), 'f': lambda: fm(f, n, 2.2, 1.0, 0.3)}[kind]()
    put(buf, w * env(n, vol, decay, r=r), t, wrap)

def hit(buf, t, dur, vol, rate=8000, decay=0.03, wrap=False):
    n = N(dur)
    put(buf, noise(n, rate) * env(n, vol, decay, a=0.001), t, wrap)

def kick(buf, t, vol, wrap):
    n = N(0.14)
    put(buf, sine(np.linspace(170, 45, n), n) * env(n, vol, 0.05), t, wrap)

def snare(buf, t, vol, wrap):
    hit(buf, t, 0.12, vol, 11000, 0.035, wrap)
    n = N(0.08)
    put(buf, sine(np.linspace(260, 160, n), n) * env(n, vol * 0.5, 0.03), t, wrap)

def mix(path_id, buf, peak, loop=False):
    buf = buf.copy()
    m = np.abs(buf).max()
    buf = buf / m * peak if m > 0 else buf
    data = np.round(np.clip(buf, -1, 1) * 32767).astype('<i2')
    with wave.open(os.path.join(OUT, 'puyo_puyo_%s.wav' % path_id), 'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes(data.tobytes())

MAJ = [0, 2, 4, 5, 7, 9, 11]
MIN = [0, 2, 3, 5, 7, 8, 10]

def music(seconds, bpm, roots, scale, seed, area):
    r = np.random.RandomState(seed)
    beat = 60.0 / bpm
    nb = len(roots)
    buf = np.zeros(N(seconds) + N(2.0))
    sc = [x + 12 * o for o in range(3) for x in scale]
    held = len(sc) // 2
    motif = {}
    for b in range(nb):
        root, minor = roots[b]
        tones = [root + x for x in ((0, 3, 7) if minor else (0, 4, 7))]
        t0 = b * 4 * beat
        key = (b % 8, (b // 8) % 2)
        if key not in motif:
            rhy = [r.choice([0, 1, 2], p=[0.25, 0.5, 0.25]) for _ in range(8)]
            motif[key] = ([int(r.choice([-2, -1, -1, 0, 1, 1, 2])) for _ in range(8)], rhy)
        steps, rhy = motif[key]
        for k in range(8):
            if rhy[k] == 0 and k % 2:
                continue
            held = int(np.clip(held + steps[k], 8, 17))
            if k % 4 == 0:
                tgt = min(range(8, 18), key=lambda i: min(abs(sc[i] + root - tt - 12 * d) for tt in tones for d in (-1, 0, 1, 2)) * 10 + abs(i - held))
                held = tgt
            m = 48 + root + sc[held] - (12 if area else 0)
            nl = beat * 0.5 * (0.9 if rhy[k] != 2 else 1.7)
            note(buf, t0 + k * beat * 0.5, nl, mtof(m), kind='f', vol=0.5, decay=0.2 if area else 0.4, vib=0.004 if not area else 0, wrap=True)
            note(buf, t0 + k * beat * 0.5, nl, mtof(m + 12), kind='p', duty=0.125, vol=0.07, decay=0.15, wrap=True)
        bass = 36 + root
        for k in range(8):
            if area:
                fb = bass + (12 if k % 2 else 0) + (7 if k == 7 else 0)
                note(buf, t0 + k * beat * 0.5, beat * 0.4, mtof(fb), kind='p', duty=0.25, vol=0.4, decay=0.12, wrap=True)
            elif k % 2 == 0:
                note(buf, t0 + k * beat * 0.5, beat * 0.9, mtof(bass + (7 if k == 4 else 0)), kind='p', duty=0.5, vol=0.4, decay=0.35, wrap=True)
        for q in range(4):
            if area:
                if q in (0, 2):
                    kick(buf, t0 + q * beat, 0.5, True)
                else:
                    snare(buf, t0 + q * beat, 0.3, True)
                hit(buf, t0 + q * beat, 0.03, 0.08, 14000, 0.01, True)
                hit(buf, t0 + (q + 0.5) * beat, 0.03, 0.06, 14000, 0.01, True)
            else:
                if q in (0, 2):
                    kick(buf, t0 + q * beat, 0.35, True)
                hit(buf, t0 + (q + 0.5) * beat, 0.025, 0.07, 14000, 0.01, True)
                if q in (1, 3):
                    snare(buf, t0 + q * beat, 0.16, True)
    n = N(seconds)
    out = buf[:n].copy()
    out[:len(buf) - n] += buf[n:]
    return out

def progression(table, pattern):
    return [(table[c][0], table[c][1]) for c in pattern]

def build_music():
    C = {'C': (0, 0), 'Am': (9, 1), 'F': (5, 0), 'G': (7, 0), 'Em': (4, 1), 'Dm': (2, 1)}
    p = ['C', 'Am', 'F', 'G', 'C', 'Em', 'F', 'G', 'F', 'G', 'Em', 'Am', 'Dm', 'G', 'C', 'C']
    mix('bgm_menu', music(32, 120, progression(C, p), MAJ, 1, False), 0.355, True)
    A = {'Am': (9, 1), 'F': (5, 0), 'C': (0, 0), 'G': (7, 0), 'Dm': (2, 1), 'E': (4, 0)}
    q = ['Am', 'F', 'C', 'G', 'Am', 'F', 'Dm', 'E']
    mix('bgm_area', music(60, 160, progression(A, q * 5), MIN, 2, True), 0.355, True)

def blip(f0, f1=None, d=0.1, kind='p', duty=0.25, decay=0.05, vol=0.6):
    b = np.zeros(N(d)); note(b, 0, d, f0, f1, kind, duty, vol, decay); return b

def sfx():
    S = {}
    def new(id, sec):
        S[id] = np.zeros(N(sec)); return S[id]
    b = new('menu_move', 0.1); note(b, 0, 0.1, 880, 1100, 'p', 0.25, 0.6, 0.05)
    b = new('menu_select', 0.3)
    note(b, 0, 0.09, 784, kind='p', duty=0.25, vol=0.6, decay=0.08)
    note(b, 0.09, 0.21, 1175, kind='p', duty=0.25, vol=0.6, decay=0.1)
    for i, m in enumerate((2349, 3136, 3951)):
        note(b, 0.12 + i * 0.05, 0.08, m, kind='p', duty=0.125, vol=0.15, decay=0.04)
    b = new('pause', 0.3)
    note(b, 0, 0.1, 988, kind='p', duty=0.5, vol=0.5, decay=0.08)
    note(b, 0.1, 0.2, 659, kind='p', duty=0.5, vol=0.5, decay=0.09)
    b = new('ready_go', 1.2)
    note(b, 0, 0.2, 523, kind='p', duty=0.25, vol=0.5, decay=0.1)
    note(b, 0.6, 0.6, 1047, kind='p', duty=0.25, vol=0.6, decay=0.25)
    for i, m in enumerate((2093, 2637, 3136)):
        note(b, 0.65 + i * 0.06, 0.15, m, kind='p', duty=0.125, vol=0.15, decay=0.07)
    b = new('piece_move', 0.06)
    hit(b, 0, 0.03, 0.5, 12000, 0.012); note(b, 0, 0.06, 420, kind='p', duty=0.5, vol=0.25, decay=0.02)
    b = new('piece_rotate', 0.12); note(b, 0, 0.12, 440, 660, 'p', 0.25, 0.6, 0.08)
    b = new('soft_drop', 0.05)
    hit(b, 0, 0.04, 0.5, 9000, 0.012); note(b, 0, 0.05, 1300, kind='p', duty=0.5, vol=0.2, decay=0.015)
    b = new('piece_lock', 0.15)
    note(b, 0, 0.15, 520, 220, 's', vol=0.7, decay=0.06)
    note(b, 0, 0.08, 760, 420, 'p', 0.5, 0.4, 0.03)
    hit(b, 0, 0.04, 0.4, 10000, 0.012)
    b = new('line_clear', 0.4)
    hit(b, 0, 0.07, 0.6, 9000, 0.02)
    note(b, 0, 0.3, 600, 2000, 'p', 0.25, 0.5, 0.2)
    note(b, 0.09, 0.3, 700, 2400, 'p', 0.125, 0.25, 0.15)
    b = new('combo_tick', 0.35)
    hit(b, 0, 0.03, 0.5, 11000, 0.01)
    note(b, 0, 0.35, 1047, kind='f', vol=0.6, decay=0.14)
    note(b, 0.07, 0.28, 1319, kind='p', duty=0.25, vol=0.3, decay=0.1)
    note(b, 0, 0.3, 2094, kind='t', vol=0.2, decay=0.1)
    b = new('perfect_clear', 1.2)
    note(b, 0, 1.0, 440, 3520, 'p', 0.25, 0.4, 0.8, vib=0.01)
    for i, m in enumerate((784, 988, 1175, 1568, 1976, 2349, 3136, 3951)):
        note(b, 0.08 + i * 0.1, 0.35, m, kind='p', duty=0.125, vol=0.25, decay=0.15)
    hit(b, 0.5, 0.7, 0.3, 16000, 0.3)
    b = new('garbage_land', 0.5)
    for i in range(3):
        t = i * 0.15
        note(b, t, 0.2, 480 * 2 ** (-i / 12), 200 * 2 ** (-i / 12), 's', vol=0.6, decay=0.07)
        note(b, t, 0.1, 700 * 2 ** (-i / 12), 350, 'p', 0.5, 0.45, 0.04)
        hit(b, t, 0.08, 0.4, 7000, 0.03)
    b = new('garbage_send', 0.4)
    for i in range(8):
        hit(b, i * 0.035, 0.04, 0.45 * (0.5 + i / 8), 3000 + i * 1800, 0.05)
    note(b, 0.28, 0.12, 1568, kind='p', duty=0.25, vol=0.6, decay=0.05)
    b = new('garbage_offset', 0.3)
    note(b, 0, 0.1, 1319, 1250, 'p', 0.25, 0.6, 0.06)
    note(b, 0.1, 0.2, 1760, 1300, 'p', 0.25, 0.6, 0.1)
    b = new('danger_warning', 0.8)
    for i in range(8):
        note(b, i * 0.1, 0.09, 880 if i % 2 == 0 else 660, kind='p', duty=0.5, vol=0.5, decay=0.2)
    b = new('top_out', 1.0)
    hit(b, 0, 0.45, 0.5, 6000, 0.12)
    note(b, 0, 0.9, 700, 110, 'p', 0.5, 0.6, 0.6)
    b = new('jingle_victory', 3.0)
    for i, m in enumerate((67, 72, 76, 79, 81, 79, 76)):
        note(b, i * 0.14, 0.2, mtof(m), kind='p', duty=0.25, vol=0.5, decay=0.2)
    for m in (72, 76, 79, 84):
        note(b, 1.0, 2.0, mtof(m), kind='p', duty=0.25, vol=0.25, decay=1.2, vib=0.004)
    note(b, 1.0, 2.0, mtof(48), kind='t', vol=0.4)
    b = new('jingle_game_over', 3.0)
    for i, m in enumerate((76, 74, 72, 71, 69, 67)):
        note(b, i * 0.38, 0.5, mtof(m), kind='t', vol=0.6, decay=0.5)
    note(b, 2.5, 0.45, 150, 55, 's', vol=0.8, decay=0.12)
    note(b, 2.5, 0.08, 520, 300, 'p', 0.5, 0.2, 0.03)
    hit(b, 2.5, 0.1, 0.3, 7000, 0.04)
    b = new('new_high_score', 2.0)
    for i in range(12):
        note(b, i * 0.09, 0.14, mtof(72 + (0, 4, 7)[i % 3] + 12 * (i // 3)), kind='p', duty=0.25 if i % 2 else 0.125, vol=0.45, decay=0.1)
    note(b, 1.1, 0.9, mtof(96), kind='p', duty=0.125, vol=0.3, decay=0.35)
    note(b, 1.1, 0.9, mtof(88), kind='p', duty=0.25, vol=0.25, decay=0.35)
    return S

PEAK = {'line_clear': 0.72, 'combo_tick': 0.72, 'perfect_clear': 0.68, 'garbage_land': 0.6, 'garbage_send': 0.58, 'garbage_offset': 0.6,
        'piece_lock': 0.5, 'piece_rotate': 0.46, 'piece_move': 0.4, 'soft_drop': 0.4, 'top_out': 0.62, 'danger_warning': 0.5,
        'menu_move': 0.5, 'menu_select': 0.62, 'pause': 0.5, 'ready_go': 0.62, 'jingle_victory': 0.62, 'jingle_game_over': 0.62, 'new_high_score': 0.6}

def render():
    os.makedirs(OUT, exist_ok=True)
    for k, v in sfx().items():
        mix(k, v, PEAK[k])
    build_music()

def read(p):
    with wave.open(p, 'rb') as w:
        return np.frombuffer(w.readframes(w.getnframes()), '<i2') / 32768.0

def measure(cue):
    x = read(os.path.join(OUT, 'puyo_puyo_%s.wav' % cue))
    spec = np.abs(np.fft.rfft(x)) ** 2
    fr = np.fft.rfftfreq(len(x), 1 / SR)
    hi = spec[fr > 300].sum() / spec.sum()
    rms = lambda s: 20 * np.log10(np.sqrt(np.mean(s ** 2)) + 1e-9)
    w = N(0.02)
    return dict(cue=cue, sec=round(len(x) / SR, 3), peak=round(float(20 * np.log10(np.abs(x).max())), 1), above300=round(float(hi), 3),
                seam_step=round(float(abs(x[-1] - x[0])), 4), seam_db=round(float(rms(x[-w:]) - rms(x[:w])), 1), rms=round(float(rms(x)), 1))

NEW = {'menu_move': 0.1, 'menu_select': 0.3, 'pause': 0.3, 'ready_go': 1.2, 'piece_move': 0.06, 'piece_rotate': 0.12, 'soft_drop': 0.05,
       'piece_lock': 0.15, 'line_clear': 0.4, 'combo_tick': 0.35, 'perfect_clear': 1.2, 'garbage_land': 0.5, 'garbage_send': 0.4,
       'garbage_offset': 0.3, 'danger_warning': 0.8, 'top_out': 1.0, 'jingle_victory': 3.0, 'jingle_game_over': 3.0,
       'new_high_score': 2.0, 'bgm_menu': 32.0, 'bgm_area': 60.0}
MUSIC = ('bgm_menu', 'bgm_area')

def register():
    txt = open(REG, 'rb').read().decode('utf-8')
    d = json.loads(txt)
    new = {}
    for c in list(NEW) + ['voice_line']:
        key = 'puyo_puyo_' + c
        if c == 'voice_line':
            files = ['res://assets/sounds/puyo_puyo/puyo_puyo_voice_%d.wav' % i for i in range(2, 8)]
        else:
            files = ['res://assets/sounds/puyo_puyo/puyo_puyo_%s.wav' % c]
        secs = [round(len(read(os.path.join(ROOT, f[6:]))) / SR, 3) for f in files]
        new[key] = {'files': files, 'seconds': secs, 'loop': c in MUSIC, 'use': 'puyo puyo: ' + c}
    new = {k: v for k, v in new.items() if k not in d}
    if not new:
        return
    body = txt.rstrip()
    assert body.endswith('}')
    body = body[:-1].rstrip()
    add = ''.join(',\r\n  %s: %s' % (json.dumps(k), json.dumps(v, indent=2).replace('\n', '\r\n  ')) for k, v in new.items())
    open(REG, 'wb').write((body + add + '\r\n}').encode('utf-8'))
    json.loads(open(REG, 'rb').read().decode('utf-8'))

def speaker_rms(cue):
    x = read(os.path.join(OUT, 'puyo_puyo_%s.wav' % cue))
    X = np.fft.rfft(x)
    fr = np.fft.rfftfreq(len(x), 1 / SR)
    X[(fr < 300) | (fr > 4000)] = 0
    y = np.fft.irfft(X, len(x))
    y = np.interp(np.arange(0, len(x) / SR, 1 / 8000.0), np.arange(len(x)) / SR, y)
    return float(20 * np.log10(np.sqrt(np.mean(y ** 2)) + 1e-9))

def speaker_check():
    r = {c: speaker_rms(c) for c in ('line_clear', 'combo_tick', 'garbage_send', 'garbage_land', 'piece_move', 'soft_drop') + MUSIC}
    quiet, music = max(r['piece_move'], r['soft_drop']), max(r[m] for m in MUSIC)
    ok = True
    for c in ('line_clear', 'combo_tick', 'garbage_send', 'garbage_land'):
        good = r[c] > quiet and r[c] - music >= 3
        ok &= good
        print('speaker %-13s rms %6.1f dB  vs move/soft %6.1f (%+.1f)  vs music %6.1f (%+.1f)  %s' % (c, r[c], quiet, r[c] - quiet, music, r[c] - music, 'PASS' if good else 'FAIL'))
    for c in ('piece_move', 'soft_drop') + MUSIC:
        print('speaker %-13s rms %6.1f dB' % (c, r[c]))
    print('speaker check (mono 8 kHz, 300 Hz high-pass): %s' % ('PASS' if ok else 'FAIL'))
    return ok

if __name__ == '__main__':
    if '--only' in sys.argv:
        c = sys.argv[sys.argv.index('--only') + 1]
        mix(c, sfx()[c], PEAK[c])
    elif '--check' not in sys.argv:
        render()
    for c in NEW:
        print(measure(c))
    if '--check' in sys.argv:
        speaker_check()
    if '--register' in sys.argv:
        register()

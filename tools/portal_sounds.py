import json, os, sys, wave
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from puyo_puyo_sounds import SR, N, mtof, phase, pulse, tri, sine, fm, env, put, note, hit, kick, snare

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'portal')
REG = os.path.join(ROOT, 'assets', 'sounds', 'sounds.json')
rng = np.random.RandomState(91210)

CUES = {'bgm_teal': 60, 'bgm_brick': 60, 'bgm_menu': 45, 'bgm_boss': 60, 'jingle_victory': 25,
        'menu_move': 0.2, 'menu_select': 0.4, 'menu_back': 0.3, 'pause': 0.4, 'resume': 0.4, 'footstep': 0.3, 'jump': 0.35,
        'land': 0.4, 'hurt': 0.4, 'death': 1.5, 'heal': 1.0, 'pickup': 0.5, 'cube_drop': 0.5, 'portal_shot_blue': 0.5,
        'portal_shot_orange': 0.5, 'portal_open': 0.6, 'portal_fizzle': 0.4, 'portal_close': 0.4, 'portal_enter': 0.4,
        'door_open': 0.8, 'switch_press': 0.3, 'button_release': 0.3, 'gunshot': 0.5, 'bullet_impact': 0.2, 'turrat_spot': 0.8,
        'turrat_down': 1.0, 'explosion': 1.0, 'rocket_launch': 0.8, 'energy_ball_hum': 1.5, 'energy_catch': 0.8,
        'emancipation_zap': 0.8, 'acid_splash': 0.8, 'elevator_ding': 1.0, 'checkpoint': 0.5, 'incinerator_roar': 2.0,
        'gas_hiss': 2.0, 'ambience_area': 30, 'ambience_brick': 30, 'camera_swivel': 0.5, 'cube_buzz': 0.3}
LOOPS = {'bgm_teal', 'bgm_brick', 'bgm_menu', 'bgm_boss', 'energy_ball_hum', 'gas_hiss', 'ambience_area', 'ambience_brick', 'cube_buzz'}
PEAK = {'death': 0.89, 'explosion': 0.89, 'incinerator_roar': 0.86, 'hurt': 0.8, 'energy_ball_hum': 0.45, 'footstep': 0.4,
        'ambience_area': 0.3, 'ambience_brick': 0.3, 'gas_hiss': 0.35, 'cube_buzz': 0.3, 'menu_move': 0.45, 'menu_select': 0.55,
        'menu_back': 0.45, 'pause': 0.5, 'resume': 0.5, 'bgm_teal': 0.42, 'bgm_brick': 0.42, 'bgm_menu': 0.42, 'bgm_boss': 0.45,
        'jingle_victory': 0.55, 'camera_swivel': 0.4, 'bullet_impact': 0.5}
DEFAULT_PEAK = 0.65
PLANNED = {'announcer_call': 3.0, 'boss_taunt': 3.0}


def bandnoise(n, lo, hi, seed=None):
    r = rng if seed is None else np.random.RandomState(seed)
    X = np.fft.rfft(r.randn(n))
    f = np.fft.rfftfreq(n, 1 / SR)
    X[(f < lo) | (f > hi)] = 0
    x = np.fft.irfft(X, n)
    return x / (np.abs(x).max() + 1e-9)


def formant(x, centers, width=150):
    X = np.fft.rfft(x)
    f = np.fft.rfftfreq(len(x), 1 / SR)
    m = sum(np.exp(-0.5 * ((f - c) / width) ** 2) for c in centers)
    return np.fft.irfft(X * m, len(x))


def saw(f, n):
    return 2 * (phase(f, n) % 1.0) - 1


def ev(n, vol, a=0.002, decay=None, r=0.005):
    return env(n, vol, decay, a, r)


def swell(n, vol, a, r):
    t = np.arange(n) / SR
    return np.minimum(t / a, 1.0) * np.minimum((n / SR - t) / r, 1.0) * vol


def nz(buf, t, dur, vol, lo, hi, decay=None, a=0.001):
    n = N(dur)
    put(buf, bandnoise(n, lo, hi) * ev(n, vol, a, decay), t)


def tone(buf, t, dur, f0, f1=None, kind='s', vol=0.5, decay=None, duty=0.5, a=0.002):
    n = N(dur)
    f = np.linspace(f0, f1 if f1 is not None else f0, n)
    w = {'s': lambda: sine(f, n), 'p': lambda: pulse(f, n, duty), 't': lambda: tri(f, n), 'w': lambda: saw(f, n),
         'f': lambda: fm(f, n, 2.0, 1.4, 0.25)}[kind]()
    put(buf, w * ev(n, vol, a, decay), t)


def bell(buf, t, dur, f, vol, decay=0.5, wrap=False):
    n = N(dur)
    w = sine(f, n) + 0.4 * sine(f * 2.76, n) * np.exp(-np.arange(n) / SR / (decay * 0.5)) + 0.25 * sine(f * 5.4, n) * np.exp(-np.arange(n) / SR / (decay * 0.25))
    put(buf, w * ev(n, vol, 0.002, decay, 0.01), t, wrap)


def clicks(buf, t0, dur, count, vol, lo=2500, hi=9000, decay=0.006, taper=True):
    for _ in range(count):
        t = t0 + rng.rand() * dur
        v = vol * (1 - (t - t0) / dur if taper else 1) * (0.4 + 0.6 * rng.rand())
        nz(buf, t, 0.012, v, lo, hi, decay)


def sfx(c):
    n = N(CUES[c])
    b = np.zeros(n)
    if c == 'menu_move':
        tone(b, 0, 0.2, 900, 1100, 'p', 0.6, 0.06, 0.25)
    elif c == 'menu_select':
        tone(b, 0, 0.12, 784, kind='p', vol=0.6, decay=0.08, duty=0.25)
        tone(b, 0.1, 0.3, 1175, kind='p', vol=0.6, decay=0.12, duty=0.25)
        tone(b, 0.1, 0.3, 2350, kind='s', vol=0.15, decay=0.1)
    elif c == 'menu_back':
        tone(b, 0, 0.3, 880, 520, 'p', 0.6, 0.09, 0.25)
    elif c == 'pause':
        tone(b, 0, 0.4, 120, 48, 's', 0.9, 0.1)
        nz(b, 0, 0.4, 0.4, 40, 400, 0.08)
    elif c == 'resume':
        t = np.arange(n) / SR
        put(b, bandnoise(n, 800, 5000) * np.minimum(t / 0.35, 1) ** 2 * 0.4 * (t < 0.36), 0)
        tone(b, 0, 0.36, 300, 900, 's', 0.3, None, a=0.1)
        tone(b, 0.36, 0.04, 1800, kind='p', vol=0.8, decay=0.01, duty=0.25)
    elif c == 'footstep':
        tone(b, 0, 0.3, 140, 60, 's', 0.9, 0.04)
        nz(b, 0, 0.1, 0.4, 300, 1500, 0.02)
        nz(b, 0.004, 0.05, 0.2, 3000, 6500, 0.008)
    elif c == 'jump':
        tone(b, 0, 0.35, 180, 460, 's', 0.7, 0.14)
        tone(b, 0, 0.1, 90, 140, 's', 0.5, 0.04)
        t = np.arange(n) / SR
        put(b, bandnoise(n, 1000, 3500) * 0.3 * np.sin(np.pi * np.clip(t / 0.35, 0, 1)) * (t > 0.04), 0)
    elif c == 'land':
        tone(b, 0, 0.4, 110, 42, 's', 1.0, 0.08)
        nz(b, 0, 0.2, 0.5, 100, 900, 0.04)
        tone(b, 0.03, 0.3, 320, 210, 'p', 0.1, 0.12, 0.25)
    elif c == 'hurt':
        m = N(0.3)
        g = saw(np.linspace(270, 190, m), m) * ev(m, 0.8, 0.01, 0.12, 0.02)
        put(b, formant(g, [700, 1200, 2600], 160), 0.03)
        nz(b, 0, 0.07, 0.9, 2500, 12000, 0.02)
        tone(b, 0, 0.12, 2800, 350, 'p', 0.6, 0.04, 0.25)
    elif c == 'death':
        nz(b, 0, 0.6, 0.9, 40, 2500, 0.18)
        tone(b, 0, 1.2, 420, 45, 'w', 0.7, 0.5)
        tone(b, 0, 1.0, 100, 35, 's', 0.8, 0.3)
        nz(b, 0.15, 1.35, 0.25, 3000, 11000, 0.5, a=0.1)
    elif c == 'heal':
        for i, m in enumerate((60, 64, 67, 72, 76)):
            tone(b, i * 0.12, 0.5, mtof(m), kind='s', vol=0.35, decay=0.3, a=0.05)
            tone(b, i * 0.12, 0.5, mtof(m + 12), kind='s', vol=0.1, decay=0.25, a=0.05)
        t = np.arange(n) / SR
        b *= 0.6 + 0.4 * np.sin(2 * np.pi * 8 * t) ** 2
    elif c == 'pickup':
        nz(b, 0, 0.03, 0.8, 500, 5000, 0.01)
        tone(b, 0, 0.12, 190, 80, 's', 1.0, 0.03)
        tone(b, 0.1, 0.4, 100, 170, 't', 0.3, None, a=0.1)
    elif c == 'cube_drop':
        tone(b, 0, 0.5, 95, 38, 's', 1.0, 0.09)
        nz(b, 0, 0.12, 0.5, 200, 2500, 0.03)
        for tt in (0.09, 0.15, 0.23, 0.31):
            nz(b, tt, 0.05, 0.22 * (1 - tt), 1200, 5000, 0.012)
    elif c in ('portal_shot_blue', 'portal_shot_orange'):
        k = 1.0 if c.endswith('blue') else 0.62
        nz(b, 0, 0.04, 1.0, 2500, 9000, 0.012)
        t = np.arange(n) / SR
        put(b, bandnoise(n, 1200 * k, 6000 * k) * 0.35 * np.exp(-t / 0.12) * np.minimum(t / 0.04, 1) * (t > 0.0), 0)
        tone(b, 0.03, 0.27, 600 * k, 1700 * k, 's', 0.45, 0.2)
        for tt, f in ((0.31, 420 * k), (0.38, 640 * k)):
            tone(b, tt, 0.09, f, f * 2.2, 's', 0.4, 0.03)
    elif c == 'portal_open':
        nz(b, 0, 0.03, 1.0, 1500, 8000, 0.01)
        tone(b, 0, 0.6, 110, 220, 's', 0.3, 0.3, a=0.12)
        for f in (880, 1318):
            tone(b, 0.05, 0.55, f, f * 1.01, 's', 0.1, 0.3, a=0.05)
        t = np.arange(n) / SR
        b *= 0.85 + 0.15 * np.sin(2 * np.pi * 12 * t)
    elif c == 'portal_fizzle':
        tone(b, 0, 0.35, 90, 52, 'w', 0.5, 0.12)
        clicks(b, 0, 0.35, 60, 0.9, 2000, 11000, 0.004)
        nz(b, 0, 0.05, 0.9, 1500, 9000, 0.015)
    elif c == 'portal_close':
        nz(b, 0, 0.03, 0.9, 1500, 8000, 0.01)
        tone(b, 0, 0.32, 900, 110, 's', 0.6, 0.2)
        t = np.arange(n) / SR
        put(b, bandnoise(n, 400, 3000) * 0.3 * np.exp(-t / 0.15) * (t < 0.3), 0)
        tone(b, 0.31, 0.08, 500, 900, 's', 0.7, 0.025)
    elif c == 'portal_enter':
        t = np.arange(n) / SR
        lobe = np.exp(-((t - 0.07) / 0.07) ** 2) + 0.8 * np.exp(-((t - 0.25) / 0.09) ** 2)
        put(b, bandnoise(n, 250, 3500) * lobe * 0.7, 0)
        put(b, fm(np.linspace(180, 90, n), n, 3.0, 0.5, 0.3) * lobe * 0.4, 0)
    elif c == 'door_open':
        t = np.arange(n) / SR
        slide = np.sin(np.pi * np.clip(t / 0.62, 0, 1)) * (t < 0.62)
        put(b, pulse(110 + 220 * np.clip(t / 0.62, 0, 1), n, 0.25) * slide * 0.25, 0)
        put(b, bandnoise(n, 900, 3500) * slide * 0.3, 0)
        nz(b, 0.64, 0.04, 0.9, 800, 6000, 0.012)
        tone(b, 0.64, 0.12, 220, 110, 's', 0.8, 0.03)
    elif c == 'switch_press':
        nz(b, 0, 0.02, 1.0, 1000, 8000, 0.005)
        tone(b, 0, 0.15, 220, 90, 's', 0.9, 0.03)
        tone(b, 0.05, 0.2, 800, 1700, 'p', 0.3, 0.07, 0.25)
    elif c == 'button_release':
        nz(b, 0, 0.015, 0.7, 1500, 8000, 0.004)
        tone(b, 0, 0.12, 170, 120, 's', 0.6, 0.025)
        tone(b, 0.04, 0.2, 1300, 1250, 's', 0.25, 0.06)
    elif c == 'gunshot':
        for i in range(3):
            t = i * 7 / 60.0 * 1.0
            g = 1.0 - 0.08 * i
            nz(b, t, 0.06, 0.9 * g, 3000, 11000, 0.012)
            tone(b, t, 0.06, 1900 - i * 120, 650, 'p', 0.6 * g, 0.015, 0.25)
    elif c == 'bullet_impact':
        tone(b, 0, 0.2, 3300, 3200, 's', 0.7, 0.05)
        nz(b, 0, 0.01, 0.8, 3000, 10000, 0.004)
        for tt in (0.04, 0.09):
            nz(b, tt, 0.03, 0.3, 2000, 8000, 0.008)
    elif c == 'turrat_spot':
        tone(b, 0, 0.1, 880, kind='p', vol=0.8, decay=0.08, duty=0.25)
        tone(b, 0.1, 0.18, 1320, kind='p', vol=0.6, decay=0.12, duty=0.25)
        bell(b, 0.34, 0.4, 1568, 0.2, 0.2)
        bell(b, 0.44, 0.35, 1174, 0.15, 0.18)
    elif c == 'turrat_down':
        for tt, f in ((0, 2100), (0.07, 3300), (0.15, 1500), (0.24, 2700), (0.33, 1800)):
            nz(b, tt, 0.03, 1.0 - 3 * tt, 1500, 9000, 0.01)
            tone(b, tt, 0.15, f, f * 0.98, 's', 0.45 * (1 - 2 * tt), 0.05)
        tone(b, 0.12, 0.75, 650, 60, 'w', 0.2, 0.3)
        t = np.arange(n) / SR
        put(b, formant(bandnoise(n, 300, 3000), [600, 1100], 200) * 0.5 * np.exp(-((t - 0.65) / 0.17) ** 2), 0)
    elif c == 'explosion':
        nz(b, 0, 0.4, 1.0, 150, 7000, 0.1)
        tone(b, 0, 0.9, 95, 28, 's', 1.0, 0.3)
        nz(b, 0, 1.0, 0.5, 25, 220, 0.35)
        clicks(b, 0.1, 0.8, 70, 0.7)
        tone(b, 0.0, 0.3, 300, 80, 'w', 0.3, 0.08)
    elif c == 'rocket_launch':
        tone(b, 0, 0.18, 130, 50, 's', 1.0, 0.04)
        nz(b, 0, 0.03, 0.8, 800, 6000, 0.01)
        t = np.arange(n) / SR
        put(b, bandnoise(n, 1000, 8000) * 0.4 * np.minimum(t / 0.06, 1) * np.exp(-t / 0.35), 0)
    elif c == 'energy_ball_hum':
        t = np.arange(n) / SR
        T = n / SR
        f = 120 + 10 * np.sin(2 * np.pi * 2 * t / T)
        x = np.sin(2 * np.pi * np.cumsum(f) / SR) + 0.4 * np.sin(4 * np.pi * np.cumsum(f) / SR) + 0.15 * np.sin(6 * np.pi * np.cumsum(f) / SR)
        b = x * (0.7 + 0.3 * np.sin(2 * np.pi * 3 * t / T))
        cr = bandnoise(n, 2000, 9000, 5) * (bandnoise(n, 1, 60, 6) > 0.55)
        b += cr * 0.12
    elif c == 'energy_catch':
        tone(b, 0, 0.2, 95, 60, 's', 1.0, 0.04)
        nz(b, 0, 0.02, 0.6, 600, 4000, 0.006)
        for i, m in enumerate((72, 76, 79)):
            bell(b, 0.18 + i * 0.1, 0.5, mtof(m), 0.4, 0.3)
    elif c == 'emancipation_zap':
        nz(b, 0, 0.12, 1.0, 3000, 12000, 0.04)
        tone(b, 0, 0.15, 3200, 280, 'p', 0.6, 0.05, 0.25)
        t = np.arange(n) / SR
        put(b, bandnoise(n, 4000, 12000) * (bandnoise(n, 1, 90, 8) > 0.4) * 0.35 * np.exp(-t / 0.3), 0)
        tone(b, 0, 0.8, 120, 100, 'w', 0.15, 0.2)
    elif c == 'acid_splash':
        nz(b, 0, 0.3, 1.0, 300, 3500, 0.07)
        tone(b, 0, 0.25, 160, 60, 's', 0.7, 0.08)
        for i in range(9):
            tt = 0.08 + rng.rand() * 0.6
            f = 200 + rng.rand() * 300
            tone(b, tt, 0.1, f, f * 2.3, 's', 0.25, 0.04)
        t = np.arange(n) / SR
        put(b, bandnoise(n, 5000, 12000) * 0.25 * np.exp(-t / 0.3), 0)
    elif c == 'elevator_ding':
        bell(b, 0, 0.9, 880, 0.9, 0.35)
        bell(b, 0.18, 0.8, 659, 0.8, 0.35)
        t = np.arange(n) / SR
        put(b, (sine(80, n) + 0.3 * sine(160, n)) * 0.25 * np.minimum(np.clip(t - 0.3, 0, None) / 0.2, 1) * np.minimum((1 - t) / 0.2, 1), 0)
    elif c == 'checkpoint':
        tone(b, 0, 0.1, 160, 110, 's', 0.9, 0.02)
        nz(b, 0, 0.01, 0.5, 1000, 6000, 0.003)
        tone(b, 0.07, 0.3, 1568, kind='p', vol=0.35, decay=0.1, duty=0.25)
    elif c == 'incinerator_roar':
        t = np.arange(n) / SR
        body = np.minimum(t / 0.03, 1) * np.where(t < 1.3, 1.0, np.exp(-(t - 1.3) / 0.25))
        put(b, bandnoise(n, 100, 3500) * body * 0.9, 0)
        put(b, bandnoise(n, 25, 140) * body * 0.9, 0)
        put(b, bandnoise(n, 1500, 7000) * body * 0.4 * (0.5 + 0.5 * np.sin(2 * np.pi * 9 * t)), 0)
        clicks(b, 1.2, 0.8, 40, 0.5, 3000, 10000, 0.004)
    elif c == 'gas_hiss':
        t = np.arange(n) / SR
        T = n / SR
        b = bandnoise(n, 3000, 12000, 11) * (0.8 + 0.2 * np.sin(2 * np.pi * t / T))
        b += bandnoise(n, 800, 3000, 12) * 0.25
        for i in range(10):
            tt = rng.rand() * T
            f = 250 + rng.rand() * 300
            m = N(0.08)
            put(b, sine(np.linspace(f, f * 1.8, m), m) * ev(m, 0.12, 0.004, 0.025), tt, True)
    elif c in ('ambience_area', 'ambience_brick'):
        t = np.arange(n) / SR
        T = n / SR
        b = (sine(50, n) + 0.5 * sine(100, n)) * 0.4 + 0.07 * sine(120, n) * (0.5 + 0.5 * np.sin(2 * np.pi * 3 * t / T))
        b += bandnoise(n, 60, 600, 21) * 0.6 + bandnoise(n, 2500, 8000, 22) * 0.04
        for k in range(12):
            tt = k * T / 12 + 0.4
            m = N(0.5)
            put(b, sine(np.linspace(75, 45, m), m) * ev(m, 0.18, 0.02, 0.15), tt, True)
        bz = bandnoise(n, 150, 900, 23) * (bandnoise(n, 1, 8, 24) > 0.7)
        b += bz * 0.1
        if c == 'ambience_brick':
            for k in range(14):
                tt = rng.rand() * T
                f = 1100 + rng.rand() * 900
                m = N(0.09)
                put(b, sine(np.linspace(f, f * 0.6, m), m) * ev(m, 0.18, 0.001, 0.02), tt, True)
                put(b, sine(np.linspace(f * 0.5, f * 0.4, m), m) * ev(m, 0.06, 0.04, 0.04), tt + 0.12, True)
    elif c == 'camera_swivel':
        t = np.arange(n) / SR
        f = 1200 + 700 * np.sin(np.pi * np.clip((t - 0.05) / 0.38, 0, 1))
        s = (sine(f, n) + 0.3 * pulse(f * 0.5, n, 0.25)) * np.sin(np.pi * np.clip((t - 0.05) / 0.38, 0, 1)) ** 0.5 * (t > 0.05) * (t < 0.43)
        b = s * 0.4
        nz(b, 0, 0.012, 0.9, 2000, 9000, 0.004)
        nz(b, 0.44, 0.012, 0.6, 2000, 9000, 0.004)
    elif c == 'cube_buzz':
        t = np.arange(n) / SR
        b = sine(100, n) + 0.5 * sine(200, n) + 0.2 * tri(300, n) + bandnoise(n, 400, 3000, 31) * 0.1
    return b


def chord(root, minor, kind):
    return [root + x for x in ((0, 3, 7) if minor else (0, 4, 7))]


MOTIF = (0, 3, 7, 5)


def pad(buf, t, dur, f, vol, wrap):
    n = N(dur)
    w = sine(f, n) + 0.5 * tri(f * 1.003, n) + 0.3 * sine(f * 2, n)
    put(buf, w * swell(n, vol, dur * 0.35, dur * 0.4), t, wrap)


def music(c, bpm, sec, root, prog, chord_beats, minor_all=True, kind='area', seed=1, loop=True):
    r = np.random.RandomState(seed)
    beat = 60.0 / bpm
    n = N(sec)
    buf = np.zeros(n)
    nchords = int(round(bpm * sec / 60.0 / chord_beats))
    cd = chord_beats * beat
    for i in range(nchords):
        off, minor = prog[i % len(prog)]
        tones = chord(root + off, minor, kind)
        t0 = i * cd
        for k, m in enumerate(tones):
            pad(buf, t0, cd * 1.2, mtof(m + 12 * (1 if kind != 'boss' else 0)), 0.22 if kind != 'boss' else 0.14, loop)
        bass = root + off - 24
        if kind == 'boss':
            for k in range(int(chord_beats * 2)):
                m = bass + (12 if k % 4 == 3 else (7 if k % 8 == 6 else 0))
                note(buf, t0 + k * beat * 0.5, beat * 0.45, mtof(m), kind='p', duty=0.25, vol=0.55, decay=0.1, wrap=loop)
            for q in range(int(chord_beats)):
                kick(buf, t0 + q * beat, 0.55, loop)
                hit(buf, t0 + (q + 0.5) * beat, 0.03, 0.1, 14000, 0.012, loop)
                if q % 2 == 1:
                    snare(buf, t0 + q * beat, 0.22, loop)
        elif kind == 'brick':
            for k in range(int(chord_beats)):
                note(buf, t0 + k * beat, beat * 0.9, mtof(bass + (7 if k % 4 == 3 else 0)), kind='t', vol=0.5, decay=0.3, wrap=loop)
            kick(buf, t0, 0.4, loop)
            kick(buf, t0 + 2 * beat, 0.3, loop)
            for q in range(int(chord_beats)):
                hit(buf, t0 + (q + 0.5) * beat, 0.025, 0.06, 13000, 0.01, loop)
        elif kind == 'menu':
            for k in range(int(chord_beats)):
                note(buf, t0 + k * beat, beat * 0.8, mtof(bass + (7 if k % 4 == 2 else 0)), kind='t', vol=0.45, decay=0.4, wrap=loop)
                hit(buf, t0 + k * beat, 0.02, 0.08, 12000, 0.008, loop)
                hit(buf, t0 + (k + 0.5) * beat, 0.02, 0.04, 12000, 0.008, loop)
        elif kind == 'jingle':
            for k in range(int(chord_beats) * 2):
                m = tones[k % 3] + 12
                note(buf, t0 + k * beat * 0.5, beat * 0.5, mtof(m), kind='f', vol=0.22, decay=0.25, wrap=loop)
            for k in range(int(chord_beats)):
                note(buf, t0 + k * beat, beat * 0.9, mtof(bass + (7 if k % 4 == 3 else 0)), kind='t', vol=0.5, decay=0.35, wrap=loop)
                if k % 2 == 0:
                    kick(buf, t0 + k * beat, 0.3, loop)
                hit(buf, t0 + (k + 0.5) * beat, 0.02, 0.05, 13000, 0.008, loop)
        else:
            for k in range(int(chord_beats) // 2):
                note(buf, t0 + k * 2 * beat, beat * 1.8, mtof(bass), kind='p', duty=0.25, vol=0.4, decay=0.5, wrap=loop)
            for k in range(int(chord_beats)):
                hit(buf, t0 + (k + 0.5) * beat, 0.02, 0.05, 13000, 0.008, loop)
        every = {'area': 2, 'brick': 1, 'menu': 2, 'boss': 2, 'jingle': 1}[kind]
        if i % every == 0:
            bm = root + off + 24 + (12 if kind in ('boss',) else 0)
            if kind == 'jingle' and i >= 2:
                seq = [(0, 0), (3, 0.5), (7, 1), (5, 1.5), (7, 2), (12, 2.5), (10, 3), (7, 3.5)]
                for d, tt in seq:
                    note(buf, t0 + tt * beat, beat * 0.5, mtof(root + off + 36 + d), kind='f', vol=0.35, decay=0.25, wrap=loop)
            else:
                step = {'area': 1.5, 'brick': 1.0, 'menu': 1.0, 'boss': 0.5, 'jingle': 1.0}[kind]
                for j, d in enumerate(MOTIF):
                    bell(buf, t0 + j * step * beat, 1.2, mtof(bm + d), 0.32, 0.5, loop)
        if kind == 'boss' and i % 2 == 0:
            m2 = N(cd * 2)
            sw = bandnoise(m2, 500, 7000, seed + i)
            lfo = np.sin(np.pi * np.linspace(0, 1, m2)) ** 2
            put(buf, sw * lfo * 0.16, t0, loop)
    if not loop:
        t = np.arange(n) / SR
        buf *= np.minimum((sec - t) / 3.0, 1.0)
    return buf


MUSIC = {
    'bgm_teal': lambda: music('bgm_teal', 70, 60, 57, [(0, 1), (-4, 0), (-2, 0), (-5, 0), (0, 1), (3, 0), (-4, 0)], 10, kind='area', seed=3),
    'bgm_brick': lambda: music('bgm_brick', 76, 60, 52, [(0, 1), (-2, 0), (-4, 0), (-5, 0)], 4, kind='brick', seed=4),
    'bgm_menu': lambda: music('bgm_menu', 80, 45, 57, [(0, 1), (-4, 0), (-2, 0), (-5, 0), (0, 1)], 4, kind='menu', seed=5),
    'bgm_boss': lambda: music('bgm_boss', 120, 60, 45, [(0, 1), (0, 1), (-2, 0), (-1, 0), (0, 1), (3, 0), (-2, 0), (1, 0)], 4, kind='boss', seed=6),
    'jingle_victory': lambda: music('jingle_victory', 100, 25, 57, [(0, 1), (-4, 0), (3, 0), (-2, 0)], 4, kind='jingle', seed=7, loop=False),
}


def write(c, buf):
    m = np.abs(buf).max()
    buf = buf / m * PEAK.get(c, DEFAULT_PEAK)
    if c not in LOOPS:
        f = min(N(0.004), len(buf)); buf[-f:] *= np.linspace(1, 0, f)
        g = N(0.001); buf[:g] *= np.linspace(0, 1, g)
    data = np.round(np.clip(buf, -1, 1) * 32767).astype('<i2')
    with wave.open(os.path.join(OUT, c + '.wav'), 'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes(data.tobytes())


def render(only=None):
    os.makedirs(OUT, exist_ok=True)
    for c in CUES:
        if only and c != only:
            continue
        write(c, MUSIC[c]() if c in MUSIC else sfx(c))


def read(p):
    with wave.open(p, 'rb') as w:
        return np.frombuffer(w.readframes(w.getnframes()), '<i2') / 32768.0


def measure(c):
    x = read(os.path.join(OUT, c + '.wav'))
    d = np.abs(np.diff(x))
    seam = abs(float(x[0] - x[-1]))
    q = float(np.percentile(d, 99.9)) + 1e-9
    rms = lambda s: 20 * np.log10(np.sqrt(np.mean(s ** 2)) + 1e-9)
    w = N(0.02)
    pk = int(np.argmax(np.abs(x)))
    return dict(id=c, planned=CUES[c], sec=round(len(x) / SR, 3), peak_db=round(float(20 * np.log10(np.abs(x).max())), 2),
                clip=int((np.abs(x) >= 0.999).sum()), peak_at_ms=round(pk / SR * 1000, 1), loop=c in LOOPS,
                seam_step=round(seam, 4), seam_vs_p999=round(seam / q, 2), seam_db=round(float(rms(x[-w:]) - rms(x[:w])), 1))


def key(c):
    return c if c.startswith('portal_') else 'portal_' + c


def register():
    txt = open(REG, 'rb').read().decode('utf-8')
    d = json.loads(txt)
    new = {}
    for c in CUES:
        f = 'res://assets/sounds/portal/%s.wav' % c
        new[key(c)] = {'files': [f], 'seconds': [round(len(read(os.path.join(ROOT, f[6:]))) / SR, 3)], 'loop': c in LOOPS, 'use': 'portal: ' + c}
    vf = ['res://assets/sounds/portal/portal_voice_%02d.wav' % i for i in range(1, 61)]
    vs = [round(len(read(os.path.join(ROOT, f[6:]))) / SR, 3) for f in vf if os.path.exists(os.path.join(ROOT, f[6:]))]
    if len(vs) == 60:
        for i, f in enumerate(vf, 1):
            new['portal_voice_%02d' % i] = {'files': [f], 'seconds': [vs[i - 1]], 'loop': False, 'use': 'portal: voice line %02d' % i}
    new = {k: v for k, v in new.items() if k not in d}
    if not new:
        return
    body = txt.rstrip()
    assert body.endswith('}')
    body = body[:-1].rstrip()
    add = ''.join(',\r\n  %s: %s' % (json.dumps(k), json.dumps(v, indent=2).replace('\n', '\r\n  ')) for k, v in new.items())
    open(REG, 'wb').write((body + add + '\r\n}').encode('utf-8'))
    json.loads(open(REG, 'rb').read().decode('utf-8'))
    print('registered', len(new))


if __name__ == '__main__':
    only = sys.argv[sys.argv.index('--only') + 1] if '--only' in sys.argv else None
    if '--check' not in sys.argv and '--register' not in sys.argv:
        render(only)
    if '--register' not in sys.argv:
        for c in CUES:
            if not only or c == only:
                print(json.dumps(measure(c)))
    else:
        register()

#!/usr/bin/env python3
"""Counter-strike run cs-91209, job S1: 10 new cues and 8 map ambience loops. numpy only, fixed seed, no playback.

    python tools/counter_strike_sounds.py          render assets/sounds/counter_strike/ and splice the rows into sounds.json
    python tools/counter_strike_sounds.py --check  measure only
"""
import json, os, sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import valorant_match_sounds as V
from valorant_match_sounds import SR, N, T, S, bp, nz, ex, bell, swp, sinw, put, conv, verb, modes, metal, thump, click, write, measure

ROOT = V.ROOT
OUT = os.path.join(ROOT, 'assets', 'sounds', 'counter_strike')
REG = V.REG
V.rng.seed(91209)
rng = V.rng

def putw(buf, x, at):
    i = N(at) % len(buf); idx = (i + np.arange(len(x))) % len(buf); buf[idx] += x

def lfo(n, cycles, phase=0.0, depth=0.5):
    return 1 + depth * np.sin(2 * np.pi * cycles * np.arange(n) / n + phase)

def hum(n, f, vol):
    return np.sin(2 * np.pi * f * np.arange(n) / SR) * vol

def mvp_stinger():
    b = S(4.0); step = 0.25
    for k, m in enumerate([60, 64, 67, 72, 67, 72, 76, 79]):
        n = N(0.3); f = V.mtof(m); x = V.saw(f, n, 6) * ex(n, 0.12, a=0.004) * .5; put(b, x, k * step)
        V.kick(b, k * step, .5) if k % 2 == 0 else V.hat(b, k * step, .25)
    V.kick(b, 2.0, .9); V.snare(b, 2.0, .6)
    for k, m in enumerate([84, 88, 91, 96]):
        n = N(1.6); t = T(n); put(b, (np.sin(2 * np.pi * V.mtof(m) * t) + .4 * np.sin(2 * np.pi * V.mtof(m) * 2.76 * t)) * ex(n, .5, a=.002) * .25, 2.0 + k * .08)
    n = N(2.0); put(b, sum(V.saw(V.mtof(m), n, 5) for m in (60, 64, 67, 72)) * ex(n, .8, a=.01) * .12, 2.0)
    return V.verb(b, 4.0, .5, .25, 300, 8000)

def ladder_climb():
    b = S(.4)
    for at, base in ((0, 1500), (.2, 1750)):
        metal(b, at, .8, base, .03, .18); put(b, nz(N(.1), 3000, 9000) * ex(N(.1), .02) * .25, at + .01)
    return b

def grenade_throw():
    b = S(.4); n = N(.35); x = nz(n, 400, 6000) * V.bell(n, .35) * .7
    put(b, x, .03); click(b, 0, 1800, .5, .004); thump(b, 0, 300, 120, .3, .02, .05); return b

def grenade_bounce():
    b = S(.3); metal(b, 0, .9, 1900, .03, .14)
    for k in range(5): click(b, .1 + k * .035 * (1 - k * .1), 900 + k * 60, .25 / (k + 1), .006)
    put(b, nz(N(.18), 300, 2500) * ex(N(.18), .06) * .15, .1); return b

def flash_pop():
    b = S(.8); put(b, nz(N(.15), 800, 14000) * ex(N(.15), .03, a=.0003), 0)
    thump(b, 0, 180, 50, .6, .05, .2); n = N(.8); t = T(n)
    put(b, np.sin(2 * np.pi * 4200 * t) * ex(n, .25, a=.001) * .25, 0)
    put(b, nz(N(.6), 3000, 12000) * ex(N(.6), .2, a=.01) * .35, .05); return b

def flash_ringing():
    n = N(3.0); t = T(n); env = np.minimum(t / .05, 1) * np.exp(-t / 1.1)
    x = (np.sin(2 * np.pi * 5200 * t) * .6 + np.sin(2 * np.pi * 3100 * t * (1 - .01 * t / 3)) * .3 + np.sin(2 * np.pi * 7400 * t) * .1) * env
    return x * (1 + .06 * np.sin(2 * np.pi * 7 * t))

def smoke_pop():
    b = S(1.5); thump(b, 0, 160, 60, .7, .05, .2); put(b, nz(N(.04), 500, 5000) * ex(N(.04), .01) * .4, 0)
    n = N(1.4); put(b, nz(n, 1500, 9000) * bell(n, .12) * np.exp(-T(n) / .6) * .5, .04); return b

def fire_burn():
    n = N(4.0); b = nz(n, 100, 900) * lfo(n, 5, 0, .35) * .5 + nz(n, 1500, 7000) * lfo(n, 9, 1, .5) * .15
    for k in range(40):
        m = N(rng.uniform(.004, .012)); putw(b, nz(m, 1500, 9000) * ex(m, .003, a=.0003) * rng.uniform(.2, .9), rng.uniform(0, 4.0))
    return b

def fake_gunfire():
    b = S(2.0)
    for at in (.05, .17, .31, .62, .75, .88, 1.3, 1.55):
        n = N(.2); x = bp(nz(n, 150, 1800) * ex(n, .04, a=.0008) + thump_arr(100, .3, n), 120, 2200); put(b, x * rng.uniform(.5, 1), at)
    return V.verb(b, 2.0, .15, .3, 200, 2500)

def thump_arr(f, v, n): return np.sin(2 * np.pi * f * T(n)) * ex(n, .03, a=.002) * v

def glass_break():
    b = S(.6); put(b, nz(N(.1), 2500, 16000) * ex(N(.1), .02, a=.0003), 0)
    for k in range(26):
        at = .03 + abs(rng.randn()) * .17; f = rng.uniform(3000, 7500); click(b, at, f, rng.uniform(.1, .4) * np.exp(-at * 2), .008, .05)
    return b

def amb(n_s, layers, events):
    n = N(n_s); b = np.zeros(n)
    for lo, hi, lv, cyc, ph, dep in layers: b += nz(n, lo, hi) * lv * lfo(n, cyc, ph, dep)
    for f in events: f(b)
    return b

def chirp(b, at, f0, f1, vol=.12, d=.12):
    n = N(d); putw(b, np.sin(2 * np.pi * np.cumsum(swp(f0, f1, n)) / SR) * ex(n, d / 2, a=.01) * vol, at)

def drip(b, at, f=1200, vol=.3):
    n = N(.25); putw(b, np.sin(2 * np.pi * np.cumsum(swp(f, f * 1.5, n)) / SR) * ex(n, .04, a=.001) * vol, at)

def clank(b, at, base, vol=.3):
    t = V.S(.5); metal(t, 0, vol, base, .08, .5); putw(b, t, at)

def flap(b, at, vol=.2):
    n = N(.3); putw(b, nz(n, 200, 2500) * V.bell(n, .3) * lfo(n, 6, 0, .6) * vol, at)

def creak(b, at, f=180, vol=.15, d=.7):
    n = N(d); fr = f * (1 + .15 * np.sin(2 * np.pi * 7 * T(n))); putw(b, V.saw(fr, n, 5) * V.bell(n, .5) * vol, at)

def ambience():
    A = {}
    A['dusk_ii'] = amb(20, [(60, 900, .6, 3, 0, .5), (900, 3500, .15, 7, 1, .6)],
                       [lambda b: clank(b, 6.3, 1500, .12), lambda b: clank(b, 15.1, 1100, .1)] +
                       [(lambda a: lambda b: chirp(b, a, 3000, 4200))(a) for a in (2.2, 2.45, 11.0, 11.2, 17.8)])
    A['mirrage'] = amb(20, [(200, 1400, .5, 11, 0, .4), (1400, 3200, .12, 17, 2, .6), (60, 500, .3, 2, 1, .5)],
                       [(lambda a: lambda b: flap(b, a, .18))(a) for a in (4.0, 9.5, 14.2, 18.4)])
    A['infermo'] = amb(20, [(300, 3500, .5, 4, 0, .6), (60, 400, .3, 2, 1, .4)],
                       [(lambda a: lambda b: clank(b, a, 700, .25))(a) for a in (3.0, 3.25, 3.55, 12.4, 12.7)] +
                       [lambda b: creak(b, 7.0, 160, .15), lambda b: creak(b, 16.0, 210, .12)])
    n = N(20)
    A['nuka'] = amb(20, [(30, 300, .25, 1, 0, .1), (1000, 4000, .04, 5, 0, .5)],
                    [lambda b: b.__iadd__(hum(n, 60, .3) + hum(n, 120, .2) + hum(n, 180, .08) + hum(n, 2400, .015) * lfo(n, 40, 0, .3))] +
                    [(lambda a, f: lambda b: drip(b, a, f))(a, f) for a, f in ((2.7, 1100), (6.9, 900), (11.3, 1300), (13.1, 1000), (17.6, 850))])
    A['0verpass'] = amb(20, [(500, 5000, .45, 23, 0, .4), (80, 300, .3, 3, 0, .3), (2500, 9000, .08, 13, 1, .8)], [])
    A['anc1ent'] = amb(20, [(2500, 6000, .08, 40, 0, .8), (300, 1500, .2, 3, 1, .5), (60, 400, .15, 2, 0, .4)],
                       [(lambda a, f: lambda b: drip(b, a, f, .25))(a, f) for a, f in ((3.3, 800), (8.8, 950), (14.0, 750))] +
                       [(lambda a, f: lambda b: chirp(b, a, f, f * 1.4, .1, .2))(a, f) for a, f in ((1.0, 2500), (5.5, 3200), (12.0, 2800), (18.0, 3500))])
    A['anubls'] = amb(20, [(300, 2500, .35, 19, 0, .4), (150, 1200, .3, 9, 1, .5), (60, 300, .2, 2, 0, .4)],
                      [(lambda a: lambda b: flap(b, a, .2))(a) for a in (5.0, 10.7, 16.3)])
    A['vertiga'] = amb(20, [(100, 2500, .8, 5, 0, .7), (30, 250, .3, 2, 1, .4)],
                       [lambda b: creak(b, 4.0, 140, .22, 1.0), lambda b: creak(b, 11.5, 190, .18, .9), lambda b: clank(b, 15.8, 900, .2)])
    return A

SLUGS = ['dusk_ii', 'mirrage', 'infermo', 'nuka', '0verpass', 'anc1ent', 'anubls', 'vertiga']
CUES = [('mvp_stinger', mvp_stinger, False, 'jingle', 'the round MVP star shows', 4.0, .8), ('ladder_climb', ladder_climb, False, 'sfx', 'a rung step of a ladder climb', .4, .5),
        ('grenade_throw', grenade_throw, False, 'sfx', 'a throwable leaves the hand', .4, .6), ('grenade_bounce', grenade_bounce, False, 'sfx', 'a thrown grenade bounces', .3, .55),
        ('flash_pop', flash_pop, False, 'sfx', 'the flash goes off', .8, .8), ('flash_ringing', flash_ringing, False, 'sfx', 'the player is blinded', 3.0, .5),
        ('smoke_pop', smoke_pop, False, 'sfx', 'the smoke canister goes off', 1.5, .7), ('fire_burn', fire_burn, True, 'sfx', 'a burning puddle', 4.0, .5),
        ('fake_gunfire', fake_gunfire, False, 'sfx', 'the decoy plays gunshots', 2.0, .6), ('glass_break', glass_break, False, 'sfx', 'glass breaks', .6, .7)]

def seamstep(p):
    import wave
    w = wave.open(p); x = np.frombuffer(w.readframes(w.getnframes()), '<i2').astype(float); d = np.diff(x)
    return abs(x[0] - x[-1]) / max(d.std(), 1)

def main():
    os.makedirs(OUT, exist_ok=True); rows = {}; chk = '--check' in sys.argv
    items = [(c, f, l, k, u, s, pk) for c, f, l, k, u, s, pk in CUES]
    amb_ = ambience() if not chk else None
    for slug in SLUGS: items.append(('ambience_' + slug, (lambda s: lambda: amb_[s])(slug) if amb_ else None, True, 'ambience', 'map ambience ' + slug, 20.0, .3))
    for cid, fn, loop, kind, use, secs, pk in items:
        p = os.path.join(OUT, 'counter_strike_%s.wav' % cid)
        if not chk: write(p, fn(), pk, loop)
        m = measure(p, loop, secs)
        print('%-24s %7.3fs want %-5s %s peak %5d clip %d rms %6.1f dB%s' % (cid, m['sec'], secs, 'ok ' if m['ok'] else 'OFF', m['peak'], m['clip'], m['rms'],
              ('  seam step/std %.2f rmsjump20ms %.4f' % (seamstep(p), m['rmsjump'])) if loop else ''))
        rows['counter_strike_' + cid] = {'files': ['res://assets/sounds/counter_strike/counter_strike_%s.wav' % cid], 'seconds': [round(m['sec'], 3)], 'loop': loop,
                                         'use': 'Counter-strike: %s (%s)' % (use, kind)}
    if not chk: splice(rows)

def splice(rows):
    raw = open(REG, 'rb').read().decode('utf-8'); old = json.loads(raw)
    rows = {k: v for k, v in rows.items() if k not in old}
    if not rows: return
    tail = raw.rstrip(); assert tail.endswith('}')
    add = ''.join(',\r\n  ' + json.dumps(k) + ': ' + json.dumps(v, indent=2).replace('\n', '\r\n  ') for k, v in rows.items())
    open(REG, 'wb').write((tail[:-1].rstrip() + add + '\r\n}').encode('utf-8'))
    new = json.loads(open(REG, 'rb').read().decode('utf-8')); assert all(k in new for k in rows) and len(new) == len(old) + len(rows)

if __name__ == '__main__': main()

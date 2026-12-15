#!/usr/bin/env python3
"""Original synthesized combat sounds for every platform fighter roster entry (numpy only, fixed seeds).

    python tools/platform_fighter_combat_sounds.py --build      write WAVs, add registry entries, measure, write reports
    python tools/platform_fighter_combat_sounds.py --measure    measure what is on disk and rewrite the CSV and reports
    python tools/platform_fighter_combat_sounds.py --only f01 f08   build only these fighters

Nothing here reads an audio file. Each fighter is a row of FIGHTERS: a main impact voice, an accent voice, a swing
character voice, a root note, a brightness and a weight; seeds come from the fighter id. Contract: work/fighter-feedback/audio-contract.md
"""
import csv, json, os, sys, zlib
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_sounds import SR, n_, note, sweep, osc, fm, ad, filt, noise, svf, jit, click
import platform_fighter_audio_measure as M

OUTDIR = os.path.join(M.AUDIO, 'fighters')
RESDIR = 'res://assets/games/smash_bros_ultimate/audio/fighters/'
REGISTRY = os.path.join(M.AUDIO, 'sounds.json')
WORK = os.path.join(M.ROOT, 'work', 'fighter-feedback')
CSV = os.path.join(WORK, 'audio-measurements.csv')
PER = os.path.join(WORK, 'audio-per-fighter.md')
LOG = os.path.join(WORK, 'audio.log')

SLOTS = [('swing_light', 2, -17, 0.20), ('swing_heavy', 1, -14, 0.34), ('swing_special', 1, -12, 0.44), ('hit_light', 3, -10, 0.16),
         ('hit_heavy', 2, -7, 0.34), ('hit_rapid', 2, -13, 0.08), ('dash', 1, -16, 0.24)]
SLOT = {s[0]: s for s in SLOTS}
FILE_BYTES_CAP = 40000
FIGHTER_BYTES_CAP = 280000
TOTAL_BYTES_CAP = 26 * 1024 * 1024

FIGHTERS = [
    ('f01', 'plumber brawler and fireball', 'slap', 'crackle', 'crackle', 52, .50, .50, 'arc'),
    ('f02', 'giant ape fists and barrel drums', 'thump', 'wood', 'rumble', 40, .30, .95, 'fall'),
    ('f03', 'hero sword, ringing steel and boomerang', 'metal', 'chime', 'air', 60, .60, .50, 'rise'),
    ('f04', 'armoured hunter arm cannon', 'zap', 'thump', 'laser', 47, .55, .70, 'fall'),
    ('f04e', 'corrupted dark cannon, droning buzz', 'buzz', 'zap', 'buzz', 43, .35, .70, 'fall'),
    ('f05', 'dino tongue flick, egg pops', 'bubble', 'boing', 'boing', 64, .50, .40, 'rise'),
    ('f06', 'puffball inhale and hammer wobble', 'boing', 'thump', 'rustle', 57, .40, .50, 'arc'),
    ('f07', 'pilot blaster and reflector pane', 'laser', 'metal', 'laser', 66, .75, .35, 'fall'),
    ('f08', 'electric mouse sparks', 'zap', 'crackle', 'zap', 70, .80, .30, 'rise'),
    ('f09', 'spooky green brawler, thunder punch', 'thump', 'shimmer', 'air', 50, .40, .60, 'arc'),
    ('f10', 'psychic kid, bat knock and psi ripple', 'wood', 'shimmer', 'shimmer', 62, .50, .45, 'arc'),
    ('f11', 'racer flame fist', 'slap', 'buzz', 'crackle', 45, .50, .90, 'fall'),
    ('f12', 'balloon puff and lullaby chime', 'boing', 'chime', 'chime', 74, .60, .20, 'rise'),
    ('f13', 'frying pan clang and parasol', 'metal', 'boing', 'air', 56, .55, .40, 'arc'),
    ('f13e', 'flower racket string twang', 'pluck', 'rustle', 'air', 72, .60, .35, 'rise'),
    ('f14', 'spiked shell king, fire breath', 'rumble', 'metal', 'crackle', 38, .25, 1.00, 'fall'),
    ('f15', 'ice mallets, frozen cracks', 'glass', 'wood', 'air', 64, .70, .50, 'arc'),
    ('f16', 'ninja needles and chain snap', 'whip', 'bone', 'air', 71, .85, .25, 'rise'),
    ('f17', 'light arrows and magic shimmer', 'chime', 'shimmer', 'shimmer', 69, .70, .35, 'arc'),
    ('f18', 'doctor pills and white coat flap', 'slap', 'glass', 'boing', 53, .50, .50, 'arc'),
    ('f19', 'tiny shock mouse, chip sparks', 'zap', 'chip', 'chip', 78, .90, .20, 'rise'),
    ('f20', 'ace pilot talon and blaster', 'laser', 'slap', 'whip', 62, .70, .45, 'fall'),
    ('f21', 'prince rapier thrusts', 'metal', 'whip', 'whip', 67, .80, .35, 'rise'),
    ('f21e', 'masked blue blade, icy ring', 'glass', 'metal', 'shimmer', 72, .80, .35, 'rise'),
    ('f22', 'kid hero, bomb and wooden sword', 'wood', 'rumble', 'air', 63, .55, .30, 'arc'),
    ('f23', 'dark warlord gauntlet and brass', 'thump', 'brass', 'rumble', 36, .30, 1.00, 'fall'),
    ('f24', 'psychic cat tail orb', 'glass', 'shimmer', 'shimmer', 58, .50, .60, 'arc'),
    ('f25', 'fiery swordsman flare blade', 'crackle', 'metal', 'crackle', 55, .60, .60, 'fall'),
    ('f25e', 'royal sword and wind slash', 'metal', 'air', 'whip', 58, .55, .60, 'arc'),
    ('f26', 'flat LCD stickman, bell and beeps', 'chip', 'chime', 'chip', 82, .90, .20, 'arc'),
    ('f27', 'masked knight, cape and dimension shimmer', 'metal', 'shimmer', 'chime', 74, .75, .40, 'arc'),
    ('f28', 'angel archer, bowstring and wings', 'pluck', 'air', 'pluck', 70, .65, .30, 'fall'),
    ('f28e', 'dark angel twin blades', 'pluck', 'rumble', 'buzz', 62, .45, .40, 'fall'),
    ('f29', 'agile suit energy whip', 'whip', 'zap', 'laser', 65, .70, .30, 'arc'),
    ('f30', 'greedy biker shoulder bash and horn', 'boing', 'brass', 'thump', 44, .40, .80, 'fall'),
    ('f31', 'soldier explosives and rifle butt', 'rumble', 'crackle', 'slap', 40, .35, .70, 'fall'),
    ('f32', 'mercenary great sword', 'metal', 'rumble', 'air', 46, .40, .90, 'fall'),
    ('f33', 'water turtle shell and splash', 'bubble', 'slap', 'air', 60, .50, .40, 'arc'),
    ('f34', 'vine whip and seed bulb', 'wood', 'rustle', 'rustle', 54, .35, .50, 'fall'),
    ('f35', 'fire dragon, wings and furnace', 'crackle', 'rumble', 'crackle', 41, .35, .90, 'fall'),
    ('f36', 'jet monkey popgun and peanuts', 'boing', 'wood', 'laser', 66, .55, .30, 'arc'),
    ('f37', 'psychic kid stick and magnet hum', 'chime', 'wood', 'shimmer', 64, .60, .35, 'arc'),
    ('f38', 'supersonic hedgehog spin dash', 'buzz', 'whip', 'buzz', 75, .80, .25, 'rise'),
    ('f39', 'penguin king mallet', 'wood', 'brass', 'boing', 38, .30, 1.00, 'fall'),
    ('f40', 'tiny explorer, whistle and sprouts', 'bubble', 'chime', 'rustle', 70, .60, .20, 'arc'),
    ('f41', 'aura jackal, bone staff', 'thump', 'shimmer', 'buzz', 49, .50, .60, 'arc'),
    ('f42', 'robot gyro and eye laser', 'chip', 'laser', 'laser', 55, .60, .50, 'fall'),
    ('f43', 'cartoon hero, sailing wind and bomb', 'wood', 'boing', 'air', 66, .55, .30, 'arc'),
    ('f44', 'mercenary wolf claws and blaster', 'slap', 'laser', 'laser', 48, .55, .55, 'fall'),
    ('f45', 'villager tools and slingshot', 'wood', 'pluck', 'boing', 62, .50, .30, 'arc'),
    ('f46', 'blue robot buster, 8-bit', 'chip', 'zap', 'laser', 69, .75, .40, 'fall'),
    ('f47', 'trainer yoga and header ball', 'slap', 'bubble', 'rustle', 58, .50, .40, 'rise'),
    ('f48', 'cosmic star bits and harp', 'pluck', 'glass', 'shimmer', 78, .80, .20, 'arc'),
    ('f49', 'boxer leather gloves', 'slap', 'thump', 'air', 46, .40, .75, 'fall'),
    ('f50', 'ninja frog water shuriken', 'whip', 'bubble', 'bubble', 68, .65, .30, 'rise'),
    ('f51', 'brawler fighter, bone-crunch knuckles', 'slap', 'bone', 'slap', 55, .50, .50, 'arc'),
    ('f52', 'sword fighter blade and bone', 'metal', 'bone', 'whip', 60, .60, .50, 'arc'),
    ('f53', 'gunner blaster burst', 'laser', 'slap', 'zap', 58, .60, .45, 'fall'),
    ('f54', 'goddess staff and brass choir', 'chime', 'brass', 'shimmer', 67, .60, .40, 'arc'),
    ('f55', 'maze muncher, chomps and waka beeps', 'chip', 'bubble', 'chip', 72, .80, .20, 'rise'),
    ('f56', 'tome mage and lightning sword', 'crackle', 'chime', 'zap', 64, .70, .45, 'arc'),
    ('f57', 'time-vision sword, glassy ring', 'glass', 'metal', 'shimmer', 62, .70, .60, 'arc'),
    ('f58', 'clown kart, paintbrush and mecha', 'boing', 'metal', 'thump', 56, .50, .50, 'arc'),
    ('f59', 'dog and duck, can and clay pigeon', 'bone', 'boing', 'whip', 66, .50, .30, 'arc'),
    ('f60', 'martial artist shockwave', 'slap', 'whip', 'air', 52, .45, .75, 'fall'),
    ('f60e', 'fire karate, rolling embers', 'slap', 'rumble', 'crackle', 51, .45, .70, 'fall'),
    ('f61', 'buster sword, heavy steel, limit surge', 'metal', 'thump', 'whip', 50, .50, .85, 'arc'),
    ('f62', 'dragon blade, scale and water', 'metal', 'bubble', 'rumble', 55, .50, .60, 'fall'),
    ('f63', 'witch bullets and hair weave', 'whip', 'shimmer', 'laser', 72, .70, .40, 'arc'),
    ('f64', 'ink splats and roller', 'bubble', 'whip', 'boing', 59, .45, .45, 'arc'),
    ('f65', 'space dragon tail and claws', 'whip', 'rumble', 'buzz', 42, .50, .90, 'fall'),
    ('f66', 'vampire hunter whip and holy water', 'whip', 'chime', 'brass', 54, .60, .60, 'arc'),
    ('f66e', 'rival hunter chain and flame', 'whip', 'metal', 'crackle', 57, .65, .55, 'fall'),
    ('f67', 'croc king belly slam and cannon', 'slap', 'rumble', 'boing', 39, .30, 1.00, 'fall'),
    ('f68', 'dog secretary stamp and fishing line', 'wood', 'chime', 'boing', 74, .60, .20, 'arc'),
    ('f69', 'wrestler tiger lariat', 'slap', 'rumble', 'brass', 42, .40, .90, 'fall'),
    ('f70', 'chomping plant snap and leaves', 'bone', 'rustle', 'rustle', 46, .40, .70, 'fall'),
    ('f71', 'phantom thief cards and pistol', 'slap', 'laser', 'whip', 60, .70, .35, 'rise'),
    ('f72', 'hero spells and sword', 'metal', 'brass', 'shimmer', 64, .60, .50, 'arc'),
    ('f73', 'bear and bird, backpack and egg', 'boing', 'wood', 'brass', 52, .50, .50, 'arc'),
    ('f74', 'wolf fighter power wave', 'slap', 'buzz', 'rumble', 48, .45, .70, 'fall'),
    ('f75', 'teacher lance, sword and axe', 'metal', 'pluck', 'rumble', 53, .50, .60, 'arc'),
    ('f76', 'noodle arms and ramen dragon', 'boing', 'pluck', 'pluck', 61, .55, .35, 'rise'),
    ('f77', 'block world pickaxe and anvils', 'wood', 'bone', 'thump', 44, .35, .75, 'fall'),
    ('f78', 'one-winged swordsman, long katana', 'metal', 'glass', 'whip', 68, .85, .45, 'rise'),
    ('f79', 'flame swordswoman, ember sparks', 'crackle', 'metal', 'brass', 60, .60, .55, 'fall'),
    ('f80', 'light swordswoman, ring of chimes', 'chime', 'metal', 'shimmer', 73, .75, .40, 'rise'),
    ('f81', 'devil fighter lightning fist', 'zap', 'slap', 'rumble', 45, .45, .85, 'fall'),
    ('f82', 'keyblade hero, magic stars', 'metal', 'shimmer', 'chime', 70, .70, .40, 'arc'),
    ('c_orehagora', 'neon ghost, black ink and pink hum', 'rumble', 'glass', 'buzz', 43, .45, .60, 'arc'),
]
GENERIC = ('generic', 'neutral fallback set', 'thump', 'chime', 'air', 55, .50, .50, 'arc')


def seed(*parts):
    return np.random.RandomState(zlib.crc32('_'.join(str(p) for p in parts).encode()) & 0xffffffff)


def nz(x):
    return x / (np.abs(x).max() + 1e-12)


def env_win(n, a, r_=None):
    e = np.ones(n)
    na = max(int(a * SR), 1)
    e[:na] = np.linspace(0, 1, na) ** 1.5
    nr = max(int((r_ if r_ is not None else a * 2) * SR), 1)
    e[-nr:] *= np.linspace(1, 0, nr) ** 1.5
    return e


def hi_ok(f, sec, ratios):
    return [q for q in ratios if f * q < 16000]


def v_thump(r, f, sec, p):
    n = n_(sec)
    x = osc(sweep(f * 2.4, f, sec, 0.5)) * ad(n, 0.0008, sec * 0.6)
    return nz(x + 0.25 * noise(r, sec, hi=600) * ad(n, 0.0005, sec * 0.25))


def v_metal(r, f, sec, p):
    n = n_(sec)
    ratios = [q * p['stretch'] if i else q for i, q in enumerate((1, 2.76, 5.4, 8.93))]
    return nz(sum(osc(f * q, sec) * ad(n, 0.0005, sec / (1 + 0.8 * i)) / (1 + 0.4 * i) for i, q in enumerate(hi_ok(f, sec, ratios))))


def v_wood(r, f, sec, p):
    n = n_(sec)
    ratios = hi_ok(f, sec, (1, 2.35 * p['stretch'], 3.9, 5.8))
    x = sum(osc(f * q, sec) * ad(n, 0.0004, sec * 0.35 / (1 + i)) / (1 + 0.5 * i) for i, q in enumerate(ratios))
    return nz(x + 0.4 * click(r, sec, 600, 3500, 0.0005) * ad(n, 0.0004, 0.01))


def v_glass(r, f, sec, p):
    n = n_(sec)
    f = min(f * 2, 3000)
    ratios = hi_ok(f, sec, (1, 2.32 * p['stretch'], 4.25, 6.63))
    t = np.arange(n) / SR
    x = sum(osc(f * q, sec) * ad(n, 0.0006, sec * (0.9 - 0.12 * i)) * (0.8 + 0.2 * np.sin(2 * np.pi * (11 + 3 * i) * t)) / (1 + 0.3 * i) for i, q in enumerate(ratios))
    return nz(x)


def v_zap(r, f, sec, p):
    n = n_(sec)
    idx = 3.5 * ad(n, 0, sec * 0.5)
    x = fm(sweep(f * 3, f, sec, 0.4), 1.41 * p['stretch'], idx, sec) * ad(n, 0.0005, sec * 0.5)
    return nz(x + 0.35 * noise(r, sec, lo=3000) * ad(n, 0.0004, sec * 0.15))


def v_buzz(r, f, sec, p):
    n = n_(sec)
    x = osc(f, sec, 'saw') + osc(f * 1.007, sec, 'saw') + 0.6 * osc(f * 0.5, sec, 'pulse', 0.3)
    x = x * (0.55 + 0.45 * osc(70 * p['stretch'], sec, 'pulse'))
    return nz(filt(x, hi=2500 + 5000 * p['bright'], order=2) * ad(n, 0.0006, sec * 0.6))


def v_crackle(r, f, sec, p):
    n = n_(sec)
    x = np.zeros(n)
    k = int(sec * 700)
    pos = np.sort((r.uniform(0, 1, k) ** 1.6 * n * 0.95).astype(int))
    x[pos] = r.uniform(-1, 1, k) * np.exp(-pos / n * 3)
    x = filt(x, lo=1500, hi=7000 + 3000 * p['bright'])
    x = nz(x) * ad(n, 0.0004, sec * 0.7)
    return nz(x + 0.6 * osc(sweep(f * 1.2, f * 0.5, sec, 0.6)) * ad(n, 0.001, sec * 0.25))


def v_bubble(r, f, sec, p):
    n = n_(sec)
    out = np.zeros(n)
    for i in range(3):
        d = 0.03 + 0.012 * i
        start = n_(i * sec * 0.16 * r.uniform(0.8, 1.2))
        pop = osc(sweep(f * (1 + 0.3 * i), f * (1.9 + 0.3 * i), d, 0.7)) * ad(n_(d), 0.001, d * 0.7)
        end = min(n, start + len(pop))
        out[start:end] += pop[:end - start] * (1 - 0.25 * i)
    return nz(out + 0.3 * noise(r, sec, 300, 2500) * ad(n, 0.0006, sec * 0.2))


def v_rustle(r, f, sec, p):
    n = n_(sec)
    x = noise(r, sec, 1800, 8000)
    am = 0.5 + 0.5 * np.sign(filt(r.standard_normal(n), hi=70 + 20 * p['stretch'], order=2))
    return nz(x * am * ad(n, 0.003, sec * 0.5))


def v_shimmer(r, f, sec, p):
    n = n_(sec)
    t = np.arange(n) / SR
    ratios = hi_ok(f, sec, (1, 1.5, 2, 3, 4.01))
    x = sum(osc(sweep(f * q * (1 + 0.003 * k), f * q * (1.02 + 0.003 * k), sec), sec) / (1 + 0.4 * k) for k, q in enumerate(ratios))
    x = x * (0.7 + 0.3 * np.sin(2 * np.pi * 9 * t))
    return nz(x * ad(n, 0.003, sec * 0.7))


def v_chip(r, f, sec, p):
    n = n_(sec)
    steps = (1.0, 1.5 * p['stretch'] ** 0.1, 2.0)
    seg = max(n // 3, 1)
    fs = np.concatenate([np.full(seg, f * s) for s in steps] + [np.full(n, f * 2.0)])[:n]
    x = osc(fs, wave='pulse', duty=0.25)
    x = np.repeat(x[::3], 3)[:n]
    return nz(x * ad(n, 0.0004, sec * 0.6))


def v_rumble(r, f, sec, p):
    n = n_(sec)
    x = noise(r, sec, hi=260) * ad(n, 0.001, sec * 0.7)
    x = x + 0.8 * osc(sweep(f * 1.3, f * 0.55, sec, 0.5)) * ad(n, 0.001, sec * 0.6)
    return nz(x + 0.3 * noise(r, sec, 400, 1600) * ad(n, 0.0005, sec * 0.18))


def v_pluck(r, f, sec, p):
    n = n_(sec)
    N = max(int(SR / max(f, 90)), 8)
    y = np.zeros(n + N)
    y[:N] = filt(r.standard_normal(N), hi=3000 + 6000 * p['bright'], order=1)
    for k in range(N, n + N, N):
        prev = y[k - N:k]
        y[k:k + N] = (0.5 * (prev + np.roll(prev, 1)) * 0.992)[:len(y[k:k + N])]
    return nz(y[:n] * ad(n, 0.0003, sec * 0.8))


def v_boing(r, f, sec, p):
    n = n_(sec)
    t = np.arange(n) / SR
    fs = f * (1 + 0.5 * np.exp(-t * 14) * np.cos(2 * np.pi * (8 + 3 * p['stretch']) * t))
    return nz(np.sin(2 * np.pi * np.cumsum(fs) / SR) * ad(n, 0.0008, sec * 0.5))


def v_whip(r, f, sec, p):
    n = n_(sec)
    crack = noise(r, sec, 2500, 11000) * ad(n, 0.0003, 0.012)
    sw = osc(sweep(f * 4, f, sec, 0.35)) * ad(n, 0.0004, sec * 0.35)
    return nz(crack + 0.5 * sw)


def v_laser(r, f, sec, p):
    n = n_(sec)
    x = osc(sweep(f * 6, f * 0.8, sec, 0.4), wave='saw')
    return nz(filt(x, 500, 4000 + 6000 * p['bright']) * ad(n, 0.0006, sec * 0.5))


def v_air(r, f, sec, p):
    n = n_(sec)
    return nz(noise(r, sec, 900, 4500 + 3000 * p['bright']) * env_win(n, sec * 0.3, sec * 0.5))


def v_chime(r, f, sec, p):
    n = n_(sec)
    f = min(f * 2, 3200)
    ratios = hi_ok(f, sec, (1, 2, 3, 4.2 * p['stretch'], 5.4))
    return nz(sum(osc(f * q, sec) * ad(n, 0.0008, sec * (0.9 - 0.1 * i)) / (1 + 0.5 * i) for i, q in enumerate(ratios)))


def v_brass(r, f, sec, p):
    n = n_(sec)
    x = osc(f, sec, 'saw') + osc(f * 1.006, sec, 'saw') + 0.5 * osc(f * 2, sec, 'saw')
    return nz(filt(x, hi=min(f * 6, 7000), order=2) * env_win(n, 0.006, sec * 0.5) * ad(n, 0.001, sec * 0.7))


def v_bone(r, f, sec, p):
    n = n_(sec)
    out = np.zeros(n)
    for i, (q, g) in enumerate(((1.0, 1.0), (1.32, 0.8), (1.71, 0.6), (2.1, 0.45))):
        start = n_(i * sec * 0.13 * r.uniform(0.8, 1.2))
        d = min(0.05, sec * 0.5)
        tick = (osc(f * 1.5 * q, d) + 0.5 * osc(f * 3.7 * q * p['stretch'], d)) * ad(n_(d), 0.0003, d * 0.6)
        end = min(n, start + len(tick))
        out[start:end] += tick[:end - start] * g
    return nz(out)


def v_slap(r, f, sec, p):
    n = n_(sec)
    x = noise(r, sec, 800, 5500) * ad(n, 0.0004, 0.035)
    return nz(x + 0.7 * osc(sweep(f * 2, f, sec, 0.5)) * ad(n, 0.0006, sec * 0.45))


VOICES = {k[2:]: v for k, v in dict(globals()).items() if k.startswith('v_')}
PUNCHY = {'thump', 'metal', 'wood', 'glass', 'zap', 'buzz', 'crackle', 'bubble', 'chip', 'rumble', 'pluck', 'boing', 'whip', 'laser', 'chime', 'bone', 'slap', 'brass'}


ATTEMPT = {
    ('c_orehagora', 'dash'): 6,
    ('f01', 'dash'): 11,
    ('f03', 'dash'): 5,
    ('f03', 'swing_heavy'): 1,
    ('f03', 'swing_light'): 10,
    ('f03', 'swing_special'): 6,
    ('f04', 'dash'): 6,
    ('f04', 'swing_heavy'): 11,
    ('f04', 'swing_light'): 8,
    ('f04', 'swing_special'): 7,
    ('f04e', 'swing_heavy'): 1,
    ('f04e', 'swing_special'): 2,
    ('f06', 'swing_light'): 3,
    ('f07', 'swing_light'): 4,
    ('f11', 'hit_heavy'): 10,
    ('f13e', 'dash'): 2,
    ('f15', 'swing_light'): 7,
    ('f17', 'swing_light'): 5,
    ('f21', 'dash'): 3,
    ('f21e', 'swing_special'): 6,
    ('f22', 'dash'): 4,
    ('f25', 'dash'): 11,
    ('f28', 'dash'): 8,
    ('f28e', 'swing_special'): 5,
    ('f29', 'dash'): 8,
    ('f32', 'dash'): 10,
    ('f33', 'dash'): 7,
    ('f35', 'swing_special'): 1,
    ('f36', 'dash'): 3,
    ('f37', 'dash'): 1,
    ('f40', 'dash'): 4,
    ('f44', 'swing_heavy'): 9,
    ('f44', 'swing_light'): 7,
    ('f45', 'swing_heavy'): 5,
    ('f45', 'swing_light'): 7,
    ('f47', 'dash'): 2,
    ('f52', 'swing_light'): 4,
    ('f60', 'swing_light'): 4,
    ('f65', 'hit_heavy'): 11,
    ('f71', 'swing_special'): 4,
}


def params(row, attempt=0):
    fid, theme, main, accent, swing, root, bright, weight, shape = row
    r = seed('params', fid, 'try%d' % attempt) if attempt else seed('params', fid)
    return dict(fid=fid, theme=theme, main=main, accent=accent, swing=swing, root=root, bright=bright, weight=weight, shape=shape,
                stretch=float(r.uniform(0.92, 1.13)), tail=float(r.uniform(0.9, 1.08)), accent_ratio=float(r.choice([1.5, 2.0, 2.5, 3.0, 4.0])),
                click_lo=float(1000 + 3000 * bright * r.uniform(0.8, 1.2)), wave=str(r.choice(['sine', 'tri', 'saw'])),
                q=float(r.uniform(1.2, 7.0)), c_lo=float((200 + 1400 * bright) * r.uniform(0.55, 1.7)), c_hi=float((1200 + 5200 * bright) * r.uniform(0.6, 1.6)),
                accent_gain=float(r.uniform(0.35, 0.6)), dur_scale=float(r.uniform(0.62, 1.0)), skew=float(r.uniform(0.5, 1.8)), ch_start=float(r.uniform(0.04, 0.5)), wh_gain=float(r.uniform(0.25, 0.8)), ch_gain=float(r.uniform(0.6, 1.3)), sub=float(0.35 + 0.5 * weight))


def trim_fade(x, fade_out):
    nf = min(n_(fade_out), len(x) // 3)
    x[-nf:] *= np.linspace(1, 0, nf)
    nfi = n_(0.0005)
    x[:nfi] *= np.linspace(0, 1, nfi)
    return x


def finish(x, slot):
    _, _, peak, cap = SLOT[slot]
    x = filt(x, lo=40, order=2)
    x = x[:n_(cap - 0.002)].copy()
    x = x / np.abs(x).max()
    limit = 13.0 if slot.startswith('hit') else 15.0
    for drive in (0.01, 1.8, 3.0, 5.0, 8.0, 12.0):
        y = np.tanh(drive * x) / np.tanh(drive) if drive > 0.05 else x
        if -20 * np.log10(np.sqrt(np.mean(y ** 2)) + 1e-9) <= limit:
            break
    y = filt(y, lo=40, order=2)
    y = trim_fade(y, 0.004 if slot == 'hit_rapid' else 0.012 if slot.startswith('hit') else 0.02)
    return y / np.abs(y).max() * 10 ** (peak / 20)


def hit(p, kind, v):
    r = seed(p['fid'], 'hit', kind, v)
    base = {'hit_light': 0.14, 'hit_heavy': 0.30, 'hit_rapid': 0.062}[kind] * p['tail']
    semi = {'hit_light': 2, 'hit_heavy': -5, 'hit_rapid': 5}[kind]
    f = note(p['root'] + semi + (1.5 * v if kind == 'hit_heavy' else 0)) * jit(r, 0.05 + 0.02 * v)
    n = n_(base)
    out = np.zeros(n)
    tr = nz(click(r, 0.004, p['click_lo'] * jit(r, 0.2), p['click_lo'] * 3.5 + 3000, 0.0003))
    out[:len(tr)] += 0.8 * tr
    out += VOICES[p['main']](r, f, base, p)[:n]
    ratio = [p['accent_ratio'], 2.0 if p['accent_ratio'] != 2.0 else 3.0, 1.5 if p['accent_ratio'] != 1.5 else 2.5][v % 3]
    delay = n_(r.uniform(0.0, 0.006))
    ac = VOICES[p['accent']](r, f * ratio, base * 0.8, p)
    seg = out[delay:delay + len(ac)]
    seg += p['accent_gain'] * ac[:len(seg)]
    if kind == 'hit_heavy':
        sub = v_thump(r, f * 0.5, base * 0.8, p)
        out[:len(sub)] += p['sub'] * sub[:n]
    return finish(out, kind)


def swing_whoosh(r, p, sec, lo_scale=1.0, hi_scale=1.0):
    n = n_(sec)
    x = r.standard_normal(n)
    t = np.linspace(0, 1, n)
    lo, hi = p['c_lo'] * lo_scale, p['c_hi'] * hi_scale
    path = {'rise': lo * (hi / lo) ** t, 'fall': hi * (lo / hi) ** t, 'arc': lo * (hi / lo) ** np.sin(np.pi * t)}[p['shape']]
    x = svf(x, path, p['q'], 'bp')
    e = np.sin(np.pi * np.clip(t ** (p['skew']), 0, 1)) ** 1.3
    return x * e


def swing(p, kind, v):
    r = seed(p['fid'], 'swing', kind, v)
    sec = {'swing_light': 0.17, 'swing_heavy': 0.30, 'swing_special': 0.42}[kind] * p['tail'] * (0.7 + 0.3 * p['dur_scale'] if kind != 'swing_light' else p['dur_scale'])
    n = n_(sec)
    heavy = 0.7 if kind != 'swing_light' else 0.0
    wh = swing_whoosh(r, p, sec, lo_scale=(1 - 0.35 * heavy) * jit(r, 0.12), hi_scale=jit(r, 0.12))
    f0 = note(p['root'] - 12 * (0 if kind == 'swing_light' else 1 if kind == 'swing_heavy' else 0) + (v * 2))
    body = osc(sweep(f0 * 1.6, f0 * 0.75, sec, 0.8) if p['shape'] != 'rise' else sweep(f0 * 0.75, f0 * 1.6, sec, 0.8), wave=p['wave'])
    body = filt(body, hi=1800 + 2000 * p['bright']) * env_win(n, sec * 0.35, sec * 0.45)
    st = int(sec * p['ch_start'] * 0.6 * SR)
    ch = VOICES[p['swing']](r, f0 * 2 * jit(r, 0.04), sec * 0.7, p)
    ch = filt(ch, lo=200, hi=9000) * env_win(len(ch), 0.012, sec * 0.3)
    out = p['wh_gain'] * wh + 0.55 * body
    seg = out[st:st + len(ch)]
    seg += p['ch_gain'] * ch[:len(seg)]
    if kind == 'swing_special':
        t = np.arange(n) / SR
        rise = osc(sweep(f0 * 0.5, f0 * 3.2, sec, 1.4)) + 0.5 * osc(sweep(f0, f0 * 6.4, sec, 1.4))
        out += 0.4 * nz(rise) * env_win(n, sec * 0.5, sec * 0.1) * np.sin(np.pi * np.linspace(0, 1, n) ** 0.7)
        pop = VOICES[p['main']](r, note(p['root']), min(0.1, sec * 0.25), p)
        out[-len(pop) - n_(0.03):-n_(0.03)] += 0.5 * pop
    return finish(out, kind)


def dash(p, v):
    r = seed(p['fid'], 'dash', v)
    sec = 0.20 * p['tail'] * (0.6 + 0.4 * p['dur_scale'])
    n = n_(sec)
    t = np.linspace(0, 1, n)
    puff = svf(r.standard_normal(n), p['c_hi'] * (p['c_lo'] / p['c_hi']) ** t * 0.8, p['q'] * 0.7, 'bp') * (1 - np.exp(-t * 40)) * np.exp(-t * 4.0)
    thump = v_thump(r, note(p['root'] - 7), sec * 0.5, p)
    ch = VOICES[p['swing']](r, note(p['root'] + 5), sec * 0.5, p)
    out = p['wh_gain'] * 0.7 * nz(puff)
    out[:len(thump)] += 0.6 * thump
    seg = out[n_(0.02):n_(0.02) + len(ch)]
    seg += 0.8 * p['ch_gain'] * ch[:len(seg)]
    return finish(out, 'dash')


def render(p, slot, v):
    if slot.startswith('hit'):
        return hit(p, slot, v)
    if slot.startswith('swing'):
        return swing(p, slot, v)
    return dash(p, v)


def write_wav(path, x):
    import wave
    with wave.open(path, 'wb') as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(np.round(np.clip(x, -1, 1) * 32767).astype('<i2').tobytes())


def log(msg):
    with open(LOG, 'a', encoding='utf8') as f:
        f.write(msg + '\n')


def files_of(fid):
    out = []
    for slot, count, _, _ in SLOTS:
        for v in range(count):
            out.append((slot, v, '%s_%s_%d.wav' % (fid, slot, v + 1)))
    return out


def build(only=None):
    os.makedirs(OUTDIR, exist_ok=True)
    rows = [GENERIC] + FIGHTERS
    for row in rows:
        if only and row[0] not in only:
            continue
        gen = row[0] == 'generic'
        for slot, v, name in files_of(row[0]):
            if gen and not (slot in ('swing_light', 'swing_heavy', 'swing_special', 'dash') and v == 0 or slot == 'hit_rapid'):
                continue
            write_wav(os.path.join(OUTDIR, name), render(params(row, ATTEMPT.get((row[0], slot), 0)), slot, v))
        log('built ' + row[0])
    if not only:
        update_registry()


def registry_entries():
    ent = {}
    for row in [GENERIC] + FIGHTERS:
        fid = row[0]
        for slot, count, _, _ in SLOTS:
            if fid == 'generic':
                if slot in ('hit_light', 'hit_heavy'):
                    continue
                names = ['generic_%s_%d.wav' % (slot, v + 1) for v in range(count if slot == 'hit_rapid' else 1)]
                key = 'platform_fighter_' + slot
            else:
                names = ['%s_%s_%d.wav' % (fid, slot, v + 1) for v in range(count)]
                key = 'platform_fighter_%s_%s' % (fid, slot)
            ent[key] = {'files': [RESDIR + nm for nm in names]}
    return ent


def update_registry():
    text = open(REGISTRY, encoding='utf8').read()
    reg = json.loads(text)
    ent = registry_entries()
    added = sum(1 for k in ent if k not in reg)
    reg.update(ent)
    open(REGISTRY, 'w', encoding='utf8').write(json.dumps(reg, indent=2, ensure_ascii=False) + '\n')
    log('registry: %d added, %d total' % (added, len(reg)))


def all_files():
    out = []
    for row in [GENERIC] + FIGHTERS:
        fid = row[0]
        for slot, v, name in files_of(fid):
            p = os.path.join(OUTDIR, name)
            if os.path.exists(p):
                out.append((fid, slot, v + 1, name, p))
    return out


def measure(sim_thresh=0.10, close_thresh=0.085):
    rows = []
    prints = {}
    for fid, slot, v, name, p in all_files():
        s = M.stats(p)
        cap = SLOT[slot][3]
        peak = SLOT[slot][2]
        fails = []
        if s['clip_samples']:
            fails.append('clip')
        if abs(s['peak_dbfs'] - peak) > 1.0:
            fails.append('peak')
        if s['seconds'] > cap:
            fails.append('long')
        if s['bytes'] > FILE_BYTES_CAP:
            fails.append('bytes')
        if s['first'] > 0.01 or s['last'] > 0.01:
            fails.append('edge')
        if slot.startswith('hit') and s['attack_ms'] > 12:
            fails.append('attack')
        if slot.startswith('hit') and s['start_ms'] > 2:
            fails.append('lead')
        if abs(s['dc']) > 0.004:
            fails.append('dc')
        rows.append(dict(fighter=fid, slot=slot, variant=v, file=name, **s, fails=','.join(fails)))
        prints[name] = M.fingerprint(p)
    by_hash = {}
    for r in rows:
        by_hash.setdefault(r['sha256'], []).append(r['file'])
    for r in rows:
        if len(by_hash[r['sha256']]) > 1:
            r['fails'] = (r['fails'] + ',dup_hash').strip(',')
    by_slot = {}
    for r in rows:
        by_slot.setdefault(r['slot'], []).append(r)
    for slot, rs in by_slot.items():
        for r in rs:
            best, who = 9, ''
            for o in rs:
                if o['fighter'] == r['fighter']:
                    continue
                d = M.distance(prints[r['file']], prints[o['file']])
                if d < best:
                    best, who = d, o['file']
            r['nearest_other_fighter'] = who
            r['nearest_dist'] = round(best, 4)
            r['close'] = int(best < close_thresh)
            sib = [M.distance(prints[r['file']], prints[o['file']]) for o in rs if o['fighter'] == r['fighter'] and o is not r]
            r['variant_dist'] = round(min(sib), 4) if sib else ''
            if best < sim_thresh:
                r['fails'] = (r['fails'] + ',similar').strip(',')
    rows.sort(key=lambda r: (r['fighter'], [s[0] for s in SLOTS].index(r['slot']), r['variant']))
    keys = ['fighter', 'slot', 'variant', 'file', 'seconds', 'bytes', 'peak_dbfs', 'rms_dbfs', 'clip_samples', 'attack_ms', 'start_ms', 'first', 'last', 'dc',
            'sr', 'bits', 'channels', 'nearest_other_fighter', 'nearest_dist', 'close', 'variant_dist', 'sha256', 'fails']
    os.makedirs(WORK, exist_ok=True)
    with open(CSV, 'w', newline='', encoding='utf8') as f:
        w = csv.DictWriter(f, keys, extrasaction='ignore')
        w.writeheader()
        w.writerows(rows)
    return rows


def report(rows):
    byf = {}
    for r in rows:
        byf.setdefault(r['fighter'], []).append(r)
    tot = sum(r['bytes'] for r in rows)
    L = ['# Platform fighter combat sounds per fighter', '',
         'Generated by `python tools/platform_fighter_combat_sounds.py --measure` from the files on disk. Measurements: `work/fighter-feedback/audio-measurements.csv`. Checks per file: no clipping, peak within 1 dB of the slot level, length and size caps, first/last sample near zero, hit slots reach 50 percent of peak within 12 ms and start within 2 ms, no DC, no byte-identical file, nearest fingerprint of any other fighter in the same slot at distance 0.10 or more (fingerprint: 24 log-spectrum bands plus a 16-point envelope; files closer than 0.085 are counted as close in the table and listed in the CSV).', '',
         'Total new WAVs: %d, %.1f MB (cap %.0f MB). Ids per fighter: 7 (`platform_fighter_<fid>_<slot>`).' % (len(rows), tot / 1048576, TOTAL_BYTES_CAP / 1048576), '',
         '| fighter | theme | recipe (main / accent / swing voice, root MIDI, whoosh) | ids | files | peak dBFS | duration s | bytes | close to another fighter | checks |', '|---|---|---|---|---|---|---|---|---|---|']
    meta = {r[0]: r for r in [GENERIC] + FIGHTERS}
    for fid, rs in byf.items():
        m = meta[fid]
        fails = sorted({f for r in rs for f in r['fails'].split(',') if f})
        ids = 5 if fid == 'generic' else 7
        L.append('| %s | %s | %s / %s / %s, %d, %s | %d | %d | %.1f to %.1f | %.3f to %.3f | %d | %d | %s |' % (
            fid, m[1], m[2], m[3], m[4], m[5], m[8], ids, len(rs), min(r['peak_dbfs'] for r in rs), max(r['peak_dbfs'] for r in rs),
            min(r['seconds'] for r in rs), max(r['seconds'] for r in rs), sum(r['bytes'] for r in rs), sum(int(r.get('close', 0)) for r in rs), 'pass' if not fails else 'FAIL ' + ','.join(fails)))
    L += ['', '## Summary', '',
          '- Files %d, clipped samples %d, max peak %.2f dBFS, duration %.3f to %.3f s, largest file %d bytes, total %d bytes.' % (
              len(rows), sum(r['clip_samples'] for r in rows), max(r['peak_dbfs'] for r in rows), min(r['seconds'] for r in rows), max(r['seconds'] for r in rows), max(r['bytes'] for r in rows), tot),
          '- Byte-identical files: %d. Files with any fail flag: %d. Files whose nearest other-fighter fingerprint in the same slot is under 0.085 (close, review by ear): %d.' % (
              sum(1 for r in rows if 'dup_hash' in r['fails']), sum(1 for r in rows if r['fails']), sum(int(r.get('close', 0)) for r in rows)),
          '- Closest cross-fighter pairs: ' + '; '.join('%s ~ %s (%.3f)' % (r['file'], r['nearest_other_fighter'], r['nearest_dist']) for r in sorted(rows, key=lambda r: r['nearest_dist'])[:6]),
          '- Regenerate and re-measure: `python tools/platform_fighter_combat_sounds.py --measure` (measure only) or `--build` (rewrite WAVs and registry entries, then measure). Audit of the old mix: `python tools/platform_fighter_audio_audit.py`.']
    open(PER, 'w', encoding='utf8').write('\n'.join(L) + '\n')


def main():
    args = sys.argv[1:]
    if '--build' in args or '--only' in args:
        only = args[args.index('--only') + 1:] if '--only' in args else None
        build(only)
    rows = measure()
    report(rows)
    bad = [r for r in rows if r['fails']]
    print('files', len(rows), 'bytes', sum(r['bytes'] for r in rows), 'failing', len(bad))
    for r in bad[:40]:
        print(' ', r['file'], r['fails'], r['nearest_dist'], r['nearest_other_fighter'])
    return 0


if __name__ == '__main__':
    sys.exit(main())

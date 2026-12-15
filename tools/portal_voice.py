import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np, soundfile
import velvet_say as vs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'portal')
BRIEF = os.path.join(ROOT, 'library', 'build_plans', 'games', 'portal_brief.md')
VOICE = 'calm ai'
MAXS = 3.0
MAXSPEED = 1.25
PEAK = 0.8


def lines():
    out = {}
    for m in re.finditer(r'^\| (\d\d) \|[^|]*\|[^|]*\| (.+?) \|\s*$', open(BRIEF, encoding='utf-8').read().split('## 8. Voice lines')[1].split('## 9.')[0], re.M):
        out[int(m.group(1))] = m.group(2)
    assert sorted(out) == list(range(1, 61))
    return out


def squeeze(d, sr, keep=0.12):
    quiet = np.abs(d) < 0.02 * np.abs(d).max()
    keepmask = np.ones(len(d), bool)
    i = 0
    while i < len(d):
        if quiet[i]:
            j = i
            while j < len(d) and quiet[j]:
                j += 1
            if j - i > int(0.2 * sr):
                keepmask[i + int(keep * sr):j] = False
            i = j
        else:
            i += 1
    return d[keepmask]


def glitch(d, sr):
    tail = d[-int(0.07 * sr):].copy()
    rep = [tail * (0.9 - 0.2 * i) for i in range(3)]
    zap = np.random.RandomState(56).randn(int(0.12 * sr)) * np.linspace(0.5, 0, int(0.12 * sr))
    return np.concatenate([d, *rep, zap * 0.3])


def fit(path, glitch_tail=False):
    d, sr = soundfile.read(path)
    if d.ndim > 1:
        d = d.mean(1)
    idx = np.where(np.abs(d) > 0.02 * np.abs(d).max())[0]
    d = squeeze(d[max(idx[0] - int(0.01 * sr), 0):idx[-1] + int(0.03 * sr)], sr)
    if glitch_tail:
        d = glitch(d, sr)
    raw = len(d) / sr
    speed = 1.0
    if raw > MAXS - 0.02:
        speed = min(raw / (MAXS - 0.02), MAXSPEED)
        d = np.interp(np.linspace(0, len(d) - 1, int(len(d) / speed)), np.arange(len(d)), d)
    d = d / np.abs(d).max() * PEAK
    f = int(0.01 * sr)
    d[-f:] *= np.linspace(1, 0, f)
    d[:f] *= np.linspace(0, 1, f)
    soundfile.write(path, d, sr, subtype='PCM_16')
    return dict(raw=round(raw, 3), speed=round(speed, 3), sec=round(len(d) / sr, 3), sr=sr)


if __name__ == '__main__':
    force = '--force' in sys.argv
    L = lines()
    os.makedirs(OUT, exist_ok=True)
    v = vs.load()
    for n, t in L.items():
        p = os.path.join(OUT, 'portal_voice_%02d.wav' % n)
        if os.path.exists(p) and not force:
            continue
        spoken = t[:-2] if n == 56 else t
        vs.say(v, VOICE, spoken, p)
        print(n, t, fit(p, n == 56), flush=True)

import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np, soundfile
import velvet_say as vs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'puyo_puyo')
VOICE = 'cheerful robot'
LINES = {2: 'Fire!', 3: 'Ice storn!', 4: 'Dee-a-cule!', 5: 'Brain dunbed!', 6: 'Joo-gen!', 7: 'Bayo-an!'}
MAXS = 0.6

def fit(path):
    d, sr = soundfile.read(path)
    if d.ndim > 1: d = d.mean(1)
    idx = np.where(np.abs(d) > 0.02 * np.abs(d).max())[0]
    d = d[max(idx[0] - int(0.005 * sr), 0):idx[-1] + int(0.01 * sr)]
    raw = len(d) / sr
    if raw > MAXS - 0.03:
        k = (MAXS - 0.03) / raw
        d = np.interp(np.linspace(0, len(d) - 1, int(len(d) * k)), np.arange(len(d)), d)
    d = d / np.abs(d).max() * 0.89
    f = int(0.01 * sr); d[-f:] *= np.linspace(1, 0, f)
    soundfile.write(path, d, sr, subtype='PCM_16')
    return raw, len(d) / sr

if __name__ == '__main__':
    v = vs.load()
    for n, t in LINES.items():
        p = os.path.join(OUT, 'puyo_puyo_voice_%d.wav' % n)
        vs.say(v, VOICE, t, p)
        print(n, t, fit(p), flush=True)

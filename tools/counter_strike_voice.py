import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np, soundfile
import velvet_say as vs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'assets', 'sounds', 'counter_strike')
ANNOUNCE = {'round_begins': 'Round begins.', 'bomb_down': 'The bomb is down.', 'bomb_defused': 'Bomb defused.', 'attackers_win': 'Attackers win the round.',
            'defenders_win': 'Defenders win the round.', 'last_round': 'Last round of the half.', 'match_point': 'Match point.'}
CALLS = {'enemy': 'Enemy spotted.', 'enemies': 'Enemies spotted.', 'device': 'Bomb dropped.', 'planted': 'Bomb planted.', 'low': "I'm hurt.", 'last': 'Last one standing.'}
JOBS = [('counter_strike_announce_' + k, 'pilot radio', t, True) for k, t in ANNOUNCE.items()]
for k, t in CALLS.items():
    JOBS += [('counter_strike_voice_call_%s_a' % k, 'soldier', t, False), ('counter_strike_voice_call_%s_b' % k, 'hero', t, False)]

def band(d, sr, lo, hi):
    X = np.fft.rfft(d); f = np.fft.rfftfreq(len(d), 1 / sr)
    return np.fft.irfft(X / (1 + (lo / np.maximum(f, 1e-9)) ** 4) / (1 + (f / hi) ** 4), len(d))

def fit(path, radio):
    d, sr = soundfile.read(path)
    if d.ndim > 1: d = d.mean(1)
    idx = np.where(np.abs(d) > 0.02 * np.abs(d).max())[0]
    d = d[max(idx[0] - int(0.01 * sr), 0):idx[-1] + int(0.05 * sr)]
    if radio:
        d = band(d, sr, 350, 3200); d = np.tanh(2.2 * d / np.abs(d).max()) + 0.01 * np.random.RandomState(9).randn(len(d))
    d = d / np.abs(d).max() * 0.85
    f = int(0.02 * sr); d[-f:] *= np.linspace(1, 0, f)
    soundfile.write(path, d, sr, subtype='PCM_16')
    return len(d) / sr, int((np.abs(d) >= 1).sum())

if __name__ == '__main__':
    v = vs.load()
    for name, voice, text, radio in JOBS:
        p = os.path.join(OUT, name + '.wav')
        vs.say(v, voice, text, p)
        print(name, voice, text, fit(p, radio), flush=True)

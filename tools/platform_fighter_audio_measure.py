#!/usr/bin/env python3
import hashlib, json, os, struct, wave
import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
AUDIO = os.path.join(ROOT, 'assets', 'games', 'smash_bros_ultimate', 'audio')
BANDS = np.geomspace(80, 16000, 25)


def res(path):
    return os.path.join(ROOT, path[len('res://'):]) if path.startswith('res://') else path


def read_wav(path):
    with wave.open(path, 'rb') as w:
        ch, sw, sr, n = w.getnchannels(), w.getsampwidth(), w.getframerate(), w.getnframes()
        raw = w.readframes(n)
    x = np.frombuffer(raw, dtype='<i2').astype(np.float64) / 32768.0 if sw == 2 else np.zeros(n)
    if ch > 1:
        x = x.reshape(-1, ch).mean(axis=1)
    return x, sr, ch, sw


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        h.update(f.read())
    return h.hexdigest()


def db(v):
    return 20 * np.log10(max(v, 1e-9))


def stats(path):
    x, sr, ch, sw = read_wav(path)
    pk = float(np.abs(x).max()) if len(x) else 0.0
    rms = float(np.sqrt(np.mean(x ** 2))) if len(x) else 0.0
    ints = np.round(np.abs(x) * 32768)
    thresh = np.nonzero(np.abs(x) >= 0.1 * pk)[0] if pk else np.array([0])
    t10 = np.nonzero(np.abs(x) >= 0.5 * pk)[0] if pk else np.array([0])
    return dict(
        sr=sr, channels=ch, bits=sw * 8, frames=len(x), seconds=round(len(x) / sr, 4), bytes=os.path.getsize(path),
        peak_dbfs=round(db(pk), 2), rms_dbfs=round(db(rms), 2),
        clip_samples=int(np.sum(ints >= 32767)), dc=round(float(x.mean()), 5) if len(x) else 0.0,
        first=round(float(abs(x[0])), 5) if len(x) else 0.0, last=round(float(abs(x[-1])), 5) if len(x) else 0.0,
        attack_ms=round(1000 * float(t10[0]) / sr, 2), start_ms=round(1000 * float(thresh[0]) / sr, 2),
        sha256=sha256(path),
    )


def fingerprint(path):
    x, sr, _, _ = read_wav(path)
    n = max(len(x), 2048)
    seg = np.zeros(n)
    seg[:len(x)] = x
    spec = np.abs(np.fft.rfft(seg * np.hanning(n))) ** 2
    f = np.fft.rfftfreq(n, 1 / sr)
    bands = []
    for lo, hi in zip(BANDS[:-1], BANDS[1:]):
        m = (f >= lo) & (f < hi)
        bands.append(np.log10(spec[m].sum() + 1e-12) if m.any() else -12.0)
    bands = np.array(bands)
    bands -= bands.mean()
    env_n = 16
    idx = np.linspace(0, len(x), env_n + 1).astype(int)
    env = np.array([np.sqrt(np.mean(x[a:b] ** 2)) if b > a else 0 for a, b in zip(idx[:-1], idx[1:])])
    env = 20 * np.log10(env / (env.max() + 1e-12) + 1e-4) / 20
    return np.concatenate([bands / 3.0, env])


def distance(a, b):
    return float(np.sqrt(np.mean((a - b) ** 2)))

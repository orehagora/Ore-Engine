"""Read-only verification of the installed cue bank and approved timing inputs."""

import hashlib
import json
import math
from pathlib import Path
import wave

import numpy as np


ROOT = Path(__file__).resolve().parent
REPO = ROOT.parents[3]
RATE = 48000


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def band_rms(samples):
    spectrum = np.fft.rfft(samples)
    frequency = np.fft.rfftfreq(len(samples), 1 / RATE)
    spectrum[(frequency < 1200) | (frequency > 2400)] = 0
    filtered = np.fft.irfft(spectrum, n=len(samples))
    return np.sqrt(np.mean(filtered**2))


def main():
    cues = read_json(ROOT / "sounds.json")
    sources = read_json(ROOT / "sources.json")["files"]
    global_cues = read_json(REPO / "assets/sounds/sounds.json")
    assert not (cues.keys() & global_cues.keys())
    assert all(cue.startswith("doomer_") for cue in cues)
    decoded = {}
    strongest = 0
    for entry in cues.values():
        assert len(entry["files"]) == len(entry["seconds"]) > 0
        for uri, duration in zip(entry["files"], entry["seconds"]):
            assert uri.startswith("res://")
            path = REPO / uri.removeprefix("res://")
            assert path.parent == ROOT and path.name not in decoded
            proof = sources[path.name]
            assert hashlib.sha256(path.read_bytes()).hexdigest() == proof["sha256"]
            with wave.open(str(path), "rb") as wav:
                assert (wav.getnchannels(), wav.getsampwidth(), wav.getframerate()) == (1, 2, RATE)
                assert wav.getcomptype() == "NONE"
                assert wav.getnframes() == proof["frames"] == round(RATE * duration)
                pcm = np.frombuffer(wav.readframes(wav.getnframes()), dtype="<i2")
            peak = np.max(np.abs(pcm.astype(float))) / 32768
            assert 0 < peak < 1 and abs(20 * math.log10(peak) - proof["sample_peak_target_dbfs"]) < .01
            assert pcm[0] == pcm[-1] == 0
            if not entry["loop"]:
                assert np.flatnonzero(pcm)[0] < RATE / 100
            decoded[path.name] = pcm.astype(float) / 32768
            strongest = max(strongest, peak)
    assert decoded.keys() == sources.keys() == {p.name for p in ROOT.glob("*.wav")}
    assert len({v["sha256"] for v in sources.values()}) == len(sources)
    print(f"{len(cues)} cue IDs, {len(decoded)} unique PCM WAVs, strongest sample {20 * math.log10(strongest):.2f} dBFS")
    for surface in ("grate", "masonry"):
        assert len(cues[f"doomer_step_{surface}"]["files"]) == 3
        assert len(cues[f"doomer_land_{surface}"]["files"]) == 2

    nail = decoded["nail.wav"]
    period = 6 * RATE // 60
    assert len(nail) == 4080 < period
    print(f"Nail: {len(nail)} samples, {period - len(nail)} spare samples between 6-tick muzzle events")
    assert len(decoded["mag_in.wav"]) <= (38 - 32) * RATE // 60
    assert len(decoded["mag_seat.wav"]) <= (48 - 38) * RATE // 60
    for cue in ("fall", "death"):
        assert len(decoded[cue + ".wav"]) <= 8 * RATE / 60

    brief = read_json(REPO / "work/cinder-split/sentinel-character-brief-v4.json")
    shortest = RATE * 10
    warning_lengths = set()
    for placement, instance in brief["placement"]["instances"].items():
        ticks = instance["schedule"]
        acquire, lock, release = (ticks[name] for name in ("acquire", "lock", "release"))
        assert acquire == 15 and release - lock == 12
        for extra in (0, brief["animation"]["assist"]["windup_extra_ticks"]):
            windup = release - acquire + extra
            warning_lengths.add(windup)
            size = len(decoded[f"warning_{windup}.wav"])
            assert size == windup * RATE // 60
            shortest = min(shortest, size)
        print(f"{placement}: acquire/lock/release {acquire}/{lock}/{release}, assisted {acquire}/{lock+18}/{release+18}")
    assert warning_lengths == {36, 42, 48, 54, 60, 66, 72}
    assert len(decoded["lock.wav"]) < 12 * RATE // 60
    # Worst spatial loss budget is 9 dB including mono fold-down. Centered shots are ducked 6 dB.
    shot_train = np.tile(np.pad(nail, (0, period - len(nail))), shortest // period)
    warning = decoded["warning_36.wav"]
    margin = 20 * math.log10(band_rms(warning) / band_rms(shot_train)) - 9 + 6
    assert margin >= 6
    print(f"Shortest warning vs six-shot train, mono 1.2–2.4 kHz RMS margin: {margin:.2f} dB at maximum assumed loss")


if __name__ == "__main__":
    main()

"""Render original Floodworks PCM assets and a staged Ore sound registry delta."""

import json
import wave
from pathlib import Path

import numpy as np


ROOT = Path(__file__).resolve().parents[1]
ASSETS = ROOT / "assets/games/hollow_knight"
OUT = ASSETS / "audio"
STAGE = ROOT / "work/hollow_knight/assets_stage"
RATE = 24000
RNG = np.random.default_rng(271017)


def time(seconds):
    return np.arange(round(seconds * RATE)) / RATE


def note(freq, seconds, decay, partials=(1, .3, .1), attack=.006, sweep=0):
    t = time(seconds)
    cycles = t * (freq + sweep * t / seconds / 2) * np.pi * 2
    signal = sum(strength * np.sin(cycles * harmonic)
                 for harmonic, strength in enumerate(partials, 1))
    return signal * np.minimum(t / attack, 1) * np.exp(-t / decay)


def grit(seconds, low, high, decay=None):
    t = time(seconds)
    noise = RNG.normal(0, 1, len(t))
    freqs = np.fft.rfftfreq(len(t), 1 / RATE)
    focus = np.exp(-.5 * ((freqs - (low + high) / 2) / ((high - low) / 2)) ** 2)
    noise = np.fft.irfft(np.fft.rfft(noise) * focus, n=len(t))
    if decay:
        noise *= np.minimum(t / .004, 1) * np.exp(-t / decay)
    return noise


def mix(length, *events, wrap=False):
    result = np.zeros(round(length * RATE))
    for start, gain, tone in events:
        begin = round(start * RATE)
        end = min(begin + len(tone), len(result))
        result[begin:end] += tone[:end - begin] * gain
        if wrap and len(tone) > end - begin:
            remaining = tone[end - begin:]
            result[:len(remaining)] += remaining * gain
    return result


def brass(freq, seconds=.36):
    return note(freq, seconds, .124, (1, .24, .17, .3, .06, .12), .003)


def glass(freq, seconds=.62):
    return note(freq, seconds, .21, (1, .12, .09, .04, .13), .03)


def detent(freq):
    return mix(.18, (0, .67, brass(freq, .18)), (.004, .25, grit(.12, 1150, 3600, .025)))


def step(material, step_index):
    low, high, freq = {
        "stone": (150, 2100, 113), "metal": (540, 3650, 523), "glass": (1400, 4000, 888),
        "soil": (240, 1050, 90), "water": (880, 2450, 213), "cloth": (600, 2000, 79),
        "ceramic": (900, 3680, 700),
    }[material]
    scale = (1.0, .84, 1.11)[step_index]
    return mix(.15, (0, .45, grit(.15, low, high, .036)),
               (.008, .42, note(freq * scale, .13, .045, (1, .17), sweep=-20)))


def effects():
    ready = mix(.67, (0, .63, brass(392)), (.135, .47, glass(587)))
    alarm = mix(.91, (0, .6, note(510, .21, .14, sweep=-95)),
                (.18, .65, note(440, .22, .13, sweep=-112)),
                (.47, .6, note(510, .21, .14, sweep=-95)),
                (.65, .65, note(440, .22, .13, sweep=-112)))
    cues = {
        "ready": ready, "alarm": alarm,
        "jump": mix(.24, (0, .38, grit(.24, 1000, 2600, .087)),
                    (.035, .32, note(194, .2, .085, sweep=101))),
        "land": step("stone", 0),
        "crank": mix(.28, (0, .43, grit(.26, 460, 3120, .062)),
                     (.04, .4, note(275, .23, .073, sweep=-92))),
        "impact": mix(.23, (0, .7, detent(312)), (.012, .55, note(115, .17, .053, sweep=-51))),
        "line": mix(.31, (0, .6, detent(720)), (.027, .53, note(245, .28, .09, sweep=420))),
        "clamp": mix(.28, (0, .57, detent(650)), (.05, .59, detent(286))),
        "sail": mix(.51, (0, .47, grit(.49, 340, 2300, .16)),
                    (.08, .24, note(352, .40, .21, (1, .07), attack=.096, sweep=46))),
        "boots": mix(.34, (0, .6, step("water", 1)), (.14, .34, grit(.19, 600, 1700, .055))),
        "fork": mix(.31, (0, .58, detent(544)), (.101, .55, detent(792))),
        "reject": mix(.18, (0, .47, note(160, .17, .038, (1, .19), sweep=-35))),
        "menu": mix(1.18, (0, .5, brass(293)), (.12, .55, glass(440)),
                    (.40, .32, glass(587)), (.55, .21, brass(392, .51))),
    }
    for index, stage in enumerate("abc", 1):
        cues[f"release_{stage}"] = mix(1.54, *[(j * .26, .64, brass(392 + 96 * index, .59))
                                              for j in range(index)],
                                       (.63, .39, grit(.85, 83, 950, .27)))
    for material in ("stone", "metal", "glass", "soil", "water", "cloth", "ceramic"):
        for index in range(3):
            cues[f"step_{material}_{index + 1}"] = step(material, index)
    return cues


REGIONS = (
    (84, 50, 1, 410), (84, 45, 2, 520), (104, 48, 3, 245), (104, 51, 3, 620),
    (104, 46, 1, 420), (72, 54, 1, 450), (72, 47, 2, 595), (72, 52, 2, 305),
    (72, 50, 3, 520), (92, 46, 2, 580), (92, 49, 1, 230), (92, 47, 2, 385),
    (92, 43, 3, 540), (116, 48, 2, 275), (116, 45, 3, 640), (116, 42, 1, 290),
    (68, 50, 1, 685), (68, 55, 3, 510), (68, 52, 2, 375),
)


def score(bpm, root, contour, color):
    beat = 60 / bpm
    length = beat * 16
    low = 440 * 2 ** ((root - 69) / 12)
    notes = (0, 7, 3, 7, 10, 3, 12, 7) if contour == 1 else (7, 2, 10, 0, 14, 5, 12, 3)
    parts = ((1, .12, .05), (1, .23, .12), (1, .11, .36))[contour - 1]
    events = [(i * beat * 2, .18, note(2 * low * 2 ** (offset / 12),
                                       beat * 2.7, .55, parts, .052))
              for i, offset in enumerate(notes)]
    for i, bass in enumerate((low, low * 2 ** (3 / 12), low, low * 2 ** (-2 / 12))):
        events.append((i * beat * 4, .10, note(bass, beat * 3.8, 1.13, parts, .208)))
    for when in (0, 4.5, 8, 12.5):
        events.append((when * beat, .055, brass(color, .30)))
    track = mix(length, *events, wrap=True)
    t = time(length)
    air = grit(length, color * .40, color * 1.7)
    # Crossfade the circular noise seam while retaining the region's airflow pulse.
    envelope = np.minimum(1, np.minimum(t, t[-1] - t) / .24)
    track += air * envelope * (.047 + .021 * np.sin(4 * np.pi * t / length))
    return track


def write(path, signal):
    gain = min(1, .82 / np.max(np.abs(signal)))
    samples = np.round(signal * gain * 32767).astype("<i2")
    with wave.open(str(path), "wb") as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(RATE)
        out.writeframes(samples.tobytes())


def entry(path, loop):
    with wave.open(str(path), "rb") as audio:
        assert audio.getsampwidth() == 2
        duration = audio.getnframes() / audio.getframerate()
        samples = np.frombuffer(audio.readframes(audio.getnframes()), dtype="<i2").astype(np.int32)
    assert 0 < np.max(np.abs(samples)) < 32767, path
    return {"files": [f"res://{path.relative_to(ROOT).as_posix()}"],
            "seconds": [round(duration, 6)], "loop": loop, "use": "Floodworks campaign"}


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    STAGE.mkdir(parents=True, exist_ok=True)
    registry = {}
    for name, signal in effects().items():
        path = OUT / f"{name}.wav"
        write(path, signal)
        registry[f"floodworks_{name}"] = entry(path, False)
    for index, arrangement in enumerate(REGIONS, 1):
        name = f"district_{index:02}" if index <= 17 else ("ending_east" if index == 18 else "ending_west")
        path = OUT / f"{name}.wav"
        write(path, score(*arrangement))
        registry[f"floodworks_{name}"] = entry(path, True)
    for path in sorted((ASSETS / "voice").glob("V*.wav")):
        registry[f"floodworks_{path.stem}"] = entry(path, False)
    registry_text = json.dumps(registry, indent=2) + "\n"
    (OUT / "sounds.json").write_text(registry_text, encoding="utf-8")
    (STAGE / "sound_registry_delta.json").write_text(registry_text, encoding="utf-8")


if __name__ == "__main__":
    main()

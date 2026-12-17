"""Render the original foundry score and effects with NumPy and PCM WAV output."""

import hashlib
import json
from pathlib import Path
import wave

import numpy as np


RATE = 48000
ROOT = Path(__file__).resolve().parent
PREFIX = "res://assets/games/doomer_shooter/audio/"
CATALOG = {}
SOURCES = {}


def clock(seconds):
    return np.arange(round(seconds * RATE)) / RATE


def sweep(t, start, end):
    return np.sin(2 * np.pi * (start * t + (end - start) * t**2 / (2 * len(t) / RATE)))


def noise(t, seed, smooth=1):
    samples = np.random.default_rng(seed).standard_normal(len(t))
    return np.convolve(samples, np.ones(smooth) / smooth, mode="same")


def strike(t, at, hz, decay, seed, grit=.45, smooth=4):
    age = np.maximum(t - at, 0)
    ring = .6 * sweep(age, hz, hz * .75) + .22 * np.sin(2 * np.pi * hz * 1.61 * age)
    attack = np.minimum(age / .001, 1)
    return attack * (ring + grit * noise(t, seed, smooth)) * np.exp(-age / decay)


def export(cue, tracks, peak_db, loop=False):
    files, seconds = [], []
    for name, signal in tracks:
        signal = signal.copy()
        fade = min(len(signal) // 4, round(.005 * RATE))
        signal[:fade] *= np.linspace(0, 1, fade)
        signal[-fade:] *= np.linspace(1, 0, fade)
        signal *= 10 ** (peak_db / 20) / np.max(np.abs(signal))
        data = np.rint(signal * 32767).astype("<i2")
        path = ROOT / (name + ".wav")
        with wave.open(str(path), "wb") as wav:
            wav.setparams((1, 2, RATE, len(data), "NONE", "not compressed"))
            wav.writeframes(data.tobytes())
        files.append(PREFIX + path.name)
        seconds.append(len(data) / RATE)
        SOURCES[path.name] = {
            "sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
            "frames": len(data), "sample_peak_target_dbfs": peak_db,
        }
    CATALOG["doomer_" + cue] = {"files": files, "seconds": seconds, "loop": loop}


def mechanical(cue, duration, peak, layers):
    t = clock(duration)
    signal = sum(strike(t, *layer) for layer in layers)
    export(cue, [(cue, signal)], peak)


def weapon_and_impacts():
    t = clock(.085)
    shot = .30 * strike(t, 0, 350, .018, 17, .6, 4)
    shot += noise(t, 18, 12) * np.exp(-t / .005)
    shot += .09 * np.sin(2 * np.pi * 760 * t) * np.exp(-t / .024)
    export("nail", [("nail", shot)], -7)
    mechanical("dry", .039, -21, [(0, 580, .005, 19)])
    mechanical("closed_action", .048, -25, [(0, 402, .008, 20)])
    mechanical("reload", .078, -22, [(0, 245, .015, 21)])
    mechanical("mag_out", .105, -16, [(0, 740, .009, 22), (.028, 310, .016, 23)])
    mechanical("mag_in", .087, -14, [(0, 367, .013, 24), (.020, 540, .007, 25)])
    mechanical("mag_seat", .117, -9, [(0, 290, .019, 26), (.014, 620, .018, 27)])
    mechanical("armor", .096, -13, [(0, 1160, .009, 28), (.010, 670, .026, 29)])
    mechanical("impact_grate", .108, -16, [(0, 707, .020, 30), (.009, 395, .024, 31)])
    mechanical("impact", .070, -17, [(0, 185, .014, 32, 1.25, 5)])
    mechanical("hit", .089, -11, [(0, 865, .015, 33, .65), (.008, 490, .017, 34)])
    mechanical("shutdown", .274, -7, [(0, 150, .031, 35), (.059, 333, .063, 36)])
    mechanical("sentry_fire", .143, -7, [(0, 210, .032, 37, 1.25, 5), (.009, 940, .019, 38)])
    mechanical("player_hit", .112, -9, [(0, 168, .023, 39, 1.5, 8), (.012, 395, .012, 40)])
    mechanical("death", .133, -9, [(0, 110, .042, 41), (.053, 208, .018, 42)])
    mechanical("fall", .133, -8, [(0, 128, .029, 43, .6, 12), (.026, 235, .032, 44)])


def warning():
    # The render spans acquisition to the release boundary. Lock is a separate event.
    for ticks in (36, 42, 48, 54, 60, 66, 72):
        t = clock(ticks / 60)
        progress = t * 60 / ticks
        motor = sweep(t, 1240, 2290) * (.38 + .28 * progress)
        texture = .075 * sweep(t, 1270, 2330) + .055 * sweep(t, 210, 435)
        signal = motor + texture + .56 * strike(t, 0, 485, .021, 52, .85)
        signal *= np.minimum((1 - progress) * 35, 1)
        export(f"warning_{ticks}", [(f"warning_{ticks}", signal)], -6)
    mechanical("lock", .102, -8, [(0, 2180, .026, 52, .20), (.022, 1530, .018, 53, .15)])


def movement():
    mechanical("jump", .086, -20, [(0, 282, .019, 54), (.019, 450, .008, 55)])
    for surface, base, sustain in (("grate", 370, .023), ("masonry", 135, .012)):
        for action, count, duration, peak in (("step", 3, .105, -23), ("land", 2, .152, -15)):
            t = clock(duration)
            tracks = []
            for i in range(count):
                seed = 100 + i + base + count * 10
                signal = strike(t, 0, base * (1 + .08 * i), sustain, seed, 1, 7)
                signal += .45 * strike(t, .021 + .004 * i, base * .68, sustain, seed + 5)
                tracks.append((f"{action}_{surface}_{i + 1}", signal))
            export(f"{action}_{surface}", tracks, peak)


MOTIF = (110.0, 130.813, 146.832, 130.813)


def music(cue, bpm, bars, notes, peak, loop):
    beat = 60 / bpm
    t = clock(4 * bars * beat if loop else (notes[-1][0] + notes[-1][2] + .08) * beat)
    signal = np.zeros(len(t))
    for onset, note, beats, amplitude in notes:
        age = t - onset * beat
        window = np.clip(age / .012, 0, 1) * np.clip((beats * beat - age) / .080, 0, 1)
        hz = MOTIF[note]
        voice = .74 * np.sin(2 * np.pi * hz * age) + .18 * np.sin(4 * np.pi * hz * age)
        signal += amplitude * window * voice * np.exp(-np.maximum(age, 0) / .75)
    export(cue, [(cue, signal)], peak, loop)


def stage_and_interface():
    notes = [(0, 0, 1.2, 1), (1.5, 1, .8, .63), (3, 2, .82, .8),
             (4, 0, 1.5, .87), (6, 3, 1.12, .66), (7.25, 0, .55, .45)]
    music("title_bed", 84, 2, notes, -19, True)
    music("play_bed", 108, 2, notes + [(2.5, 0, .31, .36), (5.5, 0, .32, .41)], -24, True)
    music("pause_bed", 84, 2, [notes[i] for i in (0, 2, 3, 5)], -32, True)
    music("entry", 108, 0, [(0, 0, .24, .67), (.25, 1, .28, 1)], -17, False)
    music("gate_accent", 108, 0, [(0, 2, .36, 1), (.38, 3, .28, .68)], -17, False)
    music("finish", 84, 0, [(0, 2, .32, 1), (.36, 3, .32, .7), (.73, 0, .80, 1)], -13, False)
    mechanical("confirm", .110, -14, [(0, 340, .017, 55), (.034, 610, .019, 56)])
    mechanical("pause", .076, -19, [(0, 440, .014, 57), (.019, 224, .012, 58)])
    mechanical("resume", .086, -18, [(0, 240, .014, 59), (.022, 470, .019, 60)])
    mechanical("gate_commit", .317, -10, [(0, 294, .011, 61, .5), (.017, 106, .056, 62, 2.1, 6)])
    CATALOG["doomer_gate"] = CATALOG.pop("doomer_gate_commit")
    t = clock(4)
    for cue, hz, peak, partial, seed in (("extractor", 55, -27, .22, 65), ("deck", 42, -30, .12, 66),
                                          ("gate_hum", 87, -24, .31, 67), ("vent", 125, -29, .06, 68)):
        base = .55 * np.sin(2 * np.pi * hz * t) + partial * np.sin(2 * np.pi * hz * 2 * t)
        grit = noise(t, seed, 52 if cue != "vent" else 8)
        signal = (base * (.07 if cue == "vent" else 1) + grit) * (.88 + .12 * np.cos(2 * np.pi * .5 * t))
        export(cue, [(cue, signal)], peak, True)
    t = clock(4)
    signal = sum(strike(t, at, hz, .014, seed, .28) for at, hz, seed in
                 ((.21, 320, 71), (.685, 495, 72), (1.8, 360, 73), (2.47, 230, 74), (3.78, 410, 75)))
    export("furnace", [("furnace", signal)], -29, True)


def main():
    weapon_and_impacts()
    warning()
    movement()
    stage_and_interface()
    for name, data in (("sounds.json", CATALOG), ("sources.json", {
        "origin": "Original deterministic synthesis for run 99721-185446. No imported recordings or samples.",
        "generator": "render_audio.py", "encoding": "48000 Hz, signed 16-bit little-endian mono PCM",
        "files": SOURCES,
    })):
        (ROOT / name).write_text(json.dumps(data, indent=2, sort_keys=True) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()

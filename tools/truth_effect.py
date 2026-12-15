"""Apply a reusable bright, layered supernatural effect to a user's WAV.

This is ordinary signal processing on the input voice, not a voice model or an
actor imitation. Requires NumPy, SciPy, and the bundled Praat-Parselmouth for
the default PSOLA backend. Supports PCM16/24/32 WAV input and
always writes stereo PCM16 WAV output. No FFmpeg, network, or external apps.

CLI: python truth_effect.py INPUT.wav OUTPUT.wav --preset preset.json
API: apply_truth_effect(input_wav, output_wav, preset=None) -> dict
The CLI prints one JSON object of measured output properties to stdout.
"""
from __future__ import annotations

import argparse
import json
import math
from pathlib import Path
import sys
import wave

import numpy as np
from scipy import ndimage, signal


def read_pcm_wav(path):
    with wave.open(str(path), "rb") as f:
        channels, width, sr = f.getnchannels(), f.getsampwidth(), f.getframerate()
        raw = f.readframes(f.getnframes())
    if width == 2:
        x = np.frombuffer(raw, "<i2").astype(np.float64) / 32768.0
    elif width == 3:
        b = np.frombuffer(raw, np.uint8).reshape(-1, 3).astype(np.int32)
        value = b[:, 0] | (b[:, 1] << 8) | (b[:, 2] << 16)
        value = (value ^ 0x800000) - 0x800000
        x = value.astype(np.float64) / 8388608.0
    elif width == 4:
        x = np.frombuffer(raw, "<i4").astype(np.float64) / 2147483648.0
    else:
        raise ValueError(f"Expected PCM16/24/32 WAV, got {width * 8}-bit samples")
    x = x.reshape(-1, channels)
    if len(x) < max(128, sr // 20):
        raise ValueError("Input audio must be at least 50 milliseconds long")
    if not np.isfinite(x).all():
        raise ValueError("Input contains invalid samples")
    return sr, x


def estimate_f0(x, sr):
    """Approximate median spoken pitch; used only to choose the effect amount."""
    gcd = math.gcd(int(sr), 8000)
    y = signal.resample_poly(x, 8000 // gcd, int(sr) // gcd)
    y = signal.sosfiltfilt(signal.butter(3, [65, 1100], btype="bandpass", fs=8000, output="sos"), y)
    frame, hop = 640, 160
    result = []
    floor = max(0.0025, float(np.sqrt(np.mean(y * y))) * 0.22)
    for start in range(0, len(y) - frame, hop):
        z = y[start:start + frame]
        if np.sqrt(np.mean(z * z)) < floor:
            continue
        z = z - z.mean()
        ac = signal.correlate(z, z, method="fft")[frame - 1:]
        ac = ac / np.arange(frame, 0, -1)
        ac /= max(float(ac[0]), 1e-20)
        lo, hi = 16, 124
        peaks, _ = signal.find_peaks(ac[lo:hi])
        peaks += lo
        if len(peaks) == 0:
            continue
        maximum = max(float(np.max(ac[peaks])), 0.65)
        good = peaks[ac[peaks] >= max(0.65, 0.90 * maximum)]
        if len(good) == 0:
            continue
        lag = int(good[0])
        denom = ac[lag - 1] - 2 * ac[lag] + ac[lag + 1]
        delta = 0.5 * (ac[lag - 1] - ac[lag + 1]) / denom if abs(denom) > 1e-12 else 0
        result.append(8000 / (lag + delta))
    return float(np.median(result)) if len(result) >= 10 else None


def _stft(x, sr, nfft=2048, hop=256):
    return signal.stft(x, fs=sr, window="hann", nperseg=nfft, noverlap=nfft-hop, boundary="zeros", padded=True)[2]


def _istft(z, sr, nfft=2048, hop=256):
    return signal.istft(z, fs=sr, window="hann", nperseg=nfft, noverlap=nfft-hop, boundary=True)[1]


def _match_length(x, length):
    return np.pad(x[:length], (0, max(0, length-len(x))))


def pitch_and_formants_phase_vocoder(x, sr, semitones, formant_ratio=1.0):
    """Phase-vocoder pitch shift with bounded spectral-envelope formant shaping."""
    nfft, hop = (2048, 256) if sr >= 22050 else (1024, 128)
    ratio = 2.0 ** (float(semitones) / 12.0)
    original = _stft(x, sr, nfft, hop)
    if abs(semitones) < 0.001:
        shifted = x.copy()
    else:
        rate = 1.0 / ratio
        steps = np.arange(0, original.shape[1], rate)
        padded = np.pad(original, ((0, 0), (0, 2)))
        phase = np.angle(original[:, 0])
        expected = 2 * np.pi * hop * np.arange(original.shape[0]) / nfft
        out = np.empty((original.shape[0], len(steps)), dtype=np.complex128)
        for column, position in enumerate(steps):
            index = int(position)
            alpha = position-index
            left, right = padded[:, index], padded[:, index+1]
            magnitude = (1-alpha) * np.abs(left) + alpha * np.abs(right)
            out[:, column] = magnitude * np.exp(1j * phase)
            delta = np.angle(right)-np.angle(left)-expected
            delta -= 2 * np.pi * np.round(delta/(2*np.pi))
            phase += expected + delta
        stretched = _istft(out, sr, nfft, hop)
        stretched = _match_length(stretched, round(len(x)/rate))
        shifted = signal.resample(stretched, len(x))

    # Preserve consonants and avoid extreme spectral gains: shape the broad
    # envelope only, keeping the shifted harmonic structure intact.
    pitched = _stft(shifted, sr, nfft, hop)
    original = original[:, :pitched.shape[1]]
    if original.shape[1] < pitched.shape[1]:
        original = np.pad(original, ((0, 0), (0, pitched.shape[1]-original.shape[1])), mode="edge")
    sigma = max(3.0, 220.0/(sr/nfft))
    envelope_original = ndimage.gaussian_filter1d(np.log(np.abs(original)+1e-7), sigma=sigma, axis=0)
    envelope_pitched = ndimage.gaussian_filter1d(np.log(np.abs(pitched)+1e-7), sigma=sigma, axis=0)
    bins = np.arange(pitched.shape[0])
    source_bins = bins / max(0.7, min(float(formant_ratio), 1.5))
    lo = np.floor(source_bins).astype(int).clip(0, len(bins)-1)
    hi = np.minimum(lo+1, len(bins)-1)
    alpha = (source_bins-np.floor(source_bins))[:, None]
    target = (1-alpha)*envelope_original[lo] + alpha*envelope_original[hi]
    gain = np.exp(np.clip(target-envelope_pitched, np.log(0.35), np.log(2.8)))
    y = _match_length(_istft(pitched*gain, sr, nfft, hop), len(x))
    old_rms, new_rms = np.sqrt(np.mean(x*x)), np.sqrt(np.mean(y*y))
    if new_rms > 1e-10:
        y *= np.clip(old_rms/new_rms, 0.5, 2.0)
    return y


def _parselmouth_module():
    for directory in (Path(__file__).with_name("effect_packages"), Path(__file__).with_name("pythonlibs")):
        if directory.is_dir() and str(directory) not in sys.path:
            sys.path.insert(0, str(directory))
    import parselmouth
    return parselmouth


def pitch_and_formants(x, sr, semitones, formant_ratio=1.0, backend="psola", duration_factor=1.0):
    duration_factor = float(duration_factor)
    if not 0.5 <= duration_factor <= 2.0:
        raise ValueError("speech_duration_factor must be between 0.5 and 2.0")
    if backend == "phase_vocoder":
        if abs(duration_factor-1.0) > 1e-9:
            raise ValueError("speech_duration_factor other than 1.0 requires the PSOLA backend")
        return pitch_and_formants_phase_vocoder(x, sr, semitones, formant_ratio)
    if backend != "psola":
        raise ValueError(f"Unknown pitch backend: {backend}")
    parselmouth = _parselmouth_module()
    from parselmouth.praat import call
    sound = parselmouth.Sound(x, sampling_frequency=sr)
    pitch = sound.to_pitch_ac(time_step=0.005, pitch_floor=60, pitch_ceiling=600)
    f0 = pitch.selected_array["frequency"]
    voiced = f0[f0 > 0]
    if not len(voiced):
        # No fundamental exists to preserve in an entirely unvoiced sound.
        return signal.resample(x, round(len(x)*duration_factor)) if duration_factor != 1.0 else x.copy()
    median = float(np.median(voiced))
    changed = call(sound, "Change gender", 60, 600, float(formant_ratio), median*2**(float(semitones)/12), 1.0, duration_factor)
    y = _match_length(changed.values.mean(axis=0), round(len(x)*duration_factor))
    old_rms, new_rms = np.sqrt(np.mean(x*x)), np.sqrt(np.mean(y*y))
    if new_rms > 1e-10:
        y *= np.clip(old_rms/new_rms, 0.5, 2.0)
    return y


def _soft_saturate_band(x, sr, mix, drive):
    """Blend a gently saturated low/mid band while retaining the rest of x."""
    mix = float(np.clip(mix, 0.0, 1.0))
    if mix == 0:
        return x
    band = signal.sosfiltfilt(signal.butter(2, [70, min(2200, sr*0.4)], btype="bandpass", fs=sr, output="sos"), x)
    peak = float(np.max(np.abs(band)))
    if peak < 1e-10:
        return x
    saturated = np.tanh(max(0.01, float(drive))*band/peak)
    band_rms = float(np.sqrt(np.mean(band*band)))
    saturated_rms = float(np.sqrt(np.mean(saturated*saturated)))
    saturated *= band_rms/max(saturated_rms, 1e-10)
    y = x+mix*(saturated-band)
    input_rms = float(np.sqrt(np.mean(x*x)))
    output_rms = float(np.sqrt(np.mean(y*y)))
    y *= input_rms/max(output_rms, 1e-10)
    return y


def _post_filter_layer(x, sr, highpass_hz=None, lowpass_hz=None):
    """Optional gentle layer filters, applied after pitch and saturation."""
    if highpass_hz is None and lowpass_hz is None:
        return x
    nyquist = float(sr)/2
    highpass = float(highpass_hz) if highpass_hz is not None else None
    lowpass = float(lowpass_hz) if lowpass_hz is not None else None
    for name, value in (("post_highpass_hz", highpass), ("post_lowpass_hz", lowpass)):
        if value is not None and not 0 < value < nyquist:
            raise ValueError(f"{name} must be greater than 0 and below Nyquist ({nyquist:g} Hz)")
    if highpass is not None and lowpass is not None and highpass >= lowpass:
        raise ValueError("post_highpass_hz must be below post_lowpass_hz")
    filters = []
    if highpass is not None:
        filters.append(signal.butter(2, highpass, btype="highpass", fs=sr, output="sos"))
    if lowpass is not None:
        filters.append(signal.butter(2, lowpass, btype="lowpass", fs=sr, output="sos"))
    y = signal.sosfiltfilt(np.vstack(filters), x)
    if not np.isfinite(y).all():
        raise ValueError("Layer post-filtering produced invalid audio")
    return y


def _pan_mono(x, pan):
    angle = (float(np.clip(pan, -1, 1))+1)*np.pi/4
    return np.stack((x*np.cos(angle), x*np.sin(angle)), axis=1)


def _place(out, x, delay_samples):
    end = min(len(out), delay_samples+len(x))
    out[delay_samples:end] += x[:end-delay_samples]


def apply_truth_effect(input_wav: Path, output_wav: Path, preset: dict | None = None) -> dict:
    if Path(input_wav).resolve() == Path(output_wav).resolve():
        raise ValueError("Output must differ from the source WAV; originals are preserved")
    if preset is None:
        preset = json.loads(Path(__file__).with_name("truth_like_preset.json").read_text(encoding="utf-8"))
    sr, raw = read_pcm_wav(input_wav)
    x = np.mean(raw, axis=1)
    x -= np.mean(x)
    highpass = max(30.0, float(preset.get("highpass_hz", 85)))
    lowpass = min(sr*0.45, float(preset.get("lowpass_hz", 10500)))
    x = signal.sosfiltfilt(signal.butter(3, [highpass, lowpass], btype="bandpass", fs=sr, output="sos"), x)
    estimated_f0 = estimate_f0(x, sr)
    lead_shift = float(preset.get("lead_pitch_semitones", 6.0))
    if preset.get("auto_target_hz") and estimated_f0:
        lead_shift = 12*math.log2(float(preset["auto_target_hz"])/estimated_f0)
        lead_shift = float(np.clip(lead_shift, preset.get("minimum_lead_shift", -2), preset.get("maximum_lead_shift", 12)))
    lead_shift += float(preset.get("brightness_semitones", 0))
    echo_multiplier = max(0.0, min(3.0, float(preset.get("echo_multiplier", 1))))
    rt60 = max(0.05, float(preset.get("reverb_rt60_seconds", 0.7)))
    tail = int(sr*max(0.4, rt60*1.3))
    pitch_backend = preset.get("pitch_backend", "psola")
    duration_factor = float(preset.get("speech_duration_factor", 1.0))
    if not 0.5 <= duration_factor <= 2.0:
        raise ValueError("speech_duration_factor must be between 0.5 and 2.0")
    if pitch_backend == "phase_vocoder" and abs(duration_factor-1.0) > 1e-9:
        raise ValueError("speech_duration_factor other than 1.0 requires the PSOLA backend")
    speech_samples = round(len(x)*duration_factor)
    out = np.zeros((speech_samples+tail, 2), dtype=np.float64)
    layer_metrics = []
    for layer in preset["layers"]:
        pitch = lead_shift+float(layer.get("relative_semitones", 0))
        y = pitch_and_formants(x, sr, pitch, layer.get("formant_ratio", 1), backend=pitch_backend, duration_factor=duration_factor)
        saturation_mix = float(layer.get("soft_saturation_mix", 0.0))
        saturation_drive = float(layer.get("saturation_drive", 2.0))
        if saturation_mix > 0:
            y = _soft_saturate_band(y, sr, saturation_mix, saturation_drive)
        post_highpass = layer.get("post_highpass_hz")
        post_lowpass = layer.get("post_lowpass_hz")
        y = _post_filter_layer(y, sr, post_highpass, post_lowpass)
        delay = round(float(layer.get("delay_ms", 0))*sr/1000)
        _place(out, _pan_mono(y, layer.get("pan", 0))*float(layer.get("gain", 1)), delay)
        layer_metrics.append({"name": layer.get("name", "layer"), "pitch_semitones": pitch, "formant_ratio": layer.get("formant_ratio", 1), "delay_ms": layer.get("delay_ms", 0), "soft_saturation_mix": saturation_mix, "saturation_drive": saturation_drive, "post_highpass_hz": post_highpass, "post_lowpass_hz": post_lowpass})
    combined = out.mean(axis=1)
    echo_lowpass = min(max(200.0, float(preset.get("echo_lowpass_hz", 4800))), sr*0.4)
    echo_source = signal.sosfiltfilt(signal.butter(2, [180, echo_lowpass], btype="bandpass", fs=sr, output="sos"), combined)
    for tap in preset.get("echo_taps", []):
        delay = round(float(tap["delay_ms"])*sr/1000)
        _place(out, _pan_mono(echo_source, tap.get("pan", 0))*float(tap["gain"])*echo_multiplier, delay)
    # A deterministic, filtered, exponentially decaying diffuse room tail.
    wet = float(preset.get("reverb_wet", 0.065))*echo_multiplier
    reverb_lowpass = min(max(240.0, float(preset.get("reverb_lowpass_hz", 6000))), sr*0.4)
    if wet > 0:
        rng = np.random.default_rng(3701)
        t = np.arange(tail)/sr
        envelope = np.exp(-6.907755*t/rt60)*(1-np.exp(-t/0.018))
        for channel in range(2):
            impulse = rng.standard_normal(tail)*envelope
            impulse = signal.sosfilt(signal.butter(2, [220, reverb_lowpass], btype="bandpass", fs=sr, output="sos"), impulse)
            impulse /= max(float(np.sqrt(np.sum(impulse*impulse))), 1e-10)
            out[:, channel] += wet*signal.fftconvolve(combined, impulse)[:len(out)]
    output_lowpass = preset.get("output_lowpass_hz")
    if output_lowpass is not None:
        output_lowpass = min(float(output_lowpass), sr*0.45)
        if output_lowpass <= 0:
            raise ValueError("output_lowpass_hz must be positive or omitted")
        out = signal.sosfiltfilt(signal.butter(4, output_lowpass, btype="lowpass", fs=sr, output="sos"), out, axis=0)
    # Short outer fades avoid clicks and leave a gentle reverb ending.
    fade = min(round(sr*0.012), len(out)//4)
    out[:fade] *= np.linspace(0, 1, fade)[:, None]
    out[-fade:] *= np.linspace(1, 0, fade)[:, None]
    peak_before = float(np.abs(out).max())
    target = 10**(float(preset.get("output_peak_dbfs", -1))/20)
    gain = min(float(preset.get("maximum_normalization_gain", 2)), target/max(peak_before, 1e-10))
    out *= gain
    if not np.isfinite(out).all():
        raise ValueError("Processing produced invalid audio")
    output_wav = Path(output_wav)
    output_wav.parent.mkdir(parents=True, exist_ok=True)
    with wave.open(str(output_wav), "wb") as f:
        f.setnchannels(2)
        f.setsampwidth(2)
        f.setframerate(sr)
        f.writeframes(np.round(np.clip(out, -1, 1)*32767).astype("<i2").tobytes())
    return {"output": str(output_wav.resolve()), "sample_rate": sr, "channels": 2, "sample_width_bits": 16, "input_samples": len(raw), "speech_samples": speech_samples, "output_samples": len(out), "input_duration_seconds": len(raw)/sr, "speech_duration_seconds": speech_samples/sr, "speech_duration_factor": duration_factor, "output_duration_seconds": len(out)/sr, "estimated_input_f0_hz": estimated_f0, "lead_pitch_shift_semitones": lead_shift, "pitch_backend": pitch_backend, "echo_lowpass_hz": echo_lowpass, "reverb_lowpass_hz": reverb_lowpass, "output_lowpass_hz": output_lowpass, "layers": layer_metrics, "peak_dbfs": 20*math.log10(max(float(np.abs(out).max()), 1e-10)), "normalization_gain": gain, "style": preset.get("name", "layered supernatural voice")}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("input_wav", type=Path)
    p.add_argument("output_wav", type=Path)
    p.add_argument("--preset", type=Path)
    p.add_argument("--brighter", action="store_true", help="Raise the chosen lead and layers by two additional semitones")
    p.add_argument("--echo", type=float, help="Echo/reverb multiplier, 0 to 3; default 1")
    p.add_argument("--backend", choices=("phase_vocoder", "psola"), help="Pitch backend; PSOLA requires the bundled Praat package")
    args = p.parse_args()
    preset = json.loads(args.preset.read_text(encoding="utf-8")) if args.preset else None
    if args.brighter or args.echo is not None or args.backend:
        if preset is None:
            preset = json.loads(Path(__file__).with_name("truth_like_preset.json").read_text(encoding="utf-8"))
        if args.brighter:
            preset["brightness_semitones"] = float(preset.get("brightness_semitones", 0))+2.0
        if args.echo is not None:
            preset["echo_multiplier"] = args.echo
        if args.backend:
            preset["pitch_backend"] = args.backend
    metrics = apply_truth_effect(args.input_wav, args.output_wav, preset)
    print(json.dumps(metrics, ensure_ascii=False))


if __name__ == "__main__":
    main()

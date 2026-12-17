"""Speak text in any saved voice with Voice Tool. The voices (Voice Studio's four presets, moved over) are listed in
$VOICE_TOOL_DIR/voices/voices.json; a voice with an "effect" gets tools/truth_effect.py applied after the clone.
For Ore, pass the alias "ore" to use the owner's dry reference without the layered effect.

    $VOICE_TOOL_DIR/venv/Scripts/python tools/voice_say.py "<voice>" "<text>" <out.wav>
    $VOICE_TOOL_DIR/venv/Scripts/python tools/voice_say.py --list
    $VOICE_TOOL_DIR/venv/Scripts/python tools/voice_say.py --design   make recordings for new described voices"""
import json, sys
from pathlib import Path

from local_paths import local_path

VOICES = Path(local_path("VOICE_TOOL_DIR", "velvetvoice")) / "voices"
registry = json.loads((VOICES / "voices.json").read_text(encoding="utf-8-sig"))


def load(mode="tts"):  # "tts" for clones, "voice_gen" to design voices from a description
    from velvet_tts import VelvetVoice
    import torch
    # never "all": its bundled llama.cpp normaliser crashes on CPUs without AVX-512 (Ryzen 5 3600)
    return VelvetVoice(load_mode=mode, bundle="small", device="cuda" if torch.cuda.is_available() else "cpu",
                       cache_dir=str(VOICES.parent / "models"))


def gen(velvet, text, voice, out):
    """Voice Tool writes float WAV; the engine and tools/truth_effect.py read 16-bit PCM, so convert."""
    import soundfile
    out = Path(out)
    raw = out.with_suffix(".float.wav")
    try:
        velvet.gen(text, voice=str(voice), output_path=str(raw))
    except RuntimeError as exc:  # short repeated sentences ("Okay. Okay, focus.") can loop the model: same words, one sentence
        if "safety limit" not in str(exc):
            raise
        import re
        velvet.gen(re.sub(r"[.!?](?=\s+\S)", ",", text), voice=str(voice), output_path=str(raw))
    data, rate = soundfile.read(raw)
    soundfile.write(out, data, rate, subtype="PCM_16")
    raw.unlink()
    return out


def ore(velvet, text, out):
    """Ore uses the original recording directly, without the Truth effect."""
    return gen(velvet, text, VOICES / registry["truth voice"]["reference"], out)


def say(velvet, voice, text, out):
    if voice == "ore":
        return ore(velvet, text, out)
    v = registry[voice]
    out = Path(out)
    dry = out.with_suffix(".dry.wav") if v.get("effect") else out
    gen(velvet, text, VOICES / v["reference"], dry)
    if v.get("effect"):
        import truth_effect  # tools/truth_effect.py
        truth_effect.apply_truth_effect(dry, out, json.loads((VOICES / v["effect"]).read_text(encoding="utf-8-sig")))
        dry.unlink()
    return out


def design():
    """Make the reference WAV of every voice that has a "description" and no recording yet (Voice Tool voice design)."""
    velvet = load("voice_gen")
    for name, v in registry.items():
        ref = VOICES / v.setdefault("reference", name.replace(" ", "-") + ".wav")
        if v.get("description") and not ref.exists():
            controls = {k: v[k] for k in ("gender", "emotion", "speed", "pitch") if k in v}
            velvet.generate_voice(description=v["description"], save_path=str(ref), **controls)
            print("designed", name, flush=True)
    (VOICES / "voices.json").write_text(json.dumps(registry, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


if __name__ == "__main__":
    if sys.argv[1:] == ["--list"]:
        print("\n".join(registry))
    elif sys.argv[1:] == ["--design"]:
        design()
    else:
        print(say(load(), *sys.argv[1:4]))

"""The streamer's live voice: the owner's own voice cloned by VelvetVoice ($VELVETVOICE_DIR/voices/truth-voice.wav), with
the speech model kept loaded so a new line takes seconds. The game starts this by itself (stream/sfx.gd) and it
stops when the game does. Nothing here needs the network, Claude or Codex (the model downloads once on first run).

    $VELVETVOICE_DIR/venv/Scripts/python tools/voice_server.py            run until the game stops touching library/voice_queue/alive
    $VELVETVOICE_DIR/venv/Scripts/python tools/voice_server.py --once     render what is queued, then stop
    $VELVETVOICE_DIR/venv/Scripts/python tools/voice_server.py --persona cosy [--voice "cosy streamer"]   also queue every fixed line of that personality

Request:  library/voice_queue/<priority>_<id>.json  {"text": "...", "instruct": "..."}   (0 = a viewer is waiting, 5 = warm-up)
Result:   assets/voice/cache/<id>.wav   where id = first 16 hex of sha1(instruct + "|" + text): the same words in the
          same delivery are rendered once and reused for ever. (VelvetVoice clones do not take a delivery
          instruction; instruct only keeps the ids the game already asks for.)
          With "voice": "<name>" in the request (a voice of tools/velvet_say.py, picked from the character's tags by
          Lib::voice_for), the line is in that voice instead: assets/voice/voices/<name with dashes>/<id>.wav."""
import hashlib, json, os, re, sys, time
from pathlib import Path

from local_paths import local_path
from censor import censor  # tools/censor.py: the game's slur filter (library/censor.json)

ROOT = Path(__file__).resolve().parent.parent
VELVET = Path(local_path("VELVETVOICE_DIR", "velvetvoice"))
REFERENCE = VELVET / "voices" / "truth-voice.wav"  # the owner's own recording (the "truth voice" preset, kept dry)

QUEUE, CACHE, VOICED = ROOT / "library" / "voice_queue", ROOT / "assets" / "voice" / "cache", ROOT / "assets" / "voice" / "voices"
QUEUE.mkdir(parents=True, exist_ok=True)
CACHE.mkdir(parents=True, exist_ok=True)


def voice_id(instruct, text):
    return hashlib.sha1((instruct + "|" + text).encode("utf-8")).hexdigest()[:16]


def queue(text, instruct, priority=5, voice=""):
    text = censor(text)
    vid = voice_id(instruct, text)
    if not ((VOICED / voice.replace(" ", "-") if voice else CACHE) / (vid + ".wav")).exists():
        (QUEUE / ("%d_%s%s.json" % (priority, vid, voice.replace(" ", "-")))).write_text(
            json.dumps({"text": text, "instruct": instruct, "voice": voice}), encoding="utf-8")


if "--persona" in sys.argv:  # --persona cosy,hype or all; --voice "cosy streamer,monster" (comma list)
    personas = json.loads((ROOT / "library" / "personas.json").read_text(encoding="utf-8"))
    wanted = sys.argv[sys.argv.index("--persona") + 1]
    voices = sys.argv[sys.argv.index("--voice") + 1].split(",") if "--voice" in sys.argv else [""]
    for pid in (personas if wanted == "all" else wanted.split(",")):
        p = personas[pid]
        for lines in p["lines"].values():
            for line in lines:
                text = line["say"] if isinstance(line, dict) else line
                if "{" not in text:
                    for v in voices:
                        queue(text, p["instruct"], voice=v.strip())

import velvet_say
velvet = velvet_say.load()
alive = QUEUE / "alive"
print("voice server ready", flush=True)
while True:
    try:
        (QUEUE / "server").write_text(str(time.time()))  # tells the game a server is already running
    except OSError:  # the game or a virus scanner has it open this instant: next round writes it
        pass
    jobs = sorted(QUEUE.glob("*.json"))
    if not jobs:
        if "--once" in sys.argv or (alive.exists() and time.time() - alive.stat().st_mtime > 40):
            break
        time.sleep(0.2)
        continue
    job = jobs[0]
    try:
        req = json.loads(job.read_text(encoding="utf-8"))
        req["text"] = censor(req["text"])  # the same id the game asks for (sfx.gd hashes the censored words)
        name = req.get("voice") or ""  # the character's voice (velvet_say registry); "" = the owner's own
        folder = VOICED / name.replace(" ", "-") if name else CACHE
        folder.mkdir(parents=True, exist_ok=True)
        target = folder / (voice_id(req["instruct"], req["text"]) + ".wav")
        if not target.exists():
            start = time.time()
            tmp = target.with_suffix(".part.wav")
            text = re.sub(r"\*+", "bleep", req["text"])
            velvet_say.say(velvet, name, text, tmp) if name else velvet_say.gen(velvet, text, REFERENCE, tmp)
            os.replace(tmp, target)  # the game only ever sees finished files
            print("%.1fs  %s  %s" % (time.time() - start, name or "owner", req["text"]), flush=True)
    except Exception as exc:
        print("FAILED", job.name, exc, flush=True)
    job.unlink(missing_ok=True)

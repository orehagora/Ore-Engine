"""Which model or program fills each generation role on this machine.

    python tools/roles.py             show the configured roles
    python tools/roles.py --detect    look again at what is installed and running here
    python tools/roles.py --ask       choose each role again

Roles live in roles.json in the repository root (git-ignored; roles.example.json lists the names). A blank role
means "whatever the program uses by default". The file is made on first use: in a terminal each role is asked for,
with what was found on this machine as the answer Enter keeps ("-" blanks it); elsewhere what was found is used.
"""
import json
import os
import sys
import urllib.request

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from local_paths import local_path

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULTS = {'judge': 'gpt-6.3-astra', 'planner': 'gpt-6.2-sol', 'modeller': 'mellum2.1-12b-a2.5b-instruct', 'game_programmer': 'gpt-6.2-sol', 'sound': 'gpt-6.2-sol', 'ask': 'gpt-6.2-sol', 'chat': 'gpt-6.2-sol', 'worker': 'gpt-6.2-sol', 'local_modeller': 'mellum2.1-12b-a2.5b-instruct'}
NAMES = (*DEFAULTS, "picture_maker", "picture_maker_url", "local_modeller_url", "voice_tool")
_roles = None


def _file():
    return os.environ.get("ORE_ROLES_FILE") or os.path.join(ROOT, "roles.json")


def _get(url, headers=None):
    try:
        with urllib.request.urlopen(urllib.request.Request(url, headers=headers or {}), timeout=2) as reply:
            return json.load(reply)
    except (OSError, ValueError):
        return None


def detect():
    found = {**dict.fromkeys(NAMES, ""), **DEFAULTS}
    for url in ("http://127.0.0.1:8188", "http://127.0.0.1:8189"):
        nodes = _get(url + "/object_info/UNETLoader")
        if nodes:
            files = nodes["UNETLoader"]["input"]["required"]["unet_name"][0]
            found["picture_maker_url"], found["picture_maker"] = url, files[0] if files else ""
            break
    for url in ("http://127.0.0.1:1234", "http://127.0.0.1:11434"):
        listed = _get(url + "/v1/models")
        if listed and listed.get("data"):
            found["local_modeller_url"], found["local_modeller"] = url, listed["data"][0]["id"]
            break
    voice = local_path("VOICE_TOOL_DIR")
    found["voice_tool"] = voice if voice and os.path.isdir(voice) else "windows"
    return found


def ask(found):
    print("Choose who does each job on this machine. Enter keeps the value shown, - leaves it blank.", file=sys.stderr)
    for name in NAMES:
        print("  %s [%s]: " % (name, found[name] or "blank"), end="", file=sys.stderr, flush=True)
        answer = sys.stdin.readline().strip()
        found[name] = "" if answer == "-" else answer or found[name]
    return found


def roles(again=False, asking=False):
    global _roles
    if _roles is None or again or asking:
        main = local_path("ORE_MAIN_CHECKOUT")
        saved = None
        for path in [] if again else [_file()] + ([os.path.join(main, "roles.json")] if main else []):
            try:
                with open(path, encoding="utf-8") as f:
                    saved = {**dict.fromkeys(NAMES, ""), **json.load(f)}
                break
            except (OSError, ValueError):
                pass
        if saved is not None and not asking:
            _roles = saved
            return _roles
        _roles = saved or detect()
        if asking or sys.stdin and sys.stdin.isatty() and sys.stderr.isatty():
            _roles = ask(_roles)
        with open(_file(), "w", encoding="utf-8") as f:
            json.dump(_roles, f, indent=2)
        print("Roles for this machine written to roles.json (blank = the program's own default):", file=sys.stderr)
        for name in NAMES:
            print("  %-20s %s" % (name, _roles[name] or "-"), file=sys.stderr)
    return _roles


def role(name):
    return os.environ.get("ORE_ROLE_" + name.upper()) or roles().get(name) or ""


def model_flag(name, flag="--model"):
    return [flag, role(name)] if role(name) else []


if __name__ == "__main__":
    roles("--detect" in sys.argv, "--ask" in sys.argv)
    for name in NAMES:
        print("%-20s %s" % (name, role(name) or "-"))

"""PreToolUse hook: no agent may close the running Ore (the owner may be streaming it).

Blocks Bash/PowerShell commands that kill OreEngine.exe, ore_game.exe or ore_room.exe. Exit 2 = blocked.
Self-check: python tools/protect_ore.py --test
"""
import json
import re
import sys

KILL = re.compile(r"(?i)\b(taskkill|stop-process|spps|kill|pkill|killall|tskill|terminateprocess)\b|wmic\b.*\bdelete\b|\.kill\(\)|closemainwindow")
ORE = re.compile(r"(?i)\bore(engine|_game|_room|\*)|\bore\b(\.exe)?\s*($|[\"'|;])")


def blocked(cmd: str) -> bool:
    return bool(KILL.search(cmd) and ORE.search(cmd))


def main() -> int:
    if sys.argv[1:] == ["--test"]:
        for c in ["taskkill /F /IM OreEngine.exe", "Stop-Process -Name OreEngine", "Get-Process ore* | Stop-Process",
                  "taskkill //im ore_game.exe //f", "wmic process where name='ore_room.exe' delete"]:
            assert blocked(c), c
        for c in ["cmake --build build --target ore_game", "taskkill /IM blender.exe", "git log --grep core"]:
            assert not blocked(c), c
        print("protect_ore: ok")
        return 0
    data = json.load(sys.stdin)
    cmd = str((data.get("tool_input") or {}).get("command", ""))
    if blocked(cmd):
        print("Blocked: never close the running Ore (the owner may be streaming). If OreEngine.exe is locked, "
              "skip the OreEngine target or build into your own build folder; ore_game/ore_room swap in by themselves.",
              file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())

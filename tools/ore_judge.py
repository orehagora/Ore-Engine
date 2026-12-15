"""Launch Ore's Fable coordinator from this checkout."""
import argparse
import hashlib
import json
import os
import re
from pathlib import Path
import shutil
import subprocess
import sys

from ore_judge_events import FABLE_START_UNAVAILABLE, run_session
from ore_usage import data_root
from ore_judge_dispatch import coordinate
from roles import model_flag

ROOT = data_root()


class ClaudeSubscriptionUnavailable(RuntimeError):
    pass


def clean_claude_environment(env):
    local_env = env.copy()
    for name in (
        "ANTHROPIC_API_KEY", "ANTHROPIC_AUTH_TOKEN", "ANTHROPIC_BASE_URL", "CLAUDE_CODE_OAUTH_TOKEN",
        "CLAUDE_CODE_USE_BEDROCK", "CLAUDE_CODE_USE_VERTEX", "CLAUDE_CODE_USE_FOUNDRY",
    ):
        local_env.pop(name, None)
    return local_env


def local_claude_environment(cli, env):
    local_env = clean_claude_environment(env)
    auth = subprocess.run([cli, "auth", "status", "--json"], cwd=ROOT, env=local_env,
                          capture_output=True, timeout=15, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    try:
        status = json.loads(auth.stdout)
    except ValueError:
        status = None
    if (auth.returncode or not isinstance(status, dict) or status.get("loggedIn") is not True
            or status.get("apiProvider") != "firstParty" or status.get("authMethod") != "claude.ai"):
        raise ClaudeSubscriptionUnavailable("Sign in through Claude Code to run Fable on your subscription.")
    return local_env


def research_pack(game, log=None):
    from ore_rag import pack, retrieve
    try:
        return pack(retrieve(game, blind=True))
    except Exception as error:
        print("Ore research pack failed:", error, file=log, flush=True)
        return "Ore research pack failed (" + str(error) + "); run python tools/ore_rag.py first."


def launch(game, log=None, run_id=None, refresh_prompt=None, repair=False):
    local = Path(__file__).resolve().parents[1] / "engine/build/ore-agent-tools/node_modules/.bin" / (
        "claude.cmd" if os.name == "nt" else "claude"
    )
    native = local.parent.parent / "@anthropic-ai/claude-code/bin/claude.exe"
    cli = shutil.which("claude.exe") or (str(native) if native.is_file() else shutil.which("claude"))
    if not cli and local.is_file():
        cli = str(local)
    env = os.environ.copy()
    env.pop("CLAUDE_CODE_EFFORT_LEVEL", None)
    prompt = refresh_prompt or ("game_prompt: " + json.dumps(game, ensure_ascii=False))
    if isinstance(game, str) and not repair:
        prompt = research_pack(game, log) + "\n\n" + prompt
    if not cli:
        raise RuntimeError("Claude Code is required to start Fable.")
    original_env = env
    def token_route():
        key = original_env.get("ANTHROPIC_API_KEY", "").strip()
        path = ROOT / "library/claude_key.txt"
        if not key and path.is_file():
            key = path.read_text(encoding="utf-8-sig").strip()
        if not key:
            raise RuntimeError("Fable is unavailable through Claude Code and no Anthropic API key is configured.")
        print("Starting Fable with Anthropic API tokens.", file=log, flush=True)
        return dict(clean_claude_environment(original_env), ANTHROPIC_API_KEY=key)

    try:
        env = local_claude_environment(cli, env)
        print("Starting Fable through your Claude Code sign-in.", file=log, flush=True)
    except ClaudeSubscriptionUnavailable:
        env = token_route()
    agent = "ore-judge"
    if repair:
        prompt = "Delegate this repair to ore-game-programmer and review its verification.\n" + prompt
    command = [cli, "--agent", agent, *model_flag("judge"), "--effort", "medium"]
    if game is None:
        if "ANTHROPIC_API_KEY" in env:
            raise RuntimeError("Interactive Fable requires Claude Code sign-in. Submit a task for token-funded delegation.")
        return subprocess.call(command, cwd=ROOT, env=env)
    command.extend(["--print", "--output-format", "stream-json", "--verbose", "--permission-mode", "acceptEdits"])
    if run_id:
        phase = Path("work/auto-generation") / (run_id + ".phase")
        (ROOT / phase).write_text("planning\n", encoding="utf-8")
        command.extend(["--append-system-prompt",
                        f"Your run id is {run_id}: mark each assignment row IN PROGRESS ({run_id}) before dispatching "
                        f"its worker. Ore is displaying the planning animation for this run. After every required planning "
                        f"assignment passes both 90/100 review gates and the build brief is approved, write "
                        f"the single word production to {phase.as_posix()} with Write before dispatching production."])
    journal = ROOT / "work/auto-generation" / (run_id + ".events.jsonl") if run_id else None
    if journal:
        print("Progress:", journal, file=log, flush=True)
    if run_id is None and log and getattr(log, "name", None):
        journal = ROOT / "work/auto-generation" / f"repair-{os.getpid()}.events.jsonl"
    def show_route(route):
        if journal:
            status_file = journal.parent / "active-fable.json"
            temp = status_file.with_suffix(".tmp")
            temp.write_text(json.dumps({"pid": os.getpid(), "journal": journal.name,
                            "task": "Repairing " + game if repair else game, "route": route}), encoding="utf-8")
            temp.replace(status_file)
    if "ANTHROPIC_API_KEY" not in env:
        show_route("Claude subscription")
        status = run_session(command, ROOT, env, prompt, log, journal, agent)
        if status != FABLE_START_UNAVAILABLE:
            return status
        env = token_route()
    show_route("API tokens")
    return coordinate(cli, ROOT, env, prompt, log, journal)


def resume_prompt(game):
    """A title with a generation plan already on disk continues it (None: a fresh start)."""
    slug = re.sub(r"[^a-z0-9]+", "_", " ".join(game.lower().split())).strip("_")
    plan = ROOT / "library/build_plans/games" / (slug + "_generation_plan.md")
    if not slug or not plan.is_file():
        return None
    return ("game_prompt: " + json.dumps(game, ensure_ascii=False) + "\n\n"
            f"Continue this title's generation; do not restart it. Its plan is {plan.as_posix()}. Read its assignment "
            "table first and apply the resume rule in docs/PLAN_FAST_GAMES.md#schedule-parallel-work-for-any-game: keep a "
            "COMPLETE row only after checking its output file exists (reopen it if missing); redo a row that is IN "
            "PROGRESS under an earlier run id (its worker was interrupted); retry every BLOCKED row whose blocker was "
            "a denied tool (WebFetch, WebSearch and Bash are allowed now), so it is not final; proceed with the rest.")


def campaign_records(library, key):
    with (library / "prompts.json").open(encoding="utf-8-sig") as file:
        games = json.load(file).get("game", {})
    selected = {}
    pending = [key]
    while pending:
        name = pending.pop()
        if not isinstance(name, str) or name in selected:
            continue
        record = games.get(name)
        if not isinstance(record, dict):
            continue
        selected[name] = record
        pending.append(record.get("next"))
        routes = record.get("campaign_routes")
        for route in routes if isinstance(routes, list) else ():
            if isinstance(route, dict):
                pending.append(route.get("level"))
        pages = record.get("front")
        for page in pages if isinstance(pages, list) else ():
            items = page.get("items") if isinstance(page, dict) else None
            if isinstance(items, list):
                pending.extend(item.get("level") for item in items if isinstance(item, dict))
    return selected


RUNTIME_EXTENSIONS = {".json", ".png", ".jpg", ".jpeg", ".webp", ".bmp", ".tga", ".dds", ".ktx",
                      ".glb", ".gltf", ".bin", ".wav", ".ogg", ".mp3", ".flac", ".ttf", ".otf"}


def linked_artifacts(records, key):
    files = set()

    def collect(node, prefix=None):
        if isinstance(node, dict):
            for value in node.values():
                collect(value, prefix)
        elif isinstance(node, list):
            for value in node:
                collect(value, prefix)
        elif isinstance(node, str):
            if node.startswith("res://"):
                path = ROOT / node[6:]
            elif prefix and Path(node).suffix.lower() in RUNTIME_EXTENSIONS:
                path = prefix / node
            else:
                return
            path = Path(os.path.abspath(path))
            if (path in files or not path.is_relative_to(ROOT) or
                    path.suffix.lower() not in RUNTIME_EXTENSIONS or not path.is_file()):
                return
            files.add(path)
            if path.suffix == ".json":
                try:
                    collect(json.loads(path.read_text(encoding="utf-8-sig")))
                except ValueError:
                    pass

    collect(records)
    title = records.get(key, {}).get("title", "")
    menus = ROOT / "assets/menus"
    for manifest in ("titles.json", "catalog.json"):
        path = menus / manifest
        if path.is_file():
            entries = json.loads(path.read_text(encoding="utf-8-sig"))
            if title in entries:
                files.add(path)
                collect(entries[title], menus)
    return files


def artifact_stamp(path, hash_contents=False):
    info = path.stat()
    if hash_contents:
        digest = hashlib.sha256()
        with path.open("rb") as source:
            for chunk in iter(lambda: source.read(1024 * 1024), b""):
                digest.update(chunk)
        return digest.digest()
    return info.st_size, info.st_mtime_ns


def runtime_artifacts(library, linked):
    paths = (ROOT / "assets", ROOT / "game", library, ROOT / "library/pregen")
    stamps = {}
    for directory in dict.fromkeys(paths):
        for folder, dirs, files in os.walk(directory):
            dirs[:] = [name for name in dirs if name not in {"work", "refs", ".git", "_build", "__pycache__"}]
            for name in files:
                path = Path(folder) / name
                if path.suffix.lower() in RUNTIME_EXTENSIONS and path != library / "prompts.json":
                    stamps[path] = artifact_stamp(path, path in linked)
    for path in linked:
        if path not in stamps and path.is_file():
            stamps[path] = artifact_stamp(path, True)
    binary = ROOT / "engine/build/bin/RelWithDebInfo/ore_game.exe"
    if binary.is_file():
        stamps[binary] = artifact_stamp(binary)
    return stamps


def refresh_game(game, key, library, directory, run_id, log):
    receipt = directory / (run_id + ".published.json")
    receipt.unlink(missing_ok=True)
    old_records = campaign_records(library, key)
    linked = linked_artifacts(old_records, key)
    old_artifacts = runtime_artifacts(library, linked)
    prompt = (
        "game_prompt: " + json.dumps(game, ensure_ascii=False) + "\n\n"
        "The owner selected Refresh Game in their running Ore session. Review the existing game and correct "
        "gaps through the required Fable workflow. Publish the full playable revision to the exact game key "
        f"{json.dumps(key, ensure_ascii=False)} in {(library / 'prompts.json').as_posix()}. "
        "Keep the engine session, library current selections, room, streamer, and other game records intact. "
        "Use a separate verification session and verify the actual published revision in Ore. "
        "Only after publication and final play verification succeed, write "
        f"{receipt.as_posix()} as JSON with fields game_key (the exact requested key), "
        "verification (a nonempty summary of what passed and where the play evidence is), and artifacts "
        "(a list of changed runtime files used by this game, as absolute paths or paths relative to the checkout). "
        "The selected game record or one of those runtime files must actually change. Leave this receipt unwritten "
        "on denial, partial completion, missing evidence, or any verification failure."
    )
    result = launch(game, log, run_id, refresh_prompt=prompt)
    if result:
        return result
    try:
        published = json.loads(receipt.read_text(encoding="utf-8-sig"))
    except (OSError, ValueError):
        print("Refresh rejected: no valid final publication receipt", file=log, flush=True)
        return 76
    verification = published.get("verification") if isinstance(published, dict) else None
    artifacts = published.get("artifacts") if isinstance(published, dict) else None
    if (not isinstance(verification, str) or not verification.strip() or
            published.get("game_key") != key or not isinstance(artifacts, list) or
            not all(isinstance(path, str) and path for path in artifacts)):
        print("Refresh rejected: publication receipt is incomplete or for another title", file=log, flush=True)
        return 76
    records = campaign_records(library, key)
    record = records.get(key)
    if not isinstance(record, dict) or not record or record.get("genre", "Walking sim") not in ("Walking sim", "Block sandbox"):
        print("Refresh rejected: no exact playable game record", file=log, flush=True)
        return 76
    # A linked room can change while its title menu and neighboring games are untouched.
    changed_records = [name for name, item in records.items() if old_records.get(name) != item]
    artifact_stamps = {} if changed_records else runtime_artifacts(library, linked)
    changed = [path for name in artifacts if (path := Path(os.path.abspath(ROOT / name))) in artifact_stamps
               and artifact_stamps[path] != old_artifacts.get(path)]
    if not changed_records and not changed:
        print("Refresh rejected: selected record and declared runtime artifacts are unchanged", file=log, flush=True)
        return 76
    print("Refresh verified:", verification, file=log, flush=True)
    if changed_records:
        print("Updated game records:", ", ".join(changed_records), file=log, flush=True)
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", help="Submit one full game request from Ore")
    parser.add_argument("--parts", action="store_true", help="Delegate pending parts from the active Ore desk")
    parser.add_argument("--fix-note", type=Path, help="Repair the issue in a saved Ore Studio note")
    parser.add_argument("--run-id", help="Engine session identifier for the phase indicator")
    parser.add_argument("--refresh-key", help="Exact game record to refresh and verify")
    parser.add_argument("--library", type=Path, help="Active Ore library for this refresh")
    args = parser.parse_args()
    if args.run_id and (args.game is None or not re.fullmatch(r"[0-9]+-[0-9]+", args.run_id)):
        parser.error("--run-id requires --game and a numeric process-tick identifier")
    if (args.refresh_key is None) != (args.library is None) or (args.refresh_key and not args.run_id):
        parser.error("--refresh-key and --library require --game and --run-id")
    if args.fix_note and (args.game is not None or args.run_id or args.library):
        parser.error("--fix-note takes a standalone note path")
    if args.parts and (args.game or args.fix_note or args.library or args.run_id):
        parser.error("--parts takes a standalone queue")
    if args.game is None and not args.fix_note and not args.parts:
        return launch(None)
    import msvcrt
    directory = ROOT / "work/auto-generation"
    directory.mkdir(parents=True, exist_ok=True)
    with (directory / "session.lock").open("a+b") as lock:
        lock.seek(0)
        try:
            msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
        except OSError:
            return 75  # Another engine instance is already running the coordinator.
        log_path = directory / ("parts.log" if args.parts else "repair.log" if args.fix_note else "latest.log")
        with log_path.open("w", encoding="utf-8") as log:
            print("Fable request:", args.fix_note or args.game or "background parts", file=log, flush=True)
            try:
                if args.parts:
                    import desk
                    os.environ["ORE_CLAIM_PID"] = str(os.getpid())  # desk.py take records it as the claim's owner
                    judge = desk.recover()
                    # a game job with prio "new" is a whole unbuilt title: the generation session owns it
                    pending = [j for j in desk.jobs() if not (j.get("area") == "game" and j.get("prio") == "new")]
                    if not pending and not judge:
                        return 0
                    batch = pending[:4]
                    prompt = ("You are the Fable delegation agent for Ore's background parts queue. "
                              "Give pending desk jobs to non-Fable Claude workers or GPT-6.2 Sol workers. "
                              "Use tools/desk.py jobs, take, made and judged as documented in its module header. "
                              "Assign each job to one maker and a different reviewer. Have the maker claim the job "
                              "when starting. For empty-part room/streamer jobs evaluate each actual named part. "
                              "Preserve Portal 2 and current live selections. Respect title planning gates. "
                              "Keep unverified work pending, return interrupted claims to the queue, report blockers, "
                              "and continue independent jobs. Try every job in the batch. A job that cannot be done "
                              "through the engine API is hidden with tools/desk.py hide <id> --why <reason>; no batch "
                              "job is left waiting when you finish. Treat the following job IDs as the batch: "
                              + ", ".join(j["id"] for j in batch)
                              + (". These jobs were already made before an interruption: have a different "
                                 "reviewer judge each, do not remake them: " + ", ".join(judge) if judge else ""))
                    status = launch("background parts", log, run_id=f"parts-{os.getpid()}", refresh_prompt=prompt)
                    left = [j["id"] for j in batch if os.path.exists(desk._work("in", j["id"]))]
                    if status == 0 or len(left) < len(batch):
                        print("Hidden after two sessions left them waiting:", desk.strike(left), file=log, flush=True)
                    return status
                if args.fix_note:
                    note = args.fix_note.resolve(strict=True)
                    report = json.loads(note.read_text(encoding="utf-8-sig"))
                    if not report["text"].strip():
                        raise ValueError("The bug note is empty")
                    prompt = ("Repair the specific bug reported in the following Ore Studio note. "
                              "Inspect its adjacent screenshot if present. Make a targeted correction and "
                              "test the reported behavior. Leave the note open for the owner to review. "
                              "Preserve the owner's running session.\n"
                              + str(note) + "\n" + json.dumps(report, ensure_ascii=False))
                    result = launch(report.get("prompt") or "Ore", log, refresh_prompt=prompt, repair=True)
                    if result == 0:  # the engine's claim mark: gone once the repair session finished
                        Path(str(note) + ".repairing").unlink(missing_ok=True)
                    return result
                if args.refresh_key:
                    return refresh_game(args.game, args.refresh_key, args.library.resolve(), directory, args.run_id, log)
                return launch(args.game, log, args.run_id, refresh_prompt=resume_prompt(args.game))
            except (OSError, RuntimeError, ValueError, subprocess.TimeoutExpired) as error:
                print(error, file=log)
                return 1


if __name__ == "__main__":
    sys.exit(main())

"""Run signed-in Worker assignments, local Local Modeller modeling, and Picture Maker game art."""
import argparse
import json
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time
from urllib.error import HTTPError

from ore_usage import track_call
from ore_background import background_console
from roles import role


def generate(*args, **kwargs):
    """Only Picture Maker jobs require the image worker's WebSocket dependencies."""
    from ore_picture import generate as picture_generate
    return picture_generate(*args, **kwargs)

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_MODEL = role("worker")
MODEL_ID = re.compile(r"[A-Za-z0-9][A-Za-z0-9._-]{0,79}")
CREDIT_EXHAUSTED = re.compile(r"\bcredit_balance_exhausted\b|\bcredit balance exhausted\b", re.I)


class CreditBalanceExhausted(RuntimeError):
    pass


def key():
    value = os.getenv("OPENAI_API_KEY")
    if not value:
        value = (ROOT / "library" / "worker_key.txt").read_text(encoding="utf-8-sig")
    if not value.strip():
        raise ValueError("The OpenAI API key is empty")
    return value.strip()


def image(prompt, output, reference=None):
    if output.exists():
        raise ValueError("Choose a new PNG path in the workspace")
    generate(prompt, output, reference, width=1536, height=1024)
    print(output)


def _token_count(usage, field):
    value = usage.get(field)
    return value if type(value) is int and value >= 0 else None


def _reported_cost(usage):
    value = usage.get("cost_usd")
    return value if type(value) in (int, float) and math.isfinite(value) and value >= 0 else None


def _model_id(value):
    return value if isinstance(value, str) and MODEL_ID.fullmatch(value) else None


def configured_cli_model(directory):
    """Identify the default model for an unprofiled exec without launching another CLI."""
    try:
        import tomllib as toml
    except ImportError:
        try:
            import tomli as toml
        except ImportError:
            return "unknown"
    try:
        workdir = Path(directory).resolve()
        worker_home = Path(os.environ["CODEX_HOME"]) if os.getenv("CODEX_HOME") else Path.home() / ".codex"
        user_config = (worker_home / "config.toml").resolve()
        project_configs = (parent / ".codex/config.toml" for parent in (workdir, *workdir.parents))
        if any(path.exists() and path.resolve() != user_config for path in project_configs):
            # Project configuration is scoped by trust, which this wrapper does not resolve.
            return "unknown"
        with user_config.open("rb") as source:
            settings = toml.load(source)
        if settings.get("profile") or settings.get("model_provider") not in (None, "openai"):
            return "unknown"
        return _model_id(settings.get("model")) or "unknown"
    except (OSError, RuntimeError, ValueError):
        return "unknown"


def _event_model(event):
    for field in ("usage", "metadata"):
        details = event.get(field)
        if isinstance(details, dict):
            model = _model_id(details.get("model"))
            if model:
                return model
    return _model_id(event.get("model"))


def _worker_events(stream, output, errors, call, configured_model, on_thread=None):
    """Keep the final answer and diagnostics, and read Worker's latest cumulative usage."""
    totals = {}
    final = None
    model = configured_model
    priced_model = None
    ambiguous_model = False
    exhausted = False
    started_work = False
    try:
        for line in stream:
            raw = line.decode("utf-8", errors="replace").strip()
            if not raw:
                continue
            try:
                event = json.loads(raw)
            except ValueError:
                print(raw, file=errors, flush=True)
                continue
            if not isinstance(event, dict):
                continue
            kind = event.get("type")
            if on_thread and kind == "thread.started":
                on_thread(event.get("thread_id"))
            if kind in ("error", "turn.failed"):
                exhausted |= bool(CREDIT_EXHAUSTED.search(raw))
            if kind in ("thread.started", "turn.started", "turn.completed", "turn.failed"):
                model = _event_model(event) or model
                if not totals and not ambiguous_model and kind in ("thread.started", "turn.started"):
                    call.set_model(model)
            if kind in ("turn.completed", "turn.failed") and isinstance(event.get("usage"), dict):
                started_work |= any(_worker_usage(event["usage"]).values())
                totals.pop("cost_usd", None)
                totals.update(event["usage"])
                counts = _worker_usage(totals)
                if any(value is not None for value in counts.values()):
                    ambiguous_model |= priced_model is not None and priced_model != model
                    priced_model = model
                    call.set_model("unknown" if ambiguous_model else model)
                    call.set_totals(**counts)
            if kind in ("item.started", "item.updated", "item.completed") and isinstance(event.get("item"), dict):
                started_work |= event["item"].get("type") not in ("error", "reasoning")
            if kind == "item.completed" and isinstance(event.get("item"), dict):
                item = event["item"]
                if item.get("type") == "agent_message" and isinstance(item.get("text"), str):
                    final = item["text"]
                elif item.get("type") == "error" and isinstance(item.get("message"), str):
                    message = item["message"]
                    exhausted |= bool(CREDIT_EXHAUSTED.search(message))
                    if message.startswith("model rerouted: "):
                        # Worker exposes a single accumulated usage total across reroutes.
                        ambiguous_model = True
                        call.set_model("unknown")
                        if totals:
                            call.set_totals(**_worker_usage(totals))
                    print(message, file=errors, flush=True)
            if kind == "error" and event.get("message"):
                print(event["message"], file=errors, flush=True)
            if kind == "turn.failed" and isinstance(event.get("error"), dict) and event["error"].get("message"):
                print(event["error"]["message"], file=errors, flush=True)
    finally:
        if final is not None:
            print(final, file=output, flush=True)
    return exhausted and not started_work


def _worker_usage(totals):
    cache_read = _token_count(totals, "cached_input_tokens")
    cache_write = _token_count(totals, "cache_write_input_tokens")
    input_total = _token_count(totals, "input_tokens")
    return {"input_tokens": None if input_total is None else max(0, input_total - (cache_read or 0) - (cache_write or 0)),
            "output_tokens": _token_count(totals, "output_tokens"),
            "cache_read_tokens": cache_read, "cache_write_tokens": cache_write, "cost_usd": _reported_cost(totals)}


def _worker_lines(stream, process, command, timeout):
    deadline = time.monotonic() + timeout
    pending = bytearray()
    timed_out = False
    while True:
        running = process.poll() is None
        if running and time.monotonic() >= deadline:
            process.kill()
            process.wait()
            running = False
            timed_out = True
        block = stream.read(65536)
        if block:
            first, separator, tail = block.partition(b"\n")
            pending.extend(first)
            if separator:
                yield pending
                *lines, last = tail.split(b"\n")
                yield from lines
                pending = bytearray(last)
        elif running:
            time.sleep(0.05)
        else:
            if pending:
                yield pending
            if timed_out:
                raise subprocess.TimeoutExpired(command, timeout)
            return


def run_worker(command, *, model="unknown", log=None, timeout, input=None, stdin=None, on_thread=None,
              fallback_on_exhaustion=False, **options):
    """Run an exec --json command and consume any events emitted before a failure or timeout."""
    options.update(background_console(options.pop("creationflags", 0)))
    if "env" not in options and "exec" in command:
        index = command.index("exec")
        options["env"] = subscription_environment(command[:index])
        command = command[:index] + ["-c", 'model_provider="openai"'] + command[index:]
    # Independent offsets let us tail JSONL live and retain partial output after killing a timed-out child.
    # A Windows descendant can retain the inherited stdout handle after the CLI exits.
    # Let Windows remove the spool on last close. Reopening for reading needs delete
    # sharing as well as a separate file offset.
    def open_spool(path, flags):
        return os.open(path, flags | getattr(os, "O_TEMPORARY", 0))

    with tempfile.NamedTemporaryFile(mode="wb") as writer, tempfile.TemporaryFile() as prompt:
        if input is not None:
            prompt.write(input)
            prompt.seek(0)
            stdin = prompt
        with open(writer.name, "rb", opener=open_spool) as reader, track_call("codex", model) as call:
            with subprocess.Popen(command, stdin=stdin, stdout=writer, stderr=log, **options) as process:
                lines = _worker_lines(reader, process, command, timeout)
                exhausted = _worker_events(lines, log, log if log is not None else sys.stderr, call, model, on_thread)
                status = process.wait()
                if status and exhausted and fallback_on_exhaustion:
                    raise CreditBalanceExhausted("OpenAI API credits are exhausted")
                return status


def subscription_environment(command):
    env = os.environ.copy()
    for name in (*[key for key in env if key.startswith("ANTHROPIC_")],
                 "OPENAI_API_KEY", "CODEX_API_KEY", "CLAUDE_CODE_OAUTH_TOKEN"):
        env.pop(name, None)
    for name in ("CODEX_ACCESS_TOKEN", "OPENAI_ACCESS_TOKEN", "OPENAI_BASE_URL"):
        env.pop(name, None)
    auth = subprocess.run(command + ["login", "status"], cwd=ROOT, env=env, capture_output=True, text=True,
                          timeout=15, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    if auth.returncode or "logged in using chatgpt" not in (auth.stdout + auth.stderr).lower():
        raise RuntimeError("Ore needs a local ChatGPT sign-in for this Worker job. Run codex login, then try again.")
    print("Ore Worker is using your ChatGPT sign-in.", file=sys.stderr, flush=True)
    return env


def cli_command():
    js = Path(os.getenv("APPDATA", "")) / "npm/node_modules/@openai/codex/bin/codex.js"
    executable = shutil.which("codex.exe") or (shutil.which("codex") if os.name != "nt" else None)
    if executable:
        command = [executable]
    elif js.is_file() and shutil.which("node"):
        command = ["node", str(js)]
    else:
        raise RuntimeError("Worker CLI was not found")
    return command


def dispatch(mode, prompt, reference, model=DEFAULT_MODEL, effort="medium", *, directory=ROOT,
             output=None, on_thread=None, log=None, timeout=1800, schema=None):
    if mode == "image":
        if output is None:
            raise ValueError("Image jobs require an explicit PNG output. Use tools/ore_picture.py image --out PATH.")
        generate(prompt, output, reference, log=log)
        return 0
    if mode == "model":
        from ore_model_fallback import model_local
        return model_local(reference, prompt, log=log, output=output)
    command = cli_command()
    sandbox = "read-only" if mode in ("research", "review", "reply") else "workspace-write"
    args = ["-a", "never", "exec", "--json", "--ephemeral", *(["-m", model] if model else []),
                "-c", "model_reasoning_effort=" + json.dumps(effort),
                "-s", sandbox, "-C", str(directory), "-c", 'web_search="live"' if mode == "research" else 'web_search="disabled"',
                "-c", 'shell_environment_policy.exclude=["OPENAI_API_KEY","CODEX_API_KEY","ANTHROPIC_API_KEY"]']
    if mode == "reply":
        args += ["--ignore-user-config", "--disable", "shell_tool", "--disable", "hooks",
                 "--disable", "multi_agent", "--disable", "multi_agent_v2"]
    images = reference if isinstance(reference, (list, tuple)) else [reference] if reference else []
    for image_path in images:
        args += ["--image", str(image_path)]
    if schema:
        args += ["--output-schema", str(schema)]
    if directory != ROOT:
        args.append("--skip-git-repo-check")
    if output:
        args += ["--output-last-message", str(output)]
    env = subscription_environment(command)
    options = dict(model=model or "unknown", input=prompt.encode("utf-8"), cwd=ROOT, timeout=timeout, log=log)
    invocation = command + ["-c", 'model_provider="openai"'] + args + ["-"]
    return run_worker(invocation, env=env, on_thread=on_thread, **options)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=("research", "image", "model", "ui", "worker", "review"))
    parser.add_argument("--model", choices=tuple(filter(None, {DEFAULT_MODEL, role("judge")})), help="Worker model for this assignment")
    parser.add_argument("--effort", choices=("low", "medium", "high", "xhigh", "max", "ultra"),
                        help="Worker reasoning effort for this assignment (default: medium)")
    parser.add_argument("--prompt-file", type=Path, help="UTF-8 assignment, or pipe it on stdin")
    parser.add_argument("--image", type=Path, help="Reference sheet for a modeling or UI assignment")
    parser.add_argument("--out", type=Path, help="New PNG path for image mode")
    args = parser.parse_args()
    if args.mode == "image" and (args.model or args.effort):
        parser.error("--model and --effort apply to Worker assignments")
    if args.mode == "ui" and args.image and not args.image.is_file():
        parser.error("--image must point to a readable UI reference")
    if args.mode == "image" and (not args.out or args.out.suffix.lower() != ".png"):
        parser.error("image requires --out pointing to a new PNG in the workspace")
    if args.mode == "model" and (not args.image or not args.image.is_file()):
        parser.error("model requires --image pointing to the assigned reference sheet")
    prompt = args.prompt_file.read_text(encoding="utf-8-sig") if args.prompt_file else sys.stdin.buffer.read().decode("utf-8-sig")
    if not prompt.strip():
        parser.error("provide the assignment")
    if args.mode == "image":
        output = args.out.resolve()
        if not output.is_relative_to(ROOT) or output.exists():
            parser.error("choose a new PNG path in the workspace")
        image(prompt, output, args.image)
        return 0
    reference = args.image.resolve() if args.mode in ("model", "ui", "review") and args.image else None
    return dispatch(args.mode, prompt, reference, args.model or (role("judge") if args.mode == "review" else DEFAULT_MODEL), args.effort or "medium")


if __name__ == "__main__":
    try:
        sys.exit(main())
    except HTTPError as error:
        sys.exit("Local Picture Maker returned HTTP %d" % error.code)
    except (OSError, RuntimeError, ValueError, KeyError, IndexError, subprocess.TimeoutExpired) as error:
        if isinstance(error, subprocess.TimeoutExpired):
            sys.exit("Worker assignment timed out")
        sys.exit(str(error))

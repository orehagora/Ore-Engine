"""Hand a reference-based 3D assignment to Local Modeller after a primary worker blocker."""
import argparse
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]

def blocker(message):
    weekly = r"(?:weekly|week(?:ly)? usage|7.day).{0,35}(?:limit|quota|allowance|cap)|(?:usage|rate) limit.{0,65}(?:week|7 days)"
    unavailable = r"reached|exhausted|hit|exceeded|resets?|try again|out of"
    if re.search(weekly, message, re.I) and re.search(unavailable, message, re.I):
        return "weekly_limit"
    refusal = r"(?:cannot|can.t|unable to|won.t|declin\w*|refus\w*|blocked|could not)"
    if re.search(refusal + r"[^.!?\n]{0,160}copyright|copyright[^.!?\n]{0,120}" + refusal, message, re.I):
        return "copyright_refusal"
    return None

def handoff(worker, reason, reference, task, log=None, output=None):
    if worker not in {"claude", "codex"} or reason not in {"weekly_limit", "copyright_refusal"}:
        raise ValueError("Unsupported modeling handoff")
    ref = Path(reference).resolve(strict=True)
    if not ref.is_relative_to(ROOT) or not task.strip():
        raise ValueError("A workspace reference and the original modeling task are required")
    print(f"Ore modelling handoff: {worker} -> Local Modeller ({reason})", file=log, flush=True)
    venv = ROOT / "work/local-ai/venv/Scripts/python.exe"
    env = {k:v for k,v in os.environ.items() if k not in {"OPENAI_API_KEY","CODEX_API_KEY","CLAUDE_CODE_OAUTH_TOKEN"} and not k.startswith("ANTHROPIC_")}
    with tempfile.TemporaryDirectory() as tmp:
        result_file = Path(tmp) / "result.json"
        rc = subprocess.run([str(venv), str(ROOT / "tools/local_ai/reviewed_prop.py"), str(ref), task,
                             "--worker", "local_modeller", "--result-file", str(result_file)], cwd=ROOT, env=env,
                            stdout=log, stderr=log, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0)).returncode
        if rc:
            return rc
        result = json.loads(result_file.read_text("utf-8"))
        result.update(primary=worker, reason=reason)
        (Path(result["results"]).parent / "handoff.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
        if output:
            Path(output).write_text(json.dumps(result), encoding="utf-8")
        print(json.dumps(result), file=log, flush=True)
        return 0

if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--worker", choices=("claude", "codex"), required=True)
    p.add_argument("--reason", choices=("weekly_limit", "copyright_refusal"), required=True)
    p.add_argument("--reference", type=Path, required=True)
    p.add_argument("--prompt-file", type=Path, required=True)
    a = p.parse_args()
    sys.exit(handoff(a.worker, a.reason, a.reference, a.prompt_file.read_text("utf-8-sig")))

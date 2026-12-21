"""Host-side verification of worker patches (not network-facing).

Usage: uv run --frozen python tools/dify-pipeline/gateway/verify.py REPORT_DIR

Applies REPORT_DIR/candidate.patch to a detached worktree at the report's
base commit, runs `rebrew test --no-promote` and lint, writes
REPORT_DIR/verification.json, and removes the worktree. Nothing is committed.
"""

from __future__ import annotations

import json
import os
import shutil
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import server  # noqa: E402


def verify(report_dir: Path, project: Path, originals: Path, work_root: Path,
           timeout: int = 900) -> dict:
    report = json.loads((report_dir / "report.json").read_text())
    job, fn = report["job"], report.get("function") or {}
    patch = report_dir / "candidate.patch"
    out: dict = {"report": report["id"], "base_commit": report.get("base_commit"), "steps": []}
    deadline = time.monotonic() + timeout

    def step(argv: list[str], cwd: Path) -> dict:
        left = int(deadline - time.monotonic())
        if left <= 0:
            raise TimeoutError("verification deadline exceeded")
        s = server.run(argv, cwd, left)
        out["steps"].append(s)
        return s

    wt = work_root / f"verify-{report['id']}"
    try:
        if not patch.is_file() or not fn.get("file") or not out["base_commit"]:
            raise RuntimeError("report has no patch, bound file or base commit")
        if step(["git", "worktree", "add", "--detach", str(wt), out["base_commit"]],
                project)["rc"] != 0:
            raise RuntimeError("worktree creation failed")
        (wt / "original").symlink_to(originals, target_is_directory=True)
        if step(["git", "apply", "--check", str(patch)], wt)["rc"] != 0:
            raise RuntimeError("patch does not apply")
        step(["git", "apply", str(patch)], wt)
        server.gate(job["target"], job["va"], fn["file"], wt, out, None, step)
    except (RuntimeError, TimeoutError, OSError) as e:
        out["verdict"], out["error"] = "ERROR", str(e)
    finally:
        if wt.exists():
            server.run(["git", "worktree", "remove", "--force", str(wt)], project, 120)
            shutil.rmtree(wt, ignore_errors=True)
        (report_dir / "verification.json").write_text(json.dumps(out, indent=2))
    return out


def main() -> None:
    root = Path(__file__).resolve().parents[3]
    project = Path(os.environ.get("PIPELINE_PROJECT", root)).resolve()
    out = verify(Path(sys.argv[1]).resolve(), project,
                 Path(os.environ.get("PIPELINE_ORIGINALS", project / "original")).resolve(),
                 Path(os.environ.get("PIPELINE_WORK_ROOT",
                                     root / "tools/dify-pipeline/.state/worktrees")).resolve())
    print(json.dumps({k: out.get(k) for k in ("report", "verdict", "status", "gates", "error")}))
    sys.exit(0 if out.get("verdict") == "ACCEPTED" else 1)


if __name__ == "__main__":
    main()

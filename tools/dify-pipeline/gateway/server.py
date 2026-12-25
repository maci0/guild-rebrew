"""Typed job gateway between Dify and Rebrew.

Dify calls this service through HTTP Request nodes or an OpenAPI custom tool.
Requests are typed and validated; every subprocess uses a fixed argv (no
shell, no caller-chosen commands). Jobs are time-bounded, run one at a time,
never write project metadata, and persist their reports and patches.

Modes (PIPELINE_MODE):
  worker  Container-safe. Copies a read-only source snapshot per job and runs
          rebrew-sr (lift, unblock search with wibo + CL.EXE from the pinned
          MSVC image). No Docker socket, git or rebrew.
  host    Bridge/loopback only. Detached git worktree per job; rebrew gates for
          `candidate` sources and `POST /v1/verify` of worker patches, which it
          reads from the shared report directory.

Gate (host): the source must be the file bound to MODULE.VA; the patch must be
nonempty and touch only that file; `rebrew test FILE --source-targets` runs on
the base and on the patch; every row must complete, none may fall, and the
requested row must be EXACT or RELOC; lint must pass with warnings as errors.
"""

from __future__ import annotations

import contextlib
import difflib
import hmac
import json
import os
import re
import shutil
import subprocess
import threading
import time
import tomllib
import uuid
from collections.abc import Callable
from dataclasses import dataclass, field, replace
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path, PurePosixPath
from typing import TYPE_CHECKING, Any

if TYPE_CHECKING:
    from typing import override
else:  # typing.override needs 3.12; the worker image ships 3.11

    def override(f: Callable[..., Any]) -> Callable[..., Any]:
        return f


JSON = dict[str, Any]
Step = Callable[[list[str], Path], JSON]

WORKER_ACTIONS = ("lift", "unblock")
HOST_ACTIONS = ("lift", "candidate")
VA_RE = re.compile(r"^0x[0-9a-fA-F]{1,8}$")
SRC_RE = re.compile(r"^src/[A-Za-z0-9_./-]{1,200}\.c$")
REPORT_RE = re.compile(r"^[0-9]{8}T[0-9]{6}-[0-9a-f]{8}$")
SHA_RE = re.compile(r"^[0-9a-f]{40}$")
MAX_BODY = 128 * 1024
MAX_CANDIDATE = 64 * 1024
MAX_PATCH = 256 * 1024
MAX_OUTPUT = 256 * 1024
ACCEPT = {"EXACT", "RELOC"}
# Byte classifications, strongest first (AGENTS.md); anything else is incomplete.
RANK = {
    "EXACT": 5,
    "RELOC": 4,
    "NEAR_MATCHING": 3,
    "SIZE_MISMATCH": 2,
    "STUB": 1,
    "COMPILE_ERROR": 0,
}
# rebrew-sr unblock knows these client modules by its own names.
SR_TARGETS = {"GOLDTL": "GOLDTL", "GOLD": "GOLD", "GOLDDETL": "GOLDDE"}
SNAPSHOT_COPY = ("src", "references")
UNBLOCK_ROOT = "src/Develop/Units/"
UNBLOCK_MAX_BYTES = 1600
UNBLOCK_RESERVED = {
    "d2_UpdateDependencyDiagram.c",
    "gm_GetElapsedMinutes.c",
    "gm_CalcActionCompletionTime.c",
}


def in_unblock_scope(file: str, size: int) -> bool:
    return (
        file.startswith(UNBLOCK_ROOT)
        and PurePosixPath(file).name not in UNBLOCK_RESERVED
        and 0 < size <= UNBLOCK_MAX_BYTES
    )


@dataclass(frozen=True)
class Target:
    """One allowlisted target from rebrew-project.toml."""

    binary: str
    module: str
    cflags: str


@dataclass(frozen=True)
class Config:
    """Gateway settings, read from PIPELINE_* environment variables."""

    mode: str
    project: Path  # host: git checkout; worker: read-only snapshot
    originals: Path
    work_root: Path
    report_root: Path
    base_rev: str
    rebrew_sr: Path | None
    token: str
    timeout: int = 900
    keep_worktrees: bool = False
    targets: dict[str, Target] = field(default_factory=dict)
    wibo: str = "/usr/local/bin/wibo"
    msvc: str = "/opt/msvc6.0-sp5-pp/VC98"
    unblock_timeout: int = 120

    @property
    def actions(self) -> tuple[str, ...]:
        """Job actions allowed in this mode."""
        return WORKER_ACTIONS if self.mode == "worker" else HOST_ACTIONS

    @classmethod
    def from_env(cls) -> Config:
        """Read and validate the configuration; exit on a bad mode or short token."""
        mode = os.environ.get("PIPELINE_MODE", "host")
        if mode not in ("host", "worker"):
            msg = "PIPELINE_MODE must be host or worker"
            raise SystemExit(msg)
        project = Path(os.environ["PIPELINE_PROJECT"]).resolve()
        sr = os.environ.get("PIPELINE_REBREW_SR")
        token = os.environ.get("PIPELINE_TOKEN", "")
        token_file = os.environ.get("PIPELINE_TOKEN_FILE")
        if token_file:
            token = Path(token_file).read_text().strip()
        if len(token) < 24:
            msg = "PIPELINE_TOKEN(_FILE) must hold at least 24 characters"
            raise SystemExit(msg)
        return cls(
            mode=mode,
            project=project,
            originals=Path(os.environ.get("PIPELINE_ORIGINALS", project / "original")).resolve(),
            work_root=Path(os.environ["PIPELINE_WORK_ROOT"]).resolve(),
            report_root=Path(os.environ["PIPELINE_REPORT_ROOT"]).resolve(),
            base_rev=os.environ.get("PIPELINE_BASE_REV", "origin/main"),
            rebrew_sr=Path(sr).resolve() if sr else None,
            token=token,
            timeout=int(os.environ.get("PIPELINE_TIMEOUT", "900")),
            keep_worktrees=os.environ.get("PIPELINE_KEEP_WORKTREES") == "1",
            targets=load_targets(project / "rebrew-project.toml"),
            wibo=os.environ.get("PIPELINE_WIBO", "/usr/local/bin/wibo"),
            msvc=os.environ.get("PIPELINE_MSVC", "/opt/msvc6.0-sp5-pp/VC98"),
            unblock_timeout=int(os.environ.get("PIPELINE_UNBLOCK_TIMEOUT", "120")),
        )


def load_targets(path: Path) -> dict[str, Target]:
    """Allowlist: exactly the targets configured in rebrew-project.toml."""
    data = tomllib.loads(path.read_text())
    base = data.get("compiler", {}).get("cflags", "/O2 /Gd")
    return {
        name: Target(t["binary"], t.get("module", ""), t.get("cflags", base))
        for name, t in data.get("targets", {}).items()
        if "binary" in t
    }


class FunctionIndex:
    """Lazy MODULE.0xVA -> {file, size, symbol} view of rebrew-functions.toml."""

    def __init__(self, project: Path) -> None:
        """Index PROJECT's function tables on first lookup."""
        self.project = project
        self._rows: dict[str, JSON] | None = None
        self._lock = threading.Lock()

    def get(self, module: str, va: str) -> JSON | None:
        """Row bound to MODULE at VA, or None."""
        with self._lock:
            if self._rows is None:
                rows: dict[str, JSON] = {}
                paths = [self.project / "rebrew-functions.toml"]
                frag = self.project / "rebrew-functions.d"
                if frag.is_dir():
                    paths += sorted(frag.glob("*.toml"))
                for p in paths:
                    for key, row in tomllib.loads(p.read_text()).items():
                        if isinstance(row, dict) and {"file", "size", "symbol"} <= row.keys():
                            rows[key] = {k: row[k] for k in ("file", "size", "symbol")}
                self._rows = rows
            return self._rows.get(f"{module}.0x{int(va, 16):08x}")


class ValidationError(ValueError):
    """A request field failed validation."""


@dataclass(frozen=True)
class Job:
    """A validated job request."""

    action: str
    target: str
    va: str
    source_path: str | None = None
    source: str | None = None


def parse_job(payload: object, cfg: Config) -> Job:
    if not isinstance(payload, dict):
        msg = "body must be a JSON object"
        raise ValidationError(msg)
    allowed = {"action", "target", "va", "source_path", "source"}
    extra = set(payload) - allowed
    if extra:
        msg = f"unknown fields: {sorted(extra)}"
        raise ValidationError(msg)
    action, target, va = payload.get("action"), payload.get("target"), payload.get("va")
    if action not in cfg.actions:
        msg = f"action must be one of {cfg.actions}"
        raise ValidationError(msg)
    if not isinstance(target, str) or target not in cfg.targets:
        msg = f"target must be one of {sorted(cfg.targets)}"
        raise ValidationError(msg)
    if not isinstance(va, str) or not VA_RE.match(va):
        msg = "va must match 0x[0-9a-f]{1,8}"
        raise ValidationError(msg)
    if action == "unblock" and cfg.targets[target].module not in SR_TARGETS:
        msg = f"unblock supports modules {sorted(SR_TARGETS)}"
        raise ValidationError(msg)
    source_path, source = payload.get("source_path"), payload.get("source")
    if action == "candidate":
        if not isinstance(source_path, str) or not SRC_RE.match(source_path):
            msg = "source_path must be src/<path>.c"
            raise ValidationError(msg)
        parts = PurePosixPath(source_path).parts
        if ".." in parts or any(p.startswith(".") for p in parts):
            msg = "source_path may not contain dot segments"
            raise ValidationError(msg)
        if not isinstance(source, str) or not source or len(source.encode()) > MAX_CANDIDATE:
            msg = f"source must be 1..{MAX_CANDIDATE} bytes"
            raise ValidationError(msg)
        if "\x00" in source:
            msg = "source may not contain NUL"
            raise ValidationError(msg)
        return Job(str(action), target, va.lower(), source_path, source)
    if source_path is not None or source is not None:
        msg = "source fields are only valid for action=candidate"
        raise ValidationError(msg)
    return Job(str(action), target, va.lower())


def parse_verify(payload: object) -> str:
    if not isinstance(payload, dict) or set(payload) != {"report_id"}:
        msg = 'body must be {"report_id": ...}'
        raise ValidationError(msg)
    rid = payload["report_id"]
    if not isinstance(rid, str) or not REPORT_RE.match(rid):
        msg = "report_id has the wrong format"
        raise ValidationError(msg)
    return rid


def run(argv: list[str], cwd: Path, timeout: int) -> JSON:
    """Run a fixed argv; never through a shell."""
    started = time.monotonic()
    env = {
        k: v for k, v in os.environ.items() if not k.startswith("PIPELINE_") and k != "VIRTUAL_ENV"
    }
    env["NO_COLOR"] = "1"
    try:
        p = subprocess.run(  # noqa: S603 - fixed argv built in this module, no shell
            argv,
            cwd=cwd,
            env=env,
            capture_output=True,
            text=True,
            timeout=timeout,
            stdin=subprocess.DEVNULL,
            check=False,
        )
        rc, out, err = p.returncode, p.stdout, p.stderr
    except subprocess.TimeoutExpired as e:
        raw = e.stdout
        out = raw.decode(errors="replace") if isinstance(raw, bytes) else (raw or "")
        rc, err = -1, "timeout"
    step: JSON = {
        "argv": argv,
        "rc": rc,
        "seconds": round(time.monotonic() - started, 2),
        "stdout": out[-MAX_OUTPUT:],
        "stderr": err[-MAX_OUTPUT:],
    }
    with contextlib.suppress(ValueError):
        step["json"] = json.loads(out)
    return step


def rebrew(*args: str) -> list[str]:
    return ["uv", "run", "--frozen", "--offline", "rebrew", "--no-input", "--no-color", *args]


def unified_patch(rel: str, before: str, after: str) -> str:
    """git-apply compatible patch for one file."""
    lines = difflib.unified_diff(
        before.splitlines(keepends=True), after.splitlines(keepends=True), f"a/{rel}", f"b/{rel}"
    )
    body = "".join(lines)
    return f"diff --git a/{rel} b/{rel}\n{body}" if body else ""


def patch_files(patch: str) -> set[str]:
    """Every path a patch names, including renames, modes and deletions."""
    names: set[str] = set()
    for line in patch.splitlines():
        if line.startswith("diff --git "):
            names.update(p[2:] for p in line.split()[2:4])
        elif line.startswith(("--- ", "+++ ")):
            p = line[4:].split("\t")[0]
            if p != "/dev/null":
                names.add(p[2:] if p[:2] in ("a/", "b/") else p)
        elif line.startswith(
            (
                "rename ",
                "copy ",
                "new file",
                "deleted file",
                "old mode",
                "new mode",
                "similarity",
                "Binary files",
                "GIT binary",
            )
        ):
            names.add("\0" + line)  # never equals a bound path
    return names


def measure(step: Step, wt: Path, rel: str) -> tuple[dict[str, str], list[str]]:
    """(target:va -> status, problems) from `rebrew test FILE --source-targets --json`."""
    s = step(rebrew("test", rel, "--source-targets", "--no-promote", "--json"), wt)
    doc = s.get("json")
    rows: dict[str, str] = {}
    problems: list[str] = []
    if not isinstance(doc, dict) or not isinstance(doc.get("targets"), dict):
        return rows, ["rebrew test returned no per-target JSON"]
    for name, outcome in doc["targets"].items():
        # A failed target keeps its rows under "result", beside "error".
        nested = outcome.get("result") if isinstance(outcome, dict) and "error" in outcome else None
        res = nested if isinstance(nested, dict) else outcome
        entries = res.get("results") if isinstance(res, dict) and "results" in res else [res]
        for r in entries if isinstance(entries, list) else [entries]:
            if not isinstance(r, dict):
                problems.append(f"{name}: malformed result")
            elif "skipped" in r and "status" not in r:
                continue
            elif not isinstance(r.get("va"), str) or r.get("status") not in RANK:
                problems.append(f"{name}: incomplete ({r.get('status')}: {r.get('message')})")
            else:
                rows[f"{name}:0x{int(r['va'], 16):08x}"] = r["status"]
    return rows, problems


class Pipeline:
    """Runs jobs and verifications one at a time."""

    def __init__(self, cfg: Config) -> None:
        """Bind CFG and its function index."""
        self.cfg = cfg
        self.lock = threading.Semaphore(1)  # one bounded job at a time
        self.functions = FunctionIndex(cfg.project)

    def _locked(self, fn: Callable[[], JSON]) -> JSON:
        if not self.lock.acquire(timeout=5):
            return {"state": "busy"}
        try:
            return fn()
        finally:
            self.lock.release()

    def execute(self, job: Job) -> JSON:
        """Run JOB and return its summary, or a busy state."""
        return self._locked(lambda: self._execute(job))

    def verify(self, report_id: str) -> JSON:
        """Gate the patch of REPORT_ID and return its summary, or a busy state."""
        return self._locked(lambda: self._verify(report_id))

    def _stepper(self, record: JSON) -> Step:
        deadline = time.monotonic() + self.cfg.timeout

        def step(argv: list[str], cwd: Path) -> JSON:
            left = int(deadline - time.monotonic())
            if left <= 0:
                msg = "job deadline exceeded"
                raise TimeoutError(msg)
            s = run(argv, cwd, left)
            record["steps"].append(s)
            return s

        return step

    def _cleanup(self, wt: Path) -> None:
        if wt.exists() and not self.cfg.keep_worktrees:
            if self.cfg.mode == "host":
                run(["git", "worktree", "remove", "--force", str(wt)], self.cfg.project, 120)
            shutil.rmtree(wt, ignore_errors=True)

    def _execute(self, job: Job) -> JSON:
        cfg = self.cfg
        job_id = time.strftime("%Y%m%dT%H%M%S") + "-" + uuid.uuid4().hex[:8]
        report_dir = cfg.report_root / job_id
        report_dir.mkdir(parents=True)
        wt = cfg.work_root / job_id
        report: JSON = {
            "id": job_id,
            "mode": cfg.mode,
            "job": {k: v for k, v in job.__dict__.items() if k != "source"},
            "steps": [],
        }
        step = self._stepper(report)
        try:
            if cfg.mode == "worker":
                self._worker_job(job, wt, report, report_dir, step)
            else:
                self._host_job(job, wt, report, report_dir, step)
        except (RuntimeError, TimeoutError, OSError) as e:
            report["verdict"] = "ERROR"
            report["error"] = str(e)
        finally:
            self._cleanup(wt)
            (report_dir / "report.json").write_text(json.dumps(report, indent=2))
        return summarize(report)

    # -- worker mode -------------------------------------------------------
    def _worker_job(self, job: Job, wt: Path, report: JSON, report_dir: Path, step: Step) -> None:
        cfg = self.cfg
        if cfg.rebrew_sr is None:
            msg = "rebrew-sr not configured"
            raise RuntimeError(msg)
        commit = cfg.project / "SNAPSHOT_COMMIT"
        report["base_commit"] = commit.read_text().strip() if commit.is_file() else None
        target = cfg.targets[job.target]
        binary = cfg.originals / Path(target.binary).relative_to("original")
        if job.action == "lift":
            s = step(
                [str(cfg.rebrew_sr), "lift-fn", "--pe", str(binary), "--va", job.va, "--json"],
                cfg.work_root,
            )
            doc = s.get("json")
            lifted = isinstance(doc, dict) and bool(doc.get("lifted"))
            report["verdict"] = "FAILED" if s["rc"] != 0 else "LIFTED" if lifted else "NOT_LIFTED"
            return
        meta = self.functions.get(target.module, job.va)
        if meta is None:
            msg = f"{target.module}.{job.va} has no source binding"
            raise RuntimeError(msg)
        rel = str(meta["file"])
        if not SRC_RE.fullmatch(rel) or not in_unblock_scope(rel, int(meta["size"])):
            msg = "bound function is outside the unattended Units scope"
            raise RuntimeError(msg)
        wt.mkdir(parents=True)
        for name in SNAPSHOT_COPY:
            if (cfg.project / name).is_dir():
                shutil.copytree(cfg.project / name, wt / name, symlinks=True)
        for f in cfg.project.glob("rebrew-*.toml"):
            (wt / f.name).symlink_to(f)
        before = (wt / rel).read_text(errors="surrogateescape")
        report["function"] = meta | {"module": target.module}
        s = step(
            [
                str(cfg.rebrew_sr),
                "unblock",
                "--file",
                str(wt / rel),
                "--pe",
                str(binary),
                "--va",
                job.va,
                "--size",
                str(meta["size"]),
                "--symbol",
                str(meta["symbol"]),
                "--project-dir",
                str(wt),
                "--symbols",
                str(wt / "rebrew-functions.toml"),
                "--target",
                SR_TARGETS[target.module],
                "--wibo",
                cfg.wibo,
                "--cl",
                f"{cfg.msvc}/Bin/CL.EXE",
                "--include-env",
                f"{cfg.msvc}/Include",
                "--cflags",
                f"/MT {target.cflags} /D_WIN32_WINNT=0x0400 /I{wt}/src/Develop",
                "--rounds",
                "2",
                "--beam",
                "4",
                "--timeout",
                str(cfg.unblock_timeout),
                "--iterate",
                "--max-passes",
                "0",
                "--profile",
                "--keep-sim",
                "--no-verify-rebrew",
                "--apply-best",
            ],
            wt,
        )
        after = (wt / rel).read_text(errors="surrogateescape")
        patch = unified_patch(rel, before, after)
        report["search_rc"] = s["rc"]
        if patch:
            (report_dir / "candidate.patch").write_text(patch, errors="surrogateescape")
            report["patch"] = "candidate.patch"
            report["verdict"] = "UNVERIFIED_PATCH"  # host /v1/verify decides
        else:
            report["verdict"] = "NO_CHANGE" if s["rc"] == 0 else "FAILED"

    # -- host mode ---------------------------------------------------------
    def _worktree(self, wt: Path, rev: str, step: Step) -> str:
        r = step(["git", "rev-parse", "--verify", rev + "^{commit}"], self.cfg.project)
        if r["rc"] != 0:
            msg = "base revision not found"
            raise RuntimeError(msg)
        commit = str(r["stdout"]).strip()
        if (
            step(["git", "worktree", "add", "--detach", str(wt), commit], self.cfg.project)["rc"]
            != 0
        ):
            msg = "worktree creation failed"
            raise RuntimeError(msg)
        (wt / "original").symlink_to(self.cfg.originals, target_is_directory=True)
        return commit

    def _bound_file(self, target: str, va: str) -> str:
        module = self.cfg.targets[target].module
        meta = self.functions.get(module, va)
        if meta is None or not SRC_RE.match(str(meta["file"])):
            msg = f"{module}.{va} has no source binding under src/"
            raise RuntimeError(msg)
        return str(meta["file"])

    def _host_job(self, job: Job, wt: Path, report: JSON, report_dir: Path, step: Step) -> None:
        cfg = self.cfg
        report["base_commit"] = self._worktree(wt, cfg.base_rev, step)
        if job.action == "lift":
            if cfg.rebrew_sr is None:
                msg = "rebrew-sr not configured"
                raise RuntimeError(msg)
            s = step(
                [
                    str(cfg.rebrew_sr),
                    "lift-fn",
                    "--pe",
                    str(wt / cfg.targets[job.target].binary),
                    "--va",
                    job.va,
                    "--json",
                ],
                wt,
            )
            report["verdict"] = "LIFTED" if s["rc"] == 0 else "FAILED"
            return
        rel = self._bound_file(job.target, job.va)
        if job.source_path != rel or job.source is None:
            report["verdict"] = "REJECTED"
            report["error"] = f"source_path must be the bound file {rel}"
            return
        before = (wt / rel).read_text(errors="surrogateescape")
        patch = unified_patch(rel, before, job.source)
        (report_dir / "candidate.patch").write_text(patch, errors="surrogateescape")
        report["patch"] = "candidate.patch"
        gate(job.target, job.va, rel, patch, wt, report, step)

    def _verify_report(self, report_id: str, out: JSON, wt: Path, step: Step) -> None:
        cfg = self.cfg
        rdir = cfg.report_root / report_id
        src = json.loads((rdir / "report.json").read_text())
        job = parse_job(
            {k: src.get("job", {}).get(k) for k in ("action", "target", "va")},
            replace(cfg, mode="worker"),
        )
        meta = self.functions.get(cfg.targets[job.target].module, job.va)
        if (
            job.action != "unblock"
            or meta is None
            or not in_unblock_scope(str(meta["file"]), int(meta["size"]))
        ):
            msg = "report is outside the unattended Units scope"
            raise RuntimeError(msg)
        out["job"] = job.__dict__
        pfile = rdir / "candidate.patch"
        if not pfile.is_file():
            out["verdict"] = "NO_PATCH"  # worker found nothing; smoke no-op
            return
        if pfile.stat().st_size > MAX_PATCH:
            msg = "patch too large"
            raise RuntimeError(msg)
        patch = pfile.read_text(errors="surrogateescape")
        base = str(src.get("base_commit") or "")
        if not SHA_RE.match(base):
            msg = "report base_commit is not a commit id"
            raise RuntimeError(msg)
        if step(["git", "merge-base", "--is-ancestor", base, cfg.base_rev], cfg.project)["rc"] != 0:
            msg = f"base_commit is not on {cfg.base_rev}"
            raise RuntimeError(msg)
        out["base_commit"] = self._worktree(wt, base, step)
        gate(job.target, job.va, self._bound_file(job.target, job.va), patch, wt, out, step)

    def _verify(self, report_id: str) -> JSON:
        cfg = self.cfg
        out: JSON = {"id": report_id, "mode": "verify", "steps": []}
        verified = cfg.work_root / "results" / report_id
        wt = cfg.work_root / f"verify-{report_id}"
        step = self._stepper(out)
        try:
            self._verify_report(report_id, out, wt, step)
        except (RuntimeError, TimeoutError, OSError, ValueError) as e:
            out["verdict"] = "ERROR"
            out["error"] = str(e)
        finally:
            self._cleanup(wt)
            if out.get("verdict") not in (None, "NO_PATCH"):
                verified.mkdir(parents=True, exist_ok=True)
                receipt = verified / "verification.json.tmp"
                receipt.write_text(json.dumps(out, indent=2))
                receipt.replace(verified / "verification.json")
        return summarize(out)


def gate(target: str, va: str, rel: str, patch: str, wt: Path, report: JSON, step: Step) -> None:
    """Accept only a nonempty single-file patch that keeps every row and matches VA."""
    report["bound_file"] = rel
    if not patch:
        report["verdict"] = "REJECTED"
        report["error"] = "patch is empty"
        return
    if patch_files(patch) != {rel}:
        report["verdict"] = "REJECTED"
        report["error"] = f"patch must change only {rel}"
        return
    base_rows, base_problems = measure(step, wt, rel)
    (wt / "candidate.patch").write_text(patch, errors="surrogateescape")
    if step(["git", "apply", "--check", "candidate.patch"], wt)["rc"] != 0:
        report["verdict"] = "REJECTED"
        report["error"] = "patch does not apply"
        return
    if step(["git", "apply", "candidate.patch"], wt)["rc"] != 0:
        report["verdict"] = "ERROR"
        report["error"] = "could not apply the checked patch"
        return
    (wt / "candidate.patch").unlink()
    rows, problems = measure(step, wt, rel)
    key = f"{target}:0x{int(va, 16):08x}"
    report["baseline"], report["result"] = base_rows, rows
    # A row that does not compile is never kept, even when it did not before.
    falls = sorted(
        k
        for k, s in base_rows.items()
        if rows.get(k) == "COMPILE_ERROR" or RANK.get(rows.get(k, ""), 0) < RANK[s]
    )
    # .agents/ is untracked; regenerate it so lint does not report W033.
    step(rebrew("init", "--refresh-agents", "--json"), wt)
    lint = step(rebrew("lint", "--target", target, "--warnings-as-errors", rel), wt)
    gates = {
        "complete": not base_problems
        and not problems
        and key in base_rows
        and set(rows) == set(base_rows),
        "target_matches": rows.get(key) in ACCEPT,
        # A patch must raise the requested row; cosmetic edits earn nothing.
        "improves": RANK.get(rows.get(key, ""), 0) > RANK.get(base_rows.get(key, ""), 0),
        "no_falls": not falls,
        "lint": lint["rc"] == 0,
    }
    report.update(status=rows.get(key), gates=gates, falls=falls, problems=base_problems + problems)
    if not gates["complete"]:
        report["verdict"] = "BLOCKED"  # a check did not run; never a pass
    else:
        report["verdict"] = "ACCEPTED" if all(gates.values()) else "REJECTED"


def summarize(report: JSON) -> JSON:
    """Compact response for the workflow; the full report stays on disk."""
    tail = [
        {
            "argv": s["argv"][-6:],
            "rc": s["rc"],
            "stdout": s["stdout"][-2000:],
            "stderr": s["stderr"][-1000:],
        }
        for s in report.get("steps", [])[-2:]
    ]
    keys = (
        "id",
        "mode",
        "verdict",
        "status",
        "gates",
        "falls",
        "problems",
        "baseline",
        "result",
        "patch",
        "bound_file",
        "function",
        "base_commit",
        "error",
    )
    return {k: report[k] for k in keys if k in report} | {"steps": tail}


def openapi(cfg: Config, server_url: str) -> JSON:
    props: JSON = {
        "action": {"type": "string", "enum": list(cfg.actions)},
        "target": {"type": "string", "enum": sorted(cfg.targets)},
        "va": {"type": "string", "pattern": VA_RE.pattern},
    }
    if "candidate" in cfg.actions:
        props["source_path"] = {"type": "string", "pattern": SRC_RE.pattern}
        props["source"] = {"type": "string", "maxLength": MAX_CANDIDATE}
    obj = {"application/json": {"schema": {"type": "object"}}}
    paths: JSON = {
        "/v1/jobs": {
            "post": {
                "operationId": "run_job",
                "summary": f"Run one bounded job: {', '.join(cfg.actions)}.",
                "requestBody": {
                    "required": True,
                    "content": {
                        "application/json": {
                            "schema": {
                                "type": "object",
                                "additionalProperties": False,
                                "required": ["action", "target", "va"],
                                "properties": props,
                            }
                        }
                    },
                },
                "responses": {"200": {"description": "Job summary", "content": obj}},
            }
        }
    }
    if cfg.mode == "host":
        paths["/v1/verify"] = {
            "post": {
                "operationId": "verify_report",
                "summary": "Gate a worker patch from the shared report directory.",
                "requestBody": {
                    "required": True,
                    "content": {
                        "application/json": {
                            "schema": {
                                "type": "object",
                                "additionalProperties": False,
                                "required": ["report_id"],
                                "properties": {
                                    "report_id": {"type": "string", "pattern": REPORT_RE.pattern}
                                },
                            }
                        }
                    },
                },
                "responses": {"200": {"description": "Verification summary", "content": obj}},
            }
        }
    return {
        "openapi": "3.1.0",
        "info": {"title": f"guild-rebrew pipeline ({cfg.mode})", "version": "1.2.0"},
        "servers": [{"url": server_url}],
        "paths": paths,
        "components": {"securitySchemes": {"bearer": {"type": "http", "scheme": "bearer"}}},
        "security": [{"bearer": []}],
    }


def make_handler(pipeline: Pipeline, server_url: str) -> type[BaseHTTPRequestHandler]:
    cfg = pipeline.cfg
    job_id_re = re.compile(r"^/v1/jobs/([0-9]{8}T[0-9]{6}-[0-9a-f]{8})(/candidate\.patch)?$")

    class Handler(BaseHTTPRequestHandler):
        def _send(self, code: int, body: object, ctype: str = "application/json") -> None:
            data = body.encode() if isinstance(body, str) else json.dumps(body).encode()
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(data)))
            self.end_headers()
            self.wfile.write(data)

        def _authorized(self) -> bool:
            got = self.headers.get("Authorization", "")
            return hmac.compare_digest(got.encode(), f"Bearer {cfg.token}".encode())

        def do_GET(self) -> None:
            if self.path == "/healthz":
                self._send(
                    200,
                    {
                        "ok": True,
                        "mode": cfg.mode,
                        "actions": cfg.actions,
                        "targets": sorted(cfg.targets),
                    },
                )
                return
            if self.path == "/openapi.json":
                self._send(200, openapi(cfg, server_url))
                return
            if not self._authorized():
                self._send(401, {"error": "unauthorized"})
                return
            if m := job_id_re.match(self.path):
                d = cfg.report_root / m.group(1)
                if m.group(2) and (d / "candidate.patch").is_file():
                    self._send(200, (d / "candidate.patch").read_text(), "text/x-diff")
                    return
                if not m.group(2) and (d / "report.json").is_file():
                    self._send(200, json.loads((d / "report.json").read_text()))
                    return
            self._send(404, {"error": "not found"})

        def do_POST(self) -> None:
            if self.path not in ("/v1/jobs", "/v1/verify") or (
                self.path == "/v1/verify" and cfg.mode != "host"
            ):
                self._send(404, {"error": "not found"})
                return
            if not self._authorized():
                self._send(401, {"error": "unauthorized"})
                return
            try:
                length = int(self.headers.get("Content-Length") or 0)
            except ValueError:
                self._send(400, {"error": "invalid Content-Length"})
                return
            if length <= 0 or length > MAX_BODY:
                self._send(413, {"error": f"body must be 1..{MAX_BODY} bytes"})
                return
            try:
                payload = json.loads(self.rfile.read(length))
                if self.path == "/v1/verify":
                    result = pipeline.verify(parse_verify(payload))
                else:
                    result = pipeline.execute(parse_job(payload, cfg))
            except ValueError as e:  # includes ValidationError and bad JSON
                self._send(422, {"error": str(e)})
                return
            except OSError:
                self._send(500, {"error": "could not persist job artifacts"})
                return
            self._send(503 if result.get("state") == "busy" else 200, result)

        @override
        def log_message(self, format: str, *args: object) -> None:  # noqa: A002 - base signature
            print(f"{self.address_string()} {format % args}", flush=True)

    return Handler


def main() -> None:
    cfg = Config.from_env()
    cfg.work_root.mkdir(parents=True, exist_ok=True)
    cfg.report_root.mkdir(parents=True, exist_ok=True)
    host = os.environ.get("PIPELINE_HOST", "127.0.0.1")
    port = int(os.environ.get("PIPELINE_PORT", "8765"))
    url = os.environ.get("PIPELINE_PUBLIC_URL", f"http://{host}:{port}")
    server = ThreadingHTTPServer((host, port), make_handler(Pipeline(cfg), url))
    print(f"{cfg.mode} listening on {host}:{port}; actions={cfg.actions}", flush=True)
    server.serve_forever()


if __name__ == "__main__":
    main()

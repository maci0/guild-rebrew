"""Typed job gateway between Dify and Rebrew.

Dify calls this service through HTTP Request nodes or an OpenAPI custom tool.
Requests are typed and validated; every subprocess uses a fixed argv (no
shell, no caller-chosen commands). Jobs are time-bounded, run one at a time,
never write project metadata, and persist `report.json` plus any patch.

Modes (PIPELINE_MODE):
  worker  Container-safe. Reads a read-only source snapshot, copies it per job,
          runs rebrew-sr (lift, unblock search with wibo + CL.EXE from the
          pinned MSVC image). No Docker socket, no git, no rebrew.
  host    Loopback-only. Detached git worktree per job; rebrew test/diff,
          candidate gates. Needs the configured rebrew compile backend.
Patches from worker jobs are verified on the host with verify.py.
"""

from __future__ import annotations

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
from dataclasses import dataclass, field
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path, PurePosixPath

WORKER_ACTIONS = ("lift", "unblock")
HOST_ACTIONS = ("lift", "test", "diff", "candidate")
VA_RE = re.compile(r"^0x[0-9a-fA-F]{1,8}$")
SRC_RE = re.compile(r"^src/[A-Za-z0-9_./-]{1,200}\.c$")
MAX_BODY = 128 * 1024
MAX_CANDIDATE = 64 * 1024
MAX_OUTPUT = 256 * 1024
ACCEPT = {"EXACT", "RELOC"}
# rebrew-sr unblock knows these client modules by its own names.
SR_TARGETS = {"GOLDTL": "GOLDTL", "GOLD": "GOLD", "GOLDDETL": "GOLDDE"}
SNAPSHOT_COPY = ("src", "references")


@dataclass(frozen=True)
class Target:
    binary: str
    module: str
    cflags: str


@dataclass(frozen=True)
class Config:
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
        return WORKER_ACTIONS if self.mode == "worker" else HOST_ACTIONS

    @classmethod
    def from_env(cls) -> "Config":
        mode = os.environ.get("PIPELINE_MODE", "host")
        if mode not in ("host", "worker"):
            raise SystemExit("PIPELINE_MODE must be host or worker")
        project = Path(os.environ["PIPELINE_PROJECT"]).resolve()
        sr = os.environ.get("PIPELINE_REBREW_SR")
        token = os.environ.get("PIPELINE_TOKEN", "")
        if len(token) < 24:
            raise SystemExit("PIPELINE_TOKEN must be at least 24 characters")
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

    def __init__(self, project: Path):
        self.project = project
        self._rows: dict[str, dict] | None = None
        self._lock = threading.Lock()

    def get(self, module: str, va: str) -> dict | None:
        with self._lock:
            if self._rows is None:
                self._rows = {}
                paths = [self.project / "rebrew-functions.toml"]
                frag = self.project / "rebrew-functions.d"
                if frag.is_dir():
                    paths += sorted(frag.glob("*.toml"))
                for p in paths:
                    for key, row in tomllib.loads(p.read_text()).items():
                        if isinstance(row, dict) and {"file", "size", "symbol"} <= row.keys():
                            self._rows[key] = {k: row[k] for k in ("file", "size", "symbol")}
        return self._rows.get(f"{module}.0x{int(va, 16):08x}")


class ValidationError(ValueError):
    pass


@dataclass(frozen=True)
class Job:
    action: str
    target: str
    va: str
    source_path: str | None = None
    source: str | None = None


def parse_job(payload: object, cfg: Config) -> Job:
    if not isinstance(payload, dict):
        raise ValidationError("body must be a JSON object")
    allowed = {"action", "target", "va", "source_path", "source"}
    extra = set(payload) - allowed
    if extra:
        raise ValidationError(f"unknown fields: {sorted(extra)}")
    action, target, va = payload.get("action"), payload.get("target"), payload.get("va")
    if action not in cfg.actions:
        raise ValidationError(f"action must be one of {cfg.actions}")
    if target not in cfg.targets:
        raise ValidationError(f"target must be one of {sorted(cfg.targets)}")
    if not isinstance(va, str) or not VA_RE.match(va):
        raise ValidationError("va must match 0x[0-9a-f]{1,8}")
    if action == "unblock" and cfg.targets[target].module not in SR_TARGETS:
        raise ValidationError(f"unblock supports modules {sorted(SR_TARGETS)}")
    source_path, source = payload.get("source_path"), payload.get("source")
    if action == "candidate":
        if not isinstance(source_path, str) or not SRC_RE.match(source_path):
            raise ValidationError("source_path must be src/<path>.c")
        parts = PurePosixPath(source_path).parts
        if ".." in parts or any(p.startswith(".") for p in parts):
            raise ValidationError("source_path may not contain dot segments")
        if not isinstance(source, str) or not source or len(source.encode()) > MAX_CANDIDATE:
            raise ValidationError(f"source must be 1..{MAX_CANDIDATE} bytes")
        if "\x00" in source:
            raise ValidationError("source may not contain NUL")
    elif source_path is not None or source is not None:
        raise ValidationError("source fields are only valid for action=candidate")
    return Job(action, target, va.lower(), source_path, source)


def run(argv: list[str], cwd: Path, timeout: int) -> dict:
    """Run a fixed argv; never through a shell."""
    started = time.monotonic()
    env = {k: v for k, v in os.environ.items()
           if not k.startswith("PIPELINE_") and k != "VIRTUAL_ENV"}
    env["NO_COLOR"] = "1"
    try:
        p = subprocess.run(argv, cwd=cwd, env=env, capture_output=True, text=True,
                           timeout=timeout, stdin=subprocess.DEVNULL, check=False)
        rc, out, err = p.returncode, p.stdout, p.stderr
    except subprocess.TimeoutExpired as e:
        out = e.stdout.decode(errors="replace") if isinstance(e.stdout, bytes) else (e.stdout or "")
        rc, err = -1, "timeout"
    step = {"argv": argv, "rc": rc, "seconds": round(time.monotonic() - started, 2),
            "stdout": out[-MAX_OUTPUT:], "stderr": err[-MAX_OUTPUT:]}
    try:
        step["json"] = json.loads(out)
    except (ValueError, TypeError):
        pass
    return step


def rebrew(*args: str) -> list[str]:
    return ["uv", "run", "--frozen", "--offline", "rebrew", "--no-input", "--no-color", *args]


def find_status(obj: object) -> str | None:
    """First STATUS-like verdict in rebrew JSON output."""
    if isinstance(obj, dict):
        for key in ("status", "STATUS", "verdict"):
            v = obj.get(key)
            if isinstance(v, str) and v.isupper():
                return v
        for v in obj.values():
            if (s := find_status(v)) is not None:
                return s
    elif isinstance(obj, list):
        for v in obj:
            if (s := find_status(v)) is not None:
                return s
    return None


def unified_patch(rel: str, before: str, after: str) -> str:
    """git-apply compatible patch for one file."""
    lines = difflib.unified_diff(before.splitlines(keepends=True), after.splitlines(keepends=True),
                                 f"a/{rel}", f"b/{rel}")
    body = "".join(lines)
    return f"diff --git a/{rel} b/{rel}\n{body}" if body else ""


class Pipeline:
    def __init__(self, cfg: Config):
        self.cfg = cfg
        self.lock = threading.Semaphore(1)  # one bounded job at a time
        self.functions = FunctionIndex(cfg.project)

    def execute(self, job: Job) -> dict:
        if not self.lock.acquire(timeout=5):
            return {"state": "busy"}
        try:
            return self._execute(job)
        finally:
            self.lock.release()

    def _execute(self, job: Job) -> dict:
        cfg = self.cfg
        job_id = time.strftime("%Y%m%dT%H%M%S") + "-" + uuid.uuid4().hex[:8]
        report_dir = cfg.report_root / job_id
        report_dir.mkdir(parents=True)
        wt = cfg.work_root / job_id
        report: dict = {"id": job_id, "mode": cfg.mode, "job": job.__dict__ | {"source": None},
                        "steps": []}
        deadline = time.monotonic() + cfg.timeout

        def step(argv: list[str], cwd: Path) -> dict:
            left = int(deadline - time.monotonic())
            if left <= 0:
                raise TimeoutError("job deadline exceeded")
            s = run(argv, cwd, left)
            report["steps"].append(s)
            return s

        try:
            if cfg.mode == "worker":
                self._worker_job(job, wt, report, report_dir, step)
            else:
                self._host_job(job, wt, report, report_dir, step)
        except (RuntimeError, TimeoutError, OSError) as e:
            report["verdict"] = "ERROR"
            report["error"] = str(e)
        finally:
            if wt.exists() and not cfg.keep_worktrees:
                if cfg.mode == "host":
                    run(["git", "worktree", "remove", "--force", str(wt)], cfg.project, 120)
                shutil.rmtree(wt, ignore_errors=True)
            (report_dir / "report.json").write_text(json.dumps(report, indent=2))
        return summarize(report)

    # -- worker mode -------------------------------------------------------
    def _worker_job(self, job: Job, wt: Path, report: dict, report_dir: Path, step) -> None:
        cfg = self.cfg
        if cfg.rebrew_sr is None:
            raise RuntimeError("rebrew-sr not configured")
        commit = cfg.project / "SNAPSHOT_COMMIT"
        report["base_commit"] = commit.read_text().strip() if commit.is_file() else None
        target = cfg.targets[job.target]
        binary = cfg.originals / Path(target.binary).relative_to("original")
        if job.action == "lift":
            s = step([str(cfg.rebrew_sr), "lift-fn", "--pe", str(binary), "--va", job.va,
                      "--json"], cfg.work_root)
            report["verdict"] = "LIFTED" if s.get("json", {}).get("lifted") else "NOT_LIFTED"
            if s["rc"] != 0:
                report["verdict"] = "FAILED"
            return
        meta = self.functions.get(target.module, job.va)
        if meta is None:
            raise RuntimeError(f"{target.module}.{job.va} has no source binding")
        rel = meta["file"]
        if not SRC_RE.match(rel):
            raise RuntimeError("bound source is outside src/")
        wt.mkdir(parents=True)
        for name in SNAPSHOT_COPY:
            if (cfg.project / name).is_dir():
                shutil.copytree(cfg.project / name, wt / name, symlinks=True)
        for f in cfg.project.glob("rebrew-*.toml"):
            (wt / f.name).symlink_to(f)
        before = (wt / rel).read_text(errors="surrogateescape")
        report["function"] = meta | {"module": target.module}
        s = step([str(cfg.rebrew_sr), "unblock", "--file", str(wt / rel), "--pe", str(binary),
                  "--va", job.va, "--size", str(meta["size"]), "--symbol", meta["symbol"],
                  "--project-dir", str(wt), "--target", SR_TARGETS[target.module],
                  "--wibo", cfg.wibo, "--cl", f"{cfg.msvc}/Bin/CL.EXE",
                  "--include-env", f"{cfg.msvc}/Include",
                  "--cflags", f"/MT {target.cflags} /D_WIN32_WINNT=0x0400 /I{wt}/src/Develop",
                  "--rounds", "2", "--beam", "4", "--timeout", str(cfg.unblock_timeout),
                  "--no-verify-rebrew", "--apply-best"], wt)
        after = (wt / rel).read_text(errors="surrogateescape")
        patch = unified_patch(rel, before, after)
        report["search_rc"] = s["rc"]
        if patch:
            (report_dir / "candidate.patch").write_text(patch, errors="surrogateescape")
            report["patch"] = "candidate.patch"
            report["verdict"] = "IMPROVED"  # unverified until verify.py runs on the host
        else:
            report["verdict"] = "NO_CHANGE" if s["rc"] == 0 else "FAILED"

    # -- host mode ---------------------------------------------------------
    def _host_job(self, job: Job, wt: Path, report: dict, report_dir: Path, step) -> None:
        cfg = self.cfg
        rev = step(["git", "rev-parse", "--verify", cfg.base_rev + "^{commit}"], cfg.project)
        if rev["rc"] != 0:
            raise RuntimeError("base revision not found")
        report["base_commit"] = rev["stdout"].strip()
        if step(["git", "worktree", "add", "--detach", str(wt), report["base_commit"]],
                cfg.project)["rc"] != 0:
            raise RuntimeError("worktree creation failed")
        (wt / "original").symlink_to(cfg.originals, target_is_directory=True)
        binary = wt / cfg.targets[job.target].binary
        if job.action == "lift":
            if cfg.rebrew_sr is None:
                raise RuntimeError("rebrew-sr not configured")
            s = step([str(cfg.rebrew_sr), "lift-fn", "--pe", str(binary), "--va", job.va,
                      "--json"], wt)
            report["verdict"] = "LIFTED" if s["rc"] == 0 else "FAILED"
            return
        if job.action == "diff":
            step(rebrew("diff", job.va, "--target", job.target, "--json"), wt)
            report["verdict"] = "REPORTED"
            return
        if job.action == "candidate":
            dest = (wt / job.source_path).resolve()
            if not dest.is_relative_to((wt / "src").resolve()):
                raise RuntimeError("source_path escapes src/")
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(job.source)
        gate(job.target, job.va, job.source_path if job.action == "candidate" else None,
             wt, report, report_dir, step)


def gate(target: str, va: str, source_path: str | None, wt: Path, report: dict,
         report_dir: Path | None, step) -> None:
    """rebrew test --no-promote (+ lint and patch for changed sources)."""
    s = step(rebrew("test", va, "--target", target, "--no-promote", "--json"), wt)
    status = find_status(s.get("json"))
    report["status"] = status
    gates = {"compile_and_compare": status in ACCEPT}
    if source_path:
        # .agents/ is untracked; regenerate it so lint does not report W033.
        step(rebrew("init", "--refresh-agents", "--json"), wt)
        lint = step(rebrew("lint", "--target", target, "--warnings-as-errors", source_path), wt)
        gates["lint"] = lint["rc"] == 0
        if report_dir is not None:
            patch = step(["git", "diff", "--no-color", "--", "src"], wt)["stdout"]
            if not patch:  # new file
                step(["git", "add", "-N", "--", source_path], wt)
                patch = step(["git", "diff", "--no-color", "--", "src"], wt)["stdout"]
            (report_dir / "candidate.patch").write_text(patch)
            report["patch"] = "candidate.patch"
    report["gates"] = gates
    if status in (None, "NOT_RUN"):
        report["verdict"] = "BLOCKED"  # toolchain did not run; not a verdict
    else:
        report["verdict"] = "ACCEPTED" if all(gates.values()) else "REJECTED"


def summarize(report: dict) -> dict:
    """Compact response for the workflow; the full report stays on disk."""
    tail = [{"argv": s["argv"][-6:], "rc": s["rc"], "json": s.get("json"),
             "stdout": s["stdout"][-3000:], "stderr": s["stderr"][-2000:]}
            for s in report["steps"][-3:]]
    keys = ("id", "mode", "verdict", "status", "gates", "patch", "function", "base_commit",
            "error")
    return {k: report.get(k) for k in keys} | {"steps": tail}


def openapi(cfg: Config, server_url: str) -> dict:
    props: dict = {
        "action": {"type": "string", "enum": list(cfg.actions)},
        "target": {"type": "string", "enum": sorted(cfg.targets)},
        "va": {"type": "string", "pattern": VA_RE.pattern},
    }
    if "candidate" in cfg.actions:
        props["source_path"] = {"type": "string", "pattern": SRC_RE.pattern}
        props["source"] = {"type": "string", "maxLength": MAX_CANDIDATE}
    return {
        "openapi": "3.1.0",
        "info": {"title": f"guild-rebrew pipeline ({cfg.mode})", "version": "1.1.0"},
        "servers": [{"url": server_url}],
        "paths": {"/v1/jobs": {"post": {
            "operationId": "run_job",
            "summary": f"Run one bounded job: {', '.join(cfg.actions)}.",
            "requestBody": {"required": True, "content": {"application/json": {"schema": {
                "type": "object", "additionalProperties": False,
                "required": ["action", "target", "va"], "properties": props}}}},
            "responses": {"200": {"description": "Job summary",
                                  "content": {"application/json": {"schema": {"type": "object"}}}}},
        }}},
        "components": {"securitySchemes": {"bearer": {"type": "http", "scheme": "bearer"}}},
        "security": [{"bearer": []}],
    }


def make_handler(pipeline: Pipeline, server_url: str):
    cfg = pipeline.cfg
    job_id_re = re.compile(r"^/v1/jobs/([0-9T]{15}-[0-9a-f]{8})(/candidate\.patch)?$")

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
                return self._send(200, {"ok": True, "mode": cfg.mode, "actions": cfg.actions,
                                        "targets": sorted(cfg.targets)})
            if self.path == "/openapi.json":
                return self._send(200, openapi(cfg, server_url))
            if not self._authorized():
                return self._send(401, {"error": "unauthorized"})
            if m := job_id_re.match(self.path):
                d = cfg.report_root / m.group(1)
                if m.group(2) and (d / "candidate.patch").is_file():
                    return self._send(200, (d / "candidate.patch").read_text(), "text/x-diff")
                if not m.group(2) and (d / "report.json").is_file():
                    return self._send(200, json.loads((d / "report.json").read_text()))
            self._send(404, {"error": "not found"})

        def do_POST(self) -> None:
            if self.path != "/v1/jobs":
                return self._send(404, {"error": "not found"})
            if not self._authorized():
                return self._send(401, {"error": "unauthorized"})
            length = int(self.headers.get("Content-Length") or 0)
            if length <= 0 or length > MAX_BODY:
                return self._send(413, {"error": f"body must be 1..{MAX_BODY} bytes"})
            try:
                job = parse_job(json.loads(self.rfile.read(length)), cfg)
            except (ValidationError, ValueError) as e:
                return self._send(422, {"error": str(e)})
            result = pipeline.execute(job)
            self._send(503 if result.get("state") == "busy" else 200, result)

        def log_message(self, fmt: str, *args: object) -> None:
            print(f"{self.address_string()} {fmt % args}", flush=True)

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

"""Typed job gateway between Dify and Rebrew.

Dify calls this service through an OpenAPI custom tool. Requests are typed and
validated; every subprocess uses a fixed argv (no shell, no caller-chosen
commands). Each job runs in a detached git worktree, is time-bounded, never
writes metadata (`--no-promote`), and persists its report and patch.
"""

from __future__ import annotations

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

ACTIONS = ("lift", "test", "diff", "candidate")
VA_RE = re.compile(r"^0x[0-9a-fA-F]{1,8}$")
SRC_RE = re.compile(r"^src/[A-Za-z0-9_./-]{1,200}\.c$")
MAX_BODY = 128 * 1024
MAX_CANDIDATE = 64 * 1024
MAX_OUTPUT = 256 * 1024
ACCEPT = {"EXACT", "RELOC"}


@dataclass(frozen=True)
class Config:
    project: Path  # source checkout providing git objects (read only)
    originals: Path  # reference binaries, symlinked into each job worktree
    work_root: Path
    report_root: Path
    base_rev: str
    rebrew_sr: Path | None
    token: str
    timeout: int = 900
    keep_worktrees: bool = False
    targets: dict[str, str] = field(default_factory=dict)  # name -> binary

    @classmethod
    def from_env(cls) -> "Config":
        project = Path(os.environ["PIPELINE_PROJECT"]).resolve()
        sr = os.environ.get("PIPELINE_REBREW_SR")
        token = os.environ.get("PIPELINE_TOKEN", "")
        if len(token) < 24:
            raise SystemExit("PIPELINE_TOKEN must be at least 24 characters")
        return cls(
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
        )


def load_targets(path: Path) -> dict[str, str]:
    """Allowlist: exactly the targets configured in rebrew-project.toml."""
    data = tomllib.loads(path.read_text())
    return {name: t["binary"] for name, t in data.get("targets", {}).items() if "binary" in t}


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
    if action not in ACTIONS:
        raise ValidationError(f"action must be one of {ACTIONS}")
    if target not in cfg.targets:
        raise ValidationError(f"target must be one of {sorted(cfg.targets)}")
    if not isinstance(va, str) or not VA_RE.match(va):
        raise ValidationError("va must match 0x[0-9a-f]{1,8}")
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
        rc, out, err = -1, (e.stdout or b"").decode(errors="replace") if isinstance(e.stdout, bytes) else (e.stdout or ""), "timeout"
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


class Pipeline:
    def __init__(self, cfg: Config):
        self.cfg = cfg
        self.lock = threading.Semaphore(1)  # one bounded job at a time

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
        report: dict = {"id": job_id, "job": job.__dict__ | {"source": None}, "steps": []}
        deadline = time.monotonic() + cfg.timeout

        def step(argv: list[str], cwd: Path) -> dict:
            left = int(deadline - time.monotonic())
            if left <= 0:
                raise TimeoutError("job deadline exceeded")
            s = run(argv, cwd, left)
            report["steps"].append(s)
            return s

        try:
            rev = step(["git", "rev-parse", "--verify", cfg.base_rev + "^{commit}"], cfg.project)
            if rev["rc"] != 0:
                raise RuntimeError("base revision not found")
            report["base_commit"] = rev["stdout"].strip()
            if step(["git", "worktree", "add", "--detach", str(wt), report["base_commit"]],
                    cfg.project)["rc"] != 0:
                raise RuntimeError("worktree creation failed")
            (wt / "original").symlink_to(cfg.originals, target_is_directory=True)
            binary = wt / cfg.targets[job.target]

            if job.action == "lift":
                if cfg.rebrew_sr is None:
                    raise RuntimeError("rebrew-sr not configured")
                s = step([str(cfg.rebrew_sr), "lift-fn", "--pe", str(binary), "--va", job.va,
                          "--json"], wt)
                report["verdict"] = "LIFTED" if s["rc"] == 0 else "FAILED"
            elif job.action == "diff":
                step(rebrew("diff", job.va, "--target", job.target, "--json"), wt)
                report["verdict"] = "REPORTED"
            else:
                if job.action == "candidate":
                    dest = (wt / job.source_path).resolve()
                    if not dest.is_relative_to((wt / "src").resolve()):
                        raise RuntimeError("source_path escapes src/")
                    dest.parent.mkdir(parents=True, exist_ok=True)
                    dest.write_text(job.source)
                s = step(rebrew("test", job.va, "--target", job.target, "--no-promote",
                                "--json"), wt)
                status = find_status(s.get("json"))
                report["status"] = status
                gates = {"compile_and_compare": status in ACCEPT}
                if job.action == "candidate":
                    # .agents/ is untracked; regenerate it so lint does not report W033.
                    step(rebrew("init", "--refresh-agents", "--json"), wt)
                    lint = step(rebrew("lint", "--target", job.target, "--warnings-as-errors",
                                       job.source_path), wt)
                    gates["lint"] = lint["rc"] == 0
                    diff = step(["git", "diff", "--no-color", "--", "src"], wt)
                    patch = diff["stdout"]
                    if not patch:  # new file
                        step(["git", "add", "-N", "--", job.source_path], wt)
                        patch = step(["git", "diff", "--no-color", "--", "src"], wt)["stdout"]
                    (report_dir / "candidate.patch").write_text(patch)
                    report["patch"] = "candidate.patch"
                report["gates"] = gates
                if status in (None, "NOT_RUN"):
                    report["verdict"] = "BLOCKED"  # toolchain did not run; not a verdict
                else:
                    report["verdict"] = "ACCEPTED" if all(gates.values()) else "REJECTED"
        except (RuntimeError, TimeoutError, OSError) as e:
            report["verdict"] = "ERROR"
            report["error"] = str(e)
        finally:
            if wt.exists() and not cfg.keep_worktrees:
                run(["git", "worktree", "remove", "--force", str(wt)], cfg.project, 120)
                shutil.rmtree(wt, ignore_errors=True)
            (report_dir / "report.json").write_text(json.dumps(report, indent=2))
        return summarize(report)


def summarize(report: dict) -> dict:
    """Compact response for the LLM; the full report stays on disk."""
    tail = [{"argv": s["argv"][-6:], "rc": s["rc"], "json": s.get("json"),
             "stderr": s["stderr"][-2000:]} for s in report["steps"][-3:]]
    return {k: report.get(k) for k in ("id", "verdict", "status", "gates", "patch",
                                         "base_commit", "error")} | {"steps": tail}


def openapi(cfg: Config, server_url: str) -> dict:
    return {
        "openapi": "3.1.0",
        "info": {"title": "guild-rebrew pipeline", "version": "1.0.0"},
        "servers": [{"url": server_url}],
        "paths": {"/v1/jobs": {"post": {
            "operationId": "run_job",
            "summary": "Run one bounded Rebrew job (lift, test, diff, or candidate gate).",
            "requestBody": {"required": True, "content": {"application/json": {"schema": {
                "type": "object", "additionalProperties": False,
                "required": ["action", "target", "va"],
                "properties": {
                    "action": {"type": "string", "enum": list(ACTIONS)},
                    "target": {"type": "string", "enum": sorted(cfg.targets)},
                    "va": {"type": "string", "pattern": VA_RE.pattern},
                    "source_path": {"type": "string", "pattern": SRC_RE.pattern},
                    "source": {"type": "string", "maxLength": MAX_CANDIDATE},
                }}}}},
            "responses": {"200": {"description": "Job summary",
                                  "content": {"application/json": {"schema": {"type": "object"}}}}},
        }}},
        "components": {"securitySchemes": {"bearer": {"type": "http", "scheme": "bearer"}}},
        "security": [{"bearer": []}],
    }


def make_handler(pipeline: Pipeline, server_url: str):
    cfg = pipeline.cfg
    job_id_re = re.compile(r"^/v1/jobs/([0-9T]{15}-[0-9a-f]{8})$")

    class Handler(BaseHTTPRequestHandler):
        def _send(self, code: int, body: object) -> None:
            data = json.dumps(body).encode()
            self.send_response(code)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(data)))
            self.end_headers()
            self.wfile.write(data)

        def _authorized(self) -> bool:
            got = self.headers.get("Authorization", "")
            return hmac.compare_digest(got.encode(), f"Bearer {cfg.token}".encode())

        def do_GET(self) -> None:
            if self.path == "/healthz":
                return self._send(200, {"ok": True, "targets": sorted(cfg.targets)})
            if self.path == "/openapi.json":
                return self._send(200, openapi(cfg, server_url))
            if not self._authorized():
                return self._send(401, {"error": "unauthorized"})
            if m := job_id_re.match(self.path):
                p = cfg.report_root / m.group(1) / "report.json"
                if p.is_file():
                    return self._send(200, json.loads(p.read_text()))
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
    print(f"listening on {host}:{port}; targets={sorted(cfg.targets)}", flush=True)
    server.serve_forever()


if __name__ == "__main__":
    main()

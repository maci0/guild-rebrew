"""Gateway tests (no compiler or Docker needed)."""

from __future__ import annotations

import json
import subprocess
import sys
import tempfile
import threading
import unittest
import urllib.error
import urllib.request
from http.server import ThreadingHTTPServer
from pathlib import Path
from typing import Any, override
from unittest.mock import patch

import pytest

sys.path.insert(0, str(Path(__file__).parent))
import server

ROOT = Path(__file__).resolve().parents[3]
TOKEN = "t" * 32
TL = "Europa1400Gold_TL.exe"
BOUND = "src/Develop/DieGildeAddOn/game/ai_FindMissingBuildingUpgrade.c"


def cfg(tmp: Path, mode: str = "host") -> server.Config:
    return server.Config(
        mode=mode,
        project=ROOT,
        originals=ROOT / "original",
        work_root=tmp / "w",
        report_root=tmp / "r",
        base_rev="HEAD",
        rebrew_sr=None,
        token=TOKEN,
        targets=server.load_targets(ROOT / "rebrew-project.toml"),
    )


def fake_step(docs: list[Any]) -> server.Step:
    """Step that answers rebrew test with queued JSON and succeeds otherwise."""

    def step(argv: list[str], cwd: Path) -> server.JSON:
        if "test" in argv:
            return {"argv": argv, "rc": 0, "stdout": "", "stderr": "", "json": docs.pop(0)}
        if argv[:2] == ["git", "apply"]:
            subprocess.run(argv, cwd=cwd, check=True, capture_output=True)  # noqa: S603 - gate argv
        return {"argv": argv, "rc": 0, "stdout": "", "stderr": ""}

    return step


def tests_doc(**rows: str) -> server.JSON:
    return {
        "targets": {t: {"va": "0x4a4fb0", "status": s} for t, s in rows.items()}
        | {"server.dll": {"skipped": "source has no function binding for this target"}}
    }


class ParseJob(unittest.TestCase):
    """Request validation for jobs and verifications."""

    @override
    def setUp(self) -> None:
        self.cfg = cfg(Path("/nonexistent"))
        self.worker = cfg(Path("/nonexistent"), "worker")

    def bad(self, c: server.Config, **kw: object) -> None:
        """Assert that KW fails job validation under C."""
        with pytest.raises(server.ValidationError):
            server.parse_job(kw, c)

    def test_valid_and_normalized(self) -> None:
        """A valid job parses and its VA is lowercased."""
        job = server.parse_job({"action": "lift", "target": TL, "va": "0x4010A0"}, self.cfg)
        assert job.va == "0x4010a0"  # noqa: S101 - test assertion

    def test_rejects_unknown_action_target_va_and_fields(self) -> None:
        """Unknown actions, targets, VAs and fields are rejected."""
        self.bad(self.cfg, action="shell", target=TL, va="0x401000")
        self.bad(self.cfg, action="lift", target=TL, va="0x401000", cmd="ls")
        self.bad(self.cfg, action="lift", target="../etc/passwd", va="0x401000")
        self.bad(self.cfg, action="lift", target=TL, va="401000; rm -rf /")
        self.bad(self.cfg, action="unblock", target=TL, va="0x401000")  # worker only

    def test_candidate_paths(self) -> None:
        """Candidate source paths and sizes are validated."""
        base = {"action": "candidate", "target": TL, "va": "0x401000", "source": "int f;\n"}
        server.parse_job(base | {"source_path": "src/game/foo.c"}, self.cfg)
        for p in ("src/../x.c", "/etc/x.c", "src/.git/x.c", "include/x.h", "src/x.h"):
            self.bad(self.cfg, **(base | {"source_path": p}))
        self.bad(
            self.cfg,
            **(base | {"source_path": "src/a.c", "source": "x" * (server.MAX_CANDIDATE + 1)}),
        )
        self.bad(
            self.cfg, action="lift", target=TL, va="0x401000", source_path="src/a.c", source="x"
        )

    def test_worker_actions(self) -> None:
        """Worker mode allows unblock on supported modules only."""
        server.parse_job(
            {"action": "unblock", "target": "GildeGold_TL.exe", "va": "0x401000"}, self.worker
        )
        self.bad(self.worker, action="candidate", target=TL, va="0x401000")
        self.bad(self.worker, action="unblock", target="server.dll", va="0x10001000")

    def test_unattended_scope(self) -> None:
        """Unblock scope covers small Units files except the reserved ones."""
        reserved = "src/Develop/Units/d2.v1/d2_UpdateDependencyDiagram.c"
        assert server.in_unblock_scope("src/Develop/Units/d3/file.c", 1600)  # noqa: S101
        assert not server.in_unblock_scope("src/Develop/Units/d3/file.c", 1601)  # noqa: S101
        assert not server.in_unblock_scope(BOUND, 533)  # noqa: S101
        assert not server.in_unblock_scope(reserved, 900)  # noqa: S101

    def test_parse_verify(self) -> None:
        """Verify requests carry exactly one well-formed report_id."""
        rid = "20261221T015930-26b6f454"
        assert server.parse_verify({"report_id": rid}) == rid  # noqa: S101
        for bad in ({"report_id": "../x"}, {"report_id": rid, "x": 1}, []):
            with pytest.raises(server.ValidationError):
                server.parse_verify(bad)

    def test_function_index(self) -> None:
        """The function index maps MODULE.VA to its bound source file."""
        meta = server.FunctionIndex(ROOT).get("GOLDTL", "0x4a4fb0")
        assert meta is not None  # noqa: S101
        assert meta["file"] == BOUND  # noqa: S101


class Patches(unittest.TestCase):
    """Patch generation and path extraction."""

    def test_unified_patch_applies(self) -> None:
        """A generated patch applies with git apply; no change yields no patch."""
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "src").mkdir()
            (Path(d) / "src/a.c").write_text("int a;\nint b;\n")
            (Path(d) / "p.diff").write_text(
                server.unified_patch("src/a.c", "int a;\nint b;\n", "int a;\nint c;\n")
            )
            subprocess.run(["git", "apply", "p.diff"], cwd=d, check=True)  # noqa: S607 - on PATH
            assert (Path(d) / "src/a.c").read_text() == "int a;\nint c;\n"  # noqa: S101
        assert server.unified_patch("src/a.c", "x\n", "x\n") == ""  # noqa: S101

    def test_patch_files_sees_every_path(self) -> None:
        """patch_files reports every file a patch touches, including renames."""
        one = server.unified_patch("src/a.c", "x\n", "y\n")
        assert server.patch_files(one) == {"src/a.c"}  # noqa: S101
        two = one + server.unified_patch("src/b.c", "x\n", "y\n")
        assert server.patch_files(two) == {"src/a.c", "src/b.c"}  # noqa: S101
        rename = "diff --git a/src/a.c b/src/x.c\nrename from src/a.c\nrename to src/x.c\n"
        assert server.patch_files(rename) != {"src/a.c"}  # noqa: S101


class Gate(unittest.TestCase):
    """Gate verdicts from queued rebrew test results."""

    def run_gate(
        self, docs: list[Any], patch: str | None = None, rel: str = "src/a.c"
    ) -> server.JSON:
        """Run the gate on a scratch git tree with DOCS as the rebrew test output."""
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "src").mkdir()
            (Path(d) / "src/a.c").write_text("int a;\n")
            subprocess.run(["git", "init", "-q"], cwd=d, check=True)  # noqa: S607 - git on PATH
            report: server.JSON = {"steps": []}
            p = server.unified_patch("src/a.c", "int a;\n", "int b;\n") if patch is None else patch
            server.gate(TL, "0x4a4fb0", rel, p, Path(d), report, fake_step(docs))
            return report

    def test_accepts_rise(self) -> None:
        """A rise to RELOC is accepted."""
        r = self.run_gate([tests_doc(**{TL: "NEAR_MATCHING"}), tests_doc(**{TL: "RELOC"})])
        assert r["verdict"] == "ACCEPTED", r  # noqa: S101

    def test_no_gain_is_rejected(self) -> None:
        """A patch that does not raise the requested row is rejected."""
        r = self.run_gate([tests_doc(**{TL: "RELOC"}), tests_doc(**{TL: "RELOC"})])
        assert r["verdict"] == "REJECTED"  # noqa: S101
        assert not r["gates"]["improves"]  # noqa: S101

    def test_rejects_other_row_fall(self) -> None:
        """A fall on another row rejects the patch."""
        r = self.run_gate(
            [
                tests_doc(**{TL: "NEAR_MATCHING", "Europa1400Gold.exe": "EXACT"}),
                tests_doc(**{TL: "RELOC", "Europa1400Gold.exe": "NEAR_MATCHING"}),
            ]
        )
        assert r["verdict"] == "REJECTED"  # noqa: S101
        assert r["falls"] == ["Europa1400Gold.exe:0x004a4fb0"]  # noqa: S101

    def test_rejects_an_edition_that_does_not_compile(self) -> None:
        """A rejected edition reports rows under "result"; one broken before is no pass."""
        gold = "Europa1400Gold.exe"
        row = {"va": "0x4a4fb0", "status": "COMPILE_ERROR", "message": "C2065"}
        broken = {"error": "target command exited with code 2", "result": {"results": [row]}}
        after = tests_doc(**{TL: "RELOC"})
        after["targets"][gold] = broken
        before = tests_doc(**{TL: "NEAR_MATCHING", gold: "RELOC"})
        still_broken = tests_doc(**{TL: "NEAR_MATCHING"})
        still_broken["targets"][gold] = broken
        for base in (before, still_broken):
            r = self.run_gate([base, after])
            assert r["verdict"] == "REJECTED", r  # noqa: S101
            assert r["falls"] == [f"{gold}:0x004a4fb0"]  # noqa: S101

    def test_incomplete_is_blocked(self) -> None:
        """An unknown status or missing JSON blocks the gate."""
        r = self.run_gate([tests_doc(**{TL: "NEAR_MATCHING"}), tests_doc(**{TL: "NOT_RUN"})])
        assert r["verdict"] == "BLOCKED"  # noqa: S101
        r = self.run_gate([tests_doc(**{TL: "NEAR_MATCHING"}), {"error": "x"}])
        assert r["verdict"] == "BLOCKED"  # noqa: S101

    def test_rejects_empty_and_foreign_patch(self) -> None:
        """Empty patches and patches to other files are rejected."""
        assert self.run_gate([], patch="")["verdict"] == "REJECTED"  # noqa: S101
        foreign = server.unified_patch("src/b.c", "x\n", "y\n")
        assert self.run_gate([], patch=foreign)["verdict"] == "REJECTED"  # noqa: S101


class VerifyReceipt(unittest.TestCase):
    """Placement of verification receipts."""

    def test_receipt_uses_host_directory(self) -> None:
        """The receipt goes under work_root/results, not the shared report directory."""
        with tempfile.TemporaryDirectory() as tmp:
            config = cfg(Path(tmp))
            pipeline = server.Pipeline(config)
            report_id = "20261221T015930-26b6f454"
            report_dir = config.report_root / report_id
            report_dir.mkdir(parents=True)
            commit = "a" * 40
            (report_dir / "report.json").write_text(
                json.dumps(
                    {
                        "job": {"action": "unblock", "target": TL, "va": "0x00414fb0"},
                        "base_commit": commit,
                    }
                )
            )
            (report_dir / "candidate.patch").write_text("patch")

            def gate(
                _target: str,
                _va: str,
                _rel: str,
                _patch_text: str,
                _wt: Path,
                report: server.JSON,
                _step: server.Step,
            ) -> None:
                report["verdict"] = "REJECTED"

            with (
                patch.object(pipeline, "_stepper", return_value=fake_step([])),
                patch.object(pipeline, "_worktree", return_value=commit),
                patch.object(pipeline, "_cleanup"),
                patch.object(server, "gate", side_effect=gate),
            ):
                assert pipeline.verify(report_id)["verdict"] == "REJECTED"  # noqa: S101
            assert not (report_dir / "verification.json").exists()  # noqa: S101
            path = config.work_root / "results" / report_id / "verification.json"
            assert json.loads(path.read_text())["verdict"] == "REJECTED"  # noqa: S101


class Http(unittest.TestCase):
    """HTTP routing, authentication and validation on a loopback server."""

    srv: ThreadingHTTPServer
    url: str

    @classmethod
    @override
    def setUpClass(cls) -> None:
        tmp = Path(tempfile.mkdtemp())
        p = server.Pipeline(cfg(tmp))
        cls.srv = ThreadingHTTPServer(("127.0.0.1", 0), server.make_handler(p, "http://x"))
        cls.url = f"http://127.0.0.1:{cls.srv.server_address[1]}"
        threading.Thread(target=cls.srv.serve_forever, daemon=True).start()

    @classmethod
    @override
    def tearDownClass(cls) -> None:
        cls.srv.shutdown()
        cls.srv.server_close()

    def req(self, path: str, body: object = None, token: str | None = TOKEN) -> tuple[int, Any]:
        """Send BODY to PATH and return (status, decoded JSON)."""
        data = json.dumps(body).encode() if body is not None else None
        r = urllib.request.Request(self.url + path, data=data)  # noqa: S310 - loopback http
        if token:
            r.add_header("Authorization", f"Bearer {token}")
        try:
            with urllib.request.urlopen(r) as resp:  # noqa: S310 - loopback http
                return resp.status, json.load(resp)
        except urllib.error.HTTPError as e:
            with e:
                return e.code, json.load(e)

    def test_openapi_auth_validation(self) -> None:
        """OpenAPI is public; jobs need the token and valid bodies."""
        code, spec = self.req("/openapi.json", token=None)
        assert code == 200  # noqa: S101
        assert "/v1/verify" in spec["paths"]  # noqa: S101
        wrong = self.req("/v1/jobs", {"a": 1}, token="wrong")  # noqa: S106 - test-only token
        assert wrong[0] == 401  # noqa: S101
        assert self.req("/v1/jobs", {"action": "rm"})[0] == 422  # noqa: S101
        assert self.req("/v1/verify", {"report_id": "../../etc"})[0] == 422  # noqa: S101

    def test_candidate_must_be_bound_file(self) -> None:
        """A candidate for a file other than the bound one is rejected."""
        code, body = self.req(
            "/v1/jobs",
            {
                "action": "candidate",
                "target": TL,
                "va": "0x4a4fb0",
                "source_path": "src/other.c",
                "source": "int x;\n",
            },
        )
        assert code == 200  # noqa: S101
        assert body["verdict"] == "REJECTED", body  # noqa: S101
        assert BOUND in body["error"]  # noqa: S101


if __name__ == "__main__":
    unittest.main()

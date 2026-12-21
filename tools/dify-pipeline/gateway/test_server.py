"""Validation tests for the typed gateway (no compiler or Docker needed)."""

import json
import sys
import threading
import unittest
import urllib.error
import urllib.request
from http.server import ThreadingHTTPServer
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import server  # noqa: E402

ROOT = Path(__file__).resolve().parents[3]
TOKEN = "t" * 32


def cfg(tmp: Path, mode: str = "host") -> server.Config:
    return server.Config(mode=mode, project=ROOT, originals=ROOT / "original", work_root=tmp / "w",
                         report_root=tmp / "r", base_rev="HEAD", rebrew_sr=None, token=TOKEN,
                         targets=server.load_targets(ROOT / "rebrew-project.toml"))


class ParseJob(unittest.TestCase):
    def setUp(self):
        self.cfg = cfg(Path("/nonexistent"))

    def ok(self, **kw):
        return server.parse_job(kw, self.cfg)

    def bad(self, **kw):
        with self.assertRaises(server.ValidationError):
            server.parse_job(kw, self.cfg)

    def test_targets_from_project(self):
        self.assertIn("Europa1400Gold_TL.exe", self.cfg.targets)

    def test_valid(self):
        j = self.ok(action="test", target="Europa1400Gold_TL.exe", va="0x4010A0")
        self.assertEqual(j.va, "0x4010a0")

    def test_rejects_unknown_action_and_fields(self):
        self.bad(action="shell", target="Europa1400Gold_TL.exe", va="0x401000")
        self.bad(action="test", target="Europa1400Gold_TL.exe", va="0x401000", cmd="ls")

    def test_rejects_unlisted_target_and_bad_va(self):
        self.bad(action="test", target="../etc/passwd", va="0x401000")
        self.bad(action="test", target="Europa1400Gold_TL.exe", va="401000; rm -rf /")

    def test_candidate_paths(self):
        base = dict(action="candidate", target="Europa1400Gold_TL.exe", va="0x401000",
                    source="int f(void){return 0;}\n")
        self.ok(source_path="src/game/foo.c", **base)
        for p in ("src/../x.c", "/etc/x.c", "src/.git/x.c", "include/x.h", "src/x.h"):
            self.bad(source_path=p, **base)
        self.bad(source_path="src/a.c", **(base | {"source": "x" * (server.MAX_CANDIDATE + 1)}))

    def test_source_only_for_candidate(self):
        self.bad(action="test", target="Europa1400Gold_TL.exe", va="0x401000",
                 source_path="src/a.c", source="x")

    def test_worker_actions(self):
        w = cfg(Path("/nonexistent"), "worker")
        server.parse_job({"action": "unblock", "target": "GildeGold_TL.exe", "va": "0x401000"}, w)
        for bad in ({"action": "test", "target": "GildeGold_TL.exe", "va": "0x401000"},
                    {"action": "unblock", "target": "server.dll", "va": "0x10001000"}):
            with self.assertRaises(server.ValidationError):
                server.parse_job(bad, w)

    def test_function_index(self):
        meta = server.FunctionIndex(ROOT).get("GOLDTL", "0x4a4fb0")
        self.assertEqual(meta["symbol"], "_ai_FindMissingBuildingUpgrade")

    def test_unified_patch_applies(self):
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "src").mkdir()
            (Path(d) / "src/a.c").write_text("int a;\nint b;\n")
            patch = server.unified_patch("src/a.c", "int a;\nint b;\n", "int a;\nint c;\n")
            (Path(d) / "p.diff").write_text(patch)
            subprocess.run(["git", "apply", "p.diff"], cwd=d, check=True)
            self.assertEqual((Path(d) / "src/a.c").read_text(), "int a;\nint c;\n")
        self.assertEqual(server.unified_patch("src/a.c", "x\n", "x\n"), "")

    def test_find_status(self):
        self.assertEqual(server.find_status({"results": [{"status": "RELOC"}]}), "RELOC")
        self.assertIsNone(server.find_status({"status": "lower"}))


class Http(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import tempfile
        cls.tmp = Path(tempfile.mkdtemp())
        p = server.Pipeline(cfg(cls.tmp))
        cls.srv = ThreadingHTTPServer(("127.0.0.1", 0), server.make_handler(p, "http://x"))
        cls.url = f"http://127.0.0.1:{cls.srv.server_address[1]}"
        threading.Thread(target=cls.srv.serve_forever, daemon=True).start()

    @classmethod
    def tearDownClass(cls):
        cls.srv.shutdown()

    def req(self, path, body=None, token=TOKEN):
        r = urllib.request.Request(self.url + path, data=json.dumps(body).encode() if body else None)
        if token:
            r.add_header("Authorization", f"Bearer {token}")
        try:
            with urllib.request.urlopen(r) as resp:
                return resp.status, json.load(resp)
        except urllib.error.HTTPError as e:
            return e.code, json.load(e)

    def test_openapi_and_auth(self):
        code, spec = self.req("/openapi.json", token=None)
        self.assertEqual(code, 200)
        self.assertIn("/v1/jobs", spec["paths"])
        self.assertEqual(self.req("/v1/jobs", {"a": 1}, token="wrong")[0], 401)
        self.assertEqual(self.req("/v1/jobs", {"action": "rm"})[0], 422)


if __name__ == "__main__":
    unittest.main()

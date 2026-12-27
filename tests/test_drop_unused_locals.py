"""Unit tests for scripts/drop_unused_locals.py."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))

import drop_unused_locals as tool  # noqa: E402


def test_parse_logs_maps_wine_paths_and_dedupes(tmp_path: Path) -> None:
    (tmp_path / "src").mkdir()
    (tmp_path / "src/a.c").write_text("int f(void) { int x; return 0; }\n")
    wine = "Z:" + str(tmp_path / "src/a.c").replace("/", "\\")
    log = (
        f"{wine}(3) : warning C4101: 'x' : unreferenced local variable\n"
        f"{wine}(3) : warning C4101: 'x' : unreferenced local variable\n"
        "Z:\\elsewhere\\b.c(1) : warning C4101: 'y' : unreferenced local variable\n"
        f"{wine}(4) : warning C4189: 'z' : local variable is initialized but not referenced\n"
    )
    cands, unknown = tool.parse_logs([log], tmp_path)
    assert cands == [tool.Candidate("src/a.c", 3, "x")]
    assert unknown == ["Z:\\elsewhere\\b.c"]


@pytest.mark.parametrize(
    ("line", "name", "expected"),
    [
        ("\tint a;\n", "a", None),
        ("\tunsigned char *p; /* scratch */\n", "p", None),
        ("\tint a, b;\n", "a", "\tint b;\n"),
        ("\tint a, b;\n", "b", "\tint a;\n"),
        ("\tint *a, b, *c;\n", "b", "\tint *a, *c;\n"),
        ("\tint *a, b;\n", "a", "\tint b;\n"),
        ("\tchar buf[16], *q;\n", "buf", "\tchar *q;\n"),
        ("\tint n = (int)sizeof(x) + 4;\n", "n", None),
        ("\tvoid (*fp)(int);\n", "fp", None),
    ],
)
def test_remove_declarator(line: str, name: str, expected: str | None) -> None:
    new, reason = tool.remove_declarator(line, name)
    assert reason is None
    assert new == expected


@pytest.mark.parametrize(
    ("line", "name", "reason"),
    [
        ("\tint n = next();\n", "n", "side-effect initializer"),
        ("\tint n = i++;\n", "n", "side-effect initializer"),
        ("\tint m, n = (k = 2);\n", "n", "side-effect initializer"),
        ("\tstatic int s;\n", "s", "static"),
        ("\tint a, b,\n", "a", "unparsed"),
        ("\tint a; int b;\n", "a", "unparsed"),
        ("\tx = 1;\n", "y", "unparsed"),
        ("\tfor (i = 0;\n", "i", "unparsed"),
    ],
)
def test_remove_declarator_skips(line: str, name: str, reason: str) -> None:
    new, got = tool.remove_declarator(line, name)
    assert got == reason
    assert new == line


def test_edit_source_handles_continuations_and_same_line_pairs() -> None:
    src = "int f(void)\n{\n\tint a, b;\n\tint c,\n\t    d;\n\treturn 0;\n}\n"
    cands = [
        tool.Candidate("f.c", 3, "a"),
        tool.Candidate("f.c", 3, "b"),
        tool.Candidate("f.c", 5, "d"),
    ]
    new, skipped = tool.edit_source(src, cands)
    assert new == "int f(void)\n{\n\tint c,\n\t    d;\n\treturn 0;\n}\n"
    assert skipped == [(tool.Candidate("f.c", 5, "d"), "unparsed")]


def test_parse_test_json_rows() -> None:
    payload = {
        "targets": {
            "server.dll": {"skipped": "source has no function binding for this target"},
            "A.exe": {
                "symbol": "_f",
                "va": "0x1",
                "status": "EXACT",
                "similarity": 100.0,
                "match_count": 8,
            },
            "B.exe": {
                "results": [
                    {
                        "symbol": "_g",
                        "va": "0x2",
                        "status": "STUB",
                        "similarity": 50.5,
                        "match_count": 3,
                    },
                ]
            },
        }
    }
    rows = tool.parse_test_json(json.dumps(payload))
    assert rows == {
        "A.exe:0x1:_f": ("EXACT", "100.0", "8"),
        "B.exe:0x2:_g": ("STUB", "50.5", "3"),
    }
    assert tool.parse_test_json("not json") is None


def _rejected(result: object) -> str:
    failed = {"error": "target command exited with code 2", "result": result}
    return json.dumps({"targets": {"A.exe": failed}})


def test_parse_test_json_reads_a_rejected_target() -> None:
    row = {"symbol": "_f", "va": "0x1", "status": "COMPILE_ERROR", "message": "C2065"}
    expected = {"A.exe:0x1:_f": ("COMPILE_ERROR", "None", "None")}
    assert tool.parse_test_json(_rejected(row)) == expected
    assert tool.parse_test_json(_rejected({"results": [row]})) == expected
    assert tool.parse_test_json(_rejected({"error": "x"})) is None
    assert tool.parse_test_json(_rejected(None)) is None


def test_process_file_skips_a_source_that_does_not_compile(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    source = "int f(void)\n{\n\tint x;\n\treturn 0;\n}\n"
    (tmp_path / "a.c").write_text(source)
    meta = tmp_path / "rebrew-functions.toml"
    meta.write_text("format = 3\n")
    rows = {"A.exe:0x1:_f": ("COMPILE_ERROR", "None", "None")}
    monkeypatch.setattr(tool, "_rows", lambda *_a: rows)
    report = tool.Report()
    cand = tool.Candidate("a.c", 3, "x")
    tool.process_file(tmp_path, "a.c", [cand], report, 1.0)
    assert (tmp_path / "a.c").read_text() == source
    assert meta.read_text() == "format = 3\n"
    assert report.skipped == [(cand, "source does not compile")]


def test_process_file_keeps_only_byte_neutral_removals(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    meta = tmp_path / "rebrew-functions.toml"
    meta.write_text("format = 3\n")
    src = "int f(void)\n{\n\tint keep_frame;\n\tint gone;\n\treturn 0;\n}\n"
    (tmp_path / "f.c").write_text(src)
    baseline = {"T:0x1:_f": ("EXACT", "100.0", "8")}

    def fake_rows(root: Path, rel: str, _timeout: float) -> dict[str, tuple[str, str, str]]:
        text = (root / rel).read_text()
        if "keep_frame" not in text:
            return {"T:0x1:_f": ("NEAR_MATCHING", "97.0", "7")}
        return baseline

    monkeypatch.setattr(tool, "_rows", fake_rows)
    cands = [tool.Candidate("f.c", 3, "keep_frame"), tool.Candidate("f.c", 4, "gone")]
    report = tool.Report()
    tool.process_file(tmp_path, "f.c", cands, report, 1.0)
    assert report.removed == [tool.Candidate("f.c", 4, "gone")]
    assert report.frame_affecting == [tool.Candidate("f.c", 3, "keep_frame")]
    assert (tmp_path / "f.c").read_text() == "int f(void)\n{\n\tint keep_frame;\n\treturn 0;\n}\n"
    assert meta.read_text() == "format = 3\n"


def test_rows_passes_no_promote(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    seen: list[list[str]] = []

    def fake_subprocess_run(cmd: list[str], **_kwargs: object) -> subprocess.CompletedProcess[str]:
        seen.append(cmd)
        return subprocess.CompletedProcess(
            cmd,
            0,
            stdout=json.dumps(
                {
                    "targets": {
                        "T": {
                            "results": [
                                {
                                    "va": "0x1",
                                    "symbol": "_f",
                                    "status": "EXACT",
                                    "similarity": 100.0,
                                }
                            ]
                        }
                    }
                }
            ),
            stderr="",
        )

    monkeypatch.setattr(tool.subprocess, "run", fake_subprocess_run)
    tool._rows(tmp_path, "f.c", 1.0)  # noqa: SLF001
    assert len(seen) == 1
    assert "--no-promote" in seen[0]


def test_dry_run_cli_writes_nothing(tmp_path: Path) -> None:
    (tmp_path / "src").mkdir()
    c_file = tmp_path / "src/a.c"
    c_file.write_text("int f(void)\n{\n\tint x, y;\n\treturn 0;\n}\n")
    log = tmp_path / "build.log"
    log.write_text(f"{c_file}(3) : warning C4101: 'y' : unreferenced local variable\n")
    proc = subprocess.run(  # noqa: S603
        [sys.executable, str(ROOT / "scripts/drop_unused_locals.py"), "--json", str(log)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert proc.returncode == 0, proc.stderr
    payload = json.loads(proc.stdout)
    assert payload["dry_run"] is True
    assert payload["removable"] == [{"path": "src/a.c", "line": 3, "name": "y"}]
    assert c_file.read_text() == "int f(void)\n{\n\tint x, y;\n\treturn 0;\n}\n"

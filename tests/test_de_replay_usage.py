"""Replay scripts must print usage, not a traceback, on missing arguments.

de_replay_rows also gets a dry-run fixture test: its docstring promises
anchors are added in memory and nothing is written without --apply, LIBRARY
rows bind without anchors, and definitions that cannot be found are
reported rather than crashing. A usage-only test passed if the script
wrote files on a dry run or anchored a library row.
"""

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / "scripts"


def _run(script: str, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(ROOT / script), *args],
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def test_port_edits_usage() -> None:
    result = _run("de_port_edits.py")
    assert result.returncode == 2
    assert "usage:" in result.stderr
    assert "Traceback" not in result.stderr


def test_replay_map_usage() -> None:
    result = _run("de_replay_map.py")
    assert result.returncode == 2
    assert "usage:" in result.stderr
    assert "Traceback" not in result.stderr


def test_replay_rows_usage() -> None:
    result = _run("de_replay_rows.py")
    assert result.returncode == 2
    assert "usage:" in result.stderr
    assert "Traceback" not in result.stderr


def test_replay_rows_dry_run_writes_nothing_and_skips_library_rows(tmp_path: Path) -> None:
    source = tmp_path / "src/game.c"
    source.parent.mkdir()
    original = "int __cdecl foo(void) { return 1; }\nint __cdecl bar(void) { return 2; }\n"
    source.write_text(original, encoding="latin-1")
    rows = [
        {
            "module": "GOLDDE",
            "va": 0x401000,
            "name": "foo",
            "new_file": str(source),
            "kind": "FUNCTION",
            "symbol": "_foo",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
        {
            "module": "GOLDDE",
            "va": 0x404000,
            "name": "libfn",
            "new_file": str(source),
            "kind": "LIBRARY",
            "symbol": "_libfn",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
        {
            "module": "GOLDDE",
            "va": 0x405000,
            "name": "missing_fn",
            "new_file": str(source),
            "kind": "FUNCTION",
            "symbol": "_missing_fn",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
        {
            "module": "GOLDDE",
            "va": 0x406000,
            "name": "orphan",
            "new_file": None,
            "kind": "FUNCTION",
            "symbol": "_orphan",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
    ]
    rows_file = tmp_path / "rows.json"
    rows_file.write_text(json.dumps(rows), encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(ROOT / "de_replay_rows.py"), str(rows_file)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert "anchors in 1 files; rows 2; definition not found 1" in result.stdout
    assert "missing_fn" in result.stdout
    assert "orphan" not in result.stdout
    assert source.read_text(encoding="latin-1") == original


def test_replay_fixups_names_requires_data_from() -> None:
    result = _run("de_replay_fixups.py", "--names", "/nonexistent/names.json")
    assert result.returncode == 2
    assert "usage:" in result.stderr
    assert "Traceback" not in result.stderr

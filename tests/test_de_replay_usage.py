"""Replay scripts must print usage, not a traceback, on missing arguments."""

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


def test_replay_fixups_names_requires_data_from() -> None:
    result = _run("de_replay_fixups.py", "--names", "/nonexistent/names.json")
    assert result.returncode == 2
    assert "usage:" in result.stderr
    assert "Traceback" not in result.stderr

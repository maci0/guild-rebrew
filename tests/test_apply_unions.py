"""Exercise reviewed union repairs through their real CLI."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts/apply_unions.py"


def run(root: Path, config: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--config", str(config), *args],
        cwd=root, capture_output=True, text=True, check=False,
    )


def test_preview_apply_idempotence_and_stale_batch(tmp_path: Path) -> None:
    (tmp_path / "rebrew-project.toml").touch()
    source = tmp_path / "view.c"
    old = "union { int s32; void *vp; } f_27c;"
    new = "char *f_27c;"
    text = old + "\nvoid f(void) { m->f_27c.s32 = (int) alloc(); }\n"
    source.write_text(text)
    config = tmp_path / "unions.json"
    records = [{"path": "view.c", "edits": [
        {"old": old, "new": new, "count": 1},
        {"old": "f_27c.s32 = (int)", "new": "f_27c =", "count": 1},
    ]}]
    config.write_text(json.dumps({"files": records}))
    assert run(tmp_path, config).returncode == 0
    assert source.read_text() == text
    assert run(tmp_path, config, "--apply").returncode == 0
    expected = new + "\nvoid f(void) { m->f_27c = alloc(); }\n"
    assert source.read_text() == expected
    assert "0 files" in run(tmp_path, config, "--apply").stdout
    assert source.read_text() == expected

    source.write_text(text)
    records.append({"path": "view.c", "edits": [
        {"old": "missing", "new": "replacement", "count": 1},
    ]})
    config.write_text(json.dumps({"files": records}))
    assert run(tmp_path, config, "--apply").returncode == 1
    assert source.read_text() == text


def test_path_selection_and_escape(tmp_path: Path) -> None:
    (tmp_path / "rebrew-project.toml").touch()
    source = tmp_path / "view.c"
    source.write_text("int x;\n")
    config = tmp_path / "unions.json"
    record = {"path": "view.c", "edits": [
        {"old": "int x;", "new": "char *x;", "count": 1},
    ]}
    config.write_text(json.dumps({"files": [record]}))
    assert "0 files" in run(tmp_path, config, "--apply", "other.c").stdout
    assert source.read_text() == "int x;\n"
    assert run(tmp_path, config, "--apply", "view.c").returncode == 0
    assert source.read_text() == "char *x;\n"
    record["path"] = "../outside.c"
    config.write_text(json.dumps({"files": [record]}))
    assert run(tmp_path, config, "--apply").returncode == 1


def test_converging_views(tmp_path: Path) -> None:
    (tmp_path / "rebrew-project.toml").touch()
    source = tmp_path / "view.c"
    source.write_text("if (p->buffer.s32) free(p->buffer.vp);\n")
    config = tmp_path / "unions.json"
    config.write_text(json.dumps({"files": [{"path": "view.c", "edits": [
        {"old": "p->buffer.s32", "new": "p->buffer", "count": 1, "after_count": 2},
        {"old": "p->buffer.vp", "new": "p->buffer", "count": 1, "after_count": 2},
    ]}]}))
    assert run(tmp_path, config, "--apply").returncode == 0
    assert source.read_text() == "if (p->buffer) free(p->buffer);\n"
    assert "0 files" in run(tmp_path, config, "--apply").stdout


def test_header_selection_includes_rewritten_users(tmp_path: Path) -> None:
    (tmp_path / "rebrew-project.toml").touch()
    (tmp_path / "view.h").write_text("union U;")
    (tmp_path / "view.c").write_text("p->f.vp")
    config = tmp_path / "unions.json"
    config.write_text(json.dumps({"files": [
        {"path": "view.h", "groups": ["view"], "edits": [
            {"old": "union U;", "new": "struct U;", "count": 1},
        ]},
        {"path": "view.c", "groups": ["view"], "edits": [
            {"old": "p->f.vp", "new": "p->f", "count": 1},
        ]},
    ]}))
    assert run(tmp_path, config, "--apply", "view.h").returncode == 0
    assert (tmp_path / "view.h").read_text() == "struct U;"
    assert (tmp_path / "view.c").read_text() == "p->f"

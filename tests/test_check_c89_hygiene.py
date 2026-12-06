"""Unit tests for scripts/check_c89_hygiene.py."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/check_c89_hygiene.py"


def _run_tool(args: list[str], cwd: Path | None = None) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        cwd=cwd or ROOT,
        capture_output=True,
        text=True,
        check=False,
    )


def test_fixes_cpp_comments_em_dashes_ws_and_blanks(tmp_path: Path) -> None:
    c_file = tmp_path / "dirty.c"
    original = (
        "/* header \u2014 note */\n"
        "int f(void) {   \n"
        "    const char *url = \"http://example.com\"; // inline \u2014 note\n"
        "    const char *s = \"/* not a comment // */\";\n"
        "\n\n\n\n\n"
        "    return 0; //*/ tricky\n"
        "}\n"
    )
    c_file.write_text(original, encoding="utf-8")

    # Dry-run writes nothing
    res = _run_tool(["--dry-run", "--json", "-j", "1", str(c_file)], cwd=tmp_path)
    assert res.returncode == 0, res.stderr
    assert c_file.read_text(encoding="utf-8") == original
    data = json.loads(res.stdout)
    assert data["totals"]["cpp_comments"] == 2
    assert data["totals"]["em_dashes"] == 2
    assert data["totals"]["trailing_ws_lines"] == 1
    assert data["totals"]["excessive_blank_runs"] == 1

    # Check returns 1
    assert _run_tool(["--check", "-j", "1", str(c_file)], cwd=tmp_path).returncode == 1

    # Apply fixes cleanly while preserving strings
    app = _run_tool(["--apply", "-j", "1", str(c_file)], cwd=tmp_path)
    assert app.returncode == 0, app.stderr
    expected = (
        "/* header -- note */\n"
        "int f(void) {\n"
        "    const char *url = \"http://example.com\"; /* inline -- note */\n"
        "    const char *s = \"/* not a comment // */\";\n"
        "\n\n"
        "    return 0; /* * / tricky */\n"
        "}\n"
    )
    assert c_file.read_text(encoding="utf-8") == expected
    assert _run_tool(["--check", "-j", "1", str(c_file)], cwd=tmp_path).returncode == 0


def test_skips_type_bound_headers_by_default(tmp_path: Path) -> None:
    trans = tmp_path / "trans.h"
    trans_orig = "// included by bound.h\nint y;\n"
    trans.write_text(trans_orig, encoding="utf-8")

    hdr = tmp_path / "bound.h"
    original = '#include "trans.h"\n/* bound \u2014 keep */\n// comment\nint x;\n'
    hdr.write_text(original, encoding="utf-8")
    (tmp_path / "rebrew-types.toml").write_text(
        '[types."demo.type".GOLDTL]\nfile = "bound.h"\n',
        encoding="utf-8",
    )

    res = _run_tool(["--apply", "--json", "-j", "1", str(hdr), str(trans)], cwd=tmp_path)
    assert res.returncode == 0, res.stderr
    data = json.loads(res.stdout)
    assert data["files_actionable"] == 0
    assert data["files_type_bound_skipped"] == 2
    assert hdr.read_text(encoding="utf-8") == original
    assert trans.read_text(encoding="utf-8") == trans_orig
    assert _run_tool(["--check", "-j", "1", str(hdr), str(trans)], cwd=tmp_path).returncode == 0

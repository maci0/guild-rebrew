"""Unit tests for scripts/drop_duplicate_decls.py."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/drop_duplicate_decls.py"


def _run_tool(args: list[str], cwd: Path | None = None) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        cwd=cwd or ROOT,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def test_intra_file_duplicates_and_branches(tmp_path: Path) -> None:
    c_file = tmp_path / "intra.c"
    original = (
        "extern int g_dup;\n"
        "extern int g_conflict;\n"
        "extern short g_conflict;\n"
        "void helper(int x);\n"
        "\n"
        "extern int g_dup; /* duplicate later */\n"
        "extern void helper(int x);\n"
        "\n"
        "#if defined(REBREW_GOLD)\n"
        "extern int g_branch;\n"
        "#else\n"
        "extern int g_branch;\n"
        "#endif\n"
        "\n"
        "/* ADDRESS: GOLDTL 0x00123456 */\n"
        "extern int g_dup;\n"
        "\n"
        "int f(void) {\n"
        "    return g_dup + g_branch;\n"
        "}\n"
    )
    c_file.write_text(original, encoding="utf-8")

    res = _run_tool(["--dry-run", "--json", "-j", "1", str(c_file)], cwd=tmp_path)
    assert res.returncode == 0, res.stderr
    assert c_file.read_text(encoding="utf-8") == original
    data = json.loads(res.stdout)
    assert data["intra_file_removed"] == 2
    assert data["header_covered_removed"] == 0

    chk = _run_tool(["--check", "-j", "1", str(c_file)], cwd=tmp_path)
    assert chk.returncode == 1

    app = _run_tool(["--apply", "-j", "1", str(c_file)], cwd=tmp_path)
    assert app.returncode == 0, app.stderr

    expected = (
        "extern int g_dup;\n"
        "extern int g_conflict;\n"
        "extern short g_conflict;\n"
        "void helper(int x);\n"
        "\n"
        "\n"
        "#if defined(REBREW_GOLD)\n"
        "extern int g_branch;\n"
        "#else\n"
        "extern int g_branch;\n"
        "#endif\n"
        "\n"
        "/* ADDRESS: GOLDTL 0x00123456 */\n"
        "extern int g_dup;\n"
        "\n"
        "int f(void) {\n"
        "    return g_dup + g_branch;\n"
        "}\n"
    )
    assert c_file.read_text(encoding="utf-8") == expected
    assert _run_tool(["--check", "-j", "1", str(c_file)], cwd=tmp_path).returncode == 0


def test_header_covered_duplicates(tmp_path: Path) -> None:
    hdr = tmp_path / "my_hdr.h"
    hdr.write_text(
        "#ifndef MY_HDR_H\n"
        "#define MY_HDR_H\n"
        "extern int g_before;\n"
        "extern int g_hdr;\n"
        "void hdr_fn(int a);\n"
        "#if defined(REBREW_GOLD)\n"
        "extern int g_gold_only;\n"
        "#else\n"
        "extern int g_tl_only;\n"
        "#endif\n"
        "#endif\n",
        encoding="utf-8",
    )
    c_file = tmp_path / "user.c"
    original = (
        "extern int g_before;\n"
        '#include "my_hdr.h"\n'
        "extern int g_hdr;\n"
        "extern void hdr_fn(int a);\n"
        "extern int g_tl_only;\n"
        "\n"
        "int f(void) {\n"
        "    hdr_fn(g_before + g_hdr + g_tl_only);\n"
        "    return 0;\n"
        "}\n"
    )
    c_file.write_text(original, encoding="utf-8")

    # --intra-only should leave header-covered untouched
    res_intra = _run_tool(
        ["--dry-run", "--intra-only", "--json", "-j", "1", str(c_file)], cwd=tmp_path
    )
    assert json.loads(res_intra.stdout)["total_removed"] == 0

    # Full apply removes only declarations after #include "my_hdr.h" that are unconditional in header
    app = _run_tool(["--apply", "--json", "-j", "1", str(c_file)], cwd=tmp_path)
    assert app.returncode == 0, app.stderr
    data = json.loads(app.stdout)
    assert data["header_covered_removed"] == 2

    updated = c_file.read_text(encoding="utf-8")
    assert updated.startswith('extern int g_before;\n#include "my_hdr.h"\n')
    assert "extern void hdr_fn(int a);" not in updated
    # #else branch declaration in header is not unconditional, so preserved
    assert "extern int g_tl_only;" in updated


def test_conditional_include_does_not_cover_other_branches(tmp_path: Path) -> None:
    hdr = tmp_path / "cond_hdr.h"
    hdr.write_text("extern int g_cond;\n", encoding="utf-8")
    c_file = tmp_path / "cond_user.c"
    original = (
        "#if defined(REBREW_SERVERDE)\n"
        '#include "cond_hdr.h"\n'
        "#endif\n"
        "#ifdef REBREW_GOLD\n"
        "extern int g_cond;\n"
        "#endif\n"
        "int f(void) { return g_cond; }\n"
    )
    c_file.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--json", "-j", "1", str(c_file)], cwd=tmp_path)
    assert res.returncode == 0, res.stderr
    assert json.loads(res.stdout)["total_removed"] == 0
    assert c_file.read_text(encoding="utf-8") == original


def test_conditional_header_decl_not_treated_as_unconditional(tmp_path: Path) -> None:
    hdr = tmp_path / "unguarded.h"
    hdr.write_text(
        "#if !defined(REBREW_GOLD)\n" "extern int g_not_gold;\n" "#endif\n",
        encoding="utf-8",
    )
    c_file = tmp_path / "gold_user.c"
    original = (
        '#include "unguarded.h"\n' "extern int g_not_gold;\n" "int f(void) { return g_not_gold; }\n"
    )
    c_file.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--json", "-j", "1", str(c_file)], cwd=tmp_path)
    assert res.returncode == 0, res.stderr
    assert json.loads(res.stdout)["total_removed"] == 0
    assert c_file.read_text(encoding="utf-8") == original

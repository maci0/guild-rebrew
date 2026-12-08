"""Unit tests for scripts/drop_unused_externs.py."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/drop_unused_externs.py"


def _run_tool(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def test_dry_run_apply_check_and_json(tmp_path: Path) -> None:
    c_file = tmp_path / "sample.c"
    original = (
        "extern int g_used;\n"
        "extern int g_unused; /* trailing comment */\n"
        "extern char g_unused_arr[16];\n"
        "extern int (*g_unused_fp)(int);\n"
        "extern void unused_proto(int a,\n"
        "                         int b);\n"
        "extern int used_proto(int x);\n"
        "extern int used_ptr_proto(int a, void *rec);\n"
        "extern int unused_ptr_proto(int a, void *rec2);\n"
        "\n"
        "int f(void) {\n"
        '    /* "g_unused" in comment or string should not count */\n'
        '    const char *s = "unused_proto";\n'
        "    return g_used + used_proto(s[0]) + used_ptr_proto(1, 0);\n"
        "}\n"
    )
    c_file.write_text(original, encoding="utf-8")

    # Dry-run writes nothing
    res = _run_tool(["--dry-run", "--json", "-j", "1", str(c_file)])
    assert res.returncode == 0, res.stderr
    assert c_file.read_text(encoding="utf-8") == original
    data = json.loads(res.stdout)
    assert data["dry_run"] is True
    assert data["total_removed"] == 5
    assert data["files_changed"] == 1

    # Check returns 1 when unused externs exist
    chk = _run_tool(["--check", "-j", "1", str(c_file)])
    assert chk.returncode == 1

    # Apply removes unused externs cleanly
    app = _run_tool(["--apply", "--json", "-j", "1", str(c_file)])
    assert app.returncode == 0, app.stderr
    expected = (
        "extern int g_used;\n"
        "extern int used_proto(int x);\n"
        "extern int used_ptr_proto(int a, void *rec);\n"
        "\n"
        "int f(void) {\n"
        '    /* "g_unused" in comment or string should not count */\n'
        '    const char *s = "unused_proto";\n'
        "    return g_used + used_proto(s[0]) + used_ptr_proto(1, 0);\n"
        "}\n"
    )
    assert c_file.read_text(encoding="utf-8") == expected

    # Idempotent and --check now returns 0
    chk2 = _run_tool(["--check", "-j", "1", str(c_file)])
    assert chk2.returncode == 0


def test_preserves_address_anchor_and_token_pasting(tmp_path: Path) -> None:
    c_file = tmp_path / "protected.c"
    original = (
        "/* ADDRESS: GOLDTL 0x00662000 */\n"
        "extern int g_anchored_unused;\n"
        "extern int g_field_worker_count_wt0;\n"
        "extern int g_field_worker_count_wt1;\n"
        "extern int g_truly_unused;\n"
        "\n"
        "#define WORKER_COUNT(n) (g_field_worker_count_wt##n)\n"
        "\n"
        "int f(int idx) {\n"
        "    return idx == 0 ? WORKER_COUNT(0) : WORKER_COUNT(1);\n"
        "}\n"
    )
    c_file.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--json", "-j", "1", str(c_file)])
    assert res.returncode == 0, res.stderr
    data = json.loads(res.stdout)
    assert data["preserved_address"] == 1
    assert data["preserved_token_paste"] == 2
    assert data["total_removed"] == 1

    updated = c_file.read_text(encoding="utf-8")
    assert "extern int g_anchored_unused;" in updated
    assert "extern int g_field_worker_count_wt0;" in updated
    assert "extern int g_field_worker_count_wt1;" in updated
    assert "g_truly_unused" not in updated


def test_preprocessor_balance_and_special_externs(tmp_path: Path) -> None:
    c_file = tmp_path / "pp.c"
    original = (
        "#if defined(REBREW_GOLD)\n"
        "extern int g_only_removed_in_simple_if;\n"
        "#endif\n"
        "\n"
        "#if defined(REBREW_GOLD)\n"
        "extern int g_unused_in_branch;\n"
        "#else\n"
        "extern int g_used_in_else;\n"
        "#endif\n"
        "\n"
        "extern int g_partial_used, g_partial_unused;\n"
        "extern int g_defined_with_init = 5;\n"
        "\n"
        "int f(void) {\n"
        "    return g_used_in_else + g_partial_used;\n"
        "}\n"
    )
    c_file.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "-j", "1", str(c_file)])
    assert res.returncode == 0, res.stderr
    updated = c_file.read_text(encoding="utf-8")

    # Simple empty #if ... #endif block pruned
    assert "g_only_removed_in_simple_if" not in updated
    # #if/#else/#endif balance preserved when #else has content
    assert "#if defined(REBREW_GOLD)\n#else\nextern int g_used_in_else;\n#endif\n" in updated
    # Partial multi-declarator and extern-with-initializer preserved
    assert "extern int g_partial_used, g_partial_unused;" in updated
    assert "extern int g_defined_with_init = 5;" in updated


def test_multiline_define_macro_preserves_externs(tmp_path: Path) -> None:
    c_file = tmp_path / "ml_macro.c"
    original = (
        "extern int g_macro_used;\n"
        "extern int g_macro_unused;\n"
        "#define USE_IT(x) \\\n"
        "    ((x) + g_macro_used)\n"
        "int f(int a) { return USE_IT(a); }\n"
    )
    c_file.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--json", "-j", "1", str(c_file)])
    assert res.returncode == 0, res.stderr
    assert json.loads(res.stdout)["total_removed"] == 1
    updated = c_file.read_text(encoding="utf-8")
    assert "extern int g_macro_used;" in updated
    assert "g_macro_unused" not in updated

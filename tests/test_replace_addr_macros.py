"""Tests for scripts/replace_addr_macros.py."""

from __future__ import annotations

import sys
from pathlib import Path

import pytest

SCRIPTS_DIR = Path(__file__).resolve().parents[1] / "scripts"
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import replace_addr_macros as tool  # noqa: E402


def _make_project(tmp_path: Path, data_toml: str, config_toml: str = "") -> tuple[Path, Path]:
    (tmp_path / "rebrew-project.toml").write_text('[project]\nname = "test"\n', encoding="utf-8")
    (tmp_path / "rebrew-data.toml").write_text(data_toml, encoding="utf-8")
    (tmp_path / "src").mkdir(exist_ok=True)
    cfg = tmp_path / "replace_addr_macros.toml"
    if config_toml:
        cfg.write_text(config_toml, encoding="utf-8")
    return tmp_path, cfg


def test_scalar_exact_and_mixed_casts_and_block_removal(
    tmp_path: Path, capsys: pytest.CaptureFixture[str]
) -> None:
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x6b8300"]
name = "d3_CurrentFloor"
type = "int"
size = 4

["GOLDDE.0x661620"]
name = "d3_CurrentFloor"
type = "int"
size = 4
""",
    )
    hdr = root / "src" / "game_data.h"
    hdr.write_text("extern int d3_CurrentFloor;\n", encoding="utf-8")

    src = root / "src" / "foo.c"
    original = (
        "#include <stdio.h>\n"
        "\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_6B8300 0x661620\n"
        "#else\n"
        "#define ADDR_6B8300 0x6b8300\n"
        "#endif\n"
        "void f(void)\n"
        "{\n"
        "\tint a = *(int*) ADDR_6B8300;\n"
        "\tunsigned int b = *(unsigned int*) ADDR_6B8300;\n"
        "\tvoid* p = (void*) ADDR_6B8300;\n"
        "}\n"
    )
    src.write_text(original, encoding="latin-1")

    # Dry run writes nothing
    rc = tool.main(["--root", str(root), "--config", str(cfg)])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == original
    assert "WOULD CHANGE" in capsys.readouterr().out

    # Apply rewrites cleanly and removes the empty #if block
    tm_tsv = tmp_path / "type-mismatch.tsv"
    rc = tool.main(
        ["--root", str(root), "--config", str(cfg), "--apply", "--type-mismatch-out", str(tm_tsv)]
    )
    assert rc == 0
    rewritten = src.read_text(encoding="latin-1")
    expected = (
        "#include <stdio.h>\n"
        "extern int d3_CurrentFloor;\n"
        "\n"
        "void f(void)\n"
        "{\n"
        "\tint a = d3_CurrentFloor;\n"
        "\tunsigned int b = *(unsigned int*) &d3_CurrentFloor;\n"
        "\tvoid* p = (void*) &d3_CurrentFloor;\n"
        "}\n"
    )
    assert rewritten == expected
    # Matching access exists, so not listed in type-mismatch.tsv
    assert len(tm_tsv.read_text(encoding="utf-8").splitlines()) == 1

    # Idempotency: second run changes nothing
    capsys.readouterr()
    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == expected
    assert "0 kept" in capsys.readouterr().out


def test_missing_edition_row_in_data_toml_keeps_defines_even_with_config(
    tmp_path: Path, capsys: pytest.CaptureFixture[str]
) -> None:
    """rebrew-data.toml is the sole authority: config edition_addresses may never authorize deletion."""
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x6811b0"]
name = "str_dollar_C"
type = "char[]"
""",
        config_toml="""
[edition_addresses.str_dollar_C]
goldde = 0x62b800
""",
    )
    src = root / "src" / "msg.c"
    original = (
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_6811B0 0x62b800\n"
        "#else\n"
        "#define ADDR_6811B0 0x6811b0\n"
        "#endif\n"
        "void f(void) { puts((char*) ADDR_6811B0); }\n"
    )
    src.write_text(original, encoding="latin-1")

    # Without GOLDDE row in rebrew-data.toml, the file stays untouched
    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == original
    out = capsys.readouterr().out
    assert "no rebrew-data.toml row" in out

    # Once GOLDDE row is recorded in rebrew-data.toml, the tool deletes the #if block
    (root / "rebrew-data.toml").write_text(
        '["GOLDTL.0x6811b0"]\nname = "str_dollar_C"\ntype = "char[]"\n\n'
        '["GOLDDE.0x62b800"]\nname = "str_dollar_C"\ntype = "char[]"\n',
        encoding="utf-8",
    )
    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == (
        "extern char str_dollar_C[];\n"
        "void f(void) { puts(str_dollar_C); }\n"
    )


def test_scalar_all_mismatched_derefs_skipped_and_listed_in_type_mismatch_tsv(
    tmp_path: Path, capsys: pytest.CaptureFixture[str]
) -> None:
    """When every dereference differs from the declared type, keep the macro and list in type-mismatch.tsv."""
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x7e2510"]
name = "nt_ServerPort"
type = "short"
size = 2

["GOLDDE.0x78a884"]
name = "nt_ServerPort"
type = "short"
size = 2
""",
    )
    src = root / "src" / "winmain.c"
    original = (
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_7E2510 0x78a884\n"
        "#else\n"
        "#define ADDR_7E2510 0x7e2510\n"
        "#endif\n"
        "void w(void)\n"
        "{\n"
        "\t*(int*) ADDR_7E2510 = 1;\n"
        "\t*(int*) ADDR_7E2510 = 2;\n"
        "}\n"
    )
    src.write_text(original, encoding="latin-1")
    tm_tsv = tmp_path / "type-mismatch.tsv"

    rc = tool.main(
        ["--root", str(root), "--config", str(cfg), "--apply", "--type-mismatch-out", str(tm_tsv)]
    )
    assert rc == 0
    # Must NOT emit *(int*) &nt_ServerPort; macro stays untouched
    assert src.read_text(encoding="latin-1") == original
    out = capsys.readouterr().out
    assert "type mismatch" in out

    lines = tm_tsv.read_text(encoding="utf-8").splitlines()
    assert lines == [
        "name\tdeclared_type\taccess_types\tfiles",
        "nt_ServerPort\tshort\tint:2\tsrc/winmain.c",
    ]


def test_char_array_and_typed_array_and_interior_offset(tmp_path: Path) -> None:
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x7f4ca0"]
name = "gm_EntitySlotTable"
type = "char[]"

["GOLDDE.0x79cd40"]
name = "gm_EntitySlotTable"
type = "char[]"

["GOLDTL.0x688118"]
name = "msx_LocationTrackGroups"
type = "IdGroup[26]"
size = 7176

["GOLD.0x6094b0"]
name = "msx_LocationTrackGroups"
type = "IdGroup[26]"
size = 7176

["GOLDDE.0x632768"]
name = "msx_LocationTrackGroups"
type = "IdGroup[26]"
size = 7176

["GOLDTL.0x662d40"]
name = "d3_UnitAxisVectors"
type = "float[3]"
size = 12

["GOLDDE.0x615c40"]
name = "d3_UnitAxisVectors"
type = "float[3]"
size = 12
""",
    )
    hdr = root / "src" / "id_group.h"
    hdr.write_text(
        "typedef struct { int x; } IdGroup;\nextern IdGroup msx_LocationTrackGroups[26];\n",
        encoding="utf-8",
    )

    src = root / "src" / "bar.c"
    src.write_text(
        '#include "id_group.h"\n'
        "#if defined(REBREW_GOLD)\n"
        "#define ADDR_688128 0x6094c0\n"
        "#define ADDR_999999 0x900000\n"
        "#elif defined(REBREW_GOLDDE)\n"
        "#define ADDR_7F4CA0 0x79cd40\n"
        "#define ADDR_688128 0x632778\n"
        "#define ADDR_662D40 0x615c40\n"
        "#define ADDR_999999 0x910000\n"
        "#else\n"
        "#define ADDR_7F4CA0 0x7f4ca0\n"
        "#define ADDR_688128 0x688128\n"
        "#define ADDR_662D40 0x662d40\n"
        "#define ADDR_999999 0x999999\n"
        "#endif\n"
        "void g(int idx)\n"
        "{\n"
        "\tchar* s = (char*) (ADDR_7F4CA0);\n"
        "\tchar* s2 = (char*) ((int) ADDR_7F4CA0);\n"
        "\tint raw = ADDR_7F4CA0;\n"
        "\tint v = *(int*) (ADDR_7F4CA0 + idx * 4);\n"
        "\tfloat* axis = (float*) ADDR_662D40;\n"
        "\tfloat x0 = *(float*) ADDR_662D40;\n"
        "\t*(char*) (ADDR_688128 + idx) = 0;\n"
        "\t*(int*) ADDR_999999 = 1;\n"
        "}\n",
        encoding="latin-1",
    )

    unnamed_tsv = tmp_path / "unnamed.tsv"
    rc = tool.main(
        ["--root", str(root), "--config", str(cfg), "--apply", "--unnamed-out", str(unnamed_tsv)]
    )
    assert rc == 0

    expected = (
        '#include "id_group.h"\n'
        "extern float d3_UnitAxisVectors[3];\n"
        "extern char gm_EntitySlotTable[];\n"
        "#if defined(REBREW_GOLD)\n"
        "#define ADDR_999999 0x900000\n"
        "#elif defined(REBREW_GOLDDE)\n"
        "#define ADDR_999999 0x910000\n"
        "#else\n"
        "#define ADDR_999999 0x999999\n"
        "#endif\n"
        "void g(int idx)\n"
        "{\n"
        "\tchar* s = gm_EntitySlotTable;\n"
        "\tchar* s2 = gm_EntitySlotTable;\n"
        "\tint raw = (int) gm_EntitySlotTable;\n"
        "\tint v = *(int*) (gm_EntitySlotTable + idx * 4);\n"
        "\tfloat* axis = d3_UnitAxisVectors;\n"
        "\tfloat x0 = d3_UnitAxisVectors[0];\n"
        "\t*(char*) ((char*) msx_LocationTrackGroups + 0x10 + idx) = 0;\n"
        "\t*(int*) ADDR_999999 = 1;\n"
        "}\n"
    )
    assert src.read_text(encoding="latin-1") == expected

    tsv_lines = unnamed_tsv.read_text(encoding="utf-8").splitlines()
    assert len(tsv_lines) == 2
    assert tsv_lines[1].startswith("ADDR_999999\t0x999999\t0x900000\t0x910000\t1\t1\t")


def test_disagreement_left_untouched_and_reported(
    tmp_path: Path, capsys: pytest.CaptureFixture[str]
) -> None:
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x1015ea0"]
name = "d2_Controls"
type = "char *"
size = 4

["GOLDDE.0xfbb300"]
name = "d2_Controls"
type = "char *"
size = 4
""",
    )
    src = root / "src" / "bad.c"
    original = (
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_1015EA0 0x6a646a\n"
        "#else\n"
        "#define ADDR_1015EA0 0x1015ea0\n"
        "#endif\n"
        "char* h(void) { return *(char**) ADDR_1015EA0; }\n"
    )
    src.write_text(original, encoding="latin-1")

    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == original
    out = capsys.readouterr().out
    assert "LEAVE src/bad.c: ADDR_1015EA0 (d2_Controls+0x0)" in out
    assert "0x6a646a != expected 0xfbb300" in out


def test_nested_branch_places_extern_inside_enclosing_branch(tmp_path: Path) -> None:
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x6b8014"]
name = "d3_ActiveCamera"
type = "char *"
size = 4

["GOLDDE.0x661334"]
name = "d3_ActiveCamera"
type = "char *"
size = 4
""",
    )
    src = root / "src" / "cam.c"
    src.write_text(
        "#if defined(REBREW_GOLD)\n"
        "extern char* d3_ActiveCamera;\n"
        "char* f(void) { return d3_ActiveCamera; }\n"
        "#else\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_6B8014 0x661334\n"
        "#else\n"
        "#define ADDR_6B8014 0x6b8014\n"
        "#endif\n"
        "char* f(void) { return *(char**) ADDR_6B8014; }\n"
        "#endif\n",
        encoding="latin-1",
    )

    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    expected = (
        "#if defined(REBREW_GOLD)\n"
        "extern char* d3_ActiveCamera;\n"
        "char* f(void) { return d3_ActiveCamera; }\n"
        "#else\n"
        "extern char* d3_ActiveCamera;\n"
        "char* f(void) { return d3_ActiveCamera; }\n"
        "#endif\n"
    )
    assert src.read_text(encoding="latin-1") == expected


def test_partial_if_block_inserts_extern_before_if_not_inside(tmp_path: Path) -> None:
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x7e46ac"]
name = "main_LoopFlags"
type = "int"
size = 4

["GOLDDE.0x78c7f8"]
name = "main_LoopFlags"
type = "int"
size = 4
""",
    )
    src = root / "src" / "partial.c"
    src.write_text(
        "void helper(void);\n"
        "\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_7E46AC 0x78c7f8\n"
        "#define ADDR_999999 0x910000\n"
        "#else\n"
        "#define ADDR_7E46AC 0x7e46ac\n"
        "#define ADDR_999999 0x999999\n"
        "#endif\n"
        "int f(void) { return *(int*) ADDR_7E46AC + *(int*) ADDR_999999; }\n",
        encoding="latin-1",
    )

    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    expected = (
        "void helper(void);\n"
        "\n"
        "extern int main_LoopFlags;\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_999999 0x910000\n"
        "#else\n"
        "#define ADDR_999999 0x999999\n"
        "#endif\n"
        "int f(void) { return main_LoopFlags + *(int*) ADDR_999999; }\n"
    )
    assert src.read_text(encoding="latin-1") == expected


def test_step3_gate_rules() -> None:
    rm = tool.RowMetrics
    ok, _ = tool.evaluate_step3_gate(
        {"Europa1400Gold_TL.exe": {"_f": rm("EXACT", 100, 100, 0, 0)}},
        {"Europa1400Gold_TL.exe": {"_f": rm("RELOC", 100, 100, 1, 0)}},
    )
    assert ok

    ok, _ = tool.evaluate_step3_gate(
        {"server.dll": {"_f": rm("EXACT", 100, 100, 0, 0)}},
        {"server.dll": {"_f": rm("RELOC", 100, 100, 1, 0)}},
    )
    assert not ok

    ok, _ = tool.evaluate_step3_gate(
        {"Europa1400Gold_TL.exe": {"_f": rm("SIZE_MISMATCH", 544, 478, 12, 68)}},
        {"Europa1400Gold_TL.exe": {"_f": rm("SIZE_MISMATCH", 554, 289, 13, 265)}},
    )
    assert not ok

    ok, _ = tool.evaluate_step3_gate(
        {"Europa1400Gold_TL.exe": {"_f": rm("SIZE_MISMATCH", 900, 705, 10, 195)}},
        {"Europa1400Gold_TL.exe": {"_f": rm("SIZE_MISMATCH", 900, 699, 11, 201)}},
    )
    assert not ok

    ok, _ = tool.evaluate_step3_gate(
        {"GildeGold_TL.exe": {"_f": rm("SIZE_MISMATCH", 900, 400, 10, 500)}},
        {"GildeGold_TL.exe": {"_f": rm("SIZE_MISMATCH", 900, 404, 11, 496)}},
    )
    assert ok


def test_non_addr_edition_macros_and_unnamed_distinct_vas(tmp_path: Path) -> None:
    """Arbitrary `#define NAME 0x<addr>` edition macros follow the exact same rules as ADDR_."""
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x7f4ca0"]
name = "gm_EntitySlotTable"
type = "char[]"

["GOLD.0x770b80"]
name = "gm_EntitySlotTable"
type = "char[]"
""",
    )
    src_a = root / "src" / "a.c"
    src_a.write_text(
        "#if defined(REBREW_GOLD)\n"
        "#define ENTITY_TABLE_BASE 0x770b80\n"
        "#define TABLE_START 0x900100\n"
        "#else\n"
        "#define ENTITY_TABLE_BASE 0x7f4ca0\n"
        "#define TABLE_START 0x980100\n"
        "#endif\n"
        "int f(int i) { return *(int*) (ENTITY_TABLE_BASE + i) + *(int*) TABLE_START; }\n",
        encoding="latin-1",
    )
    src_b = root / "src" / "b.c"
    src_b.write_text(
        "#if defined(REBREW_GOLD)\n"
        "#define TABLE_START 0x900200\n"
        "#else\n"
        "#define TABLE_START 0x980200\n"
        "#endif\n"
        "int g(void) { return *(int*) TABLE_START; }\n",
        encoding="latin-1",
    )

    unnamed_tsv = tmp_path / "unnamed.tsv"
    rc = tool.main(
        ["--root", str(root), "--config", str(cfg), "--apply", "--unnamed-out", str(unnamed_tsv)]
    )
    assert rc == 0
    assert src_a.read_text(encoding="latin-1") == (
        "extern char gm_EntitySlotTable[];\n"
        "#if defined(REBREW_GOLD)\n"
        "#define TABLE_START 0x900100\n"
        "#else\n"
        "#define TABLE_START 0x980100\n"
        "#endif\n"
        "int f(int i) { return *(int*) (gm_EntitySlotTable + i) + *(int*) TABLE_START; }\n"
    )
    tsv_lines = unnamed_tsv.read_text(encoding="utf-8").splitlines()
    # Both TABLE_START definitions have distinct GOLDTL VAs and must appear as separate rows
    assert len(tsv_lines) == 3
    assert "TABLE_START\t0x980100\t0x900100\t-\t1\t1\tsrc/a.c" in tsv_lines
    assert "TABLE_START\t0x980200\t0x900200\t-\t1\t1\tsrc/b.c" in tsv_lines


def test_chained_alias_edition_macros_strict_and_cleanup(tmp_path: Path) -> None:
    """Chained `#define OUTER INNER` helpers stay until ALL editions verify, then both delete cleanly."""
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x1008524"]
name = "ai_ActiveMethodCount"
type = "int"
size = 4

["GOLD.0xf83ea4"]
name = "ai_ActiveMethodCount"
type = "int"
size = 4
""",
    )
    src = root / "src" / "push.c"
    original = (
        "#ifdef REBREW_GOLD\n"
        "#define VA_1008524 0xf83ea4\n"
        "#else\n"
        "#define VA_1008524 0x1008524\n"
        "#endif\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define ACTIVE_METHOD_COUNT 0xfb0064\n"
        "#else\n"
        "#define ACTIVE_METHOD_COUNT VA_1008524\n"
        "#endif\n"
        "int f(void) { return *(int*) ACTIVE_METHOD_COUNT; }\n"
    )
    src.write_text(original, encoding="latin-1")

    # Missing GOLDDE row -> neither ACTIVE_METHOD_COUNT nor VA_1008524 may be deleted!
    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == original

    # Once GOLDDE row lands in rebrew-data.toml, BOTH macros and BOTH #if blocks are deleted
    (root / "rebrew-data.toml").write_text(
        '["GOLDTL.0x1008524"]\nname = "ai_ActiveMethodCount"\ntype = "int"\nsize = 4\n\n'
        '["GOLD.0xf83ea4"]\nname = "ai_ActiveMethodCount"\ntype = "int"\nsize = 4\n\n'
        '["GOLDDE.0xfb0064"]\nname = "ai_ActiveMethodCount"\ntype = "int"\nsize = 4\n',
        encoding="utf-8",
    )
    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == (
        "extern int ai_ActiveMethodCount;\n"
        "int f(void) { return ai_ActiveMethodCount; }\n"
    )


def test_function_body_defines_place_extern_at_file_scope_and_remove_undef(
    tmp_path: Path,
) -> None:
    """Function-body `#if` blocks place `extern` at file scope and clean up `#undef`."""
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x774800"]
name = "gm_ActiveTownIndex"
type = "unsigned char"
size = 1

["GOLD.0x6f2448"]
name = "gm_ActiveTownIndex"
type = "unsigned char"
size = 1
""",
    )
    src = root / "src" / "angriff.c"
    src.write_text(
        "/* ADDRESS: GOLDTL 0x0056bfd0 */\n"
        "/* ADDRESS: GOLD 0x00563c60 */\n"
        "unsigned char run(void)\n"
        "{\n"
        "#if defined(REBREW_GOLD)\n"
        "#define ANGRIFF_TOWN 0x6f2448\n"
        "#else\n"
        "#define ANGRIFF_TOWN 0x774800\n"
        "#endif\n"
        "\tunsigned char t = *(unsigned char*) ANGRIFF_TOWN;\n"
        "\treturn t;\n"
        "#undef ANGRIFF_TOWN\n"
        "}\n",
        encoding="latin-1",
    )

    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == (
        "extern unsigned char gm_ActiveTownIndex;\n"
        "/* ADDRESS: GOLDTL 0x0056bfd0 */\n"
        "/* ADDRESS: GOLD 0x00563c60 */\n"
        "unsigned char run(void)\n"
        "{\n"
        "\tunsigned char t = gm_ActiveTownIndex;\n"
        "\treturn t;\n"
        "}\n"
    )


def test_literal_storage_kind_and_referenced_helper_skipped(tmp_path: Path) -> None:
    """Compiler literals (`storage_kind = 'literal'`) and macros used by surviving #defines stay untouched."""
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x66414c"]
name = "flt_0_3"
type = "float"
size = 4
storage_kind = "literal"

["GOLD.0x5ebb30"]
name = "flt_0_3"
type = "float"
size = 4
storage_kind = "literal"

["GOLDTL.0x774800"]
name = "gm_ActiveTownIndex"
type = "unsigned char"
size = 1

["GOLD.0x6f2448"]
name = "gm_ActiveTownIndex"
type = "unsigned char"
size = 1
""",
    )
    src = root / "src" / "lit.c"
    original = (
        "#if defined(REBREW_GOLD)\n"
        "#define LIT_0_3 0x5ebb30\n"
        "#define VA_774800 0x6f2448\n"
        "#else\n"
        "#define LIT_0_3 0x66414c\n"
        "#define VA_774800 0x774800\n"
        "#endif\n"
        "#define TOWN_DEREF (*(unsigned char*) VA_774800)\n"
        "float f(void) { return *(float*) LIT_0_3 + (float) TOWN_DEREF; }\n"
    )
    src.write_text(original, encoding="latin-1")

    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == original


def test_nested_gold_else_goldde_and_client_only_server_guard(tmp_path: Path) -> None:
    """Handles `#if !defined(REBREW_SERVER)` and nested GOLD/GOLDDE `#if` blocks cleanly."""
    root, cfg = _make_project(
        tmp_path,
        data_toml="""
["GOLDTL.0x1015f40"]
name = "d2_Windows"
type = "char[]"

["GOLD.0xf8f120"]
name = "d2_Windows"
type = "char[]"

["GOLDDE.0xfbb3a0"]
name = "d2_Windows"
type = "char[]"
""",
    )
    src = root / "src" / "aemter_like.c"
    src.write_text(
        "#if !defined(REBREW_SERVER)\n"
        "#if defined(REBREW_GOLD)\n"
        "#define WIN_BASE 0xf8f120\n"
        "#else\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define WIN_BASE 0xfbb3a0\n"
        "#else\n"
        "#define WIN_BASE 0x1015f40\n"
        "#endif\n"
        "#endif\n"
        "char* g(int off) { return (char*) (WIN_BASE + off); }\n"
        "#endif\n",
        encoding="latin-1",
    )

    rc = tool.main(["--root", str(root), "--config", str(cfg), "--apply"])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == (
        "#if !defined(REBREW_SERVER)\n"
        "extern char d2_Windows[];\n"
        "char* g(int off) { return (char*) (d2_Windows + off); }\n"
        "#endif\n"
    )

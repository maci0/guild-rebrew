from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "scripts") not in sys.path:
    sys.path.insert(0, str(ROOT / "scripts"))

import name_literal_addresses as nla  # noqa: E402


class FakeNativeVerifier:
    """Deterministic NativeVerifier for unit tests (no PE binaries required)."""

    def __init__(
        self,
        *,
        fn_operands: dict[tuple[str, int], set[int]],
        va_kinds: dict[tuple[str, int], str],
        strings: dict[tuple[str, int], tuple[str, int]] | None = None,
    ) -> None:
        self.fn_operands = fn_operands
        self.va_kinds = va_kinds
        self.strings = strings or {}

    def get_function_operands(self, module: str, fn_va: int, fn_size: int) -> set[int]:
        return set(self.fn_operands.get((module, fn_va), set()))

    def classify_va(self, module: str, va: int) -> str | None:
        return self.va_kinds.get((module, va))

    def read_ascii_string(self, module: str, va: int) -> tuple[str, int] | None:
        return self.strings.get((module, va))


def _write_synthetic_project(
    base: Path,
    *,
    functions_toml: str,
    data_toml: str,
    sources: dict[str, str],
    headers: dict[str, str] | None = None,
) -> Path:
    (base / "rebrew-project.toml").write_text(
        '[project]\nname = "test"\ndefault_target = "goldtl.exe"\n\n'
        '[targets."goldtl.exe"]\nmodule = "GOLDTL"\nbinary = "bin/tl.exe"\nreversed_dir = "src"\n\n'
        '[targets."gold.exe"]\nmodule = "GOLD"\nbinary = "bin/gold.exe"\nreversed_dir = "src"\ndefines = ["REBREW_GOLD"]\n\n'
        '[targets."goldde.exe"]\nmodule = "GOLDDE"\nbinary = "bin/de.exe"\nreversed_dir = "src"\ndefines = ["REBREW_GOLDDE"]\n',
        encoding="utf-8",
    )
    (base / "rebrew-functions.toml").write_text(functions_toml, encoding="utf-8")
    (base / "rebrew-data.toml").write_text(data_toml, encoding="utf-8")
    for rel, content in sources.items():
        p = base / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(content, encoding="latin-1")
    for rel, content in (headers or {}).items():
        p = base / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(content, encoding="latin-1")
    return base


def test_rewrites_strings_code_and_bare_bounds_and_is_idempotent(tmp_path: Path) -> None:
    src_text = (
        '#include "demo.h"\n'
        "\n"
        "int __cdecl tb_SetCallbackPaused(int, int);\n"
        "void __cdecl log_msg(const char*);\n"
        "void __cdecl evt_ImportCommand(const char*, void*, int);\n"
        "\n"
        "void __cdecl sample_func(char* buf)\n"
        "{\n"
        "\tint a;\n"
        "\tint x;\n"
        "\tlog_msg((char*) 0x6a4618);\n"
        "\tlog_msg(((const char*) 0x6a4618));\n"
        "\t((int (__cdecl*)(char*, int)) 0x4a1230)(buf, 0);\n"
        "\t(*(void (__cdecl*)(char*)) 0x5284d0)(buf);\n"
        "\tevt_ImportCommand((const char*) 0x6a4618, (void*) 0x40d940, 1);\n"
        "\ttb_SetCallbackPaused(0x5315f0, 1);\n"
        "\ttb_SetCallbackPaused((int) 0x5315f0, 0);\n"
        "\tfor (a = 0x14d0020; a < 0x14d0c20; a += 4) {\n"
        "\t\tx = 0x4b000c;\n"
        "\t}\n"
        "\tx = (int) 0x700100;\n"
        "}\n"
    )
    proj = _write_synthetic_project(
        tmp_path,
        functions_toml=(
            "format = 3\n\n"
            '["GOLDTL.0x401000"]\nfile = "src/sample.c"\nname = "sample_func"\nsymbol = "_sample_func"\nsize = 128\nkind = "FUNCTION"\n\n'
            '["GOLDTL.0x4a1230"]\nfile = "src/other.c"\nname = "gm_ShowDialog"\nsymbol = "_gm_ShowDialog"\nsize = 32\nkind = "FUNCTION"\n\n'
            '["GOLDTL.0x5284d0"]\nfile = "src/other.c"\nname = "gm_UpdateSmoke"\nsymbol = "_gm_UpdateSmoke"\nsize = 32\nkind = "FUNCTION"\n\n'
            '["GOLDTL.0x40d940"]\nfile = "src/other.c"\nname = "CreateObjectAtDummy"\nsymbol = "_CreateObjectAtDummy"\nsize = 32\nkind = "FUNCTION"\n\n'
            '["GOLDTL.0x5315f0"]\nfile = "src/other.c"\nname = "gm_AdvanceGameClock"\nsymbol = "_gm_AdvanceGameClock"\nsize = 32\nkind = "FUNCTION"\n'
        ),
        data_toml=(
            "format = 2\n\n"
            '["GOLDTL.0x6a4618"]\nname = "str_greeting"\ntype = "char[]"\nsize = 6\n\n'
            '["GOLDTL.0x14d0020"]\nname = "ch_CharacterSlots"\ntype = "void *[]"\nsize = 3072\n\n'
            '["GOLDTL.0x700100"]\nname = "g_counter"\ntype = "int"\nsize = 4\n'
        ),
        sources={"src/sample.c": src_text},
        headers={
            "src/demo.h": "int __cdecl gm_ShowDialog(char*, int);\n",
        },
    )

    verifier = FakeNativeVerifier(
        fn_operands={
            ("GOLDTL", 0x401000): {
                0x6A4618,
                0x4A1230,
                0x5284D0,
                0x40D940,
                0x5315F0,
                0x14D0020,
                0x14D0C20,
                0x700100,
                # 0x4b000c intentionally NOT in native operands -> plain number, must stay!
            }
        },
        va_kinds={
            ("GOLDTL", 0x6A4618): "data",
            ("GOLDTL", 0x4A1230): "code",
            ("GOLDTL", 0x5284D0): "code",
            ("GOLDTL", 0x40D940): "code",
            ("GOLDTL", 0x5315F0): "code",
            ("GOLDTL", 0x14D0020): "data",
            ("GOLDTL", 0x14D0C20): "data",
            ("GOLDTL", 0x700100): "data",
            ("GOLDTL", 0x4B000C): "code",
        },
        strings={("GOLDTL", 0x6A4618): ("hello", 6)},
    )

    factory = lambda _root, _targets: verifier

    # 1. Dry run must not modify disk
    rc = nla.main(["--root", str(proj), "src/sample.c"], verifier_factory=factory)
    assert rc == 0
    assert (proj / "src/sample.c").read_text(encoding="latin-1") == src_text

    # 2. Apply rewrites cleanly
    rc = nla.main(["--root", str(proj), "--apply", "src/sample.c"], verifier_factory=factory)
    assert rc == 0
    rewritten = (proj / "src/sample.c").read_text(encoding="latin-1")

    expected = (
        '#include "demo.h"\n'
        "extern char str_greeting[];\n"
        "void __cdecl gm_UpdateSmoke(char*);\n"
        "void __cdecl CreateObjectAtDummy(void);\n"
        "void __cdecl gm_AdvanceGameClock(void);\n"
        "extern void *ch_CharacterSlots[];\n"
        "extern int g_counter;\n"
        "\n"
        "int __cdecl tb_SetCallbackPaused(int, int);\n"
        "void __cdecl log_msg(const char*);\n"
        "void __cdecl evt_ImportCommand(const char*, void*, int);\n"
        "\n"
        "void __cdecl sample_func(char* buf)\n"
        "{\n"
        "\tint a;\n"
        "\tint x;\n"
        "\tlog_msg(str_greeting);\n"
        "\tlog_msg(str_greeting);\n"
        "\tgm_ShowDialog(buf, 0);\n"
        "\tgm_UpdateSmoke(buf);\n"
        "\tevt_ImportCommand(str_greeting, (void*) CreateObjectAtDummy, 1);\n"
        "\ttb_SetCallbackPaused((int) gm_AdvanceGameClock, 1);\n"
        "\ttb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);\n"
        "\tfor (a = (int) ch_CharacterSlots; a < ((int) ch_CharacterSlots + 0xc00); a += 4) {\n"
        "\t\tx = 0x4b000c;\n"
        "\t}\n"
        "\tx = (int) &g_counter;\n"
        "}\n"
    )
    assert rewritten == expected

    # 3. Idempotent on second run
    rc = nla.main(["--root", str(proj), "--apply", "src/sample.c"], verifier_factory=factory)
    assert rc == 0
    assert (proj / "src/sample.c").read_text(encoding="latin-1") == expected


def test_respects_missing_rows_type_mismatch_and_editions(tmp_path: Path) -> None:
    src_text = (
        "#define I32(a) (*(int*)(a))\n"
        "extern char* d3_ActiveCamera;\n"
        "void __cdecl log_msg(const char*);\n"
        "\n"
        "void __cdecl multi_func(void)\n"
        "{\n"
        "#if defined(REBREW_GOLD)\n"
        "\tlog_msg((char*) 0x600444);\n"
        "\tif (I32(0xfc2dec) == 0) { return; }\n"
        "#endif\n"
        "\t((void (__cdecl*)(void)) 0x44c3f0)();\n"
        "}\n"
    )
    proj = _write_synthetic_project(
        tmp_path,
        functions_toml=(
            "format = 3\n\n"
            '["GOLD.0x402000"]\nfile = "src/multi.c"\nname = "multi_func"\nsymbol = "_multi_func"\nsize = 64\nkind = "FUNCTION"\n\n'
            '["GOLD.0x44c3f0"]\nsize = 32\n'  # retired / unnamed
        ),
        data_toml=(
            "format = 2\n\n"
            '["GOLD.0xfc2dec"]\nname = "d3_ActiveCamera"\ntype = "char*"\nsize = 4\n'
            # 0x600444 intentionally absent from rebrew-data.toml
        ),
        sources={"src/multi.c": src_text},
    )

    verifier = FakeNativeVerifier(
        fn_operands={("GOLD", 0x402000): {0x600444, 0xFC2DEC, 0x44C3F0}},
        va_kinds={
            ("GOLD", 0x600444): "data",
            ("GOLD", 0xFC2DEC): "data",
            ("GOLD", 0x44C3F0): "code",
        },
        strings={("GOLD", 0x600444): ("%sgebaeude/*%s.ogr", 19)},
    )
    report_dir = tmp_path / "reports"
    rc = nla.main(
        ["--root", str(proj), "--apply", "--report-missing", str(report_dir), "src/multi.c"],
        verifier_factory=lambda _r, _t: verifier,
    )
    assert rc == 0
    # Nothing rewritten because 0x600444 lacks a data row, 0xfc2dec is a deref-macro mismatch, 0x44c3f0 is unnamed
    assert (proj / "src/multi.c").read_text(encoding="latin-1") == src_text

    data_tsv = (report_dir / "data-rows.tsv").read_text(encoding="utf-8")
    assert "GOLD\t0x600444\t" in data_tsv
    assert "\tchar[]\t19\t" in data_tsv

    unnamed_tsv = (report_dir / "unnamed.tsv").read_text(encoding="utf-8")
    assert "GOLD\t0x44c3f0\tfnptr_call\t" in unnamed_tsv

    tm_tsv = (report_dir / "type-mismatch.tsv").read_text(encoding="utf-8")
    assert "src/multi.c\t9\tGOLD\t0xfc2dec\td3_ActiveCamera\tchar*\tI32(0xfc2dec)" in tm_tsv


def test_multimodule_requires_every_active_module_row(tmp_path: Path) -> None:
    src_text = (
        "int __cdecl tb_SetCallbackPaused(int, int);\n"
        "void __cdecl shared_fn(void)\n"
        "{\n"
        "\ttb_SetCallbackPaused(0x538060, 1);\n"
        "\ttb_SetCallbackPaused(0x599990, 0);\n"
        "}\n"
    )
    proj = _write_synthetic_project(
        tmp_path,
        functions_toml=(
            "format = 3\n\n"
            '["GOLDTL.0x410000"]\nfile = "src/shared.c"\nname = "shared_fn"\nsymbol = "_shared_fn"\nsize = 64\nkind = "FUNCTION"\n\n'
            '["GOLDDE.0x411000"]\nfile = "src/shared.c"\nname = "shared_fn"\nsymbol = "_shared_fn"\nsize = 64\nkind = "FUNCTION"\n\n'
            '["GOLDTL.0x538060"]\nfile = "src/clk.c"\nname = "gm_AdvanceGameClock"\nsymbol = "_gm_AdvanceGameClock"\nsize = 32\nkind = "FUNCTION"\n\n'
            '["GOLDDE.0x51f960"]\nfile = "src/clk.c"\nname = "gm_AdvanceGameClock"\nsymbol = "_gm_AdvanceGameClock"\nsize = 32\nkind = "FUNCTION"\n\n'
            '["GOLDTL.0x599990"]\nfile = "src/only_tl.c"\nname = "tl_OnlyHelper"\nsymbol = "_tl_OnlyHelper"\nsize = 32\nkind = "FUNCTION"\n'
        ),
        data_toml="format = 2\n",
        sources={"src/shared.c": src_text},
    )

    verifier = FakeNativeVerifier(
        fn_operands={
            ("GOLDTL", 0x410000): {0x538060, 0x599990},
            ("GOLDDE", 0x411000): {0x51F960, 0x599990},
        },
        va_kinds={
            ("GOLDTL", 0x538060): "code",
            ("GOLDDE", 0x51F960): "code",
            ("GOLDTL", 0x599990): "code",
        },
    )
    rc = nla.main(
        ["--root", str(proj), "--apply", "src/shared.c"],
        verifier_factory=lambda _r, _t: verifier,
    )
    assert rc == 0
    out = (proj / "src/shared.c").read_text(encoding="latin-1")
    # 0x538060 has rows in BOTH GOLDTL and GOLDDE -> rewritten!
    assert "tb_SetCallbackPaused((int) gm_AdvanceGameClock, 1);" in out
    # 0x599990 lacks a GOLDDE row -> preserved!
    assert "tb_SetCallbackPaused(0x599990, 0);" in out


def test_edge_cases_asm_ddscaps_edition_macros_and_bounds(tmp_path: Path) -> None:
    src_text = (
        "#define BRIBERY_VA(a, b) (a)\n"
        "typedef void (__cdecl *CALLBACK)(void);\n"
        "extern int gm_LocalPlayerSlot;\n"
        "extern int g_next_global;\n"
        "int __cdecl main_RunFrameLoop(int, int);\n"
        "\n"
        "void __cdecl edge_fn(void)\n"
        "{\n"
        "\tint caps[1];\n"
        "\tint idx;\n"
        "\tCALLBACK cb;\n"
        "\tcaps[0] = 0x401000;\n"
        "\tcb = (CALLBACK) 0x455e60;\n"
        "\tmain_RunFrameLoop(BRIBERY_VA(0x59d6b0, 0x582950), 1);\n"
        "\tfor (idx = 0x6f58b0; idx < 0x6f5a70; idx += 0x38) {\n"
        "\t\tidx += gm_LocalPlayerSlot;\n"
        "\t}\n"
        "\tfor (idx = 0xf812a0; idx < 0xf812e0; idx += 8) {\n"
        "\t\tidx += 0;\n"
        "\t}\n"
        "\t__asm {\n"
        "\t\tmov esi, 0x1052bd0\n"
        "\t}\n"
        "}\n"
    )
    proj = _write_synthetic_project(
        tmp_path,
        functions_toml=(
            "format = 3\n\n"
            '["GOLD.0x403000"]\nfile = "src/edge.c"\nname = "edge_fn"\nsymbol = "_edge_fn"\nsize = 128\nkind = "FUNCTION"\n\n'
            '["GOLD.0x401000"]\nfile = "src/crc.c"\nname = "vfs_CalcCrc32"\nsymbol = "_vfs_CalcCrc32"\nsize = 32\nkind = "FUNCTION"\n\n'
            '["GOLD.0x455e60"]\nfile = "src/cb.c"\nname = "d3_RasterCb"\nsymbol = "_d3_RasterCb"\nsize = 32\nkind = "FUNCTION"\n\n'
            '["GOLD.0x59d6b0"]\nfile = "src/b.c"\nname = "d2_Bribery"\nsymbol = "_d2_Bribery"\nsize = 32\nkind = "FUNCTION"\n'
        ),
        data_toml=(
            "format = 2\n\n"
            '["GOLD.0x6f25b8"]\nname = "gm_LocalPlayerSlot"\ntype = "int"\nsize = 4\n\n'
            '["GOLD.0x6f5a70"]\nname = "g_next_global"\ntype = "int"\nsize = 4\n\n'
            '["GOLD.0xf812a0"]\nname = "d2_RadioSlots"\ntype = "char[]"\n\n'
            '["GOLD.0xf812e0"]\nname = "g_aux_entity_count"\ntype = "int"\nsize = 4\n\n'
            '["GOLD.0x1052bd0"]\nname = "d3_RenderQualityFlags"\ntype = "char[]"\n'
        ),
        sources={"src/edge.c": src_text},
    )
    verifier = FakeNativeVerifier(
        fn_operands={
            ("GOLD", 0x403000): {
                0x401000,
                0x455E60,
                0x59D6B0,
                0x6F58B0,
                0x6F5A70,
                0xF812A0,
                0xF812E0,
                0x1052BD0,
            }
        },
        va_kinds={
            ("GOLD", 0x401000): "code",
            ("GOLD", 0x455E60): "code",
            ("GOLD", 0x59D6B0): "code",
            ("GOLD", 0x6F58B0): "data",
            ("GOLD", 0x6F5A70): "data",
            ("GOLD", 0xF812A0): "data",
            ("GOLD", 0xF812E0): "data",
            ("GOLD", 0x1052BD0): "data",
        },
    )
    rc = nla.main(
        ["--root", str(proj), "--apply", "src/edge.c"],
        verifier_factory=lambda _r, _t: verifier,
    )
    assert rc == 0
    out = (proj / "src/edge.c").read_text(encoding="latin-1")
    # 0x401000 DDSCAPS constant stays untouched
    assert "caps[0] = 0x401000;" in out
    # Custom typedef cast keeps cast without adding (int)
    assert "cb = (CALLBACK) d3_RasterCb;" in out
    # Edition macro BRIBERY_VA stays untouched
    assert "BRIBERY_VA(0x59d6b0, 0x582950)" in out
    # Loop with unnamed base does NOT bind to scalar gm_LocalPlayerSlot nor adjacent g_next_global
    assert "for (idx = 0x6f58b0; idx < 0x6f5a70; idx += 0x38)" in out
    # Loop with known array base d2_RadioSlots binds upper bound to d2_RadioSlots + 0x40 (not g_aux_entity_count!)
    assert "for (idx = (int) d2_RadioSlots; idx < ((int) d2_RadioSlots + 0x40); idx += 8)" in out
    # Inline __asm stays untouched
    assert "mov esi, 0x1052bd0" in out


def test_wide_same_line_loop_bound_and_ifdef_visibility(tmp_path: Path) -> None:
    src_text = (
        "#include <stdio.h>\n"
        "\n"
        "#if defined(REBREW_GOLD)\n"
        "void __cdecl win_loop(void)\n"
        "{\n"
        "\tint a;\n"
        "\tfor (a = 0x10161d0; a < 0x102ce50; a += 0x3cc) {\n"
        "\t\t*(int*) a = (int) 0xfd7ba0;\n"
        "\t}\n"
        "}\n"
        "#else\n"
        "extern char d3_Universes[];\n"
        "#endif\n"
    )
    proj = _write_synthetic_project(
        tmp_path,
        functions_toml=(
            "format = 3\n\n"
            '["GOLD.0x404000"]\nfile = "src/win.c"\nname = "win_loop"\nsymbol = "_win_loop"\nsize = 64\nkind = "FUNCTION"\n'
        ),
        data_toml=(
            "format = 2\n\n"
            '["GOLD.0x10161d0"]\nname = "d2_WindowActiveView"\ntype = "char[]"\n\n'
            '["GOLD.0xfd7ba0"]\nname = "d3_Universes"\ntype = "char[]"\n'
        ),
        sources={"src/win.c": src_text},
    )
    verifier = FakeNativeVerifier(
        fn_operands={("GOLD", 0x404000): {0x10161D0, 0x102CE50, 0xFD7BA0}},
        va_kinds={
            ("GOLD", 0x10161D0): "data",
            ("GOLD", 0x102CE50): "data",
            ("GOLD", 0xFD7BA0): "data",
        },
    )
    rc = nla.main(
        ["--root", str(proj), "--apply", "src/win.c"],
        verifier_factory=lambda _r, _t: verifier,
    )
    assert rc == 0
    out = (proj / "src/win.c").read_text(encoding="latin-1")
    # Both loop bounds symbolized (span 0x16c80 <= same_line_bound_max_span)
    assert "for (a = (int) d2_WindowActiveView; a < ((int) d2_WindowActiveView + 0x16c80); a += 0x3cc)" in out
    # d3_Universes declared at top because the existing declaration was only in the #else branch!
    assert "extern char d3_Universes[];\n" in out.split("#if defined(REBREW_GOLD)")[0]
    assert "*(int*) a = (int) d3_Universes;" in out



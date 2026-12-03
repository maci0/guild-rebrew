"""Unit tests for scripts/name_raw_addresses.py driving the real CLI entry point."""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))

import name_raw_addresses as nra  # noqa: E402


def _make_project(tmp_path: Path) -> Path:
    """Create a minimal Rebrew project layout for end-to-end entry-point tests."""
    (tmp_path / "rebrew-project.toml").write_text(
        """[project]
name = "Test"
default_target = "Europa1400Gold_TL.exe"
shared_dir = "src"

[targets."Europa1400Gold_TL.exe"]
module = "GOLDTL"
reversed_dir = "src"
defines = []

[targets."Europa1400Gold.exe"]
module = "GOLD"
reversed_dir = "src"
defines = ["REBREW_GOLD"]

[targets."GildeGold_TL.exe"]
module = "GOLDDE"
reversed_dir = "src"
defines = ["REBREW_GOLDDE"]

[targets."server.dll"]
module = "SERVER"
reversed_dir = "src"
defines = ["REBREW_SERVER"]

[metadata]
backend = "toml"
""",
        encoding="utf-8",
    )
    (tmp_path / "rebrew-data.toml").write_text(
        """format = 2

["GOLDTL.0x007f4c00"]
name = "gm_GameTime"
kind = "GLOBAL"
type = "int"
size = 4
section = ".data"

["GOLDTL.0x007f4ca0"]
name = "gm_EntitySlotTable"
kind = "GLOBAL"
type = "char[]"
size = 0x1000
section = ".bss"

["GOLDTL.0x006b8300"]
name = "d3_CurrentFloor"
kind = "GLOBAL"
type = "int"
size = 4
section = ".bss"

["GOLD.0x00770ae0"]
name = "gm_GameTime"
kind = "GLOBAL"
type = "int"
size = 4
section = ".data"

["GOLD.0x00770b80"]
name = "gm_EntitySlotTable"
kind = "GLOBAL"
type = "char[]"
size = 0x1000
section = ".bss"

["GOLD.0x00631000"]
name = "g_gold_arr"
kind = "GLOBAL"
type = "int[8]"
size = 32
section = ".bss"

["GOLDTL.0x007f9999"]
name = "unlinked_Global"
kind = "GLOBAL"
type = "int"
size = 4
section = ".bss"

["SERVER.0x10035880"]
name = "g_current_year"
kind = "GLOBAL"
type = "int"
size = 4
section = ".data"
""",
        encoding="utf-8",
    )
    (tmp_path / "rebrew-functions.toml").write_text(
        """format = 3

["GOLDTL.0x00401000"]
file = "src/sample.c"
name = "test_fn"
kind = "FUNCTION"
status = "EXACT"
size = 32

["GOLDDE.0x00401000"]
file = "src/sample.c"
name = "test_fn"
kind = "FUNCTION"
status = "RELOC"
size = 32

["GOLD.0x00401000"]
file = "src/gold_only.c"
name = "gold_fn"
kind = "FUNCTION"
status = "RELOC"
size = 32

["SERVER.0x10001000"]
file = "src/srv_exact.c"
name = "srv_fn"
kind = "FUNCTION"
status = "EXACT"
size = 32
""",
        encoding="utf-8",
    )
    for sub in ("stubs/goldtl", "stubs/gold"):
        (tmp_path / sub).mkdir(parents=True, exist_ok=True)
        (tmp_path / sub / "defs.c").write_text(
            "int gm_GameTime;\nchar gm_EntitySlotTable[4096];\nint d3_CurrentFloor;\nint g_gold_arr[8];\n",
            encoding="utf-8",
        )
    (tmp_path / "src").mkdir(parents=True, exist_ok=True)
    (tmp_path / "src/srv_defs.c").write_text("int g_current_year;\n", encoding="utf-8")
    return tmp_path


def test_direct_casts_interior_and_idempotence(tmp_path: Path) -> None:
    proj = _make_project(tmp_path)
    src = proj / "src/sample.c"
    original = (
        "#include <stdio.h>\n"
        "\n"
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "/* ADDRESS: GOLDDE 0x00401000 */\n"
        "int __cdecl test_fn(int id)\n"
        "{\n"
        "    int t = *(int*) 0x7f4c00;\n"
        "    char* p = (char*) 0x7f4ca0;\n"
        "    char* q = (char*) 0x7f4ca9;\n"
        "    int x = *(int*) (0x7f4ca0 + id * 4);\n"
        "    int u = *(int*) 0x7f8888;\n"
        "    int m = *(int*) 0x7f9999;\n"
        "    return t + p[0] + q[0] + x + u + m;\n"
        "}\n"
    )
    src.write_text(original, encoding="latin-1")
    unnamed_tsv = proj / "unnamed.tsv"
    missing_tsv = proj / "missing.tsv"

    rc = nra.main([str(src), "--unnamed-out", str(unnamed_tsv), "--missing-links-out", str(missing_tsv)])
    assert rc == 0
    assert src.read_text(encoding="latin-1") == original
    assert "0x007f8888" in unnamed_tsv.read_text(encoding="utf-8")
    assert "unlinked_Global" in missing_tsv.read_text(encoding="utf-8")

    rc = nra.main(["--apply", str(src)])
    assert rc == 0
    expected = (
        "#include <stdio.h>\n"
        "extern char gm_EntitySlotTable[];\n"
        "extern int gm_GameTime;\n"
        "\n"
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "/* ADDRESS: GOLDDE 0x00401000 */\n"
        "int __cdecl test_fn(int id)\n"
        "{\n"
        "    int t = gm_GameTime;\n"
        "    char* p = gm_EntitySlotTable;\n"
        "    char* q = (gm_EntitySlotTable + 0x9);\n"
        "    int x = *(int*) (gm_EntitySlotTable + id * 4);\n"
        "    int u = *(int*) 0x7f8888;\n"
        "    int m = *(int*) 0x7f9999;\n"
        "    return t + p[0] + q[0] + x + u + m;\n"
        "}\n"
    )
    assert src.read_text(encoding="latin-1") == expected

    # Idempotence
    assert nra.main(["--apply", str(src)]) == 0
    assert src.read_text(encoding="latin-1") == expected


def test_ifdef_define_and_selector_macros(tmp_path: Path) -> None:
    proj = _make_project(tmp_path)
    src = proj / "src/sample.c"
    src.write_text(
        "#if defined(REBREW_GOLDDE)\n"
        "#define ADDR_6B8300 0x661620\n"
        "#define PICK(tl, de) (de)\n"
        "#else\n"
        "#define ADDR_6B8300 0x6b8300\n"
        "#define PICK(tl, de) (tl)\n"
        "#endif\n"
        "\n"
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "/* ADDRESS: GOLDDE 0x00401000 */\n"
        "int __cdecl test_fn(void)\n"
        "{\n"
        "    return *(int*) ADDR_6B8300 + *(int*) PICK(0x7f4c00, 0x79cca0);\n"
        "}\n",
        encoding="latin-1",
    )

    assert nra.main(["--apply", str(src)]) == 0
    expected = (
        "\n"
        "extern int d3_CurrentFloor;\n"
        "extern int gm_GameTime;\n"
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "/* ADDRESS: GOLDDE 0x00401000 */\n"
        "int __cdecl test_fn(void)\n"
        "{\n"
        "    return d3_CurrentFloor + gm_GameTime;\n"
        "}\n"
    )
    assert src.read_text(encoding="latin-1") == expected
    assert nra.main(["--apply", str(src)]) == 0
    assert src.read_text(encoding="latin-1") == expected


def test_respects_existing_and_optin_headers(tmp_path: Path) -> None:
    proj = _make_project(tmp_path)
    (proj / "src/hdr.h").write_text(
        "#ifndef HDR_H\n"
        "#define HDR_H\n"
        "extern int gm_GameTime;\n"
        "#if defined(OPT_IN_FLOOR)\n"
        "extern int d3_CurrentFloor;\n"
        "#endif\n"
        "#endif\n",
        encoding="latin-1",
    )
    src = proj / "src/sample.c"
    src.write_text(
        '#include "hdr.h"\n'
        "\n"
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "int __cdecl test_fn(void)\n"
        "{\n"
        "    return *(int*) 0x7f4c00 + *(int*) 0x6b8300;\n"
        "}\n",
        encoding="latin-1",
    )

    assert nra.main(["--apply", str(src)]) == 0
    rewritten = src.read_text(encoding="latin-1")
    assert "extern int gm_GameTime;" not in rewritten
    assert "extern int d3_CurrentFloor;\n" in rewritten
    assert "return gm_GameTime + d3_CurrentFloor;" in rewritten


def test_struct_brace_guard_macro_parens_and_array_decl(tmp_path: Path) -> None:
    proj = _make_project(tmp_path)
    src = proj / "src/gold_only.c"
    src.write_text(
        "typedef struct Box {\n"
        "#if defined(REBREW_GOLD)\n"
        "    int a;\n"
        "#else\n"
        "    int b;\n"
        "#endif\n"
        "} Box;\n"
        "#define BOXES ((Box*) 0x631000)\n"
        "\n"
        "/* ADDRESS: GOLD 0x00401000 */\n"
        "int __cdecl gold_fn(int i)\n"
        "{\n"
        "    return BOXES[i].a;\n"
        "}\n",
        encoding="latin-1",
    )

    assert nra.main(["--apply", str(src)]) == 0
    rewritten = src.read_text(encoding="latin-1")
    expected = (
        "typedef struct Box {\n"
        "#if defined(REBREW_GOLD)\n"
        "    int a;\n"
        "#else\n"
        "    int b;\n"
        "#endif\n"
        "} Box;\n"
        "#define BOXES ((Box*) g_gold_arr)\n"
        "\n"
        "extern int g_gold_arr[8];\n"
        "/* ADDRESS: GOLD 0x00401000 */\n"
        "int __cdecl gold_fn(int i)\n"
        "{\n"
        "    return BOXES[i].a;\n"
        "}\n"
    )
    assert rewritten == expected


def test_pointer_plus_pointer_and_server_exact_preserved(tmp_path: Path) -> None:
    proj = _make_project(tmp_path)
    src = proj / "src/sample.c"
    src.write_text(
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "int __cdecl test_fn(int base)\n"
        "{\n"
        "    return *(int*) ((char*) base + 0x7f4ca0);\n"
        "}\n",
        encoding="latin-1",
    )
    orig = src.read_text(encoding="latin-1")
    assert nra.main(["--apply", str(src)]) == 0
    # Must not produce invalid `(char*) base + gm_EntitySlotTable`
    assert src.read_text(encoding="latin-1") == orig

    srv = proj / "src/srv_exact.c"
    srv_orig = (
        "/* ADDRESS: SERVER 0x10001000 */\n"
        "int __cdecl srv_fn(void)\n"
        "{\n"
        "    return *(int*) 0x10035880;\n"
        "}\n"
    )
    srv.write_text(srv_orig, encoding="latin-1")
    assert nra.main(["--apply", str(srv)]) == 0
    # SERVER EXACT functions are never demoted
    assert srv.read_text(encoding="latin-1") == srv_orig

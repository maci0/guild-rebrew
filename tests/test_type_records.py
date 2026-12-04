"""Unit tests for scripts/type_records.py driving its real CLI entry point."""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

CLANG_BIN = "/usr/bin/clang"
SCRIPT = Path(__file__).resolve().parents[1] / "scripts/type_records.py"


def _run_tool(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        capture_output=True,
        text=True,
        check=False,
    )


def _make_mini_project(tmp_path: Path) -> tuple[Path, Path]:
    """Create a minimal project layout with rebrew-project.toml and records.toml."""
    (tmp_path / "rebrew-project.toml").write_text(
        '[project]\nname = "test"\ndefault_target = "test.exe"\n',
        encoding="utf-8",
    )
    (tmp_path / "src/Develop/game").mkdir(parents=True)
    (tmp_path / "references/zlib-1.1.3").mkdir(parents=True)

    # Provide an existing header with a couple of named fields
    (tmp_path / "src/Develop/game/known_names.h").write_text(
        "#pragma pack(push, 1)\n"
        "typedef struct KnownEnt {\n"
        "    unsigned short entity_index;\n"
        "    unsigned char entity_state;\n"
        "    unsigned char unk_03;\n"
        "    int entity_id;\n"
        "    unsigned char pad_08[0x28];\n"
        "} KnownEnt;\n"
        "#pragma pack(pop)\n",
        encoding="utf-8",
    )

    cfg = tmp_path / "records.toml"
    cfg.write_text(
        '[settings]\n'
        'default_records = ["ent"]\n\n'
        '[records.ent]\n'
        'struct_name = "TEST_ENT"\n'
        'header = "src/Develop/game/test_ent.h"\n'
        'include = "Develop/game/test_ent.h"\n'
        'stride = 0x30\n'
        'tables = ["g_EntTable"]\n'
        'table_addrs = []\n'
        'table_struct_types = []\n'
        'producer_functions = ["ent_Lookup"]\n'
        '[[records.ent.out_params]]\n'
        'function = "ent_Resolve"\n'
        'param_index = 1\n'
        '[records.ent.field_records]\n'
        '"0x10" = "child"\n'
        '[[records.ent.name_sources]]\n'
        'header = "src/Develop/game/known_names.h"\n'
        'struct = "KnownEnt"\n\n'
        '[records.child]\n'
        'struct_name = "TEST_CHILD"\n'
        'header = "src/Develop/game/test_child.h"\n'
        'include = "Develop/game/test_child.h"\n'
        'stride = 0x30\n'
        'tables = []\n'
        'table_addrs = []\n'
        'table_struct_types = []\n'
        'producer_functions = []\n'
        '[records.child.field_records]\n',
        encoding="utf-8",
    )
    return tmp_path, cfg


def _clang_check(root: Path, c_file: Path) -> None:
    res = subprocess.run(
        [
            CLANG_BIN,
            "-fsyntax-only",
            "--target=i686-pc-windows-msvc",
            "-fms-extensions",
            "-fms-compatibility",
            "-std=c89",
            "-Werror=incompatible-pointer-types",
            f"-I{root / 'src/Develop'}",
            f"-I{root / 'src'}",
            str(c_file),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert res.returncode == 0, f"clang failed on {c_file}:\n{res.stderr}"


def test_dry_run_writes_nothing_and_apply_is_idempotent(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    src = root / "src/Develop/game/sample.c"
    original = (
        "extern char g_EntTable[];\n"
        "char* __cdecl ent_Lookup(int id);\n"
        "\n"
        "int __cdecl helper(char* o)\n"
        "{\n"
        "    return *(int*) (o + 4) + *(unsigned short*) (o + 0x27);\n"
        "}\n"
        "\n"
        "int __cdecl caller(int idx)\n"
        "{\n"
        "    char* e;\n"
        "    char* p;\n"
        "    int sum;\n"
        "\n"
        "    e = g_EntTable + idx * 0x30;\n"
        "    p = ent_Lookup(*(int*) (e + 4));\n"
        "    if (p == 0)\n"
        "        return 0;\n"
        "    sum = *(unsigned short*) e + *(int*) (p + 0x10);\n"
        "    sum += (int) *(char**) (p + 0x10);\n"
        "    return sum + helper(e);\n"
        "}\n"
    )
    src.write_text(original, encoding="utf-8")

    # Dry run must not write header or touch source
    res = _run_tool(["--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    assert src.read_text(encoding="utf-8") == original
    header = root / "src/Develop/game/test_ent.h"
    assert not header.exists()

    # Apply run 1
    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    assert header.is_file()
    header_v1 = header.read_text(encoding="utf-8")
    rewritten_v1 = src.read_text(encoding="utf-8")

    # Packed struct with unaligned +0x27, harvested names, and union at +0x10
    assert "#pragma pack(push, 1)" in header_v1
    assert "unsigned short entity_index; /* +0x000 */" in header_v1
    assert "int entity_id; /* +0x004 */" in header_v1
    assert "unsigned short f_27; /* +0x027 */" in header_v1
    assert "union { /* +0x010 */" in header_v1
    assert "char *p;" in header_v1
    assert "int s32;" in header_v1
    assert "sizeof(TEST_ENT) == 0x30" in header_v1

    # Rewritten C uses struct fields, upgraded producer proto, and parameter type
    assert '#include "Develop/game/test_ent.h"' in rewritten_v1
    assert "TEST_ENT* __cdecl ent_Lookup(int id);" in rewritten_v1
    assert "int __cdecl helper(TEST_ENT* o)" in rewritten_v1
    assert "return o->entity_id + o->f_27;" in rewritten_v1
    assert "TEST_ENT* e;" in rewritten_v1
    assert "TEST_ENT* p;" in rewritten_v1
    assert "p = ent_Lookup(e->entity_id);" in rewritten_v1
    assert "sum = e->entity_index + p->f_10.s32;" in rewritten_v1
    assert "sum += (int) p->f_10.p;" in rewritten_v1

    _clang_check(root, src)

    # Apply run 2 must be a complete no-op (idempotent)
    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    assert header.read_text(encoding="utf-8") == header_v1
    assert src.read_text(encoding="utf-8") == rewritten_v1


def test_field_propagation_and_incompatible_variable_skipped(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    src = root / "src/Develop/game/prop.c"
    original = (
        "extern char g_EntTable[];\n"
        "char* __cdecl unrelated(void);\n"
        "\n"
        "int __cdecl use_both(int idx)\n"
        "{\n"
        "    char* e;\n"
        "    char* ch;\n"
        "    char* mixed;\n"
        "\n"
        "    e = g_EntTable + idx * 0x30;\n"
        "    ch = *(char**) (e + 0x10);\n"
        "    mixed = g_EntTable + idx * 0x30;\n"
        "    mixed = unrelated();\n"
        "    return *(int*) (e + 4) + *(int*) (ch + 8) + *(int*) (ch + 0xc) + *(int*) (mixed + 4);\n"
        "}\n"
    )
    src.write_text(original, encoding="utf-8")

    res = _run_tool(
        [
            "--apply",
            "--config",
            str(cfg),
            "--record",
            "ent",
            "--record",
            "child",
            "--jobs",
            "1",
            str(src),
        ]
    )
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")

    # `e` is typed as TEST_ENT*, `ch` propagated via field 0x10 as TEST_CHILD*
    assert "TEST_ENT* e;" in rewritten
    assert "TEST_CHILD* ch;" in rewritten
    assert "e->entity_id" in rewritten
    assert "ch->f_8" in rewritten
    # `mixed` was assigned an incompatible source and must stay untyped
    assert "char* mixed;" in rewritten
    assert "*(int*) (mixed + 4)" in rewritten

    _clang_check(root, src)


def test_poly_callee_not_propagated_and_header_proto_respected(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    # Declare `hdr_fn` in a header -> parameter must not be rewritten
    (tmp_path / "src/Develop/game/api.h").write_text(
        "int __cdecl hdr_fn(char* p);\n",
        encoding="utf-8",
    )
    src = root / "src/Develop/game/callers.c"
    original = (
        '#include "Develop/game/api.h"\n'
        "extern char g_EntTable[];\n"
        "\n"
        "int __cdecl hdr_fn(char* p)\n"
        "{\n"
        "    return *(int*) (p + 4);\n"
        "}\n"
        "\n"
        "int __cdecl poly_fn(char* p)\n"
        "{\n"
        "    return *(int*) (p + 4);\n"
        "}\n"
        "\n"
        "int __cdecl driver(int idx, char* other)\n"
        "{\n"
        "    char* e;\n"
        "    e = g_EntTable + idx * 0x30;\n"
        "    return hdr_fn(e) + poly_fn(e) + poly_fn(other) + *(int*) (e + 4) + *(int*) (e + 8);\n"
        "}\n"
    )
    src.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")

    # Neither `hdr_fn` (header-declared) nor `poly_fn` (non-entity caller) changes signature
    assert "int __cdecl hdr_fn(char* p)" in rewritten
    assert "int __cdecl poly_fn(char* p)" in rewritten
    # `e` in driver is rewritten with casts on calls to char* params (net still negative: -2 derefs vs +2 or skipped)
    _clang_check(root, src)


def test_include_inserted_before_leading_address_anchor(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    src = root / "src/Develop/game/anchored.c"
    original = (
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "int __cdecl anchored(int idx)\n"
        "{\n"
        "    extern char g_EntTable[];\n"
        "    char* e;\n"
        "    e = g_EntTable + idx * 0x30;\n"
        "    return *(int*) (e + 4) + *(int*) (e + 8);\n"
        "}\n"
    )
    src.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")
    inc_pos = rewritten.index('#include "Develop/game/test_ent.h"')
    addr_pos = rewritten.index("/* ADDRESS: GOLDTL 0x00401000 */")
    assert inc_pos < addr_pos
    _clang_check(root, src)


def test_parenthesized_cast_rhs_preserves_parens(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    src = root / "src/Develop/game/paren_rhs.c"
    original = (
        "extern char g_EntTable[];\n"
        "int __cdecl read_paren(int idx)\n"
        "{\n"
        "    char* ep;\n"
        "    ep = (char*) (idx * 0x30 + (int) g_EntTable);\n"
        "    return *(int*) (ep + 4) + *(unsigned short*) ep;\n"
        "}\n"
    )
    src.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")
    assert "ep = (TEST_ENT*) (idx * 0x30 + (int) g_EntTable);" in rewritten
    assert "return ep->entity_id + ep->entity_index;" in rewritten
    _clang_check(root, src)


def test_provenance_protected_definition_untouched(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    (root / "rebrew-functions.toml").write_text(
        '[source.definitions."src/Develop/game/mixed_prov.c".protected_fn.GOLDTL]\n'
        'source_hash = "deadbeef"\n'
        'evidence = "reviewed inline assembly"\n',
        encoding="utf-8",
    )
    src = root / "src/Develop/game/mixed_prov.c"
    protected_body = (
        "int __cdecl protected_fn(int id)\n"
        "{\n"
        "    char* e;\n"
        "    e = ent_Lookup(id);\n"
        "    return *(int*) (e + 4) + *(unsigned short*) e;\n"
        "}\n"
    )
    normal_body = (
        "int __cdecl normal_fn(int id)\n"
        "{\n"
        "    char* e;\n"
        "    e = ent_Lookup(id);\n"
        "    return *(int*) (e + 4) + *(unsigned short*) e;\n"
        "}\n"
    )
    src.write_text(
        "char* __cdecl ent_Lookup(int id);\n\n" + protected_body + "\n" + normal_body,
        encoding="utf-8",
    )

    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")

    # Protected definition must remain verbatim; producer prototype stays char* so it compiles;
    # unprotected definition in the same file IS rewritten.
    assert protected_body in rewritten
    assert "char* __cdecl ent_Lookup(int id);" in rewritten
    assert "TEST_ENT* e;" in rewritten
    assert "return e->entity_id + e->entity_index;" in rewritten
    _clang_check(root, src)


def test_weighted_interval_overlap_preserves_dominant_fields(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    src = root / "src/Develop/game/weighted_overlap.c"
    original = (
        "char* __cdecl ent_Lookup(int id);\n"
        "\n"
        "int __cdecl hot_reader(int id)\n"
        "{\n"
        "    char* e;\n"
        "    int sum;\n"
        "    e = ent_Lookup(id);\n"
        "    sum = *(unsigned char*) e + *(int*) (e + 1) + *(int*) (e + 1) + *(int*) (e + 1);\n"
        "    return sum;\n"
        "}\n"
        "\n"
        "int __cdecl rare_wide_reader(int id)\n"
        "{\n"
        "    char* e;\n"
        "    e = ent_Lookup(id);\n"
        "    return *(int*) e + *(int*) (e + 1);\n"
        "}\n"
    )
    src.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")
    # Dominant +0x0 (unsigned char) and +0x1 (int) both win over rare overlapping +0x0 (int)
    assert "e->entity_index" in rewritten
    assert "e->f_1" in rewritten
    # Rare overlapping *(int*) e stays untyped as a safe cast
    assert "*(int*) e" in rewritten
    _clang_check(root, src)


def test_producer_prototype_not_upgraded_when_defined_in_same_file(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    src = root / "src/Develop/game/same_tu_producer.c"
    original = (
        "extern char g_EntTable[];\n"
        "\n"
        "char* __cdecl ent_Lookup(int id)\n"
        "{\n"
        "    return g_EntTable + id * 0x30;\n"
        "}\n"
        "\n"
        "char* __cdecl ent_Lookup(int id);\n"
        "\n"
        "int __cdecl caller_fn(int id)\n"
        "{\n"
        "    char* e;\n"
        "    e = ent_Lookup(id);\n"
        "    return *(int*) (e + 4) + *(int*) (e + 8) + *(unsigned short*) e;\n"
        "}\n"
    )
    src.write_text(original, encoding="utf-8")

    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")
    # Forward prototype must stay char* so it does not clash with the definition above
    assert "char* __cdecl ent_Lookup(int id);" in rewritten
    assert "TEST_ENT* e;" in rewritten
    assert "e = (TEST_ENT*) ent_Lookup(id);" in rewritten
    assert "return e->entity_id + e->f_8 + e->entity_index;" in rewritten
    _clang_check(root, src)


def test_existing_header_cast_arrow_and_target_scoping(tmp_path: Path) -> None:
    root = tmp_path
    (root / "rebrew-project.toml").write_text('[project]\nname = "mini"\n', encoding="utf-8")
    (root / "src/Develop/Units/d2").mkdir(parents=True)
    (root / "src/Develop/Units/d2/ctrl.h").write_text(
        "#ifndef CTRL_H\n"
        "#define CTRL_H\n"
        "#ifndef REBREW_GOLD\n"
        "typedef struct D2_CTRL_TEST {\n"
        "    int id;\n"
        "    int x;\n"
        "    int y;\n"
        "    void* data;\n"
        "} D2_CTRL_TEST;\n"
        "#endif\n"
        "#endif\n",
        encoding="utf-8",
    )
    cfg = root / "records.toml"
    cfg.write_text(
        '[settings]\n'
        'default_records = ["d2_ctrl"]\n\n'
        '[records.d2_ctrl]\n'
        'struct_name = "D2_CTRL_TEST"\n'
        'header = "src/Develop/Units/d2/ctrl.h"\n'
        'include = "Develop/Units/d2/ctrl.h"\n'
        'stride = 0x10\n'
        'existing_header = true\n'
        'targets = ["GOLDTL", "GOLDDE"]\n'
        'tables = ["d2_Controls"]\n'
        'table_addrs = []\n'
        'table_struct_types = ["D2_CTRL_TEST"]\n'
        'producer_functions = []\n'
        '[records.d2_ctrl.field_records]\n',
        encoding="utf-8",
    )
    src = root / "src/Develop/Units/d2/use_ctrl.c"
    src.write_text(
        '#include "Develop/Units/d2/ctrl.h"\n'
        "extern char* d2_Controls;\n"
        "#if defined(REBREW_GOLD)\n"
        "int __cdecl set_ctrl(int idx, int v)\n"
        "{\n"
        "    char* slot;\n"
        "    slot = d2_Controls + idx * 0x10;\n"
        "    return *(int*) (slot + 4);\n"
        "}\n"
        "#else\n"
        "int __cdecl set_ctrl(int idx, int v)\n"
        "{\n"
        "    char* slot;\n"
        "    slot = (char*) &((D2_CTRL_TEST*) d2_Controls)[idx];\n"
        "    *(int*) &((D2_CTRL_TEST*) slot)->x = v;\n"
        "    ((D2_CTRL_TEST*) slot)->y = v + 1;\n"
        "    *(int*) &((D2_CTRL_TEST*) slot)->data = v;\n"
        "    return *(int*) (slot + 4);\n"
        "}\n"
        "#endif\n",
        encoding="utf-8",
    )
    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")
    # GOLD branch stays untouched
    assert "return *(int*) (slot + 4);" in rewritten
    # GOLDTL branch uses D2_CTRL_TEST* and unwraps both ((D2_CTRL_TEST*) slot)-> and *(int*)&
    assert "D2_CTRL_TEST* slot;" in rewritten
    assert "slot->x = v;" in rewritten
    assert "slot->y = v + 1;" in rewritten
    assert "*(int*) &slot->data = v;" in rewritten
    assert "return slot->x;" in rewritten
    _clang_check(root, src)


def test_kr_forward_decl_unmapped_fallback_and_gold_bound_file(tmp_path: Path) -> None:
    """Verify K&R empty-paren forward decls, unmapped local-struct fallback, and GOLD-only bound files."""
    root = tmp_path / "proj"
    (root / "src/Develop/Units/d3").mkdir(parents=True)
    (root / "rebrew-project.toml").write_text('[project]\nname = "mini"\n', encoding="utf-8")
    # Bind gold_only.c strictly to GOLD in rebrew-functions.toml
    (root / "rebrew-functions.toml").write_text(
        '["GOLD.0x00401000"]\n'
        'file = "src/Develop/Units/d3/gold_only.c"\n'
        'name = "handle_gold"\n',
        encoding="utf-8",
    )
    cfg = root / "records.toml"
    cfg.write_text(
        '[settings]\n'
        'default_records = ["gold_rec"]\n\n'
        '[records.gold_rec]\n'
        'struct_name = "GOLD_REC"\n'
        'header = "src/Develop/Units/d3/gold_rec.h"\n'
        'include = "Develop/Units/d3/gold_rec.h"\n'
        'stride = 0x20\n'
        'targets = ["GOLD"]\n'
        'tables = []\n'
        'table_addrs = []\n'
        'table_struct_types = []\n'
        'producer_functions = []\n'
        'seed_params = ["handle_gold:0"]\n'
        '[records.gold_rec.field_records]\n',
        encoding="utf-8",
    )
    src = root / "src/Develop/Units/d3/gold_only.c"
    src.write_text(
        "typedef struct LocalV { float x; } LocalV;\n"
        "int __cdecl handle_gold();\n"
        "int __cdecl handle_gold(char* obj)\n"
        "{\n"
        "    LocalV* v = *(LocalV**) (obj + 0x0c);\n"
        "    int a = *(int*) (obj + 0x04);\n"
        "    int b = *(int*) (obj + 0x08);\n"
        "    return a + b + (v != 0);\n"
        "}\n",
        encoding="utf-8",
    )
    res = _run_tool(["--apply", "--config", str(cfg), "--jobs", "1", str(src)])
    assert res.returncode == 0, res.stderr
    rewritten = src.read_text(encoding="utf-8")
    assert "int __cdecl handle_gold();" in rewritten
    assert "int __cdecl handle_gold(GOLD_REC* obj)" in rewritten
    assert "*(LocalV**) (((char *) obj) + 0x0c)" in rewritten
    assert "obj->f_4" in rewritten
    assert "obj->f_8" in rewritten
    # Compile-check under -DREBREW_GOLD
    chk = subprocess.run(
        ["clang", "-fsyntax-only", "-std=c89", "-DREBREW_GOLD", "-I", str(root / "src"), str(src)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert chk.returncode == 0, chk.stderr

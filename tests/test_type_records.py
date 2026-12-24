"""Unit tests for scripts/type_records.py driving its real CLI entry point.

Rewritten C is syntax-checked with the host clang (i686-msvc target). Hosts
without clang skip that check via shutil.which instead of failing on a
hardcoded /usr/bin/clang path; the text assertions still run.
"""

from __future__ import annotations

import json
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

# scripts/type_records.py resolves clang via PATH (falling back to
# /usr/bin/clang) for its AST parse, so a clang-less host cannot drive the
# real CLI at all. Tests that never reach the parser (config validation)
# still run; the _clang_check helper skips its syntax check where clang is
# absent. The file-wide skip this replaces also skipped those runnable
# tests on every clang-less host.
CLANG_BIN = shutil.which("clang") or "/usr/bin/clang"
requires_clang = pytest.mark.skipif(
    not Path(CLANG_BIN).is_file(),
    reason="type_records CLI requires clang on PATH or at /usr/bin/clang",
)
SCRIPT = Path(__file__).resolve().parents[1] / "scripts/type_records.py"
sys.path.insert(0, str(SCRIPT.parent))

import type_records  # noqa: E402


def _run_tool(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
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
        "[settings]\n"
        'default_records = ["ent"]\n\n'
        "[records.ent]\n"
        'struct_name = "TEST_ENT"\n'
        'header = "src/Develop/game/test_ent.h"\n'
        'include = "Develop/game/test_ent.h"\n'
        "stride = 0x30\n"
        'tables = ["g_EntTable"]\n'
        "table_addrs = []\n"
        "table_struct_types = []\n"
        'producer_functions = ["ent_Lookup"]\n'
        "[[records.ent.out_params]]\n"
        'function = "ent_Resolve"\n'
        "param_index = 1\n"
        "[records.ent.field_records]\n"
        '"0x10" = "child"\n'
        "[[records.ent.name_sources]]\n"
        'header = "src/Develop/game/known_names.h"\n'
        'struct = "KnownEnt"\n\n'
        "[records.child]\n"
        'struct_name = "TEST_CHILD"\n'
        'header = "src/Develop/game/test_child.h"\n'
        'include = "Develop/game/test_child.h"\n'
        "stride = 0x30\n"
        "tables = []\n"
        "table_addrs = []\n"
        "table_struct_types = []\n"
        "producer_functions = []\n"
        "[records.child.field_records]\n",
        encoding="utf-8",
    )
    return tmp_path, cfg


def _clang_check(root: Path, c_file: Path) -> None:
    # Callers are @requires_clang, so clang exists on entry. Never
    # pytest.skip here: the rewrite text asserts above already ran, and
    # skipping would report the whole test skipped, discarding them --
    # a syntactically invalid rewrite on a clang-less host (or one where
    # clang vanished mid-run) would pass as "skipped" instead of failing.
    # Fail loudly instead; the requires_clang gate is the only skip.
    assert Path(CLANG_BIN).is_file(), "clang required by @requires_clang but missing"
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
        timeout=60,
    )
    assert res.returncode == 0, f"clang failed on {c_file}:\n{res.stderr}"


@requires_clang
def test_stack_prefix_view_keeps_storage_and_byte_uses(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    with cfg.open("a") as stream:
        stream.write(
            '\n[records.message]\nstruct_name = "MESSAGE_HEADER"\n'
            'header = "src/Develop/game/message_header.h"\n'
            'include = "Develop/game/message_header.h"\nstride = 0x10\n'
            'seed_locals = ["send:buf"]\n'
        )
    source = root / "src/Develop/game/stack.c"
    original = (
        "void sink(void *, int);\nvoid send(int value) {\n"
        "    char buf[0x20];\n"
        "    *(int *)(buf + 4) = value;\n"
        "    *(int *)(buf + 8) = value + 1;\n"
        "    *(int *)(buf + 0x18) = value;\n"
        "    sink(buf, sizeof(buf));\n}\n"
    )
    source.write_text(original)
    args = ["--record", "message", "--config", str(cfg), "--jobs", "1", str(source)]
    result = _run_tool(args)
    assert result.returncode == 0, result.stderr
    assert source.read_text() == original
    result = _run_tool(["--apply", *args])
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert "char buf[0x20];" in rewritten
    assert "MESSAGE_HEADER* buf_record = (MESSAGE_HEADER*) buf;" in rewritten
    assert "buf_record->f_4 = value;" in rewritten
    assert "buf_record->f_8 = value + 1;" in rewritten
    assert "*(int *)(buf + 0x18) = value;" in rewritten
    assert "sink(buf, sizeof(buf));" in rewritten
    _clang_check(root, source)
    result = _run_tool(["--apply", *args])
    assert result.returncode == 0, result.stderr
    assert source.read_text() == rewritten


@requires_clang
def test_local_view_of_an_untyped_field_survives_propagation(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    cfg.write_text(
        cfg.read_text().replace(
            "[records.ent]\n", '[records.ent]\naccess_views = true\nseed_locals = ["walk:cursor"]\n'
        )
    )
    source = root / "src/Develop/game/field_view.c"
    source.write_text(
        "char *ent_Lookup(void);\nvoid walk(void) {\nchar *owner;\nchar *cursor;\nowner = ent_Lookup();\ncursor = *(char **)(owner + 4);\n*(int *)(cursor + 8) = 7;\ncursor += 0x30;\n*(int *)(cursor + 8) = 9;\n}\n"
    )
    args = ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    result = _run_tool(args)
    assert result.returncode == 0, result.stderr
    assert source.read_text().count("((TEST_ENT*) cursor)->f_8") == 2
    _clang_check(root, source)


@requires_clang
def test_reviewed_local_seed_does_not_type_polymorphic_allocator(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    text = cfg.read_text().replace(
        "[records.ent]\n", '[records.ent]\nseed_locals = ["make:entry"]\n'
    )
    cfg.write_text(text)
    source = root / "src/Develop/game/allocator.c"
    source.write_text(
        "void *allocate(int);\nint make(void) {\n"
        "    char *entry;\n    char *different;\n"
        "    entry = allocate(0x30);\n    different = allocate(4);\n"
        "    *(int *)(entry + 4) = 17;\n"
        "    return *(int *)(entry + 4) + *(int *)different;\n}\n"
    )
    result = _run_tool(
        ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert "TEST_ENT* entry" in rewritten
    assert "entry->entity_id = 17" in rewritten
    assert "void *allocate(int);" in rewritten
    assert "char *different;" in rewritten
    assert "*(int *)different" in rewritten
    _clang_check(root, source)


@requires_clang
def test_consumer_contract_seeds_raw_parameter(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    with cfg.open("a") as stream:
        stream.write('\n[[records.ent.consumer_params]]\nfunction = "consume"\nparam_index = 0\n')
    source = root / "src/Develop/game/consumer.c"
    source.write_text(
        "void consume(void *);\nint handle(char *value) {\n"
        "    consume(value);\n    return *(int *)(value + 4);\n}\n"
    )
    result = _run_tool(
        ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert "TEST_ENT* value" in rewritten
    assert "return value->entity_id;" in rewritten
    _clang_check(root, source)


@requires_clang
def test_stack_storage_preserves_size_and_byte_calls(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    with cfg.open("a") as stream:
        stream.write(
            '\n[records.message]\nstruct_name = "MESSAGE"\n'
            'header = "src/Develop/game/message.h"\n'
            'include = "Develop/game/message.h"\nstride = 0x20\n'
            'field_limit = 0x10\nstack_storage = true\nseed_locals = ["send:buf"]\n'
        )
    source = root / "src/Develop/game/storage.c"
    source.write_text(
        "void sink(void *, int);\nvoid bytes(char *);\nint send(int value) {\n"
        "    char buf[0x20];\n"
        "    *(int *)(buf + 4) = value;\n"
        "    *(int *)(buf + 8) = value;\n"
        "    *(int *)(buf + 0xc) = value;\n"
        "    *(int *)(buf + 0x18) = value;\n"
        "    buf[0] = 1;\n    sink(buf, sizeof(buf));\n    bytes(buf);\n"
        "    return*(int *)(buf + 4);\n}\n"
    )
    args = ["--apply", "--record", "message", "--config", str(cfg), "--jobs", "1", str(source)]
    result = _run_tool(args)
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert "MESSAGE buf;" in rewritten
    assert "buf.f_4 = value;" in rewritten
    assert "sink(&buf, sizeof(buf));" in rewritten
    assert "bytes(((char*) &buf));" in rewritten
    assert "*(int *)(((char*) &buf) + 0x18) = value;" in rewritten
    assert "return buf.f_4;" in rewritten
    _clang_check(root, source)
    result = _run_tool(args)
    assert result.returncode == 0, result.stderr
    assert source.read_text() == rewritten


@requires_clang
def test_per_access_stack_view_does_not_add_a_local(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    with cfg.open("a") as stream:
        stream.write(
            '\n[records.message]\nstruct_name = "MESSAGE"\n'
            'header = "src/Develop/game/message.h"\n'
            'include = "Develop/game/message.h"\nstride = 0x20\n'
            'access_views = true\nseed_locals = ["send:buf"]\n'
        )
    source = root / "src/Develop/game/access.c"
    source.write_text("void send(void) { char buf[0x20]; *(int *)(buf + 4) = 7; }\n")
    result = _run_tool(
        ["--apply", "--record", "message", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert "char buf[0x20];" in rewritten
    assert "((MESSAGE*) buf)->f_4 = 7;" in rewritten
    assert "buf_record" not in rewritten
    _clang_check(root, source)


@requires_clang
def test_access_view_keeps_mutating_pointer_and_header_contract(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    cfg.write_text(
        cfg.read_text().replace(
            "[records.ent]\n", '[records.ent]\naccess_views = true\nseed_locals = ["walk:cursor"]\n'
        )
    )
    source = root / "src/Develop/game/walk.c"
    source.write_text(
        "int walk(char *base, int count) {\nchar *cursor; int total;\ncursor = base; total = 0;\nwhile (count--) { total += *(int *)(cursor + 4); cursor += 0x30; }\nreturn total;\n}\n"
    )
    result = _run_tool(
        ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert "char *cursor;" in rewritten
    assert "cursor += 0x30;" in rewritten
    assert "((TEST_ENT*) cursor)->entity_id" in rewritten
    _clang_check(root, source)


@requires_clang
def test_access_view_preserves_existing_typed_contract(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    text = cfg.read_text().replace("[records.ent]\n", "[records.ent]\naccess_views = true\n")
    cfg.write_text(text.replace("table_struct_types = []", 'table_struct_types = ["KnownEnt"]', 1))
    source = root / "src/Develop/game/typed.c"
    source.write_text(
        '#include "Develop/game/known_names.h"\nint read(KnownEnt *value) { return *(int *)((char *)value + 4); }\n'
    )
    result = _run_tool(
        ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert "int read(KnownEnt *value)" in rewritten
    assert "((TEST_ENT*) value)->entity_id" in rewritten
    _clang_check(root, source)


@requires_clang
def test_reviewed_macro_accesses_include_nested_arguments(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    text = cfg.read_text().replace(
        "[records.ent]\n",
        '[settings.access_macros]\n"SI(p)" = "(*(int*) (p))"\n\n[records.ent]\naccess_views = true\nseed_params = ["walk:0", "bad:0"]\n',
    )
    cfg.write_text(text)
    source = root / "src/Develop/game/macros.c"
    source.write_text(
        "#define SI(p) (*(int*) (p))\n#define OUTER(x) ((x)+7)\nint side(void);\nint walk(char *cursor) { return SI(cursor + 4) + OUTER(SI(cursor + 4)); }\n#undef SI\n#define SI(p) (side(), *(int*) (p))\nint bad(char *cursor) { return SI(cursor + 4); }\n"
    )
    result = _run_tool(
        ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert (
        "return ((TEST_ENT*) cursor)->entity_id + OUTER(((TEST_ENT*) cursor)->entity_id);"
        in rewritten
    )
    assert "int bad(char *cursor) { return SI(cursor + 4); }" in rewritten
    assert "casts=0->2" in result.stdout
    _clang_check(root, source)


@requires_clang
def test_reviewed_offset_accessor_macro(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    text = cfg.read_text().replace(
        "[records.ent]\n",
        '[settings.access_macros]\n"D(p,o)" = "(*(int*) ((char*) (p) + (o)))"\n\n[records.ent]\naccess_views = true\nseed_params = ["read:0"]\n',
    )
    cfg.write_text(text)
    source = root / "src/Develop/game/offset_macro.c"
    source.write_text(
        "#define D(p, o) (*(int*) ((char*) (p) + (o)))\nint read(char *value) { return D(value, 4) + D(value, 8); }\n"
    )
    result = _run_tool(
        ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    assert "return ((TEST_ENT*) value)->entity_id + ((TEST_ENT*) value)->f_8;" in source.read_text()
    _clang_check(root, source)


@requires_clang
def test_cli_wraps_long_expressions_and_preserves_literals_and_macros(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    source = root / "src/Develop/game/long.c"
    macro = "#define LONG_MACRO " + " + ".join(["1"] * 90) + "\n"
    literal = 'const char *text = "' + "word " * 50 + '";\n'
    source.write_text(
        macro + literal + "int value(void) { return " + " + ".join(["1"] * 90) + "; }\n"
    )
    args = ["--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    original = source.read_bytes()
    result = _run_tool(args)
    assert result.returncode == 0, result.stderr
    assert source.read_bytes() == original
    result = _run_tool(["--apply", *args])
    assert result.returncode == 0, result.stderr
    rewritten = source.read_text()
    assert macro in rewritten
    assert '"' + "word " * 50 + '"' in rewritten
    assert all(
        len(line) <= 200
        for line in rewritten.splitlines()
        if not line.startswith(("#define", "const char")) and "word " not in line
    )
    _clang_check(root, source)
    result = _run_tool(["--apply", *args])
    assert result.returncode == 0, result.stderr
    assert source.read_text() == rewritten


@requires_clang
def test_gate_keeps_independent_view_after_another_record_fails(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    text = cfg.read_text().replace("[records.ent]\n", "[records.ent]\naccess_views = true\n")
    cfg.write_text(text.replace("[records.child]\n", "[records.child]\naccess_views = true\n"))
    source = root / "src/Develop/game/partial.c"
    source.write_text(
        "char *ent_Lookup(void);\nvoid make(void) { char *owner; char *child;\nowner = ent_Lookup();\nchild = *(char **)(owner + 0x10);\n*(int *)(owner + 8) = 1;\n*(int *)(child + 4) = 2;\n}\n"
    )
    runner = root / ".venv/bin/rebrew"
    runner.parent.mkdir(parents=True)
    runner.write_text(
        f"#!{sys.executable}\n"
        "import json, sys\nfrom pathlib import Path\n"
        'assert "--no-promote" in sys.argv and "--source-targets" in sys.argv\n'
        'changed = "((TEST_CHILD*)" in Path(sys.argv[2]).read_text()\n'
        'print(json.dumps({"targets": {"mini": {"va": "0x1000", "status": "EXACT", "obj_size": 11 if changed else 10, "match_count": 10, "reloc_count": 0, "mismatches": []}}}))\n'
    )
    runner.chmod(0o755)
    args = [
        "--apply",
        "--gate",
        "--record",
        "ent",
        "--record",
        "child",
        "--config",
        str(cfg),
        "--jobs",
        "1",
        str(source),
    ]
    result = _run_tool(args)
    assert result.returncode == 0, result.stdout + result.stderr
    rewritten = source.read_text()
    assert "((TEST_ENT*) owner)->f_8 = 1;" in rewritten
    assert "*(int *)(child + 4) = 2;" in rewritten
    assert "partial_files=1" in result.stdout
    _clang_check(root, source)
    result = _run_tool(args)
    assert result.returncode == 0, result.stdout + result.stderr
    assert source.read_text() == rewritten


@requires_clang
def test_existing_anonymous_typedef_layout(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    cfg.write_text(
        cfg.read_text().replace(
            "[records.ent]\n",
            '[records.ent]\nexisting_header = true\naccess_views = true\nseed_params = ["read:0"]\n',
        )
    )
    header = root / "src/Develop/game/test_ent.h"
    header.write_text(
        "#pragma pack(push, 2)\ntypedef struct { int day; unsigned short hour; int minute; char rest[0x26]; } TEST_ENT;\n#pragma pack(pop)\n"
    )
    original_header = header.read_bytes()
    source = root / "src/Develop/game/anonymous.c"
    source.write_text(
        "int read(char *clock) { return *(int *)(clock + 6) + *(unsigned short *)(clock + 4); }\n"
    )
    result = _run_tool(
        ["--apply", "--record", "ent", "--config", str(cfg), "--jobs", "1", str(source)]
    )
    assert result.returncode == 0, result.stderr
    assert "((TEST_ENT*) clock)->minute" in source.read_text()
    assert "((TEST_ENT*) clock)->hour" in source.read_text()
    assert header.read_bytes() == original_header
    _clang_check(root, source)


@requires_clang
def test_dry_run_writes_nothing_and_apply_is_idempotent(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    with cfg.open("a", encoding="utf-8") as stream:
        stream.write(
            '\n[records.ent.byte_span_names]\n"0x8" = "record_label"\n"0x29" = "trailer_bytes"\n'
        )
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
    assert "unsigned char record_label[0x8]; /* +0x008 */" in header_v1
    assert "unsigned char trailer_bytes[0x7]; /* +0x029 */" in header_v1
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


@requires_clang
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


@requires_clang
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
    # Driver must stay byte-identical: typing `e` would need a cast at each
    # char* callee call (hdr_fn, poly_fn(e)) for its two derefs, netting zero
    # casts removed, so the gate keeps the original. Pinning only the two
    # signatures above passed even if the driver were rewritten (casts added
    # at the calls) or if typing regressed the other way.
    assert rewritten == original
    assert "net casts removed=0" in res.stdout
    _clang_check(root, src)


@requires_clang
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


@requires_clang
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


@requires_clang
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


@requires_clang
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


@requires_clang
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


@requires_clang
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
        "[settings]\n"
        'default_records = ["d2_ctrl"]\n\n'
        "[records.d2_ctrl]\n"
        'struct_name = "D2_CTRL_TEST"\n'
        'header = "src/Develop/Units/d2/ctrl.h"\n'
        'include = "Develop/Units/d2/ctrl.h"\n'
        "stride = 0x10\n"
        "existing_header = true\n"
        'targets = ["GOLDTL", "GOLDDETL"]\n'
        'tables = ["d2_Controls"]\n'
        "table_addrs = []\n"
        'table_struct_types = ["D2_CTRL_TEST"]\n'
        "producer_functions = []\n"
        "[records.d2_ctrl.field_records]\n",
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


@requires_clang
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
        "[settings]\n"
        'default_records = ["gold_rec"]\n\n'
        "[records.gold_rec]\n"
        'struct_name = "GOLD_REC"\n'
        'header = "src/Develop/Units/d3/gold_rec.h"\n'
        'include = "Develop/Units/d3/gold_rec.h"\n'
        "stride = 0x20\n"
        'targets = ["GOLD"]\n'
        "tables = []\n"
        "table_addrs = []\n"
        "table_struct_types = []\n"
        "producer_functions = []\n"
        'seed_params = ["handle_gold:0"]\n'
        "[records.gold_rec.field_records]\n",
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
    if Path(CLANG_BIN).is_file():
        chk = subprocess.run(
            [
                CLANG_BIN,
                "-fsyntax-only",
                "-std=c89",
                "-DREBREW_GOLD",
                "-I",
                str(root / "src"),
                str(src),
            ],
            capture_output=True,
            text=True,
            check=False,
            timeout=60,
        )
        assert chk.returncode == 0, chk.stderr


def test_unknown_record_and_malformed_seed_locals_rejected(tmp_path: Path) -> None:
    root, cfg = _make_mini_project(tmp_path)
    src = root / "src/Develop/game/sample.c"
    src.write_text("int f(void) { return 0; }\n", encoding="utf-8")

    res = _run_tool(
        ["--apply", "--record", "no_such_record", "--config", str(cfg), "--jobs", "1", str(src)]
    )
    assert res.returncode == 2, res.stdout + res.stderr
    assert "unknown record id 'no_such_record'" in res.stderr

    bad_cfg = tmp_path / "bad_records.toml"
    bad_cfg.write_text(
        cfg.read_text().replace("[records.ent]\n", '[records.ent]\nseed_locals = ["nocolon"]\n')
    )
    res2 = _run_tool(["--apply", "--config", str(bad_cfg), "--jobs", "1", str(src)])
    assert res2.returncode == 2, res2.stdout + res2.stderr
    assert "invalid records config" in res2.stderr
    assert "Traceback" not in res2.stderr + res2.stdout
    assert src.read_text(encoding="utf-8") == "int f(void) { return 0; }\n"


def test_gate_never_keeps_a_source_that_does_not_compile() -> None:
    row = {"symbol": "_f", "va": "0x1", "status": "COMPILE_ERROR", "message": "C2065"}
    for result in (row, {"results": [row]}):
        failed = {"error": "target command exited with code 2", "result": result}
        rows = type_records.parse_rebrew_test_targets(json.dumps({"targets": {"A.exe": failed}}))
        assert rows is not None
        assert [(r.va, r.status) for r in rows["A.exe"]] == [(1, "COMPILE_ERROR")]
        assert not type_records.verdicts_identical(rows, rows)

    failed = {"error": "target command exited with code 2", "result": {"error": "x"}}
    rows = type_records.parse_rebrew_test_targets(json.dumps({"targets": {"A.exe": failed}}))
    assert rows is not None
    assert rows["A.exe"][0].status == failed["error"]  # the text the retry looks for

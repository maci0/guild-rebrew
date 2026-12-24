"""Tests for tools/placement/unitmerge.py."""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "tools/placement/unitmerge.py"
UNIT = "Units/demo/demo.c"
FILES = {
    "demo.h": "int demo_Get(char* p);\n#define demo_Wrap(a) demo_Wrap((int) (a))\n",
    "a.c": (
        "#include <string.h>\n"
        "extern int demo_Count;\n"
        "/* SIZE 0x4 */\n"
        "struct item {\n\tint a;\n};\n"
        "#define LIMIT 4\n"
        "enum {\n\tFIRST_WORD = 1\n};\n"
        "/* Counts. */\n"
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "int demo_First(void)\n{\n\treturn demo_Count + LIMIT;\n}\n"
    ),
    "b.c": (
        "extern int demo_Count;\n"
        "extern char* demo_Buffer;\n"
        "struct item {\n\tchar b;\n};\n"
        "#define LIMIT 5\n"
        "enum {\n\tFIRST_WORD = 2\n};\n"
        "void demo_Last(int);\n"
        '#pragma optimize("y", off)\n'
        "int demo_Second(struct item* i)\n"
        "{\n\tdemo_Last(i->b);\n\treturn *demo_Buffer + LIMIT;\n}\n"
        '#pragma optimize("", on)\n'
    ),
    "c.c": (
        "extern int demo_Buffer;\n"
        "#if defined(REBREW_GOLD)\n"
        "int demo_Last(int a)\n{\n\treturn demo_Buffer - a;\n}\n"
        "#else\n"
        "int demo_Last(int a)\n{\n\treturn demo_Buffer + a;\n}\n"
        "#endif\n"
    ),
}
ROWS = [
    ("GOLDTL", 0x401000, "demo_First", "a.c"),
    ("GOLDTL", 0x401100, "demo_Second", "b.c"),
    ("GOLD", 0x402100, "demo_Second", "b.c"),
    ("GOLDTL", 0x401200, "demo_Last", "c.c"),
    ("GOLD", 0x402200, "demo_Last", "c.c"),
]


def _project(tmp_path: Path, rows: list[tuple[str, int, str, str]]) -> None:
    folder = tmp_path / "src/Develop/Units/demo"
    folder.mkdir(parents=True)
    for name, text in FILES.items():
        (folder / name).write_text(text)
    (tmp_path / "rebrew-functions.toml").write_text(
        "format = 3\n"
        + "".join(
            f'\n["{m}.{a:#010x}"]\nfile = "src/Develop/Units/demo/{f}"\nname = "{n}"\nsize = 9\n'
            for m, a, n, f in rows
        )
    )
    (tmp_path / "units.tsv").write_text(
        "unit\tclient\tfirst\tlast\tevidence\n"
        f"{UNIT}\tGOLD\t0x00402000\t0x00402fff\tproven: test\n"
        f"{UNIT}\tGOLDTL\t0x00401000\t0x00401fff\tproven: test\n"
    )


def _run(tmp_path: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(  # noqa: S603
        [sys.executable, str(TOOL), *args, "--units", "units.tsv"],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def test_merge_keeps_native_order_and_lists_conflicts(tmp_path: Path) -> None:
    _project(tmp_path, ROWS)
    done = _run(tmp_path, "merge", UNIT, "--out", "out.c")
    assert done.returncode == 0, done.stderr
    text = (tmp_path / "out.c").read_text()
    bodies = ("demo_First(void)", "demo_Second(struct item_demo_Second* i)", "demo_Last(int a)")
    order = [text.index(f"int {name}\n{{") for name in bodies]
    assert order == sorted(order)
    assert text.count("extern int demo_Count;") == 1
    assert "/* Counts. */\n/* ADDRESS: GOLDTL 0x00401000 */\nint demo_First(void)" in text
    # a function that only one client has does not reach the others
    assert "#if !defined(REBREW_GOLD)\n#define LIMIT 4\n/* Counts. */" in text
    # unnamed enums differ by their first constant
    assert "enum {\n\tFIRST_WORD = 1\n};" in text
    assert "enum {\n\tFIRST_WORD_demo_Second = 2\n};" in text
    # both bodies of the last function stay, each for its clients
    assert text.count("int demo_Last(int a)\n{") == 2
    kinds = {tuple(line.split("\t")[:2]) for line in done.stderr.splitlines()}
    assert {("TYPE", "struct item"), ("MACRO", "LIMIT"), ("VARIABLE", "demo_Buffer")} <= kinds
    assert ("PROTOTYPE", "demo_Last") in kinds


def test_servers_keep_the_functions_of_a_file_the_unit_replaces(tmp_path: Path) -> None:
    rows = [
        ("GOLDTL", 0x401000, "demo_First", "demo.c"),
        ("SERVER", 0x10001000, "demo_First", "demo.c"),
        ("GOLDTL", 0x401100, "demo_Helper", "demo.c"),  # the server compiles it without a row
        ("SERVER", 0x10001100, "demo_Serve", "demo.c"),
        ("GOLDTL", 0x401200, "demo_Last", "c.c"),
    ]
    _project(tmp_path, rows)
    (tmp_path / "src/Develop/Units/demo/demo.c").write_text(
        "int demo_First(void)\n{\n\treturn 1;\n}\n"
        "#if defined(REBREW_SERVER)\n"
        "int demo_Serve(void)\n{\n\treturn 2;\n}\n"
        "#endif\n"
        "int demo_Helper(void)\n{\n\treturn 3;\n}\n"
    )
    done = _run(tmp_path, "merge", UNIT, "--unused", "--out", "out.c")
    assert done.returncode == 0, done.stderr
    text = (tmp_path / "out.c").read_text()
    assert "#if defined(REBREW_SERVER)\nint demo_Serve(void)" in text
    order = [text.index(f"int demo_{name}(void)\n{{") for name in ("First", "Serve", "Helper")]
    assert order == sorted(order)
    assert "#endif" in text[order[1] : order[2]]
    # no server compiled c.c
    assert "#if !defined(REBREW_SERVER)" in text[order[2] : text.index("int demo_Last(int a)\n{")]
    assert "GUEST\tdemo_Serve" in done.stderr


def test_macro_and_pragma_reach_only_their_function(tmp_path: Path) -> None:
    _project(tmp_path, ROWS)
    assert _run(tmp_path, "merge", UNIT, "--out", "out.c").returncode == 0
    text = (tmp_path / "out.c").read_text()
    second = text[text.index('#pragma optimize("y", off)') : text.index('#pragma optimize("", on)')]
    assert "#define LIMIT 5" in second
    assert "int demo_Second(" in second
    assert "demo_First" not in second
    assert "int demo_Last(int a)\n{" not in second


def test_plan_reports_contradicting_orders(tmp_path: Path) -> None:
    swapped = [(m, a ^ 0x300 if m == "GOLD" else a, n, f) for m, a, n, f in ROWS]
    _project(tmp_path, swapped)
    done = _run(tmp_path, "plan", UNIT)
    assert done.returncode == 0
    assert "ORDER" in done.stderr


def test_folded_function_goes_to_its_goldtl_unit(tmp_path: Path) -> None:
    _project(
        tmp_path,
        [*ROWS, ("GOLD", 0x402300, "demo_Far", "a.c"), ("GOLDTL", 0x500000, "demo_Far", "a.c")],
    )
    done = _run(tmp_path, "plan", UNIT)
    assert "demo_Far" not in done.stdout
    assert "FOLDED\tdemo_Far" in done.stderr


def test_unknown_unit_fails(tmp_path: Path) -> None:
    _project(tmp_path, ROWS)
    assert _run(tmp_path, "plan", "Units/other.c").returncode != 0

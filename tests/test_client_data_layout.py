"""Tests for scripts/client_data_layout.py."""

from __future__ import annotations

import re
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import client_data_layout as layout  # noqa: E402 - needs the sys.path insert above

STUBS = """/* Global variable stubs */
#include <time.h>


int gm_Table = 0;

unsigned char gm_TableFlag = 0;
const char* gm_TableText[2] = {0};
int gm_Preset = -1;
int gm_Lost = 0;
void* imp_Beep = 0;

int fcn_00401000(void)
{
\treturn 0;
}
"""
ROWS = """format = 2

["GOLD.0x00601010"]
name = "gm_Table"
size = 64
section = ".data"

["GOLD.0x0060101c"]
name = "gm_TableFlag"
size = 1

["GOLD.0x00601020"]
name = "gm_Preset"

["GOLD.0x005eb000"]
name = "imp_Beep"
storage_kind = "import"

["GOLDTL.0x00700000"]
name = "gm_Lost"

["GOLD.0x00601018"]
name = "gm_Defined"
size = 8
"""
MAP = """ Preferred load address is 00400000

  Address         Publics by Value              Rva+Base     Lib:Object

 0003:00000010       _gm_Table                  00702010     gold-data-layout.obj
 0003:0000001c       _gm_TableFlag              0070201c     gold-data-layout.obj
 0003:00000014       _gm_TableText              00702014     gold-data-layout.obj
 0003:00004000       _gm_Defined                00706000     <common>
 0001:00000000       _main                      00401000 f   main.obj
"""


@pytest.fixture
def checkout(tmp_path: Path) -> Path:
    """Return a checkout with one stub file, its data rows and one second name."""
    (tmp_path / "stubs/gold").mkdir(parents=True)
    (tmp_path / "stubs/gold/symbol_stubs.c").write_text(STUBS, encoding="utf-8")
    (tmp_path / "rebrew-data.toml").write_text(ROWS, encoding="utf-8")
    return tmp_path


def test_build_moves_only_zero_variables_with_an_address(
    checkout: Path, capsys: pytest.CaptureFixture[str]
) -> None:
    """Imports, initial values, names of other editions and functions stay in the stub file."""
    assert layout.main(["--root", str(checkout), "build", "gold"]) == 0
    stubs = (checkout / "stubs/gold/symbol_stubs.c").read_text(encoding="utf-8")
    source = (checkout / "stubs/gold/data-layout.s").read_text(encoding="utf-8")
    assert layout.placed_names(source) == {"gm_Table": 0x601010, "gm_TableFlag": 0x60101C}
    assert re.findall(r"(\w+)(?:\[2\])? = ", stubs) == [
        "gm_TableText",
        "gm_Preset",
        "gm_Lost",
        "imp_Beep",
    ]
    assert "fcn_00401000(void)" in stubs
    assert "\n\n\n" not in stubs
    # The block reaches from the page of the first name to the end of the last object.
    assert ".set START, 0x601000" in source
    assert ".zero 0x50" in source
    assert "with a value: gm_Preset" in capsys.readouterr().out


def test_second_name_gets_the_address_of_its_row(checkout: Path) -> None:
    """A second name lies at the address of the row it stands for."""
    layout.save_aliases(checkout, "gold", {"gm_Lost": "gm_TableFlag", "gm_Gone": "missing"})
    layout.build(checkout, "gold")
    source = (checkout / "stubs/gold/data-layout.s").read_text(encoding="utf-8")
    assert layout.placed_names(source)["gm_Lost"] == 0x60101C


def test_check_reports_wrong_distances_and_shared_bytes(
    checkout: Path, capsys: pytest.CaptureFixture[str]
) -> None:
    """A name at another distance fails, and a source object inside a placed one is listed."""
    folder = checkout / "stubs/gold"
    names = {"gm_Table": 0x601010, "gm_TableFlag": 0x60101C, "gm_TableText": 0x601014}
    (folder / "data-layout.s").write_text(layout.render(names, 0x601050), encoding="utf-8")
    link_map = checkout / "client.map"
    link_map.write_text(MAP, encoding="utf-8")
    assert layout.check(checkout, "gold", link_map) == 0
    out = capsys.readouterr().out
    assert "3 of 3 names" in out
    assert "overlap: 64 gm_Defined <common> gm_Table gm_TableFlag" in out
    link_map.write_text(MAP.replace("0070201c", "00702020"), encoding="utf-8")
    assert layout.check(checkout, "gold", link_map) == 1
    assert "wrong: gm_TableFlag: +0x4" in capsys.readouterr().out


def test_overlap_of_a_placed_name_without_a_row() -> None:
    rows = {"gm_Table": layout.Row(0x601010, 64)}
    publics = {"_gm_Table": layout.Public(0x700000, "tables.c.obj")}
    assert layout.overlaps({"gm_Second": 0x601020}, rows, publics) == [
        (64, "gm_Table", "tables.c.obj", ["gm_Second"])
    ]


def test_check_lists_names_with_a_native_start_value(
    checkout: Path, capsys: pytest.CaptureFixture[str], monkeypatch: pytest.MonkeyPatch
) -> None:
    """Only a name whose native bytes are not all zero needs a value."""
    layout.build(checkout, "gold")
    link_map = checkout / "client.map"
    link_map.write_text(MAP, encoding="utf-8")
    monkeypatch.setattr(
        "rebrew.formats.binary_loader.extract_bytes_many",
        lambda _path, requests: [
            bytes(size - 1) + b"\x01" if size > 1 else b"\0" for _, size in requests
        ],
    )
    assert layout.check(checkout, "gold", link_map, checkout / "client.exe") == 0
    out = capsys.readouterr().out
    assert "needs a value: gm_Table 0x601010 64" in out
    assert "needs a value: gm_TableFlag" not in out


@pytest.mark.parametrize(
    ("line", "expected"),
    [
        ("const char* gm_Text = 0;\n", "char*"),
        ("unsigned short gm_Grid[4][8] = {0};\n", "unsigned short[4][8]"),
        ("int gm_Open[1] = {0};\n", "int[]"),
    ],
)
def test_declared_type(line: str, expected: str) -> None:
    """The one element the generator gives an open array is not recorded as its extent."""
    match = layout.DEFINITION_RE.search(line)
    assert match is not None
    assert layout.declared(match) == expected


def test_new_rows_record_views_and_no_disputed_extent() -> None:
    """A name inside an object becomes a view of it, and an extent over a known row is left out."""
    rows = {"gm_Table": layout.Row(0x1000, 64), "gm_Count": layout.Row(0x2010, 4)}
    found = {
        "gm_TableField": (0x1008, "int"),
        "gm_Slots": (0x2000, "int[8]"),
        "gm_Pair": (0x3000, "int[2]"),
        "gm_PairSecond": (0x3004, "int"),
        "gm_Open": (0x4000, "int[]"),
    }
    view = {"storage_kind": "alias", "type": "int", "size": 4}
    assert layout.new_rows(found, rows) == {
        0x1008: {"name": "gm_TableField", "backing": "gm_Table", **view},
        0x2000: {"name": "gm_Slots"},
        0x3000: {"name": "gm_Pair", "type": "int[2]", "size": 8},
        0x3004: {"name": "gm_PairSecond", "backing": "gm_Pair", **view},
        0x4000: {"name": "gm_Open", "type": "int[]"},
    }


@pytest.mark.skipif(shutil.which("llvm-mc") is None, reason="needs llvm-mc")
def test_block_takes_no_room_in_the_object(tmp_path: Path) -> None:
    """The assembler accepts the file and stores no zeros."""
    source, target = tmp_path / "data-layout.s", tmp_path / "data-layout.obj"
    source.write_text(layout.render({"gm_Table": 0x601010}, 0x1601010), encoding="utf-8")
    subprocess.run(  # noqa: S603
        [
            str(shutil.which("llvm-mc")),
            "-filetype=obj",
            "-triple",
            "i686-pc-windows-msvc",
            str(source),
            "-o",
            str(target),
        ],
        check=True,
        timeout=60,
    )
    assert target.stat().st_size < 0x1000

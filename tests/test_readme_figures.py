"""Unit tests for scripts/readme_figures.py, which draws the README and status figures."""

from __future__ import annotations

import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import readme_figures as figures  # noqa: E402 - needs the sys.path insert above
from readme_figures import Edition, Part  # noqa: E402

EDITIONS = {
    "a&b.dll": Edition("English <1>", "Server"),
    "a.exe": Edition("English <1>", "Client"),
    "b.dll": Edition("German", "Server"),
    "b.exe": Edition("German", "Client"),
}
HEAD = figures.described("T & t", "D < d")


def texts(svg: str) -> list[str]:
    """Return the visible lines of a figure, which also proves that it is well-formed XML."""
    root = ET.fromstring(svg)  # noqa: S314 - drawn by this repository
    return [node.text or "" for node in root.iter("{http://www.w3.org/2000/svg}text")]


def description(svg: str) -> str:
    found = re.search(r'<desc id="description">(.*)</desc>', svg)
    assert found is not None, svg
    return found[1]


def test_percent_rounds_down_and_tolerates_zero() -> None:
    assert figures.percent(9999, 10000) == "99.9%"
    assert figures.percent(10000, 10000) == "100.0%"
    assert figures.percent(0, 0) == "n/a"


def test_bar_rejects_parts_that_exceed_the_total() -> None:
    with pytest.raises(ValueError, match="do not fit"):
        figures.bar(0, 0, 100, [Part(2, "red"), Part(2, "blue")], 3)
    with pytest.raises(ValueError, match="do not fit"):
        figures.bar(0, 0, 100, [Part(-1, "red")], 3)


def test_bar_shows_tiny_parts_and_stays_inside() -> None:
    track, *parts = figures.bar(
        10, 0, 100, [Part(1, "red"), Part(0, "x"), Part(9999, "blue")], 10000
    )
    assert 'width="100"' in track
    sizes = [tuple(map(float, re.findall(r'(?:x|width)="([\d.]+)"', part)[:2])) for part in parts]
    assert len(sizes) == 2
    assert sizes[0][1] >= 3
    assert sizes[-1][0] + sizes[-1][1] == pytest.approx(110)


def test_metrics_names_only_equal_files_identical() -> None:
    cells = {
        "a&b.dll": ((5, 10), (0, 0), (7, 7)),
        "a.exe": ((5, 10), (3, 4), (6, 7)),
        "b.dll": ((5, 10), (3, 4), (0, 0)),
        "b.exe": ((5, 10), (3, 4), (0, 7)),
    }
    svg = figures.metrics(EDITIONS, cells, 12, "2026-01-01", HEAD)
    lines = texts(svg)
    assert lines.count("Identical") == 1
    assert "a&b.dll" in lines
    assert "English <1>" in lines
    assert "85.7%" in lines
    assert description(svg) == "D &lt; d"


def test_function_map_draws_every_function() -> None:
    states = ["EXACT"] * 81 + ["RELOC", "NEAR_MATCHING", "LIBRARY"]
    functions = dict.fromkeys(EDITIONS, states)
    svg = figures.function_map(EDITIONS, functions, "2026-01-01", HEAD)
    drawn = {}
    for path in re.findall(r"<path [^>]*stroke-width=[^>]*>", svg):
        color = re.search(r'stroke="(#\w+)"', path)
        assert color is not None
        lengths = map(int, re.findall(r"h(\d+)", path))
        drawn[color[1]] = drawn.get(color[1], 0) + sum((n + 1) // figures.PITCH for n in lengths)
    assert drawn == {
        figures.GOLD: 4 * 81,
        figures.BLUE: 4,
        figures.SEAL: 4,
        figures.SLATE: 4,
    }
    assert "Not matched" in texts(svg)
    assert "Assembly" not in texts(svg)
    assert texts(svg).count("84 functions") == 4


def test_data_verification_keys_only_the_states_drawn() -> None:
    cells = {name: ([4, 0, 1, 0], [2, 1, 0, 0]) for name in EDITIONS}
    lines = texts(figures.data_verification(EDITIONS, cells, "2026-01-01", HEAD))
    assert {"Verified", "Content only", "Not checked"} <= set(lines)
    assert not {"Differs", "Not catalogued"} & set(lines)
    assert "80.0%" in lines
    assert "66.6%" in lines


def test_outstanding_pins_labels_to_counts() -> None:
    work = {name: {"Stubs": 0, "Near matches": 0, "Unchecked data": 1234} for name in EDITIONS}
    work["b.exe"]["Stubs"] = 2
    svg = figures.outstanding(EDITIONS, work, [("Sites", 7), ("Names", 5)], "2026-01-01")
    assert description(svg) == (
        "a&amp;b.dll. Stubs: 0, Near matches: 0, Unchecked data: 1,234. "
        "a.exe. Stubs: 0, Near matches: 0, Unchecked data: 1,234. "
        "b.dll. Stubs: 0, Near matches: 0, Unchecked data: 1,234. "
        "b.exe. Stubs: 2, Near matches: 0, Unchecked data: 1,234. "
        "Extern declarations in src. Sites: 7, Names: 5."
    )
    lines = texts(svg)
    assert "None left in any target: near matches." in lines
    assert lines.count("1,234") == 4


def test_outstanding_with_nothing_left() -> None:
    work = {name: {"Stubs": 0} for name in EDITIONS}
    svg = figures.outstanding(EDITIONS, work, [("Sites", 0)], "2026-01-01")
    assert "None left in any target: stubs." in texts(svg)


def test_naming_pins_labels_and_tolerates_an_all_zero_row() -> None:
    catalogue = dict.fromkeys(EDITIONS, ((10, 2, 0), (0, 0, 0)))
    svg = figures.naming(EDITIONS, catalogue, [("Locals", (3, 1))], "2026-01-01")
    assert description(svg).startswith(
        "a&amp;b.dll. Functions: 10 named, 2 generated, 0 unnamed. "
        "a&amp;b.dll. Data: 0 named, 0 generated, 0 unnamed. a.exe."
    )
    assert description(svg).endswith("Locals in src: 3 named, 1 placeholders.")
    lines = texts(svg)
    assert lines.count("n/a") == 4
    assert "No name" not in lines


def test_button_is_well_formed() -> None:
    assert texts(figures.atlas_button()) == ["Open the state machine atlas"]

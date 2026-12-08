"""Unit tests for scripts/refresh_readme_status.py pure helpers.

The placeholder-name regex decides every variable count in the published
naming graphs: a too-wide pattern inflates the placeholder bar, a too-
narrow one hides generated names as named. The SVG builders must escape
titles (target names flow in unsanitized) and must not divide by zero on
an all-zero row. main()/function_names() need live rebrew metadata and
stay covered by the pre-push gate run, not unit-tested here.
"""

from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import refresh_readme_status as readme  # noqa: E402


def test_variable_placeholder_regex_matches_generated_names_only() -> None:
    for name in (
        "local_1a2b",
        "param_3",
        "pVar12",
        "v7",
        "in_stack_foo",
        "extraout_bar",
        "DAT_00401000",
        "UNK_1234",
        "PTR_DAT_x",
    ):
        assert readme.VARIABLE_PLACEHOLDER.fullmatch(name), name
    for name in ("my_var", "g_EntityTable", "param", "local_x", "x1", "aVar"):
        assert not readme.VARIABLE_PLACEHOLDER.fullmatch(name), name


def test_naming_svg_escapes_text_and_tolerates_all_zero_row() -> None:
    svg = readme.naming_svg(
        "T & <x>",
        "2026-01-01",
        [("G & <y>", [("Functions", (10, 2, 0)), ("Data", (0, 0, 0))])],
        ("Named", "Generated", "Unnamed"),
    )
    assert "T &amp; &lt;x&gt;" in svg
    assert "T & <x>" not in svg
    assert "G &amp; &lt;y&gt;" in svg
    # ">10<" (text node), not "10" in svg: rx="10" on every card matches
    # even when the count cell is dropped or zero.
    assert ">10<" in svg
    assert ">2<" in svg
    assert ">0<" in svg
    # All-zero Data row: no division by zero, still renders its label and
    # its three zero counts; a dropped row passed on "Data" alone.
    assert "Data" in svg
    # Functions (10,2,0) + Data (0,0,0): four zero cells total.
    assert svg.count(">0<") == 4, svg


def test_outstanding_svg_computes_drift_remainder() -> None:
    targets = {
        "srv": {
            "functions": {"total": 100, "covered": 90},
            "data": {"unchecked": 3, "displaced": 1, "drift": 4},
            "status": {"STUB": 2, "NEAR_MATCHING": 1},
            "naked_matched": 4,
        }
    }
    svg = readme.outstanding_svg("2026-01-01", targets, (7, 5, 2))
    # Without source = total - covered = 10; other drift = drift - displaced = 3.
    assert "Without source: 10" in svg
    assert "Other data drift: 3" in svg
    assert "Declaration sites: 7" in svg
    assert "Distinct names: 5" in svg
    assert "No definition in src/: 2" in svg
    assert "Size mismatches: 0" in svg
    assert "Compile errors: 0" in svg
    # Every panel cell, not only the four remainders: status.get defaults
    # would silently zero SIZE_MISMATCH/COMPILE_ERROR if the lookup broke.
    for label in ("Stubs:", "Near matches:", "Size mismatches:", "Compile errors:"):
        assert label in svg, label
    assert "Matched assembly: 4" in svg
    assert "Unchecked data: 3" in svg
    assert "Displaced data: 1" in svg

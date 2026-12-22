"""Unit tests for scripts/refresh_readme_status.py pure helpers.

The placeholder-name regex decides every variable count in the published
naming graphs: a too-wide pattern inflates the placeholder bar, a too-
narrow one hides generated names as named. The SVG builders must escape
titles (target names flow in unsanitized) and must not divide by zero on
an all-zero row. main()/function_names() need live rebrew metadata and
stay covered by the pre-push gate run, not unit-tested here.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path
from typing import TYPE_CHECKING
from unittest.mock import patch

if TYPE_CHECKING:
    from _pytest.monkeypatch import MonkeyPatch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import refresh_readme_status as readme  # noqa: E402 - needs the sys.path insert above


def test_capture_pins_rebrew_to_checkout_venv(tmp_path: Path, monkeypatch: MonkeyPatch) -> None:
    # Bare `rebrew` on PATH floats: absent on a clean PATH, foreign version
    # elsewhere. capture() must rewrite rebrew to the checkout's
    # .venv/bin/rebrew (absolute, anchored to the script -- not cwd:
    # from a subdir the old cwd-relative path failed spuriously, and
    # from a dir holding a stray .venv it ran that foreign binary) and
    # leave git on PATH, or published SVGs differ per host.
    expected = str(ROOT / ".venv" / "bin" / "rebrew")
    with patch.object(readme.subprocess, "check_output", return_value="ok") as mocked:
        assert readme.capture("rebrew", "status", "--json") == "ok"
        args, kwargs = mocked.call_args
        assert args[0][0] == expected
        assert args[0][1:] == ("status", "--json")
        # Pin text/env exactly: a MagicMock returning "ok" for any kwargs
        # passed with text dropped (bytes stdout then breaks .split("\0")
        # callers) and with the hermetic env unpinned.
        assert kwargs["text"] is True
        env = kwargs["env"]
        assert env["LC_ALL"] == "C"
        assert env["TZ"] == "UTC"
        assert env["PYTHONHASHSEED"] == "0"
        assert env["SOURCE_DATE_EPOCH"] == "0"
    # Stray .venv in cwd must not win over the checkout's pinned binary.
    stray = tmp_path / ".venv" / "bin"
    stray.mkdir(parents=True)
    (stray / "rebrew").write_text("#!/bin/sh\necho stray\n", encoding="utf-8")
    with patch.object(readme.subprocess, "check_output", return_value="ok") as mocked:
        # monkeypatch.chdir restores cwd at teardown; manual os.chdir
        # leaked the tmp cwd to sibling tests on any in-block failure.
        monkeypatch.chdir(tmp_path)
        assert readme.capture("rebrew", "--version") == "ok"
        assert mocked.call_args[0][0][0] == expected
    with patch.object(readme.subprocess, "check_output", return_value="ok") as mocked:
        assert readme.capture("git", "--version") == "ok"
        assert mocked.call_args[0][0][0] == "git"
        assert mocked.call_args[1]["text"] is True
        assert mocked.call_args[1]["env"]["LC_ALL"] == "C"


def test_capture_fails_closed_without_pinned_rebrew(
    tmp_path: Path, monkeypatch: MonkeyPatch
) -> None:
    # No .venv/bin/rebrew must fail naming the remedy, not silently fall
    # back to whatever rebrew PATH carries. Point __file__ at a bare
    # tmp checkout (no .venv) instead of chdir-ing the whole process:
    # the old os.chdir mutated shared cwd for every sibling test and
    # only proved the cwd-relative path missing in tests/, not that
    # capture fails closed when the *checkout* has no pinned binary.
    import pytest

    script = tmp_path / "scripts" / "refresh_readme_status.py"
    script.parent.mkdir(parents=True)
    script.write_text("", encoding="utf-8")
    monkeypatch.setattr(readme, "__file__", str(script))
    with pytest.raises(SystemExit, match="make setup"):
        readme.capture("rebrew", "--version")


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
    # Boundary spellings the positives above cannot distinguish:
    # `local_[0-9a-fA-F]+` accepts a-f tails but not g-z; `param_?\d+`,
    # `[av]\d+`, and `[a-z]{1,3}Var\d+` are digit-terminated, so a
    # trailing letter must miss, as must empty suffixes (DAT_, unaff_)
    # and lowercase dat_/ptr_dat_. Bug let through: widening local_ to
    # \w+ or a search-prefixed name classified my_local_1 as a
    # placeholder and inflated the published placeholder bar.
    for name in ("local_deadbeef", "aVar1", "param1"):
        assert readme.VARIABLE_PLACEHOLDER.fullmatch(name), name
    for name in (
        "param1x",
        "v7x",
        "local_1ag",
        "av12",
        "local_1g",
        "DAT_",
        "unaff_",
        "param_",
        "dat_00401000",
        "my_local_1",
        "xparam_1",
    ):
        assert not readme.VARIABLE_PLACEHOLDER.fullmatch(name), name


def test_switch_case_fragments_count_as_generated() -> None:
    assert readme.is_generated_name("case.0x41a222._2005532498")
    assert readme.is_generated_name("fcn_00414590")
    assert not readme.is_generated_name("case_CloseDialog")
    assert not readme.is_generated_name("d3d_LogResultError")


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
    assert "G & <y>" not in svg
    # Pin desc + cell order, not just presence: ">10<"/">2<" survive a
    # Named<->Generated swap in the same row with every old assert green.
    # desc is the only place each count carries its category label.
    desc = re.search(r'<desc id="description">(.*)</desc>', svg)
    assert desc is not None, svg
    assert desc.group(1) == (
        "G &amp; &lt;y&gt;. Functions: 10 named, 2 generated, 0 unnamed. "
        "G &amp; &lt;y&gt;. Data: 0 named, 0 generated, 0 unnamed."
    ), desc.group(1)
    # All-zero Data row: no division by zero, still renders its three zero
    # cells. Functions (10,2,0) + Data (0,0,0): four zero cells total.
    assert re.findall(r">(\d+)<", svg) == ["10", "2", "0", "0", "0", "0"]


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
    # Pin the <desc> accessibility text exactly: it is the only place each
    # label carries its own value side by side, so label-only asserts let a
    # swap pass (Stubs<->Near matches, Unchecked<->Displaced, SIZE_MISMATCH
    # defaulted to 0). Bug let through: `status.get("STUB")` miskeyed to
    # NEAR_MATCHING renders Stubs: 1 / Near matches: 2 with every old assert
    # green (labels present, remainders untouched). The rendered count
    # cells are pinned too (order = panel order) so a desc-only fix that
    # drops a visible cell still fails.
    desc = re.search(r'<desc id="description">(.*)</desc>', svg)
    assert desc is not None, svg
    assert desc.group(1) == (
        "srv. Without source: 10, Stubs: 2, Near matches: 1, "
        "Size mismatches: 0, Matched assembly: 4, Compile errors: 0, "
        "Unchecked data: 3, Displaced data: 1, Other data drift: 3. "
        "Extern declarations · tracked src/. Declaration sites: 7, "
        "Distinct names: 5, No definition in src/: 2."
    ), desc.group(1)
    assert re.findall(r">(\d+)<", svg) == [
        "10",
        "2",
        "1",
        "0",
        "4",
        "0",
        "3",
        "1",
        "3",
        "7",
        "5",
        "2",
    ]


def test_edition_label_covers_every_configured_target() -> None:
    names = re.findall(
        r'^\[targets\."?([^"\]]+)"?\]$', Path("rebrew-project.toml").read_text(), re.MULTILINE
    )
    assert sorted(names) == sorted(readme.EDITIONS)
    assert readme.edition_label("GildeGold.exe") == "GildeGold.exe (German 2.06, DirectDraw)"
    assert all(" 2.06" in edition for edition in readme.EDITIONS.values())

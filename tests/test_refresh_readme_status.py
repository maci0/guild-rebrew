"""Unit tests for scripts/refresh_readme_status.py pure helpers.

The placeholder-name regex decides every variable count in the published
naming figure: too wide inflates the placeholder bar, too narrow counts
generated names as named. tests/test_readme_figures.py covers the drawing.
main()/function_names() need live rebrew metadata; the pre-push gate run
covers them.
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
    # Bare `rebrew` on PATH may be absent or a foreign version. capture() must
    # rewrite rebrew to the checkout's .venv/bin/rebrew and leave git on PATH,
    # or published SVGs differ per host. The path is absolute, from the script:
    # a cwd-relative one fails in a subdir and runs a foreign binary in a dir
    # with a stray .venv.
    expected = str(ROOT / ".venv" / "bin" / "rebrew")
    with patch.object(readme.subprocess, "check_output", return_value="ok") as mocked:
        assert readme.capture("rebrew", "status", "--json") == "ok"
        args, kwargs = mocked.call_args
        assert args[0][0] == expected
        assert args[0][1:] == ("status", "--json")
        # Pin text/env exactly: a MagicMock returning "ok" for any kwargs passes
        # without text (bytes stdout breaks .split("\0") callers) and without
        # the hermetic env.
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
        # monkeypatch.chdir restores cwd at teardown; os.chdir leaks the tmp cwd
        # to sibling tests on failure.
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
    # No .venv/bin/rebrew must fail naming the remedy, not silently fall back
    # to a rebrew on PATH. Point __file__ at a bare tmp checkout (no .venv):
    # os.chdir would change the cwd of every sibling test and not prove that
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
    # and lowercase dat_/ptr_dat_. Widening local_ to \w+, or matching with
    # search, would count my_local_1 as a placeholder.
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


def test_open_work_computes_drift_remainder() -> None:
    assert readme.open_work(
        {
            "functions": {"total": 100, "covered": 90},
            "data": {"unchecked": 3, "displaced": 1, "drift": 4},
            "status": {"STUB": 2, "NEAR_MATCHING": 1},
            "naked_matched": 4,
        }
    ) == {
        "Without source": 10,
        "Stubs": 2,
        "Near matches": 1,
        "Size mismatches": 0,
        "Proven only": 0,
        "Matched assembly": 4,
        "Compile errors": 0,
        "Unchecked data": 3,
        "Displaced data": 1,
        "Other data drift": 3,
    }


def test_spoken_keeps_only_title_and_description() -> None:
    import pytest

    head = '<title id="title">T</title><desc id="description">A 1.{}</desc>'
    drawn = head.format(" Reloc C blocks are hollow.")
    assert readme.spoken(f"<svg><style/>{drawn}<rect/></svg>") == head.format("")
    with pytest.raises(ValueError, match="no title"):
        readme.spoken("<svg/>")


def test_edition_label_covers_every_configured_target() -> None:
    names = re.findall(
        r'^\[targets\."?([^"\]]+)"?\]$', Path("rebrew-project.toml").read_text(), re.MULTILINE
    )
    assert sorted(names) == sorted(readme.EDITIONS)
    assert readme.edition_label("GildeGold.exe") == "GildeGold.exe (German 2.06, DirectDraw client)"


def test_edition_groups_list_the_same_kinds_in_order() -> None:
    # The function map sets the groups side by side, row by row.
    kinds: dict[str, list[str]] = {}
    for edition in readme.EDITIONS.values():
        kinds.setdefault(edition.group, []).append(edition.kind)
    assert list(kinds) == ["English 2.06", "German 2.06"]
    assert kinds["English 2.06"] == kinds["German 2.06"]

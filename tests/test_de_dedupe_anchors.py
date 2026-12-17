"""Unit and CLI tests for scripts/de_dedupe_anchors.py.

The script keeps a German ADDRESS anchor only on the definition its target
compiles. `evaluate`/`active_lines` decide which copy that is, so a wrong
branch verdict removes the live anchor (or keeps the dead one) and the
German target then binds the wrong body. These tests pin those decisions
directly and drive the real CLI over a fixture tree.
"""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import de_dedupe_anchors as dedupe  # noqa: E402 - needs the sys.path insert above


def test_evaluate_defined_forms_and_operators() -> None:
    assert dedupe.evaluate("defined(REBREW_GOLDDETL)", {"REBREW_GOLDDETL"}) is True
    assert dedupe.evaluate("defined REBREW_GOLDDETL", {"REBREW_GOLDDETL"}) is True
    assert dedupe.evaluate("defined(REBREW_SERVER)", {"REBREW_GOLDDETL"}) is False
    assert dedupe.evaluate("defined(A) && !defined(B)", {"A"}) is True
    assert dedupe.evaluate("defined(A) || defined(B)", {"B"}) is True
    assert dedupe.evaluate("!defined(A) && defined(B)", {"B"}) is True
    assert dedupe.evaluate("defined(A) && defined(B)", {"A"}) is False
    # Unknown identifiers are 0, comments are stripped before parsing.
    assert dedupe.evaluate("SOME_MACRO", {"SOME_MACRO"}) is False
    assert dedupe.evaluate("/* note */ defined(A)", {"A"}) is True


def test_evaluate_rejects_unsupported_expressions() -> None:
    # Arithmetic must not silently evaluate: only 0/1, parens and and/or/not
    # survive substitution, anything else is rejected loudly.
    with pytest.raises(ValueError, match="unsupported preprocessor node"):
        dedupe.evaluate("defined(A) + 1", {"A"})
    with pytest.raises(SyntaxError):
        dedupe.evaluate("", {"A"})


def test_active_lines_if_elif_else_and_nesting() -> None:
    text = "#if defined(A)\nint a;\n#elif defined(B)\nint b;\n#else\nint c;\n#endif\n"
    assert dedupe.active_lines(text, {"A"}) == [True, True, False, False, False, False, True, True]
    assert dedupe.active_lines(text, {"B"}) == [False, False, True, True, False, False, True, True]
    assert dedupe.active_lines(text, set()) == [False, False, False, False, True, True, True, True]

    nested = "#ifdef REBREW_GOLDDETL\n#ifdef FOO\nint a;\n#endif\nint b;\n#endif\n"
    assert dedupe.active_lines(nested, {"REBREW_GOLDDETL"}) == [
        True,
        False,
        False,
        True,
        True,
        True,
        True,
    ]
    assert dedupe.active_lines(nested, set()) == [False, False, False, False, False, True, True]

    # #ifndef and a second #elif were unexercised: swapping ifndef to
    # ifdef, or forgetting `taken` on the second elif, kept every case above.
    ifndef = "#ifndef FOO\nint a;\n#else\nint b;\n#endif\n"
    assert dedupe.active_lines(ifndef, set()) == [True, True, False, False, True, True]
    assert dedupe.active_lines(ifndef, {"FOO"}) == [False, False, True, True, True, True]
    chain = "#if defined(A)\na\n#elif defined(B)\nb\n#elif defined(C)\nc\n#else\nd\n#endif\n"
    assert dedupe.active_lines(chain, {"A"}) == [
        True,
        True,
        False,
        False,
        False,
        False,
        False,
        False,
        True,
        True,
    ]
    assert dedupe.active_lines(chain, {"B", "C"}) == [
        False,
        False,
        True,
        True,
        False,
        False,
        False,
        False,
        True,
        True,
    ]
    assert dedupe.active_lines(chain, {"C"}) == [
        False,
        False,
        False,
        False,
        True,
        True,
        False,
        False,
        True,
        True,
    ]
    assert dedupe.active_lines(chain, set()) == [
        False,
        False,
        False,
        False,
        False,
        False,
        True,
        True,
        True,
        True,
    ]


def test_active_lines_german_target_defines() -> None:
    text = (
        "#if !defined(REBREW_SERVER)\nint a;\n#elif defined(REBREW_SERVERDE)\n"
        "int b;\n#else\nint c;\n#endif\n"
    )
    assert dedupe.active_lines(text, dedupe.DEFINES["SERVERDE"]) == [
        False,
        False,
        True,
        True,
        False,
        False,
        True,
        True,
    ]
    assert dedupe.active_lines(text, dedupe.DEFINES["GOLDDETL"]) == [
        True,
        True,
        False,
        False,
        False,
        False,
        True,
        True,
    ]


def test_cli_removes_only_inactive_anchor_and_dry_run_writes_nothing(tmp_path: Path) -> None:
    src = tmp_path / "src"
    src.mkdir()
    original = (
        "#if defined(REBREW_GOLDDETL)\n"
        "/* ADDRESS: GOLDDETL 0x00400000 */\n"
        "int live(void) { return 1; }\n"
        "#else\n"
        "/* ADDRESS: GOLDDETL 0x00400000 */\n"
        "int dead(void) { return 2; }\n"
        "#endif\n"
    )
    target = src / "fixture.c"
    target.write_text(original, encoding="latin-1")

    script = str(ROOT / "scripts/de_dedupe_anchors.py")
    dry = subprocess.run(
        [sys.executable, script],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert dry.returncode == 0, dry.stderr
    assert "remove 1 inactive anchors in 1 files" in dry.stdout
    assert target.read_text(encoding="latin-1") == original

    applied = subprocess.run(
        [sys.executable, script, "--apply"],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert applied.returncode == 0, applied.stderr
    assert target.read_text(encoding="latin-1") == (
        "#if defined(REBREW_GOLDDETL)\n"
        "/* ADDRESS: GOLDDETL 0x00400000 */\n"
        "int live(void) { return 1; }\n"
        "#else\n"
        "int dead(void) { return 2; }\n"
        "#endif\n"
    )

    again = subprocess.run(
        [sys.executable, script, "--apply"],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert again.returncode == 0, again.stderr
    assert "remove 0 inactive anchors" in again.stdout


def test_cli_leaves_ambiguous_duplicate_anchors_alone(tmp_path: Path) -> None:
    # Two copies active for the same target: reported, neither removed.
    src = tmp_path / "src"
    src.mkdir()
    original = (
        "/* ADDRESS: GOLDDETL 0x00400100 */\n"
        "int first(void) { return 1; }\n"
        "/* ADDRESS: GOLDDETL 0x00400100 */\n"
        "int second(void) { return 2; }\n"
    )
    target = src / "fixture.c"
    target.write_text(original, encoding="latin-1")

    result = subprocess.run(
        [sys.executable, str(ROOT / "scripts/de_dedupe_anchors.py"), "--apply"],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 0, result.stderr
    assert "left alone:" in result.stdout
    assert "remove 0 inactive anchors" in result.stdout
    assert target.read_text(encoding="latin-1") == original

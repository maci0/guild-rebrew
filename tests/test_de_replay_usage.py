"""Replay scripts must print usage, not a traceback, on missing arguments.

de_replay_rows also gets a dry-run fixture test: its docstring promises
anchors are added in memory and nothing is written without --apply, LIBRARY
rows bind without anchors, and definitions that cannot be found are
reported rather than crashing. A usage-only test passed if the script
wrote files on a dry run or anchored a library row.
"""

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / "scripts"


def _run(script: str, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(ROOT / script), *args],
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def test_port_edits_usage() -> None:
    result = _run("de_port_edits.py")
    assert result.returncode == 2
    # Full line, not bare "usage:": any other exit-2 prints that and passed
    # while this script's own guard was broken/deleted.
    assert (
        "usage: uv run --frozen python scripts/de_port_edits.py "
        "<base-ref> <edited-ref> <files.txt> [--names names.json] [--apply]"
    ) in result.stderr, result.stderr
    assert "Traceback" not in result.stderr


def test_replay_map_usage() -> None:
    result = _run("de_replay_map.py")
    assert result.returncode == 2
    assert (
        "usage: uv run --frozen python scripts/de_replay_map.py <old-ref> rows.json names.json"
    ) in result.stderr, result.stderr
    assert "Traceback" not in result.stderr


def test_replay_rows_usage() -> None:
    result = _run("de_replay_rows.py")
    assert result.returncode == 2
    assert (
        "usage: uv run --frozen python scripts/de_replay_rows.py <rows.json> [--apply]"
    ) in result.stderr, result.stderr
    assert "Traceback" not in result.stderr


def test_replay_rows_dry_run_writes_nothing_and_skips_library_rows(tmp_path: Path) -> None:
    source = tmp_path / "src/game.c"
    source.parent.mkdir()
    original = "int __cdecl foo(void) { return 1; }\nint __cdecl bar(void) { return 2; }\n"
    source.write_text(original, encoding="latin-1")
    rows = [
        {
            "module": "GOLDDE",
            "va": 0x401000,
            "name": "foo",
            "new_file": str(source),
            "kind": "FUNCTION",
            "symbol": "_foo",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
        {
            "module": "GOLDDE",
            "va": 0x404000,
            "name": "libfn",
            "new_file": str(source),
            "kind": "LIBRARY",
            "symbol": "_libfn",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
        {
            "module": "GOLDDE",
            "va": 0x405000,
            "name": "missing_fn",
            "new_file": str(source),
            "kind": "FUNCTION",
            "symbol": "_missing_fn",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
        {
            "module": "GOLDDE",
            "va": 0x406000,
            "name": "orphan",
            "new_file": None,
            "kind": "FUNCTION",
            "symbol": "_orphan",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
    ]
    rows_file = tmp_path / "rows.json"
    rows_file.write_text(json.dumps(rows), encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(ROOT / "de_replay_rows.py"), str(rows_file)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert "anchors in 1 files; rows 2; definition not found 1" in result.stdout
    assert "missing_fn" in result.stdout
    assert "orphan" not in result.stdout
    assert source.read_text(encoding="latin-1") == original


def test_replay_fixups_names_requires_data_from(tmp_path: Path) -> None:
    # de_replay_fixups.py runs at import and writes as it goes (no dry-run):
    # its include/limit/guard passes scan src/ relative to CWD before the
    # --names check. Running it in the repo root mutated real src/ files
    # (and needed `git grep` to succeed); run it in an empty tmp tree with
    # a git repo so `git grep` is a no-op and nothing real is touched.
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True, timeout=60)
    (tmp_path / "src").mkdir()
    script = ROOT / "de_replay_fixups.py"
    result = subprocess.run(
        [sys.executable, str(script), "--names", "/nonexistent/names.json"],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 2, result.stdout + result.stderr
    assert (
        "usage: uv run --frozen python scripts/de_replay_fixups.py "
        "[--names names.json --data-from REF]"
    ) in result.stderr, result.stderr
    assert "Traceback" not in result.stderr
    # The file passes must not have created anything under tmp src/.
    assert list((tmp_path / "src").rglob("*")) == []


def test_replay_fixups_adds_include_and_guard(tmp_path: Path) -> None:
    # The guard/include passes themselves: a C file using
    # d2_ELEMENT_CAPACITY without the include gets it prepended, and
    # Error.c's LogMessageInternal gets the SERVERDE guard. Idempotent.
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True, timeout=60)
    src = tmp_path / "src"
    src.mkdir()
    needs = src / "needs.c"
    needs.write_text("int x = d2_ELEMENT_CAPACITY;\n", encoding="latin-1")
    err = src / "Error.c"
    err_body = (
        "int dummy;\n\n"
        "void __cdecl LogMessageInternal(char* module, unsigned int line, char* msg, int severity)\n"
        "{\n    (void)module;\n}\n"
    )
    err.write_text(err_body, encoding="latin-1")
    # Second fixup pass (d2_SetElementValue.c limit): client-branch
    # 0x400 becomes d2_ELEMENT_CAPACITY, GOLD-branch 0x300 untouched.
    # Docstring promises both; an inverted regex (0x300, or any branch)
    # rewrote the wrong limit silently here because this fixture had
    # no d2_SetElementValue.c at all.
    limit_file = tmp_path / "src/Develop/Units/d2.v1/d2_SetElementValue.c"
    limit_file.parent.mkdir(parents=True)
    limit_file.write_text(
        '#include "d2_gui.h"\n'
        "#if REBREW_GOLD\n#define d2_GUI_ID_LIMIT 0x300\n"
        "#else\n#define d2_GUI_POOL 1\n#define d2_GUI_ID_LIMIT 0x400\n#endif\n"
        "int pool_limit = d2_ELEMENT_CAPACITY;\n",
        encoding="latin-1",
    )
    # git grep only sees tracked files; stage the fixture so the script's
    # include pass finds needs.c (an untracked file is silently skipped).
    subprocess.run(["git", "add", "-A"], cwd=tmp_path, check=True, timeout=60)
    script = ROOT / "de_replay_fixups.py"
    run = subprocess.run(
        [sys.executable, str(script)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert run.returncode == 0, run.stdout + run.stderr
    assert needs.read_text(encoding="latin-1").startswith(
        '#include "Develop/Units/d2.v1/d2_capacity.h"\n'
    )
    guarded = err.read_text(encoding="latin-1")
    assert guarded == (
        "int dummy;\n\n"
        "#if !defined(REBREW_SERVERDE) /* the German server has no LogMessageInternal (serverde_build.h) */\n"
        "void __cdecl LogMessageInternal(char* module, unsigned int line, char* msg, int severity)\n"
        "{\n    (void)module;\n}\n"
        "#endif\n"
    ), guarded
    again = subprocess.run(
        [sys.executable, str(script)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert again.returncode == 0, again.stdout + again.stderr
    assert err.read_text(encoding="latin-1") == guarded
    assert needs.read_text(encoding="latin-1").count("d2_capacity.h") == 1
    limited = limit_file.read_text(encoding="latin-1")
    assert "#define d2_GUI_ID_LIMIT 0x300\n" in limited, limited
    assert "#define d2_GUI_ID_LIMIT d2_ELEMENT_CAPACITY\n" in limited, limited
    assert "#define d2_GUI_ID_LIMIT 0x400" not in limited, limited
    assert limited.count("d2_capacity.h") == 1, limited


def test_replay_rows_orphan_row_excluded_from_count(tmp_path: Path) -> None:
    # Companion to the dry-run test above: the orphan row (new_file None)
    # is dropped from the count silently today -- pin the exact stdout
    # so a change that starts anchoring orphans (or drops missing_fn
    # reporting in sibling dry-run test fails here if counts change.
    source = tmp_path / "src/game.c"
    source.parent.mkdir()
    source.write_text("int __cdecl foo(void) { return 1; }\n", encoding="latin-1")
    rows = [
        {
            "module": "GOLDDE",
            "va": 0x401000,
            "name": "foo",
            "new_file": str(source),
            "kind": "FUNCTION",
            "symbol": "_foo",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
        {
            "module": "GOLDDE",
            "va": 0x406000,
            "name": "orphan",
            "new_file": None,
            "kind": "FUNCTION",
            "symbol": "_orphan",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        },
    ]
    rows_file = tmp_path / "rows.json"
    rows_file.write_text(json.dumps(rows), encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(ROOT / "de_replay_rows.py"), str(rows_file)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    # foo anchors (1 row); orphan excluded from rows count entirely.
    assert "anchors in 1 files; rows 1; definition not found 0" in result.stdout, result.stdout
    assert "orphan" not in result.stdout


def test_replay_rows_already_anchored_is_idempotent(tmp_path: Path) -> None:
    # Already-anchored row: script checks anchor string in text before
    # add_address_anchor; a format change to 0x{:x} makes the guard miss
    # and --apply double-anchors. --apply writes the file text first, then
    # records rows through the locked metadata writer, which rejects the
    # fixture's absolute new_file ("must be relative to the project").
    # That rejection is the pinned outcome: the file must stay
    # byte-identical (no double anchor) and stderr must name the cause,
    # not a Traceback-free pass via `if rc == 0`. Bug let through by the
    # conditional guard: --apply crashing for any reason (or silently
    # double-anchoring before crashing) passed this test green.
    source = tmp_path / "src/game.c"
    source.parent.mkdir()
    anchored = "/* ADDRESS: GOLDDE 0x00401000 */\nint __cdecl foo(void) { return 1; }\n"
    source.write_text(anchored, encoding="latin-1")
    rows = [
        {
            "module": "GOLDDE",
            "va": 0x401000,
            "name": "foo",
            "new_file": str(source),
            "kind": "FUNCTION",
            "symbol": "_foo",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        }
    ]
    rows_file = tmp_path / "rows.json"
    rows_file.write_text(json.dumps(rows), encoding="utf-8")
    argv = [sys.executable, str(ROOT / "de_replay_rows.py"), str(rows_file)]
    dry = subprocess.run(
        argv, cwd=tmp_path, capture_output=True, text=True, check=False, timeout=60
    )
    assert dry.returncode == 0, dry.stdout + dry.stderr
    assert "anchors in 0 files; rows 1; definition not found 0" in dry.stdout, dry.stdout
    assert source.read_text(encoding="latin-1") == anchored
    applied = subprocess.run(
        [*argv, "--apply"],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    # Anchor pass runs before the metadata writers, so its stdout line
    # and the untouched file are the idempotency evidence even though
    # the writer half cannot complete on this fixture (no project
    # config above tmp_path -> exit 2; under a basetemp inside the
    # project tree the absolute new_file is rejected instead -> the
    # "must be relative" ValueError). Pin one of those causes, never
    # rc==0: a silent success would mean the fixture mutated metadata.
    assert applied.returncode != 0, applied.stdout + applied.stderr
    assert (
        "Could not find rebrew-project.toml" in applied.stderr
        or "must be relative to the project" in applied.stderr
    ), applied.stderr
    assert "written" not in applied.stdout, applied.stdout
    assert "anchors in 0 files; rows 1; definition not found 0" in applied.stdout, applied.stdout
    assert source.read_text(encoding="latin-1") == anchored
    assert source.read_text(encoding="latin-1").count("ADDRESS: GOLDDE 0x00401000") == 1


def test_replay_rows_missing_list_capped_at_ten(tmp_path: Path) -> None:
    # Script prints missing[:10] names but counts all missing. Pin count
    # line + exactly 10 names. Bug let through: cap removed drowns
    # operator in 100s of lines; cap [:0] hides every missing name.
    source = tmp_path / "src/game.c"
    source.parent.mkdir()
    source.write_text("int __cdecl foo(void) { return 1; }\n", encoding="latin-1")
    rows = [
        {
            "module": "GOLDDE",
            "va": 0x401000 + i * 0x1000,
            "name": f"missing_{i:02d}",
            "new_file": str(source),
            "kind": "FUNCTION",
            "symbol": f"_missing_{i:02d}",
            "size": 10,
            "cflags": None,
            "toolchain": None,
            "blocker": None,
        }
        for i in range(13)
    ]
    rows_file = tmp_path / "rows.json"
    rows_file.write_text(json.dumps(rows), encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(ROOT / "de_replay_rows.py"), str(rows_file)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert "anchors in 0 files; rows 0; definition not found 13" in result.stdout, result.stdout
    printed = [line for line in result.stdout.splitlines() if line.strip().startswith("missing")]
    assert len(printed) == 10, result.stdout
    assert "missing_00" in result.stdout
    assert "missing_09" in result.stdout
    assert "missing_10" not in result.stdout
    assert "missing_12" not in result.stdout

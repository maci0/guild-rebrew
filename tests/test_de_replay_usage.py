"""Replay scripts must print usage, not a traceback, on missing arguments.

de_replay_rows also gets a dry-run fixture test: its docstring promises
anchors are added in memory and nothing is written without --apply, LIBRARY
rows bind without anchors, and definitions that cannot be found are
reported rather than crashing. A usage-only test passed if the script
wrote files on a dry run or anchored a library row.

de_replay_map gets a mapping fixture test: its twin/symbol/library/
UNMAPPED fallbacks decide every German row's new_file, so dropping or
reordering a fallback silently rebinds German bodies to wrong files.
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


def test_replay_map_maps_twin_symbol_library_and_unmapped(tmp_path: Path) -> None:
    # Full mapping fixture (usage test above pins only the arg guard):
    # a GOLDDETL row follows its GOLDTL twin by address to the renamed
    # definition, a twinless row falls back to its unique symbol, a
    # LIBRARY row keeps its vendored file, and a row with neither twin
    # nor symbol nor existing path is UNMAPPED (new_file None, which
    # de_replay_rows then drops). Bug let through: swapping fallback
    # order (symbol before twin) or dropping UNMAPPED emitted rows
    # pointing at deleted paths with no test noticing.
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True, timeout=60)
    (tmp_path / "rebrew-project.toml").write_text(
        '[project]\nname = "fixture"\ndefault_target = "GildeGold_TL.exe"\n'
        '[targets."GildeGold_TL.exe"]\nmodule = "GOLDTL"\nformat = "pe"\narch = "x86_32"\n'
        'reversed_dir = "src"\nbinary = "original/GildeGold_TL.exe"\n'
        'inventory_file = "db/inventory.json"\n',
        encoding="utf-8",
    )
    (tmp_path / "db").mkdir()
    (tmp_path / "db/inventory.json").write_text("[]", encoding="utf-8")
    (tmp_path / "original").mkdir()
    (tmp_path / "original/GildeGold_TL.exe").write_bytes(b"x")
    (tmp_path / "src").mkdir()
    current = (
        "format = 3\n"
        '["GOLDTL.0x00401000"]\nfile = "src/new.c"\nname = "foo_new"\nsymbol = "_foo_new"\n'
        '["GOLDTL.0x00402000"]\nfile = "src/other.c"\nname = "bar"\nsymbol = "_bar"\n'
        '["GOLDTL.0x00406000"]\nfile = "src/sym.c"\nname = "sym_fn"\nsymbol = "_sym_fn"\n'
    )
    old = (
        "format = 3\n"
        '["GOLDTL.0x00401000"]\nfile = "src/old.c"\nname = "foo_old"\nsymbol = "_foo_old"\n'
        '["GOLDDETL.0x00403000"]\nfile = "src/old.c"\nname = "foo_old"\nsymbol = "_foo_old"\n'
        'kind = "FUNCTION"\n'
        '["GOLDDETL.0x00404000"]\nfile = "src/gone.c"\nname = "sym_fn"\nsymbol = "_sym_fn"\n'
        'kind = "FUNCTION"\n'
        '["GOLDDETL.0x00405000"]\nfile = "src/nothere.c"\nname = "lost_fn"\nsymbol = "_lost_fn"\n'
        'kind = "FUNCTION"\nsize = 0x20\n'
        '["GOLDDETL.0x00407000"]\nfile = "src/lib.c"\nname = "lib_fn"\nsymbol = "_lib_fn"\n'
        'kind = "LIBRARY"\n'
    )
    functions = tmp_path / "rebrew-functions.toml"
    functions.write_text(old, encoding="utf-8")
    subprocess.run(["git", "add", "-A"], cwd=tmp_path, check=True, timeout=60)
    subprocess.run(
        ["git", "-c", "user.email=t@t", "-c", "user.name=t", "commit", "-qm", "old"],
        cwd=tmp_path,
        check=True,
        timeout=60,
    )
    functions.write_text(current, encoding="utf-8")
    (tmp_path / "src/new.c").write_text("int foo_new(void){return 1;}\n", encoding="utf-8")
    (tmp_path / "src/lib.c").write_text("int lib_fn(void){return 1;}\n", encoding="utf-8")
    rows_out = tmp_path / "rows.json"
    names_out = tmp_path / "names.json"
    names_out.write_text("{}", encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(ROOT / "de_replay_map.py"), "HEAD", str(rows_out), str(names_out)],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert "'twin address'): 1" in result.stdout, result.stdout
    assert "'symbol'): 1" in result.stdout, result.stdout
    assert "'UNMAPPED'): 1" in result.stdout, result.stdout
    assert "'library'): 1" in result.stdout, result.stdout
    rows = {row["va"]: row for row in json.loads(rows_out.read_text(encoding="utf-8"))}
    assert rows[0x403000]["new_file"] == "src/new.c"
    assert rows[0x403000]["name"] == "foo_new"
    assert rows[0x403000]["symbol"] == "_foo_new"
    assert rows[0x404000]["new_file"] == "src/sym.c"
    assert rows[0x405000]["new_file"] is None
    assert rows[0x405000]["name"] == "lost_fn"
    assert rows[0x405000]["size"] == 0x20
    assert rows[0x407000]["new_file"] == "src/lib.c"
    assert rows[0x407000]["kind"] == "LIBRARY"
    # English rename map for de_port_edits: old twin name -> current name.
    assert json.loads(names_out.read_text(encoding="utf-8")) == {"foo_old": "foo_new"}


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
            "module": "GOLDDETL",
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
            "module": "GOLDDETL",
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
            "module": "GOLDDETL",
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
            "module": "GOLDDETL",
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


def test_replay_fixups_names_adds_only_new_renames(tmp_path: Path) -> None:
    # --names/--data-from pass: renames of data globals since REF seed the
    # name map via setdefault. Only usage (missing --data-from) was pinned;
    # the pass itself ran nowhere. Bugs let through: overwriting an
    # existing map entry (setdefault -> item assignment), counting
    # unchanged/deleted rows, or dropping the write entirely.
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True, timeout=60)
    (tmp_path / "src").mkdir()
    old_data = (
        '["GOLD.0x401000"]\nname = "old_name"\n'
        '["GOLD.0x402000"]\nname = "same_name"\n'
        '["GOLD.0x404000"]\nname = "gone_name"\n'
        '["GOLD.0x405000"]\nname = "fresh_old"\n'
    )
    new_data = (
        '["GOLD.0x401000"]\nname = "renamed_name"\n'
        '["GOLD.0x402000"]\nname = "same_name"\n'
        '["GOLD.0x403000"]\nname = "cur_only"\n'
        '["GOLD.0x405000"]\nname = "fresh_new"\n'
    )
    data_file = tmp_path / "rebrew-data.toml"
    data_file.write_text(old_data, encoding="utf-8")
    subprocess.run(["git", "add", "-A"], cwd=tmp_path, check=True, timeout=60)
    subprocess.run(
        ["git", "-c", "user.email=t@t", "-c", "user.name=t", "commit", "-qm", "old"],
        cwd=tmp_path,
        check=True,
        timeout=60,
    )
    data_file.write_text(new_data, encoding="utf-8")
    names_file = tmp_path / "names.json"
    names_file.write_text(
        json.dumps({"old_name": "preexisting", "other": "keep"}), encoding="utf-8"
    )
    result = subprocess.run(
        [
            sys.executable,
            str(ROOT / "de_replay_fixups.py"),
            "--names",
            str(names_file),
            "--data-from",
            "HEAD",
        ],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    # Two rows changed name; unchanged (same_name) and deleted
    # (gone_name) rows must not increment.
    assert "data renames 2" in result.stdout, result.stdout
    names = json.loads(names_file.read_text(encoding="utf-8"))
    # setdefault: pre-existing entries survive untouched (old_name counted
    # but not overwritten), the fresh rename is inserted, nothing else adds.
    assert names == {"old_name": "preexisting", "other": "keep", "fresh_old": "fresh_new"}, names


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
            "module": "GOLDDETL",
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
            "module": "GOLDDETL",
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
    anchored = "/* ADDRESS: GOLDDETL 0x00401000 */\nint __cdecl foo(void) { return 1; }\n"
    source.write_text(anchored, encoding="latin-1")
    rows = [
        {
            "module": "GOLDDETL",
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
    assert source.read_text(encoding="latin-1").count("ADDRESS: GOLDDETL 0x00401000") == 1


def test_replay_rows_missing_list_capped_at_ten(tmp_path: Path) -> None:
    # Script prints missing[:10] names but counts all missing. Pin count
    # line + exactly 10 names. Bug let through: cap removed drowns
    # operator in 100s of lines; cap [:0] hides every missing name.
    source = tmp_path / "src/game.c"
    source.parent.mkdir()
    source.write_text("int __cdecl foo(void) { return 1; }\n", encoding="latin-1")
    rows = [
        {
            "module": "GOLDDETL",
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

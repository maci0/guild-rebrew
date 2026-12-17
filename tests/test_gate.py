"""The project gate must fail on reported drift and on lint warnings."""

from __future__ import annotations

import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path
from typing import TYPE_CHECKING

import pytest

if TYPE_CHECKING:
    from _pytest.monkeypatch import MonkeyPatch

GATE = Path(__file__).resolve().parents[1] / "scripts/gate.sh"


def _adapter_run(index: int, path: Path, *args: str) -> subprocess.CompletedProcess[str]:
    blocks = re.findall(r"<<'PYEOF'\n(.*?)\nPYEOF", GATE.read_text(), re.DOTALL)
    assert len(blocks) == 2
    return subprocess.run(
        [sys.executable, "-c", blocks[index], str(path), *args],
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def _adapter(index: int, path: Path, *args: str) -> int:
    return _adapter_run(index, path, *args).returncode


@pytest.mark.parametrize(
    "failure",
    [
        None,
        "function",
        "baseline",
        "data",
        "file",
        "layout",
        "unchecked",
        "missing-check",
        "imports",
        "sections",
        "exports",
        "rsrc",
        "headers",
        "relocations-match",
        "relocations-added",
        "relocations-missing",
        "data-missing",
        "missing-whole",
        "missing-data",
        "missing-summary-members",
    ],
)
def test_verification_rejects_drift(tmp_path: Path, failure: str | None) -> None:
    summary = {"passed": 3, "total": 3, "failed": 0}
    data: dict[str, object] = {"matched": 1, "compared": 1, "mismatched": [], "missing": []}
    checks = {
        k: {"match": True}
        for k in ("file", "sections", "exports", "imports", "rsrc", "headers", "layout")
    }
    whole: dict[str, object] = {
        "match": True,
        **checks,
        "relocations": {"match": True, "missing": [], "added": []},
    }
    report: dict[str, object] = {
        "functions_checked": True,
        "summary": summary,
        "data": data,
        "whole_binary": whole,
    }
    if failure == "function":
        summary["failed"] = 1
    elif failure == "baseline":
        summary["passed"] = 1
    elif failure == "data":
        data["mismatched"] = ["drift"]
    elif failure == "file":
        checks["file"]["match"] = False
        whole["match"] = False
    elif failure == "layout":
        checks["layout"]["match"] = False
    elif failure == "unchecked":
        report["functions_checked"] = False
    elif failure == "missing-check":
        del report["functions_checked"]
    elif failure in ("imports", "sections", "exports", "rsrc", "headers"):
        # Per-check drift must fail even when the aggregate `match` stays True:
        # upstream can report a False sub-check without dropping the top flag.
        checks[failure]["match"] = False
    elif failure == "relocations-match":
        relocations = whole["relocations"]
        assert isinstance(relocations, dict)
        relocations["match"] = False
    elif failure == "relocations-added":
        relocations = whole["relocations"]
        assert isinstance(relocations, dict)
        relocations["added"] = ["drift"]
    elif failure == "relocations-missing":
        relocations = whole["relocations"]
        assert isinstance(relocations, dict)
        relocations["missing"] = ["drift"]
    elif failure == "data-missing":
        data["missing"] = ["drift"]
    elif failure == "missing-whole":
        del report["whole_binary"]
    elif failure == "missing-data":
        del report["data"]
    elif failure == "missing-summary-members":
        del summary["failed"]
    path = tmp_path / "report.json"
    path.write_text(json.dumps(report))
    result = _adapter_run(0, path, "2")
    assert result.returncode == (0 if failure is None else 1), result.stdout + result.stderr
    # A malformed report must be a clean rejection, not a traceback.
    assert "Traceback" not in result.stdout + result.stderr
    # Drift rejections must name the drifted field; "missing-summary-members"
    # (deleted summary["failed"]) in particular must not pass as a KeyError
    # traceback or a silent exit-1 from an unrelated check.
    if failure == "missing-summary-members":
        # Adapter reports `verification report incomplete: KeyError('failed')`.
        assert "incomplete" in result.stdout + result.stderr, result.stdout + result.stderr
        assert "KeyError('failed')" in result.stdout + result.stderr, result.stdout + result.stderr
    if failure == "missing-whole":
        assert "whole_binary" in result.stdout + result.stderr, result.stdout + result.stderr
    if failure == "missing-data":
        assert "data" in result.stdout + result.stderr, result.stdout + result.stderr


def test_verification_baseline_equality_passes_and_below_fails(tmp_path: Path) -> None:
    # Adapter gate is `passed >= baseline`: a strict `>` let through by
    # the drift matrix above (passed=3 vs baseline "2") rejects a report
    # that exactly meets the baseline. Pin both sides of the boundary.
    report: dict[str, object] = {
        "functions_checked": True,
        "summary": {"passed": 2, "total": 2, "failed": 0},
        "data": {"matched": 1, "compared": 1, "mismatched": [], "missing": []},
        "whole_binary": {
            "match": True,
            **{
                k: {"match": True}
                for k in ("file", "sections", "exports", "imports", "rsrc", "headers", "layout")
            },
            "relocations": {"match": True, "missing": [], "added": []},
        },
    }
    path = tmp_path / "report.json"
    path.write_text(json.dumps(report))
    assert _adapter_run(0, path, "2").returncode == 0
    assert _adapter_run(0, path, "3").returncode == 1


@pytest.mark.parametrize(
    ("sections", "imports", "expected"),
    [
        ([{"name": ".text", "virtual_size": 0x22846}], 100, 0),
        ([{"name": ".text", "virtual_size": 0x22846}], 99, 1),
        ([{"name": ".text", "virtual_size": 0x22847}], 100, 1),
        (
            [{"name": ".text", "virtual_size": 0x22846}, {"name": ".text", "virtual_size": 1}],
            100,
            1,
        ),
        ([{"name": ".data", "virtual_size": 0x100}], 100, 1),
    ],
)
def test_pe_geometry_adapter_pins_size_and_imports(
    tmp_path: Path, sections: list[dict[str, object]], imports: int, expected: int
) -> None:
    # Second heredoc adapter (objective PE geometry): gate harness covers
    # only imports=99 via its fake. A typo'd 0x22846 constant, or a
    # `<=`/membership weakening, passed until now -- pin size, imports,
    # and both list-shape edges (duplicate .text, no .text) directly.
    path = tmp_path / "pe.json"
    path.write_text(json.dumps({"sections": sections, "counts": {"imports": imports}}))
    result = _adapter_run(1, path)
    assert result.returncode == expected, result.stdout + result.stderr


@pytest.mark.parametrize("payload", ["{not json", "[]", "null", '"text"'])
def test_pe_geometry_adapter_rejects_unreadable_report(tmp_path: Path, payload: str) -> None:
    path = tmp_path / "pe.json"
    path.write_text(payload)
    result = _adapter_run(1, path)
    assert result.returncode == 1, result.stdout
    assert "PE report unreadable" in result.stdout, result.stdout + result.stderr
    assert "Traceback" not in result.stdout + result.stderr

    absent = _adapter_run(1, tmp_path / "absent.json")
    assert absent.returncode == 1, absent.stdout
    assert "PE report unreadable" in absent.stdout, absent.stdout
    assert "Traceback" not in absent.stdout + absent.stderr


@pytest.mark.parametrize(
    ("payload", "needle"),
    [
        ("{not json", "verification report unreadable:"),
        ("", "verification report unreadable:"),
        ("[]", "verification report incomplete:"),
        ("null", "verification report incomplete:"),
        ('"text"', "verification report incomplete:"),
    ],
)
def test_verification_rejects_unreadable_report(tmp_path: Path, payload: str, needle: str) -> None:
    # rc==1 + no-Traceback alone passed if the two failure branches
    # swapped (unreadable vs incomplete) or the message was dropped:
    # malformed JSON must name "unreadable", valid-JSON-wrong-shape must
    # name "incomplete" with the offending payload repr.
    path = tmp_path / "report.json"
    path.write_text(payload)
    result = _adapter_run(0, path, "2")
    assert result.returncode == 1, result.stdout
    assert needle in result.stdout, result.stdout
    # The wrong branch's needle must not appear alongside.
    other = "verification report incomplete:" if "unreadable" in needle else "unreadable:"
    assert other not in result.stdout, result.stdout
    assert "Traceback" not in result.stdout + result.stderr

    absent = _adapter_run(0, tmp_path / "absent.json", "2")
    assert absent.returncode == 1, absent.stdout
    assert "verification report unreadable:" in absent.stdout, absent.stdout
    assert "Traceback" not in absent.stdout + absent.stderr


@pytest.mark.parametrize("wrong_server_pin", [None, "flags.make", "build.make", "link.txt"])
def test_toolchain_pins_are_scoped_to_the_generated_server(
    tmp_path: Path, wrong_server_pin: str | None
) -> None:
    (tmp_path / "CMakeLists.txt").write_text("/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp\n")
    rules = tmp_path / "build/CMakeFiles/server_dll.dir"
    rules.mkdir(parents=True)
    for name in ("flags.make", "build.make", "link.txt"):
        profile = "msvc-6.0-sp5-pp" if name == wrong_server_pin else "msvc-6.0-sp5"
        (rules / name).write_text(f"/REBREW_TOOLCHAIN:{profile}\n")
    block = GATE.read_text().split('echo "== per-file toolchain pins"\n', 1)[1]
    block = block.split('echo "== deliverable vs reference, byte for byte"', 1)[0]
    result = subprocess.run(
        [
            "bash",
            "-c",
            'rc=0\nrebrew() { echo \'{"codegen":"plain"}\'; }\n' + block + '\nexit "$rc"',
        ],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == (0 if wrong_server_pin is None else 1), result.stdout
    # Attribution: a bare rc!=1 also passed if the block died on the
    # missing-pin-input path or a syntax error instead of rejecting the
    # wrong-family pin. Bug let through: flipping the family test to
    # accept *-pp pins (or dropping the pin loop) still exits 1 here
    # when the loop's `rc=1` is reached for the wrong reason.
    if wrong_server_pin is None:
        assert "pin:" in result.stdout, result.stdout
    else:
        assert "pin on the server target" in result.stdout, result.stdout


@pytest.mark.parametrize("missing", ["flags.make", "build.make", "link.txt"])
def test_pin_check_rejects_missing_generated_input(tmp_path: Path, missing: str) -> None:
    rules = tmp_path / "build/CMakeFiles/server_dll.dir"
    rules.mkdir(parents=True)
    for name in ("flags.make", "build.make", "link.txt"):
        if name != missing:
            (rules / name).write_text("")
    block = GATE.read_text().split('echo "== per-file toolchain pins"\n', 1)[1]
    block = block.split('echo "== deliverable vs reference, byte for byte"', 1)[0]
    result = subprocess.run(
        ["bash", "-c", "set -uo pipefail\nrc=0\n" + block + '\nexit "$rc"'],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 1, result.stdout + result.stderr
    assert "no per-file toolchain pins" not in result.stdout
    # Attribution: rc==1 alone passed if the block exited on any other
    # error (e.g. grep failing on the missing file under pipefail).
    # Bug let through: removing the missing-input guard but keeping a
    # failing grep still exits 1 without naming the missing file.
    assert missing in result.stdout, result.stdout


def test_pin_check_rejects_unreadable_codegen(tmp_path: Path) -> None:
    rules = tmp_path / "build/CMakeFiles/server_dll.dir"
    rules.mkdir(parents=True)
    for name in ("flags.make", "build.make", "link.txt"):
        (rules / name).write_text("")
    (rules / "flags.make").write_text("/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp\n")
    block = GATE.read_text().split('echo "== per-file toolchain pins"\n', 1)[1]
    block = block.split('echo "== deliverable vs reference, byte for byte"', 1)[0]
    result = subprocess.run(
        [
            "bash",
            "-c",
            'rc=0\nrebrew() { echo "not json"; }\n' + block + '\nexit "$rc"',
        ],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert result.returncode == 1, result.stdout + result.stderr
    assert "cannot determine server code generator" in result.stdout


def test_gate_shell_syntax_checks_both_scripts() -> None:
    text = GATE.read_text()
    assert "for sh in scripts/gate.sh .githooks/pre-push" in text
    assert 'bash -n "$sh"' in text
    assert "bash -n scripts/gate.sh .githooks/pre-push" not in text


@pytest.mark.parametrize(
    "failure",
    [
        None,
        "build",
        "lint",
        "pythonlint",
        "cmakelint",
        "verify-command",
        "verify-report",
        "pin-input",
        "wine",
        "wine-disabled",
        "geometry",
        "python-analysis",
        "toolchain",
    ],
)
def test_gate_entry_point_propagates_failures(
    tmp_path: Path, monkeypatch: MonkeyPatch, failure: str | None
) -> None:
    scripts = tmp_path / "scripts"
    scripts.mkdir()
    shutil.copyfile(GATE, scripts / "gate.sh")
    hooks = tmp_path / ".githooks"
    hooks.mkdir()
    (hooks / "pre-push").write_text("#!/bin/sh\nexit 0\n")
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "fixture"\n')
    # gate.sh runs cmake-lint with --config-files=.cmake-format.json; the
    # fixture tree needs the config file present or the real uvx fails.
    (tmp_path / ".cmake-format.json").write_text('{"format": {}, "lint": {}}')
    reference = tmp_path / "original/Server/server.dll"
    reference.parent.mkdir(parents=True)
    reference.write_bytes(b"fixture raw image")
    rules = tmp_path / "build/CMakeFiles/server_dll.dir"
    rules.mkdir(parents=True)
    for name in ("flags.make", "build.make", "link.txt"):
        if failure != "pin-input" or name != "flags.make":
            (rules / name).write_text("")
    reports = tmp_path / "reports"
    reports.mkdir()
    (reports / "lint.json").write_text(
        json.dumps(
            {
                "passed": 3,
                "errors": 0,
                "warnings": int(failure == "lint"),
            }
        )
    )
    (reports / "pe.json").write_text(
        json.dumps(
            {
                "sections": [{"name": ".text", "virtual_size": 0x22846}],
                "counts": {"imports": 99 if failure == "geometry" else 100},
            }
        )
    )
    (reports / "verify.json").write_text(
        json.dumps(
            {
                "functions_checked": True,
                "summary": {"passed": 316, "total": 316, "failed": int(failure == "verify-report")},
                "data": {"matched": 1, "compared": 1, "mismatched": [], "missing": []},
                "whole_binary": {
                    "match": True,
                    **{
                        name: {"match": True}
                        for name in (
                            "file",
                            "sections",
                            "exports",
                            "imports",
                            "rsrc",
                            "headers",
                            "layout",
                        )
                    },
                    "relocations": {"match": True, "missing": [], "added": []},
                },
            }
        )
    )
    commands = tmp_path / "bin"
    commands.mkdir()
    for name, body in {
        "rebrew": """case "$1 $2" in
'build check') exit 0 ;;
'build wine-load') test "$3 $4 $5" = 'build/server.dll Init Exit' && test "$FAIL_STAGE" != wine ;;
'lint --warnings-as-errors') cat reports/lint.json; test "$FAIL_STAGE" != lint ;;
'binary pe') cat reports/pe.json ;;
'verify --no-cache') cat reports/verify.json; test "$FAIL_STAGE" != verify-command ;;
'toolchain detect') echo '{"codegen":"plain","aligned":true}' ;;
'toolchain status') if test "$FAIL_STAGE" = toolchain; then
    echo '{"image_pulled":false}'; else echo '{"image_pulled":true}'; fi ;;
*) exit 99 ;;
esac""",
        # Recreate equal bytes even on failure, so cmp cannot hide a lost build status.
        "cmake": 'cp original/Server/server.dll build/server.dll\ntest "$FAIL_STAGE" != build',
        "shellcheck": "exit 0",
        # gate.sh runs pinned cmake-lint via uvx; fake it so the fixture
        # tree needs no cmakelang cache. Fails only on the cmakelint stage.
        "uvx": 'test "$5" = "cmakelang==0.6.13" || exit 99\ntest "$FAIL_STAGE" != cmakelint',
        # Gate resolves pinned rebrew via `uv run --no-sync --frozen rebrew` and dev tools
        # via `uv run --no-sync --frozen --extra dev <tool>`; forward both to fakes. The
        # `uv run --no-sync --frozen python <script> args` form (c89 hygiene,
        # gate configs) exits 0.
        "uv": 'if test "$1 $2 $3 $4" = "run --no-sync --frozen rebrew"; then shift 4; exec rebrew "$@"; fi\n'
        'if test "$1 $2 $3 $4" = "run --no-sync --frozen python"; then exit 0; fi\n'
        'test "$1 $2 $3 $4 $5" = "run --no-sync --frozen --extra dev" || exit 99\n'
        "shift 5\n"
        'if test "$FAIL_STAGE" = pythonlint; then exit 1; fi\n'
        'if test "$FAIL_STAGE" = python-analysis; then test "$1" != ruff; exit $?; fi\n'
        "exit 0",
    }.items():
        command = commands / name
        command.write_text("#!/bin/bash\n" + body + "\n")
        command.chmod(0o755)
    # Gate calls bare `python3`; pin it to this interpreter so an unrelated
    # system python3 on PATH cannot silently change the adapter semantics.
    (commands / "python3").symlink_to(sys.executable)
    monkeypatch.setenv("PATH", str(commands) + os.pathsep + os.environ["PATH"])
    monkeypatch.setenv("REBREW_RUNNER", "wine")
    wine_disabled = failure == "wine-disabled"
    if wine_disabled:
        (tmp_path / "build/CMakeCache.txt").write_text("REBREW_PE_RUNNER:STRING=wibo\n")
    monkeypatch.setenv("FAIL_STAGE", "wine" if wine_disabled else failure or "")
    monkeypatch.setenv("BASELINE", "316")
    # Pin the entry point to the fakes: gate.sh prefers `uv run ... rebrew`
    # when uv is on PATH and pyproject.toml exists, else .venv/bin/rebrew,
    # else a fail-closed stub (never PATH). Which branch runs must not depend on the host layout (a
    # missing .venv or a REBREW_BIN leaked from the caller silently swaps
    # the fake dispatch for a real rebrew); REBREW_BIN is gate.sh's own
    # documented test override.
    monkeypatch.setenv("REBREW_BIN", str(commands / "rebrew"))
    monkeypatch.setenv("REBREW_EXECUTABLE", str(commands / "rebrew"))
    result = subprocess.run(
        ["bash", str(scripts / "gate.sh")],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        timeout=60,
        check=False,
    )
    passed = failure is None or wine_disabled
    assert result.returncode == (0 if passed else 1), result.stdout + result.stderr
    # The toolchain-missing abort exits before verify runs, so it writes
    # no verify report; every other case reaches verify.
    if failure == "toolchain":
        assert not (tmp_path / ".scratch/gate-verify.json").exists()
    else:
        assert (tmp_path / ".scratch/gate-verify.json").is_file()
    assert ("GATE: pass" if passed else "GATE: FAIL") in result.stdout
    assert "[timing]" in result.stdout
    # Exactly one total per run: a FAIL exit must not print `total:` and
    # then have the EXIT trap append an `aborted` total for the same run.
    assert result.stdout.count("[timing] total:") == 1, result.stdout
    assert "[timing] gate aborted" not in result.stdout, result.stdout
    timings_log = (tmp_path / ".scratch/gate-timings.log").read_text()
    assert timings_log.count("[timing] total:") == 1, timings_log
    assert "[timing] gate aborted" not in timings_log, timings_log
    # Kept timing lines carry the build mode: a gate run timed in any
    # other mode must not read beside Release-parallel runs as the same
    # measurement.
    assert "mode=Release-parallel" in timings_log, timings_log
    assert "mode=Release-parallel" in result.stdout, result.stdout
    # Attribution: rc==1 alone passed if gate.sh dropped the cmake-lint
    # block's rc=1 -- the fake uvx fails, gate prints REGRESSION, but
    # without rc=1 it still exits 0. Bug let through: removing rc=1 after
    # the cmake-lint failure (or || true on the uvx line) leaves every
    # sibling case green while a broken CMake file merges through gate.
    # Attribution per failure stage: rc==1 in every parametrized case
    # also passed if an earlier, unrelated stage failed first (e.g.
    # the wine fake exits 1, but a dropped build step would fail the
    # case on "cmake --build failed" while wine never ran). Each stage
    # must name its own REGRESSION and not a sibling's.
    _stage_markers = {
        "build": "REGRESSION: cmake --build" + " failed",
        "lint": "REGRESSION: lint errors or warnings",
        "pythonlint": "REGRESSION: ruff failed",
        "cmakelint": "REGRESSION: cmake-lint failed",
        "verify-command": "REGRESSION: upstream verification failed",
        "verify-report": "REGRESSION: verification report does not meet project criteria",
        "pin-input": "REGRESSION: missing or unreadable pin input",
        "wine": "REGRESSION: wine load check failed",
        "geometry": "OBJECTIVE NOT MET: expected .text VirtualSize 0x22846 and 100 imports",
        "python-analysis": "REGRESSION: ruff failed",
        "toolchain": "REGRESSION: toolchain image missing",
    }
    if wine_disabled:
        assert "configured runner is wibo" in result.stdout
        assert not (tmp_path / ".scratch/gate-wine.log").exists()
    elif failure is not None:
        assert _stage_markers[failure] in result.stdout, (failure, result.stdout)
    if failure == "cmakelint":
        assert "REGRESSION: ruff failed" not in result.stdout, result.stdout
    if failure == "pythonlint":
        assert "REGRESSION: cmake-lint failed" not in result.stdout, result.stdout


def test_gate_fails_when_build_tree_unconfigured(tmp_path: Path) -> None:
    # A missing flags.make must fail, not pass: the integrity check that
    # guards hand-edited build.make cannot run on an unconfigured tree.
    scripts = tmp_path / "scripts"
    scripts.mkdir(parents=True)
    shutil.copyfile(GATE, scripts / "gate.sh")
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "fixture"\n')
    reference = tmp_path / "original/Server/server.dll"
    reference.parent.mkdir(parents=True)
    reference.write_bytes(b"fixture raw image")
    commands = tmp_path / "bin"
    commands.mkdir()
    for name, body in {
        "rebrew": "exit 0",
        "uv": 'test "$1 $2 $3 $4" = "run --no-sync --frozen rebrew" && shift 4 && exec rebrew "$@"\n'
        'test "$1 $2 $3 $4" = "run --no-sync --frozen python" && exit 0\n'
        'test "$1 $2 $3 $4 $5" = "run --no-sync --frozen --extra dev" && exit 0\n'
        "exit 99",
        "cmake": "exit 0",
        "python3": "exit 0",
    }.items():
        command = commands / name
        command.write_text("#!/bin/bash\n" + body + "\n")
        command.chmod(0o755)
    monkeypatch_env = os.environ.copy()
    monkeypatch_env["PATH"] = str(commands) + os.pathsep + monkeypatch_env["PATH"]
    monkeypatch_env["REBREW_BIN"] = str(commands / "rebrew")
    monkeypatch_env["REBREW_EXECUTABLE"] = str(commands / "rebrew")
    result = subprocess.run(
        ["bash", str(scripts / "gate.sh")],
        cwd=tmp_path,
        capture_output=True,
        text=True,
        timeout=60,
        check=False,
        env=monkeypatch_env,
    )
    assert result.returncode == 1, result.stdout + result.stderr
    assert "build tree not configured" in result.stdout
    assert "REGRESSION: build tree not configured" in result.stdout
    # Attribution: the fake dispatch must reach the build-tree check,
    # not die at the first rebrew call (exit 99 in the uv fake).
    assert "== build-tree integrity" in result.stdout
    assert "== rebrew lint" in result.stdout
    assert "GATE: FAIL" in result.stdout
    assert "[timing]" in result.stdout
    assert result.stdout.count("[timing] total:") == 1, result.stdout
    assert "[timing] gate aborted" not in result.stdout, result.stdout
    assert "mode=Release-parallel" in result.stdout, result.stdout


def test_gate_preflight_names_missing_reference() -> None:
    # A fresh clone has no original/; gate.sh must fail fast naming the
    # missing reference and remedy instead of burning minutes in
    # rebrew-lint "target binary not found" noise first.
    text = GATE.read_text(encoding="utf-8")
    assert "reference binary missing: original/Server/server.dll" in text
    assert "docs/build.md#reference-inputs" in text
    assert text.index("== reference inputs") < text.index("== build-tree integrity")


def test_gate_runs_gate_configs_check() -> None:
    text = GATE.read_text()
    assert "scripts/check_gate_configs.py" in text
    assert "gate configs check failed" in text
    # Kept timings need a per-run boundary or successive runs' step
    # lines merge into one apparent run.
    assert "[timing] gate run start" in text
    # A skipped step must leave a timed skip line in the kept log, or a
    # run that skipped d3dx8/toolchain reads beside a full run with no
    # mark that its total covered less.
    assert 'echo "[timing] skipped $1:' in text
    # A fully skipped step must not also log a phantom completion line:
    # step_skip resets the clock, so step_done after it claimed a 0s run
    # beside the skipped line and the step history read as always-run.
    assert 'step_done "d3dx8 lib-match"' not in text
    assert 'step_done_if_ran "d3dx8 lib-match"' in text
    assert 'step_done "python lint"' not in text
    assert 'step_done_if_ran "python lint"' in text
    # Same phantom inside python lint: step_skip for a missing shellcheck
    # or uvx resets the sub clock, and an unconditional step_sub then
    # logged ~0s for a check that never ran.
    assert 'step_sub "python lint/bash-n+shellcheck" "$sub_started"; sub_started' not in text
    assert 'step_sub "python lint/cmake-lint" "$sub_started"\nelse' not in text
    # Python-lint sub-checks need kept sub-timings: one opaque step total
    # cannot name which of ruff/black/ty/shell/c89/gate-configs/
    # cmake-lint grew. Sub-lines must not reset the parent step start.
    assert "step_sub() {" in text
    for sub in (
        "ruff",
        "black",
        "ty",
        "bash-n+shellcheck",
        "c89-hygiene",
        "gate-configs",
        "cmake-lint",
    ):
        assert f'step_sub "python lint/{sub}"' in text, sub


def test_gate_lib_matches_both_d3dx8_clients() -> None:
    text = GATE.read_text()
    # Both clients that select d3dx8.lib in rebrew-project.toml are screened;
    # Gold (no D3DX8 external lib) and the servers are not.
    assert '"Europa1400Gold_TL.exe:GOLDTL"' in text
    assert '"GildeGold_TL.exe:GOLDDETL"' in text
    assert text.count("rebrew library match --lib references/dxsdk8/lib/d3dx8.lib") == 1

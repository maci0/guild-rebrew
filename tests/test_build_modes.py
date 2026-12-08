"""Build modes must not mix silently, and every test must be collected."""

import ast
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def test_unconfigured_build_defaults_to_release() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert 'set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)' in text
    assert "NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES" in text


def _cmake_build_lines(text: str) -> list[str]:
    # Join backslash continuations first: a build split across lines must
    # still be checked, and a `--config` on the continuation counts.
    joined = text.replace("\\\n", " ")
    return [line for line in joined.splitlines() if re.search(r"\bcmake\b.*--build\s+", line)]


def test_gate_builds_shipped_mode_explicitly() -> None:
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    # Anchor at line start (after indent): echo lines quoting the command
    # are messages, not invocations.
    build_lines = [line for line in _cmake_build_lines(gate) if line.lstrip().startswith("cmake")]
    assert build_lines
    assert all("--config Release" in line for line in build_lines)


def test_documented_builds_name_shipped_mode() -> None:
    # A bare `cmake --build <tree>` takes the generator default. Single-config
    # trees configured Release honor it; a multi-config or reconfigured tree
    # silently builds Debug unless the command names Release, as gate.sh does.
    for rel in ("docs/build.md", "stubs/README.md"):
        lines = _cmake_build_lines((ROOT / rel).read_text(encoding="utf-8"))
        build_lines = [line for line in lines if "cmake --build" in line or "cmake -" in line]
        build_lines = [line for line in build_lines if "--build" in line]
        assert build_lines, rel
        assert all("--config Release" in line for line in build_lines), (rel, build_lines)


def _custom_target_body(text: str, target: str) -> str:
    start_match = re.search(rf"\badd_custom_target\(\s*{re.escape(target)}\b", text)
    assert start_match, target
    depth = 0
    for index in range(start_match.end(), len(text)):
        if text[index] == "(":
            depth += 1
        elif text[index] == ")":
            if depth == 0:
                return text[start_match.end() : index]
            depth -= 1
    raise AssertionError(f"unterminated add_custom_target({target}")


def test_verify_and_format_targets_stay_off_default_build() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    for target in ("clang-format", "final"):
        # Balanced-paren scan: the old non-greedy regex stopped at the first
        # `)\n` -- e.g. inside `add_custom_target(final COMMAND ...)` the
        # `verify ...` args contain no paren, but any parenthesised arg
        # would truncate the body and could hide a missing EXCLUDE_FROM_ALL
        # (or credit one belonging to a later target).
        assert "EXCLUDE_FROM_ALL" in _custom_target_body(text, target), target


def test_debug_mode_refused_in_every_generator_shape() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    # Single-config: CMAKE_BUILD_TYPE=Debug must be refused.
    assert 'CMAKE_BUILD_TYPE STREQUAL "Debug"' in text
    # Multi-config: CMAKE_BUILD_TYPE is empty; the refusal must test the
    # CMAKE_CONFIGURATION_TYPES list. The old literal "$<CONFIG>" comparison
    # is a generator expression -- always false at configure time.
    assert "CMAKE_CONFIGURATION_TYPES" in text
    assert '"$<CONFIG>" STREQUAL "Debug"' not in text
    assert 'list(FIND CMAKE_CONFIGURATION_TYPES "Debug"' in text


def test_every_declared_test_is_collected() -> None:
    result = subprocess.run(
        [sys.executable, "-m", "pytest", "--collect-only", "-q", "tests"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        timeout=120,
        check=False,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    collected: set[tuple[str, str]] = set()
    for line in result.stdout.splitlines():
        line = line.strip()
        if "::" not in line:
            continue
        file_part, _, node = line.partition("::")
        # Class-qualified ids (Class::test_x) collect the same test_x method.
        collected.add((file_part.strip(), node.strip().split("::")[-1].split("[", 1)[0]))
    declared: set[tuple[str, str]] = set()
    for test_path in (ROOT / "tests").glob("test_*.py"):
        rel = test_path.relative_to(ROOT).as_posix()
        module_tree = ast.parse(test_path.read_text(encoding="utf-8"), filename=str(test_path))
        for ast_node in ast.walk(module_tree):
            if isinstance(
                ast_node, ast.FunctionDef | ast.AsyncFunctionDef
            ) and ast_node.name.startswith("test_"):
                declared.add((rel, ast_node.name))
    # A file-level match proves only that one test in the file ran. A second
    # test_ function, a class method pyproject filters, or a duplicate name
    # shadowed by a later definition collects nowhere while the old check
    # still passed; compare every declared test name.
    missing = sorted(f"{label}::{name}" for label, name in declared - collected)
    assert not missing, f"declared tests collected nowhere: {missing}"


def test_make_lint_propagates_cmake_lint_failure(tmp_path: Path) -> None:
    # `A && B || echo` would print "not found" and exit 0 when B fails;
    # the recipe must dispatch explicitly and exit nonzero instead.
    fake = tmp_path / "pre-commit"
    fake.write_text("#!/bin/sh\nexit 7\n", encoding="utf-8")
    fake.chmod(0o755)
    env = dict(os.environ)
    env["PATH"] = f"{tmp_path}{os.pathsep}{env['PATH']}"
    result = subprocess.run(
        ["make", "lint"], cwd=ROOT, capture_output=True, text=True, env=env, check=False
    )
    assert result.returncode != 0
    assert "skipping cmake-lint" not in result.stdout + result.stderr


def test_hermetic_env_is_pinned_in_entry_points() -> None:
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "export LC_ALL := C" in makefile
    assert "export TZ := UTC" in makefile
    assert "export PYTHONHASHSEED := 0" in makefile
    for path in ("scripts/gate.sh", ".githooks/pre-push"):
        text = (ROOT / path).read_text(encoding="utf-8")
        assert "LC_ALL=C TZ=UTC PYTHONHASHSEED=0" in text, path
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert 'set(ENV{LC_ALL} "C")' in cmake
    assert 'set(ENV{TZ} "UTC")' in cmake
    assert 'set(ENV{PYTHONHASHSEED} "0")' in cmake
    assert "list(SORT rebrew_sources)" in cmake


def test_every_uv_run_in_gates_is_frozen_and_nosync() -> None:
    # `uv run` without --no-sync may silently resync .venv to a drifted
    # manifest; every gate/hook entry point must pin --no-sync --frozen.
    offenders: list[str] = []
    for path in (
        ROOT / "Makefile",
        ROOT / "scripts/gate.sh",
        ROOT / ".githooks/pre-push",
        ROOT / ".pre-commit-config.yaml",
    ):
        for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
            stripped = line.strip()
            if "uv run" in stripped and "--frozen" in stripped and "--no-sync" not in stripped:
                if stripped.startswith("#"):
                    continue
                offenders.append(f"{path.name}:{line_number}: {stripped}")
    assert not offenders


def test_dev_extras_are_exactly_pinned() -> None:
    # Floating `>=` in pyproject silently permits `uv lock` to drift the
    # dev toolchain; the lockfile must be reproducible from the manifest.
    import tomllib

    pyproject = tomllib.loads((ROOT / "pyproject.toml").read_text(encoding="utf-8"))
    dev = pyproject["project"]["optional-dependencies"]["dev"]
    assert dev
    assert all("==" in req for req in dev), dev


def test_pytest_keeps_every_duration() -> None:
    text = (ROOT / "pyproject.toml").read_text(encoding="utf-8")
    assert 'addopts = "--durations=0"' in text

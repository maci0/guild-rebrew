"""Build modes must not mix silently, and every test file must be collected."""

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def test_unconfigured_build_defaults_to_release() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert 'set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)' in text
    assert "NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES" in text


def test_gate_builds_shipped_mode_explicitly() -> None:
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    build_lines = [line for line in gate.splitlines() if "cmake --build build" in line]
    assert build_lines
    assert all("--config Release" in line for line in build_lines)


def test_verify_and_format_targets_stay_off_default_build() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    for target in ("clang-format", "final"):
        match = re.search(rf"add_custom_target\({target}\b(.*?)(?:\)\n|$)", text, re.S)
        assert match, target
        assert "EXCLUDE_FROM_ALL" in match.group(1), target


def test_every_test_file_is_collected() -> None:
    result = subprocess.run(
        [sys.executable, "-m", "pytest", "--collect-only", "-q", "tests"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        timeout=120,
        check=False,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    collected = {
        line.split("::", 1)[0].strip() for line in result.stdout.splitlines() if "::" in line
    }
    declared = {path.relative_to(ROOT).as_posix() for path in (ROOT / "tests").glob("test_*.py")}
    missing = sorted(declared - collected)
    assert not missing, f"test files collected nowhere: {missing}"

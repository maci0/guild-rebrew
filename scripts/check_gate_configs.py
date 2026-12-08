"""Validate gate-read config files that no linter hook selects by path.

The tool hooks run only on the files they lint (``.c``, ``.py``, CMake
lists), so a commit touching only ``.clang-format``, ``.clang-tidy``,
``.cmake-format.json``, ``pyproject.toml``, a managed TOML store, the
Makefile, or a gate shell script ran no check at all. This hook is
selected by those paths (see ``.pre-commit-config.yaml``) and validates
that each still parses for the tool that reads it; a missing tool or an
unreadable file fails closed instead of passing silently. With file
arguments (how the hook runs) only those files are validated -- parsing
the 35 MB managed store on an unrelated config commit wastes seconds;
with none, every gate-read config is validated.

Usage:
    uv run --frozen python scripts/check_gate_configs.py [--root DIR] [PATHS...]
"""

from __future__ import annotations

import argparse
import json
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

SHELL_SCRIPTS = ("scripts/gate.sh", ".githooks/pre-push")
TOML_GLOBS = ("rebrew-*.toml", "rebrew-*.d/*.toml")


def _run(
    args: list[str], stdin: str = "", cwd: Path | None = None
) -> subprocess.CompletedProcess[str]:
    return subprocess.run(args, input=stdin, capture_output=True, text=True, check=False, cwd=cwd)


def _check_clang_format(root: Path) -> list[str]:
    tool = shutil.which("clang-format")
    if tool is None:
        return ["clang-format not found -- gate config .clang-format not validated"]
    res = _run([tool, "--style=file", "--assume-filename=src/x.c", "--dump-config"], cwd=root)
    if res.returncode != 0:
        return [f".clang-format rejected by clang-format: {res.stderr.strip()[:200]}"]
    return []


def _check_clang_tidy(root: Path) -> list[str]:
    tool = shutil.which("clang-tidy")
    if tool is None:
        return ["clang-tidy not found -- gate config .clang-tidy not validated"]
    config = (root / ".clang-tidy").read_text(encoding="utf-8", errors="replace")
    named = [
        name
        for line in config.splitlines()
        if line.strip().startswith("-")
        for name in [line.strip().lstrip("-").strip().rstrip(",")]
        if name and "*" not in name
    ]
    # A probe TU is needed; --list-checks still parses the config file.
    # The shallowest .c keeps the probe cheap (deep TUs pull long include
    # chains clang-tidy must still parse to reach --list-checks output).
    probes = sorted((root / "src").rglob("*.c"), key=lambda p: (len(p.parts), str(p)))
    probe = probes[0] if probes else None
    if probe is None:
        return [".clang-tidy not validated -- no .c file under src/ to probe with"]
    res = _run(
        [tool, f"--config-file={root / '.clang-tidy'}", "--list-checks", str(probe)], cwd=root
    )
    if res.returncode != 0:
        return [f".clang-tidy rejected by clang-tidy: {res.stderr.strip()[:200]}"]
    missing = [name for name in named if name and name not in res.stdout]
    return [f".clang-tidy names check(s) clang-tidy did not enable: {missing}"] if missing else []


def _check_toml(path: Path) -> list[str]:
    try:
        tomllib.loads(path.read_text(encoding="utf-8", errors="replace"))
    except (OSError, tomllib.TOMLDecodeError) as exc:
        return [f"{path.name} unreadable as TOML: {exc}"]
    return []


OWN_SCRIPT = "scripts/check_gate_configs.py"


def validate(root: Path, paths: list[str] | None = None) -> list[str]:
    """Return one message per broken gate-read config; empty means all parse.

    ``paths=None`` validates every gate-read config; otherwise only the
    given repo-relative paths (the hook passes the staged matches). The
    validator's own path always validates everything: one edit to this
    file can narrow or skip any check, so it must never validate only
    itself. A wanted path that does not exist fails closed instead of
    being globbed away.
    """
    wanted: set[str] | None = set(paths) if paths else None
    if wanted is not None and OWN_SCRIPT in wanted:
        wanted = None

    def _wanted(rel: str) -> bool:
        return wanted is None or rel in wanted

    errors: list[str] = []
    if _wanted(".clang-format"):
        errors += _check_clang_format(root)
    if _wanted(".clang-tidy"):
        errors += _check_clang_tidy(root)
    if _wanted(".cmake-format.json"):
        try:
            cmake_cfg = json.loads((root / ".cmake-format.json").read_text(encoding="utf-8"))
        except (OSError, ValueError) as exc:
            errors.append(f".cmake-format.json unreadable as JSON: {exc}")
        else:
            if not isinstance(cmake_cfg, dict):
                errors.append(".cmake-format.json must be a JSON object")
    if _wanted("pyproject.toml"):
        errors += _check_toml(root / "pyproject.toml")
    if _wanted("uv.lock"):
        errors += _check_toml(root / "uv.lock")
    if _wanted("Makefile"):
        make = shutil.which("make")
        if make is None:
            errors.append("make not found -- Makefile not validated")
        elif _run([make, "-n", "lint"], stdin="", cwd=root).returncode != 0:
            errors.append("Makefile rejected by `make -n lint` (syntax error?)")
    for pattern in TOML_GLOBS:
        for path in sorted(root.glob(pattern)):
            rel = path.relative_to(root).as_posix()
            if _wanted(rel):
                errors += _check_toml(path)
    if wanted is not None:
        for rel in sorted(wanted):
            if not (root / rel).exists():
                errors.append(f"{rel} wanted but missing -- not validated")
    # .pre-commit-config.yaml itself is parsed by pre-commit before any
    # hook runs; an unreadable one blocks the commit there, fail-closed.
    bash = shutil.which("bash")
    for rel in SHELL_SCRIPTS:
        if not _wanted(rel):
            continue
        target = root / rel
        if not target.is_file():
            errors.append(f"{rel} missing -- gate shell script not found")
        elif bash is None:
            errors.append("bash not found -- gate shell scripts not syntax-checked")
        elif _run([bash, "-n", str(target)]).returncode != 0:
            errors.append(f"{rel} fails `bash -n`")
    return errors


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path.cwd())
    parser.add_argument("paths", nargs="*", help="Only validate these repo-relative paths.")
    args = parser.parse_args(argv)
    errors = validate(args.root, args.paths or None)
    for error in errors:
        print(f"REGRESSION: {error}")
    if not errors:
        print(
            "gate configs parse (.clang-format/.clang-tidy/.cmake-format.json/"
            "pyproject/Makefile/TOML stores/.pre-commit-config.yaml/shell scripts)"
        )
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())

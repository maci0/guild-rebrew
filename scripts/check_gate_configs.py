"""Validate gate-read config files that no linter hook selects by path.

The tool hooks run only on the files they lint (``.c``, ``.py``, CMake
lists), so a commit touching only ``.clang-format``, ``.clang-tidy``,
``.cmake-format.json``, ``pyproject.toml``, a managed TOML store, the
Makefile, or a gate shell script ran no check at all. This hook is
selected by those paths (see ``.pre-commit-config.yaml``) and validates
that each still parses for the tool that reads it; a missing tool or an
unreadable file fails closed instead of passing silently. With file
arguments (how the hook runs) only those files are validated -- parsing
the ~35 MB managed store on an unrelated config commit wastes seconds;
with none, every gate-read config is validated, including script/stub/
layout/vendor TOML and the db/ JSON inventories (parse only).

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
# Gate-read TOML/JSON the managed-store globs miss: script configs
# (sibling .py loaders read scripts/*.toml; tests read them as fixtures),
# stub-generator inputs (stubs/README.md regen command), the layout
# source of truth (rebrew verify --whole-binary), vendor manifests
# (rebrew library vendor / CMake configure), and the db/ inventories
# rebrew-project.toml names per target (rebrew lint/verify read them).
# Selecting one must validate it; an unvalidated wanted path passed.
EXTRA_TOML_GLOBS = (
    "scripts/*.toml",
    "stubs/*/*.toml",
    "layout/*/rebrew-layout.toml",
    "references/rebrew-libraries.toml",
    "references/vendor/*/vendor.toml",
)
INVENTORY_GLOB = "db/inventory-*.json"
# Build/link inputs no tool hook selects by type, shown read by CMake or
# the gate: layout blobs (verify --whole-binary; CMake LINK_DEPENDS/@rsp),
# module .def files (cmake/server.cmake /DEF + target_sources), stub
# link/resource inputs (clients.cmake LINK_DEPENDS, RC compile), vendor
# patches + pristine hashes (rebrew library vendor), the checkpoint
# exceptions the gate reads, and .python-version (CMake buildinfo hashes
# it; uv reads it). A malformed one linked/committed clean before.
LAYOUT_GLOB = "layout/*/*"
DEF_GLOB = "src/*.def"
STUB_GLOB = "stubs/*/*.rsp"
# Stub-generator inputs/outputs (stubs/README.md regen command):
# SCAFFOLD.txt is the --footer appended to both generated symbol_stubs.c
# files and unresolved.txt the --log they are generated from; an empty
# log is valid (nothing unresolved left). source-closure.json records
# the scaffold hashes a closure selection rests on. None selected a
# hook before, so a truncated footer or malformed closure committed
# clean and the next regeneration was the first reader.
STUB_TEXT_GLOBS = ("stubs/*.txt", "stubs/*/*.txt")
STUB_JSON_GLOB = "stubs/*/*.json"
# Tracked JSON evidence no inventory/stub glob reaches: src/ labels and
# the docs/ ownership audit docs/data-ownership.md links. Parse-only:
# a truncated one committed clean before (no hook selected either).
EVIDENCE_JSON_GLOBS = ("src/*.json", "docs/data-ownership-evidence.json")
RESOURCE_GLOBS = ("stubs/*/res/*.rc", "stubs/*/res/*.ico")
VENDOR_GLOBS = ("references/vendor/*/*.patch", "references/vendor/*/pristine.sha256")
# Vendored trees CMake compiles (CMakeLists.txt: references/zlib,
# references/minizip via references/zlib-1.1.3/contrib/minizip) and the
# pristine upstream they must equal. CMake's configure runs
# `rebrew library vendor` over both; a commit touching only these trees
# selected no hook that runs it, so drift committed clean until the next
# configure. The vendor check below runs that same command whenever a
# wanted path is under these trees (or a vendor manifest/patch/hash).
VENDOR_TREES = ("references/zlib", "references/minizip", "references/zlib-1.1.3")
VENDOR_MANIFEST_GLOB = "references/vendor/*/vendor.toml"
EXTRA_FILES = (".python-version", "docs/checkpoint-exceptions.txt", ".gitignore", ".gitattributes")
# .gitignore decides which reconstruction inputs the pre-push hook can
# refuse on (git ls-files --others --exclude-standard) and which build/
# original inputs silently leave a fresh clone; .gitattributes pins the
# provenance ledger's union merge. Neither selected a hook nor was
# validated in gate mode before, so a bad pattern (or a dropped union
# rule) committed clean and only misbehaved at push/merge time.


def _run(
    args: list[str], stdin: str = "", cwd: Path | None = None
) -> subprocess.CompletedProcess[str]:
    return subprocess.run(args, input=stdin, capture_output=True, text=True, check=False, cwd=cwd)


def _check_clang_format(root: Path) -> list[str]:
    if not (root / ".clang-format").is_file():
        return [".clang-format missing -- gate config not validated"]
    tool = shutil.which("clang-format")
    if tool is None:
        return ["clang-format not found -- gate config .clang-format not validated"]
    res = _run([tool, "--style=file", "--assume-filename=src/x.c", "--dump-config"], cwd=root)
    if res.returncode != 0:
        return [f".clang-format rejected by clang-format: {res.stderr.strip()[:200]}"]
    return []


def _check_clang_tidy(root: Path) -> list[str]:
    if not (root / ".clang-tidy").is_file():
        return [".clang-tidy missing -- gate config not validated"]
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
    # Folded `Checks: >` block: entries are bare names, not `-name`, so
    # the `-` filter above yields only the `-*` glob (filtered out) and
    # `named` was always empty on this shape: a bogus check silently
    # passed because clang-tidy ignores unknown names in --list-checks.
    if not named:
        in_checks = False
        for line in config.splitlines():
            stripped = line.strip()
            if stripped.startswith("Checks:"):
                in_checks = True
                inline = stripped[len("Checks:") :].strip().lstrip(">").strip()
                if inline:
                    named += [
                        n.strip().lstrip("-").rstrip(",")
                        for n in inline.split(",")
                        if n.strip().lstrip("-").strip() and "*" not in n
                    ]
                continue
            if in_checks:
                if not stripped or stripped.startswith("#"):
                    continue
                if not line[:1].isspace():
                    break
                name = stripped.lstrip("-").rstrip(",").strip()
                if name and "*" not in name:
                    named.append(name)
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
    if missing:
        return [f".clang-tidy names check(s) clang-tidy did not enable: {missing}"]
    # The config must also execute clean on the probe TU: a check that
    # crashes or errors only at run time previously passed --list-checks.
    res = _run([tool, f"--config-file={root / '.clang-tidy'}", str(probe)], cwd=root)
    if res.returncode != 0:
        detail = (res.stdout + res.stderr).strip()[:200]
        return [f".clang-tidy fails on probe {probe.relative_to(root)}: {detail}"]
    return []


def _check_toml(path: Path) -> list[str]:
    # Parse-only gate: the managed stores (rebrew-functions.toml alone is
    # ~35 MB / ~1.1M lines) take ~21 s under pure-Python tomllib versus
    # ~6 s under rtoml (rebrew's own declared dependency, already in the
    # pinned venv). rtoml agrees with tomllib on the defect classes this
    # check exists to catch -- unclosed arrays, duplicate keys/tables,
    # unterminated strings, bad bare values (pinned by test). When rtoml
    # is absent (a bare-interpreter run outside the venv) fall back to
    # tomllib rather than failing: absent fast parser is not a broken
    # config, and the venv is the documented entry point.
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        return [f"{path.name} unreadable as TOML: {exc}"]
    try:
        import rtoml
    except ImportError:
        parse, error_types = tomllib.loads, (tomllib.TOMLDecodeError,)
    else:
        parse, error_types = rtoml.loads, (rtoml.TomlParsingError,)
    try:
        parse(text)
    except error_types as exc:
        return [f"{path.name} unreadable as TOML: {exc}"]
    return []


def _check_inventory(path: Path) -> list[str]:
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        return [f"{path.name} unreadable as JSON: {exc}"]
    if not isinstance(data, list):
        return [f"{path.name} must be a JSON list of {{va, size, name}} rows"]
    return []


def _check_stub_json(path: Path) -> list[str]:
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        return [f"{path.name} unreadable as JSON: {exc}"]
    if not isinstance(data, dict):
        return [f"{path.name} must be a JSON object"]
    return []


def _check_evidence_json(path: Path) -> list[str]:
    # src/*.json is a list of {va,size,label} rows; the docs audit is an
    # object. Parse-only with a top-level shape check, not either one.
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        return [f"{path.name} unreadable as JSON: {exc}"]
    if not isinstance(data, (dict, list)):
        return [f"{path.name} must be a JSON object or list"]
    return []


def _check_nonempty_text(path: Path) -> list[str]:
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        return [f"{path.name} unreadable: {exc}"]
    if not text.strip():
        return [f"{path.name} empty -- gate-read input not validated"]
    return []


def _check_hex_lines(rel: str, path: Path) -> list[str]:
    try:
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    except OSError as exc:
        return [f"{path.name} unreadable: {exc}"]
    errors: list[str] = []
    for lineno, line in enumerate(lines, 1):
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        if rel.endswith(".fingerprint"):
            try:
                int(stripped, 16)
            except ValueError:
                errors.append(f"{path.name}:{lineno} not a hex fingerprint")
        elif any(c not in "0123456789abcdefABCDEF" for c in stripped):
            errors.append(f"{path.name}:{lineno} not hex")
            break
    return errors


def _check_pristine(path: Path) -> list[str]:
    try:
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    except OSError as exc:
        return [f"{path.name} unreadable: {exc}"]
    errors: list[str] = []
    for lineno, line in enumerate(lines, 1):
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        parts = stripped.split()
        ok = len(parts) == 2 and len(parts[0]) == 64
        if ok:
            try:
                int(parts[0], 16)
            except ValueError:
                ok = False
        if not ok:
            errors.append(f"{path.name}:{lineno} not '<sha256>  <path>'")
    return errors


def _check_python_version(path: Path) -> list[str]:
    try:
        lines = [
            line.strip()
            for line in path.read_text(encoding="utf-8", errors="replace").splitlines()
            if line.strip() and not line.strip().startswith("#")
        ]
    except OSError as exc:
        return [f".python-version unreadable: {exc}"]
    if len(lines) != 1 or not lines[0][:1].isdigit():
        return [".python-version must hold one version line -- not validated"]
    return []


def _check_gitignore(path: Path) -> list[str]:
    # Shape-check the patterns git reads: nonempty, no control chars,
    # and no lone negation/root or trailing backslash (broken escape).
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        return [f".gitignore unreadable: {exc}"]
    if not text.strip():
        return [".gitignore empty -- gate-read input not validated"]
    errors: list[str] = []
    for lineno, line in enumerate(text.splitlines(), 1):
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        if (
            any(ord(c) < 32 for c in line)
            or stripped in ("!", "/")
            or line.rstrip().endswith(chr(92))
        ):
            errors.append(f".gitignore:{lineno} not a valid pattern")
    return errors


def _check_gitattributes(path: Path) -> list[str]:
    # Each non-comment line is pattern plus at least one attribute; a
    # bare pattern or the provenance union rule gone reverts the ledger
    # to conflict-on-append. Fail closed on both.
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        return [f".gitattributes unreadable: {exc}"]
    if not text.strip():
        return [".gitattributes empty -- gate-read input not validated"]
    errors: list[str] = []
    has_union = False
    for lineno, line in enumerate(text.splitlines(), 1):
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        parts = stripped.split()
        if len(parts) < 2:
            errors.append(f".gitattributes:{lineno} pattern with no attribute")
        if parts and parts[0] == "docs/provenance.md" and "merge=union" in parts[1:]:
            has_union = True
    if not has_union:
        errors.append(
            ".gitattributes missing 'docs/provenance.md merge=union' -- ledger merge not validated"
        )
    return errors


def _check_precommit_config(path: Path) -> list[str]:
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        return [f".pre-commit-config.yaml unreadable: {exc}"]
    if not text.strip():
        return [".pre-commit-config.yaml empty -- gate config not validated"]
    try:
        import yaml
    except ImportError:
        # pre-commit parses this file before any hook runs; without
        # PyYAML a shape check still catches an emptied/misplaced file.
        if "repos:" not in text:
            return [".pre-commit-config.yaml must define repos -- not validated"]
        return []
    try:
        data = yaml.safe_load(text)
    except yaml.YAMLError as exc:
        return [f".pre-commit-config.yaml unreadable as YAML: {exc}"]
    if not isinstance(data, dict) or not isinstance(data.get("repos"), list):
        return [".pre-commit-config.yaml must define a repos list -- not validated"]
    return []


def _check_checkpoint_exceptions(path: Path) -> list[str]:
    try:
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    except OSError as exc:
        return [f"checkpoint-exceptions.txt unreadable: {exc}"]
    errors: list[str] = []
    for lineno, line in enumerate(lines, 1):
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        if len(stripped.split()) < 3:
            errors.append(f"checkpoint-exceptions.txt:{lineno} not 'MODULE 0xVA reason'")
    return errors


def _check_layout_file(root: Path, rel: str) -> list[str]:
    path = root / rel
    if rel.endswith((".hex", ".fingerprint")):
        return _check_hex_lines(rel, path)
    if rel.endswith("/rebrew-layout.toml"):
        return _check_toml(path)
    return _check_nonempty_text(path)


def _extra_covered(rel: str) -> bool:
    patterns = (
        LAYOUT_GLOB,
        DEF_GLOB,
        STUB_GLOB,
        *STUB_TEXT_GLOBS,
        *RESOURCE_GLOBS,
        *VENDOR_GLOBS,
    )
    if rel in EXTRA_FILES or any(Path(rel).match(p) for p in patterns):
        return True
    # Every file under a vendored tree is a vendor-check input (pristine
    # source, generated output, or a file the manifest list omits).
    return any(rel == tree or rel.startswith(tree + "/") for tree in VENDOR_TREES)


def _check_vendor_trees(root: Path, wanted: set[str] | None) -> list[str]:
    """Run the configure-time vendor check when a vendored input is wanted.

    Triggers on any wanted path under a vendored tree or vendor glob, so
    an output-only or pristine-only drift fails here instead of at the
    next CMake configure. In all-files mode (wanted is None) it always
    runs, like every other whole-tree check. Fails closed when no vendor
    manifest exists to check against.
    """

    def _touched(rel: str) -> bool:
        if any(rel == tree or rel.startswith(tree + "/") for tree in VENDOR_TREES):
            return True
        return any(Path(rel).match(p) for p in (*VENDOR_GLOBS, VENDOR_MANIFEST_GLOB))

    if wanted is not None and not any(_touched(rel) for rel in wanted):
        return []
    manifests = sorted(root.glob(VENDOR_MANIFEST_GLOB))
    if not manifests:
        # No manifests and no vendored tree: nothing to validate (a tree
        # deliberately removed whole, not drift). A wanted vendor path or
        # a surviving tree with no manifest fails closed.
        if wanted is None and not any((root / tree).is_dir() for tree in VENDOR_TREES):
            return []
        return ["vendor manifests missing -- vendored trees not validated"]
    rel_manifests = [p.relative_to(root).as_posix() for p in manifests]
    # Pinned entry point like gate.sh/CMake: the venv binary, never PATH.
    rebrew_bin = root / ".venv/bin/rebrew"
    if not rebrew_bin.is_file():
        return ["pinned rebrew not found (.venv/bin/rebrew) -- vendor trees not validated"]
    res = _run(
        [str(rebrew_bin), "library", "vendor", *rel_manifests, "--root", str(root)], cwd=root
    )
    if res.returncode != 0:
        detail = (res.stdout + res.stderr).strip()[:300]
        return [f"vendor trees differ from pristine+patches (rebrew library vendor): {detail}"]
    return []


def _json_covered(rel: str) -> bool:
    return (
        rel.startswith("db/inventory-")
        or Path(rel).match(STUB_JSON_GLOB)
        or any(Path(rel).match(p) for p in EVIDENCE_JSON_GLOBS)
    )


OWN_SCRIPT = "scripts/check_gate_configs.py"


def _toml_covered(rel: str) -> bool:
    """Return whether a wanted .toml path is validated above (explicit or globbed)."""
    if rel in ("pyproject.toml", "uv.lock"):
        return True
    return any(Path(rel).match(pattern) for pattern in TOML_GLOBS + EXTRA_TOML_GLOBS)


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
    for pattern in TOML_GLOBS + EXTRA_TOML_GLOBS:
        for path in sorted(root.glob(pattern)):
            rel = path.relative_to(root).as_posix()
            if _wanted(rel):
                errors += _check_toml(path)
    for path in sorted(root.glob(INVENTORY_GLOB)):
        rel = path.relative_to(root).as_posix()
        if _wanted(rel):
            errors += _check_inventory(path)
    for path in sorted(root.glob(LAYOUT_GLOB)):
        rel = path.relative_to(root).as_posix()
        if _wanted(rel):
            errors += _check_layout_file(root, rel)
    for pattern in (DEF_GLOB, STUB_GLOB, *STUB_TEXT_GLOBS, *RESOURCE_GLOBS):
        for path in sorted(root.glob(pattern)):
            rel = path.relative_to(root).as_posix()
            if _wanted(rel):
                # unresolved.txt is the generator's --log output: empty
                # is its valid "nothing unresolved" state, not a broken
                # input. The --footer SCAFFOLD.txt must stay nonempty.
                if rel.endswith("/unresolved.txt"):
                    continue
                errors += _check_nonempty_text(path)
    for pattern in (STUB_JSON_GLOB, *EVIDENCE_JSON_GLOBS):
        for path in sorted(root.glob(pattern)):
            rel = path.relative_to(root).as_posix()
            if _wanted(rel):
                errors += (
                    _check_stub_json(path)
                    if Path(rel).match(STUB_JSON_GLOB)
                    else _check_evidence_json(path)
                )
    for pattern in VENDOR_GLOBS:
        for path in sorted(root.glob(pattern)):
            rel = path.relative_to(root).as_posix()
            if not _wanted(rel):
                continue
            if rel.endswith(".patch"):
                errors += _check_nonempty_text(path)
            else:
                errors += _check_pristine(path)
    if _wanted(".python-version"):
        errors += _check_python_version(root / ".python-version")
    if _wanted(".gitignore"):
        errors += _check_gitignore(root / ".gitignore")
    if _wanted(".gitattributes"):
        errors += _check_gitattributes(root / ".gitattributes")
    if _wanted("docs/checkpoint-exceptions.txt"):
        errors += _check_checkpoint_exceptions(root / "docs/checkpoint-exceptions.txt")
    if _wanted(".pre-commit-config.yaml"):
        errors += _check_precommit_config(root / ".pre-commit-config.yaml")
    errors += _check_vendor_trees(root, wanted)
    if wanted is not None:
        handled = {
            rel
            for rel in wanted
            if rel.endswith((".toml", ".json")) and rel != ".cmake-format.json"
        }
        for rel in sorted(handled):
            target = root / rel
            if not target.is_file():
                errors.append(f"{rel} wanted but missing -- not validated")
            elif target.suffix == ".toml" and not _toml_covered(rel):
                errors.append(f"{rel} wanted but no TOML check covers it -- not validated")
            elif target.suffix == ".json" and not _json_covered(rel):
                errors.append(f"{rel} wanted but no JSON check covers it -- not validated")
        for rel in sorted(wanted - handled):
            if rel in SHELL_SCRIPTS or rel in (
                ".pre-commit-config.yaml",
                ".clang-format",
                ".clang-tidy",
                ".cmake-format.json",
                "Makefile",
                "pyproject.toml",
                "uv.lock",
                ".gitignore",
                ".gitattributes",
            ):
                continue
            target = root / rel
            if not target.is_file():
                errors.append(f"{rel} wanted but missing -- not validated")
            elif not _extra_covered(rel):
                errors.append(f"{rel} wanted but not validated")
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
            "pyproject/Makefile/TOML stores/script+stub+layout+vendor TOML/"
            "db inventories/layout blobs/.def/stub rsp+resources+text/json/vendor patches/"
            ".python-version/.gitignore/.gitattributes/"
            "checkpoint-exceptions/.pre-commit-config.yaml/shell scripts)"
        )
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())

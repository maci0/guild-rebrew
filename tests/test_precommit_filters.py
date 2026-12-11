"""Every gate-read path must select a pre-commit hook; docs select none.

The tool hooks filter by type (``.c``/``.py``) or by their own file
patterns, so config files they read -- ``.clang-format``,
``.clang-tidy``, ``pyproject.toml``, managed TOML stores, gate shell
scripts -- selected nothing and a broken one committed clean. This
test replays pre-commit's selection (``files:`` regex plus all-of
``types:`` for the types this config uses) over candidate paths.

The config is read with a small block parser, not a YAML library: this
repository has no PyYAML stubs, and the file's hand-maintained
shape (one ``-   id:`` block per hook) is stable. ``pre-commit
validate-config`` pins that the file itself is well-formed.
"""

from __future__ import annotations

import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / ".pre-commit-config.yaml"

# Minimal identify tags for the types this config uses (c matches .h too).
TAGS: dict[str, set[str]] = {
    ".c": {"c"},
    ".h": {"c", "header"},
    ".py": {"python"},
    ".cmake": {"cmake"},
    ".txt": set(),
    ".cpp": {"c++"},
    ".cxx": {"c++"},
    ".cc": {"c++"},
    ".hpp": {"c++"},
    ".hh": {"c++"},
}


def _hooks() -> list[tuple[str, str | None, list[str], list[str]]]:
    """(id, files regex or None, types, types_or) per hook block, in file order."""
    text = CONFIG.read_text(encoding="utf-8")
    blocks = re.split(r"(?m)^    -   id: ", text)[1:]
    hooks: list[tuple[str, str | None, list[str], list[str]]] = []
    for block in blocks:
        hook_id = block.splitlines()[0].strip()
        files_match = re.search(r"(?m)^        files: '(.+)'$", block)
        types_match = re.search(r"(?m)^        types: \[(.*)\]$", block)
        types: list[str] = []
        if types_match:
            types = [t.strip() for t in types_match.group(1).split(",") if t.strip()]
        types_or_match = re.search(r"(?m)^        types_or: \[(.*)\]$", block)
        types_or: list[str] = []
        if types_or_match:
            types_or = [x.strip() for x in types_or_match.group(1).split(",") if x.strip()]
        # A selector the regexes miss (reformatted indent, block-style
        # `types:` list) silently drops the filter: _selected then treats
        # the hook as matching every path. Fail here instead, where the
        # hook id names the block, rather than passing inflated selections.
        assert files_match or types_match or types_or_match, hook_id
        hooks.append((hook_id, files_match.group(1) if files_match else None, types, types_or))
    return hooks


def _selected(path: str) -> set[str]:
    suffix = "." + path.rsplit(".", 1)[-1] if "." in path.rsplit("/", 1)[-1] else ""
    tags = TAGS.get(suffix, set())
    if path.endswith("CMakeLists.txt"):
        tags = {"cmake"}
    chosen: set[str] = set()
    for hook_id, files, types, types_or in _hooks():
        if files and not re.search(files, path):
            continue
        if types_or:
            if not tags & set(types_or):
                continue
        elif types and not set(types) <= tags:
            continue
        chosen.add(hook_id)
    return chosen


def test_config_is_valid_and_blocks_parse() -> None:
    result = subprocess.run(
        ["pre-commit", "validate-config", str(CONFIG)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    ids = [hook_id for hook_id, _, _, _ in _hooks()]
    assert ids == [
        "cmake-lint",
        "clang-format",
        "clang-tidy",
        "shellcheck-bash",
        "shellcheck-sh",
        "no-library-code",
        "black",
        "ruff",
        "c89-hygiene",
        "gate-configs",
        "ty",
    ]


def test_config_paths_select_gate_configs_hook() -> None:
    for path in (
        ".clang-format",
        ".clang-tidy",
        ".cmake-format.json",
        ".pre-commit-config.yaml",
        "scripts/gate.sh",
        ".githooks/pre-push",
        "pyproject.toml",
        "uv.lock",
        "scripts/check_gate_configs.py",
        "Makefile",
        "rebrew-types.toml",
        "rebrew-functions.toml",
        "rebrew-functions.d/example.toml",
        "scripts/records.toml",
        "stubs/gold/specials.toml",
        "layout/server.dll/rebrew-layout.toml",
        "references/rebrew-libraries.toml",
        "references/vendor/zlib/vendor.toml",
        "references/vendor/minizip/vendor.toml",
        "references/vendor/zlib/pristine.sha256",
        "src/server.dll.def",
        "src/server.def",
        "layout/server.dll/import-includes.rsp",
        "db/inventory-server.dll.json",
        ".gitignore",
        ".gitattributes",
    ):
        assert "gate-configs" in _selected(path), path


def test_header_and_allowlist_select_library_screen() -> None:
    assert "no-library-code" in _selected("src/x.h")
    assert "no-library-code" in _selected("src/x.c")
    assert "no-library-code" in _selected("scripts/library-match-allow.txt")


def test_shell_scripts_select_shellcheck_hook() -> None:
    # make lint and the server gate run shellcheck on both scripts; the
    # pre-commit hook must select the same pair so green-local cannot
    # diverge from the gate on a shell edit.
    assert "shellcheck-bash" in _selected("scripts/gate.sh")
    assert "shellcheck-sh" in _selected(".githooks/pre-push")
    assert "shellcheck-sh" not in _selected("scripts/gate.sh")
    assert "shellcheck-bash" not in _selected(".githooks/pre-push")
    assert "gate-configs" in _selected("scripts/gate.sh")


def test_cpp_tu_selects_clang_format() -> None:
    # types: [c] never selected the one C++ TU; types_or [c, c++] must.
    assert "clang-format" in _selected("stubs/goldtl/ctl_locale_stubs.cpp")
    assert "clang-format" in _selected("src/x.c")


def test_cpp_tu_selects_clang_tidy() -> None:
    # Same blind spot as clang-format: types: [c] left the one C++ TU
    # outside every enabled clang-tidy check.
    assert "clang-tidy" in _selected("stubs/goldtl/ctl_locale_stubs.cpp")
    assert "clang-tidy" in _selected("src/x.c")


def test_every_cpp_extension_selects_clang_hooks() -> None:
    # types_or [c, c++] claims every C++ TU; a future .cxx/.hpp TU under
    # src/ or stubs/ must select both hooks, not slip through -- .cpp
    # alone left .cxx invisible to the mirror below.
    for path in ("src/x.cxx", "src/x.cc", "src/x.hpp", "stubs/x.hh"):
        assert "clang-format" in _selected(path), path
        assert "clang-tidy" in _selected(path), path


def test_tracked_evidence_json_selects_gate_configs() -> None:
    # src/*.json (ghidra labels) and the docs ownership audit selected
    # no hook: a truncated one committed clean, first reader later.
    assert "gate-configs" in _selected("src/ghidra_data_labels.json")
    assert "gate-configs" in _selected("src/x.json")
    assert "gate-configs" in _selected("docs/data-ownership-evidence.json")


def test_mss32_hash_pin_agrees_with_readme() -> None:
    # cmake/verify-mss32.cmake is the configure/link-time hash gate;
    # references/mss-6.1c/README.md is what a human pastes into
    # sha256sum. Two hand copies of one pin drift silently: an edit to
    # either alone passed every hook (cmake-lint only checks style).
    verify = (ROOT / "cmake/verify-mss32.cmake").read_text(encoding="utf-8")
    pin = (
        re.search(r'STREQ "([0-9a-f]{64})"', verify)
        or re.search(r'STREQ\s+"([0-9a-f]{64})"', verify)
        or re.search(r'"([0-9a-f]{64})"', verify)
    )
    assert pin, verify
    readme = (ROOT / "references/mss-6.1c/README.md").read_text(encoding="utf-8")
    assert pin.group(1) in readme, pin.group(1)


def test_types_store_selects_c89_hygiene() -> None:
    assert "c89-hygiene" in _selected("rebrew-types.toml")
    assert "c89-hygiene" in _selected("src/x.h")
    assert "c89-hygiene" in _selected("src/x.c")
    # The one .cpp TU is in the checker's scan suffixes; (c|h) alone
    # left its // comments outside the hook that runs the checker.
    assert "c89-hygiene" in _selected("stubs/goldtl/ctl_locale_stubs.cpp")
    assert "c89-hygiene" in _selected("scripts/check_c89_hygiene.py")
    # The checker scans src/ + stubs/ whole-tree (gate/make lint); a
    # stubs-only // comment selected nothing at commit time and only
    # the whole-tree gate caught it later.
    assert "c89-hygiene" in _selected("stubs/gold/symbol_stubs.c")
    assert "c89-hygiene" in _selected("stubs/goldtl/matrix_reflect.c")


def test_gate_covers_every_hook_or_records_why_not() -> None:
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert "clang-tidy and no-library-code stay hook-only" in gate
    assert "Any new hook must" in gate
    for needle in (
        "ruff check scripts tests",
        "black --check scripts tests",
        "ty check scripts tests --error-on-warning",
        "check_c89_hygiene.py --check",
        "check_gate_configs.py",
        (
            "shellcheck --shell=bash --enable=check-extra-masked-returns scripts/gate.sh"
            " && shellcheck --shell=sh --enable=check-extra-masked-returns .githooks/pre-push"
        ),
        "cmake-lint --config-files=.cmake-format.json",
    ):
        assert needle in gate, needle


def test_pyproject_selects_python_linters() -> None:
    for hook_id in ("black", "ruff", "ty"):
        assert hook_id in _selected("pyproject.toml"), hook_id
        assert hook_id in _selected("scripts/x.py"), hook_id


def test_every_non_docs_candidate_selects_a_hook() -> None:
    for path in (
        "src/x.c",
        "src/x.h",
        "src/x.cmake",
        "CMakeLists.txt",
        "scripts/x.py",
        "scripts/gate.sh",
        "scripts/library-match-allow.txt",
        ".clang-format",
        ".clang-tidy",
        ".cmake-format.json",
        "pyproject.toml",
        "Makefile",
        "rebrew-data.toml",
    ):
        assert _selected(path), path


def test_docs_select_no_hook() -> None:
    # Negative space: docs are in no hook's `files:` and carry no tags the
    # type hooks select, so a docs-only commit runs nothing. If a hook
    # lost its filter (or the parser above dropped it), this fails where
    # the positive selections still passed.
    assert _selected("docs/build.md") == set()
    assert _selected("README.md") == set()


def test_build_inputs_select_gate_configs_hook() -> None:
    # Shown read by CMake/gate but matched no hook before: a malformed
    # layout blob/.def/stub rsp committed clean and linked broken.
    for path in (
        "stubs/SCAFFOLD.txt",
        "stubs/gold/unresolved.txt",
        "stubs/gold/source-closure.json",
        ".python-version",
        "docs/checkpoint-exceptions.txt",
        "layout/server.dll/data.hex",
        "layout/server.dll/layout.fingerprint",
        "layout/server.dll/import-includes.rsp",
        "layout/server.dll/common-data-order.txt",
        "src/server.def",
        "src/Europa1400Gold_TL.exe.def",
        "stubs/goldtl/readd-symbols.rsp",
        "stubs/goldtl/res/goldtl_app.rc",
        "stubs/goldtl/res/goldtl_app.ico",
        "references/vendor/zlib/0001-zcalloc-malloc.patch",
        "references/vendor/zlib/pristine.sha256",
        # Vendored trees CMake compiles/configure-checks: output
        # (references/zlib, references/minizip) and pristine upstream
        # (references/zlib-1.1.3) selected no vendor check before.
        "references/zlib/inflate.c",
        "references/minizip/unzip.h",
        "references/zlib-1.1.3/zlib.h",
        "references/zlib-1.1.3/contrib/minizip/unzip.c",
    ):
        assert "gate-configs" in _selected(path), path


def test_gate_names_shellcheck_skip_when_absent() -> None:
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert 'step_skip "shellcheck"' in gate


def test_gate_runs_gate_configs_parse() -> None:
    # make lint and the gate-configs hook already run this parse; the gate
    # is the blocking acceptance check, so it must run it too -- a broken
    # .clang-format/.clang-tidy/Makefile/TOML store otherwise merges on a
    # hook-less path while the gate stays green.
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert "scripts/check_gate_configs.py" in gate
    assert "gate configs parse check failed" in gate

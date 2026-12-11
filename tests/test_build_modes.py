"""Build modes must not mix silently, and every test must be collected."""

import ast
import os
import re
import subprocess
import sys
from pathlib import Path
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from _pytest.monkeypatch import MonkeyPatch

ROOT = Path(__file__).resolve().parents[1]


def test_unconfigured_build_defaults_to_release() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert 'set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)' in text
    assert "NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES" in text


# One build invocation, however spelled: quoted `"cmake"`, wrapped
# `${CMAKE_COMMAND}` / `$(CMAKE_COMMAND)`, extra whitespace, or
# `--build=<dir>`. A literal `"cmake --build "` substring missed every
# other spelling, so a bare build in any of them passed unchecked.
_CMAKE_BUILD_RE = re.compile(r"(?:\bcmake\b|\bCMAKE_COMMAND\b)[^\n]*--build(?:\s|=|$)")


def _cmake_build_lines(text: str) -> list[str]:
    # Join backslash continuations first: a build split across lines must
    # still be checked, and a `--config` on the continuation counts. Join
    # with "" not " ": a token split mid-token (`--bui\<newline>ld`) is one
    # shell word, and a space would read it as two tokens no build matches.
    # Prefilter on `--build`/`CMAKE_COMMAND`: most lines match neither,
    # and the regex search over every line of every scanned file was the
    # suite's top cost. A mid-token split still joins to `--build`.
    joined = text.replace("\\\n", "")
    return [
        line
        for line in joined.splitlines()
        if ("--build" in line or "CMAKE_COMMAND" in line) and _CMAKE_BUILD_RE.search(line)
    ]


def _split_segments(stripped: str) -> list[str]:
    # Split on shell separators outside quotes. Separators inside a
    # quoted echo argument (`echo "a; cmake --build build"`) quote a
    # command without running it; a naive split judged the text after
    # the quoted `;` as a second invocation.
    segments: list[str] = []
    buf: list[str] = []
    quote = ""
    index = 0
    while index < len(stripped):
        char = stripped[index]
        if quote:
            buf.append(char)
            # Backslash escapes the next char inside double quotes only
            # (`echo "a\"; cmake --build x"` keeps the `;` quoted). Single
            # quotes have no escapes in shell, so `\'` there closes.
            if char == "\\" and quote == '"' and index + 1 < len(stripped):
                buf.append(stripped[index + 1])
                index += 2
                continue
            if char == quote:
                quote = ""
            index += 1
            continue
        if char in "\"'":
            quote = char
            buf.append(char)
            index += 1
            continue
        if char == ";":
            segments.append("".join(buf))
            buf = []
            index += 1
            continue
        if char == "&":
            # `&&` and a lone `&` (background) both separate commands:
            # flags after a lone `&` belong to the next command, not this one.
            segments.append("".join(buf))
            buf = []
            index += 2 if stripped[index + 1 : index + 2] == "&" else 1
            continue
        if char == "|":
            segments.append("".join(buf))
            buf = []
            index += 2 if stripped[index + 1 : index + 2] == "|" else 1
            continue
        buf.append(char)
        index += 1
    segments.append("".join(buf))
    return segments


def _echo_quotes_only(segment: str) -> bool:
    # Plain `echo "cmake --build build"` only prints the command. Command
    # substitution changes that: `echo "$(cmake --build build)"` runs the
    # build and prints its output, so the segment must be judged like any
    # other invocation (its in-substitution flags then count).
    return segment.startswith("echo ") and "$(" not in segment and "`" not in segment


def _invocation_segments(line: str, rel: str) -> list[str]:
    # One invocation per segment: flags credit only the build in their own
    # `;`/`&&`/`&`/`||`/`|` segment. `--config Release` in a later echo or a
    # trailing comment must not credit an earlier bare build.
    stripped = line.lstrip()
    if stripped.startswith("#") and not rel.startswith("cmake/toolchain-"):
        return []
    segments: list[str] = []
    for raw_segment in _split_segments(stripped):
        segment = raw_segment.lstrip()
        if _echo_quotes_only(segment):
            continue
        if not rel.startswith("cmake/toolchain-"):
            segment = segment.split("#", 1)[0]
        if _CMAKE_BUILD_RE.search(segment):
            segments.append(segment)
    return segments


def _names_release(segment: str) -> bool:
    # `--config Release`, `--config=Release`, and quoted `--config
    # "Release"` / `--config 'Release'` select the same mode. CMake
    # takes the last `--config`, so every occurrence must name Release:
    # `--config Release --config Debug` builds Debug.
    values = re.findall(r"--config(?:\s+|=)(['\"]?)([^\s'\"]+)\1", segment)
    return bool(values) and all(value == "Release" for _quote, value in values)


def _names_parallel(segment: str) -> bool:
    # `--parallel N`, `--parallel=N`, bare `--parallel`/`-j` (unlimited
    # jobs in CMake), `-jN`, `-j N` all fan out; a bare documented build
    # without any of them compiles serially.
    return re.search(r"--parallel(?:\s+|=|\b)|(?:^|\s)-j(?:\s*\S|\b)", segment) is not None


# CMake accepts `-D NAME[=VAL]` as two words, `-D NAME:TYPE=VAL` typed,
# `=YES`/`=Y` for bools, and quoted values (`-DCMAKE_BUILD_TYPE=Release`'s
# own pin allows quotes). The old glued-only pattern missed every one but
# plain `-DREBREW_DEBUG_INFO=ON`, so a guide could document the wrong-mode
# image in any other spelling and pass. `found` below counts only plain
# `=OFF` spellings, so the widened offender scan stays the gate.
_DEBUG_INFO_ON_RE = re.compile(
    r"-D[ \t]*['\"]?REBREW_DEBUG_INFO(?:\s*:\s*[A-Za-z_]+)?[ \t]*=[ \t]*['\"]?"
    r"(?:ON|TRUE|YES|Y|1)\b",
    re.IGNORECASE,
)


def test_documented_configures_keep_debug_info_off() -> None:
    # REBREW_DEBUG_INFO=ON adds /Z7 + /debug (PDB) and changes the image;
    # the shipped comparison builds configure with =OFF. A guide copying
    # =ON would produce a wrong-mode image nobody names, so forbid it in
    # every scanned build surface. The CMake option line itself stays OFF.
    offenders: list[str] = []
    found = 0
    for path in _build_text_files():
        rel = path.relative_to(ROOT).as_posix()
        for number, line in enumerate(_read_build_text(path).splitlines(), 1):
            if "REBREW_DEBUG_INFO" not in line:
                continue
            if _DEBUG_INFO_ON_RE.search(line):
                offenders.append(f"{rel}:{number}: {line.strip()}")
            if "REBREW_DEBUG_INFO=OFF" in line:
                found += 1
    assert found > 0, "no REBREW_DEBUG_INFO=OFF configure found to pin"
    assert not offenders, "debug-info ON configures:\n" + "\n".join(offenders)
    for on in (
        "-DREBREW_DEBUG_INFO=ON",
        "-DREBREW_DEBUG_INFO=TRUE",
        "-DREBREW_DEBUG_INFO=1",
        "-D REBREW_DEBUG_INFO=ON",
        "-D REBREW_DEBUG_INFO = ON",
        '-D"REBREW_DEBUG_INFO=ON"',
        "-DREBREW_DEBUG_INFO:BOOL=ON",
        "-DREBREW_DEBUG_INFO=YES",
        "-DREBREW_DEBUG_INFO=Y",
        '-DREBREW_DEBUG_INFO="ON"',
    ):
        assert _DEBUG_INFO_ON_RE.search(on), on
    for off in (
        "-DREBREW_DEBUG_INFO=OFF",
        "-D REBREW_DEBUG_INFO=0",
        "-DREBREW_DEBUG_INFO=FALSE",
        "-DREBREW_DEBUG_INFO=NO",
        "-DREBREW_DEBUG_INFO=N",
        "-DREBREW_DEBUG_INFO=ONOFF",
        "-DREBREW_DEBUG_INFO=",
    ):
        assert not _DEBUG_INFO_ON_RE.search(off), off


def test_gate_builds_shipped_mode_explicitly() -> None:
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    # Anchor at line start (after indent): echo lines quoting the command
    # are messages, not invocations.
    build_lines = [line for line in _cmake_build_lines(gate) if line.lstrip().startswith("cmake")]
    assert build_lines
    assert all(_names_release(line) for line in build_lines)


_HISTORICAL_PREFIXES = (
    "docs/provenance.md",
    "docs/releases/",
    "docs/archive/",
    "docs/goal-history.md",
    "references/",
)
_BUILD_TEXT_SUFFIXES = {
    ".md",
    ".txt",
    ".cmake",
    ".sh",
    ".py",
    ".toml",
    ".yaml",
    ".yml",
    # A new guide or script need not use one of the suffixes above: a
    # `.json` config, an extensionless hook, or a `.def`/`.rsp` snippet
    # naming a build escaped an allow-list scan entirely.
    ".json",
    ".mk",
    ".csv",
    ".tsv",
    ".def",
    ".rsp",
    ".rc",
    "",
}


_BUILD_TEXT_FILES_CACHE: list[Path] = []
_BUILD_TEXT_CACHE: dict[Path, str] = {}


def _build_text_files() -> list[Path]:
    # Cached per run: four tests scan the same tree, and re-listing plus
    # re-resolving every tracked path per test cost seconds of the suite.
    if _BUILD_TEXT_FILES_CACHE:
        return _BUILD_TEXT_FILES_CACHE
    # Tracked files a newcomer or gate copies a build command from. A
    # hand-kept list lets a new guide or script add a bare build unnoticed.
    # Historical records quote old commands verbatim and stay out of scope.
    # Untracked (non-ignored) files count too: a new guide escapes a
    # tracked-only scan until committed, and docs/ is outside the
    # pre-push pathspec, so a bare build there could land before any
    # run of this suite ever saw it.
    listed = subprocess.run(
        ["git", "ls-files"], cwd=ROOT, capture_output=True, text=True, check=True
    ).stdout.splitlines()
    listed += subprocess.run(
        ["git", "ls-files", "--others", "--exclude-standard"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=True,
    ).stdout.splitlines()
    files: list[Path] = []
    own = Path(__file__).resolve()
    for rel in listed:
        if rel.startswith(_HISTORICAL_PREFIXES):
            continue
        if (ROOT / rel).resolve() == own:
            continue  # this file names the pattern it scans for
        path = ROOT / rel
        if (
            path.suffix in _BUILD_TEXT_SUFFIXES
            or path.name == "Makefile"
            or "/.githooks/" in f"/{rel}"
        ):
            files.append(path)
    _BUILD_TEXT_FILES_CACHE.extend(files)
    return _BUILD_TEXT_FILES_CACHE


def _read_build_text(path: Path) -> str:
    # One read per file per run, shared by the four tree scans.
    if path not in _BUILD_TEXT_CACHE:
        _BUILD_TEXT_CACHE[path] = path.read_text(encoding="utf-8")
    return _BUILD_TEXT_CACHE[path]


# A configure is `cmake -S/-B ...`, a bare `cmake <dir>` (path as the
# first argument), or `cmake --preset ...`; all take the tree's default
# build type unless Release is named. `-S.`/`-B<dir>` glue the value to
# the flag, so `-S`/`-B` need not be followed by space/`=`. `cmake -P
# <script>` runs a script and takes no build type, so it is not a
# configure. The bare-dir form anchors the path as the first word after
# `cmake` (`cmake ..`, `cmake ../build`, `cmake .`, optionally followed
# by flags). Anchoring only to a path anywhere on the line read every
# prose `cmake` mention (file lists, `cmake --version`, a `cmake-lint`
# flag) as a configure and demanded Release for it; an unanchored first
# word still read a later `./x` echo argument or `.scratch/...` redirect
# as the dir, so `cmake` must be the segment's first word (after an
# optional `uv run`/`uvx` wrapper).
_CMAKE_CONFIGURE_RE = re.compile(
    r"(?:\bcmake\b|\bCMAKE_COMMAND\b)[^\n]*"
    r"(?:(?:\s|^)-[SB](?:\s|=|\S)|(?:\s|^)--preset(?:\s|=|$))"
)
_CMAKE_BARE_DIR_RE = re.compile(
    r"^\s*(?:uv\s+(?:run\s+(?:--frozen\s+)?|x\s+)?(?:--\S+\s+)*)?(?:\S+/)?cmake\s+(?:\.\./|\.\.|/|\.|~)[\w./-]*"
)
# `cmake -P <script>` runs a script and takes no build type: the bare-dir
# pattern above reads only a first-word path, and the existing `-P`
# exclusion in `_plain_segments` keeps a script invocation out even
# though its path could sit in first-word position after the flag.
_CMAKE_SCRIPT_RE = re.compile(r"(?:^|\s)-P(?:\s|=|\S)")


def _cmake_configure_lines(text: str) -> list[str]:
    # Joined like _cmake_build_lines: a configure split across lines
    # (`cmake -S . -B build \` + `-DCMAKE_BUILD_TYPE=Release`) still holds
    # its flags on the joined line. The `-S`/`-B`/`--preset` names a
    # configure, not a build or a comment quoting one. Prefiltered like
    # _cmake_build_lines: every configure spelling names a path piece.
    joined = text.replace("\\\n", "")
    return [
        line
        for line in joined.splitlines()
        if ("cmake" in line or "CMAKE_COMMAND" in line) and _CMAKE_CONFIGURE_RE.search(line)
    ]


def _is_invocation(line: str, rel: str) -> bool:
    # Echo lines and comments quoting a command are messages, not builds.
    # Toolchain headers document the build in `#` usage lines a newcomer
    # copies verbatim, so those count; prose guides have no such lines.
    # The echo exemption covers only the segment echo itself:
    # `echo done; cmake --build build` still executes a bare build
    # after the `;`, so each segment is judged alone.
    return bool(_invocation_segments(line, rel))


def _plain_segments(line: str, rel: str) -> list[str]:
    # Same segment rules as _invocation_segments (echo/comment segments
    # quote a command without running it) without requiring `--build`.
    # No whole-line echo exemption: `echo done; cmake -B build` runs the
    # configure after the `;`, so each segment is judged alone. The
    # quoted-segment split keeps gate.sh's multi-line restore hint (an
    # echo argument naming a configure) out: its quoted text is one
    # echo segment, skipped below.
    stripped = line.lstrip()
    if stripped.startswith("#") and not rel.startswith("cmake/toolchain-"):
        return []
    segments: list[str] = []
    for raw_segment in _split_segments(stripped):
        segment = raw_segment.lstrip()
        if _echo_quotes_only(segment):
            continue
        if not rel.startswith("cmake/toolchain-"):
            segment = segment.split("#", 1)[0]
        if _CMAKE_SCRIPT_RE.search(segment) and not re.search(r"--preset(?:\s|=|$)", segment):
            continue
        if _CMAKE_CONFIGURE_RE.search(segment) or _CMAKE_BARE_DIR_RE.search(segment):
            segments.append(segment)
    return segments


_BUILD_TYPE_ASSIGN_RE = re.compile(
    r"(?:^|\s)-D\s*['\"]?CMAKE_BUILD_TYPE(?:\s*:\s*[A-Za-z_]+)?\s*=\s*(['\"]?)([^\s'\")]*)\1"
    r"|(?:^|\s)-D\s*['\"]?CMAKE_BUILD_TYPE(?:\s*:\s*[A-Za-z_]+)?(?:\s|$|['\"])"
    r"|(?:^|\s)-U\s*['\"]?CMAKE_BUILD_TYPE\b"
)


def _names_release_configure(segment: str) -> bool:
    # CMake takes the last `-D` (verified: Release then Debug configures
    # Debug) and `-U` unsets, so the effective value is the last
    # assignment, and an unset after it leaves the generator default.
    # `-D NAME=VAL` (separate word), the typed `-D NAME:TYPE=VAL`, and a
    # quoted name `-D"NAME=VAL"` are the same assignment; a valueless
    # `-D NAME` or `-DNAME=` assigns empty. A substring check passed
    # `=ReleaseX` and `=Release ... =Debug` unchecked. The first
    # alternative captures the value; the other two leave group 2 empty.
    effective: str | None = None
    for match in _BUILD_TYPE_ASSIGN_RE.finditer(segment):
        effective = match.group(2)  # None for a `-U` unset
    return effective == "Release"


def test_documented_configures_name_shipped_mode() -> None:
    # Every documented configure names CMAKE_BUILD_TYPE=Release, so a
    # tree it configures builds the shipped mode by default. A guide
    # dropping the flag leaves the generator default (empty config)
    # in charge until someone notices minutes in.
    offenders: list[str] = []
    found = 0
    for path in _build_text_files():
        rel = path.relative_to(ROOT).as_posix()
        for line in _cmake_configure_lines(_read_build_text(path)):
            for segment in _plain_segments(line, rel):
                found += 1
                if not _names_release_configure(segment):
                    offenders.append(f"{rel}: {segment.strip()}")
    assert found > 0, "no cmake configure invocations found to pin"
    assert not offenders, "documented configures without Release:\n" + "\n".join(offenders)
    # Last assignment wins; `-U` after it unsets; quotes and the
    # separate-word `-D NAME=VAL` spelling name the same value.
    assert _names_release_configure("cmake -B b -DCMAKE_BUILD_TYPE=Release")
    assert _names_release_configure("cmake -B b -D CMAKE_BUILD_TYPE=Release")
    assert _names_release_configure('cmake -B b -DCMAKE_BUILD_TYPE="Release"')
    assert not _names_release_configure("cmake -B b -DCMAKE_BUILD_TYPE=ReleaseX")
    assert not _names_release_configure(
        "cmake -B b -DCMAKE_BUILD_TYPE=Release -DCMAKE_BUILD_TYPE=Debug"
    )
    assert not _names_release_configure("cmake -B b -DCMAKE_BUILD_TYPE=Release -UCMAKE_BUILD_TYPE")
    assert _names_release_configure("cmake -B b -UCMAKE_BUILD_TYPE -DCMAKE_BUILD_TYPE=Release")
    # Typed (`NAME:TYPE=VAL`), quoted-name (`-D"NAME=VAL"`), empty-value,
    # and valueless spellings assign like the plain form: the last one
    # wins, so a typed Debug (or empty) after Release must fail, and a
    # lone typed Release must pass. A glued-only pattern missed every
    # one but plain `=Release`, passing a documented Debug outright.
    assert _names_release_configure("cmake -B b -DCMAKE_BUILD_TYPE:STRING=Release")
    assert not _names_release_configure(
        "cmake -B b -DCMAKE_BUILD_TYPE=Release -DCMAKE_BUILD_TYPE:STRING=Debug"
    )
    assert _names_release_configure('cmake -B b -D"CMAKE_BUILD_TYPE=Release"')
    assert not _names_release_configure(
        'cmake -B b -DCMAKE_BUILD_TYPE=Release -D"CMAKE_BUILD_TYPE=Debug"'
    )
    assert not _names_release_configure("cmake -B b -DCMAKE_BUILD_TYPE=Release -DCMAKE_BUILD_TYPE=")
    assert not _names_release_configure("cmake -B b -DCMAKE_BUILD_TYPE=Release -DCMAKE_BUILD_TYPE")
    assert not _names_release_configure("cmake -B b -D CMAKE_BUILD_TYPE")
    assert not _names_release_configure("cmake -B b -DCMAKE_BUILD_TYPE=Release -U CMAKE_BUILD_TYPE")


def test_documented_builds_name_shipped_mode() -> None:
    # A bare `cmake --build <tree>` takes the generator default. Single-config
    # trees configured Release honor it; a multi-config or reconfigured tree
    # silently builds Debug unless the command names Release, as gate.sh does.
    offenders: list[str] = []
    found = 0
    for path in _build_text_files():
        rel = path.relative_to(ROOT).as_posix()
        for line in _cmake_build_lines(_read_build_text(path)):
            for segment in _invocation_segments(line, rel):
                found += 1
                if not _names_release(segment):
                    offenders.append(f"{rel}: {segment.strip()}")
    assert found > 0, "no cmake --build invocations found to pin"
    assert not offenders, "documented builds without --config Release:\n" + "\n".join(offenders)


def test_documented_builds_name_parallelism() -> None:
    # Every documented build fans out (`--parallel "$(nproc)"`); a guide
    # dropping it serializes thousands of translation units. Pin it the
    # same way as the shipped-mode pin above.
    offenders: list[str] = []
    found = 0
    for path in _build_text_files():
        rel = path.relative_to(ROOT).as_posix()
        for line in _cmake_build_lines(_read_build_text(path)):
            for segment in _invocation_segments(line, rel):
                found += 1
                if not _names_parallel(segment):
                    offenders.append(f"{rel}: {segment.strip()}")
    assert found > 0, "no cmake --build invocations found to pin"
    assert not offenders, "documented builds without --parallel/-j:\n" + "\n".join(offenders)
    # Detection covers the fan-out spellings, not only `--parallel N`.
    # Bare `--parallel`/`-j` mean unlimited jobs in CMake and fan out too.
    for par in (
        "cmake --build b --parallel 8",
        "cmake --build b --parallel=8",
        "cmake --build b --parallel",
        "cmake --build b -j8",
        "cmake --build b -j 8",
        "cmake --build b -j",
    ):
        assert _names_parallel(par), par
    assert not _names_parallel("cmake --build b --config Release")
    # Glued `-S.`/`-B<dir>` and `--preset` configures are configures too:
    # they must be seen (and then demand Release), not slip past as prose.
    for conf in (
        "cmake -S . -B build",
        "cmake -S. -Bbuild",
        "cmake -S . -Bbuild",
        "cmake -S. -B build",
        "cmake --preset=dev",
        "cmake --preset dev",
        "cmake ..",
        "cmake ../build",
        "cmake .",
    ):
        segments = _plain_segments(conf, "docs/build.md")
        assert segments and all("-DCMAKE_BUILD_TYPE=Release" not in s for s in segments), conf
    # `cmake -P <script>` runs a script and takes no build type: not a
    # configure, so the bare-dir alternative must not read the script
    # path as a source dir and demand Release for it.
    assert not _plain_segments("cmake -P ../script.cmake", "docs/build.md")


def test_untracked_build_surfaces_are_scanned(tmp_path: Path, monkeypatch: MonkeyPatch) -> None:
    # A new guide is untracked until committed and docs/ is outside the
    # pre-push pathspec, so a tracked-only scan let its bare build land
    # unseen until a later suite run failed for everyone. Point the
    # scanner at a throwaway repo in tmp_path: writing the probe into
    # the real tree's docs/ made the file visible to concurrent xdist
    # workers' bare-build scans (a bare build in the probe text) and a
    # killed/concurrent run left docs/.probe-*.md for `make check`'s
    # untracked refusal -- flakes depending on worker scheduling.
    repo = tmp_path / "repo"
    (repo / "docs").mkdir(parents=True)
    subprocess.run(["git", "init", "-q"], cwd=repo, check=True, timeout=60)
    probe = repo / "docs" / "probe-untracked-build-guide.md"
    probe.write_text("# Probe\n\nRun: cmake --build build\n", encoding="utf-8")
    monkeypatch.setattr("test_build_modes.ROOT", repo)
    _BUILD_TEXT_FILES_CACHE.clear()
    _BUILD_TEXT_CACHE.clear()
    try:
        rels = {p.relative_to(repo).as_posix() for p in _build_text_files()}
        assert "docs/probe-untracked-build-guide.md" in rels
        # Ignored files stay out: --exclude-standard is the only thing
        # keeping gitignored scratch out of the scanned set.
        (repo / ".gitignore").write_text("docs/ignored-guide.md\n", encoding="utf-8")
        (repo / "docs" / "ignored-guide.md").write_text("cmake --build build\n", encoding="utf-8")
        _BUILD_TEXT_FILES_CACHE.clear()
        _BUILD_TEXT_CACHE.clear()
        rels = {p.relative_to(repo).as_posix() for p in _build_text_files()}
        assert "docs/ignored-guide.md" not in rels
        assert "docs/probe-untracked-build-guide.md" in rels
    finally:
        _BUILD_TEXT_FILES_CACHE.clear()
        _BUILD_TEXT_CACHE.clear()


def test_cmake_build_detection_covers_spelling_variants() -> None:
    # Quoted, wrapped, unevenly spaced, and `=` forms invoke the same
    # bare-build default as `cmake --build build`; each bare form must be
    # caught, each Release form (space or `=`) must pass, and messages
    # quoting a build must stay unchecked.
    bare = [
        "cmake --build build",
        '"cmake" --build build',
        "cmake  --build build",
        '"${CMAKE_COMMAND}" --build build',
        "$(CMAKE_COMMAND) --build build",
        "cmake --build=build",
        "cmake --build build --config Debug",
        "echo done; cmake --build build",
        "true && cmake --build build",
        'echo "$(cmake --build build)"',
        'echo "`cmake --build build`"',
    ]
    for line in bare:
        assert _is_invocation(line, "docs/build.md"), line
        segments = _invocation_segments(line, "docs/build.md")
        assert segments and all(not _names_release(s) for s in segments), line
    released = [
        "cmake --build build --config Release",
        "cmake --build build --config=Release",
        '"${CMAKE_COMMAND}" --build build --config Release',
        'cmake --build build --config "Release"',
        "cmake --build build --config 'Release'",
        'echo "$(cmake --build build --config Release --parallel 8)"',
    ]
    for line in released:
        assert _is_invocation(line, "docs/build.md"), line
        segments = _invocation_segments(line, "docs/build.md")
        assert segments and all(_names_release(s) for s in segments), line
    # Flags credit only their own segment: a later echo or comment naming
    # Release/--parallel, or a second released build, must not credit an
    # earlier bare build on the same line.
    mixed = [
        "cmake --build build; echo use --config Release --parallel 8",
        "cmake --build build # --config Release --parallel 8",
        "cmake --build build && echo --config Release --parallel 8 done",
        "cmake --build build --target x; cmake --build build2 --config Release --parallel 8",
        "cmake --build build --config Release --parallel 8; cmake --build build2",
        "echo x | cmake --build build",
        "cmake --build build --config Release; cmake --build build2 --parallel 8",
        "cmake --build build & echo --config Release --parallel 8 done",
    ]
    for line in mixed:
        segments = _invocation_segments(line, "docs/build.md")
        assert segments, line
        assert not all(_names_release(s) and _names_parallel(s) for s in segments), line
    assert _names_release("cmake --build build --config Release")
    assert not _names_release("cmake --build build --config ReleaseX")
    # Last `--config` wins: naming Release first does not credit a
    # later Debug. A quoted separator stays inside its echo argument.
    assert not _names_release("cmake --build b --config Release --config Debug")
    assert not _is_invocation('echo "a; cmake --build build"', "docs/build.md")
    # An escaped quote keeps the separator quoted (`echo "a\"; ..."` prints
    # the `;`), so nothing here runs; judged naively it judged the text
    # after the `;` as a bare build.
    assert not _is_invocation('echo "a\\"; cmake --build build"', "docs/build.md")
    assert not _plain_segments('echo "a; cmake -B build"', "docs/build.md")
    assert _plain_segments("echo done; cmake -B build", "docs/build.md")
    assert _plain_segments("echo done && cmake -B build", "docs/build.md")
    assert not _is_invocation('echo "cmake --build build"', "scripts/gate.sh")
    # Command substitution runs what echo prints: a bare configure inside
    # `$(...)` is an invocation, and the released spelling passes judged
    # by its own flags.
    bare_conf = _plain_segments('echo "$(cmake -B build)"', "docs/build.md")
    assert bare_conf and not _names_release_configure(bare_conf[0])
    released_conf = _plain_segments(
        'echo "$(cmake -B build -DCMAKE_BUILD_TYPE=Release)"', "docs/build.md"
    )
    assert released_conf and _names_release_configure(released_conf[0])
    assert not _is_invocation("# plain `cmake --build build` cannot", "CMakeLists.txt")
    # A backslash continuation may split a token mid-token: the shell joins
    # `--bui\` + `ld` into one word `--build`, so the joined line must be
    # checked (a space join read it as two tokens and no build matched).
    split_lines = _cmake_build_lines("cmake --bui\\\nld build --config Release")
    assert split_lines, "mid-token continuation escaped detection"
    assert _names_release(split_lines[0])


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
    msg = f"unterminated add_custom_target({target}"
    raise AssertionError(msg)


def _strip_cmake_comments(body: str) -> str:
    # CMake strips `#` to end-of-line before parsing arguments, including
    # inside a parenthesised invocation. A keyword that appears only in a
    # comment (e.g. on the add_custom_target line after #) is not an
    # argument and must not credit the check.
    return "\n".join(line.split("#", 1)[0] for line in body.splitlines())


def test_verify_and_format_targets_stay_off_default_build() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    for target in ("clang-format", "final"):
        # Balanced-paren scan: the old non-greedy regex stopped at the first
        # `)\n` -- e.g. inside `add_custom_target(final COMMAND ...)` the
        # `verify ...` args contain no paren, but any parenthesised arg
        # would truncate the body and could hide a missing EXCLUDE_FROM_ALL
        # (or credit one belonging to a later target).
        assert "EXCLUDE_FROM_ALL" in _strip_cmake_comments(
            _custom_target_body(text, target)
        ), target


# Custom targets whose output feeds a deliverable stay on the default build
# (named via add_dependencies); every other custom target is on-request only.
_DELIVERABLE_CUSTOM_TARGETS = {"goldtl_ctl_locale", "goldtl_resource"}


def test_on_request_custom_targets_stay_off_default_build() -> None:
    # Scan every build file, not a hand-kept name list: a new utility target
    # (verify, format, ...) spelled without EXCLUDE_FROM_ALL would run on
    # every plain build unless its author opted in loudly. Balanced-paren
    # scan per target (see above) so a flag on a later target cannot credit
    # an earlier one.
    offenders: list[str] = []
    seen: set[str] = set()
    for path in (ROOT / "CMakeLists.txt", *sorted((ROOT / "cmake").glob("*.cmake"))):
        text = path.read_text(encoding="utf-8")
        for match in re.finditer(r"\badd_custom_target\(\s*([A-Za-z0-9_.-]+)", text):
            target = match.group(1)
            seen.add(target)
            if target in _DELIVERABLE_CUSTOM_TARGETS:
                continue
            if "EXCLUDE_FROM_ALL" not in _strip_cmake_comments(_custom_target_body(text, target)):
                offenders.append(f"{path.relative_to(ROOT).as_posix()}: {target}")
    assert {"clang-format", "final"} <= seen, seen
    assert not offenders, "on-request custom targets without EXCLUDE_FROM_ALL: " + ", ".join(
        offenders
    )


def test_debug_mode_refused_in_every_generator_shape() -> None:
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    # Single-config: any CMAKE_BUILD_TYPE other than Release is refused
    # (Debug /Od, RelWithDebInfo /Zi+/debug, MinSizeRel /O1 all change the
    # shipped bytes). The check must not special-case Debug alone.
    assert 'NOT CMAKE_BUILD_TYPE STREQUAL "Release"' in text
    # Multi-config: CMAKE_BUILD_TYPE is empty; the refusal must test the
    # CMAKE_CONFIGURATION_TYPES list (remove Release, refuse the rest). A
    # literal "$<CONFIG>" comparison is a generator expression -- always
    # false at configure time, so FIND-for-Debug alone missed the others.
    assert "CMAKE_CONFIGURATION_TYPES" in text
    assert '"$<CONFIG>" STREQUAL "Debug"' not in text
    assert "REMOVE_ITEM _rebrew_bad_config Release" in text
    # The cache dropdown must not invite a refused config.
    assert "PROPERTY STRINGS Release)" in text
    assert "RelWithDebInfo MinSizeRel" not in text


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
    for raw_line in result.stdout.splitlines():
        line = raw_line.strip()
        if "::" not in line:
            continue
        file_part, _, node = line.partition("::")
        # Class-qualified ids (Class::test_x) collect the same test_x method.
        collected.add((file_part.strip(), node.strip().split("::")[-1].split("[", 1)[0]))
    declared: list[tuple[str, str]] = []
    # pytest collects recursively under testpaths (`tests`) and both file
    # spellings (`test_*.py`, `*_test.py`); a non-recursive `test_*.py`
    # glob missed a nested or suffixed file whose tests ran nowhere.
    test_files = sorted(
        set((ROOT / "tests").rglob("test_*.py")) | set((ROOT / "tests").rglob("*_test.py")),
        key=str,
    )
    for test_path in test_files:
        if "__pycache__" in test_path.parts:
            continue
        rel = test_path.relative_to(ROOT).as_posix()
        module_tree = ast.parse(test_path.read_text(encoding="utf-8"), filename=str(test_path))
        declared.extend(
            (rel, ast_node.name)
            for ast_node in ast.walk(module_tree)
            if isinstance(ast_node, ast.FunctionDef | ast.AsyncFunctionDef)
            and ast_node.name.startswith("test_")
        )
    # A file-level match proves only that one test in the file ran. A second
    # test_ function, a class method pyproject filters, or a duplicate name
    # shadowed by a later definition collects nowhere while the old check
    # still passed; compare every declared test name. Keep declared a list:
    # a set collapses a shadowed duplicate onto the surviving definition,
    # so the shadowed copy looked collected and the check passed vacuously.
    missing = sorted(
        f"{label}::{name}" for label, name in declared if (label, name) not in collected
    )
    duplicates = sorted(
        f"{label}::{name}" for (label, name) in set(declared) if declared.count((label, name)) > 1
    )
    assert not duplicates, f"duplicate test definitions (later shadows earlier): {duplicates}"
    assert not missing, f"declared tests collected nowhere: {missing}"


def test_make_lint_propagates_cmake_lint_failure(tmp_path: Path) -> None:
    # `A && B || echo` would print "not found" and exit 0 when B fails;
    # the recipe must dispatch explicitly and exit nonzero instead.
    fake = tmp_path / "pre-commit"
    fake.write_text("#!/bin/sh\nexit 7\n", encoding="utf-8")
    fake.chmod(0o755)
    # `make lint` now fails closed when shellcheck is absent; fake it so the
    # cmake-lint dispatch (not the shellcheck guard) is what fails here.
    fake_sc = tmp_path / "shellcheck"
    fake_sc.write_text("#!/bin/sh\nexit 0\n", encoding="utf-8")
    fake_sc.chmod(0o755)
    # Fake `uv` too: a real ruff/black/ty/c89 failure in an earlier `make lint`
    # stage also exits nonzero and stops the recipe before the cmake-lint line,
    # so the old real-uv run failed on any unrelated lint drift while proving
    # nothing about the dispatch. A passing fake uv means the only failure
    # left is the pre-commit exit 7, surfacing as `Error 7` at the lint target.
    # The fake must fail loudly on any unexpected argv: test_gate's fake uv
    # exits 99 on unknown shapes, and silently exit 0 would let a new recipe
    # stage pass this test without ever running.
    fake_uv = tmp_path / "uv"
    fake_uv.write_text(
        "#!/bin/sh\n"
        'if test "$1 $2 $3 $4" = "run --no-sync --frozen --extra"; then exit 0; fi\n'
        'if test "$1 $2 $3 $4" = "run --no-sync --frozen python"; then exit 0; fi\n'
        'echo "fake uv: unexpected argv: $*" >&2\nexit 99\n',
        encoding="utf-8",
    )
    fake_uv.chmod(0o755)
    env = dict(os.environ)
    env["PATH"] = f"{tmp_path}{os.pathsep}{env['PATH']}"
    env["UV"] = str(fake_uv)
    result = subprocess.run(
        ["make", "lint"], cwd=ROOT, capture_output=True, text=True, env=env, check=False
    )
    assert result.returncode != 0, result.stdout + result.stderr
    # Attribution: with every earlier stage faked to pass, `Error 7` can only
    # come from the pre-commit dispatch on the cmake-lint line.
    assert "skipping cmake-lint" not in result.stdout + result.stderr
    assert "fake uv: unexpected argv" not in result.stdout + result.stderr
    assert "Error 7" in result.stdout + result.stderr


def test_every_uv_run_in_gate_scripts_is_frozen_and_nosync() -> None:
    # `uv run` without --no-sync may silently resync .venv to a drifted
    # manifest. Gate scripts and the pre-push hook run unattended against
    # the pinned tree, so every `uv run` there needs BOTH flags; the
    # Makefile `setup` target is the one deliberate exception (it syncs).
    offenders: list[str] = []
    seen_uv_runs = 0
    for path in (ROOT / "scripts/gate.sh", ROOT / ".githooks/pre-push"):
        # Join backslash continuations first: flags on the following line
        # belong to the same invocation. A per-line scan flags a wrapped
        # call whose flags wrapped (false failure) and, worse, passes a
        # wrapped call whose first line carries both flags only by luck of
        # another token while the continuation drops --no-sync.
        lines = path.read_text(encoding="utf-8").splitlines()
        logical: list[tuple[int, str]] = []
        buf, start = "", 1
        for number, raw in enumerate(lines, 1):
            if not buf:
                start = number
            buf += raw.rstrip("\\") + " "
            if not raw.rstrip().endswith("\\"):
                logical.append((start, buf))
                buf = ""
        if buf:
            logical.append((start, buf))
        for line_number, raw_stripped in logical:
            stripped = raw_stripped.strip()
            if stripped.startswith("#"):
                continue
            if "uv run" not in stripped:
                continue
            seen_uv_runs += 1
            if "--frozen" not in stripped or "--no-sync" not in stripped:
                offenders.append(f"{path.name}:{line_number}: {stripped}")
    # seen counters: a returncode-style `assert not offenders` passed
    # vacuously if the scan matched nothing (comment prefix or a
    # reformatted invocation). Bug let through: `uv run rebrew` without
    # --no-sync in gate.sh silently resyncs .venv to a drifted manifest.
    assert seen_uv_runs >= 6, seen_uv_runs
    assert not offenders, offenders


def test_hermetic_env_is_pinned_in_entry_points() -> None:
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "export LC_ALL := C" in makefile
    assert "export TZ := UTC" in makefile
    assert "export PYTHONHASHSEED := 0" in makefile
    # Pinned rebrew rejects SOURCE_DATE_EPOCH with wibo, so the Makefile
    # wibo lane unexports it instead of pinning 0 (wine steps set it).
    assert "unexport SOURCE_DATE_EPOCH" in makefile
    assert "export SOURCE_DATE_EPOCH ?=" not in makefile
    # Hard pin, not ?= : an inherited wine/host runner stamps objects from
    # the caller's clock, so `make`-driven compiles must ignore it like
    # the CMake compiler launcher does (gate.sh honours an explicit opt-in).
    assert "export REBREW_RUNNER := wibo" in makefile
    for path in ("scripts/gate.sh", ".githooks/pre-push"):
        text = (ROOT / path).read_text(encoding="utf-8")
        assert "LC_ALL=C TZ=UTC PYTHONHASHSEED=0" in text, path
        assert 'SOURCE_DATE_EPOCH="${SOURCE_DATE_EPOCH:-0}"' in text, path
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert 'set(ENV{LC_ALL} "C")' in cmake
    assert 'set(ENV{TZ} "UTC")' in cmake
    assert 'set(ENV{PYTHONHASHSEED} "0")' in cmake
    assert "list(SORT rebrew_sources)" in cmake


def test_make_invocations_are_pinned_or_setup_only() -> None:
    # Every Makefile `run` invocation must name both flags or be the setup
    # line: the sync target's --frozen-only `rebrew --version` probe after
    # an explicit `uv sync --frozen` is the deliberate exception, and no
    # other recipe line may drift unfrozen or syncing (`$(UV) run` has no
    # `uv run` substring, so a substring check never saw these lines).
    offenders: list[str] = []
    seen_runs = 0
    for line_number, line in enumerate(
        (ROOT / "Makefile").read_text(encoding="utf-8").splitlines(), 1
    ):
        stripped = line.strip()
        if stripped.startswith("#"):
            continue
        if " run " not in stripped or ("uv run" not in stripped and "$(UV) run" not in stripped):
            continue
        seen_runs += 1
        if "--extra dev" in stripped:
            both = "--frozen" in stripped and "--no-sync" in stripped
        elif "run --frozen rebrew --version" in stripped:
            both = True  # setup target, after its explicit `uv sync --frozen`
        elif "run --no-sync --frozen python" in stripped:
            both = True
        else:
            both = "--frozen" in stripped and "--no-sync" in stripped
        if not both:
            offenders.append(f"Makefile:{line_number}: {stripped}")
    # seen_runs: without it a reformatted `$(UV) run` line (e.g. tabs
    # changed so " run " no longer matches) silently exits the scan and
    # `assert not offenders` passes on an empty sample.
    assert seen_runs >= 10, seen_runs
    assert not offenders, offenders


def test_dev_extras_are_exactly_pinned() -> None:
    # Floating `>=` in pyproject silently permits `uv lock` to drift the
    # dev toolchain; the lockfile must be reproducible from the manifest.
    import tomllib

    pyproject = tomllib.loads((ROOT / "pyproject.toml").read_text(encoding="utf-8"))
    dev = pyproject["project"]["optional-dependencies"]["dev"]
    assert dev
    assert all("==" in req for req in dev), dev
    # binsync extra floated on `rebrew[binsync]`; the version must be pinned
    # like every other extra so a lock refresh cannot drift it silently.
    binsync = pyproject["project"]["optional-dependencies"]["binsync"]
    assert binsync and all("==" in req for req in binsync), binsync
    dashboard = pyproject["project"]["optional-dependencies"]["dashboard"]
    assert dashboard and all("==" in req for req in dashboard), dashboard


def test_pytest_keeps_every_duration() -> None:
    text = (ROOT / "pyproject.toml").read_text(encoding="utf-8")
    assert 'addopts = "-ra --durations=10 -n auto --dist loadfile"' in text


def test_setup_warms_cmake_lint_cache_before_offline_use() -> None:
    # The cmake-lint hook runs `uvx --offline`; on a cold cache it fails with
    # "cmakelang was not found in the cache". `make setup` must warm the cache
    # online once, and fail fast (not after syncing) if uv/pre-commit missing.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "cmakelang==0.6.13 cmake-lint --version" in makefile
    assert makefile.index("command -v $(UV)") < makefile.index("sync --frozen --extra dev")
    assert makefile.index("command -v pre-commit") < makefile.index("sync --frozen --extra dev")
    # Fresh-clone setup must fail fast naming the native prerequisites
    # (docker daemon, unshare backend) instead of syncing a Python env
    # that then dies deep inside a toolchain build.
    assert "docker info" in makefile
    assert "unshare --user --map-root-user true" in makefile
    assert makefile.index("docker info") < makefile.index("sync --frozen --extra dev")
    # Native builds also die without cmake / the sibling toolchain checkout;
    # setup must name both before syncing, not pass setup and fail at
    # configure/toolchain-build time.
    assert "command -v cmake" in makefile
    assert "recompile-toolchains checkout not found" in makefile
    assert makefile.index("REBREW_TOOLCHAINS_DIR") < makefile.index("sync --frozen --extra dev")


def test_test_and_lint_name_setup_when_dev_env_missing() -> None:
    # `--no-sync` runs against a possibly unsynced .venv; without a preflight
    # the failure is uv's cryptic `Failed to spawn: pytest`, not the remedy.
    # The remedy is the lighter Python-only target: docker/unshare probes
    # only block `make test`/`make lint` when the hint sends the reader there.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "run 'make setup-python' first" in makefile
    # bash -n takes one file (gate.sh loops); lint must loop too, not pass both.
    assert 'for sh in scripts/gate.sh .githooks/pre-push; do bash -n "$$sh"' in makefile


def test_single_test_file_runs_serially() -> None:
    # A narrowed FILE= must not pay xdist worker startup: `make test`
    # serialises (-n 0) whenever FILE is not the whole `tests` path,
    # while the whole suite keeps the pyproject -n auto parallel run.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert '[ "$(FILE)" = "tests" ]' in makefile
    assert "-n 0 $(FILE)" in makefile
    build = (ROOT / "docs/build.md").read_text(encoding="utf-8")
    assert "runs serially (`-n 0`)" in build
    contrib = (ROOT / "CONTRIBUTING.md").read_text(encoding="utf-8")
    assert "runs serially (`-n 0` in the" in contrib


def test_gate_recovery_hint_works_on_cmake_319() -> None:
    # docs/build.md and CMakeLists.txt require CMake 3.21+ (the version
    # --toolchain first shipped in). The gate's restore hint must use
    # -DCMAKE_TOOLCHAIN_FILE (the documented equivalent) and name the
    # server flags, or a contributor copying defaults rebuilds the
    # wrong tree from the hint.
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert "--toolchain cmake/" not in gate
    assert "-DCMAKE_TOOLCHAIN_FILE=" in gate
    assert "-DREBREW_BUILD_SERVER=ON" in gate


def test_configure_names_missing_reference_binary() -> None:
    # Fresh-clone configure without original/ must name the missing file and
    # remedy, not die with "Child return code: 2" over a JSON blob.
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert "missing reference binary for enabled target(s)" in cmake
    assert "docs/build.md#reference-inputs" in cmake
    for rel in (
        "original/Server/server.dll",
        "original/Europa1400Gold_TL.exe",
    ):
        assert rel in cmake, rel


def test_make_lint_runs_gate_configs_parse() -> None:
    # The gate-configs hook validates .clang-format/.clang-tidy/pyproject/
    # Makefile/TOML stores on commit; make lint is the documented
    # whole-tree check, so it must run the same parse instead of letting
    # a broken config pass locally and fail only at commit time.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "scripts/check_gate_configs.py" in makefile


def test_make_check_stops_on_lint_failure() -> None:
    # Recipe lines run unconditionally in order; prerequisites make
    # make stop before the ~45s suite when lint fails.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "check: lint fmt-c-check test ##" in makefile
    assert "$(MAKE) lint" not in makefile
    assert "$(MAKE) test" not in makefile


def test_setup_python_skips_native_probes() -> None:
    # Python-only loops must not fail on missing docker/unshare: setup-python
    # syncs+installs hooks like setup, setup keeps the native probes before
    # the sync, and both docs name the Python-only path. make check must not
    # claim the staged-only hooks it never runs.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    python_target = makefile.split("setup-python:")[1].split("\n\n")[0]
    assert "sync --frozen --extra dev" in python_target
    # Recipe lines only: the target's ## doc names what it skips.
    recipe = "\n".join(line for line in python_target.splitlines() if line.startswith("\t"))
    assert "docker" not in recipe
    assert "unshare --user" not in recipe
    assert "command -v cmake" not in recipe
    assert "REBREW_TOOLCHAINS_DIR" not in recipe
    # clang-format/clang-tidy serve only the staged C hooks; make test/lint
    # never invoke them, so setup-python must not probe them either (the
    # commit hook names them when a C file is staged).
    assert "clang-format" not in recipe
    assert "clang-tidy" not in recipe
    assert makefile.index("docker info") < makefile.index("sync --frozen --extra dev")
    assert "NOT in make check" in makefile
    build = (ROOT / "docs/build.md").read_text(encoding="utf-8")
    assert "make setup-python" in build
    contrib = (ROOT / "CONTRIBUTING.md").read_text(encoding="utf-8")
    assert "make setup-python" in contrib


def test_documented_setup_is_single_dev_sync() -> None:
    # docs/build.md must not send a fresh clone through a dev-less sync first.
    build = (ROOT / "docs/build.md").read_text(encoding="utf-8")
    assert "make setup" in build
    assert "\nuv sync --frozen\n" not in build
    contrib = (ROOT / "CONTRIBUTING.md").read_text(encoding="utf-8")
    assert "shellcheck" in contrib


def test_fmt_c_check_tolerates_spaces_renames_and_deletions(tmp_path: Path) -> None:
    # Porcelain `cut -c4-` fed clang-format `old -> new` for renames, a
    # deleted path, and split tokens for names with spaces (`xargs:
    # unmatched double quote`); `-z` + `--diff-filter=d` keeps real
    # paths only. Pin the shape, then run it on a spaced file.
    # Run in an isolated repo: the real tree's `git diff HEAD` sweeps in
    # unrelated uncommitted C edits (and concurrent runs collide on one
    # shared probe path), so a pass/fail here proved nothing about this
    # recipe alone.
    import shutil as _shutil

    # Text pins first: they need no clang-format and must run on every
    # host. Skipping above them made a clang-format-less CI leg report
    # this test skipped while the recipe shape went completely
    # unproven -- dropping --diff-filter=d or re-adding cut -c4- passed.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "--diff-filter=d" in makefile
    # --no-renames: rename detection collapses a rename to the new path
    # only (old path vanishes silently); without it a renamed-in file
    # whose old path a check still reads is missed by the name list.
    assert "git diff --no-renames HEAD --name-only" in makefile
    assert "git ls-files --others --exclude-standard -z" in makefile
    assert "xargs -0 -r clang-format" in makefile
    assert "cut -c4-" not in makefile
    if _shutil.which("clang-format") is None:
        import pytest

        pytest.skip("clang-format not available; fmt-c-check unavailable")
    _shutil.copy2(ROOT / "Makefile", tmp_path / "Makefile")
    _shutil.copy2(ROOT / ".clang-format", tmp_path / ".clang-format")
    (tmp_path / "src").mkdir()
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True)
    subprocess.run(["git", "add", "-A"], cwd=tmp_path, check=True)
    subprocess.run(
        ["git", "-c", "user.email=t@t", "-c", "user.name=t", "commit", "-qm", "init"],
        cwd=tmp_path,
        check=True,
    )
    probe = tmp_path / "src" / "fmt probe.c"
    probe.write_text("int x;\n", encoding="utf-8")
    result = subprocess.run(
        ["make", "fmt-c-check"], cwd=tmp_path, capture_output=True, text=True, check=False
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert "fmt probe.c" in result.stdout
    # A misformatted file must fail, not silently pass: `int  x;` is a
    # clang-format violation under this style, so --dry-run --Werror
    # exits nonzero. A recipe that dropped --Werror (or fed clang-format
    # no files) would pass here while checking nothing.
    probe.write_text("int  x;\n", encoding="utf-8")
    bad = subprocess.run(
        ["make", "fmt-c-check"], cwd=tmp_path, capture_output=True, text=True, check=False
    )
    assert bad.returncode != 0, bad.stdout + bad.stderr
    assert "fmt probe.c" in bad.stdout + bad.stderr
    clients = (ROOT / "cmake" / "clients.cmake").read_text(encoding="utf-8")
    assert "llvm-ar not found" in clients
    assert "apt-get install llvm" in clients


def test_gate_uses_pinned_python3() -> None:
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert ".venv/bin/python" in gate
    assert 'PYTHON3="$(command -v python3' in gate
    # bare python3 adapters must go through the pinned variable (tests pin PATH python3)
    assert '"${PYTHON3:-python3}"' in gate


def test_gate_refuses_unpinned_path_rebrew() -> None:
    # With no REBREW_BIN/uv/.venv, gate.sh formerly fell through to whatever
    # `rebrew` was on PATH (unpinned) or exported it as REBREW_EXECUTABLE
    # for CMake. Like CMake, it must fail closed naming the setup remedy.
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert "command -v rebrew" not in gate
    assert "pinned rebrew not found" in gate
    assert "run 'make setup' first" in gate
    assert "return 127" in gate


def test_sdk_inputs_verified_at_configure() -> None:
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert "verify-sdk-inputs.cmake" in cmake
    sdk = (ROOT / "cmake/verify-sdk-inputs.cmake").read_text(encoding="utf-8")
    for rel in ("d3dx8.lib", "d3d8.lib", "kernel32.lib"):
        assert rel in sdk, rel
    assert "SHA256" in sdk


def test_source_date_epoch_default_pinned() -> None:
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert 'set(ENV{SOURCE_DATE_EPOCH} "0")' in cmake
    # The compile launcher must unset SOURCE_DATE_EPOCH itself: pinned
    # rebrew rejects it with the wibo runner, so an inherited host/outer
    # value would fail every compile instead of stamping objects.
    assert "--unset=SOURCE_DATE_EPOCH;LC_ALL=C;TZ=UTC;PYTHONHASHSEED=0;REBREW_RUNNER=wibo" in cmake
    assert "SOURCE_DATE_EPOCH=0;REBREW_RUNNER=wibo" not in cmake


def test_cmake_refuses_unpinned_host_rebrew() -> None:
    # A bare host `rebrew` on PATH is unpinned (uv.lock pins the version);
    # CMakeLists must refuse it like the toolchain file does, naming the
    # setup remedy instead of silently building with a foreign tool.
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert "find_program(REBREW_BIN rebrew" not in cmake
    assert ".venv/bin/rebrew" in cmake
    assert "run 'make setup'" in cmake


def test_toolchain_prefers_checkout_venv_rebrew() -> None:
    # A bare `cmake` configure (no `uv run`, so no .venv on PATH) must still
    # resolve the frozen-venv rebrew; any host rebrew on PATH may be a
    # different version whose schema/images differ from uv.lock.
    text = (ROOT / "cmake/toolchain-rebrew-msvc.cmake").read_text(encoding="utf-8")
    assert "${CMAKE_CURRENT_LIST_DIR}/../.venv/bin/rebrew" in text
    # REBREW_EXECUTABLE explicit override stays first.
    assert text.index("REBREW_EXECUTABLE") < text.index(".venv/bin/rebrew")
    # No PATH fallback: a bare host rebrew is unpinned and refuses with the
    # setup remedy, like CMakeLists.txt's REBREW_BIN resolution.
    assert "find_program(_REBREW_EXECUTABLE" not in text
    assert "run 'make setup'" in text


def test_link_launcher_pins_full_hermetic_env() -> None:
    # RULE_LAUNCH_LINK runs in the build shell, where the configure-time
    # ENV pins do not persist; a launcher naming only runner/epoch inherits
    # the caller's LC_ALL/TZ/PYTHONHASHSEED into the link driver.
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert (
        "LC_ALL=C TZ=UTC PYTHONHASHSEED=0 REBREW_RUNNER=wine SOURCE_DATE_EPOCH=${link_epoch}"
        in cmake
    )


def test_custom_driver_commands_pin_runner_and_epoch() -> None:
    # The CTL compile and RC compile run outside the compiler launcher, so
    # they must pin REBREW_RUNNER themselves; an inherited runner or host
    # clock would stamp those objects nondeterministically. Pinned rebrew
    # rejects SOURCE_DATE_EPOCH with wibo, so the CTL lane unsets it; only
    # the docker RC step (host wine rc.exe) pins a real epoch.
    clients = (ROOT / "cmake/clients.cmake").read_text(encoding="utf-8")
    assert "--unset=SOURCE_DATE_EPOCH" in clients
    assert "REBREW_RUNNER=wibo SOURCE_DATE_EPOCH=0" not in clients
    # Full hermetic env, not just runner: `cmake -E env` inherits the
    # rest of the build shell's environment.
    assert "LC_ALL=C TZ=UTC PYTHONHASHSEED=0 REBREW_RUNNER=wibo" in clients
    # The RC step runs inside docker: the pins must be `-e` container env,
    # because a host-side `cmake -E env` never reaches the container.
    assert "-e SOURCE_DATE_EPOCH=0 -e LC_ALL=C -e TZ=UTC" in clients
    # REBREW_CMAKE_AR_COMMAND backs the export .lib stamps (server.cmake
    # re-pins the epoch there, but plain archives go through
    # rules-rebrew-msvc.cmake), so both ar paths must carry the hermetic
    # env; the rule file formerly wrapped neither and stamped plain
    # archives from the build shell's clock.
    toolchain = (ROOT / "cmake/toolchain-rebrew-msvc.cmake").read_text(encoding="utf-8")
    ar_command = toolchain.split("set(REBREW_CMAKE_AR_COMMAND", 1)[1].split(")", 1)[0]
    assert "-E env" in ar_command and "--unset=SOURCE_DATE_EPOCH" in ar_command
    assert "SOURCE_DATE_EPOCH=0" not in ar_command
    assert "REBREW_RUNNER=wibo" in ar_command
    rules = (ROOT / "cmake/rules-rebrew-msvc.cmake").read_text(encoding="utf-8")
    assert "--unset=SOURCE_DATE_EPOCH LC_ALL=C TZ=UTC PYTHONHASHSEED=0 REBREW_RUNNER=wibo " in rules
    assert "<CMAKE_AR> build driver lib --" in rules
    assert 'string(REPLACE "<CMAKE_AR>" "${archive_command}"' in rules


def test_custom_commands_depend_on_their_tools() -> None:
    # A custom command that omits its tool from DEPENDS keeps a stale
    # output after the tool changes: XP extraction (llvm-ar), the CTL
    # compile and export stamps (pinned rebrew), and the rc compile
    # (docker) must all name their executables.
    clients = (ROOT / "cmake/clients.cmake").read_text(encoding="utf-8")
    assert '"${PROJECT_SOURCE_DIR}/cmake/extract-xp-objects.cmake"' in clients
    assert '"${_GOLDTL_LLVM_AR}"' in clients
    assert '"${REBREW_BIN}"' in clients
    assert '"${REBREW_DOCKER_BIN}"' in clients
    server = (ROOT / "cmake/server.cmake").read_text(encoding="utf-8")
    assert '"${REBREW_BIN}"' in server


def test_build_records_buildinfo_manifest() -> None:
    # Configure must record the toolchain versions and pinned-input hashes
    # so a rebuild can be attempted faithfully; no recorded environment
    # would leave reproducibility untestable.
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert "rebrew-buildinfo.txt" in cmake
    assert "CMAKE_C_COMPILER_VERSION" in cmake
    assert "uv.lock" in cmake and "rebrew-project.toml" in cmake
    # Image ID, not only the recipe tag: a rebuilt image under the same
    # tag otherwise left no trace, so no rebuild could be attempted
    # faithfully. Absence records empty (never fatal at configure).
    assert "toolchain_image_id=" in cmake
    assert "image inspect" in cmake
    assert "_rebrew_cmake_profile" in cmake


def test_server_export_stamp_and_final_target_pin_hermetic_env() -> None:
    # Server export stamp named only runner/epoch, so the build shell's
    # locale/hash seed reached the LIB driver; the `final` verify target
    # recompiles bare and inherited the caller's runner/clock wholesale.
    server = (ROOT / "cmake/server.cmake").read_text(encoding="utf-8")
    assert (
        "LC_ALL=C TZ=UTC PYTHONHASHSEED=0 REBREW_RUNNER=wine "
        '"SOURCE_DATE_EPOCH=${export_epoch}"' in server
    )
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert "--unset=SOURCE_DATE_EPOCH LC_ALL=C TZ=UTC PYTHONHASHSEED=0 REBREW_RUNNER=wibo" in cmake
    # Buildinfo names the pinned rebrew release the helpers ran, not only
    # the uv.lock hash that implies it.
    assert '"${_rebrew_venv_bin}" --version' in cmake
    assert "rebrew=${_rebrew_tool_version}" in cmake
    # Buildinfo always carries the rebrew= line (empty on probe failure):
    # a conditional append makes a failed probe indistinguishable from a
    # tree that never configured, when diffing buildinfos across hosts.
    needle = r'file(APPEND "${CMAKE_BINARY_DIR}/rebrew-buildinfo.txt" '
    needle += r'"rebrew=${_rebrew_tool_version}\n")'
    assert needle in cmake
    # No `toolchain image-id` command exists in pinned rebrew 6.118; a
    # probe naming one would always record empty while looking present.
    assert '"${_rebrew_venv_bin}" toolchain image-id' not in cmake


def test_gate_pins_runner_clock() -> None:
    # Gate `rebrew verify` recompiles functions; unset REBREW_RUNNER left
    # the driver on the host backend/clock, so gate verdicts depended on
    # the caller's environment instead of the tree.
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert 'export REBREW_RUNNER="${REBREW_RUNNER:-wibo}"' in gate
    # Pinned rebrew rejects SOURCE_DATE_EPOCH with wibo; the gate lane must
    # unset it (wine link steps set their epoch explicitly).
    assert 'if [ "$REBREW_RUNNER" = "wibo" ]; then' in gate
    assert "unset SOURCE_DATE_EPOCH" in gate


def test_gate_wine_prefix_is_tree_local() -> None:
    # Default prefix was $HOME/.wine-rebrew: developer-local state the
    # wine-load verdict reads, so a fresh clone/CI runner without that
    # prefix measures differently. Tree-local .scratch is ignored state.
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert ".scratch/wine-rebrew" in gate
    assert "$HOME/.wine-rebrew" not in gate


def test_cmakelang_python_is_patch_pinned() -> None:
    # `--python 3.14` floats to the newest 3.14.x uv resolves that day;
    # cmakelang output need not survive a patch bump unchanged. Every
    # entry point must name the same patch version, no bare 3.14 remains.
    for rel in ("Makefile", ".pre-commit-config.yaml", "scripts/gate.sh", "docs/build.md"):
        text = (ROOT / rel).read_text(encoding="utf-8")
        assert "--python 3.14.10" in text, rel
        assert "--python 3.14 " not in text, rel


def test_toolchain_recipe_clone_is_commit_pinned() -> None:
    # An unpinned clone tracks upstream HEAD: same project commit could
    # build a different compiler image after upstream moved.
    build = (ROOT / "docs/build.md").read_text(encoding="utf-8")
    assert (
        "git -C ../recompile-toolchains checkout 76a3dced0a44424c271df63cefc78dd10a918e8e" in build
    )


def test_setup_verifies_toolchains_pin_not_just_presence() -> None:
    # Presence alone passed setup with any checkout HEAD, so the same
    # project commit could build a different compiler image after
    # upstream moved. `make setup` must compare HEAD to the pinned
    # commit before syncing, naming the checkout remedy.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "rev-parse HEAD" in makefile
    assert "not pinned 76a3dced0a44424c271df63cefc78dd10a918e8e" in makefile
    assert makefile.index("rev-parse HEAD") < makefile.index("sync --frozen --extra dev")
    # setup-python stays probe-free: it must not gain the toolchain check.
    python_target = makefile.split("setup-python:")[1].split("\n\n")[0]
    recipe = "\n".join(line for line in python_target.splitlines() if line.startswith("\t"))
    assert "rev-parse HEAD" not in recipe


def test_custom_commands_use_explicit_only_deps() -> None:
    # Without DEPENDS_EXPLICIT_ONLY, implicit deps on command outputs
    # retrigger the CTL/RC/export stamps on unrelated configures.
    clients = (ROOT / "cmake/clients.cmake").read_text(encoding="utf-8")
    assert clients.count("DEPENDS_EXPLICIT_ONLY") >= 2
    server = (ROOT / "cmake/server.cmake").read_text(encoding="utf-8")
    assert "DEPENDS_EXPLICIT_ONLY" in server


def test_gate_uses_pipefail_without_aborting_on_first_error() -> None:
    # gate.sh deliberately runs without -e: every lane latches rc=1 and
    # the gate prints GATE: FAIL at the end (test_gate_entry_point_*).
    # Adding -e aborts on the first unguarded failure (e.g. `find cmake`
    # in a fake tree) and loses that verdict line. pipefail stays so a
    # piped failure is not masked.
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    assert "set -uo pipefail" in gate
    assert "set -euo pipefail" not in gate


def test_buildinfo_records_clang_format_version() -> None:
    # Buildinfo named cmake/compiler/rebrew but not the host formatter
    # whose version gates the clang-format target (<18 reformats
    # differently); a rebuild elsewhere could not see why output differed.
    cmake = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    assert "clang_format=${_rebrew_clang_format_version}" in cmake
    assert '"${_rebrew_clang_format}" --version' in cmake


def test_documented_uvx_invocations_are_frozen() -> None:
    # Bare `uvx` (docs-only cold-cache warm-up, cmake-format preview,
    # cmake-annotate) resolved the tool environment fresh each run.
    build = (ROOT / "docs/build.md").read_text(encoding="utf-8")
    assert "uvx --python 3.14.10" not in build
    assert "uvx --frozen --python 3.14.10" in build


def test_supp_object_set_verified_at_configure() -> None:
    # clients.cmake links every .obj in supp/; a stray file silently
    # entered the GoldTL image. Configure must fail unless documented set.
    sdk = (ROOT / "cmake/verify-sdk-inputs.cmake").read_text(encoding="utf-8")
    assert "references/dxsdk8/supp" in sdk
    assert "pchintel-2" in sdk
    assert "DX8 supplementary object set mismatch" in sdk


def test_gate_timings_name_build_mode_on_every_line() -> None:
    gate = (ROOT / "scripts/gate.sh").read_text(encoding="utf-8")
    timing_lines = [line for line in gate.splitlines() if "[timing]" in line and "echo" in line]
    assert timing_lines, "no gate timing lines found to pin"
    for line in timing_lines:
        assert "mode=Release-parallel" in line, line


def test_readme_refresh_pins_hermetic_env() -> None:
    # Direct run inherited ambient LC_ALL/TZ/hash seed; SVGs could differ.
    text = (ROOT / "scripts/refresh_readme_status.py").read_text(encoding="utf-8")
    assert '"LC_ALL": "C"' in text
    assert '"PYTHONHASHSEED": "0"' in text
    assert '"SOURCE_DATE_EPOCH": "0"' in text
    assert "check_output(args, text=True, env=env)" in text


def test_pre_push_diff_is_rename_blind_and_covers_stats_inputs() -> None:
    # Pre-push refuses on uncommitted reconstruction inputs, then
    # regenerates stats. With rename detection, a rename can read clean
    # against a pathspec naming one side; --no-renames keeps the
    # deletion visible. Paths it must cover: every input the refresh
    # script reads beyond src/db/layout/rebrew stores -- scripts/
    # already covers scripts/records.toml and the refresh script
    # itself, so only docs/de maps (de_bind_twins inputs the stats
    # date/log paths name) were missing.
    hook = (ROOT / ".githooks/pre-push").read_text(encoding="utf-8")
    assert hook.count("git diff --no-renames --quiet") == 2, hook
    assert " docs/de " in hook
    # scripts/ in the pathspec already covers both; neither path is
    # named again on the set -- line.
    set_line = next(line for line in hook.splitlines() if line.startswith("set -- "))
    assert "scripts/refresh_readme_status.py" not in set_line
    assert "scripts/records.toml" not in set_line


def test_setup_rejects_cmake_below_3_21_before_sync(tmp_path: Path) -> None:
    # `make setup` claimed CMake 3.21+ but only probed existence: a 3.19
    # install passed setup, then CMakeLists.txt's cmake_minimum_required
    # failed at configure time. Run the recipe with a fake old cmake first
    # on PATH; every earlier probe faked to pass, so the version line is
    # the only failure left, and it must fire before any `uv sync`.
    for name in ("clang-format", "clang-tidy", "shellcheck", "docker", "unshare"):
        fake = tmp_path / name
        fake.write_text("#!/bin/sh\nexit 0\n", encoding="utf-8")
        fake.chmod(0o755)
    fake_cmake = tmp_path / "cmake"
    fake_cmake.write_text(
        "#!/bin/sh\n"
        'if test "$1" = "--version"; then echo "cmake version 3.19.0"; exit 0; fi\n'
        "exit 99\n",
        encoding="utf-8",
    )
    fake_cmake.chmod(0o755)
    fake_uv = tmp_path / "uv"
    fake_uv.write_text("#!/bin/sh\necho SYNCED >&2\nexit 99\n", encoding="utf-8")
    fake_uv.chmod(0o755)
    env = dict(os.environ)
    env["PATH"] = f"{tmp_path}{os.pathsep}{env['PATH']}"
    env["UV"] = str(fake_uv)
    result = subprocess.run(
        ["make", "setup"], cwd=ROOT, capture_output=True, text=True, env=env, check=False
    )
    combined = result.stdout + result.stderr
    assert result.returncode != 0, combined
    assert "cmake 3.19 too old (3.21+ required" in combined, combined
    assert "SYNCED" not in combined, combined


def test_setup_names_native_tools_when_absent() -> None:
    # GoldTL configure needs llvm-ar and gate.sh needs wine+mingw; setup
    # previously never probed them, so a Python-only-complete setup still
    # failed first at configure/gate time naming neither remedy here.
    makefile = (ROOT / "Makefile").read_text(encoding="utf-8")
    assert "for tool in llvm-ar 7z cabextract wine i686-w64-mingw32-gcc" in makefile
    assert "sudo apt-get install llvm p7zip-full cabextract wine gcc-mingw-w64-i686" in makefile
    assert makefile.index("llvm-ar") < makefile.index("sync --frozen --extra dev")
    # The Python-only target must stay free of the native probes.
    python_target = makefile.split("setup-python:")[1].split("\n\n")[0]
    recipe = "\n".join(line for line in python_target.splitlines() if line.startswith("\t"))
    assert "llvm-ar" not in recipe
    assert "wine" not in recipe


def test_documented_bootstrap_order_is_runnable() -> None:
    # docs/build.md's first setup block sent a fresh clone to `make setup`,
    # which fails pre-sync without the sibling recompile-toolchains checkout
    # (introduced ~120 lines later under Prepare compiler images), so the
    # documented first command could never succeed as written. The Python-only
    # entry must come first and the pin must be named before it; CONTRIBUTING
    # likewise names the link step for worktrees.
    build = (ROOT / "docs/build.md").read_text(encoding="utf-8")
    section = build.split("## Project environment")[1].split("## Run the Python tests")[0]
    block = section.split("```")[1]
    assert block.index("\nmake setup-python") < block.index("\nmake setup ")
    assert "prepare-compiler-images" in section
    contrib = (ROOT / "CONTRIBUTING.md").read_text(encoding="utf-8")
    assert "scripts/link_worktree_original.py" in contrib
    assert "76a3dce" in contrib

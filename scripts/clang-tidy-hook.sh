#!/bin/sh
set -eu

# The native databases invoke Rebrew as a compiler driver. Pass the
# include paths and preprocessor flags directly to Clang instead.
exec python3 - "$@" <<'PY'
import json
import os
import re
import shlex
import subprocess
import sys
from collections import Counter, defaultdict
from functools import cache
from pathlib import Path
from tempfile import TemporaryDirectory

root = Path.cwd()
filenames = sys.argv[1:]
staged = filenames[:1] == ["--staged"]
if staged:
    filenames = filenames[1:]

@cache
def staged_hunks(name):
    diff = subprocess.check_output(
        ["git", "--literal-pathspecs", "diff", "--cached", "--no-ext-diff", "--no-color", "-U0", "--", name],
        text=True,
    )
    return [
        (int(old_count or 1), int(start), int(count or 1))
        for old_count, start, count in re.findall(
            r"^@@ -\d+(?:,(\d+))? \+(\d+)(?:,(\d+))? @@", diff, re.MULTILINE
        )
    ]

changed_paths = (
    os.fsdecode(subprocess.check_output(
        ["git", "diff", "--cached", "--no-renames", "--name-only", "-z"]
    )).rstrip("\0").split("\0") if staged else []
)
filters = [
    {"name": str(root / name), "lines": ranges}
    for name in changed_paths if name
    if (ranges := [[start, start + count - 1] for _, start, count in staged_hunks(name) if count])
]

flags_by_source = defaultdict(set)
for build in ("build/consolidation-baseline-pp", "build/golddetl", "build/goldde", "build", "build-serverde"):
    database = Path(build) / "compile_commands.json"
    if not database.is_file():
        continue
    for entry in json.loads(database.read_text()):
        directory = Path(entry["directory"])
        flags = []
        profile = ""
        args = iter(shlex.split(entry["command"]))
        for arg in args:
            if arg.startswith("/REBREW_TOOLCHAIN:"):
                profile = arg.split(":", 1)[1]
            if arg.startswith("/FI"):
                flags.extend(("-include", arg[3:] or next(args)))
                continue
            prefix = arg[:2]
            if prefix in ("-D", "/D", "-U", "/U", "-I", "/I"):
                value = arg[2:] or next(args)
                if prefix[1] == "I":
                    value = str((directory / value).resolve())
                flags.append("-" + prefix[1] + value)
        flags_by_source[(directory / entry["file"]).resolve()].add((profile, tuple(flags)))

overlays = TemporaryDirectory(prefix="clang-tidy-sdk-", dir=root / "build")

@cache
def baseline_overlay(sdk_overlay):
    overlay = json.loads(Path(sdk_overlay).read_text()) if sdk_overlay else {"version": 0, "roots": []}
    for i, name in enumerate(changed_paths):
        original = subprocess.run(["git", "show", f"HEAD:{name}"], capture_output=True)
        if original.returncode:
            continue
        snapshot = Path(overlays.name) / f"baseline-{i}"
        snapshot.write_bytes(original.stdout)
        overlay["roots"].append({
            "type": "file",
            "name": str(root / name),
            "external-contents": str(snapshot),
            "use-external-name": False,
        })
    # Keep distinct overlay files for each native SDK context.
    name = f"baseline-{Path(sdk_overlay).name}" if sdk_overlay else "baseline.json"
    path = Path(overlays.name) / name
    path.write_text(json.dumps(overlay))
    return "--vfsoverlay=" + str(path)

@cache
def line_filter_argument():
    # A large commit's filter exceeds the per-argument limit (E2BIG), so pass
    # it through a response file. Single quotes keep the JSON literal.
    argument = "--line-filter=" + json.dumps(filters)
    if "'" in argument:
        sys.exit("clang-tidy hook: a staged path contains a single quote")
    path = Path(overlays.name) / "line-filter.rsp"
    path.write_text("'" + argument + "'\n")
    return "@" + str(path)

def errors(output):
    return re.findall(r"(?m)^.*\b(?:fatal )?error: .*$", output)

compiler_error = re.compile(r"(.+):(\d+):\d+: error: (.+) \[(clang-diagnostic-[\w-]+)\]")

def without_type_lines(message):
    # Unnamed types are described by source position, which shifts with added lines.
    return re.sub(r"(\((?:unnamed|anonymous)[^()]* at [^()]+?):\d+:\d+\)", r"\1)", message)

def unchanged_compiler_errors(output):
    diagnostics = []
    for error in errors(output):
        match = compiler_error.fullmatch(error)
        if not match:
            return None
        file, line, message, check = match.groups()
        path = Path(file).resolve()
        line = int(line)
        try:
            relative = path.relative_to(root).as_posix()
        except ValueError:
            relative = None
        offset = 0
        for old_count, start, count in staged_hunks(relative) if relative in changed_paths else ():
            if start <= line < start + count:
                return None
            if line >= start + max(count, 1):
                offset += old_count - count
        diagnostics.append((path, line + offset, without_type_lines(message), check))
    return Counter(diagnostics)

@cache
def sdk_flags(profile):
    tag = "rebrew/msvc:" + profile.removeprefix("msvc-") + "-win32"
    cache_root = Path(os.environ.get("XDG_CACHE_HOME") or Path.home() / ".cache")
    for metadata in sorted((cache_root / "rebrew/experimental-unshare/images-v2").glob("*/image.json")):
        if tag not in (json.loads(metadata.read_text()).get("RepoTags") or []):
            continue
        for sdk in (metadata.parent / "rootfs/opt").glob("*/VC98/Include"):
            headers = {
                "type": "directory",
                "name": str(sdk),
                "contents": [
                    {"type": "file", "name": path.name, "external-contents": str(path)}
                    for path in sdk.iterdir() if path.is_file()
                ],
            }
            # VC98 header names use Windows case-insensitive lookup.
            overlay = Path(overlays.name) / (profile + ".json")
            overlay.write_text(json.dumps({"version": 0, "case-sensitive": False, "roots": [headers]}))
            return ["--vfsoverlay=" + str(overlay)], [
                "-target", "i686-pc-windows-msvc", "-fms-compatibility-version=12", "-isystem", str(sdk),
            ]
    return [], []

# Use the actual context of a translation unit that includes this header.
header_context = root / "src/Develop/DieGildeAddOn/command/cm_RequestSendCutInfo.c"
failed = False
for name in filenames:
    source = (root / name).resolve()
    if staged and not any(count for _, _, count in staged_hunks(name)):
        continue
    suffix = source.suffix
    contexts = flags_by_source.get(header_context if source == root / "src/Develop/DieGildeAddOn/game/game_data.h" else source)
    # The custom /TP rule in cmake/clients.cmake passes no includes or defines.
    if source == root / "stubs/goldtl/ctl_locale_stubs.cpp":
        contexts = {("", ())}
    if not contexts:
        print(f"{name}: no native compilation command. Configure the target build first.", file=sys.stderr)
        failed = True
        continue
    language = ["-x", "c-header"] if suffix == ".h" else []
    standard = [] if suffix in {".cpp", ".cc", ".cxx"} else ["-std=gnu89"]
    for profile, flags in sorted(contexts):
        overlay_flags, include_flags = sdk_flags(profile) if profile else ([], [])
        command = ["clang-tidy", "--config-file=.clang-tidy"]
        arguments = [
            name, "--", *flags, *include_flags,
            "-m32", "-fms-extensions", "-fms-compatibility", *standard, *language,
        ]
        if not staged:
            result = subprocess.run([*command, *overlay_flags, *arguments])
            failed |= result.returncode != 0
            continue
        arguments.append("-ferror-limit=0")
        result = subprocess.run([
            *command, *overlay_flags, line_filter_argument(), *arguments,
        ], capture_output=True, text=True)
        output = result.stdout + result.stderr
        # Clang compiler errors ignore the line filter. Discount only errors
        # reproduced on HEAD at the same unchanged source line.
        if (
            result.returncode == 1
            and (current := unchanged_compiler_errors(output))
            and subprocess.run(["git", "cat-file", "-e", f"HEAD:{name}"], capture_output=True).returncode == 0
        ):
            sdk_overlay = overlay_flags[0].split("=", 1)[1] if overlay_flags else ""
            baseline = subprocess.run(
                [*command, baseline_overlay(sdk_overlay), *arguments], capture_output=True, text=True,
            )
            baseline_errors = []
            for error in errors(baseline.stdout + baseline.stderr):
                match = compiler_error.fullmatch(error)
                if match:
                    file, line, message, check = match.groups()
                    baseline_errors.append((Path(file).resolve(), int(line), without_type_lines(message), check))
            if not current - Counter(baseline_errors):
                print(f"{name}: unchanged compiler errors reproduced on HEAD. Analysis remains incomplete.")
                continue
        sys.stdout.write(output)
        failed |= result.returncode != 0
sys.exit(failed)
PY

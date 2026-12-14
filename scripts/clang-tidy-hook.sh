#!/bin/sh
set -eu

# The native databases invoke Rebrew as a compiler driver. Pass the
# include paths and preprocessor flags directly to Clang instead.
exec python3 - "$@" <<'PY'
import json
import os
import shlex
import subprocess
import sys
from collections import defaultdict
from functools import cache
from pathlib import Path
from tempfile import TemporaryDirectory

root = Path.cwd()
flags_by_source = defaultdict(set)
for build in ("build/consolidation-baseline-pp", "build", "build-serverde"):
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
for name in sys.argv[1:]:
    source = (root / name).resolve()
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
        result = subprocess.run([
            "clang-tidy", "--config-file=.clang-tidy", *overlay_flags, name, "--", *flags, *include_flags,
            "-m32", "-fms-extensions", "-fms-compatibility", *standard, *language,
        ])
        failed |= result.returncode != 0
sys.exit(failed)
PY

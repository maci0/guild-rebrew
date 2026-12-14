#!/bin/sh
set -eu

# The native databases invoke Rebrew as a compiler driver. Pass the
# include paths and preprocessor flags directly to Clang instead.
exec python3 - "$@" <<'PY'
import json
import shlex
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

root = Path.cwd()
flags_by_source = defaultdict(set)
for build in ("build/consolidation-baseline-pp", "build", "build-serverde"):
    database = Path(build) / "compile_commands.json"
    if not database.is_file():
        continue
    for entry in json.loads(database.read_text()):
        directory = Path(entry["directory"])
        flags = []
        args = iter(shlex.split(entry["command"]))
        for arg in args:
            prefix = arg[:2]
            if prefix in ("-D", "/D", "-U", "/U", "-I", "/I"):
                value = arg[2:] or next(args)
                if prefix[1] == "I":
                    value = str((directory / value).resolve())
                flags.append("-" + prefix[1] + value)
        flags_by_source[(directory / entry["file"]).resolve()].add(tuple(flags))

# Use the actual context of a translation unit that includes this header.
header_context = root / "src/Develop/DieGildeAddOn/command/cm_RequestSendCutInfo.c"
failed = False
for name in sys.argv[1:]:
    source = (root / name).resolve()
    suffix = source.suffix
    contexts = flags_by_source.get(header_context if source == root / "src/Develop/DieGildeAddOn/game/game_data.h" else source)
    # The custom /TP rule in cmake/clients.cmake passes no includes or defines.
    if source == root / "stubs/goldtl/ctl_locale_stubs.cpp":
        contexts = {()}
    if not contexts:
        print(f"{name}: no native compilation command. Configure the target build first.", file=sys.stderr)
        failed = True
        continue
    language = ["-x", "c-header"] if suffix == ".h" else []
    standard = [] if suffix in {".cpp", ".cc", ".cxx"} else ["-std=c89"]
    for flags in sorted(contexts):
        result = subprocess.run([
            "clang-tidy", "--config-file=.clang-tidy", name, "--", *flags,
            "-m32", "-fms-extensions", "-fms-compatibility", *standard, *language,
        ])
        failed |= result.returncode != 0
sys.exit(failed)
PY

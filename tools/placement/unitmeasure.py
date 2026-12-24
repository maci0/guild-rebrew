#!/usr/bin/env python3
"""Compare the functions of a merged unit with the objects of the separate files (on a VM, in the project tree).

    uv run --frozen python tools/placement/unitmeasure.py PLAN MERGED.c [--old TREE] [--base DIR] [--json FILE]

PLAN is the output of `unitmerge.py plan UNIT`. Each file of the plan is compiled alone, MERGED.c as one
object, for every client that has a row. Code bytes and relocation targets have to be equal; string
literals and constants compare by content. Exit 1 when a function differs or an object is missing.

Results: same; names (same code, another symbol); code A>B (code size before and after); missing.
--old names a project tree with the sources from before the merge, so that changed headers count as well.
--base keeps the objects of the separate files, so a second run compiles only the merged file.
"""

import argparse
import collections
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

FLAGS = {
    "GOLD": ["/ML", "/DREBREW_GOLD"],
    "GOLDDE": ["/ML", "/DREBREW_GOLD", "/DREBREW_GOLDDE"],
    "GOLDTL": ["/MT"],
    "GOLDDETL": ["/MT", "/DREBREW_GOLDDETL"],
    "SERVER": ["/MT", "/DREBREW_SERVER", "/DREBREW_LEGACY_SERVER_LAYOUT"],
    "SERVERDE": ["/MT", "/DREBREW_SERVER", "/DREBREW_SERVERDE", "/FIUnits/Error/serverde_build.h"],
}
COMMON = [
    "/nologo",
    "/c",
    "/D_WIN32_WINNT=0x0400",
    "/Ireferences/zlib-1.1.3",
    "/Isrc",
    "/Isrc/Develop",
    "/O2",
    "/Gd",
]
Code = tuple[bytes, list[tuple[int, int, str]]]


def compile_files(target: str, files: list[str], out: str, tree: str = ".") -> str:
    os.makedirs(out, exist_ok=True)
    toolchain = "/REBREW_TOOLCHAIN:msvc-6.0-sp5" + ("" if target == "SERVER" else "-pp")
    command = [
        os.path.join(os.path.dirname(sys.executable), "rebrew"),
        "build",
        "driver",
        "cl",
        "--",
        toolchain,
    ]
    done = subprocess.run(
        [*command, *COMMON, *FLAGS[target], f"/Fo{os.path.relpath(out, tree)}/", *files],
        cwd=tree,
        capture_output=True,
        text=True,
        check=False,
    )
    return done.stdout + done.stderr


def functions(path: str) -> dict[str, Code]:
    """Code and relocations of each function of an object file."""
    with open(path, "rb") as handle:
        data = handle.read()
    count, _, table, total, _, _ = struct.unpack_from("<HIIIHH", data, 2)
    strings = table + 18 * total
    symbols: dict[int, tuple[str, int, int, int, int]] = {}
    index = 0
    while index < total:
        raw = data[table + 18 * index :][:18]
        value, section, kind, storage, extra = struct.unpack_from("<IhHBB", raw, 8)
        if raw[:4] == b"\0\0\0\0":
            start = strings + struct.unpack_from("<I", raw, 4)[0]
            name = data[start : data.index(b"\0", start)]
        else:
            name = raw[:8].rstrip(b"\0")
        symbols[index] = (name.decode("latin-1"), value, section, kind, storage)
        index += 1 + extra
    heads = [struct.unpack_from("<IIIIIIHHI", data, 20 + 40 * k + 8) for k in range(count)]
    out: dict[str, Code] = {}
    for name, value, section, kind, _ in symbols.values():
        if section <= 0 or kind != 0x20:
            continue
        _, _, size, start, relocations, _, number, _, _ = heads[section - 1]
        later = [
            s[1] for s in symbols.values() if s[2] == section and s[3] == 0x20 and s[1] > value
        ]
        end = min([*later, size])
        code = bytearray(data[start + value : start + end])
        used: list[tuple[int, int, str]] = []
        for k in range(number):
            offset, symbol, how = struct.unpack_from("<IIH", data, relocations + 10 * k)
            if not value <= offset < end:
                continue
            other = symbols[symbol]
            addend = struct.unpack_from("<i", code, offset - value)[0]
            code[offset - value : offset - value + 4] = b"\0" * 4
            where = heads[other[2] - 1][3] + other[1] if other[2] > 0 else 0
            if other[2] == section and other[4] in (3, 6) and other[3] != 0x20:
                text = f"self+{other[1] + addend - value:#x}"
            elif other[0].startswith("$SG") and other[2] > 0:
                text = f"string {data[where : data.index(bytes(1), where)]!r}+{addend}"
            elif other[0].startswith("$T") and other[2] > 0:
                text = f"constant {data[where : where + 8].hex()}+{addend}"
            else:
                text = f"{other[0]}+{addend}"
            used.append((offset - value, how, text))
        out[re.sub(r"@\d+$", "", name.lstrip("_@"))] = (bytes(code).rstrip(b"\x90\xcc"), used)
    return out


def verdict(before: Code, after: Code | None) -> str:
    if after is None:
        return "missing"
    if before == after:
        return "same"
    if before[0] == after[0] and [r[:2] for r in before[1]] == [r[:2] for r in after[1]]:
        return "names"
    return f"code {len(before[0])}>{len(after[0])}"


def main() -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("plan")
    parser.add_argument("merged")
    parser.add_argument("--old", default=".", help="project tree with the separate files")
    parser.add_argument("--base", help="directory that keeps the objects of the separate files")
    parser.add_argument("--json", help="write the results of all functions here")
    parser.add_argument("--jobs", type=int, default=4)
    options = parser.parse_args()
    with open(options.plan, encoding="utf-8") as handle:
        plan = [line.rstrip("\n").split("\t") for line in handle if line.strip()]
    targets = sorted({entry.split(":")[0] for row in plan for entry in row[2].split()})
    scratch = tempfile.TemporaryDirectory(dir=".scratch" if os.path.isdir(".scratch") else None)
    root = os.path.relpath(scratch.name)
    base = options.base or root + "/base"
    stem = os.path.splitext(os.path.basename(options.merged))[0]
    jobs: list[tuple[str, list[str], str, str]] = []
    for target in targets:
        files = list(dict.fromkeys(row[1] for row in plan if target + ":" in row[2]))
        for k in range(4):
            out = f"{base}/{target}.{k}"
            if files[k::4] and not os.path.exists(out + "/done"):
                jobs.append((target, files[k::4], out, options.old))
        jobs.append((target, [options.merged], f"{root}/new/{target}", "."))
    failed = False
    with ThreadPoolExecutor(options.jobs) as pool:
        for (target, _, out, _), text in zip(
            jobs, pool.map(lambda j: compile_files(*j), jobs), strict=True
        ):
            errors = [line for line in text.splitlines() if re.search(r": (?:fatal )?error ", line)]
            for line in errors[:15]:
                print(target, line[:220])
            if errors:
                failed = True
            elif out.startswith(base):
                open(out + "/done", "w").close()
    results: dict[str, dict[str, str]] = collections.defaultdict(dict)
    tally: dict[str, collections.Counter[str]] = {}
    for target in targets:
        tally[target] = collections.Counter()
        merged = f"{root}/new/{target}/{stem}.obj"
        after = functions(merged) if os.path.exists(merged) else None
        before: dict[str, dict[str, Code]] = {}
        for k in range(4):
            folder = f"{base}/{target}.{k}"
            for name in os.listdir(folder) if os.path.isdir(folder) else []:
                if name.endswith(".obj"):
                    before[name[:-4]] = functions(f"{folder}/{name}")
        for name, path, addresses in plan:
            if target + ":" not in addresses:
                continue
            old = before.get(os.path.splitext(os.path.basename(path))[0], {}).get(name)
            text = (
                "no object"
                if after is None
                else "no base" if old is None else verdict(old, after.get(name))
            )
            results[name][target] = text
            tally[target][text if text.startswith("no ") else text.split()[0]] += 1
    for target in targets:
        print(target, ", ".join(f"{k} {v}" for k, v in sorted(tally[target].items())))
    for name, by_target in results.items():
        different = {t: v for t, v in by_target.items() if v not in ("same", "no object")}
        if different:
            print(f"  {name}:", "; ".join(f"{t} {v}" for t, v in different.items()))
            failed = True
    if options.json:
        with open(options.json, "w", encoding="utf-8") as handle:
            json.dump(results, handle, indent=1, sort_keys=True)
    scratch.cleanup()
    return int(failed or any("no object" in t for t in tally.values()))


if __name__ == "__main__":
    sys.exit(main())

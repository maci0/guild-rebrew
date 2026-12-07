"""Detect and optionally fix C89 hygiene issues in C sources and headers.

Usage:
    uv run --frozen python scripts/check_c89_hygiene.py [--dry-run | --apply | --check]
        [--jobs N] [--json] [--include-type-bound] [PATHS...]

Checks and fixes:
1. C++ ``//`` comments outside string/char literals and ``/* ... */`` block
   comments -> ``/* ... */``.
2. Em dashes (U+2014) inside comments -> ``--``.
3. Trailing whitespace on lines and excessive consecutive blank lines
   (>= 4 consecutive blank lines -> collapsed to 2 blank lines).

Files bound in ``rebrew-types.toml`` are flagged read-only (reported in
``--dry-run`` / ``--json`` but skipped during ``--apply`` and ``--check``
unless ``--include-type-bound`` is passed) to avoid triggering ``W031``
stale-type-evidence lint warnings.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
import tomllib
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
from typing import Any

EM_DASH = "\u2014"
EXCESSIVE_BLANKS_RE = re.compile(r"\n{5,}")


@dataclass(frozen=True)
class FileResult:
    """Hygiene findings / edits for one file."""

    path: str
    cpp_comments: int
    em_dashes: int
    trailing_ws_lines: int
    excessive_blank_runs: int
    type_bound: bool
    changed: bool


INCLUDE_LOCAL_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.MULTILINE)


def _resolve_local_include(inc: str, includer: Path, root: Path) -> Path | None:
    for cand in (includer.parent / inc, root / "src" / inc, root / "src/Develop" / inc):
        if cand.is_file():
            return cand.resolve()
    return None


def load_type_bound_paths(root: Path) -> set[Path]:
    """Return resolved paths referenced by ``rebrew-types.toml`` or included by them."""
    types_toml = root / "rebrew-types.toml"
    bound: set[Path] = set()
    if not types_toml.is_file():
        return bound
    try:
        data = tomllib.loads(types_toml.read_text(encoding="utf-8", errors="replace"))
    except (OSError, tomllib.TOMLDecodeError):
        return bound

    types_tbl = data.get("types")
    if not isinstance(types_tbl, dict):
        return bound

    queue: list[Path] = []
    for entry in types_tbl.values():
        if not isinstance(entry, dict):
            continue
        for sub in entry.values():
            if not isinstance(sub, dict):
                continue
            fn = sub.get("file")
            if isinstance(fn, str) and fn:
                p = Path(fn)
                resolved = (p if p.is_absolute() else (root / p)).resolve()
                if resolved not in bound:
                    bound.add(resolved)
                    queue.append(resolved)

    while queue:
        cur = queue.pop()
        if not cur.is_file():
            continue
        txt = cur.read_text(encoding="utf-8", errors="replace")
        for m in INCLUDE_LOCAL_RE.finditer(txt):
            inc_path = _resolve_local_include(m.group(1), cur, root)
            if inc_path is not None and inc_path not in bound:
                bound.add(inc_path)
                queue.append(inc_path)

    return bound


def process_source(src: str, path_str: str, type_bound: bool = False) -> tuple[str, FileResult]:
    """Scan ``src`` for C89 hygiene issues and return ``(fixed_src, FileResult)``."""
    out: list[str] = []
    n = len(src)
    i = 0
    cpp_comments = 0
    em_dashes = 0

    while i < n:
        ch = src[i]

        # String or char literal: copy verbatim
        if ch in ('"', "'"):
            quote = ch
            start = i
            i += 1
            while i < n:
                c = src[i]
                if c == "\\" and i + 1 < n:
                    i += 2
                    continue
                i += 1
                if c == quote:
                    break
            out.append(src[start:i])
            continue

        # Block comment: check for em dashes inside
        if ch == "/" and i + 1 < n and src[i + 1] == "*":
            start = i
            i += 2
            while i < n:
                if src[i] == "*" and i + 1 < n and src[i + 1] == "/":
                    i += 2
                    break
                i += 1
            block = src[start:i]
            if EM_DASH in block:
                em_dashes += block.count(EM_DASH)
                block = block.replace(EM_DASH, "--")
            out.append(block)
            continue

        # C++ line comment: convert to /* ... */ and replace em dashes
        if ch == "/" and i + 1 < n and src[i + 1] == "/":
            cpp_comments += 1
            i += 2
            start = i
            while i < n and src[i] != "\n":
                i += 1
            body = src[start:i]
            if EM_DASH in body:
                em_dashes += body.count(EM_DASH)
                body = body.replace(EM_DASH, "--")
            body = body.replace("*/", "* /").rstrip()
            if body.startswith(" ") or body.startswith("\t"):
                out.append(f"/*{body} */")
            elif body:
                out.append(f"/* {body} */")
            else:
                out.append("/* */")
            continue

        out.append(ch)
        i += 1

    stage1 = "".join(out)

    # Trailing whitespace per line
    trailing_ws_lines = 0
    cleaned_lines: list[str] = []
    for line in stage1.splitlines(keepends=True):
        if line.endswith("\n"):
            core = line[:-1]
            if core.endswith("\r"):
                core_no_cr = core[:-1]
                stripped = core_no_cr.rstrip(" \t")
                if stripped != core_no_cr:
                    trailing_ws_lines += 1
                cleaned_lines.append(stripped + "\r\n")
            else:
                stripped = core.rstrip(" \t")
                if stripped != core:
                    trailing_ws_lines += 1
                cleaned_lines.append(stripped + "\n")
        else:
            stripped = line.rstrip(" \t")
            if stripped != line:
                trailing_ws_lines += 1
            cleaned_lines.append(stripped)

    stage2 = "".join(cleaned_lines)

    # Excessive consecutive blank lines (>= 4 blank lines => >= 5 consecutive '\n')
    excessive_blank_runs = len(EXCESSIVE_BLANKS_RE.findall(stage2))
    stage3 = EXCESSIVE_BLANKS_RE.sub("\n\n\n", stage2) if excessive_blank_runs else stage2

    return stage3, FileResult(
        path=path_str,
        cpp_comments=cpp_comments,
        em_dashes=em_dashes,
        trailing_ws_lines=trailing_ws_lines,
        excessive_blank_runs=excessive_blank_runs,
        type_bound=type_bound,
        changed=(stage3 != src),
    )


def _collect_files(paths: list[str], root: Path) -> list[Path]:
    if not paths:
        default_dir = root / "src/Develop"
        targets = [default_dir] if default_dir.is_dir() else [root / "src"]
    else:
        targets = [Path(p) if Path(p).is_absolute() else (root / p) for p in paths]

    files: list[Path] = []
    seen: set[Path] = set()
    for t in targets:
        if t.is_file():
            if t.suffix in (".c", ".h") and t not in seen:
                seen.add(t)
                files.append(t)
        elif t.is_dir():
            for p in sorted(t.rglob("*")):
                if p.is_file() and p.suffix in (".c", ".h") and p not in seen:
                    seen.add(p)
                    files.append(p)
    return files


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Check and optionally fix C89 hygiene issues in .c/.h files."
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--dry-run", action="store_true", help="Report issues without writing (default)."
    )
    mode.add_argument("--apply", action="store_true", help="Write fixes to non-type-bound files.")
    mode.add_argument("--check", action="store_true", help="Exit 1 if any actionable issues exist.")

    parser.add_argument(
        "-j",
        "--jobs",
        type=int,
        default=min(8, os.cpu_count() or 4),
        help="Worker threads.",
    )
    parser.add_argument("--json", action="store_true", help="Emit structured JSON output.")
    parser.add_argument(
        "--include-type-bound",
        action="store_true",
        help="Also modify/check files bound in rebrew-types.toml.",
    )
    parser.add_argument("paths", nargs="*", help="Files or directories (default: src/Develop).")
    args = parser.parse_args(argv)

    root = Path.cwd()
    bound_paths = load_type_bound_paths(root)
    files = _collect_files(args.paths, root)
    apply_mode = bool(args.apply)
    include_bound = bool(args.include_type_bound)

    def _run_one(path: Path) -> FileResult:
        try:
            rel = str(path.relative_to(root))
        except ValueError:
            rel = str(path)
        is_bound = path.resolve() in bound_paths
        try:
            src = path.read_text(encoding="utf-8", errors="replace")
        except FileNotFoundError:
            return FileResult(rel, 0, 0, 0, 0, is_bound, False)
        new_src, res = process_source(src, rel, type_bound=is_bound)
        if apply_mode and res.changed and (include_bound or not is_bound):
            path.write_text(new_src, encoding="utf-8")
        return res

    if args.jobs <= 1 or len(files) <= 1:
        results = [_run_one(f) for f in files]
    else:
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results = list(pool.map(_run_one, files))

    flagged = [r for r in results if r.changed]
    actionable = [r for r in flagged if include_bound or not r.type_bound]
    skipped_bound = [r for r in flagged if r.type_bound and not include_bound]

    totals = {
        "cpp_comments": sum(r.cpp_comments for r in flagged),
        "em_dashes": sum(r.em_dashes for r in flagged),
        "trailing_ws_lines": sum(r.trailing_ws_lines for r in flagged),
        "excessive_blank_runs": sum(r.excessive_blank_runs for r in flagged),
    }

    if args.json:
        payload: dict[str, Any] = {
            "dry_run": not apply_mode,
            "files_scanned": len(results),
            "files_with_issues": len(flagged),
            "files_actionable": len(actionable),
            "files_type_bound_skipped": len(skipped_bound),
            "totals": totals,
            "files": [
                {
                    "path": r.path,
                    "cpp_comments": r.cpp_comments,
                    "em_dashes": r.em_dashes,
                    "trailing_ws_lines": r.trailing_ws_lines,
                    "excessive_blank_runs": r.excessive_blank_runs,
                    "type_bound": r.type_bound,
                }
                for r in sorted(
                    flagged,
                    key=lambda x: (
                        -(
                            x.cpp_comments
                            + x.em_dashes
                            + x.trailing_ws_lines
                            + x.excessive_blank_runs
                        ),
                        x.path,
                    ),
                )
            ],
        }
        print(json.dumps(payload, indent=2))
    else:
        verb = "Fixed" if apply_mode else "Found"
        print(
            f"{verb} C89 hygiene issues in {len(actionable)} actionable file(s) "
            f"(+ {len(skipped_bound)} type-bound read-only) out of {len(results)} scanned: "
            f"cpp={totals['cpp_comments']}, em_dash={totals['em_dashes']}, "
            f"trailing_ws={totals['trailing_ws_lines']}, blank_runs={totals['excessive_blank_runs']}."
        )
        for r in sorted(
            flagged,
            key=lambda x: (
                -(x.cpp_comments + x.em_dashes + x.trailing_ws_lines + x.excessive_blank_runs),
                x.path,
            ),
        )[:25]:
            ro = " [type-bound]" if r.type_bound else ""
            print(
                f"  {r.path}{ro}: cpp={r.cpp_comments}, em={r.em_dashes}, "
                f"tws={r.trailing_ws_lines}, blanks={r.excessive_blank_runs}"
            )

    if args.check and actionable:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())

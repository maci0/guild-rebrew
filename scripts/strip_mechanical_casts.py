"""Detect and simplify safe mechanical pointer casts left by struct migration.

Usage:
    uv run --frozen python scripts/strip_mechanical_casts.py [--dry-run | --apply | --check]
        [--json] [PATHS...]

Only simplifies patterns proven safe for MSVC 6.0 C89 codegen:
  - ``((T*) (&arr))`` -> ``((T*) arr)`` when ``arr`` is a declared array field/global
  - ``((char*) (&char_arr))`` -> ``char_arr`` when ``char_arr`` is a ``char[]`` field/global
  - ``((char*) &arr + ...)`` -> ``((char*) arr + ...)`` for declared array fields/globals
  - ``((T*) ((T*) expr))`` -> ``((T*) expr)`` for identical balanced pointer casts
  - ``(*(char**) (&ptr))`` -> ``((char*) ptr)`` when ``ptr`` is a declared pointer field/global
  - ``(*(char*) &gm_ActiveTownIndex)`` -> ``((char) gm_ActiveTownIndex)``
  - ``*(T*) &(*(short|unsigned short*) expr)`` -> ``*(T*) expr``
  - Redundant ``(void*)`` casts on pointer arguments of ``memset`` / ``memcpy``

Comments, string/char literals, preprocessor directive lines, and ``__asm`` blocks
are skipped untouched.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from collections.abc import Callable

REPO_ROOT = Path(__file__).resolve().parent.parent

STORAGE_HEADER_FIELD_RE = re.compile(
    r"^\s*(?:extern\s+)?((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_][A-Za-z0-9_]*)"
    r"(\s*\*+)?\s+([A-Za-z_][A-Za-z0-9_]*)\s*(\[[^\]]+\])?\s*;",
    re.MULTILINE,
)
STRUCT_DEF_RE = re.compile(
    r"typedef\s+struct\s+[A-Za-z0-9_]*\s*\{(.*?)\}\s*([A-Za-z_][A-Za-z0-9_]*)\s*;",
    re.DOTALL,
)
VAR_DECL_RE = re.compile(
    r"^\s*extern\s+([A-Za-z_][A-Za-z0-9_]*)\s+([A-Za-z_][A-Za-z0-9_]*)\s*;",
    re.MULTILINE,
)

# Simple regex rules applied only to masked-free code spans (never comments/strings/pp/__asm).
AMP_STAR_USHORT_RE = re.compile(
    r"\*\s*\(\s*(int|unsigned int|unsigned short|short)\s*\*\s*\)\s*"
    r"&\s*\(\s*\*\s*\(\s*(?:unsigned\s+)?short\s*\*\s*\)\s*"
    r"(\(\s*\(\s*char\s*\*\s*\)\s*&[A-Za-z_][A-Za-z0-9_.]*\s*\+\s*0x[0-9a-fA-F]+\s*\))\s*\)"
)
ACTIVE_TOWN_CAST_RE = re.compile(r"\(\s*\*\s*\(\s*char\s*\*\s*\)\s*&\s*gm_ActiveTownIndex\s*\)")
MEMFN_VOID_ARG_RE = re.compile(
    r"\b(memset|memcpy)\s*\(\s*\(\s*void\s*\*\s*\)\s*(?![0-9]|NULL\b)"
    r"(&?[A-Za-z_][A-Za-z0-9_.\->\[\]]*)"
)
MEMCPY_VOID_ARG2_RE = re.compile(
    r"\b(memcpy)\s*\(([^,]+),\s*\(\s*void\s*\*\s*\)\s*(?![0-9]|NULL\b)"
    r"(&?[A-Za-z_][A-Za-z0-9_.\->\[\]]*)"
)


@dataclass(frozen=True)
class StorageSymbols:
    """Array and pointer member names discovered from ``*_storage.h`` headers."""

    array_refs: frozenset[str]
    char_array_refs: frozenset[str]
    pointer_refs: frozenset[str]


@dataclass(frozen=True)
class EditCount:
    """Per-file edit summary."""

    path: str
    counts: dict[str, int]
    changed: bool

    @property
    def total(self) -> int:
        """Total number of simplifications recorded for this file."""
        return sum(self.counts.values())


def load_storage_symbols(root: Path) -> StorageSymbols:
    """Collect ``var.field`` array, char-array, and pointer names from ``*_storage.h``."""
    arrays: set[str] = set()
    char_arrays: set[str] = set()
    pointers: set[str] = set()

    for hdr in sorted((root / "src" / "Develop").rglob("*_storage.h")):
        text = hdr.read_text(encoding="utf-8", errors="replace")
        struct_fields: dict[str, list[tuple[str, str, bool, bool]]] = {}
        for m in STRUCT_DEF_RE.finditer(text):
            body, sname = m.group(1), m.group(2)
            fields: list[tuple[str, str, bool, bool]] = []
            for fm in STORAGE_HEADER_FIELD_RE.finditer(body):
                base_ty, stars, fname, arr_suffix = fm.groups()
                is_ptr = bool(stars)
                is_arr = bool(arr_suffix)
                fields.append((base_ty.strip(), fname, is_ptr, is_arr))
            struct_fields[sname] = fields

        for vm in VAR_DECL_RE.finditer(text):
            stype, vname = vm.group(1), vm.group(2)
            for base_ty, fname, is_ptr, is_arr in struct_fields.get(stype, ()):
                qualified = f"{vname}.{fname}"
                if is_arr:
                    arrays.add(qualified)
                    if base_ty == "char" and not is_ptr:
                        char_arrays.add(qualified)
                elif is_ptr:
                    pointers.add(qualified)

    # Also recognize well-known pointer globals declared directly in storage headers.
    pointers.add("gm_QueryBaseRegistry.lpGebaeudePROT")
    return StorageSymbols(
        array_refs=frozenset(arrays),
        char_array_refs=frozenset(char_arrays),
        pointer_refs=frozenset(pointers),
    )


def build_excluded_ranges(src: str) -> list[tuple[int, int]]:
    """Return sorted non-overlapping spans for comments, literals, pp lines, and ``__asm``."""
    ranges: list[tuple[int, int]] = []
    n = len(src)
    i = 0
    at_line_start = True

    while i < n:
        ch = src[i]
        if ch == "\n":
            i += 1
            at_line_start = True
            continue
        if ch in " \t\r\f\v":
            i += 1
            continue

        # Preprocessor directive line (including backslash continuations)
        if ch == "#" and at_line_start:
            start = i
            while i < n:
                if src[i] == "\\" and i + 1 < n and src[i + 1] == "\n":
                    i += 2
                    continue
                if src[i] == "\\" and i + 2 < n and src[i + 1] == "\r" and src[i + 2] == "\n":
                    i += 2
                    continue
                if src[i] == "\n":
                    break
                i += 1
            ranges.append((start, i))
            at_line_start = False
            continue

        # Block comment
        if ch == "/" and i + 1 < n and src[i + 1] == "*":
            start = i
            end = src.find("*/", i + 2)
            i = n if end == -1 else end + 2
            ranges.append((start, i))
            at_line_start = False
            continue

        # Line comment
        if ch == "/" and i + 1 < n and src[i + 1] == "/":
            start = i
            end = src.find("\n", i + 2)
            i = n if end == -1 else end
            ranges.append((start, i))
            at_line_start = False
            continue

        # String or char literal
        if ch in ('"', "'"):
            quote = ch
            start = i
            i += 1
            while i < n:
                if src[i] == "\\":
                    i += 2
                    continue
                if src[i] == quote:
                    i += 1
                    break
                i += 1
            ranges.append((start, i))
            at_line_start = False
            continue

        # MSVC __asm { ... } or single-line __asm ...
        prev_is_ident = i > 0 and (src[i - 1].isalnum() or src[i - 1] == "_")
        if src.startswith("__asm", i) and not prev_is_ident:
            after = i + 5
            if after < n and not (src[after].isalnum() or src[after] == "_"):
                start = i
                j = after
                while j < n and src[j] in " \t\r\n":
                    j += 1
                if j < n and src[j] == "{":
                    depth = 0
                    while j < n:
                        if src[j] == "{":
                            depth += 1
                        elif src[j] == "}":
                            depth -= 1
                            if depth == 0:
                                j += 1
                                break
                        j += 1
                    ranges.append((start, j))
                    i = j
                    at_line_start = False
                    continue
                end = src.find("\n", after)
                i = n if end == -1 else end
                ranges.append((start, i))
                at_line_start = False
                continue

        i += 1
        at_line_start = False

    return ranges


def _in_excluded(pos: int, end: int, ranges: list[tuple[int, int]]) -> bool:
    for rstart, rend in ranges:
        if rend <= pos:
            continue
        if rstart >= end:
            break
        return True
    return False


def _replace_outside_excluded(
    src: str,
    rx: re.Pattern[str],
    repl: str | Callable[[re.Match[str]], str],
    ranges: list[tuple[int, int]],
) -> tuple[str, int]:
    count = 0

    def _sub(match: re.Match[str]) -> str:
        nonlocal count
        if _in_excluded(match.start(), match.end(), ranges):
            return match.group(0)
        new_text = match.expand(repl) if isinstance(repl, str) else repl(match)
        if new_text != match.group(0):
            count += 1
        return new_text

    return rx.sub(_sub, src), count


def _collapse_dup_ptr_casts(src: str) -> tuple[str, int]:
    """Collapse ``((T*) ((T*) expr))`` -> ``((T*) expr)`` when parens are balanced."""
    ranges = build_excluded_ranges(src)
    count = 0
    header_rx = re.compile(r"\(\(\s*([A-Za-z_][A-Za-z0-9_]*\s*\*)\s*\)\s*\(\(\s*\1\s*\)")
    out: list[str] = []
    idx = 0
    n = len(src)

    while idx < n:
        m = header_rx.search(src, idx)
        if not m:
            out.append(src[idx:])
            break
        pos = m.start()
        if _in_excluded(pos, m.end(), ranges):
            out.append(src[idx : m.end()])
            idx = m.end()
            continue

        # Find end of outer balanced group starting at pos.
        depth = 0
        end = -1
        for j in range(pos, n):
            if src[j] == "(":
                depth += 1
            elif src[j] == ")":
                depth -= 1
                if depth == 0:
                    end = j
                    break
        if end == -1:
            out.append(src[idx : m.end()])
            idx = m.end()
            continue

        cast_prefix_end = src.find("((", pos + 1)
        inner = src[cast_prefix_end:end]
        # Verify inner is exactly one balanced parenthesized expression.
        d2 = 0
        single_group = True
        for j, ch in enumerate(inner):
            if ch == "(":
                d2 += 1
            elif ch == ")":
                d2 -= 1
                if d2 == 0 and j != len(inner) - 1:
                    single_group = False
                    break
        if single_group and d2 == 0 and not _in_excluded(pos, end + 1, ranges):
            out.append(src[idx:pos])
            # Re-scan inner in case of triple nested identical casts.
            idx = cast_prefix_end
            # Drop the matching outer ')' at end by splicing.
            src = src[:end] + src[end + 1 :]
            ranges = build_excluded_ranges(src)
            n = len(src)
            count += 1
        else:
            out.append(src[idx : m.end()])
            idx = m.end()

    return "".join(out), count


def simplify_source(src: str, symbols: StorageSymbols) -> tuple[str, dict[str, int]]:
    """Apply all proven safe mechanical cast simplifications to ``src``."""
    counts: dict[str, int] = {}
    txt = src

    def run_rule(
        name: str,
        rx: re.Pattern[str],
        repl: str | Callable[[re.Match[str]], str],
    ) -> None:
        nonlocal txt
        ranges = build_excluded_ranges(txt)
        txt, n = _replace_outside_excluded(txt, rx, repl, ranges)
        if n:
            counts[name] = counts.get(name, 0) + n

    if symbols.pointer_refs:
        sorted_ptrs = sorted(symbols.pointer_refs, key=len, reverse=True)
        ptr_alt = "|".join(re.escape(p) for p in sorted_ptrs)
        run_rule(
            "lp_char_deref",
            re.compile(
                rf"\(\(\s*char\s*\*\s*\)\s*\(\*\s*\(\s*char\s*\*\*\s*\)\s*\(&\s*({ptr_alt})\s*\)\)\)"
            ),
            r"((char*) \1)",
        )
        run_rule(
            "ptr_deref",
            re.compile(rf"\(\*\s*\(\s*char\s*\*\*\s*\)\s*\(&\s*({ptr_alt})\s*\)\)"),
            r"((char*) \1)",
        )

    if symbols.char_array_refs:
        sorted_carrs = sorted(symbols.char_array_refs, key=len, reverse=True)
        carr_alt = "|".join(re.escape(a) for a in sorted_carrs)
        run_rule(
            "char_arr_amp",
            re.compile(rf"\(\(\s*char\s*\*\s*\)\s*\(\s*&\s*({carr_alt})\s*\)\)"),
            r"\1",
        )

    if symbols.array_refs:
        arr_alt = "|".join(re.escape(a) for a in sorted(symbols.array_refs, key=len, reverse=True))
        run_rule(
            "cast_amp_array",
            re.compile(rf"\(\(\s*([A-Za-z_][A-Za-z0-9_]*\s*\*)\s*\)\s*\(\s*&\s*({arr_alt})\s*\)\)"),
            r"((\1) \2)",
        )
        run_rule(
            "char_amp_array_plus",
            re.compile(rf"\(\(\s*char\s*\*\s*\)\s*&\s*({arr_alt})(\s*\+)"),
            r"((char*) \1\2",
        )

    txt, dup_n = _collapse_dup_ptr_casts(txt)
    if dup_n:
        counts["dup_ptr_cast"] = dup_n

    run_rule("amp_star_ushort_to_T", AMP_STAR_USHORT_RE, r"*(\1*) \2")
    run_rule("active_town_char", ACTIVE_TOWN_CAST_RE, "((char) gm_ActiveTownIndex)")

    # Only drop (void*) on memset/memcpy when arg is already a declared array or address-of.
    def _mem_arg1_repl(m: re.Match[str]) -> str:
        fn, arg = m.group(1), m.group(2)
        if arg.startswith("&") or arg in symbols.array_refs or arg in symbols.pointer_refs:
            return f"{fn}({arg}"
        return m.group(0)

    def _mem_arg2_repl(m: re.Match[str]) -> str:
        fn, first, arg = m.group(1), m.group(2), m.group(3)
        if arg.startswith("&") or arg in symbols.array_refs or arg in symbols.pointer_refs:
            return f"{fn}({first}, {arg}"
        return m.group(0)

    run_rule("memset_memcpy_void_arg1", MEMFN_VOID_ARG_RE, _mem_arg1_repl)
    run_rule("memcpy_void_arg2", MEMCPY_VOID_ARG2_RE, _mem_arg2_repl)

    return txt, counts


def collect_c_files(paths: list[str], root: Path) -> list[Path]:
    """Expand explicit paths or default to ``src/Develop/**/*.c``."""
    targets = [Path(p) for p in paths] if paths else [root / "src" / "Develop"]
    out: list[Path] = []
    for p in targets:
        if p.is_file() and p.suffix == ".c":
            out.append(p)
        elif p.is_dir():
            out.extend(sorted(p.rglob("*.c")))
    return out


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--dry-run", action="store_true", help="Report candidates without writing (default)."
    )
    mode.add_argument("--apply", action="store_true", help="Rewrite files in place.")
    mode.add_argument("--check", action="store_true", help="Exit 1 if any candidates exist.")
    parser.add_argument("--json", action="store_true", help="Emit JSON summary.")
    parser.add_argument(
        "paths", nargs="*", help="Files or directories to scan (default: src/Develop)."
    )
    args = parser.parse_args(argv)

    root = REPO_ROOT
    symbols = load_storage_symbols(root)
    files = collect_c_files(args.paths, root)
    results: list[EditCount] = []

    for path in files:
        orig = path.read_text(encoding="utf-8", errors="replace")
        updated, counts = simplify_source(orig, symbols)
        changed = updated != orig
        if args.apply and changed:
            path.write_text(updated, encoding="utf-8")
        if changed:
            resolved = path.resolve()
            rel = str(resolved.relative_to(root)) if resolved.is_relative_to(root) else str(path)
            results.append(EditCount(path=rel, counts=counts, changed=True))

    total = sum(r.total for r in results)
    if args.json:
        payload = {
            "files_scanned": len(files),
            "files_with_candidates": len(results),
            "total_simplifications": total,
            "applied": bool(args.apply),
            "files": [{"path": r.path, "total": r.total, "counts": r.counts} for r in results],
        }
        print(json.dumps(payload, indent=2))
    else:
        for r in results:
            detail = ", ".join(f"{k}={v}" for k, v in sorted(r.counts.items()))
            print(f"  {r.path}: {r.total} ({detail})")
        action = "Applied" if args.apply else "Would apply"
        print(f"{action} {total} simplification(s) across {len(results)}/{len(files)} file(s).")

    if args.check and results:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())

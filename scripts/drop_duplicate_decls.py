"""Detect and safely remove duplicate extern/prototype declarations in C89 .c files.

Usage:
    uv run --frozen python scripts/drop_duplicate_decls.py [--dry-run | --apply | --check]
        [-j N | --jobs N] [--json] [--intra-only | --header-only] [--verify] [PATHS...]

By default, runs in ``--dry-run`` mode and writes nothing.

Detects two safe kinds of duplicates:
1. ``intra-file``: identical normalized ``extern`` or function prototype
   declarations appearing more than once in the same ``.c`` file under the
   same preprocessor branch (the first occurrence is kept to preserve MSVC 6.0
   declaration order).
2. ``header-covered``: a local ``extern`` or function prototype declaration in
   a ``.c`` file that appears after an ``#include "..."`` of a project header
   already containing the exact same normalized declaration unconditionally.

Preserves:
- Any declaration preceded by an ``/* ADDRESS: ... */`` anchor comment.
- Declarations in distinct ``#if`` / ``#else`` branches.
- Declarations whose normalized type/signature differs.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
from typing import Any

ADDRESS_COMMENT_RE = re.compile(r"/\*\s*ADDRESS\s*:")
PP_DIRECTIVE_RE = re.compile(r"^\s*#\s*([A-Za-z_][A-Za-z0-9_]*)\b(.*)$")
INCLUDE_LOCAL_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')
C_KEYWORDS: frozenset[str] = frozenset(
    {
        "auto",
        "break",
        "case",
        "char",
        "const",
        "continue",
        "default",
        "do",
        "double",
        "else",
        "enum",
        "extern",
        "float",
        "for",
        "goto",
        "if",
        "int",
        "long",
        "register",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "struct",
        "switch",
        "typedef",
        "union",
        "unsigned",
        "void",
        "volatile",
        "while",
        "__cdecl",
        "__stdcall",
        "__fastcall",
        "__inline",
        "WINAPI",
        "CALLBACK",
        "APIENTRY",
    }
)


@dataclass(frozen=True)
class Token:
    """Lexical token in a C89 file."""

    kind: str  # "ident", "number", "string", "char", "comment", "pp", "punct"
    text: str
    start: int
    end: int
    line: int


@dataclass(frozen=True)
class DeclItem:
    """One top-level extern or function prototype declaration."""

    start: int
    end: int
    line: int
    end_line: int
    ident: str
    normalized: str
    kind: str  # "extern" or "prototype"
    pp_path: tuple[tuple[str, int], ...]
    has_address_anchor: bool
    preceding_includes: tuple[str, ...]


@dataclass(frozen=True)
class Removal:
    """One removed duplicate declaration."""

    line: int
    end_line: int
    ident: str
    reason: str  # "intra-file" or "header-covered"
    source_detail: str  # e.g. "line 12" or "Develop/Units/vfs/vfs.h"


@dataclass(frozen=True)
class FileResult:
    """Analysis / edit result for a single C file."""

    path: str
    removed: tuple[Removal, ...]
    changed: bool
    verified: bool | None = None
    verify_error: str | None = None


def tokenize_c(src: str) -> list[Token]:
    """Tokenize C89 source while preserving byte offsets and line numbers."""
    tokens: list[Token] = []
    n = len(src)
    i = 0
    line = 1
    at_line_start = True

    while i < n:
        ch = src[i]

        if ch == "\n":
            line += 1
            i += 1
            at_line_start = True
            continue

        if ch in " \t\r\f\v":
            i += 1
            continue

        if ch == "#" and at_line_start:
            start = i
            start_line = line
            while i < n:
                if src[i] == "\\" and i + 1 < n and src[i + 1] == "\n":
                    line += 1
                    i += 2
                    continue
                if src[i] == "\\" and i + 2 < n and src[i + 1] == "\r" and src[i + 2] == "\n":
                    line += 1
                    i += 3
                    continue
                if src[i] == "\n":
                    break
                i += 1
            tokens.append(Token("pp", src[start:i], start, i, start_line))
            at_line_start = False
            continue

        at_line_start = False

        if ch == "/" and i + 1 < n and src[i + 1] == "*":
            start = i
            start_line = line
            i += 2
            while i < n:
                if src[i] == "\n":
                    line += 1
                elif src[i] == "*" and i + 1 < n and src[i + 1] == "/":
                    i += 2
                    break
                i += 1
            tokens.append(Token("comment", src[start:i], start, i, start_line))
            continue

        if ch == "/" and i + 1 < n and src[i + 1] == "/":
            start = i
            start_line = line
            i += 2
            while i < n and src[i] != "\n":
                i += 1
            tokens.append(Token("comment", src[start:i], start, i, start_line))
            continue

        if ch in ('"', "'"):
            quote = ch
            kind = "string" if quote == '"' else "char"
            start = i
            start_line = line
            i += 1
            while i < n:
                c = src[i]
                if c == "\\" and i + 1 < n:
                    if src[i + 1] == "\n":
                        line += 1
                    i += 2
                    continue
                if c == "\n":
                    line += 1
                i += 1
                if c == quote:
                    break
            tokens.append(Token(kind, src[start:i], start, i, start_line))
            continue

        if ch.isalpha() or ch == "_":
            start = i
            i += 1
            while i < n and (src[i].isalnum() or src[i] == "_"):
                i += 1
            tokens.append(Token("ident", src[start:i], start, i, line))
            continue

        if ch.isdigit():
            start = i
            i += 1
            while i < n and (src[i].isalnum() or src[i] in "._"):
                i += 1
            tokens.append(Token("number", src[start:i], start, i, line))
            continue

        tokens.append(Token("punct", ch, i, i + 1, line))
        i += 1

    return tokens


def _normalize_decl_tokens(
    tokens: list[Token], start_idx: int, end_idx: int
) -> tuple[str, str, str] | None:
    """Parse a single-declarator extern or function prototype.

    Returns ``(ident, normalized_sig, kind)`` or ``None`` if not a candidate.
    """
    code_toks = [tokens[k] for k in range(start_idx, end_idx) if tokens[k].kind != "comment"]
    if not code_toks:
        return None

    is_extern = code_toks[0].kind == "ident" and code_toks[0].text == "extern"
    if is_extern and len(code_toks) > 1 and code_toks[1].kind == "string":
        return None  # extern "C"

    # Skip typedef / static / struct definitions / initializers
    first_kw = code_toks[0].text
    if first_kw in ("typedef", "static", "return", "goto"):
        return None

    pdepth = 0
    bdepth = 0
    top_idents: list[str] = []
    fn_ptr_ident: str | None = None
    saw_top_paren = False
    for pos, tok in enumerate(code_toks):
        if tok.kind == "punct":
            if tok.text in ("=", "{") and pdepth == 0 and bdepth == 0:
                return None
            if tok.text == "," and pdepth == 0 and bdepth == 0:
                return None  # skip multi-declarator for safety
            if tok.text == "(":
                if pdepth == 0 and bdepth == 0:
                    saw_top_paren = True
                    if pos + 1 < len(code_toks):
                        inner_idents: list[str] = []
                        k = pos + 1
                        inner_p = 1
                        saw_star = False
                        saw_comma = False
                        while k < len(code_toks) and inner_p > 0:
                            it = code_toks[k]
                            if it.kind == "punct":
                                if it.text == "(":
                                    inner_p += 1
                                elif it.text == ")":
                                    inner_p -= 1
                                elif it.text == "*" and inner_p == 1:
                                    saw_star = True
                                elif it.text == "," and inner_p == 1:
                                    saw_comma = True
                            elif it.kind == "ident" and inner_p == 1:
                                inner_idents.append(it.text)
                            k += 1
                        followed = (
                            k < len(code_toks)
                            and code_toks[k].kind == "punct"
                            and code_toks[k].text in ("(", "[")
                        )
                        if saw_star and not saw_comma and followed and inner_idents:
                            fn_ptr_ident = inner_idents[-1]
                pdepth += 1
            elif tok.text == ")":
                pdepth = max(0, pdepth - 1)
            elif tok.text == "[":
                bdepth += 1
            elif tok.text == "]":
                bdepth = max(0, bdepth - 1)
        elif tok.kind == "ident" and pdepth == 0 and bdepth == 0 and tok.text not in C_KEYWORDS:
            top_idents.append(tok.text)

    if fn_ptr_ident is not None:
        ident = fn_ptr_ident
    elif top_idents:
        ident = top_idents[-1]
    else:
        return None

    if not is_extern and not saw_top_paren:
        # Only track top-level prototypes or extern declarations
        return None

    # Normalize: strip leading `extern` for prototype comparisons so
    # `extern int foo(void);` in .c matches `int foo(void);` in .h (and vice versa).
    norm_toks = (
        code_toks[1:] if (is_extern and saw_top_paren and fn_ptr_ident is None) else code_toks
    )
    norm = " ".join(t.text for t in norm_toks)
    kind = "extern" if is_extern else "prototype"
    return ident, norm, kind


def _has_preceding_address_anchor(tokens: list[Token], start_idx: int) -> bool:
    j = start_idx - 1
    while j >= 0 and tokens[j].kind == "comment":
        if ADDRESS_COMMENT_RE.search(tokens[j].text):
            return True
        j -= 1
    return False


def find_declarations(tokens: list[Token], top_level_only: bool = True) -> list[DeclItem]:
    """Find top-level ``extern`` and prototype declarations with preprocessor context."""
    decls: list[DeclItem] = []
    n = len(tokens)
    i = 0
    brace_depth = 0
    stmt_start = True
    pp_stack: list[list[Any]] = []  # [cond_str, branch_index]
    includes_seen: list[str] = []

    while i < n:
        tok = tokens[i]
        if tok.kind == "comment":
            i += 1
            continue
        if tok.kind == "pp":
            m = PP_DIRECTIVE_RE.match(tok.text)
            if m:
                d = m.group(1)
                rest = m.group(2).strip()
                if d in ("if", "ifdef", "ifndef"):
                    pp_stack.append([f"{d} {rest}", 0])
                elif d in ("elif", "else") and pp_stack:
                    pp_stack[-1][1] += 1
                    if d == "elif":
                        pp_stack[-1][0] = f"elif {rest}"
                elif d == "endif" and pp_stack:
                    pp_stack.pop()
                elif d == "include" and not pp_stack:
                    im = INCLUDE_LOCAL_RE.match(tok.text)
                    if im:
                        includes_seen.append(im.group(1))
            i += 1
            continue

        if tok.kind == "punct":
            if tok.text == "{":
                brace_depth += 1
                stmt_start = True
            elif tok.text in ("}", ";"):
                if tok.text == "}":
                    brace_depth = max(0, brace_depth - 1)
                stmt_start = True
            else:
                stmt_start = False
            i += 1
            continue

        if stmt_start and (not top_level_only or brace_depth == 0):
            # Scan to ';' at same brace_depth
            j = i
            bdepth = brace_depth
            pdepth = 0
            found_semi = False
            hit_brace = False
            while j < n:
                jt = tokens[j]
                if jt.kind == "punct":
                    if jt.text == "(":
                        pdepth += 1
                    elif jt.text == ")":
                        pdepth = max(0, pdepth - 1)
                    elif jt.text == "{":
                        hit_brace = True
                        break
                    elif jt.text == "}":
                        break
                    elif jt.text == ";" and bdepth == brace_depth and pdepth == 0:
                        found_semi = True
                        break
                j += 1

            if found_semi and not hit_brace:
                parsed = _normalize_decl_tokens(tokens, i, j)
                if parsed is not None:
                    ident, norm, kind = parsed
                    pp_path = tuple((entry[0], entry[1]) for entry in pp_stack)
                    decls.append(
                        DeclItem(
                            start=tok.start,
                            end=tokens[j].end,
                            line=tok.line,
                            end_line=tokens[j].line,
                            ident=ident,
                            normalized=norm,
                            kind=kind,
                            pp_path=pp_path,
                            has_address_anchor=_has_preceding_address_anchor(tokens, i),
                            preceding_includes=tuple(includes_seen),
                        )
                    )
                i = j + 1
                stmt_start = True
                continue

        stmt_start = False
        i += 1

    return decls


def _resolve_header(inc: str, c_path: Path, root: Path) -> Path | None:
    candidates = [
        c_path.parent / inc,
        root / "src" / inc,
        root / "src/Develop" / inc,
    ]
    for cand in candidates:
        if cand.is_file():
            return cand.resolve()
    return None


def _is_unconditional_in_header(pp_path: tuple[tuple[str, int], ...]) -> bool:
    if not pp_path:
        return True
    if len(pp_path) == 1:
        cond, branch = pp_path[0]
        return branch == 0 and cond.startswith("ifndef ") and "REBREW_" not in cond
    return False


def _load_header_decls(header_path: Path, cache: dict[Path, dict[str, str]]) -> dict[str, str]:
    """Return ``normalized_sig -> header_rel`` for unconditional decls in ``header_path``."""
    if header_path in cache:
        return cache[header_path]
    txt = header_path.read_text(encoding="utf-8", errors="replace")
    toks = tokenize_c(txt)
    decls = find_declarations(toks, top_level_only=True)
    out: dict[str, str] = {}
    for d in decls:
        if _is_unconditional_in_header(d.pp_path):
            out[d.normalized] = str(header_path)
    cache[header_path] = out
    return out


def _prune_empty_if_blocks(text: str) -> str:
    lines = text.splitlines(keepends=True)
    changed = True
    while changed:
        changed = False
        stack: list[tuple[int, bool]] = []
        to_delete: set[int] = set()
        for idx, line in enumerate(lines):
            m = PP_DIRECTIVE_RE.match(line)
            if not m:
                continue
            d = m.group(1)
            if d in ("if", "ifdef", "ifndef"):
                stack.append((idx, False))
            elif d in ("elif", "else") and stack:
                s_idx, _ = stack[-1]
                stack[-1] = (s_idx, True)
            elif d == "endif" and stack:
                s_idx, has_branch = stack.pop()
                if not has_branch and "".join(lines[s_idx + 1 : idx]).strip() == "":
                    for k in range(s_idx, idx + 1):
                        to_delete.add(k)
                    changed = True
                    break
        if to_delete:
            lines = [ln for idx, ln in enumerate(lines) if idx not in to_delete]
    return "".join(lines)


def process_source(
    src: str,
    c_path: Path,
    root: Path,
    header_cache: dict[Path, dict[str, str]],
    check_intra: bool = True,
    check_header: bool = True,
) -> tuple[str, FileResult]:
    """Analyze ``src`` and return ``(updated_src, FileResult)``."""
    try:
        rel = str(c_path.relative_to(root))
    except ValueError:
        rel = str(c_path)

    tokens = tokenize_c(src)
    decls = find_declarations(tokens, top_level_only=True)
    if not decls:
        return src, FileResult(path=rel, removed=(), changed=False)

    seen_intra: dict[tuple[str, tuple[tuple[str, int], ...]], int] = {}
    removals: list[Removal] = []
    remove_spans: list[tuple[int, int]] = []

    for d in decls:
        if d.has_address_anchor:
            continue

        # 1. Header-covered duplicate check (only unconditional header decls included above)
        covered_by_header: str | None = None
        if check_header and d.preceding_includes:
            for inc in d.preceding_includes:
                hpath = _resolve_header(inc, c_path, root)
                if hpath is None:
                    continue
                hdecls = _load_header_decls(hpath, header_cache)
                if d.normalized in hdecls:
                    covered_by_header = inc
                    break

        if covered_by_header is not None:
            removals.append(
                Removal(
                    line=d.line,
                    end_line=d.end_line,
                    ident=d.ident,
                    reason="header-covered",
                    source_detail=covered_by_header,
                )
            )
            remove_spans.append((d.start, d.end))
            continue

        # 2. Intra-file duplicate check (same normalized sig + same pp_path)
        if check_intra:
            key = (d.normalized, d.pp_path)
            if key in seen_intra:
                removals.append(
                    Removal(
                        line=d.line,
                        end_line=d.end_line,
                        ident=d.ident,
                        reason="intra-file",
                        source_detail=f"line {seen_intra[key]}",
                    )
                )
                remove_spans.append((d.start, d.end))
            else:
                seen_intra[key] = d.line

    if not remove_spans:
        return src, FileResult(path=rel, removed=(), changed=False)

    new_src = src
    for start, end in reversed(remove_spans):
        line_start = new_src.rfind("\n", 0, start) + 1
        line_end = new_src.find("\n", end)
        if line_end == -1:
            line_end = len(new_src)
        else:
            line_end += 1

        prefix_on_line = new_src[line_start:start]
        suffix_on_line = new_src[
            end : line_end - (1 if new_src[line_end - 1 : line_end] == "\n" else 0)
        ]
        suffix_stripped = re.sub(r"/\*.*?\*/", "", suffix_on_line)
        suffix_stripped = re.sub(r"//.*", "", suffix_stripped)

        if prefix_on_line.strip() == "" and suffix_stripped.strip() == "":
            new_src = new_src[:line_start] + new_src[line_end:]
        else:
            trim_end = end
            while trim_end < len(new_src) and new_src[trim_end] in " \t":
                trim_end += 1
            new_src = new_src[:start] + new_src[trim_end:]

    new_src = _prune_empty_if_blocks(new_src)

    return new_src, FileResult(
        path=rel,
        removed=tuple(removals),
        changed=(new_src != src),
    )


def _collect_c_files(paths: list[str], root: Path) -> list[Path]:
    if not paths:
        default_dir = root / "src/Develop"
        targets = [default_dir] if default_dir.is_dir() else [root / "src"]
    else:
        targets = [Path(p) if Path(p).is_absolute() else (root / p) for p in paths]

    files: list[Path] = []
    seen: set[Path] = set()
    for t in targets:
        if t.is_file():
            if t.suffix == ".c" and t not in seen:
                seen.add(t)
                files.append(t)
        elif t.is_dir():
            for p in sorted(t.rglob("*.c")):
                if p not in seen:
                    seen.add(p)
                    files.append(p)
    return files


def _verify_file(path: Path, root: Path) -> tuple[bool, str | None]:
    proc = subprocess.run(
        ["uv", "run", "--frozen", "rebrew", "test", str(path), "--no-promote", "--json"],
        cwd=root,
        capture_output=True,
        text=True,
        check=False,
    )
    if proc.returncode != 0:
        err = (proc.stderr or proc.stdout).strip()[:300]
        return False, err or f"rebrew test exited {proc.returncode}"
    return True, None


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Detect and safely remove duplicate extern/prototype declarations in C89 .c files."
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--dry-run", action="store_true", help="Preview removals (default).")
    mode.add_argument("--apply", action="store_true", help="Write removals to files.")
    mode.add_argument("--check", action="store_true", help="Exit 1 if duplicates exist.")

    scope = parser.add_mutually_exclusive_group()
    scope.add_argument("--intra-only", action="store_true", help="Only intra-file duplicates.")
    scope.add_argument("--header-only", action="store_true", help="Only header-covered duplicates.")

    parser.add_argument(
        "-j",
        "--jobs",
        type=int,
        default=min(8, os.cpu_count() or 4),
        help="Worker threads.",
    )
    parser.add_argument("--json", action="store_true", help="Emit JSON output.")
    parser.add_argument(
        "--verify",
        action="store_true",
        help="With --apply, run 'rebrew test <file> --no-promote --json' on each modified file.",
    )
    parser.add_argument("paths", nargs="*", help="C files or directories (default: src/Develop).")
    args = parser.parse_args(argv)

    root = Path.cwd()
    files = _collect_c_files(args.paths, root)
    apply_mode = bool(args.apply)
    check_intra = not args.header_only
    check_header = not args.intra_only

    # Pre-warm header cache sequentially or per-thread safely (dict per thread or shared lock-free? use per-file or single dict in single thread; reading 5290 files is <2s)
    header_cache: dict[Path, dict[str, str]] = {}

    def _run_one(path: Path) -> FileResult:
        local_cache: dict[Path, dict[str, str]] = {}
        try:
            src = path.read_text(encoding="utf-8", errors="replace")
        except FileNotFoundError:
            return FileResult(path=str(path), removed=(), changed=False)
        new_src, res = process_source(
            src,
            path,
            root,
            local_cache if args.jobs > 1 else header_cache,
            check_intra=check_intra,
            check_header=check_header,
        )
        if apply_mode and res.changed:
            path.write_text(new_src, encoding="utf-8")
            if args.verify:
                ok, err = _verify_file(path, root)
                return FileResult(
                    path=res.path,
                    removed=res.removed,
                    changed=res.changed,
                    verified=ok,
                    verify_error=err,
                )
        return res

    if args.jobs <= 1 or len(files) <= 1:
        results = [_run_one(f) for f in files]
    else:
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results = list(pool.map(_run_one, files))

    changed_files = [r for r in results if r.changed]
    total_removed = sum(len(r.removed) for r in changed_files)
    intra_count = sum(1 for r in changed_files for rem in r.removed if rem.reason == "intra-file")
    hdr_count = sum(1 for r in changed_files for rem in r.removed if rem.reason == "header-covered")

    if args.json:
        payload: dict[str, Any] = {
            "dry_run": not apply_mode,
            "files_scanned": len(results),
            "files_changed": len(changed_files),
            "total_removed": total_removed,
            "intra_file_removed": intra_count,
            "header_covered_removed": hdr_count,
            "files": [
                {
                    "path": r.path,
                    "removed_count": len(r.removed),
                    "removed": [
                        {
                            "line": rem.line,
                            "end_line": rem.end_line,
                            "ident": rem.ident,
                            "reason": rem.reason,
                            "source_detail": rem.source_detail,
                        }
                        for rem in r.removed
                    ],
                    "verified": r.verified,
                    "verify_error": r.verify_error,
                }
                for r in sorted(changed_files, key=lambda x: (-len(x.removed), x.path))
            ],
        }
        print(json.dumps(payload, indent=2))
    else:
        action = "Removed" if apply_mode else "Would remove"
        print(
            f"{action} {total_removed} duplicate decl(s) ({intra_count} intra-file, "
            f"{hdr_count} header-covered) across {len(changed_files)}/{len(results)} file(s)."
        )
        for r in sorted(changed_files, key=lambda x: (-len(x.removed), x.path))[:30]:
            items = ", ".join(f"{rem.ident}({rem.reason})" for rem in r.removed[:5])
            more = f" (+{len(r.removed) - 5})" if len(r.removed) > 5 else ""
            print(f"  {len(r.removed):3d}  {r.path}: {items}{more}")

    if args.check and total_removed > 0:
        return 1
    if any(r.verified is False for r in changed_files):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())

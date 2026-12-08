"""Detect and safely remove unused ``extern`` declarations from C89 source files.

Usage:
    uv run --frozen python scripts/drop_unused_externs.py [--dry-run | --apply | --check]
        [--jobs N] [--json] [--verify] [PATHS...]

By default, runs in ``--dry-run`` mode and writes nothing.

Preserves:
- Any ``extern`` preceded by an ``/* ADDRESS: ... */`` anchor comment.
- Any ``extern`` whose identifier can be synthesized by a ``##`` token-pasting
  macro in the same file (for example ``prefix_##x`` or ``x##_suffix``).
- ``extern "C"`` linkage blocks and comma-separated multi-declarator statements
  where at least one declarator is used.
- Balanced ``#if`` / ``#ifdef`` / ``#ifndef`` / ``#elif`` / ``#else`` / ``#endif``
  preprocessor blocks (pruning only simple ``#if ... #endif`` blocks that
  become completely empty because of removed ``extern``s).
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
PP_DIRECTIVE_RE = re.compile(r"^\s*#\s*([A-Za-z_][A-Za-z0-9_]*)\b(.*)$", re.DOTALL)
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
TOKEN_PASTE_PREFIX_RE = re.compile(r"([A-Za-z_][A-Za-z0-9_]*)##")
TOKEN_PASTE_SUFFIX_RE = re.compile(r"##([A-Za-z_][A-Za-z0-9_]*)")


@dataclass(frozen=True)
class Token:
    """Lexical token in a C89 file."""

    kind: str  # "ident", "number", "string", "char", "comment", "pp", "punct"
    text: str
    start: int
    end: int
    line: int


@dataclass(frozen=True)
class ExternDecl:
    """One parsed ``extern`` declaration statement."""

    start: int
    end: int  # byte/char offset right after ';'
    line: int
    end_line: int
    idents: tuple[str, ...]
    ident_token_indices: tuple[int, ...]
    is_prototype: bool
    has_address_anchor: bool


@dataclass(frozen=True)
class Removal:
    """One removed ``extern`` declaration."""

    line: int
    end_line: int
    idents: tuple[str, ...]
    kind: str  # "variable" or "prototype"
    text: str


@dataclass(frozen=True)
class FileResult:
    """Analysis / edit result for a single C file."""

    path: str
    removed: tuple[Removal, ...]
    preserved_address: int
    preserved_token_paste: int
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

        # Preprocessor directive (with backslash-newline continuations)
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

        # Block comment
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

        # Line comment
        if ch == "/" and i + 1 < n and src[i + 1] == "/":
            start = i
            start_line = line
            i += 2
            while i < n and src[i] != "\n":
                i += 1
            tokens.append(Token("comment", src[start:i], start, i, start_line))
            continue

        # String or char literal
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

        # Identifier
        if ch.isalpha() or ch == "_":
            start = i
            i += 1
            while i < n and (src[i].isalnum() or src[i] == "_"):
                i += 1
            tokens.append(Token("ident", src[start:i], start, i, line))
            continue

        # Number
        if ch.isdigit():
            start = i
            i += 1
            while i < n and (src[i].isalnum() or src[i] in "._"):
                i += 1
            tokens.append(Token("number", src[start:i], start, i, line))
            continue

        # Punctuation
        tokens.append(Token("punct", ch, i, i + 1, line))
        i += 1

    return tokens


def extract_token_paste_affixes(tokens: list[Token]) -> tuple[set[str], set[str]]:
    """Collect identifier prefixes/suffixes adjacent to ``##`` in ``#define`` directives."""
    prefixes: set[str] = set()
    suffixes: set[str] = set()
    for tok in tokens:
        if tok.kind != "pp":
            continue
        if "##" not in tok.text:
            continue
        m = PP_DIRECTIVE_RE.match(tok.text)
        if not m or m.group(1) != "define":
            continue
        body = m.group(2)
        for pm in TOKEN_PASTE_PREFIX_RE.finditer(body):
            prefixes.add(pm.group(1))
        for sm in TOKEN_PASTE_SUFFIX_RE.finditer(body):
            suffixes.add(sm.group(1))
    return prefixes, suffixes


def _is_protected_by_token_paste(ident: str, prefixes: set[str], suffixes: set[str]) -> bool:
    for p in prefixes:
        if ident.startswith(p):
            return True
    return any(ident.endswith(s) for s in suffixes)


def _has_preceding_address_anchor(tokens: list[Token], extern_idx: int) -> bool:
    """Return True if an ``/* ADDRESS: ... */`` comment immediately precedes this extern."""
    j = extern_idx - 1
    while j >= 0 and tokens[j].kind == "comment":
        if ADDRESS_COMMENT_RE.search(tokens[j].text):
            return True
        j -= 1
    return False


def _extract_declarators(
    tokens: list[Token], start_idx: int, end_idx: int
) -> tuple[tuple[str, ...], tuple[int, ...], bool] | None:
    """Extract declared identifier names, their token indices, and prototype flag.

    Returns ``None`` if the statement is not a plain ``extern`` declaration
    (e.g. ``extern "C"`` or an unparseable construct).
    """
    # Skip `extern "C"`
    j = start_idx + 1
    while j < end_idx and tokens[j].kind == "comment":
        j += 1
    if j < end_idx and tokens[j].kind == "string":
        return None

    # Split top-level (paren_depth == 0, bracket_depth == 0) comma-separated declarators
    paren_depth = 0
    bracket_depth = 0
    brace_depth = 0
    chunks: list[list[int]] = [[]]
    for idx in range(start_idx + 1, end_idx):
        tok = tokens[idx]
        if tok.kind == "comment":
            continue
        if tok.kind == "punct":
            if tok.text == "(":
                paren_depth += 1
            elif tok.text == ")":
                paren_depth = max(0, paren_depth - 1)
            elif tok.text == "[":
                bracket_depth += 1
            elif tok.text == "]":
                bracket_depth = max(0, bracket_depth - 1)
            elif tok.text == "{":
                brace_depth += 1
            elif tok.text == "}":
                brace_depth = max(0, brace_depth - 1)
            elif tok.text == "," and paren_depth == 0 and bracket_depth == 0 and brace_depth == 0:
                chunks.append([])
                continue
        if brace_depth > 0:
            # Skip extern struct/enum body definitions for safety
            return None
        chunks[-1].append(idx)

    idents: list[str] = []
    ident_indices: list[int] = []
    is_proto = False

    for chunk in chunks:
        if not chunk:
            return None
        # Check for function pointer `(*name)(...)` or prototype `name(...)`
        # Walk top-level tokens up to first `[` or `(` (or `=`)
        pdepth = 0
        bdepth = 0
        top_idents: list[int] = []
        fn_ptr_ident: int | None = None
        saw_top_paren = False
        has_initializer = False

        for pos, tidx in enumerate(chunk):
            tok = tokens[tidx]
            if tok.kind == "punct":
                if tok.text == "=" and pdepth == 0 and bdepth == 0:
                    has_initializer = True
                    break
                if tok.text == "(":
                    if pdepth == 0 and bdepth == 0:
                        saw_top_paren = True
                        # Check for `(*ident)(...)` or `(__stdcall *ident)(...)`
                        if pos + 1 < len(chunk):
                            inner_idents: list[int] = []
                            k = pos + 1
                            inner_p = 1
                            saw_star = False
                            saw_comma = False
                            while k < len(chunk) and inner_p > 0:
                                itok = tokens[chunk[k]]
                                if itok.kind == "punct":
                                    if itok.text == "(":
                                        inner_p += 1
                                    elif itok.text == ")":
                                        inner_p -= 1
                                    elif itok.text == "*" and inner_p == 1:
                                        saw_star = True
                                    elif itok.text == "," and inner_p == 1:
                                        saw_comma = True
                                elif itok.kind == "ident" and inner_p == 1:
                                    inner_idents.append(chunk[k])
                                k += 1
                            followed_by_call_or_arr = (
                                k < len(chunk)
                                and tokens[chunk[k]].kind == "punct"
                                and tokens[chunk[k]].text in ("(", "[")
                            )
                            if (
                                saw_star
                                and not saw_comma
                                and followed_by_call_or_arr
                                and inner_idents
                            ):
                                fn_ptr_ident = inner_idents[-1]
                    pdepth += 1
                elif tok.text == ")":
                    pdepth = max(0, pdepth - 1)
                elif tok.text == "[":
                    bdepth += 1
                elif tok.text == "]":
                    bdepth = max(0, bdepth - 1)
            elif tok.kind == "ident" and pdepth == 0 and bdepth == 0:
                top_idents.append(tidx)

        if has_initializer:
            # An extern with an initializer is a definition, never remove.
            return None

        if fn_ptr_ident is not None:
            idents.append(tokens[fn_ptr_ident].text)
            ident_indices.append(fn_ptr_ident)
        elif top_idents:
            chosen = top_idents[-1]
            idents.append(tokens[chosen].text)
            ident_indices.append(chosen)
            if saw_top_paren:
                is_proto = True
        else:
            return None

    return tuple(idents), tuple(ident_indices), is_proto


def find_extern_declarations(tokens: list[Token]) -> list[ExternDecl]:
    """Find all ``extern`` declarations in ``tokens``."""
    decls: list[ExternDecl] = []
    n = len(tokens)
    i = 0
    brace_depth = 0
    stmt_start = True

    while i < n:
        tok = tokens[i]
        if tok.kind in ("comment", "pp"):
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

        if stmt_start and tok.kind == "ident" and tok.text == "extern":
            # Scan forward to terminating ';' at same brace_depth
            j = i + 1
            bdepth = brace_depth
            pdepth = 0
            found_semi = False
            while j < n:
                jt = tokens[j]
                if jt.kind == "punct":
                    if jt.text == "(":
                        pdepth += 1
                    elif jt.text == ")":
                        pdepth = max(0, pdepth - 1)
                    elif jt.text == "{":
                        bdepth += 1
                    elif jt.text == "}":
                        if bdepth == brace_depth:
                            break
                        bdepth = max(0, bdepth - 1)
                    elif jt.text == ";" and bdepth == brace_depth and pdepth == 0:
                        found_semi = True
                        break
                j += 1
            if found_semi:
                parsed = _extract_declarators(tokens, i, j)
                if parsed is not None:
                    idents, ident_indices, is_proto = parsed
                    decls.append(
                        ExternDecl(
                            start=tok.start,
                            end=tokens[j].end,
                            line=tok.line,
                            end_line=tokens[j].line,
                            idents=idents,
                            ident_token_indices=ident_indices,
                            is_prototype=is_proto,
                            has_address_anchor=_has_preceding_address_anchor(tokens, i),
                        )
                    )
                i = j + 1
                stmt_start = True
                continue

        stmt_start = False
        i += 1

    return decls


def _compute_identifier_uses(tokens: list[Token], decls: list[ExternDecl]) -> dict[str, int]:
    """Count identifier occurrences outside comments, strings, and extern declarators."""
    decl_name_tokens: set[int] = set()
    for d in decls:
        decl_name_tokens.update(d.ident_token_indices)

    uses: dict[str, int] = {}
    for idx, tok in enumerate(tokens):
        if idx in decl_name_tokens:
            continue
        if tok.kind == "ident":
            uses[tok.text] = uses.get(tok.text, 0) + 1
        elif tok.kind == "pp":
            m = PP_DIRECTIVE_RE.match(tok.text)
            if not m:
                continue
            directive = m.group(1)
            rest = m.group(2)
            # Ignore #include / #pragma / #error / #line / #undef? Keep #if/#ifdef/#elif/#define
            if directive in ("include", "error", "warning", "line"):
                continue
            for ident_m in IDENT_RE.finditer(rest):
                word = ident_m.group(0)
                uses[word] = uses.get(word, 0) + 1
    return uses


def _prune_empty_if_blocks(text: str) -> str:
    """Remove simple ``#if ... #endif`` blocks that contain only whitespace."""
    lines = text.splitlines(keepends=True)
    changed = True
    while changed:
        changed = False
        stack: list[tuple[int, str, bool]] = []  # (line_idx, directive, has_else_or_elif)
        to_delete: set[int] = set()
        for idx, line in enumerate(lines):
            m = PP_DIRECTIVE_RE.match(line)
            if not m:
                continue
            d = m.group(1)
            if d in ("if", "ifdef", "ifndef"):
                stack.append((idx, d, False))
            elif d in ("elif", "else"):
                if stack:
                    s_idx, s_d, _ = stack[-1]
                    stack[-1] = (s_idx, s_d, True)
            elif d == "endif" and stack:
                s_idx, _, has_branch = stack.pop()
                if not has_branch:
                    inner = "".join(lines[s_idx + 1 : idx])
                    if inner.strip() == "":
                        for k in range(s_idx, idx + 1):
                            to_delete.add(k)
                        changed = True
                        break
        if to_delete:
            lines = [ln for idx, ln in enumerate(lines) if idx not in to_delete]
    return "".join(lines)


def process_source(src: str, path_str: str) -> tuple[str, FileResult]:
    """Analyze ``src`` and return ``(updated_src, FileResult)``."""
    tokens = tokenize_c(src)
    decls = find_extern_declarations(tokens)
    if not decls:
        return src, FileResult(
            path=path_str,
            removed=(),
            preserved_address=0,
            preserved_token_paste=0,
            changed=False,
        )

    prefixes, suffixes = extract_token_paste_affixes(tokens)
    uses = _compute_identifier_uses(tokens, decls)

    removals: list[Removal] = []
    remove_spans: list[tuple[int, int]] = []
    preserved_addr = 0
    preserved_tp = 0

    for d in decls:
        if d.has_address_anchor:
            preserved_addr += 1
            continue
        if any(_is_protected_by_token_paste(ident, prefixes, suffixes) for ident in d.idents):
            preserved_tp += 1
            continue
        if all(uses.get(ident, 0) == 0 for ident in d.idents):
            kind = "prototype" if d.is_prototype else "variable"
            removals.append(
                Removal(
                    line=d.line,
                    end_line=d.end_line,
                    idents=d.idents,
                    kind=kind,
                    text=src[d.start : d.end],
                )
            )
            remove_spans.append((d.start, d.end))

    if not remove_spans:
        return src, FileResult(
            path=path_str,
            removed=(),
            preserved_address=preserved_addr,
            preserved_token_paste=preserved_tp,
            changed=False,
        )

    # Apply removals from back to front, expanding to full lines when alone on line
    new_src = src
    for start, end in reversed(remove_spans):
        line_start = new_src.rfind("\n", 0, start) + 1
        line_end = new_src.find("\n", end)
        if line_end == -1:
            line_end = len(new_src)
        else:
            line_end += 1  # include trailing newline

        prefix_on_line = new_src[line_start:start]
        suffix_on_line = new_src[
            end : line_end - (1 if new_src[line_end - 1 : line_end] == "\n" else 0)
        ]
        # Also allow trailing /* ... */ or // ... comment on the same line
        suffix_stripped = re.sub(r"/\*.*?\*/", "", suffix_on_line)
        suffix_stripped = re.sub(r"//.*", "", suffix_stripped)

        if prefix_on_line.strip() == "" and suffix_stripped.strip() == "":
            new_src = new_src[:line_start] + new_src[line_end:]
        else:
            # Inline with other code on same line; remove just the declaration
            trim_end = end
            while trim_end < len(new_src) and new_src[trim_end] in " \t":
                trim_end += 1
            new_src = new_src[:start] + new_src[trim_end:]

    new_src = _prune_empty_if_blocks(new_src)

    return new_src, FileResult(
        path=path_str,
        removed=tuple(removals),
        preserved_address=preserved_addr,
        preserved_token_paste=preserved_tp,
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


def _process_one(path: Path, root: Path, apply: bool, verify: bool) -> FileResult:
    try:
        rel = str(path.relative_to(root))
    except ValueError:
        rel = str(path)
    src = path.read_text(encoding="utf-8", errors="replace")
    new_src, res = process_source(src, rel)
    if apply and res.changed:
        path.write_text(new_src, encoding="utf-8")
        if verify:
            ok, err = _verify_file(path, root)
            return FileResult(
                path=res.path,
                removed=res.removed,
                preserved_address=res.preserved_address,
                preserved_token_paste=res.preserved_token_paste,
                changed=res.changed,
                verified=ok,
                verify_error=err,
            )
    return res


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Safely detect and remove unused extern declarations in C89 .c files."
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--dry-run",
        action="store_true",
        help="Preview removals without modifying files (default).",
    )
    mode.add_argument(
        "--apply",
        action="store_true",
        help="Write removals to files.",
    )
    mode.add_argument(
        "--check",
        action="store_true",
        help="Exit 1 if any unused extern declarations are found.",
    )
    parser.add_argument(
        "-j",
        "--jobs",
        type=int,
        default=min(8, os.cpu_count() or 4),
        help="Worker threads (default: min(8, cpu_count)).",
    )
    parser.add_argument(
        "--json",
        action="store_true",
        help="Emit structured JSON output.",
    )
    parser.add_argument(
        "--verify",
        action="store_true",
        help="With --apply, run 'rebrew test <file> --no-promote --json' on each modified file.",
    )
    parser.add_argument(
        "paths",
        nargs="*",
        help="C files or directories to scan (default: src/Develop).",
    )
    args = parser.parse_args(argv)

    root = Path.cwd()
    files = _collect_c_files(args.paths, root)
    apply_mode = bool(args.apply)

    if args.jobs <= 1 or len(files) <= 1:
        results = [_process_one(f, root, apply_mode, bool(args.verify)) for f in files]
    else:
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results = list(
                pool.map(lambda f: _process_one(f, root, apply_mode, bool(args.verify)), files)
            )

    changed_files = [r for r in results if r.changed]
    total_removed = sum(len(r.removed) for r in changed_files)
    total_addr = sum(r.preserved_address for r in results)
    total_tp = sum(r.preserved_token_paste for r in results)

    if args.json:
        payload: dict[str, Any] = {
            "dry_run": not apply_mode,
            "files_scanned": len(results),
            "files_changed": len(changed_files),
            "total_removed": total_removed,
            "preserved_address": total_addr,
            "preserved_token_paste": total_tp,
            "files": [
                {
                    "path": r.path,
                    "removed_count": len(r.removed),
                    "removed": [
                        {
                            "line": rem.line,
                            "end_line": rem.end_line,
                            "idents": list(rem.idents),
                            "kind": rem.kind,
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
            f"{action} {total_removed} unused extern(s) across "
            f"{len(changed_files)}/{len(results)} file(s) "
            f"(preserved {total_addr} ADDRESS-anchored, {total_tp} token-pasted)."
        )
        for r in sorted(changed_files, key=lambda x: (-len(x.removed), x.path))[:30]:
            idents = ", ".join(",".join(rem.idents) for rem in r.removed[:6])
            more = f" (+{len(r.removed) - 6})" if len(r.removed) > 6 else ""
            print(f"  {len(r.removed):3d}  {r.path}: {idents}{more}")

    if args.check and total_removed > 0:
        return 1
    if any(r.verified is False for r in changed_files):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())

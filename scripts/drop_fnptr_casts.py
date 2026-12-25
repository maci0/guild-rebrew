"""Detect and safely remove redundant direct function-pointer call casts in C89 sources.

Usage:
    uv run --frozen python scripts/drop_fnptr_casts.py [--dry-run | --apply | --check]
        [--verify] [--check-clang-tidy] [--callee NAME ...] [--skip-list FILE]
        [--max-files N] [--timeout SECONDS] [--json] [PATHS...]

Rewrites call-site casts of the form:
    ((<ret> ([__cdecl|__stdcall|__fastcall|WINAPI|CALLBACK|APIENTRY] *) (<params>)) <ident>)(...)
to:
    <ident>(...)

Only simple identifier callees are matched (never struct fields, pointer dereferences,
subscripts, address-of expressions, comments, string/char literals, or preprocessor
directives). With ``--apply --verify``, each candidate file is tested via
``rebrew test <file> --source-targets --no-promote --json`` (and optionally
``scripts/clang-tidy-hook.sh`` when ``--check-clang-tidy`` is enabled); on regression,
binary-search isolation keeps only sites that preserve or improve every row's status,
graded similarity, and instruction diff, restoring exact original bytes for any site
or file that fails.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from bisect import bisect_left, bisect_right
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
from tempfile import TemporaryDirectory
from typing import Any

CALLCONV_TOKENS: frozenset[str] = frozenset(
    {"__cdecl", "__stdcall", "__fastcall", "WINAPI", "CALLBACK", "APIENTRY"}
)
TYPE_QUALIFIERS: frozenset[str] = frozenset({"const", "volatile"})
FORBIDDEN_RET_KEYWORDS: frozenset[str] = frozenset(
    {
        "auto",
        "break",
        "case",
        "continue",
        "default",
        "do",
        "else",
        "extern",
        "for",
        "goto",
        "if",
        "register",
        "return",
        "sizeof",
        "static",
        "switch",
        "typedef",
        "while",
    }
)
C_KEYWORDS: frozenset[str] = (
    FORBIDDEN_RET_KEYWORDS
    | CALLCONV_TOKENS
    | TYPE_QUALIFIERS
    | frozenset(
        {
            "char",
            "double",
            "enum",
            "float",
            "int",
            "long",
            "short",
            "signed",
            "struct",
            "union",
            "unsigned",
            "void",
        }
    )
)
FORBIDDEN_PARAM_PUNCT: frozenset[str] = frozenset({";", "{", "}", "=", "?", ":", "->"})
FORBIDDEN_PARAM_OUTER_PUNCT: frozenset[str] = frozenset(
    {"+", "-", "/", "%", "!", "~", "&", "|", "^", "<", ">"}
)
STATUS_RANK: dict[str, int] = {
    "STUB": 1,
    "SIZE_MISMATCH": 2,
    "NEAR_MATCHING": 3,
    "PROVEN": 4,
    "RELOC": 5,
    "EXACT": 6,
}
DEFAULT_TIMEOUT = 900.0
METADATA_FILE = "rebrew-functions.toml"
CLANG_TIDY_HOOK = "scripts/clang-tidy-hook.sh"
CONTEXT_MAX_LEN = 100
CLANG_DIAG_RE = re.compile(
    r"^(?P<file>.+?):(?P<line>\d+)(?::\d+)?:\s*(?:fatal\s+)?(?:error|warning):"
)


@dataclass(frozen=True)
class Token:
    """One lexical token in a C89 source file."""

    kind: str  # "ident", "number", "string", "char", "comment", "pp", "punct"
    text: str
    start: int
    end: int
    line: int
    col: int


@dataclass(frozen=True, order=True)
class Candidate:
    """One direct function-pointer call-site cast candidate."""

    path: str
    line: int
    col: int
    start: int
    end: int
    call_end: int
    callee: str
    cast_type: str
    original: str
    context: str

    @property
    def skip_key(self) -> str:
        """Return a stable line-independent key for ``--skip-list``."""
        return f"{self.path}:{self.callee}:{self.context}"


@dataclass(frozen=True)
class SkipRules:
    """Parsed entries from a ``--skip-list`` file."""

    files: frozenset[str] = frozenset()
    lines: frozenset[tuple[str, int]] = frozenset()
    callees: frozenset[tuple[str, str]] = frozenset()
    keys: frozenset[str] = frozenset()

    def matches(self, cand: Candidate) -> bool:
        """Return True if *cand* is matched by any skip-list rule."""
        return (
            cand.path in self.files
            or (cand.path, cand.line) in self.lines
            or (cand.path, cand.callee) in self.callees
            or cand.skip_key in self.keys
        )


@dataclass(frozen=True)
class RowMetrics:
    """Comparable verification metrics for one ``rebrew test`` function row."""

    status: str
    graded_similarity: float | None
    instr_diff: int | None
    similarity: float | None = None
    match_count: int | None = None


@dataclass(frozen=True)
class FileResult:
    """Analysis and optional edit/verification result for a single C file."""

    path: str
    found: tuple[Candidate, ...]
    applied: tuple[Candidate, ...]
    reverted: tuple[Candidate, ...]
    skipped: tuple[tuple[Candidate, str], ...]
    changed: bool
    verified: bool | None = None
    verify_error: str | None = None


def tokenize_c(src: str) -> list[Token]:
    """Tokenize C89 source while preserving exact offsets, lines, and columns."""
    tokens: list[Token] = []
    n = len(src)
    i = 0
    line = 1
    line_start = 0
    at_line_start = True

    while i < n:
        ch = src[i]

        if ch == "\n":
            line += 1
            i += 1
            line_start = i
            at_line_start = True
            continue

        if ch in " \t\r\f\v":
            i += 1
            continue

        # Preprocessor directive (with backslash-newline continuations).
        if ch == "#" and at_line_start:
            start = i
            start_line = line
            start_col = i - line_start + 1
            while i < n:
                if src[i] == "\\" and i + 1 < n and src[i + 1] == "\n":
                    line += 1
                    i += 2
                    line_start = i
                    continue
                if src[i] == "\\" and i + 2 < n and src[i + 1] == "\r" and src[i + 2] == "\n":
                    line += 1
                    i += 3
                    line_start = i
                    continue
                if src[i] == "\n":
                    break
                i += 1
            tokens.append(Token("pp", src[start:i], start, i, start_line, start_col))
            at_line_start = False
            continue

        at_line_start = False

        # Block comment.
        if ch == "/" and i + 1 < n and src[i + 1] == "*":
            start = i
            start_line = line
            start_col = i - line_start + 1
            i += 2
            while i < n:
                if src[i] == "\n":
                    line += 1
                    line_start = i + 1
                elif src[i] == "*" and i + 1 < n and src[i + 1] == "/":
                    i += 2
                    break
                i += 1
            tokens.append(Token("comment", src[start:i], start, i, start_line, start_col))
            continue

        # Line comment.
        if ch == "/" and i + 1 < n and src[i + 1] == "/":
            start = i
            start_line = line
            start_col = i - line_start + 1
            i += 2
            while i < n and src[i] != "\n":
                i += 1
            tokens.append(Token("comment", src[start:i], start, i, start_line, start_col))
            continue

        # String or character literal.
        if ch in ('"', "'"):
            quote = ch
            kind = "string" if quote == '"' else "char"
            start = i
            start_line = line
            start_col = i - line_start + 1
            i += 1
            while i < n:
                c = src[i]
                if c == "\\" and i + 1 < n:
                    if src[i + 1] == "\n":
                        line += 1
                        line_start = i + 2
                    i += 2
                    continue
                if c == "\n":
                    line += 1
                    line_start = i + 1
                i += 1
                if c == quote:
                    break
            tokens.append(Token(kind, src[start:i], start, i, start_line, start_col))
            continue

        # Identifier.
        if ch.isalpha() or ch == "_":
            start = i
            start_col = i - line_start + 1
            i += 1
            while i < n and (src[i].isalnum() or src[i] == "_"):
                i += 1
            tokens.append(Token("ident", src[start:i], start, i, line, start_col))
            continue

        # Numeric literal.
        if ch.isdigit():
            start = i
            start_col = i - line_start + 1
            i += 1
            while i < n and (src[i].isalnum() or src[i] in "._"):
                i += 1
            tokens.append(Token("number", src[start:i], start, i, line, start_col))
            continue

        # Multi-character punctuators needed for C grammar checks.
        if ch == "." and i + 2 < n and src[i + 1] == "." and src[i + 2] == ".":
            tokens.append(Token("punct", "...", i, i + 3, line, i - line_start + 1))
            i += 3
            continue
        if ch == "-" and i + 1 < n and src[i + 1] == ">":
            tokens.append(Token("punct", "->", i, i + 2, line, i - line_start + 1))
            i += 2
            continue

        tokens.append(Token("punct", ch, i, i + 1, line, i - line_start + 1))
        i += 1

    return tokens


def _match_parens(tokens: list[Token]) -> dict[int, int]:
    """Return a map from each '(' token index to its matching ')' index."""
    pairs: dict[int, int] = {}
    stack: list[int] = []
    for idx, tok in enumerate(tokens):
        if tok.kind == "punct":
            if tok.text == "(":
                stack.append(idx)
            elif tok.text == ")" and stack:
                pairs[stack.pop()] = idx
    return pairs


def _find_matching_open(tokens: list[Token], close_idx: int) -> int | None:
    """Walk backward from ')' at *close_idx* to find its matching '('."""
    if close_idx < 0 or tokens[close_idx].kind != "punct" or tokens[close_idx].text != ")":
        return None
    depth = 0
    for idx in range(close_idx, -1, -1):
        tok = tokens[idx]
        if tok.kind == "punct":
            if tok.text == ")":
                depth += 1
            elif tok.text == "(":
                depth -= 1
                if depth == 0:
                    return idx
    return None


def _is_valid_ret_type(ret_toks: list[Token]) -> bool:
    """Return True if *ret_toks* is a plausible C89 return-type specifier sequence."""
    if not ret_toks:
        return False
    saw_ident = False
    for tok in ret_toks:
        if tok.kind == "ident":
            if tok.text in FORBIDDEN_RET_KEYWORDS:
                return False
            saw_ident = True
        elif tok.kind == "punct" and tok.text == "*":
            continue
        else:
            return False
    return saw_ident


def _is_valid_param_list(param_toks: list[Token]) -> bool:
    """Return True if *param_toks* is a syntactically valid C89 parameter list."""
    pdepth = 0
    bdepth = 0
    for tok in param_toks:
        if tok.kind in ("string", "char"):
            return False
        if tok.kind == "ident" and bdepth == 0 and tok.text in FORBIDDEN_RET_KEYWORDS:
            return False
        if tok.kind == "punct":
            if tok.text in FORBIDDEN_PARAM_PUNCT:
                return False
            if bdepth == 0 and tok.text in FORBIDDEN_PARAM_OUTER_PUNCT:
                return False
            if tok.text == "(":
                pdepth += 1
            elif tok.text == ")":
                pdepth -= 1
                if pdepth < 0:
                    return False
            elif tok.text == "[":
                bdepth += 1
            elif tok.text == "]":
                bdepth -= 1
                if bdepth < 0:
                    return False
    return pdepth == 0 and bdepth == 0


def _is_abstract_fnptr_suffix(toks: list[Token]) -> bool:
    """Return True if *toks* is ``([<cc>] *) (<params>)`` (possibly nested)."""
    if not toks or toks[-1].kind != "punct" or toks[-1].text != ")":
        return False
    params_open = _find_matching_open(toks, len(toks) - 1)
    if params_open is None or params_open == 0:
        return False
    if not _is_valid_param_list(toks[params_open + 1 : -1]):
        return False
    ptr_close = params_open - 1
    if toks[ptr_close].kind != "punct" or toks[ptr_close].text != ")":
        return False
    ptr_open = _find_matching_open(toks, ptr_close)
    if ptr_open != 0:
        return False
    return _is_valid_ptr_group(toks[ptr_open + 1 : ptr_close])


def _is_valid_ptr_group(ptr_toks: list[Token]) -> bool:
    """Validate the ``([<cc>] *)`` declarator inside a function-pointer cast.

    Supports both plain ``([<cc>] * [const|volatile]*)`` and nested return-fnptr
    declarators such as ``* (*)(int)`` (from ``void (*(*)(int))(void)``).
    """
    if not ptr_toks:
        return False
    i = 0
    n = len(ptr_toks)
    # Optional leading calling convention or qualifier before '*'.
    while (
        i < n
        and ptr_toks[i].kind == "ident"
        and (ptr_toks[i].text in CALLCONV_TOKENS or ptr_toks[i].text in TYPE_QUALIFIERS)
    ):
        i += 1
    if i >= n or ptr_toks[i].kind != "punct" or ptr_toks[i].text != "*":
        return False
    i += 1
    # Optional cv-qualifiers after '*'.
    while i < n and ptr_toks[i].kind == "ident" and ptr_toks[i].text in TYPE_QUALIFIERS:
        i += 1
    if i == n:
        return True
    # Nested function-pointer return type: ``* (<inner-ptr>)(<inner-params>)``.
    return _is_abstract_fnptr_suffix(ptr_toks[i:])


def _is_fnptr_type(type_toks: list[Token]) -> bool:
    """Return True if *type_toks* is a C89 abstract function-pointer type name."""
    if not type_toks or type_toks[-1].kind != "punct" or type_toks[-1].text != ")":
        return False
    params_open = _find_matching_open(type_toks, len(type_toks) - 1)
    if params_open is None or params_open == 0:
        return False
    if not _is_valid_param_list(type_toks[params_open + 1 : -1]):
        return False
    ptr_close = params_open - 1
    if type_toks[ptr_close].kind != "punct" or type_toks[ptr_close].text != ")":
        return False
    ptr_open = _find_matching_open(type_toks, ptr_close)
    if ptr_open is None or ptr_open == 0:
        return False
    if not _is_valid_ret_type(type_toks[:ptr_open]):
        return False
    return _is_valid_ptr_group(type_toks[ptr_open + 1 : ptr_close])


def _format_type_tokens(toks: list[Token]) -> str:
    """Format token sequence into a compact, deterministic type string."""
    parts: list[str] = []
    for tok in toks:
        t = tok.text
        if not parts:
            parts.append(t)
            continue
        prev = parts[-1]
        if (
            t in (",", ")", "]", "[")
            or prev in ("(", "[")
            or (t == "(" and prev in (")", "*"))
            or (t == "*" and prev in ("*", "("))
        ):
            parts.append(t)
        else:
            parts.append(" " + t)
    return "".join(parts)


def _normalize_context(callee: str, call_args: str) -> str:
    """Build a compact, collision-free single-line context string for skip-list keys."""
    collapsed = " ".join(f"{callee}{call_args}".split())
    if len(collapsed) <= CONTEXT_MAX_LEN:
        return collapsed
    digest = hashlib.sha256(collapsed.encode("utf-8", errors="surrogateescape")).hexdigest()[:8]
    return f"{collapsed[: CONTEXT_MAX_LEN - 12]}...#{digest}"


def find_candidates(src: str, path_str: str) -> list[Candidate]:
    """Locate all direct function-pointer call-site casts in *src*."""
    all_tokens = tokenize_c(src)
    code_indices = [idx for idx, t in enumerate(all_tokens) if t.kind not in ("comment", "pp")]
    code_tokens = [all_tokens[idx] for idx in code_indices]
    match_paren = _match_parens(code_tokens)

    candidates: list[Candidate] = []
    n = len(code_tokens)
    pos = 0
    while pos < n:
        tok = code_tokens[pos]
        if tok.kind != "punct" or tok.text != "(" or pos not in match_paren:
            pos += 1
            continue

        outer_close = match_paren[pos]
        call_open = outer_close + 1
        if (
            call_open >= n
            or code_tokens[call_open].kind != "punct"
            or code_tokens[call_open].text != "("
            or call_open not in match_paren
        ):
            pos += 1
            continue

        # Never cross preprocessor directives or silently delete comments inside the cast span.
        all_lo = code_indices[pos]
        all_hi = code_indices[outer_close]
        all_call_open = code_indices[call_open]
        if any(all_tokens[k].kind in ("pp", "comment") for k in range(all_lo, all_hi + 1)):
            pos += 1
            continue
        if any(all_tokens[k].kind == "pp" for k in range(all_hi + 1, all_call_open)):
            pos += 1
            continue

        # Peel unambiguous extra wrapping parens around the cast expression itself.
        inner_lo = pos + 1
        inner_hi = outer_close - 1
        while (
            inner_lo <= inner_hi
            and code_tokens[inner_lo].kind == "punct"
            and code_tokens[inner_lo].text == "("
            and match_paren.get(inner_lo) == inner_hi
        ):
            inner_lo += 1
            inner_hi -= 1

        if (
            inner_lo > inner_hi
            or code_tokens[inner_lo].kind != "punct"
            or code_tokens[inner_lo].text != "("
            or inner_lo not in match_paren
        ):
            pos += 1
            continue

        type_open = inner_lo
        type_close = match_paren[type_open]
        if type_close >= inner_hi:
            pos += 1
            continue

        # Operand after the cast must be a simple identifier (with optional wrapping parens).
        op_lo = type_close + 1
        op_hi = inner_hi
        while (
            op_lo <= op_hi
            and code_tokens[op_lo].kind == "punct"
            and code_tokens[op_lo].text == "("
            and match_paren.get(op_lo) == op_hi
        ):
            op_lo += 1
            op_hi -= 1

        if (
            op_lo != op_hi
            or code_tokens[op_lo].kind != "ident"
            or code_tokens[op_lo].text in C_KEYWORDS
        ):
            pos += 1
            continue

        type_toks = code_tokens[type_open + 1 : type_close]
        if not _is_fnptr_type(type_toks):
            pos += 1
            continue

        callee = code_tokens[op_lo].text
        start = code_tokens[pos].start
        end = code_tokens[outer_close].end
        call_close = match_paren[call_open]
        call_end = code_tokens[call_close].end
        call_args = src[code_tokens[call_open].start : call_end]

        candidates.append(
            Candidate(
                path=path_str,
                line=code_tokens[pos].line,
                col=code_tokens[pos].col,
                start=start,
                end=end,
                call_end=call_end,
                callee=callee,
                cast_type=_format_type_tokens(type_toks),
                original=src[start:end],
                context=_normalize_context(callee, call_args),
            )
        )
        # Advance to call_open so nested casts inside call arguments are still visited.
        pos = call_open

    return candidates


def apply_candidates_with_line_ranges(
    src: str, candidates: list[Candidate]
) -> tuple[str, dict[Candidate, tuple[int, int]]]:
    """Rewrite *src* and return ``(new_text, {cand: (start_line, end_line)})``.

    Each ``(start_line, end_line)`` pair is 1-based inclusive in ``new_text`` and spans
    the full rewritten call expression (callee through closing ``)`` of its arguments),
    accounting for any line-count shifts caused by earlier multiline cast removals.
    """
    if not candidates:
        return src, {}

    ordered = sorted(candidates, key=lambda c: c.start)
    parts: list[str] = []
    edits: list[tuple[int, int, int, int]] = []  # (orig_start, orig_end, new_start, new_end)
    cursor = 0
    new_cursor = 0

    for cand in ordered:
        prefix = (
            " "
            if cand.start > 0 and (src[cand.start - 1].isalnum() or src[cand.start - 1] == "_")
            else ""
        )
        slice_end = cand.end
        ws_end = slice_end
        while ws_end < len(src) and src[ws_end] in " \t":
            ws_end += 1
        if ws_end < len(src) and src[ws_end] == "(":
            slice_end = ws_end

        unchanged = src[cursor : cand.start]
        parts.append(unchanged)
        new_cursor += len(unchanged)

        rep = prefix + cand.callee
        new_start = new_cursor
        parts.append(rep)
        new_cursor += len(rep)
        new_end = new_cursor

        edits.append((cand.start, slice_end, new_start, new_end))
        cursor = slice_end

    parts.append(src[cursor:])
    new_text = "".join(parts)

    edit_starts = [e[0] for e in edits]
    newline_offsets = [idx for idx, ch in enumerate(new_text) if ch == "\n"]

    def _map_offset(orig_pos: int) -> int:
        idx = bisect_right(edit_starts, orig_pos)
        if idx == 0:
            return orig_pos
        _orig_s, orig_e, _new_s, new_e = edits[idx - 1]
        if orig_pos < orig_e:
            return new_e
        return new_e + (orig_pos - orig_e)

    line_ranges: dict[Candidate, tuple[int, int]] = {}
    for cand, (_orig_s, _orig_e, new_start, _new_e) in zip(ordered, edits, strict=True):
        new_call_end = _map_offset(cand.call_end)
        end_offset = max(new_start, new_call_end - 1)
        start_line = bisect_left(newline_offsets, new_start) + 1
        end_line = bisect_left(newline_offsets, end_offset) + 1
        line_ranges[cand] = (start_line, end_line)

    return new_text, line_ranges


def apply_candidates(src: str, candidates: list[Candidate]) -> str:
    """Rewrite *src* by replacing each candidate cast span with its callee identifier."""
    new_text, _ = apply_candidates_with_line_ranges(src, candidates)
    return new_text


def _normalize_skip_path(raw: str) -> str:
    norm = raw.strip().replace("\\", "/")
    while norm.startswith("./"):
        norm = norm[2:]
    return norm


def load_skip_list(path: Path) -> SkipRules:
    """Load skip rules from *path*.

    Supported non-empty, non-comment (``#``) entry formats:
      - ``path``: skip all sites in a file
      - ``path:line``: skip a specific 1-based line in a file
      - ``path:callee``: skip all sites calling ``callee`` in a file
      - ``path:callee:context``: skip an exact site matching ``Candidate.skip_key``
    """
    files: set[str] = set()
    lines: set[tuple[str, int]] = set()
    callees: set[tuple[str, str]] = set()
    keys: set[str] = set()

    for raw_line in path.read_text(encoding="utf-8").splitlines():
        entry = raw_line.strip()
        if not entry or entry.startswith("#"):
            continue
        parts = entry.split(":", 2)
        norm_path = _normalize_skip_path(parts[0])
        if len(parts) == 1:
            files.add(norm_path)
        elif len(parts) == 2:
            second = parts[1].strip()
            if second.isdigit():
                lines.add((norm_path, int(second)))
            else:
                callees.add((norm_path, second))
        else:
            callee = parts[1].strip()
            context = parts[2].strip()
            keys.add(f"{norm_path}:{callee}:{context}")

    return SkipRules(
        files=frozenset(files),
        lines=frozenset(lines),
        callees=frozenset(callees),
        keys=frozenset(keys),
    )


def _to_float(val: object) -> float | None:
    if isinstance(val, bool) or val is None:
        return None
    if isinstance(val, (int, float)):
        return float(val)
    return None


def _to_int(val: object) -> int | None:
    if isinstance(val, bool) or val is None:
        return None
    if isinstance(val, int):
        return val
    return None


def _extract_row_metrics(row: dict[str, Any]) -> RowMetrics:
    status = str(row.get("status"))
    graded_sim = _to_float(row.get("graded_similarity"))
    sim = _to_float(row.get("similarity"))
    match_count = _to_int(row.get("match_count"))

    instr_diff: int | None = None
    target_insns = _to_int(row.get("target_instructions"))
    cand_insns = _to_int(row.get("candidate_instructions"))
    graded = row.get("graded")
    level_pairs = graded.get("level_pairs") if isinstance(graded, dict) else None
    if (
        target_insns is not None
        and cand_insns is not None
        and isinstance(level_pairs, list)
        and len(level_pairs) >= 1
    ):
        exact_pairs = _to_int(level_pairs[0])
        if exact_pairs is not None:
            instr_diff = target_insns + cand_insns - 2 * exact_pairs

    return RowMetrics(
        status=status,
        graded_similarity=graded_sim,
        instr_diff=instr_diff,
        similarity=sim,
        match_count=match_count,
    )


def parse_test_json(stdout: str) -> dict[str, RowMetrics] | None:
    """Parse ``rebrew test <file> --source-targets --no-promote --json`` output."""
    try:
        doc = json.loads(stdout)
    except json.JSONDecodeError:
        return None
    targets = doc.get("targets") if isinstance(doc, dict) else None
    if not isinstance(targets, dict):
        return None

    rows: dict[str, RowMetrics] = {}
    for target, outcome in targets.items():
        if not isinstance(outcome, dict) or "skipped" in outcome:
            continue
        nested = outcome.get("result") if "error" in outcome else None
        entry = nested if isinstance(nested, dict) else outcome
        if "status" not in entry and "results" not in entry:
            return None
        raw_results = entry.get("results", [entry])
        if not isinstance(raw_results, list):
            return None
        for row in raw_results:
            if not isinstance(row, dict):
                continue
            key = f"{target}:{row.get('va')}:{row.get('symbol')}"
            rows[key] = _extract_row_metrics(row)
        if not raw_results:
            rows[f"{target}:none"] = RowMetrics(
                status="NO_ROWS", graded_similarity=None, instr_diff=None
            )
    return rows


def status_rank(status: str) -> int:
    """Return numeric strength rank for a Rebrew status (higher is stronger)."""
    return STATUS_RANK.get(status, 0)


def is_acceptable_transition(
    baseline: dict[str, RowMetrics],
    candidate: dict[str, RowMetrics] | None,
) -> bool:
    """Return True if *candidate* preserves or improves every row in *baseline*."""
    if not candidate or set(candidate.keys()) != set(baseline.keys()):
        return False

    for key, base in baseline.items():
        cur = candidate[key]
        if cur.status == "COMPILE_ERROR":
            return False
        base_rank = status_rank(base.status)
        cur_rank = status_rank(cur.status)
        if cur_rank < base_rank:
            return False
        if base_rank == 0 and cur.status != base.status:
            return False

        if base.graded_similarity is not None:
            if cur.graded_similarity is not None:
                if cur.graded_similarity < base.graded_similarity:
                    return False
            elif cur_rank < STATUS_RANK["RELOC"]:
                return False

        if base.instr_diff is not None:
            if cur.instr_diff is not None:
                if cur.instr_diff > base.instr_diff:
                    return False
            elif cur_rank < STATUS_RANK["RELOC"]:
                return False

        if base.graded_similarity is None and cur.graded_similarity is None:
            if (
                base.similarity is not None
                and cur.similarity is not None
                and cur.similarity < base.similarity
            ):
                return False
            if (
                base.match_count is not None
                and cur.match_count is not None
                and cur.status == base.status
                and cur.match_count < base.match_count
            ):
                return False

    return True


def _run_rebrew_test(root: Path, rel: str, timeout: float) -> dict[str, RowMetrics] | None:
    """Execute ``rebrew test <rel> --source-targets --no-promote --json``."""
    cmd = [
        "uv",
        "run",
        "--frozen",
        "rebrew",
        "test",
        rel,
        "--source-targets",
        "--no-promote",
        "--json",
    ]
    try:
        proc = subprocess.run(  # noqa: S603
            cmd,
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired:
        return None
    return parse_test_json(proc.stdout)


def _is_git_tracked_at_head(root: Path, rel: str, timeout: float) -> bool:
    """Return True if *rel* exists in git ``HEAD`` under *root*."""
    cmd = ["git", "cat-file", "-e", f"HEAD:{rel}"]
    try:
        proc = subprocess.run(  # noqa: S603
            cmd,
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired, OSError:
        return False
    return proc.returncode == 0


def parse_clang_tidy_diagnostic_lines(output: str, root: Path, rel: str) -> set[int]:
    """Extract 1-based error/warning line numbers targeting *rel* from clang-tidy output."""
    target = (root / rel).resolve()
    lines: set[int] = set()
    for raw_line in output.splitlines():
        m = CLANG_DIAG_RE.match(raw_line)
        if not m:
            continue
        diag_path = Path(m.group("file").strip())
        if not diag_path.is_absolute():
            diag_path = root / diag_path
        if diag_path.resolve() == target:
            lines.add(int(m.group("line")))
    return lines


def _run_clang_tidy(root: Path, rel: str, timeout: float) -> tuple[bool, set[int]]:
    """Run ``scripts/clang-tidy-hook.sh`` on *rel* and return ``(passed, diag_lines)``.

    When *rel* is tracked at git ``HEAD``, stages *rel* into a temporary ``GIT_INDEX_FILE``
    seeded from ``HEAD`` and runs ``--staged <rel>`` so unchanged pre-existing compiler
    errors on ``HEAD`` are discounted while any new diagnostic on edited lines fails,
    without touching the repository's real git index. Otherwise invokes the hook directly
    on *rel*.
    """
    hook = root / CLANG_TIDY_HOOK
    if not hook.is_file():
        return False, set()

    try:
        if _is_git_tracked_at_head(root, rel, timeout):
            with TemporaryDirectory(prefix="drop-fnptr-git-idx-") as tmp_dir:
                env = {**os.environ, "GIT_INDEX_FILE": str(Path(tmp_dir) / "index")}
                read_cmd = ["git", "read-tree", "HEAD"]
                read_proc = subprocess.run(  # noqa: S603
                    read_cmd,
                    cwd=root,
                    env=env,
                    capture_output=True,
                    text=True,
                    check=False,
                    timeout=timeout,
                )
                if read_proc.returncode != 0:
                    return False, set()
                add_cmd = ["git", "add", "--", rel]
                add_proc = subprocess.run(  # noqa: S603
                    add_cmd,
                    cwd=root,
                    env=env,
                    capture_output=True,
                    text=True,
                    check=False,
                    timeout=timeout,
                )
                if add_proc.returncode != 0:
                    return False, set()
                hook_cmd = ["bash", str(hook), "--staged", rel]
                proc = subprocess.run(  # noqa: S603
                    hook_cmd,
                    cwd=root,
                    env=env,
                    capture_output=True,
                    text=True,
                    check=False,
                    timeout=timeout,
                )
                if proc.returncode == 0:
                    return True, set()
                diag_lines = parse_clang_tidy_diagnostic_lines(
                    f"{proc.stdout}\n{proc.stderr}", root, rel
                )
                return False, diag_lines

        hook_cmd = ["bash", str(hook), rel]
        proc = subprocess.run(  # noqa: S603
            hook_cmd,
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired, OSError:
        return False, set()
    if proc.returncode == 0:
        return True, set()
    diag_lines = parse_clang_tidy_diagnostic_lines(f"{proc.stdout}\n{proc.stderr}", root, rel)
    return False, diag_lines


@dataclass(frozen=True)
class _TrialOutcome:
    """Result of one verification trial on a candidate subset."""

    passed: bool
    clang_tidy_diag_lines: frozenset[int] = frozenset()
    line_ranges: dict[Candidate, tuple[int, int]] | None = None


def _snapshot_metadata(root: Path) -> tuple[Path, bytes | None]:
    meta = root / METADATA_FILE
    if meta.is_file():
        return meta, meta.read_bytes()
    return meta, None


def _restore_metadata(meta: Path, before: bytes | None) -> None:
    if before is None or not meta.is_file():
        return
    if meta.read_bytes() != before:
        meta.chmod(meta.stat().st_mode | 0o200)
        meta.write_bytes(before)


def _trial_subset(
    root: Path,
    rel: str,
    orig_text: str,
    subset: list[Candidate],
    baseline: dict[str, RowMetrics],
    timeout: float,
    check_clang_tidy: bool = False,
) -> _TrialOutcome:
    """Write *subset* applied to *orig_text*, run rebrew test (and optional clang-tidy)."""
    meta, before = _snapshot_metadata(root)
    new_text, line_ranges = apply_candidates_with_line_ranges(orig_text, subset)
    (root / rel).write_bytes(new_text.encode("utf-8", errors="surrogateescape"))
    try:
        rows = _run_rebrew_test(root, rel, timeout)
    finally:
        _restore_metadata(meta, before)
    if not is_acceptable_transition(baseline, rows):
        return _TrialOutcome(passed=False)
    if not check_clang_tidy:
        return _TrialOutcome(passed=True)
    tidy_ok, diag_lines = _run_clang_tidy(root, rel, timeout)
    if tidy_ok:
        return _TrialOutcome(passed=True)
    return _TrialOutcome(
        passed=False,
        clang_tidy_diag_lines=frozenset(diag_lines),
        line_ranges=line_ranges,
    )


def _has_overlapping_line_ranges(
    candidates: list[Candidate],
    line_ranges: dict[Candidate, tuple[int, int]],
) -> bool:
    spans = sorted(line_ranges[c] for c in candidates if c in line_ranges)
    return any(spans[i][0] <= spans[i - 1][1] for i in range(1, len(spans)))


def _find_diagnostic_culprits(
    pending: list[Candidate],
    outcome: _TrialOutcome,
) -> list[Candidate]:
    if not outcome.clang_tidy_diag_lines or not outcome.line_ranges:
        return []
    culprits: list[Candidate] = []
    for cand in pending:
        span = outcome.line_ranges.get(cand)
        if span is None:
            continue
        lo, hi = span
        if any(lo <= ln <= hi for ln in outcome.clang_tidy_diag_lines):
            culprits.append(cand)
    return culprits


def _try_prune_after_clang_tidy_failure(
    root: Path,
    rel: str,
    orig_text: str,
    kept: list[Candidate],
    pending: list[Candidate],
    outcome: _TrialOutcome,
    baseline: dict[str, RowMetrics],
    timeout: float,
) -> tuple[list[Candidate], list[Candidate]] | None:
    """Drop candidates spanning reported clang-tidy lines and retry remaining once."""
    culprits = _find_diagnostic_culprits(pending, outcome)
    if not culprits:
        return None
    culprit_set = set(culprits)
    survivors = [c for c in pending if c not in culprit_set]
    if not survivors:
        if len(pending) == 1 or (
            outcome.line_ranges is not None
            and not _has_overlapping_line_ranges(pending, outcome.line_ranges)
        ):
            return kept, list(pending)
        return None
    retry = _trial_subset(
        root,
        rel,
        orig_text,
        [*kept, *survivors],
        baseline,
        timeout,
        check_clang_tidy=True,
    )
    if retry.passed:
        return [*kept, *survivors], culprits
    return None


def _partition_safe(
    root: Path,
    rel: str,
    orig_text: str,
    kept: list[Candidate],
    pending: list[Candidate],
    baseline: dict[str, RowMetrics],
    timeout: float,
    known_combined_bad: bool = False,
    check_clang_tidy: bool = False,
) -> tuple[list[Candidate], list[Candidate]]:
    """Isolate safe candidates via O(1) clang-tidy line pruning and binary search."""
    if not pending:
        return kept, []
    if not known_combined_bad:
        outcome = _trial_subset(
            root,
            rel,
            orig_text,
            [*kept, *pending],
            baseline,
            timeout,
            check_clang_tidy=check_clang_tidy,
        )
        if outcome.passed:
            return [*kept, *pending], []
        if check_clang_tidy:
            pruned = _try_prune_after_clang_tidy_failure(
                root, rel, orig_text, kept, pending, outcome, baseline, timeout
            )
            if pruned is not None:
                return pruned
    if len(pending) == 1:
        return kept, list(pending)

    mid = len(pending) // 2
    left = pending[:mid]
    right = pending[mid:]

    left_outcome = _trial_subset(
        root,
        rel,
        orig_text,
        [*kept, *left],
        baseline,
        timeout,
        check_clang_tidy=check_clang_tidy,
    )
    if left_outcome.passed:
        kept_after_left = [*kept, *left]
        # At this point kept + left + right is known bad (either from the caller or the
        # initial trial above), so avoid re-running the identical combined trial.
        kept_final, bad_right = _partition_safe(
            root,
            rel,
            orig_text,
            kept_after_left,
            right,
            baseline,
            timeout,
            known_combined_bad=True,
            check_clang_tidy=check_clang_tidy,
        )
        return kept_final, bad_right

    pruned_left = (
        _try_prune_after_clang_tidy_failure(
            root, rel, orig_text, kept, left, left_outcome, baseline, timeout
        )
        if check_clang_tidy
        else None
    )
    if pruned_left is not None:
        kept_after_left, bad_left = pruned_left
    else:
        kept_after_left, bad_left = _partition_safe(
            root,
            rel,
            orig_text,
            kept,
            left,
            baseline,
            timeout,
            known_combined_bad=True,
            check_clang_tidy=check_clang_tidy,
        )
    kept_final, bad_right = _partition_safe(
        root,
        rel,
        orig_text,
        kept_after_left,
        right,
        baseline,
        timeout,
        known_combined_bad=False,
        check_clang_tidy=check_clang_tidy,
    )
    return kept_final, [*bad_left, *bad_right]


def verify_and_apply_file(
    root: Path,
    rel: str,
    orig_bytes: bytes,
    orig_text: str,
    candidates: list[Candidate],
    timeout: float,
    check_clang_tidy: bool = False,
) -> tuple[list[Candidate], list[Candidate], bool, str | None]:
    """Verify candidates in *rel* via rebrew test (and optional clang-tidy) and keep safe edits.

    Restores exact *orig_bytes* if baseline fails, if no candidates survive, or on error.
    """
    path = root / rel
    meta, before = _snapshot_metadata(root)
    try:
        baseline = _run_rebrew_test(root, rel, timeout)
    finally:
        _restore_metadata(meta, before)

    if not baseline or any(row.status == "COMPILE_ERROR" for row in baseline.values()):
        reason = "source does not compile" if baseline else "no rebrew test rows"
        path.write_bytes(orig_bytes)
        return [], list(candidates), False, reason

    if check_clang_tidy:
        tidy_ok, _ = _run_clang_tidy(root, rel, timeout)
        if not tidy_ok:
            path.write_bytes(orig_bytes)
            return [], list(candidates), False, "baseline fails clang-tidy"

    try:
        kept, reverted = _partition_safe(
            root,
            rel,
            orig_text,
            [],
            candidates,
            baseline,
            timeout,
            known_combined_bad=False,
            check_clang_tidy=check_clang_tidy,
        )
    except BaseException:
        path.write_bytes(orig_bytes)
        raise

    if kept:
        final_text = apply_candidates(orig_text, kept)
        path.write_bytes(final_text.encode("utf-8", errors="surrogateescape"))
    else:
        path.write_bytes(orig_bytes)

    return kept, reverted, True, None


def _collect_c_files(paths: list[str], root: Path) -> list[Path]:
    if not paths:
        default_dir = root / "src/Develop"
        targets = [default_dir] if default_dir.is_dir() else [root / "src"]
    else:
        targets = [Path(p) if Path(p).is_absolute() else (root / p) for p in paths]

    files: list[Path] = []
    seen: set[Path] = set()
    for target in targets:
        if target.is_file():
            if target.suffix == ".c" and target not in seen:
                seen.add(target)
                files.append(target)
        elif target.is_dir():
            for path in sorted(target.rglob("*.c")):
                if path not in seen:
                    seen.add(path)
                    files.append(path)
    return files


def _rel_path(path: Path, root: Path) -> str:
    try:
        rel = str(path.relative_to(root))
    except ValueError:
        rel = str(path)
    return rel.replace("\\", "/")


def _candidate_to_dict(cand: Candidate) -> dict[str, Any]:
    return {
        "path": cand.path,
        "line": cand.line,
        "col": cand.col,
        "callee": cand.callee,
        "cast_type": cand.cast_type,
        "original": cand.original,
        "skip_key": cand.skip_key,
    }


def _process_file(
    path: Path,
    root: Path,
    callee_filter: frozenset[str] | None,
    skip_rules: SkipRules,
    apply_mode: bool,
    verify_mode: bool,
    timeout: float,
    check_clang_tidy: bool = False,
) -> FileResult:
    rel = _rel_path(path, root)
    orig_bytes = path.read_bytes()
    orig_text = orig_bytes.decode("utf-8", errors="surrogateescape")
    raw_cands = find_candidates(orig_text, rel)
    if callee_filter is not None:
        raw_cands = [c for c in raw_cands if c.callee in callee_filter]
    if not raw_cands:
        return FileResult(path=rel, found=(), applied=(), reverted=(), skipped=(), changed=False)

    active: list[Candidate] = []
    skipped: list[tuple[Candidate, str]] = []
    for cand in raw_cands:
        if skip_rules.matches(cand):
            skipped.append((cand, "skip list"))
        else:
            active.append(cand)

    if not active:
        return FileResult(
            path=rel,
            found=tuple(raw_cands),
            applied=(),
            reverted=(),
            skipped=tuple(skipped),
            changed=False,
        )

    if not apply_mode:
        new_text = apply_candidates(orig_text, active)
        return FileResult(
            path=rel,
            found=tuple(raw_cands),
            applied=tuple(active),
            reverted=(),
            skipped=tuple(skipped),
            changed=(new_text != orig_text),
        )

    if verify_mode:
        kept, reverted, ok, err = verify_and_apply_file(
            root,
            rel,
            orig_bytes,
            orig_text,
            active,
            timeout,
            check_clang_tidy=check_clang_tidy,
        )
        return FileResult(
            path=rel,
            found=tuple(raw_cands),
            applied=tuple(kept),
            reverted=tuple(reverted),
            skipped=tuple(skipped),
            changed=bool(kept),
            verified=ok,
            verify_error=err,
        )

    new_text = apply_candidates(orig_text, active)
    if new_text != orig_text:
        path.write_bytes(new_text.encode("utf-8", errors="surrogateescape"))
    return FileResult(
        path=rel,
        found=tuple(raw_cands),
        applied=tuple(active),
        reverted=(),
        skipped=tuple(skipped),
        changed=(new_text != orig_text),
    )


def build_parser() -> argparse.ArgumentParser:
    """Build the CLI argument parser."""
    parser = argparse.ArgumentParser(
        description=(
            "Detect and safely remove redundant direct function-pointer call casts "
            "in C89 .c source files."
        )
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--dry-run",
        action="store_true",
        help="Preview candidate rewrites without modifying files (default).",
    )
    mode.add_argument(
        "--apply",
        action="store_true",
        help="Write candidate rewrites to files.",
    )
    mode.add_argument(
        "--check",
        action="store_true",
        help="Exit 1 if any non-skipped candidate call-site casts remain.",
    )
    parser.add_argument(
        "--verify",
        action="store_true",
        help=(
            "With --apply, verify each modified file via "
            "'rebrew test <file> --source-targets --no-promote --json' and isolate regressions."
        ),
    )
    parser.add_argument(
        "--check-clang-tidy",
        action="store_true",
        help=(
            "With --verify, also run scripts/clang-tidy-hook.sh after rebrew test passes "
            "and isolate/revert sites that introduce new clang-tidy diagnostics."
        ),
    )
    parser.add_argument(
        "--callee",
        action="append",
        dest="callees",
        default=None,
        help="Scope to a specific callee identifier (repeatable).",
    )
    parser.add_argument(
        "--skip-list",
        type=Path,
        default=None,
        help="File of skip entries (path, path:line, path:callee, or path:callee:context).",
    )
    parser.add_argument(
        "--max-files",
        type=int,
        default=None,
        help="Process at most N files containing actionable candidates.",
    )
    parser.add_argument(
        "--timeout",
        type=float,
        default=DEFAULT_TIMEOUT,
        help=f"Seconds per rebrew test invocation with --verify (default: {DEFAULT_TIMEOUT:g}).",
    )
    parser.add_argument(
        "--json",
        action="store_true",
        help="Emit structured JSON output.",
    )
    parser.add_argument(
        "paths",
        nargs="*",
        help="C files or directories to scan (default: src/Develop).",
    )
    return parser


def main(argv: list[str] | None = None) -> int:
    """CLI entry point."""
    parser = build_parser()
    args = parser.parse_args(argv)

    if args.verify and not args.apply:
        parser.error("--verify requires --apply")
    if args.check_clang_tidy and not args.verify:
        parser.error("--check-clang-tidy requires --verify")
    if args.max_files is not None and args.max_files < 0:
        parser.error("--max-files must be non-negative")
    if args.timeout <= 0:
        parser.error("--timeout must be positive")

    root = Path.cwd()
    files = _collect_c_files(args.paths, root)
    apply_mode = bool(args.apply)
    verify_mode = bool(args.verify)
    check_clang_tidy = bool(args.check_clang_tidy)
    callee_filter = frozenset(args.callees) if args.callees else None
    skip_rules = load_skip_list(args.skip_list) if args.skip_list else SkipRules()

    results: list[FileResult] = []
    candidate_files_processed = 0
    for path in files:
        if args.max_files is not None and candidate_files_processed >= args.max_files:
            break
        # Pre-check in dry scan when max_files is active so zero-candidate files do not count.
        res = _process_file(
            path,
            root,
            callee_filter,
            skip_rules,
            apply_mode=apply_mode,
            verify_mode=verify_mode,
            timeout=args.timeout,
            check_clang_tidy=check_clang_tidy,
        )
        results.append(res)
        if res.applied or res.reverted:
            candidate_files_processed += 1

    actionable_files = [r for r in results if r.applied or r.reverted or r.skipped]
    changed_files = [r for r in results if r.changed]
    total_found = sum(len(r.found) for r in results)
    total_applied = sum(len(r.applied) for r in results)
    total_reverted = sum(len(r.reverted) for r in results)
    total_skipped = sum(len(r.skipped) for r in results)

    callee_counts: Counter[str] = Counter()
    for r in results:
        for cand in r.applied:
            callee_counts[cand.callee] += 1

    if args.json:
        payload: dict[str, Any] = {
            "dry_run": not apply_mode,
            "verified_mode": verify_mode,
            "check_clang_tidy": check_clang_tidy,
            "files_scanned": len(results),
            "files_with_candidates": len([r for r in results if r.found]),
            "files_changed": len(changed_files),
            "total_found": total_found,
            "total_applied" if apply_mode else "total_actionable": total_applied,
            "total_reverted": total_reverted,
            "total_skipped": total_skipped,
            "top_callees": [
                {"callee": name, "count": count} for name, count in callee_counts.most_common(30)
            ],
            "files": [
                {
                    "path": r.path,
                    "changed": r.changed,
                    "applied_count" if apply_mode else "actionable_count": len(r.applied),
                    "reverted_count": len(r.reverted),
                    "skipped_count": len(r.skipped),
                    "verified": r.verified,
                    "verify_error": r.verify_error,
                    "applied" if apply_mode else "actionable": [
                        _candidate_to_dict(c) for c in r.applied
                    ],
                    "reverted": [_candidate_to_dict(c) for c in r.reverted],
                    "skipped": [
                        {**_candidate_to_dict(c), "reason": reason} for c, reason in r.skipped
                    ],
                }
                for r in sorted(
                    actionable_files, key=lambda x: (-len(x.applied), -len(x.reverted), x.path)
                )
            ],
        }
        print(json.dumps(payload, indent=2))
    else:
        action = "Removed" if apply_mode else "Would remove"
        print(
            f"{action} {total_applied} fnptr call cast(s) across "
            f"{len(changed_files)}/{len(results)} file(s) "
            f"(found {total_found}, reverted {total_reverted}, skipped {total_skipped})."
        )
        if callee_counts:
            top_str = ", ".join(f"{name}({cnt})" for name, cnt in callee_counts.most_common(12))
            print(f"Top callees: {top_str}")
        for r in sorted(
            actionable_files, key=lambda x: (-len(x.applied), -len(x.reverted), x.path)
        )[:30]:
            shown = r.applied or r.reverted
            names = ", ".join(c.callee for c in shown[:6])
            more = f" (+{len(shown) - 6})" if len(shown) > 6 else ""
            suffix = f" [reverted {len(r.reverted)}]" if r.reverted else ""
            if r.verify_error:
                suffix += f" [verify error: {r.verify_error}]"
            print(f"  {len(r.applied):3d}  {r.path}: {names}{more}{suffix}")

    if args.check and total_applied > 0:
        return 1
    if any(r.verified is False for r in results):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())

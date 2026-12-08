"""Drop redundant default calling-convention tokens (__cdecl) and normalize Win32 __stdcall macros.

Usage:
    uv run --frozen python scripts/drop_default_callconv.py [--apply | --check] [--json] [PATHS...]

The project default cflags in ``rebrew-project.toml`` (``[compiler] cflags``)
are ``/O2 /Gd`` (``__cdecl`` is the default calling convention); per-function
overrides without ``/Gd`` exist rarely.
This tool:

1. Removes every ``__cdecl`` token in C sources and headers (including function
   pointer types, typedefs, casts, and macro definitions) using a C89 lexer that
   never touches comments or string/character literals, preserving clean
   whitespace.
2. Upgrades ``__stdcall`` on Win32 entry points and callbacks (WNDPROC/DLGPROC,
   WinMain/DllMain, thread starts passed to CreateThread/_beginthreadex, and
   callbacks passed to Win32 APIs) to ``WINAPI`` or ``CALLBACK`` when the
   translation unit already includes ``<windows.h>`` (directly or through a
   project header) before that declaration or definition. Game stdcall helpers,
   COM vtable casts, import declarations, and files without ``<windows.h>``
   keep ``__stdcall``.

Rules and Win32 tables live in ``scripts/drop_default_callconv.toml``.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
import tomllib
from dataclasses import dataclass
from pathlib import Path
from typing import Any

INCLUDE_DIRECTIVE_RE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')
PP_COND_RE = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b")
DEFINE_CALLCONV_RE = re.compile(
    r"^(\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)\s+)(__stdcall)\b(\s*(?:/\*.*\*/\s*)?(?://.*)?)$"
)
NON_CALL_BEFORE_API: frozenset[str] = frozenset(
    {
        "__stdcall",
        "__cdecl",
        "WINAPI",
        "CALLBACK",
        "APIENTRY",
        "void",
        "int",
        "long",
        "short",
        "char",
        "unsigned",
        "signed",
        "BOOL",
        "DWORD",
        "LONG",
        "UINT",
        "HANDLE",
        "HWND",
        "HHOOK",
        "HRESULT",
        "INT_PTR",
        "LRESULT",
        "MMRESULT",
        "extern",
        "static",
        "*",
    }
)
IGNORED_CALLBACK_IDENTS: frozenset[str] = frozenset({"NULL", "0", "void"})


@dataclass(frozen=True)
class ApiCallbackRule:
    """One Win32 API argument position that expects a CALLBACK/WINAPI function."""

    arg_index: int
    macro: str


@dataclass(frozen=True)
class ToolConfig:
    """Configuration loaded from scripts/drop_default_callconv.toml."""

    direct_windows_headers: frozenset[str]
    include_dirs: tuple[str, ...]
    default_tokens: frozenset[str]
    stdcall_tokens: frozenset[str]
    entry_points: dict[str, str]
    wnd_dlg_return_types: frozenset[str]
    wnd_dlg_param_types: tuple[str, ...]
    exception_filter_return_types: frozenset[str]
    exception_filter_param_types: frozenset[str]
    field_callbacks: dict[str, str]
    api_callbacks: dict[str, ApiCallbackRule]


@dataclass(frozen=True)
class Token:
    """A single C89 lexical token."""

    kind: str  # "ident", "punct", "number", "string", "char", "comment"
    text: str
    start: int
    end: int
    line: int
    col: int


@dataclass(frozen=True)
class Edit:
    """A single byte/character span replacement in a file."""

    start: int
    end: int
    replacement: str
    kind: str  # "drop_cdecl" or "stdcall_to_WINAPI" / "stdcall_to_CALLBACK"
    line: int
    col: int
    before: str


@dataclass(frozen=True)
class FileReport:
    """Per-file rewrite summary."""

    path: Path
    cdecl_before: int
    cdecl_after: int
    stdcall_before: int
    stdcall_after: int
    edits: tuple[Edit, ...]
    changed: bool


def find_project_root(start: Path | None = None) -> Path:
    """Walk upward from *start* (or CWD, then script dir) to find rebrew-project.toml."""
    candidates: list[Path] = []
    if start is not None:
        candidates.append(start.resolve())
    candidates.append(Path.cwd().resolve())
    candidates.append(Path(__file__).resolve().parent)

    for base in candidates:
        cur = base if base.is_dir() else base.parent
        for directory in (cur, *cur.parents):
            if (directory / "rebrew-project.toml").is_file():
                return directory
    msg = "Could not find rebrew-project.toml"
    raise FileNotFoundError(msg)


def load_config(config_path: Path | None = None) -> ToolConfig:
    """Load tool configuration from drop_default_callconv.toml."""
    path = config_path if config_path is not None else Path(__file__).with_suffix(".toml")
    with path.open("rb") as handle:
        raw = tomllib.load(handle)

    win_hdr = raw["windows_headers"]
    cc = raw["callconv"]
    rules = raw["win32_rules"]

    api_callbacks: dict[str, ApiCallbackRule] = {}
    for api_name, spec in rules["api_callbacks"].items():
        api_callbacks[api_name] = ApiCallbackRule(
            arg_index=int(spec["arg_index"]),
            macro=str(spec["macro"]),
        )

    return ToolConfig(
        direct_windows_headers=frozenset(str(h).lower() for h in win_hdr["direct"]),
        include_dirs=tuple(str(d) for d in win_hdr["include_dirs"]),
        default_tokens=frozenset(str(t) for t in cc["default_tokens"]),
        stdcall_tokens=frozenset(str(t) for t in cc["stdcall_tokens"]),
        entry_points={str(k): str(v) for k, v in rules["entry_points"].items()},
        wnd_dlg_return_types=frozenset(str(t) for t in rules["wnd_dlg_return_types"]),
        wnd_dlg_param_types=tuple(str(t) for t in rules["wnd_dlg_param_types"]),
        exception_filter_return_types=frozenset(
            str(t) for t in rules["exception_filter_return_types"]
        ),
        exception_filter_param_types=frozenset(
            str(t) for t in rules["exception_filter_param_types"]
        ),
        field_callbacks={str(k): str(v) for k, v in rules["field_callbacks"].items()},
        api_callbacks=api_callbacks,
    )


def tokenize_c(text: str) -> list[Token]:
    """Tokenize C89 source text, keeping comments and literals distinct from code."""
    tokens: list[Token] = []
    n = len(text)
    i = 0
    line = 1
    line_start = 0

    while i < n:
        ch = text[i]
        if ch == "\n":
            line += 1
            i += 1
            line_start = i
            continue
        if ch in " \t\r\f\v":
            i += 1
            continue
        if ch == "/" and i + 1 < n and text[i + 1] == "/":
            start = i
            start_line = line
            start_col = i - line_start + 1
            i += 2
            while i < n and text[i] != "\n":
                i += 1
            tokens.append(Token("comment", text[start:i], start, i, start_line, start_col))
            continue
        if ch == "/" and i + 1 < n and text[i + 1] == "*":
            start = i
            start_line = line
            start_col = i - line_start + 1
            i += 2
            while i + 1 < n and not (text[i] == "*" and text[i + 1] == "/"):
                if text[i] == "\n":
                    line += 1
                    line_start = i + 1
                i += 1
            i = min(n, i + 2)
            tokens.append(Token("comment", text[start:i], start, i, start_line, start_col))
            continue
        if ch in ('"', "'"):
            kind = "string" if ch == '"' else "char"
            start = i
            start_line = line
            start_col = i - line_start + 1
            quote = ch
            i += 1
            while i < n and text[i] != quote:
                if text[i] == "\\" and i + 1 < n:
                    if text[i + 1] == "\n":
                        line += 1
                        line_start = i + 2
                    i += 2
                    continue
                if text[i] == "\n":
                    line += 1
                    line_start = i + 1
                i += 1
            i = min(n, i + 1)
            tokens.append(Token(kind, text[start:i], start, i, start_line, start_col))
            continue
        if ch.isalpha() or ch == "_":
            start = i
            start_line = line
            start_col = i - line_start + 1
            while i < n and (text[i].isalnum() or text[i] == "_"):
                i += 1
            tokens.append(Token("ident", text[start:i], start, i, start_line, start_col))
            continue
        if ch.isdigit():
            start = i
            start_line = line
            start_col = i - line_start + 1
            while i < n and (text[i].isalnum() or text[i] in "._"):
                i += 1
            tokens.append(Token("number", text[start:i], start, i, start_line, start_col))
            continue
        # Two-character punctuators needed for -> detection.
        if ch == "-" and i + 1 < n and text[i + 1] == ">":
            tokens.append(Token("punct", "->", i, i + 2, line, i - line_start + 1))
            i += 2
            continue
        tokens.append(Token("punct", ch, i, i + 1, line, i - line_start + 1))
        i += 1

    return tokens


def _resolve_include(
    from_file: Path,
    inc_path: str,
    root: Path,
    config: ToolConfig,
) -> Path | None:
    """Resolve a local #include path relative to *from_file* or project include dirs."""
    norm = inc_path.replace("\\", "/")
    candidates = [from_file.parent / norm]
    for inc_dir in config.include_dirs:
        candidates.append(root / inc_dir / norm)
    for cand in candidates:
        if cand.is_file():
            return cand.resolve()
    return None


def _strip_comments_preserve_lines(text: str) -> str:
    """Replace comments with spaces while keeping newlines so line numbers stay aligned."""
    out: list[str] = []
    n = len(text)
    i = 0
    while i < n:
        ch = text[i]
        if ch == "/" and i + 1 < n and text[i + 1] == "/":
            i += 2
            while i < n and text[i] != "\n":
                i += 1
        elif ch == "/" and i + 1 < n and text[i + 1] == "*":
            i += 2
            while i + 1 < n and not (text[i] == "*" and text[i + 1] == "/"):
                if text[i] == "\n":
                    out.append("\n")
                i += 1
            i = min(n, i + 2)
        elif ch in ('"', "'"):
            quote = ch
            out.append(ch)
            i += 1
            while i < n and text[i] != quote:
                if text[i] == "\\" and i + 1 < n:
                    out.append(text[i : i + 2])
                    i += 2
                    continue
                out.append(text[i])
                i += 1
            if i < n:
                out.append(text[i])
                i += 1
        else:
            out.append(ch)
            i += 1
    return "".join(out)


def _header_includes_windows(
    header_path: Path,
    root: Path,
    config: ToolConfig,
    cache: dict[Path, bool],
    visiting: set[Path] | None = None,
) -> bool:
    """Return True if *header_path* unconditionally includes windows.h (respecting include guards)."""
    rp = header_path.resolve()
    if rp in cache:
        return cache[rp]
    if visiting is None:
        visiting = set()
    if rp in visiting:
        return False
    visiting.add(rp)

    text = rp.read_text(encoding="latin-1")
    stripped = _strip_comments_preserve_lines(text)
    lines = stripped.splitlines()

    # Detect standard include guard: first non-empty line is #ifndef/#if !defined and
    # its matching #endif is at the end (no #else at depth 1).
    guard_depth = 0
    non_empty = [ln.strip() for ln in lines if ln.strip()]
    if (
        len(non_empty) >= 3
        and (non_empty[0].startswith("#ifndef") or non_empty[0].startswith("#if !defined"))
        and non_empty[-1].startswith("#endif")
    ):
        guard_depth = 1

    depth = 0
    guard_has_else = False
    found = False
    for ln in lines:
        cm = PP_COND_RE.match(ln)
        if cm:
            kw = cm.group(1)
            if kw in ("if", "ifdef", "ifndef"):
                depth += 1
            elif kw in ("else", "elif"):
                if depth == 1 and guard_depth == 1:
                    guard_has_else = True
            elif kw == "endif":
                depth = max(0, depth - 1)
            continue

        if depth <= guard_depth and not guard_has_else:
            im = INCLUDE_DIRECTIVE_RE.match(ln)
            if im:
                inc = im.group(2).replace("\\", "/")
                low = inc.lower()
                if (
                    low in config.direct_windows_headers
                    or Path(low).name in config.direct_windows_headers
                ):
                    found = True
                    break
                target = _resolve_include(rp, inc, root, config)
                if target is not None and _header_includes_windows(
                    target, root, config, cache, visiting
                ):
                    found = True
                    break

    cache[rp] = found
    return found


def compute_windows_lines(
    path: Path,
    text: str,
    root: Path,
    config: ToolConfig,
    header_cache: dict[Path, bool],
) -> list[bool]:
    """Return 1-indexed list indicating whether windows.h is active at each line of *path*."""
    stripped = _strip_comments_preserve_lines(text)
    lines = stripped.splitlines()
    active: list[bool] = [False] * (len(lines) + 2)
    # Each element in stack tracks whether windows.h was included in that active #if frame.
    stack: list[bool] = [False]

    for lineno, ln in enumerate(lines, 1):
        active[lineno] = any(stack)
        cm = PP_COND_RE.match(ln)
        if cm:
            kw = cm.group(1)
            if kw in ("if", "ifdef", "ifndef"):
                stack.append(False)
            elif kw in ("else", "elif") and len(stack) > 1:
                stack[-1] = False
            elif kw == "endif" and len(stack) > 1:
                stack.pop()
            continue

        im = INCLUDE_DIRECTIVE_RE.match(ln)
        if im:
            inc = im.group(2).replace("\\", "/")
            low = inc.lower()
            is_win = (
                low in config.direct_windows_headers
                or Path(low).name in config.direct_windows_headers
            )
            if not is_win:
                target = _resolve_include(path, inc, root, config)
                if target is not None:
                    is_win = _header_includes_windows(target, root, config, header_cache)
            if is_win:
                stack[-1] = True

    return active


def _extract_callback_ident(expr_tokens: list[Token]) -> str | None:
    """Extract a function identifier from an argument or RHS expression, stripping casts/&/parens."""
    toks = list(expr_tokens)
    while toks:
        # Strip leading outer parentheses wrapping the whole expression.
        if toks[0].text == "(" and toks[-1].text == ")":
            depth = 0
            wraps_all = True
            for idx, tok in enumerate(toks):
                if tok.text == "(":
                    depth += 1
                elif tok.text == ")":
                    depth -= 1
                    if depth == 0 and idx < len(toks) - 1:
                        wraps_all = False
                        break
            if wraps_all:
                toks = toks[1:-1]
                continue

        # Strip leading C cast: ( TYPE ) expr
        if toks[0].text == "(":
            depth = 0
            close_idx = -1
            for idx, tok in enumerate(toks):
                if tok.text == "(":
                    depth += 1
                elif tok.text == ")":
                    depth -= 1
                    if depth == 0:
                        close_idx = idx
                        break
            if close_idx != -1 and close_idx + 1 < len(toks):
                toks = toks[close_idx + 1 :]
                continue

        # Strip leading unary '&'
        if toks[0].text == "&":
            toks = toks[1:]
            continue

        break

    if len(toks) == 1 and toks[0].kind == "ident" and toks[0].text not in IGNORED_CALLBACK_IDENTS:
        return toks[0].text
    return None


def _split_call_args(code_tokens: list[Token], open_paren_idx: int) -> list[list[Token]] | None:
    """Split a function-call argument list starting at *open_paren_idx* into token slices."""
    args: list[list[Token]] = []
    cur: list[Token] = []
    depth = 0
    for idx in range(open_paren_idx, len(code_tokens)):
        tok = code_tokens[idx]
        if tok.text == "(":
            depth += 1
            if depth > 1:
                cur.append(tok)
        elif tok.text == ")":
            depth -= 1
            if depth == 0:
                if cur or args:
                    args.append(cur)
                return args
            cur.append(tok)
        elif tok.text == "," and depth == 1:
            args.append(cur)
            cur = []
        else:
            cur.append(tok)
    return None


def discover_win32_callbacks_and_macros(
    scan_files: list[Path],
    config: ToolConfig,
) -> tuple[dict[str, str], dict[str, str]]:
    """Scan *scan_files* for Win32 callback usages and __stdcall calling-convention macros.

    Returns ``(func_to_macro, cc_macro_to_win32_macro)``.
    """
    api_names = frozenset(config.api_callbacks.keys())
    field_names = frozenset(config.field_callbacks.keys())
    trigger_words = tuple(api_names | field_names)

    func_macros: dict[str, set[str]] = {}
    cc_macro_defs: set[str] = set()
    # Record functions declared/defined using a candidate cc macro.
    cc_macro_uses: dict[str, set[str]] = {}

    # Pass 1: discover callback functions from Win32 API call sites & field assignments,
    # and collect `#define <MACRO> __stdcall` names.
    file_texts: dict[Path, str] = {}
    for path in scan_files:
        text = path.read_text(encoding="latin-1")
        has_trigger = any(w in text for w in trigger_words)
        has_stdcall_def = "__stdcall" in text and "#define" in text
        if has_stdcall_def:
            for ln in text.splitlines():
                dm = DEFINE_CALLCONV_RE.match(ln)
                if dm:
                    cc_macro_defs.add(dm.group(2))
        if not has_trigger:
            continue
        file_texts[path] = text
        code_tokens = [t for t in tokenize_c(text) if t.kind != "comment"]
        n = len(code_tokens)
        for idx, tok in enumerate(code_tokens):
            if tok.kind != "ident":
                continue
            if tok.text in api_names and idx + 1 < n and code_tokens[idx + 1].text == "(":
                prev_text = code_tokens[idx - 1].text if idx > 0 else ""
                if prev_text in NON_CALL_BEFORE_API:
                    continue
                args = _split_call_args(code_tokens, idx + 1)
                rule = config.api_callbacks[tok.text]
                if args is not None and rule.arg_index < len(args):
                    ident = _extract_callback_ident(args[rule.arg_index])
                    if ident is not None:
                        func_macros.setdefault(ident, set()).add(rule.macro)
            elif (
                tok.text in field_names
                and idx > 0
                and code_tokens[idx - 1].text in (".", "->")
                and idx + 2 < n
                and code_tokens[idx + 1].text == "="
            ):
                rhs: list[Token] = []
                j = idx + 2
                depth = 0
                while j < n:
                    t = code_tokens[j]
                    if t.text in ("(", "["):
                        depth += 1
                    elif t.text in (")", "]"):
                        if depth == 0:
                            break
                        depth -= 1
                    elif depth == 0 and t.text in (";", ","):
                        break
                    rhs.append(t)
                    j += 1
                ident = _extract_callback_ident(rhs)
                if ident is not None:
                    func_macros.setdefault(ident, set()).add(config.field_callbacks[tok.text])

    # Resolve unambiguous function -> Win32 macro mapping.
    resolved_funcs: dict[str, str] = {}
    for fn_name, macros in func_macros.items():
        if len(macros) == 1:
            resolved_funcs[fn_name] = next(iter(macros))

    # Pass 2: if any `#define <MACRO> __stdcall` was found, find which functions use it.
    if cc_macro_defs:
        macro_list = tuple(cc_macro_defs)
        for path in scan_files:
            cached = file_texts.get(path)
            text = path.read_text(encoding="latin-1") if cached is None else cached
            if not any(m in text for m in macro_list):
                continue
            code_tokens = [t for t in tokenize_c(text) if t.kind != "comment"]
            n = len(code_tokens)
            for idx, tok in enumerate(code_tokens):
                if tok.kind == "ident" and tok.text in cc_macro_defs:
                    # Skip the `#define <MACRO>` line itself.
                    if (
                        idx >= 2
                        and code_tokens[idx - 1].text == "define"
                        and code_tokens[idx - 2].text == "#"
                    ):
                        continue
                    if (
                        idx + 2 < n
                        and code_tokens[idx + 1].kind == "ident"
                        and code_tokens[idx + 2].text == "("
                    ):
                        cc_macro_uses.setdefault(tok.text, set()).add(code_tokens[idx + 1].text)

    resolved_cc_macros: dict[str, str] = {}
    for macro_name, fns in cc_macro_uses.items():
        if not fns:
            continue
        targets: set[str] = set()
        all_known = True
        for fn in fns:
            if fn in config.entry_points:
                targets.add(config.entry_points[fn])
            elif fn in resolved_funcs:
                targets.add(resolved_funcs[fn])
            else:
                all_known = False
                break
        if all_known and len(targets) == 1:
            resolved_cc_macros[macro_name] = next(iter(targets))

    return resolved_funcs, resolved_cc_macros


def _compute_cdecl_removal_edit(text: str, tok: Token) -> Edit:
    """Compute a clean whitespace-preserving Edit to delete a __cdecl token."""
    n = len(text)
    s = tok.start
    e = tok.end

    ls = s
    while ls > 0 and text[ls - 1] in " \t":
        ls -= 1
    re_ = e
    while re_ < n and text[re_] in " \t":
        re_ += 1

    prev_ch = text[ls - 1] if ls > 0 else ""
    next_ch = text[re_] if re_ < n else ""
    has_left_ws = ls < s
    has_right_ws = re_ > e

    # Case 1: __cdecl is the only token on its line (between newlines/BOF/EOF).
    if prev_ch in ("", "\n", "\r") and next_ch in ("", "\n", "\r"):
        end_del = re_
        if end_del < n and text[end_del] == "\r":
            end_del += 1
        if end_del < n and text[end_del] == "\n":
            end_del += 1
        return Edit(ls, end_del, "", "drop_cdecl", tok.line, tok.col, text[ls:end_del])

    # Case 2: __cdecl is at the end of a line (e.g. `#define SERVER_THREAD_CC __cdecl\n`).
    if next_ch in ("", "\n", "\r"):
        return Edit(ls, re_, "", "drop_cdecl", tok.line, tok.col, text[ls:re_])

    # Case 3: Immediately after '(' (e.g. `void (__cdecl *fp)(int)` -> `void (*fp)(int)`).
    if prev_ch == "(":
        return Edit(ls, re_, "", "drop_cdecl", tok.line, tok.col, text[ls:re_])

    # Case 4: Attached directly to '*' with no space before __cdecl (e.g. `char *__cdecl foo` -> `char *foo`).
    if prev_ch == "*" and not has_left_ws:
        return Edit(s, re_, "", "drop_cdecl", tok.line, tok.col, text[s:re_])

    # Case 5: At start of line with leading indentation (e.g. `    __cdecl foo` -> `    foo`).
    if prev_ch in ("", "\n", "\r"):
        return Edit(s, re_, "", "drop_cdecl", tok.line, tok.col, text[s:re_])

    # Case 6: Whitespace on both sides (e.g. `int __cdecl foo` -> `int foo`, `char* __cdecl foo` -> `char* foo`).
    if has_left_ws and has_right_ws:
        return Edit(s, re_, "", "drop_cdecl", tok.line, tok.col, text[s:re_])

    # Case 7: Whitespace only on left.
    if has_left_ws and not has_right_ws:
        if next_ch in ")*,;":
            return Edit(ls, e, "", "drop_cdecl", tok.line, tok.col, text[ls:e])
        return Edit(s, e, "", "drop_cdecl", tok.line, tok.col, text[s:e])

    # Case 8: Whitespace only on right.
    if not has_left_ws and has_right_ws:
        return Edit(s, e, "", "drop_cdecl", tok.line, tok.col, text[s:e])

    # Case 9: No horizontal whitespace on either side.
    prev_is_id = bool(prev_ch) and (prev_ch.isalnum() or prev_ch == "_")
    next_is_id = bool(next_ch) and (next_ch.isalnum() or next_ch == "_")
    replacement = " " if (prev_is_id and next_is_id) else ""
    return Edit(s, e, replacement, "drop_cdecl", tok.line, tok.col, text[s:e])


def _extract_param_base_types(param_tokens: list[Token]) -> list[str] | None:
    """Split a C parameter list into normalized type strings (without parameter names)."""
    if not param_tokens:
        return []
    params: list[list[Token]] = []
    cur: list[Token] = []
    depth = 0
    for tok in param_tokens:
        if tok.text == "(":
            depth += 1
            cur.append(tok)
        elif tok.text == ")":
            depth -= 1
            cur.append(tok)
        elif tok.text == "," and depth == 0:
            params.append(cur)
            cur = []
        else:
            cur.append(tok)
    if cur:
        params.append(cur)

    result: list[str] = []
    for p in params:
        if not p:
            return None
        # Strip trailing parameter name if present (identifier after a type/pointer).
        ptoks = list(p)
        if (
            len(ptoks) >= 2
            and ptoks[-1].kind == "ident"
            and ptoks[-2].text
            not in ("struct", "union", "enum", "unsigned", "signed", "const", "volatile")
        ):
            ptoks = ptoks[:-1]
        # Normalize spacing: join identifiers with space, attach '*' directly.
        parts: list[str] = []
        for t in ptoks:
            if t.text == "*":
                if parts:
                    parts[-1] = parts[-1] + "*"
                else:
                    parts.append("*")
            else:
                parts.append(t.text)
        result.append(" ".join(parts))
    return result


def _decl_prefix_tokens(code_tokens: list[Token], stdcall_idx: int) -> list[Token]:
    """Return tokens of the current declaration before *stdcall_idx*."""
    prefix: list[Token] = []
    j = stdcall_idx - 1
    while j >= 0:
        t = code_tokens[j]
        if t.text in (";", "{", "}", "#"):
            break
        # Stop at preprocessor directive boundaries on earlier lines.
        if t.line < code_tokens[stdcall_idx].line and t.text == "\n":
            break
        prefix.append(t)
        j -= 1
    prefix.reverse()
    return prefix


def _has_dllimport(prefix: list[Token]) -> bool:
    """Return True if *prefix* contains __declspec(dllimport)."""
    return any(tok.kind == "ident" and tok.text == "dllimport" for tok in prefix)


def _return_type_token(prefix: list[Token]) -> str | None:
    """Extract the trailing type identifier immediately preceding __stdcall."""
    if not prefix:
        return None
    if prefix[-1].kind == "ident":
        return prefix[-1].text
    return None


def _classify_stdcall_function(
    code_tokens: list[Token],
    stdcall_idx: int,
    config: ToolConfig,
    discovered_callbacks: dict[str, str],
) -> str | None:
    """Return 'WINAPI' or 'CALLBACK' if this __stdcall is a Win32 entry point or callback."""
    n = len(code_tokens)
    # Must be `<ret> __stdcall <ident>(<params>) { | ;` (not a fnptr `(__stdcall *`).
    if stdcall_idx > 0 and code_tokens[stdcall_idx - 1].text == "(":
        return None
    if stdcall_idx + 2 >= n:
        return None
    fn_tok = code_tokens[stdcall_idx + 1]
    if fn_tok.kind != "ident" or code_tokens[stdcall_idx + 2].text != "(":
        return None

    prefix = _decl_prefix_tokens(code_tokens, stdcall_idx)
    if _has_dllimport(prefix):
        return None

    # Find matching ')' for the parameter list and verify followed by '{' or ';'.
    depth = 0
    close_idx = -1
    for j in range(stdcall_idx + 2, n):
        t = code_tokens[j]
        if t.text == "(":
            depth += 1
        elif t.text == ")":
            depth -= 1
            if depth == 0:
                close_idx = j
                break
    if close_idx == -1 or close_idx + 1 >= n:
        return None
    after = code_tokens[close_idx + 1].text
    if after not in ("{", ";"):
        return None

    fn_name = fn_tok.text

    # 1. Known Win32 entry points (WinMain, wWinMain, DllMain).
    if fn_name in config.entry_points:
        return config.entry_points[fn_name]

    ret_type = _return_type_token(prefix)
    param_types = _extract_param_base_types(code_tokens[stdcall_idx + 3 : close_idx])

    # 2. WNDPROC / DLGPROC-shaped signatures: LRESULT/BOOL/INT_PTR/int/long (HWND, UINT, WPARAM, LPARAM).
    if (
        ret_type in config.wnd_dlg_return_types
        and param_types is not None
        and tuple(param_types) == config.wnd_dlg_param_types
    ):
        return "CALLBACK"

    # 3. Unhandled exception filter signatures: LONG/int/long (EXCEPTION_POINTERS *).
    if (
        ret_type in config.exception_filter_return_types
        and param_types is not None
        and len(param_types) == 1
        and param_types[0] in config.exception_filter_param_types
    ):
        return "WINAPI"

    # 4. Discovered from Win32 API call sites / lpfnWndProc assignments.
    if fn_name in discovered_callbacks:
        return discovered_callbacks[fn_name]

    return None


def plan_file_edits(
    path: Path,
    text: str,
    root: Path,
    config: ToolConfig,
    discovered_callbacks: dict[str, str],
    discovered_cc_macros: dict[str, str],
    header_cache: dict[Path, bool],
) -> tuple[list[Edit], int, int]:
    """Return ``(edits, cdecl_count, stdcall_count)`` for one file."""
    tokens = tokenize_c(text)
    code_tokens = [t for t in tokens if t.kind != "comment"]

    cdecl_count = sum(
        1 for t in code_tokens if t.kind == "ident" and t.text in config.default_tokens
    )
    stdcall_count = sum(
        1 for t in code_tokens if t.kind == "ident" and t.text in config.stdcall_tokens
    )

    if cdecl_count == 0 and stdcall_count == 0:
        return [], 0, 0

    win_lines: list[bool] | None = None
    if stdcall_count > 0:
        win_lines = compute_windows_lines(path, text, root, config, header_cache)

    edits: list[Edit] = []
    for idx, tok in enumerate(code_tokens):
        if tok.kind != "ident":
            continue
        if tok.text in config.default_tokens:
            edits.append(_compute_cdecl_removal_edit(text, tok))
        elif tok.text in config.stdcall_tokens and win_lines is not None:
            if tok.line >= len(win_lines) or not win_lines[tok.line]:
                continue
            # Check `#define <MACRO> __stdcall`
            if (
                idx >= 3
                and code_tokens[idx - 3].text == "#"
                and code_tokens[idx - 2].text == "define"
                and code_tokens[idx - 1].kind == "ident"
                and code_tokens[idx - 3].line == tok.line
            ):
                macro_name = code_tokens[idx - 1].text
                target_macro = discovered_cc_macros.get(macro_name)
                if target_macro is not None:
                    edits.append(
                        Edit(
                            tok.start,
                            tok.end,
                            target_macro,
                            f"stdcall_to_{target_macro}",
                            tok.line,
                            tok.col,
                            tok.text,
                        )
                    )
                continue

            target_macro = _classify_stdcall_function(
                code_tokens, idx, config, discovered_callbacks
            )
            if target_macro is not None:
                edits.append(
                    Edit(
                        tok.start,
                        tok.end,
                        target_macro,
                        f"stdcall_to_{target_macro}",
                        tok.line,
                        tok.col,
                        tok.text,
                    )
                )

    return edits, cdecl_count, stdcall_count


def apply_edits(text: str, edits: list[Edit]) -> str:
    """Apply non-overlapping *edits* to *text* from right to left."""
    if not edits:
        return text
    ordered = sorted(edits, key=lambda e: (e.start, e.end), reverse=True)
    result = text
    prev_start = len(text) + 1
    for edit in ordered:
        if edit.end > prev_start:
            msg = f"Overlapping edits at offset {edit.start}..{edit.end}"
            raise ValueError(msg)
        result = result[: edit.start] + edit.replacement + result[edit.end :]
        prev_start = edit.start
    return result


def collect_source_files(paths: list[str], root: Path) -> list[Path]:
    """Collect sorted .c and .h files from *paths* (defaulting to root/src)."""
    targets = [Path(p) for p in paths] if paths else [root / "src"]
    found: list[Path] = []
    seen: set[Path] = set()
    for raw_target in targets:
        target = raw_target if raw_target.is_absolute() else (Path.cwd() / raw_target)
        resolved = target.resolve()
        if resolved.is_dir():
            for ext in ("*.c", "*.h"):
                for p in sorted(resolved.rglob(ext)):
                    rp = p.resolve()
                    if rp not in seen:
                        seen.add(rp)
                        found.append(rp)
        elif resolved.is_file():
            if resolved not in seen:
                seen.add(resolved)
                found.append(resolved)
        else:
            msg = f"Path not found: {raw_target}"
            raise FileNotFoundError(msg)
    found.sort()
    return found


def _choose_discovery_scope(files: list[Path], root: Path) -> list[Path]:
    """Use all src/ files for cross-TU callback discovery when inputs live under root/src."""
    src_root = (root / "src").resolve()
    if files and all(f.is_relative_to(src_root) for f in files):
        return collect_source_files([str(src_root)], root)
    return files


def process_files(
    files: list[Path],
    root: Path,
    config: ToolConfig,
    *,
    apply: bool,
) -> list[FileReport]:
    """Analyze (and optionally rewrite) all *files* deterministically."""
    discovery_files = _choose_discovery_scope(files, root)
    discovered_callbacks, discovered_cc_macros = discover_win32_callbacks_and_macros(
        discovery_files, config
    )
    header_cache: dict[Path, bool] = {}

    reports: list[FileReport] = []
    for path in files:
        text = path.read_text(encoding="latin-1")
        edits, cdecl_before, stdcall_before = plan_file_edits(
            path,
            text,
            root,
            config,
            discovered_callbacks,
            discovered_cc_macros,
            header_cache,
        )
        if not edits:
            reports.append(
                FileReport(
                    path=path,
                    cdecl_before=cdecl_before,
                    cdecl_after=cdecl_before,
                    stdcall_before=stdcall_before,
                    stdcall_after=stdcall_before,
                    edits=(),
                    changed=False,
                )
            )
            continue

        new_text = apply_edits(text, edits)
        cdecl_dropped = sum(1 for e in edits if e.kind == "drop_cdecl")
        stdcall_upgraded = sum(1 for e in edits if e.kind.startswith("stdcall_to_"))
        changed = new_text != text
        if apply and changed:
            path.write_bytes(new_text.encode("latin-1"))

        reports.append(
            FileReport(
                path=path,
                cdecl_before=cdecl_before,
                cdecl_after=cdecl_before - cdecl_dropped,
                stdcall_before=stdcall_before,
                stdcall_after=stdcall_before - stdcall_upgraded,
                edits=tuple(edits),
                changed=changed,
            )
        )

    return reports


def run_cli(argv: list[str] | None = None) -> int:
    """CLI entry point for drop_default_callconv.py."""
    parser = argparse.ArgumentParser(
        description=(
            "Remove redundant __cdecl tokens and upgrade Win32 callback/entry-point "
            "__stdcall to WINAPI/CALLBACK when windows.h is already included."
        )
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--apply",
        action="store_true",
        help="Rewrite files in place (default is dry-run).",
    )
    mode.add_argument(
        "--check",
        action="store_true",
        help="Check for remaining edits and exit 1 if any are needed (writes nothing).",
    )
    parser.add_argument(
        "--json",
        action="store_true",
        help="Emit machine-readable JSON summary.",
    )
    parser.add_argument(
        "paths",
        nargs="*",
        help="C/H files or directories to process (default: src/).",
    )
    args = parser.parse_args(argv)

    first_path = Path(args.paths[0]) if args.paths else None
    root = find_project_root(first_path)
    config = load_config()
    files = collect_source_files(args.paths, root)
    reports = process_files(files, root, config, apply=args.apply)

    changed_reports = [r for r in reports if r.changed]
    cdecl_before = sum(r.cdecl_before for r in reports)
    cdecl_after = sum(r.cdecl_after for r in reports)
    stdcall_before = sum(r.stdcall_before for r in reports)
    stdcall_after = sum(r.stdcall_after for r in reports)
    stdcall_winapi = sum(
        1 for r in changed_reports for e in r.edits if e.kind == "stdcall_to_WINAPI"
    )
    stdcall_callback = sum(
        1 for r in changed_reports for e in r.edits if e.kind == "stdcall_to_CALLBACK"
    )

    if args.json:
        payload: dict[str, Any] = {
            "mode": "apply" if args.apply else ("check" if args.check else "dry-run"),
            "files_scanned": len(reports),
            "files_changed": len(changed_reports),
            "cdecl_before": cdecl_before,
            "cdecl_after": cdecl_after,
            "stdcall_before": stdcall_before,
            "stdcall_after": stdcall_after,
            "stdcall_to_winapi": stdcall_winapi,
            "stdcall_to_callback": stdcall_callback,
            "files": [
                {
                    "file": (
                        r.path.relative_to(root).as_posix()
                        if r.path.is_relative_to(root)
                        else str(r.path)
                    ),
                    "cdecl_before": r.cdecl_before,
                    "cdecl_after": r.cdecl_after,
                    "stdcall_before": r.stdcall_before,
                    "stdcall_after": r.stdcall_after,
                    "edits": [
                        {
                            "line": e.line,
                            "col": e.col,
                            "kind": e.kind,
                            "before": e.before,
                            "after": e.replacement,
                        }
                        for e in r.edits
                    ],
                }
                for r in changed_reports
            ],
        }
        print(json.dumps(payload, indent=2))
    else:
        prefix = "APPLIED" if args.apply else ("CHECK" if args.check else "WOULD_CHANGE")
        for r in changed_reports:
            rel = (
                r.path.relative_to(root).as_posix() if r.path.is_relative_to(root) else str(r.path)
            )
            print(
                f"{prefix} {rel}: __cdecl {r.cdecl_before} -> {r.cdecl_after}, "
                f"__stdcall {r.stdcall_before} -> {r.stdcall_after}"
            )
        mode_label = "applied" if args.apply else ("check" if args.check else "dry-run")
        print(
            f"Summary ({mode_label}): {len(reports)} file(s) scanned, "
            f"{len(changed_reports)} file(s) changed, "
            f"__cdecl {cdecl_before} -> {cdecl_after}, "
            f"__stdcall {stdcall_before} -> {stdcall_after} "
            f"(WINAPI={stdcall_winapi}, CALLBACK={stdcall_callback})"
        )

    if args.check:
        return 1 if changed_reports else 0
    return 0


def main() -> None:
    sys.exit(run_cli())


if __name__ == "__main__":
    main()

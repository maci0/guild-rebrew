"""Consolidate duplicate C89 externs and prototypes into module headers.

Usage:
    uv run --frozen python scripts/consolidate_decls.py [--apply] [--check]
        [--decisions PATH ...] [PATHS...]

Without ``--apply``, prints planned header and source changes and writes nothing.
``--decisions`` replaces the decisions files in
``scripts/consolidate_decls.toml`` (repeat to add several files; missing
conflicts/decisions TSVs are treated as empty). Walks upward from the first target path,
then the CWD, then this script's directory to locate ``rebrew-project.toml``.
"""

from __future__ import annotations

import argparse
import re
import tomllib
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

# ---------------------------------------------------------------------------
# Preprocessor boolean expression evaluator
# ---------------------------------------------------------------------------

_PP_TOK_RE = re.compile(
    r"\s*(defined\s*\(\s*[A-Za-z_]\w*\s*\)"
    r"|defined\s+[A-Za-z_]\w*"
    r"|0[xX][0-9a-fA-F]+[uUlL]*"
    r"|[0-9]+[uUlL]*"
    r"|[A-Za-z_]\w*"
    r"|&&|\|\||==|!=|<=|>=|[!<>()])"
)


class _PpParser:
    """Recursive-descent evaluator for C preprocessor #if expressions."""

    def __init__(self, tokens: list[str], defines: dict[str, int]) -> None:
        self.tokens = tokens
        self.defines = defines
        self.pos = 0

    def peek(self) -> str | None:
        return self.tokens[self.pos] if self.pos < len(self.tokens) else None

    def consume(self) -> str:
        tok = self.tokens[self.pos]
        self.pos += 1
        return tok

    def parse(self) -> int:
        if not self.tokens:
            return 0
        return self._or()

    def _or(self) -> int:
        val = self._and()
        while self.peek() == "||":
            self.consume()
            rhs = self._and()
            val = 1 if (val or rhs) else 0
        return val

    def _and(self) -> int:
        val = self._eq()
        while self.peek() == "&&":
            self.consume()
            rhs = self._eq()
            val = 1 if (val and rhs) else 0
        return val

    def _eq(self) -> int:
        val = self._rel()
        while self.peek() in ("==", "!="):
            op = self.consume()
            rhs = self._rel()
            val = int(val == rhs) if op == "==" else int(val != rhs)
        return val

    def _rel(self) -> int:
        val = self._unary()
        while self.peek() in ("<", "<=", ">", ">="):
            op = self.consume()
            rhs = self._unary()
            if op == "<":
                val = int(val < rhs)
            elif op == "<=":
                val = int(val <= rhs)
            elif op == ">":
                val = int(val > rhs)
            else:
                val = int(val >= rhs)
        return val

    def _unary(self) -> int:
        if self.peek() == "!":
            self.consume()
            return 0 if self._unary() else 1
        return self._primary()

    def _primary(self) -> int:
        tok = self.peek()
        if tok is None:
            return 0
        if tok == "(":
            self.consume()
            val = self._or()
            if self.peek() == ")":
                self.consume()
            return val
        self.consume()
        if tok.startswith("defined"):
            m = re.search(r"([A-Za-z_]\w*)\s*\)?$", tok)
            if m:
                return 1 if m.group(1) in self.defines else 0
            return 0
        if re.match(r"^(?:0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*$", tok):
            return int(tok.rstrip("uUlL"), 0)
        return self.defines.get(tok, 0)


def eval_pp_condition(directive: str, defines: dict[str, int]) -> bool:
    """Evaluate a #if / #ifdef / #ifndef / #elif directive line."""
    s = directive.strip()
    if s.startswith("#ifdef"):
        m = re.match(r"#ifdef\s+([A-Za-z_]\w*)", s)
        return bool(m and m.group(1) in defines)
    if s.startswith("#ifndef"):
        m = re.match(r"#ifndef\s+([A-Za-z_]\w*)", s)
        return bool(m and m.group(1) not in defines)
    if s.startswith("#if"):
        expr = s[3:].strip()
    elif s.startswith("#elif"):
        expr = s[5:].strip()
    else:
        return True
    tokens = _PP_TOK_RE.findall(expr)
    try:
        return bool(_PpParser(tokens, defines).parse())
    except (IndexError, ValueError):
        return False


# ---------------------------------------------------------------------------
# Data models
# ---------------------------------------------------------------------------


@dataclass(frozen=True)
class TargetSpec:
    """Preprocessor define map for one target in rebrew-project.toml."""

    module: str
    defines: dict[str, int]


@dataclass(frozen=True)
class ToolConfig:
    """Configuration loaded from scripts/consolidate_decls.toml."""

    conflicts_file: str
    decisions_files: tuple[str, ...]
    module_headers: dict[str, str]
    prefix_modules: dict[str, str]
    c89_keywords: frozenset[str]
    standard_defines: tuple[str, ...]
    preserve_order_files: frozenset[str] = frozenset()
    skip_header_symbols: frozenset[str] = frozenset()
    records_file: str = "scripts/records.toml"


@dataclass(frozen=True)
class ParsedDecl:
    """A single top-level declaration or definition extracted from C source."""

    kind: str  # "var_extern", "proto", "func_def", "var_def"
    name: str
    norm_type: str
    raw_decl: str
    start_line: int  # 1-based inclusive
    end_line: int  # 1-based inclusive
    active_targets: frozenset[str]
    has_address_anchor: bool
    pp_block_id: int | None
    pp_branch_idx: int
    total_declarators: int = 1
    declarator_idx: int = 0
    raw_declarator: str = ""
    raw_base_type: str = ""
    is_kr: bool = False
    is_static: bool = False
    stmt_id: int = 0
    pp_guard_macros: frozenset[str] = frozenset()


@dataclass
class PpBlockInfo:
    """Tracks #if / #elif / #else / #endif blocks in a C file."""

    block_id: int
    start_line: int
    end_line: int = 0
    branch_lines: list[int] = field(default_factory=list)
    has_else: bool = False
    has_other_code: bool = False


@dataclass
class HeaderInfo:
    """Parsed contents of a header file under src/."""

    rel_to_src: str
    abs_path: Path
    includes: tuple[str, ...]
    decls_by_name: dict[str, list[tuple[str, frozenset[str]]]]  # name -> [(norm_type, targets)]
    defined_types: set[str]
    has_include_guard: bool
    last_endif_line: int | None  # 1-based line of outer #endif
    includes_windows: bool = False
    guarded_by: dict[str, frozenset[str]] = field(default_factory=dict)


@dataclass
class DecisionRule:
    """Type decision from lane 202/203 decisions.tsv."""

    name: str
    header_type: str
    size: str
    switch_files: set[str]
    keep_view_files: set[str]
    switch_types: set[str]
    keep_view_types: set[str]


# ---------------------------------------------------------------------------
# Project & config loading
# ---------------------------------------------------------------------------


def find_project_root(start: Path | None = None) -> Path:
    """Walk upward from *start* or CWD to locate rebrew-project.toml."""
    candidates: list[Path] = []
    if start is not None:
        resolved = start.resolve()
        candidates.append(resolved if resolved.is_dir() else resolved.parent)
    candidates.append(Path.cwd().resolve())
    candidates.append(Path(__file__).resolve().parent)

    for base in candidates:
        for directory in (base, *base.parents):
            if (directory / "rebrew-project.toml").is_file():
                return directory
    raise FileNotFoundError("Could not find rebrew-project.toml in any parent directory")


def load_tool_config(script_dir: Path) -> ToolConfig:
    """Load scripts/consolidate_decls.toml next to this script."""
    cfg_path = script_dir / "consolidate_decls.toml"
    data = tomllib.loads(cfg_path.read_text(encoding="utf-8"))
    defaults = data.get("defaults", {})
    c89 = data.get("c89", {})
    return ToolConfig(
        conflicts_file=str(defaults.get("conflicts_file", ".scratch/fleet/202/conflicts.tsv")),
        decisions_files=tuple(str(x) for x in defaults.get("decisions_files", [])),
        module_headers={str(k): str(v) for k, v in data.get("module_headers", {}).items()},
        prefix_modules={str(k): str(v) for k, v in data.get("prefix_modules", {}).items()},
        c89_keywords=frozenset(str(x) for x in c89.get("keywords", [])),
        standard_defines=tuple(str(x) for x in c89.get("standard_defines", [])),
        preserve_order_files=frozenset(str(x) for x in defaults.get("preserve_order_files", [])),
        skip_header_symbols=frozenset(str(x) for x in defaults.get("skip_header_symbols", [])),
        records_file=str(defaults.get("records_file", "scripts/records.toml")),
    )


def load_targets(root: Path, cfg: ToolConfig) -> tuple[TargetSpec, ...]:
    """Load configured targets and their preprocessor defines from rebrew-project.toml."""
    data = tomllib.loads((root / "rebrew-project.toml").read_text(encoding="utf-8"))
    targets_tbl = data.get("targets", {})
    specs: list[TargetSpec] = []
    for name, tcfg in targets_tbl.items():
        if not isinstance(tcfg, dict):
            continue
        mod = str(tcfg.get("module", name))
        defs: dict[str, int] = {d: 1 for d in cfg.standard_defines}
        defs["_MSC_VER"] = 1200
        defs["_WIN32_WINNT"] = 0x0400
        for d in tcfg.get("defines", []):
            defs[str(d)] = 1
        specs.append(TargetSpec(module=mod, defines=defs))
    if not specs:
        defs = {d: 1 for d in cfg.standard_defines}
        specs.append(TargetSpec(module="DEFAULT", defines=defs))
    return tuple(specs)


def _resolve_project_or_fleet_file(root: Path, rel_path: str) -> Path | None:
    """Locate a path under *root* or an ancestor repo root (for .scratch/rd/<lane> worktrees)."""
    cand = root / rel_path
    if cand.is_file():
        return cand
    for parent in root.parents:
        anc = parent / rel_path
        if anc.is_file():
            return anc
    return None


def load_conflicts(root: Path, rel_path: str) -> set[str]:
    """Load conflicting variable names from conflicts.tsv."""
    path = _resolve_project_or_fleet_file(root, rel_path)
    if path is None:
        return set()
    names: set[str] = set()
    for line in path.read_text(encoding="utf-8").splitlines():
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        names.add(s.split("\t", 1)[0].strip())
    return names


def load_decisions(root: Path, rel_paths: tuple[str, ...]) -> dict[str, DecisionRule]:
    """Load resolved type decisions from lane 202/203 decisions.tsv files."""
    decisions: dict[str, DecisionRule] = {}
    for rel in rel_paths:
        path = _resolve_project_or_fleet_file(root, rel)
        if path is None:
            continue
        for line in path.read_text(encoding="utf-8").splitlines():
            s = line.strip()
            if not s or s.startswith("#"):
                continue
            cols = line.split("\t")
            if len(cols) < 2:
                continue
            name = cols[0].strip()
            if name in ("name", "symbol"):
                continue
            header_type = cols[1].strip()
            size = cols[2].strip() if len(cols) > 2 else ""
            actions_col = cols[3].strip() if len(cols) > 3 else ""
            switch_files: set[str] = set()
            keep_view_files: set[str] = set()
            switch_types: set[str] = set()
            keep_view_types: set[str] = set()
            for part in re.split(r"\s*;\s*", actions_col):
                p = part.strip()
                if not p:
                    continue
                is_switch = "switch" in p.lower()
                is_keep = "keep-view" in p.lower()
                files_in_part = set(re.findall(r"src/[^\s,;:]+\.c", p))
                type_m = re.match(r"^([^:]+):", p)
                t_raw = type_m.group(1).strip() if type_m else ""
                if is_switch:
                    switch_files |= files_in_part
                    if t_raw:
                        switch_types.add(t_raw)
                elif is_keep:
                    keep_view_files |= files_in_part
                    if t_raw:
                        keep_view_types.add(t_raw)
            decisions[name] = DecisionRule(
                name=name,
                header_type=header_type,
                size=size,
                switch_files=switch_files,
                keep_view_files=keep_view_files,
                switch_types=switch_types,
                keep_view_types=keep_view_types,
            )
    return decisions


def load_record_type_headers(
    root: Path, records_file: str, headers: dict[str, HeaderInfo]
) -> dict[str, str]:
    """Map standalone packed record struct names from *records_file* to header rel_to_src paths."""
    path = _resolve_project_or_fleet_file(root, records_file)
    if path is None:
        return {}
    data = tomllib.loads(path.read_text(encoding="utf-8"))
    records_tbl = data.get("records", {})
    if not isinstance(records_tbl, dict):
        return {}
    result: dict[str, str] = {}
    for _rname, rcfg in records_tbl.items():
        if not isinstance(rcfg, dict):
            continue
        sname = str(rcfg.get("struct_name", "")).strip()
        hdr = str(rcfg.get("header", "")).strip().replace("\\", "/")
        if not sname or not hdr:
            continue
        hdr_rel = hdr[4:] if hdr.startswith("src/") else hdr
        hinfo = headers.get(hdr_rel)
        if hinfo is None or not hinfo.has_include_guard or hinfo.includes:
            continue
        if any(not nm.endswith("_size_check") for nm in hinfo.decls_by_name):
            continue
        raw_hdr = hinfo.abs_path.read_text(encoding="latin-1")
        if re.search(r"^\s*#\s*if.*\bREBREW_", raw_hdr, re.M):
            continue
        if sname in hinfo.defined_types:
            result[sname] = hdr_rel
    return result


# ---------------------------------------------------------------------------
# C lexing, normalization & declaration parsing
# ---------------------------------------------------------------------------


def strip_comments_preserve_lines(text: str) -> str:
    """Replace /*...*/ and //... comments with spaces, keeping line breaks."""
    out: list[str] = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            end = text.find("*/", i + 2)
            end = n if end == -1 else end + 2
            out.append("".join("\n" if ch == "\n" else " " for ch in text[i:end]))
            i = end
        elif c == "/" and i + 1 < n and text[i + 1] == "/":
            end = text.find("\n", i + 2)
            end = n if end == -1 else end
            out.append(" " * (end - i))
            i = end
        elif c in ('"', "'"):
            q = c
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                elif text[j] == q:
                    j += 1
                    break
                else:
                    j += 1
            out.append(text[i:j])
            i = j
        else:
            out.append(c)
            i += 1
    return "".join(out)


def _norm_array_dims(arr: str) -> str:
    def _repl(m: re.Match[str]) -> str:
        inner = m.group(1).strip()
        if not inner:
            return "[]"
        try:
            return f"[{int(inner, 0)}]"
        except ValueError:
            return f"[{inner}]"

    return re.sub(r"\[([^\]]*)\]", _repl, arr)


def _norm_base_specifiers(spec: str) -> str:
    """Canonicalize C89 type specifier tokens without losing const/volatile/char-signedness."""
    s = re.sub(r"\b(?:extern|__cdecl|__stdcall|__fastcall|__thiscall)\b", " ", spec)
    s = re.sub(r"\s+", " ", s).strip()
    if not s:
        return ""
    # Move leading/trailing qualifiers on plain pointers/scalars uniformly
    # Keep pointer-level const/volatile after '*' intact, e.g. char * const
    tokens = s.split(" ")
    # Normalize integer synonyms when not qualified with char
    if "char" not in tokens:
        # Collapse multi-word integer specifiers
        joined = " ".join(tokens)
        joined = re.sub(r"\bsigned\s+short\s+int\b", "short", joined)
        joined = re.sub(r"\bsigned\s+short\b", "short", joined)
        joined = re.sub(r"\bshort\s+int\b", "short", joined)
        joined = re.sub(r"\bunsigned\s+short\s+int\b", "unsigned short", joined)
        joined = re.sub(r"\bsigned\s+long\s+int\b", "long", joined)
        joined = re.sub(r"\bsigned\s+long\b", "long", joined)
        joined = re.sub(r"\blong\s+int\b", "long", joined)
        joined = re.sub(r"\bunsigned\s+long\s+int\b", "unsigned long", joined)
        joined = re.sub(r"\bsigned\s+int\b", "int", joined)
        joined = re.sub(r"\bunsigned\s+(?!char\b|short\b|long\b|int\b)", "unsigned int ", joined)
        joined = re.sub(r"\bunsigned$", "unsigned int", joined)
        joined = re.sub(r"\bsigned$", "int", joined)
        s = re.sub(r"\s+", " ", joined).strip()

    # Move post-type const/volatile before pointer stars to before base type: "char const *" -> "const char*"
    m = re.match(r"^([A-Za-z_][\w ]*?)\s+(const|volatile)(\s*\*.*)$", s)
    if m and m.group(1) not in ("const", "volatile"):
        s = f"{m.group(2)} {m.group(1)}{m.group(3)}"
    m2 = re.match(r"^([A-Za-z_][\w ]*?)\s+(const|volatile)$", s)
    if m2 and m2.group(1) not in ("const", "volatile"):
        s = f"{m2.group(2)} {m2.group(1)}"

    s = re.sub(r"\s*\*\s*", "*", s)
    s = re.sub(r"\s*\[\s*", "[", s)
    s = re.sub(r"\s*\]", "]", s)
    return s.strip()


def _split_top_level(text: str, sep: str = ",") -> list[str]:
    """Split *text* on *sep* outside (), [], and string literals."""
    parts: list[str] = []
    cur: list[str] = []
    p_depth = 0
    b_depth = 0
    i = 0
    n = len(text)
    while i < n:
        ch = text[i]
        if ch in ('"', "'"):
            q = ch
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                elif text[j] == q:
                    j += 1
                    break
                else:
                    j += 1
            cur.append(text[i:j])
            i = j
            continue
        if ch == "(":
            p_depth += 1
        elif ch == ")":
            p_depth = max(0, p_depth - 1)
        elif ch == "[":
            b_depth += 1
        elif ch == "]":
            b_depth = max(0, b_depth - 1)
        if ch == sep and p_depth == 0 and b_depth == 0:
            parts.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
        i += 1
    parts.append("".join(cur).strip())
    return parts


def _split_func_before_paren(before: str) -> tuple[str, str, str] | None:
    """Split '<ret> [<cc>] <name>' into (ret, cc, name)."""
    m_name = re.match(r"^(?P<head>.*?[\s\*])?(?P<name>[A-Za-z_]\w*)$", before.strip())
    if not m_name:
        return None
    name = m_name.group("name")
    head = (m_name.group("head") or "").strip()
    cc = "__cdecl"
    m_cc = re.search(r"\b(__cdecl|__stdcall|__fastcall|__thiscall)\b", head)
    if m_cc:
        cc = m_cc.group(1)
        head = (head[: m_cc.start()] + " " + head[m_cc.end() :]).strip()
    return head, cc, name


def _find_matching_paren(text: str, open_idx: int) -> int:
    depth = 0
    i = open_idx
    n = len(text)
    while i < n:
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def normalize_param_type(param: str, keywords: frozenset[str]) -> str:
    """Normalize one C89 function parameter declaration, stripping any parameter name."""
    p = re.sub(r"\s+", " ", param).strip()
    if not p:
        return ""
    if p == "...":
        return "..."
    # Function pointer parameter: ret (cc *name)(args) or ret (cc *)(args)
    fn_m = re.match(
        r"^(?P<ret>.+?)\(\s*(?P<cc>__cdecl|__stdcall|__fastcall|__thiscall)?\s*\*\s*(?P<name>[A-Za-z_]\w*)?\s*\)\s*\((?P<args>.*)\)$",
        p,
    )
    if fn_m:
        ret_n = _norm_base_specifiers(fn_m.group("ret"))
        cc = fn_m.group("cc") or "__cdecl"
        args_raw = fn_m.group("args").strip()
        if not args_raw:
            args_n = ""
        elif args_raw == "void":
            args_n = "void"
        else:
            args_n = ", ".join(
                normalize_param_type(a, keywords) for a in _split_top_level(args_raw)
            )
        return f"{ret_n} ({cc} *)({args_n})"

    # Regular parameter: strip trailing parameter name if preceded by a type
    arr = ""
    arr_m = re.search(r"((?:\[[^\]]*\])+)\s*$", p)
    if arr_m:
        arr = _norm_array_dims(arr_m.group(1))
        p = p[: arr_m.start()].strip()

    # Check if trailing token is an identifier (parameter name) rather than part of the type
    id_m = re.match(r"^(.*?[\s\*])([A-Za-z_]\w*)$", p)
    if id_m:
        head, tail = id_m.group(1).strip(), id_m.group(2)
        if tail not in keywords and not re.search(r"\b(?:struct|union|enum)$", head):
            p = head

    base = _norm_base_specifiers(p)
    if arr == "[]":
        return f"{base}*"
    return f"{base}{arr}"


def normalize_proto(ret_part: str, cc: str, params_raw: str, keywords: frozenset[str]) -> str:
    """Normalize a function prototype or definition signature."""
    ret_n = _norm_base_specifiers(ret_part)
    cc_n = cc or "__cdecl"
    p = params_raw.strip()
    if not p:
        return f"{ret_n} {cc_n} ()"
    if p == "void":
        return f"{ret_n} {cc_n} (void)"
    norm_params = [normalize_param_type(a, keywords) for a in _split_top_level(p)]
    return f"{ret_n} {cc_n} ({', '.join(norm_params)})"


def normalize_var_type(base: str, stars: str, arr: str) -> str:
    """Normalize a variable type string."""
    b = _norm_base_specifiers(f"{base} {stars}")
    a = _norm_array_dims(arr)
    return f"{b}{a}"


def normalize_fnptr_var(
    ret: str, cc: str, args_raw: str, arr: str, keywords: frozenset[str]
) -> str:
    """Normalize a function-pointer variable type."""
    ret_n = _norm_base_specifiers(ret)
    cc_n = cc or "__cdecl"
    p = args_raw.strip()
    if not p:
        args_n = ""
    elif p == "void":
        args_n = "void"
    else:
        args_n = ", ".join(normalize_param_type(a, keywords) for a in _split_top_level(p))
    return f"{ret_n} ({cc_n} *){_norm_array_dims(arr)}({args_n})"


def extract_defined_types(text: str) -> set[str]:
    """Extract struct/union/enum tags and typedef names defined in *text*."""
    clean = strip_comments_preserve_lines(text)
    names: set[str] = set()
    for m in re.finditer(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)\s*\{", clean):
        names.add(m.group(1))
    for m in re.finditer(r"\}\s*([A-Za-z_]\w*)\s*;", clean):
        names.add(m.group(1))
    for m in re.finditer(r"^\s*typedef\s+[^;{}]+\b([A-Za-z_]\w*)\s*;", clean, re.M):
        names.add(m.group(1))
    return names


def _parse_top_level_statements(
    raw_text: str,
    all_targets: tuple[TargetSpec, ...],
    file_active_targets: frozenset[str],
    keywords: frozenset[str],
) -> tuple[list[ParsedDecl], dict[int, PpBlockInfo], set[str]]:
    """Parse top-level declarations, definitions, and #if blocks from C/H text."""
    lines = raw_text.splitlines()
    clean = strip_comments_preserve_lines(raw_text)
    clean_lines = clean.splitlines()
    # Pad clean_lines to match raw lines length
    while len(clean_lines) < len(lines):
        clean_lines.append("")

    decls: list[ParsedDecl] = []
    pp_blocks: dict[int, PpBlockInfo] = {}
    defined_types = extract_defined_types(raw_text)

    # Stack of (block_id, branch_idx, branch_target_sets)
    pp_stack: list[tuple[int, int, list[frozenset[str]]]] = []
    pp_guard_stack: list[frozenset[str]] = []
    next_block_id = 1
    next_stmt_id = 1
    brace_depth = 0
    stmt_buf: list[str] = []
    stmt_start_line: int | None = None
    stmt_pp_block: int | None = None
    stmt_pp_branch: int = 0
    stmt_targets: frozenset[str] = file_active_targets
    stmt_guards: frozenset[str] = frozenset()

    def current_targets() -> frozenset[str]:
        active = set(file_active_targets)
        for _bid, bidx, bsets in pp_stack:
            active &= bsets[bidx]
        return frozenset(active)

    def current_guards() -> frozenset[str]:
        g: set[str] = set()
        for gs in pp_guard_stack:
            g |= gs
        return frozenset(g)

    def has_address_above(line_no_1based: int) -> bool:
        idx = line_no_1based - 2
        in_block_comment = False
        while idx >= 0:
            raw = lines[idx].strip()
            if not raw:
                idx -= 1
                continue
            if "ADDRESS:" in raw:
                return True
            if raw.startswith("//"):
                idx -= 1
                continue
            if in_block_comment:
                if "/*" in raw:
                    in_block_comment = False
                idx -= 1
                continue
            if raw.endswith("*/"):
                if "/*" not in raw:
                    in_block_comment = True
                idx -= 1
                continue
            break
        return False

    def flush_statement(end_line: int, ended_with_brace: bool) -> None:
        nonlocal stmt_buf, stmt_start_line, next_stmt_id
        if not stmt_buf or stmt_start_line is None:
            stmt_buf = []
            stmt_start_line = None
            return
        sid = next_stmt_id
        next_stmt_id += 1
        joined = "".join(stmt_buf)
        joined = re.sub(r"\s+", " ", joined).strip()
        start_line = stmt_start_line
        pp_bid = stmt_pp_block
        pp_bidx = stmt_pp_branch
        targets = stmt_targets
        guards = stmt_guards
        stmt_buf = []
        stmt_start_line = None

        if (
            not joined
            or joined.startswith(("typedef ", "struct ", "union ", "enum "))
            and "{" in joined
        ):
            return
        if joined.startswith("typedef "):
            return
        # Skip standalone struct/union/enum forward declarations like "struct Foo;"
        if re.match(r"^(?:struct|union|enum)\s+[A-Za-z_]\w*\s*;$", joined):
            return

        is_static = bool(re.match(r"^static\b", joined))
        addr_above = has_address_above(start_line)

        if ended_with_brace:
            # Function definition or initialized var?
            if "=" in joined.split("(")[0] if "(" in joined else "=" in joined:
                # Initialized variable definition e.g. int arr[] = { ... };
                head = joined.split("=", 1)[0].strip()
                m_var = re.match(
                    r"^(?P<base>.*?)(\**)\s*\b(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\])*)$",
                    head,
                )
                if m_var and not is_static:
                    name = m_var.group("name")
                    if name not in keywords:
                        nt = normalize_var_type(
                            m_var.group("base"), m_var.group(2), m_var.group("arr")
                        )
                        decls.append(
                            ParsedDecl(
                                kind="var_def",
                                name=name,
                                norm_type=nt,
                                raw_decl=joined,
                                start_line=start_line,
                                end_line=end_line,
                                active_targets=targets,
                                has_address_anchor=addr_above,
                                pp_block_id=pp_bid,
                                pp_branch_idx=pp_bidx,
                                is_static=is_static,
                                stmt_id=sid,
                                pp_guard_macros=guards,
                            )
                        )
                return

            # Function definition: find parameter list
            # Check for ANSI vs K&R
            # Strip trailing '{'
            head = joined[:-1].strip()
            p_open = head.find("(")
            if p_open == -1:
                return
            p_close = _find_matching_paren(head, p_open)
            if p_close == -1:
                return
            # Check if function-pointer return or normal function
            after_paren = head[p_close + 1 :].strip()
            is_kr = bool(after_paren)
            before_paren = head[:p_open].strip()
            split_fn = _split_func_before_paren(before_paren)
            if not split_fn:
                return
            ret_raw, cc, name = split_fn
            if not ret_raw or name in keywords or is_static:
                return
            ret = re.sub(r"\b(?:extern|__inline|inline)\b", " ", ret_raw).strip()
            if not ret:
                ret = "int"
            params_raw = head[p_open + 1 : p_close].strip()
            sig = normalize_proto(ret, cc, params_raw, keywords) if not is_kr else ""
            raw_proto = f"{ret} {cc} {name}({params_raw or 'void'});"
            raw_proto = re.sub(r"\s+", " ", raw_proto).strip()
            decls.append(
                ParsedDecl(
                    kind="func_def",
                    name=name,
                    norm_type=sig,
                    raw_decl=raw_proto,
                    start_line=start_line,
                    end_line=end_line,
                    active_targets=targets,
                    has_address_anchor=addr_above,
                    pp_block_id=pp_bid,
                    pp_branch_idx=pp_bidx,
                    is_kr=is_kr,
                    is_static=is_static,
                    stmt_id=sid,
                    pp_guard_macros=guards,
                )
            )
            return

        # Statement ending with ';'
        stmt = joined[:-1].strip()
        if not stmt:
            return
        is_extern = bool(re.match(r"^extern\b", stmt))
        no_ext = re.sub(r"^extern\b\s*", "", stmt).strip()

        # Check function-pointer variable: ret (cc *name[arr])(args)
        fnptr_m = re.match(
            r"^(?P<ret>.+?)\(\s*(?P<cc>__cdecl|__stdcall|__fastcall|__thiscall)?\s*\*+\s*(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\])*)\s*\)\s*\((?P<args>.*)\)$",
            no_ext,
        )
        if fnptr_m and "=" not in fnptr_m.group("ret"):
            name = fnptr_m.group("name")
            nt = normalize_fnptr_var(
                fnptr_m.group("ret"),
                fnptr_m.group("cc") or "__cdecl",
                fnptr_m.group("args"),
                fnptr_m.group("arr"),
                keywords,
            )
            kind = "var_extern" if is_extern else "var_def"
            if not is_static:
                decls.append(
                    ParsedDecl(
                        kind=kind,
                        name=name,
                        norm_type=nt,
                        raw_decl=joined,
                        start_line=start_line,
                        end_line=end_line,
                        active_targets=targets,
                        has_address_anchor=addr_above,
                        pp_block_id=pp_bid,
                        pp_branch_idx=pp_bidx,
                        raw_declarator=no_ext,
                        raw_base_type=no_ext,
                        stmt_id=sid,
                        pp_guard_macros=guards,
                    )
                )
            return

        # Check function prototype: <ret> [<cc>] <name>(<params>);
        # Must not have '=' before '('
        p_open = no_ext.find("(")
        if p_open != -1 and "=" not in no_ext[:p_open]:
            p_close = _find_matching_paren(no_ext, p_open)
            if p_close != -1 and not no_ext[p_close + 1 :].strip():
                before = no_ext[:p_open].strip()
                split_fn = _split_func_before_paren(before)
                if split_fn and not is_static:
                    ret, cc, name = split_fn
                    if ret and name not in keywords:
                        params_raw = no_ext[p_open + 1 : p_close].strip()
                        sig = normalize_proto(ret, cc, params_raw, keywords)
                        decls.append(
                            ParsedDecl(
                                kind="proto",
                                name=name,
                                norm_type=sig,
                                raw_decl=joined,
                                start_line=start_line,
                                end_line=end_line,
                                active_targets=targets,
                                has_address_anchor=addr_above,
                                pp_block_id=pp_bid,
                                pp_branch_idx=pp_bidx,
                                stmt_id=sid,
                                pp_guard_macros=guards,
                            )
                        )
                        return

        # Variable declaration / definition (possibly comma-separated)
        if is_static:
            return
        if not is_extern and "=" in no_ext:
            head = no_ext.split("=", 1)[0].strip()
            m_var = re.match(
                r"^(?P<base>.*?)(\**)\s*\b(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\])*)$",
                head,
            )
            if m_var and m_var.group("name") not in keywords:
                nt = normalize_var_type(m_var.group("base"), m_var.group(2), m_var.group("arr"))
                decls.append(
                    ParsedDecl(
                        kind="var_def",
                        name=m_var.group("name"),
                        norm_type=nt,
                        raw_decl=joined,
                        start_line=start_line,
                        end_line=end_line,
                        active_targets=targets,
                        has_address_anchor=addr_above,
                        pp_block_id=pp_bid,
                        pp_branch_idx=pp_bidx,
                        stmt_id=sid,
                        pp_guard_macros=guards,
                    )
                )
            return

        if is_extern and "(" not in no_ext:
            parts = _split_top_level(no_ext)
            p0 = parts[0]
            m0 = re.match(
                r"^(?P<base>.*?)(?P<stars>\**)\s*\b(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\])*)$",
                p0,
            )
            if not m0:
                return
            base = re.sub(r"\s+", " ", m0.group("base")).strip()
            if not base or m0.group("name") in keywords:
                return
            parsed_parts: list[tuple[str, str, str]] = []
            for idx, part in enumerate(parts):
                if idx == 0:
                    stars, name, arr = m0.group("stars"), m0.group("name"), m0.group("arr")
                    decl_part = f"{stars}{name}{arr}"
                else:
                    mi = re.match(
                        r"^(?P<stars>\**)\s*\b(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\])*)$",
                        part,
                    )
                    if not mi or mi.group("name") in keywords:
                        return
                    stars, name, arr = mi.group("stars"), mi.group("name"), mi.group("arr")
                    decl_part = part
                nt = normalize_var_type(base, stars, arr)
                parsed_parts.append((name, nt, decl_part))

            total_d = len(parsed_parts)
            for idx, (name, nt, decl_part) in enumerate(parsed_parts):
                decls.append(
                    ParsedDecl(
                        kind="var_extern",
                        name=name,
                        norm_type=nt,
                        raw_decl=joined,
                        start_line=start_line,
                        end_line=end_line,
                        active_targets=targets,
                        has_address_anchor=addr_above,
                        pp_block_id=pp_bid,
                        pp_branch_idx=pp_bidx,
                        total_declarators=total_d,
                        declarator_idx=idx,
                        raw_declarator=decl_part,
                        raw_base_type=base,
                        stmt_id=sid,
                        pp_guard_macros=guards,
                    )
                )

    in_pp_continuation = False
    for line_idx, cline in enumerate(clean_lines, 1):
        raw_line = lines[line_idx - 1]
        if in_pp_continuation:
            in_pp_continuation = raw_line.rstrip().endswith("\\")
            continue
        stripped = cline.strip()
        if brace_depth == 0 and stripped.startswith("#"):
            in_pp_continuation = raw_line.rstrip().endswith("\\")
            # Preprocessor directive
            if re.match(r"^#\s*(?:if|ifdef|ifndef)\b", stripped):
                bid = next_block_id
                next_block_id += 1
                matched = frozenset(
                    t.module for t in all_targets if eval_pp_condition(stripped, t.defines)
                )
                pp_stack.append((bid, 0, [matched]))
                pp_blocks[bid] = PpBlockInfo(block_id=bid, start_line=line_idx)
                macros_in_dir = frozenset(
                    m
                    for m in re.findall(r"\b([A-Za-z_]\w*)\b", stripped)
                    if m not in ("if", "ifdef", "ifndef", "elif", "defined")
                    and not m.startswith("REBREW_")
                )
                pp_guard_stack.append(macros_in_dir)
            elif re.match(r"^#\s*elif\b", stripped) and pp_stack:
                bid, _bidx, bsets = pp_stack[-1]
                prior = set().union(*bsets)
                matched = frozenset(
                    t.module
                    for t in all_targets
                    if t.module not in prior and eval_pp_condition(stripped, t.defines)
                )
                bsets.append(matched)
                pp_stack[-1] = (bid, len(bsets) - 1, bsets)
                pp_blocks[bid].branch_lines.append(line_idx)
            elif re.match(r"^#\s*else\b", stripped) and pp_stack:
                bid, _bidx, bsets = pp_stack[-1]
                prior = set().union(*bsets)
                matched = frozenset(t.module for t in all_targets if t.module not in prior)
                bsets.append(matched)
                pp_stack[-1] = (bid, len(bsets) - 1, bsets)
                pp_blocks[bid].branch_lines.append(line_idx)
                pp_blocks[bid].has_else = True
            elif re.match(r"^#\s*endif\b", stripped) and pp_stack:
                bid, _bidx, _bsets = pp_stack.pop()
                pp_blocks[bid].end_line = line_idx
                if pp_guard_stack:
                    pp_guard_stack.pop()
            else:
                # e.g. #include / #define inside an #if block
                if pp_stack:
                    pp_blocks[pp_stack[-1][0]].has_other_code = True
            continue

        # Walk characters at brace_depth == 0 to split statements on ';' or '{'
        i = 0
        n = len(cline)
        while i < n:
            ch = cline[i]
            if brace_depth == 0:
                if ch in ('"', "'"):
                    q = ch
                    j = i + 1
                    while j < n:
                        if cline[j] == "\\":
                            j += 2
                        elif cline[j] == q:
                            j += 1
                            break
                        else:
                            j += 1
                    if stmt_start_line is None:
                        stmt_start_line = line_idx
                        stmt_pp_block = pp_stack[-1][0] if pp_stack else None
                        stmt_pp_branch = pp_stack[-1][1] if pp_stack else 0
                        stmt_targets = current_targets()
                        stmt_guards = current_guards()
                    stmt_buf.append(cline[i:j])
                    i = j
                    continue
                if ch == "{":
                    if stmt_start_line is None:
                        stmt_start_line = line_idx
                        stmt_pp_block = pp_stack[-1][0] if pp_stack else None
                        stmt_pp_branch = pp_stack[-1][1] if pp_stack else 0
                        stmt_targets = current_targets()
                        stmt_guards = current_guards()
                    stmt_buf.append("{")
                    flush_statement(line_idx, ended_with_brace=True)
                    brace_depth = 1
                    i += 1
                    continue
                if ch == ";":
                    if stmt_start_line is None:
                        stmt_start_line = line_idx
                        stmt_pp_block = pp_stack[-1][0] if pp_stack else None
                        stmt_pp_branch = pp_stack[-1][1] if pp_stack else 0
                        stmt_targets = current_targets()
                        stmt_guards = current_guards()
                    stmt_buf.append(";")
                    flush_statement(line_idx, ended_with_brace=False)
                    i += 1
                    continue
                if not ch.isspace():
                    if stmt_start_line is None:
                        stmt_start_line = line_idx
                        stmt_pp_block = pp_stack[-1][0] if pp_stack else None
                        stmt_pp_branch = pp_stack[-1][1] if pp_stack else 0
                        stmt_targets = current_targets()
                        stmt_guards = current_guards()
                    stmt_buf.append(ch)
                elif stmt_buf:
                    stmt_buf.append(" ")
            else:
                if ch == "{":
                    brace_depth += 1
                elif ch == "}":
                    brace_depth -= 1
            i += 1

    return decls, pp_blocks, defined_types


# ---------------------------------------------------------------------------
# Header scanning & include resolution
# ---------------------------------------------------------------------------

_INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
_ADDRESS_RE = re.compile(r"/\*\s*ADDRESS:\s*([A-Za-z0-9_]+)\s+0x[0-9a-fA-F]+\s*\*/")


def resolve_include(root: Path, from_file: Path, inc: str) -> Path | None:
    """Resolve a quoted #include relative to *from_file* or project include paths."""
    src_dir = root / "src"
    for base in (from_file.parent, src_dir / "Develop", src_dir, root / "references/zlib-1.1.3"):
        cand = (base / inc).resolve()
        if cand.is_file():
            return cand
    return None


def scan_headers(
    root: Path, all_targets: tuple[TargetSpec, ...], keywords: frozenset[str]
) -> dict[str, HeaderInfo]:
    """Scan all existing .h files under src/."""
    src_dir = root / "src"
    headers: dict[str, HeaderInfo] = {}
    all_target_set = frozenset(t.module for t in all_targets)

    for hpath in sorted(src_dir.rglob("*.h")):
        rel_src = hpath.relative_to(src_dir).as_posix()
        text = hpath.read_text(encoding="latin-1")
        decls, pp_blocks, def_types = _parse_top_level_statements(
            text, all_targets, all_target_set, keywords
        )
        # Skip the outer include-guard #ifndef from reducing active targets:
        # An outer guard wraps line 1..last_line; its macro is never defined in TargetSpec,
        # so eval_pp_condition returns True for #ifndef GUARD! That already works!
        decls_by_name: dict[str, list[tuple[str, frozenset[str]]]] = defaultdict(list)
        for d in decls:
            if d.kind in ("var_extern", "proto"):
                decls_by_name[d.name].append((d.norm_type, d.active_targets))

        inc_rels: list[str] = []
        for inc in _INCLUDE_RE.findall(text):
            resolved = resolve_include(root, hpath, inc)
            if resolved is not None and resolved.is_relative_to(src_dir):
                inc_rels.append(resolved.relative_to(src_dir).as_posix())

        lines = text.splitlines()
        last_endif: int | None = None
        has_guard = False
        outer_guard_macro = ""
        for idx, line in enumerate(lines, 1):
            s = line.strip()
            if s.startswith("#ifndef") and idx <= 25 and not has_guard:
                has_guard = True
                gm = re.match(r"^#\s*ifndef\s+([A-Za-z_]\w*)", s)
                if gm:
                    outer_guard_macro = gm.group(1)
            if s.startswith("#endif"):
                last_endif = idx

        guarded_map: dict[str, set[str]] = defaultdict(set)
        for d in decls:
            if d.kind in ("var_extern", "proto") and d.pp_guard_macros:
                gms = set(d.pp_guard_macros)
                if outer_guard_macro:
                    gms.discard(outer_guard_macro)
                if gms:
                    guarded_map[d.name] |= gms

        inc_win = bool(
            re.search(
                r'^\s*#\s*include\s*[<"](?:windows|winsock|winsock2|d3d8)\.h[>"]', text, re.I | re.M
            )
        )
        if inc_win:
            def_types |= _WIN32_COMMON_TYPES
        if re.search(r"^\s*#\s*include\s*<stdio\.h>", text, re.I | re.M):
            def_types.add("FILE")

        headers[rel_src] = HeaderInfo(
            rel_to_src=rel_src,
            abs_path=hpath,
            includes=tuple(inc_rels),
            decls_by_name=dict(decls_by_name),
            defined_types=def_types,
            has_include_guard=has_guard,
            last_endif_line=last_endif,
            includes_windows=inc_win,
            guarded_by={k: frozenset(v) for k, v in guarded_map.items()},
        )
    return headers


def header_closure_files(
    start_headers: list[str],
    headers: dict[str, HeaderInfo],
    extra_includes: dict[str, set[str]] | None = None,
) -> set[str]:
    """Return the set of transitive header rel_to_src paths reachable from *start_headers*."""
    seen: set[str] = set()
    stack = list(start_headers)
    while stack:
        h = stack.pop()
        if h in seen:
            continue
        seen.add(h)
        info = headers.get(h)
        if info is not None:
            for dep in info.includes:
                if dep not in seen:
                    stack.append(dep)
        if extra_includes and h in extra_includes:
            for dep in sorted(extra_includes[h]):
                if dep not in seen:
                    stack.append(dep)
    return seen


def header_closure(
    start_headers: list[str],
    headers: dict[str, HeaderInfo],
    extra_includes: dict[str, set[str]] | None = None,
) -> tuple[dict[str, list[tuple[str, frozenset[str]]]], set[str]]:
    """Compute transitive declared symbols and defined types for a set of header paths."""
    seen: set[str] = set()
    stack = list(start_headers)
    all_decls: dict[str, list[tuple[str, frozenset[str]]]] = defaultdict(list)
    all_types: set[str] = set()
    while stack:
        h = stack.pop()
        if h in seen:
            continue
        seen.add(h)
        info = headers.get(h)
        if info is None:
            continue
        all_types |= info.defined_types
        for name, items in info.decls_by_name.items():
            all_decls[name].extend(items)
        for dep in info.includes:
            if dep not in seen:
                stack.append(dep)
        if extra_includes and h in extra_includes:
            for dep in sorted(extra_includes[h]):
                if dep not in seen:
                    stack.append(dep)
    return dict(all_decls), all_types


# ---------------------------------------------------------------------------
# Ownership & data global collection
# ---------------------------------------------------------------------------


def dir_to_module_header(rel_dir_in_src: str, cfg: ToolConfig) -> str:
    """Map a directory path relative to src/ to its module header path relative to src/."""
    best_prefix = ""
    best_hdr = ""
    for prefix, hdr in cfg.module_headers.items():
        matches = rel_dir_in_src == prefix or rel_dir_in_src.startswith(prefix + "/")
        if matches and len(prefix) > len(best_prefix):
            best_prefix = prefix
            best_hdr = hdr
    if best_hdr:
        return best_hdr
    leaf = Path(rel_dir_in_src).name.split(".", 1)[0].lower()
    if rel_dir_in_src in (".", ""):
        return "rebrew_globals.h"
    return f"{rel_dir_in_src}/{leaf}.h"


def name_to_module_header_by_prefix(name: str, cfg: ToolConfig) -> str | None:
    """Map a symbol name to a module header using configured prefixes."""
    for pref, mod_dir in sorted(cfg.prefix_modules.items(), key=lambda x: -len(x[0])):
        if name.startswith(pref):
            return dir_to_module_header(mod_dir, cfg)
    return None


def _abstract_decl_insert_pos(type_str: str) -> tuple[int, bool] | None:
    m_fn = re.search(r"\(\s*\*+\s*\)", type_str)
    if m_fn:
        star_end = type_str.find(")", m_fn.start())
        return star_end, True
    m_arr = re.search(r"\s*\[", type_str)
    if m_arr:
        return m_arr.start(), False
    return None


def format_extern_decl(name: str, type_str: str) -> str | None:
    """Format an extern C declaration given a variable name and metadata type string."""
    t = type_str.strip()
    if not t or not re.match(r"^[A-Za-z0-9_\s\*\[\]\(\),]+$", t):
        return None
    ins = _abstract_decl_insert_pos(t)
    if ins is not None:
        pos, in_paren = ins
        head = t[:pos]
        tail = t[pos:]
        if in_paren:
            joiner = "" if head[-1:] in {"*", " ", "\t"} else " "
            return f"extern {head}{joiner}{name}{tail};"
        return f"extern {head.rstrip()} {name}{tail};"
    return f"extern {t} {name};"


def load_data_store_globals(
    root: Path, all_targets: tuple[TargetSpec, ...]
) -> tuple[dict[str, dict[str, tuple[str, str]]], dict[str, str]]:
    """Load global declarations from rebrew data header (or rebrew-data.toml fallback).

    Returns:
        - by_name_target: name -> {module -> (norm_type, raw_decl)}
        - owner_file_by_name: name -> owner file path relative to root
    """
    by_name_target: dict[str, dict[str, tuple[str, str]]] = defaultdict(dict)
    owner_file_by_name: dict[str, str] = {}

    # Load rebrew-data.toml directly (and any rebrew-data.d/*.toml)
    data_entries: dict[str, dict[str, Any]] = {}
    main_data = root / "rebrew-data.toml"
    if main_data.is_file():
        parsed = tomllib.loads(main_data.read_text(encoding="utf-8"))
        for k, v in parsed.items():
            if isinstance(v, dict):
                data_entries[k] = v
    frag_dir = root / "rebrew-data.d"
    if frag_dir.is_dir():
        for fp in sorted(frag_dir.glob("*.toml")):
            parsed = tomllib.loads(fp.read_text(encoding="utf-8"))
            for k, v in parsed.items():
                if isinstance(v, dict):
                    data_entries[k] = v

    # Try upstream rebrew.data.annotate._source_decls_by_va for VA-anchored overrides
    source_va_decls: dict[int, tuple[str, str]] = {}
    try:
        from rebrew.config import load_config
        from rebrew.data.annotate import _source_decls_by_va

        cfg_obj = load_config(root)
        src_path = root / cfg_obj.reversed_dir
        stub_path = root / "src" / "link_stubs.c"
        source_va_decls = _source_decls_by_va(
            src_path, cfg_obj, extra_files=[stub_path] if stub_path.is_file() else None
        )
    except Exception:
        source_va_decls = {}

    valid_modules = {t.module for t in all_targets}
    for key, row in data_entries.items():
        if "." not in key:
            continue
        mod, va_str = key.split(".", 1)
        if mod not in valid_modules:
            continue
        try:
            va = int(va_str, 16)
        except ValueError:
            continue
        name = str(row.get("name", "")).strip()
        if not name or not re.match(r"^[A-Za-z_]\w*$", name):
            continue
        owner_file = str(row.get("file", "")).strip()
        if owner_file and name not in owner_file_by_name:
            owner_file_by_name[name] = owner_file

        # Prefer VA-anchored source declaration if it exists (mirrors rebrew data header)
        type_str = str(row.get("type", "")).strip()
        if va in source_va_decls and source_va_decls[va][0] == name:
            type_str = source_va_decls[va][1]
        if not type_str:
            continue
        decl = format_extern_decl(name, type_str)
        if decl is None:
            continue
        nt = _parse_single_extern_norm_type(decl)
        if nt:
            by_name_target[name][mod] = (nt, decl)

    return dict(by_name_target), owner_file_by_name


def _parse_single_extern_norm_type(decl: str) -> str:
    s = decl.strip().rstrip(";").strip()
    s = re.sub(r"^extern\b\s*", "", s).strip()
    fnptr_m = re.match(
        r"^(?P<ret>.+?)\(\s*(?P<cc>__cdecl|__stdcall|__fastcall|__thiscall)?\s*\*+\s*(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\])*)\s*\)\s*\((?P<args>.*)\)$",
        s,
    )
    if fnptr_m:
        return normalize_fnptr_var(
            fnptr_m.group("ret"),
            fnptr_m.group("cc") or "__cdecl",
            fnptr_m.group("args"),
            fnptr_m.group("arr"),
            frozenset(),
        )
    m = re.match(
        r"^(?P<base>.*?)(?P<stars>\**)\s*\b[A-Za-z_]\w*\s*(?P<arr>(?:\[[^\]]*\])*)$",
        s,
    )
    if not m:
        return ""
    return normalize_var_type(m.group("base"), m.group("stars"), m.group("arr"))


def _extract_missing_types_and_fwds(
    raw_decl: str, visible_types: set[str], keywords: frozenset[str]
) -> tuple[bool, list[str], list[str]]:
    """Return (syntax_ok, needed_forward_structs, missing_non_visible_tokens)."""
    if not re.match(r"^[A-Za-z_][A-Za-z0-9_\s\*\[\]\(\),\.;]+$", raw_decl.strip()):
        return False, [], []
    s = raw_decl.strip().rstrip(";").strip()
    s = re.sub(r"^(?:extern|static)\b\s*", "", s).strip()
    fwd_structs: list[str] = []
    for m in re.finditer(r"\bstruct\s+([A-Za-z_]\w*)\b", s):
        tag = m.group(1)
        if tag not in visible_types and tag not in fwd_structs:
            fwd_structs.append(tag)
    no_tags = re.sub(r"\b(?:struct|union|enum)\s+[A-Za-z_]\w*", " ", s)

    missing: list[str] = []
    p_open = no_tags.find("(")
    if p_open != -1:
        p_close = _find_matching_paren(no_tags, p_open)
        if p_close != -1 and not no_tags[p_close + 1 :].strip():
            before = re.sub(r"\b[A-Za-z_]\w*\s*$", "", no_tags[:p_open]).strip()
            params = no_tags[p_open + 1 : p_close].strip()
            parts = [before]
            if params and params != "void":
                for p in _split_top_level(params):
                    if p == "...":
                        continue
                    if "(" in p:
                        return False, [], []
                    p_no_arr = re.sub(r"\[[^\]]*\]", "", p).strip()
                    m_id = re.match(r"^(.*?[\s\*])([A-Za-z_]\w*)$", p_no_arr)
                    if (
                        m_id
                        and m_id.group(2) not in keywords
                        and not re.search(r"\b(?:struct|union|enum)$", m_id.group(1).strip())
                    ):
                        p_no_arr = m_id.group(1).strip()
                    parts.append(p_no_arr)
            for part in parts:
                for tok in re.findall(r"\b[A-Za-z_]\w*\b", part):
                    if tok not in keywords and tok not in visible_types and tok not in missing:
                        missing.append(tok)
            return True, fwd_structs, missing

    if "(" in no_tags:
        return False, [], []
    no_arr = re.sub(r"\[[^\]]*\]", "", no_tags).strip()
    base = re.sub(r"\b[A-Za-z_]\w*\s*$", "", no_arr).strip()
    for tok in re.findall(r"\b[A-Za-z_]\w*\b", base):
        if tok not in keywords and tok not in visible_types and tok not in missing:
            missing.append(tok)
    return True, fwd_structs, missing


def uses_only_visible_types(
    raw_decl: str, visible_types: set[str], keywords: frozenset[str]
) -> tuple[bool, list[str]]:
    """Return (ok, needed_forward_structs) for placing *raw_decl* in a header."""
    syntax_ok, fwd_structs, missing = _extract_missing_types_and_fwds(
        raw_decl, visible_types, keywords
    )
    return syntax_ok and not missing, fwd_structs if (syntax_ok and not missing) else []


def resolve_decl_visibility(
    raw_decl: str,
    hdr_rel: str,
    visible_types: set[str],
    keywords: frozenset[str],
    record_type_headers: dict[str, str],
    headers: dict[str, HeaderInfo],
    includers_of_header: dict[str, list[SourceFileInfo]],
) -> tuple[bool, list[str], list[str]]:
    """Resolve type visibility, including safe standalone packed record headers."""
    syntax_ok, fwd_structs, missing = _extract_missing_types_and_fwds(
        raw_decl, visible_types, keywords
    )
    if not syntax_ok:
        return False, [], []
    needed_rec_hdrs: list[str] = []
    for tok in missing:
        rec_hdr = record_type_headers.get(tok)
        if not rec_hdr or rec_hdr == hdr_rel:
            return False, [], []
        rec_info = headers.get(rec_hdr)
        if rec_info is None:
            return False, [], []
        for inc_file in includers_of_header.get(hdr_rel, ()):
            if (rec_info.defined_types & inc_file.defined_types) or tok in inc_file.defined_macros:
                return False, [], []
        if rec_hdr not in needed_rec_hdrs:
            needed_rec_hdrs.append(rec_hdr)
    return True, fwd_structs, sorted(needed_rec_hdrs)


# ---------------------------------------------------------------------------
# Main consolidation planner & rewriter
# ---------------------------------------------------------------------------


_WIN32_COMMON_TYPES: frozenset[str] = frozenset(
    {
        "HWND",
        "HDC",
        "HINSTANCE",
        "HMODULE",
        "HANDLE",
        "HGDIOBJ",
        "HFONT",
        "HPEN",
        "HBRUSH",
        "HBITMAP",
        "HKEY",
        "DWORD",
        "WORD",
        "BYTE",
        "BOOL",
        "UINT",
        "ULONG",
        "LONG",
        "USHORT",
        "SHORT",
        "UCHAR",
        "CHAR",
        "WPARAM",
        "LPARAM",
        "LRESULT",
        "HRESULT",
        "LPSTR",
        "LPCSTR",
        "LPVOID",
        "LPCVOID",
        "PVOID",
        "SOCKET",
        "SOCKADDR",
        "SOCKADDR_IN",
        "MSG",
        "WNDCLASS",
        "WNDCLASSEXA",
        "RECT",
        "POINT",
        "FILE",
        "LARGE_INTEGER",
    }
)


@dataclass
class SourceFileInfo:
    """Parsed state of one .c file."""

    rel_to_root: str
    abs_path: Path
    raw_text: str
    newline: str
    active_targets: frozenset[str]
    includes: tuple[str, ...]  # resolved paths relative to src/
    include_lines: list[tuple[int, str, bool]]  # (1-based line, inc_str, top_level_uncond)
    decls: list[ParsedDecl]
    pp_blocks: dict[int, PpBlockInfo]
    defined_types: set[str]
    resolved_include_lines: tuple[tuple[int, str], ...] = ()  # (1-based line, resolved_rel_to_src)
    defined_macros: frozenset[str] = frozenset()
    has_dllimport: bool = False
    has_windows_include: bool = False
    preserve_order_line: int | None = None
    all_includes: tuple[str, ...] = ()  # includes at brace depth 0, including inside #if blocks


def _load_bound_targets_by_file(root: Path, valid_modules: frozenset[str]) -> dict[str, set[str]]:
    """Collect module targets bound to each file in rebrew-functions.toml and rebrew-data.toml."""
    by_file: dict[str, set[str]] = defaultdict(set)
    for store in ("rebrew-functions", "rebrew-data"):
        toml_paths: list[Path] = []
        main_p = root / f"{store}.toml"
        if main_p.is_file():
            toml_paths.append(main_p)
        frag_d = root / f"{store}.d"
        if frag_d.is_dir():
            toml_paths.extend(sorted(frag_d.glob("*.toml")))
        for tp in toml_paths:
            parsed = tomllib.loads(tp.read_text(encoding="utf-8"))
            for key, row in parsed.items():
                if not isinstance(row, dict) or "." not in key:
                    continue
                mod = key.split(".", 1)[0]
                if mod not in valid_modules:
                    continue
                f = str(row.get("file", "")).strip()
                if f.endswith(".c"):
                    by_file[f].add(mod)
    return by_file


def parse_c_files(
    root: Path,
    all_targets: tuple[TargetSpec, ...],
    keywords: frozenset[str],
) -> dict[str, SourceFileInfo]:
    """Scan all .c files under src/."""
    src_dir = root / "src"
    all_target_set = frozenset(t.module for t in all_targets)
    bound_by_file = _load_bound_targets_by_file(root, all_target_set)
    result: dict[str, SourceFileInfo] = {}

    for cpath in sorted(src_dir.rglob("*.c")):
        rel_root = cpath.relative_to(root).as_posix()
        raw_bytes = cpath.read_bytes()
        newline = "\r\n" if b"\r\n" in raw_bytes else "\n"
        text = raw_bytes.decode("latin-1")

        # Determine active targets from ADDRESS comments + metadata bindings (or all if unanchored)
        anchored_mods = {m for m in _ADDRESS_RE.findall(text) if m in all_target_set}
        anchored_mods |= bound_by_file.get(rel_root, set())
        file_targets = frozenset(anchored_mods) if anchored_mods else all_target_set

        decls, pp_blocks, def_types = _parse_top_level_statements(
            text, all_targets, file_targets, keywords
        )

        # Find #include lines and whether they are unconditional at depth 0
        resolved_incs: list[str] = []
        all_resolved_incs: list[str] = []
        resolved_inc_lines: list[tuple[int, str]] = []
        inc_lines: list[tuple[int, str, bool]] = []
        pp_d = 0
        b_d = 0
        def_macros: set[str] = set()
        preserve_order_line: int | None = None
        for idx, line in enumerate(text.splitlines(), 1):
            s = line.strip()
            if "Preserve the original declaration order" in line and preserve_order_line is None:
                preserve_order_line = idx
            if s.startswith(("#if", "#ifdef", "#ifndef")):
                pp_d += 1
            elif s.startswith("#endif"):
                pp_d = max(0, pp_d - 1)
            m_def = re.match(r"^\s*#\s*define\s+([A-Za-z_]\w*)\b", line)
            if m_def:
                def_macros.add(m_def.group(1))
            m_inc = re.match(r'^\s*#\s*include\s+"([^"]+)"', line)
            if m_inc:
                inc_str = m_inc.group(1)
                inc_lines.append((idx, inc_str, pp_d == 0 and b_d == 0))
                if b_d == 0:
                    res = resolve_include(root, cpath, inc_str)
                    if res is not None and res.is_relative_to(src_dir):
                        rel_h = res.relative_to(src_dir).as_posix()
                        all_resolved_incs.append(rel_h)
                        if pp_d == 0:
                            resolved_incs.append(rel_h)
                            resolved_inc_lines.append((idx, rel_h))
            b_d += line.count("{") - line.count("}")

        has_dllimport = "__declspec(dllimport)" in text or "__declspec( dllimport )" in text
        has_win_inc = bool(
            re.search(
                r'^\s*#\s*include\s*[<"](?:windows|winsock|winsock2|d3d8)\.h[>"]', text, re.I | re.M
            )
        )

        result[rel_root] = SourceFileInfo(
            rel_to_root=rel_root,
            abs_path=cpath,
            raw_text=text,
            newline=newline,
            active_targets=file_targets,
            includes=tuple(resolved_incs),
            include_lines=inc_lines,
            resolved_include_lines=tuple(resolved_inc_lines),
            decls=decls,
            pp_blocks=pp_blocks,
            defined_types=def_types,
            defined_macros=frozenset(def_macros),
            has_dllimport=has_dllimport,
            has_windows_include=has_win_inc,
            preserve_order_line=preserve_order_line,
            all_includes=tuple(all_resolved_incs),
        )
    return result


def build_module_additions(
    root: Path,
    cfg: ToolConfig,
    all_targets: tuple[TargetSpec, ...],
    headers: dict[str, HeaderInfo],
    c_files: dict[str, SourceFileInfo],
    conflicts: set[str],
    decisions: dict[str, DecisionRule],
    data_by_target: dict[str, dict[str, tuple[str, str]]],
    data_owner_files: dict[str, str],
    record_type_headers: dict[str, str] | None = None,
    extra_includes_out: dict[str, set[str]] | None = None,
) -> dict[str, list[tuple[str, str, bool, list[str]]]]:
    """Compute canonical declarations to add to each module header.

    Returns:
        header_rel_to_src -> list of (name, raw_decl, client_only, fwd_structs)
    """
    server_mods = {"SERVER", "SERVERDE"}
    all_mod_names = {t.module for t in all_targets}
    client_mods = all_mod_names - server_mods

    # Index all existing definitions and prototypes across .c files
    func_defs_by_name: dict[str, list[tuple[str, ParsedDecl]]] = defaultdict(list)
    var_defs_by_name: dict[str, list[tuple[str, ParsedDecl]]] = defaultdict(list)
    c_externs_by_name: dict[str, list[tuple[str, ParsedDecl]]] = defaultdict(list)
    c_protos_by_name: dict[str, list[tuple[str, ParsedDecl]]] = defaultdict(list)

    for rel, info in c_files.items():
        for d in info.decls:
            if d.kind == "func_def":
                func_defs_by_name[d.name].append((rel, d))
            elif d.kind == "var_def":
                var_defs_by_name[d.name].append((rel, d))
            elif d.kind == "var_extern":
                c_externs_by_name[d.name].append((rel, d))
            elif d.kind == "proto":
                c_protos_by_name[d.name].append((rel, d))

    # Precompute existing includers of each header (transitive)
    # header_rel -> list of (SourceFileInfo, active_targets)
    includers_of_header: dict[str, list[SourceFileInfo]] = defaultdict(list)
    for info in c_files.values():
        seen_h: set[str] = set()
        stack = list(info.all_includes or info.includes)
        while stack:
            h = stack.pop()
            if h in seen_h:
                continue
            seen_h.add(h)
            includers_of_header[h].append(info)
            if h in headers:
                for dep in headers[h].includes:
                    if dep not in seen_h:
                        stack.append(dep)

    other_hdr_cache: dict[tuple[str, ...], dict[str, list[tuple[str, frozenset[str]]]]] = {}

    def header_has_conflict_with_existing_includers(
        hdr_rel: str, name: str, norm_type: str, needed_targets: frozenset[str]
    ) -> bool:
        for inc_file in includers_of_header.get(hdr_rel, ()):
            overlap = inc_file.active_targets & needed_targets
            if not overlap:
                continue
            for d in inc_file.decls:
                if d.name != name:
                    continue
                if not (d.active_targets & overlap):
                    continue
                declares = d.kind in ("var_extern", "proto", "func_def", "var_def")
                if declares and d.norm_type and d.norm_type != norm_type:
                    return True
            other_incs = tuple(
                sorted(ih for ih in (inc_file.all_includes or inc_file.includes) if ih != hdr_rel)
            )
            if other_incs:
                if other_incs not in other_hdr_cache:
                    other_hdr_cache[other_incs] = header_closure(list(other_incs), headers)[0]
                for h_nt, h_tgs in other_hdr_cache[other_incs].get(name, ()):
                    if (h_tgs & overlap) and h_nt and h_nt != norm_type:
                        return True
        return False

    def already_in_header_or_deps(
        hdr_rel: str, name: str, norm_type: str, needed_targets: frozenset[str]
    ) -> tuple[bool, bool]:
        """Return (exact_present, conflicts_with_header)."""
        hinfo = headers.get(hdr_rel)
        if hinfo is None:
            return False, False
        h_decls, _ = header_closure([hdr_rel], headers)
        items = h_decls.get(name, [])
        covered: set[str] = set()
        for h_nt, h_tgs in items:
            if h_nt == norm_type:
                covered |= h_tgs
            elif h_tgs & needed_targets:
                return False, True
        # If the header already declares this symbol with the same type (even under an #ifdef),
        # do not duplicate it outside its existing guard.
        if covered:
            return True, False
        return False, False

    additions: dict[str, list[tuple[str, str, bool, list[str]]]] = defaultdict(list)
    added_names_per_hdr: dict[str, set[str]] = defaultdict(set)
    rec_hdr_map = record_type_headers or {}
    needed_rec_includes: dict[str, set[str]] = (
        extra_includes_out if extra_includes_out is not None else defaultdict(set)
    )

    def _check_vis_with_records(hdr_rel: str, raw_decl: str) -> tuple[bool, list[str], list[str]]:
        if hdr_rel in headers:
            _, hdr_vis_types = header_closure([hdr_rel], headers, needed_rec_includes)
        elif hdr_rel in needed_rec_includes:
            _, hdr_vis_types = header_closure(sorted(needed_rec_includes[hdr_rel]), headers)
        else:
            hdr_vis_types = set()
        return resolve_decl_visibility(
            raw_decl,
            hdr_rel,
            hdr_vis_types,
            cfg.c89_keywords,
            rec_hdr_map,
            headers,
            includers_of_header,
        )

    # 1. Functions from definitions (only those that have >= 1 prototype in .c files)
    for name, defs in sorted(func_defs_by_name.items()):
        if name in cfg.skip_header_symbols:
            continue
        if name not in c_protos_by_name:
            continue
        if any(d.is_kr for _, d in defs):
            continue
        sigs = {d.norm_type for _, d in defs if d.norm_type}
        if len(sigs) != 1:
            continue
        sig = next(iter(sigs))
        def_files_set = {rel for rel, _ in defs}
        # Only place in module header if prototyped in another .c file with matching signature
        if not any(
            d.norm_type == sig and rel not in def_files_set for rel, d in c_protos_by_name[name]
        ):
            continue
        # Pick owning module from first defining file under src/
        owner_files = sorted(rel for rel, _ in defs)
        owner_dir = Path(owner_files[0]).relative_to("src").parent.as_posix()
        if owner_dir in (".", "Develop", "bss_layout", "crt_region"):
            continue
        hdr_rel = dir_to_module_header(owner_dir, cfg)
        if hdr_rel in ("rebrew_globals.h", "Develop/rebrew_globals.h", "Develop/crt_globals.h"):
            continue

        def_targets = frozenset().union(*(d.active_targets for _, d in defs))
        client_only = bool(client_mods) and not bool(def_targets & server_mods)
        needed_targets = frozenset(client_mods) if client_only else frozenset(all_mod_names)

        present, h_conflict = already_in_header_or_deps(hdr_rel, name, sig, needed_targets)
        if present or h_conflict:
            continue
        if name in added_names_per_hdr[hdr_rel]:
            continue

        sample_raw = defs[0][1].raw_decl
        vis_ok, fwd_structs, rec_incs = _check_vis_with_records(hdr_rel, sample_raw)
        if not vis_ok:
            continue

        if header_has_conflict_with_existing_includers(hdr_rel, name, sig, needed_targets):
            continue

        additions[hdr_rel].append((name, sample_raw, client_only, fwd_structs))
        added_names_per_hdr[hdr_rel].add(name)
        for rh in rec_incs:
            needed_rec_includes[hdr_rel].add(rh)

    # 2. Data globals
    candidate_var_names = sorted(
        set(data_by_target.keys())
        | set(var_defs_by_name.keys())
        | set(c_externs_by_name.keys())
        | set(decisions.keys())
    )
    for name in candidate_var_names:
        if name in cfg.skip_header_symbols:
            continue
        if name in func_defs_by_name:
            continue
        if name in conflicts and name not in decisions:
            continue

        # Determine canonical type and declaration
        raw_decl: str | None = None
        norm_t = ""
        dec = decisions.get(name)
        if dec is not None:
            formatted = format_extern_decl(name, dec.header_type)
            cand_nt = _parse_single_extern_norm_type(formatted) if formatted is not None else ""
            has_unswitched = bool(dec.switch_files or dec.switch_types) and any(
                d.norm_type and d.norm_type != cand_nt
                for _rel, d in c_externs_by_name.get(name, [])
            )
            if has_unswitched:
                continue
            if formatted is not None and cand_nt:
                raw_decl = formatted
                norm_t = cand_nt
        if not raw_decl:
            # Check rebrew data header / rebrew-data.toml
            t_map = data_by_target.get(name, {})
            if t_map:
                nt_set = {nt for nt, _ in t_map.values()}
                if len(nt_set) == 1:
                    norm_t = next(iter(nt_set))
                    raw_decl = next(iter(t_map.values()))[1]
                    # Also ensure it doesn't disagree with consistent C externs
                    c_nts = {d.norm_type for _, d in c_externs_by_name.get(name, [])}
                    if c_nts and norm_t not in c_nts:
                        raw_decl = None
                        norm_t = ""
        if not raw_decl and name in var_defs_by_name:
            vdefs = var_defs_by_name[name]
            v_nts = {d.norm_type for _, d in vdefs if d.norm_type}
            if len(v_nts) == 1:
                norm_t = next(iter(v_nts))
                # Format from first def
                raw_decl = f"extern {vdefs[0][1].raw_decl.split('=')[0].strip().rstrip(';')};"
                raw_decl = re.sub(r"\s+", " ", raw_decl)
        if not raw_decl and name in c_externs_by_name:
            ext_items = c_externs_by_name[name]
            ext_nts = {d.norm_type for _, d in ext_items if d.norm_type}
            if len(ext_nts) == 1:
                norm_t = next(iter(ext_nts))
                # Pick a clean single-declarator form
                for _, d in ext_items:
                    if d.total_declarators == 1:
                        raw_decl = d.raw_decl
                        break
                if not raw_decl:
                    raw_decl = (
                        f"extern {ext_items[0][1].raw_base_type} {ext_items[0][1].raw_declarator};"
                    )

        if not raw_decl or not norm_t:
            continue
        # Only add to a module header if declared extern in another .c file (or decided in decisions.tsv)
        if name not in decisions:
            owner_set = {rel for rel, _ in var_defs_by_name.get(name, [])}
            if name in data_owner_files:
                owner_set.add(data_owner_files[name])
            if not any(
                d.norm_type == norm_t and rel not in owner_set
                for rel, d in c_externs_by_name.get(name, [])
            ):
                continue

        # Determine owning module header: C def -> rebrew-data.toml file -> prefix
        var_hdr: str | None = None
        if name in var_defs_by_name:
            owner_rel = sorted(rel for rel, _ in var_defs_by_name[name])[0]
            owner_dir = Path(owner_rel).relative_to("src").parent.as_posix()
            if owner_dir not in (".", "Develop", "bss_layout", "crt_region"):
                var_hdr = dir_to_module_header(owner_dir, cfg)
        elif name in data_owner_files and data_owner_files[name].startswith("src/"):
            owner_dir = Path(data_owner_files[name]).relative_to("src").parent.as_posix()
            if owner_dir not in (".", "Develop", "bss_layout", "crt_region"):
                var_hdr = dir_to_module_header(owner_dir, cfg)
        else:
            var_hdr = name_to_module_header_by_prefix(name, cfg)

        if not var_hdr or var_hdr in (
            "rebrew_globals.h",
            "Develop/rebrew_globals.h",
            "Develop/crt_globals.h",
        ):
            continue

        # Determine whether client-only
        ext_targets = frozenset().union(
            *(d.active_targets for _, d in c_externs_by_name.get(name, []))
        )
        def_targets = frozenset().union(
            *(d.active_targets for _, d in var_defs_by_name.get(name, []))
        )
        data_targets = frozenset(data_by_target.get(name, {}).keys())
        used_targets = ext_targets | def_targets | data_targets
        client_only = (
            bool(client_mods) and bool(used_targets) and not bool(used_targets & server_mods)
        )
        needed_targets = frozenset(client_mods) if client_only else frozenset(all_mod_names)

        present, h_conflict = already_in_header_or_deps(var_hdr, name, norm_t, needed_targets)
        if present or h_conflict:
            continue
        if name in added_names_per_hdr[var_hdr]:
            continue

        vis_ok, fwd_structs, rec_incs = _check_vis_with_records(var_hdr, raw_decl)
        if not vis_ok:
            continue

        if header_has_conflict_with_existing_includers(var_hdr, name, norm_t, needed_targets):
            continue

        additions[var_hdr].append((name, raw_decl, client_only, fwd_structs))
        added_names_per_hdr[var_hdr].add(name)
        for rh in rec_incs:
            needed_rec_includes[var_hdr].add(rh)

    return dict(additions)


def _header_guard_name(rel_to_src: str) -> str:
    stem = Path(rel_to_src).name.upper()
    guard = re.sub(r"[^A-Z0-9]+", "_", stem).strip("_")
    return guard or "MODULE_H"


def render_updated_header(
    src_dir: Path,
    hdr_rel: str,
    existing_header: HeaderInfo | None,
    items: list[tuple[str, str, bool, list[str]]],
    extra_includes: set[str] | None = None,
) -> str:
    """Render updated or new header content with *items* appended cleanly."""
    # Split into common vs client_only
    common_items = sorted([x for x in items if not x[2]], key=lambda x: x[0])
    client_items = sorted([x for x in items if x[2]], key=lambda x: x[0])

    # Collect unique forward struct declarations
    common_fwds: list[str] = []
    client_fwds: list[str] = []
    seen_f: set[str] = set()
    for _, _, is_cli, fwds in common_items + client_items:
        for tag in fwds:
            if tag not in seen_f:
                seen_f.add(tag)
                if is_cli:
                    client_fwds.append(tag)
                else:
                    common_fwds.append(tag)

    existing_inc_set = set(existing_header.includes) if existing_header is not None else set()
    inc_lines = [
        f'#include "{inc_rel}"'
        for inc_rel in sorted(extra_includes or set())
        if inc_rel not in existing_inc_set
    ]

    block: list[str] = []
    if common_items:
        for tag in common_fwds:
            block.append(f"struct {tag};")
        for _, raw_decl, _, _ in common_items:
            block.append(raw_decl)
    if client_items:
        if common_items:
            block.append("")
        block.append("#ifndef REBREW_SERVER")
        for tag in client_fwds:
            block.append(f"struct {tag};")
        for _, raw_decl, _, _ in client_items:
            block.append(raw_decl)
        block.append("#endif")

    if existing_header is None:
        guard = _header_guard_name(hdr_rel)
        top = [f"#ifndef {guard}", f"#define {guard}", ""]
        if inc_lines:
            top.extend(inc_lines)
            top.append("")
        lines = top + block + ["", f"#endif /* {guard} */", ""]
        return "\n".join(lines)

    raw = existing_header.abs_path.read_text(encoding="latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.splitlines()
    if existing_header.has_include_guard and existing_header.last_endif_line is not None:
        idx = existing_header.last_endif_line - 1
        new_lines = lines[:idx] + [""] + block + [""] + lines[idx:]
    else:
        new_lines = lines + [""] + block
    if inc_lines:
        ins_idx = 0
        for li, line in enumerate(new_lines[:40]):
            if re.match(r"^\s*#\s*define\s+[A-Za-z_]\w*\s*$", line):
                ins_idx = li + 1
                break
        new_lines = new_lines[:ins_idx] + inc_lines + new_lines[ins_idx:]
    return nl.join(new_lines) + nl


def rewrite_c_file(
    info: SourceFileInfo,
    headers: dict[str, HeaderInfo],
    virtual_header_decls: dict[str, dict[str, list[tuple[str, frozenset[str]]]]],
    virtual_header_types: dict[str, set[str]],
    symbol_candidate_headers: dict[str, list[str]],
    conflicts: set[str],
    decisions: dict[str, DecisionRule],
    virtual_header_includes: dict[str, set[str]] | None = None,
) -> tuple[str, int, int, list[str]]:
    """Plan rewritten C text for *info*.

    Returns:
        (new_text, extern_vars_removed, protos_removed, added_includes)
    """
    # Compute declarations visible from already-included headers
    already_decls, already_types = header_closure(
        list(info.includes), headers, virtual_header_includes
    )

    def covered_by(
        decl_map: dict[str, list[tuple[str, frozenset[str]]]], name: str, norm_t: str
    ) -> bool:
        covered: set[str] = set()
        for h_nt, h_tgs in decl_map.get(name, []):
            if h_nt == norm_t:
                covered |= h_tgs
        return info.active_targets.issubset(covered)

    # Check #if blocks: which (block_id, name) agree across ALL branches?
    agreeing_pp_names: set[tuple[int, str]] = set()
    by_block_name: dict[tuple[int, str], list[ParsedDecl]] = defaultdict(list)
    for d in info.decls:
        if d.pp_block_id is not None and d.kind in ("var_extern", "proto"):
            by_block_name[(d.pp_block_id, d.name)].append(d)
    for (bid, name), items in by_block_name.items():
        blk = info.pp_blocks.get(bid)
        if blk is None or not blk.has_else:
            continue
        expected_branches = len(blk.branch_lines) + 1
        branches_seen = {d.pp_branch_idx for d in items}
        types_seen = {d.norm_type for d in items}
        if len(branches_seen) == expected_branches and len(types_seen) == 1:
            agreeing_pp_names.add((bid, name))

    def decl_is_eligible(d: ParsedDecl) -> bool:
        if d.has_address_anchor:
            return False
        if d.name in info.defined_macros:
            return False
        if info.preserve_order_line is not None and d.start_line < info.preserve_order_line:
            return False
        if d.name in conflicts and d.name not in decisions:
            return False
        return d.pp_block_id is None or (d.pp_block_id, d.name) in agreeing_pp_names

    already_hdr_files = header_closure_files(list(info.includes), headers, virtual_header_includes)
    already_win = info.has_windows_include or any(
        headers[h].includes_windows for h in already_hdr_files if h in headers
    )

    def header_is_safe_to_add(hdr_rel: str, deleted_decls: set[int]) -> bool:
        new_hdrs = (
            header_closure_files([hdr_rel], headers, virtual_header_includes) - already_hdr_files
        )
        new_types: set[str] = set()
        new_win = False
        new_decls_only: dict[str, list[tuple[str, frozenset[str]]]] = defaultdict(list)
        for h in new_hdrs:
            hinfo = headers.get(h)
            if hinfo is not None:
                new_types |= hinfo.defined_types
                if hinfo.includes_windows:
                    new_win = True
                for k, v in hinfo.decls_by_name.items():
                    new_decls_only[k].extend(v)
        # Include any virtual additions planned for hdr_rel (or any newly created header)
        h_decl_map = virtual_header_decls.get(hdr_rel, {})
        for k, v in h_decl_map.items():
            if hdr_rel not in already_hdr_files:
                new_decls_only[k].extend(v)

        # 1. No struct/typedef collision with local types or already-included non-shared types
        if new_types & (info.defined_types | already_types):
            return False
        # Avoid introducing <windows.h> into files with manual __declspec(dllimport) prototypes
        if new_win and not already_win and info.has_dllimport:
            return False

        # 2. No declaration conflict with any KEPT decl/def in info
        for idx_d, d in enumerate(info.decls):
            if idx_d in deleted_decls:
                continue
            if d.name not in h_decl_map:
                continue
            for h_nt, h_tgs in h_decl_map[d.name]:
                if (h_tgs & d.active_targets) and h_nt != d.norm_type:
                    return False

        # 3. No declaration conflict between newly added header closures and existing #includes
        for name, h_items in new_decls_only.items():
            if name not in already_decls:
                continue
            for h_nt, h_tgs in h_items:
                for a_nt, a_tgs in already_decls[name]:
                    if (h_tgs & a_tgs & info.active_targets) and h_nt and a_nt and h_nt != a_nt:
                        return False
        return True

    # First pass: mark declarations already covered by existing includes BEFORE that declaration
    deleted_indices: set[int] = set()
    needed_headers: set[str] = set()
    scope_cache: dict[
        tuple[str, ...], tuple[dict[str, list[tuple[str, frozenset[str]]]], dict[str, set[str]]]
    ] = {}

    def _scope_map(
        hdrs_tuple: tuple[str, ...],
    ) -> tuple[dict[str, list[tuple[str, frozenset[str]]]], dict[str, set[str]]]:
        if hdrs_tuple not in scope_cache:
            c_map, _ = header_closure(list(hdrs_tuple), headers, virtual_header_includes)
            m_map: dict[str, list[tuple[str, frozenset[str]]]] = defaultdict(list)
            for k, v in c_map.items():
                m_map[k].extend(v)
            for h in hdrs_tuple:
                for k, v in virtual_header_decls.get(h, {}).items():
                    m_map[k].extend(v)
            g_map: dict[str, set[str]] = defaultdict(set)
            for hf in header_closure_files(list(hdrs_tuple), headers, virtual_header_includes):
                hinfo = headers.get(hf)
                if hinfo:
                    for sym, gmacros in hinfo.guarded_by.items():
                        g_map[sym] |= gmacros
            scope_cache[hdrs_tuple] = (dict(m_map), dict(g_map))
        return scope_cache[hdrs_tuple]

    for idx_d, d in enumerate(info.decls):
        if d.kind not in ("var_extern", "proto"):
            continue
        if not decl_is_eligible(d):
            continue
        in_scope = tuple(h for inc_ln, h in info.resolved_include_lines if inc_ln < d.start_line)
        if not in_scope:
            continue
        scoped_decls, scoped_guards = _scope_map(in_scope)
        if scoped_guards.get(d.name, set()) & info.defined_macros:
            continue
        if covered_by(scoped_decls, d.name, d.norm_type):
            deleted_indices.add(idx_d)

    # Second pass: consider adding module headers (deterministic sorted order) for remaining eligible decls.
    # Re-evaluate against any already-selected needed_headers so Pass 1 removes everything Pass 2 would.
    for _pass in range(2):
        candidates_by_hdr: dict[str, list[int]] = defaultdict(list)
        for idx_d, d in enumerate(info.decls):
            if idx_d in deleted_indices or d.kind not in ("var_extern", "proto"):
                continue
            if not decl_is_eligible(d):
                continue
            # Check if an already-chosen header in needed_headers already covers d
            covered_by_needed = False
            for nh in needed_headers:
                if covered_by(virtual_header_decls.get(nh, {}), d.name, d.norm_type):
                    deleted_indices.add(idx_d)
                    covered_by_needed = True
                    break
            if covered_by_needed:
                continue
            for cand_h in symbol_candidate_headers.get(d.name, ()):
                if cand_h in info.includes or cand_h in needed_headers:
                    continue
                h_decl_map = virtual_header_decls.get(cand_h, {})
                if covered_by(h_decl_map, d.name, d.norm_type):
                    candidates_by_hdr[cand_h].append(idx_d)
        added_any = False
        for hdr_rel, idxs in sorted(candidates_by_hdr.items()):
            remaining_idxs = [i for i in idxs if i not in deleted_indices]
            if not remaining_idxs:
                continue
            # Check all declarations in info covered by hdr_rel (not only ones owned primarily by hdr_rel)
            extra_covered = [
                j
                for j, dd in enumerate(info.decls)
                if j not in deleted_indices
                and dd.kind in ("var_extern", "proto")
                and decl_is_eligible(dd)
                and covered_by(virtual_header_decls.get(hdr_rel, {}), dd.name, dd.norm_type)
            ]
            tentative_deleted = deleted_indices | set(extra_covered)
            if header_is_safe_to_add(hdr_rel, tentative_deleted):
                needed_headers.add(hdr_rel)
                deleted_indices |= set(extra_covered)
                added_any = True
        if not added_any:
            break

    # Final sweep: any remaining eligible decl covered by already-selected needed_headers
    if needed_headers:
        for idx_d, d in enumerate(info.decls):
            if idx_d in deleted_indices or d.kind not in ("var_extern", "proto"):
                continue
            if not decl_is_eligible(d):
                continue
            for nh in needed_headers:
                if covered_by(virtual_header_decls.get(nh, {}), d.name, d.norm_type):
                    deleted_indices.add(idx_d)
                    break

    if not deleted_indices:
        return info.raw_text, 0, 0, []

    # Apply edits to lines
    lines = info.raw_text.splitlines()
    lines_to_delete: set[int] = set()
    line_replacements: dict[int, str] = {}

    # Group declarations by statement and connected line overlaps so overlapping statements
    # on shared lines (e.g. "extern int a; extern int b,\n c; extern int d;") never collide.
    non_removable_lines: set[int] = set()
    stmt_items: dict[int, list[tuple[int, ParsedDecl]]] = defaultdict(list)
    line_to_stmts: dict[int, set[int]] = defaultdict(set)
    for idx_d, d in enumerate(info.decls):
        if d.kind in ("var_extern", "proto"):
            stmt_items[d.stmt_id].append((idx_d, d))
            for ln in range(d.start_line, d.end_line + 1):
                line_to_stmts[ln].add(d.stmt_id)
        else:
            for ln in range(d.start_line, d.end_line + 1):
                non_removable_lines.add(ln)

    ext_removed = 0
    proto_removed = 0
    seen_stmts: set[int] = set()
    for sid in sorted(stmt_items):
        if sid in seen_stmts:
            continue
        # Connected component of statements sharing any line
        comp_stmts: set[int] = set()
        stack = [sid]
        while stack:
            cur = stack.pop()
            if cur in comp_stmts:
                continue
            comp_stmts.add(cur)
            for _idx_d, dd in stmt_items[cur]:
                for ln in range(dd.start_line, dd.end_line + 1):
                    for other_sid in line_to_stmts[ln]:
                        if other_sid not in comp_stmts:
                            stack.append(other_sid)
        seen_stmts |= comp_stmts
        comp_items = [pair for c_sid in sorted(comp_stmts) for pair in stmt_items[c_sid]]
        comp_lines = {
            ln for _idx_d, dd in comp_items for ln in range(dd.start_line, dd.end_line + 1)
        }
        if comp_lines & non_removable_lines:
            continue
        if all(idx_d in deleted_indices for idx_d, _ in comp_items):
            lines_to_delete.update(comp_lines)
            for _, d in comp_items:
                if d.kind == "var_extern":
                    ext_removed += 1
                else:
                    proto_removed += 1
        elif (
            len(comp_stmts) == 1
            and any(idx_d in deleted_indices for idx_d, _ in comp_items)
            and comp_items[0][1].kind == "var_extern"
        ):
            # Partial deletion of a single comma-separated extern statement with no line sharing
            s_ln = comp_items[0][1].start_line
            e_ln = comp_items[0][1].end_line
            kept = [d for idx_d, d in comp_items if idx_d not in deleted_indices]
            ext_removed += len(comp_items) - len(kept)
            base_t = kept[0].raw_base_type
            decls_str = ", ".join(d.raw_declarator.strip() for d in kept)
            indent_m = re.match(r"^(\s*)", lines[s_ln - 1])
            indent = indent_m.group(1) if indent_m else ""
            line_replacements[s_ln] = f"{indent}extern {base_t} {decls_str};"
            for ln in range(s_ln + 1, e_ln + 1):
                lines_to_delete.add(ln)

    # Remove #if / #elif / #else / #endif wrappers if all non-blank lines inside became deleted
    for blk in info.pp_blocks.values():
        if blk.end_line == 0 or blk.has_other_code:
            continue
        inner_lines = [
            ln
            for ln in range(blk.start_line + 1, blk.end_line)
            if ln not in blk.branch_lines and ln not in lines_to_delete
        ]
        if all(not lines[ln - 1].strip() for ln in inner_lines):
            lines_to_delete.add(blk.start_line)
            lines_to_delete.update(blk.branch_lines)
            lines_to_delete.add(blk.end_line)
            lines_to_delete.update(inner_lines)

    # Determine insertion line for new #include directives (1-based line AFTER which to insert, or 0 for top)
    added_includes = sorted(needed_headers)
    insert_after_line = 0
    if added_includes:
        # Find last unconditional top-level #include before any code / ADDRESS comment
        first_anchor_or_code = len(lines) + 1
        for d in info.decls:
            first_anchor_or_code = min(first_anchor_or_code, d.start_line)
        for idx_l, line in enumerate(lines, 1):
            if "ADDRESS:" in line:
                first_anchor_or_code = min(first_anchor_or_code, idx_l)
                break
        for ln, _inc, uncond in info.include_lines:
            if uncond and ln < first_anchor_or_code:
                insert_after_line = ln
        if insert_after_line == 0:
            # Place after leading non-ADDRESS block comment if any, before first ADDRESS/decl
            idx_l = 1
            in_cmt = False
            while idx_l < first_anchor_or_code and idx_l <= len(lines):
                st = lines[idx_l - 1].strip()
                if not st:
                    insert_after_line = idx_l
                    idx_l += 1
                elif st.startswith("/*") and "ADDRESS:" not in st:
                    if "*/" not in st:
                        in_cmt = True
                    insert_after_line = idx_l
                    idx_l += 1
                elif in_cmt:
                    if "*/" in st:
                        in_cmt = False
                    insert_after_line = idx_l
                    idx_l += 1
                elif st.startswith("//"):
                    insert_after_line = idx_l
                    idx_l += 1
                else:
                    break

    # Assemble output lines
    out_lines: list[str] = []
    inc_directives = [f'#include "{h}"' for h in added_includes]
    if insert_after_line == 0 and inc_directives:
        out_lines.extend(inc_directives)
    for idx_l, line in enumerate(lines, 1):
        if idx_l in lines_to_delete:
            pass
        elif idx_l in line_replacements:
            out_lines.append(line_replacements[idx_l])
        else:
            out_lines.append(line)
        if idx_l == insert_after_line and inc_directives:
            out_lines.extend(inc_directives)

    # Collapse runs of >= 3 blank lines into at most 2 blank lines
    cleaned: list[str] = []
    blank_run = 0
    for out_line in out_lines:
        if not out_line.strip():
            blank_run += 1
            if blank_run <= 2:
                cleaned.append(out_line)
        else:
            blank_run = 0
            cleaned.append(out_line)
    while cleaned and not cleaned[0].strip():
        cleaned.pop(0)

    new_text = info.newline.join(cleaned) + (
        info.newline if info.raw_text.endswith(("\n", "\r")) else ""
    )
    return new_text, ext_removed, proto_removed, added_includes


def run_consolidation(
    root: Path,
    target_paths: list[Path],
    *,
    apply: bool = False,
    decisions_override: list[Path] | None = None,
) -> dict[str, Any]:
    """Run declaration consolidation on *target_paths* (or all of src/ if empty)."""
    cfg = load_tool_config(Path(__file__).resolve().parent)
    all_targets = load_targets(root, cfg)
    conflicts = load_conflicts(root, cfg.conflicts_file)
    dec_paths = (
        tuple(str(p) for p in decisions_override) if decisions_override else cfg.decisions_files
    )
    decisions = load_decisions(root, dec_paths)

    headers = scan_headers(root, all_targets, cfg.c89_keywords)
    c_files = parse_c_files(root, all_targets, cfg.c89_keywords)
    data_by_target, data_owner_files = load_data_store_globals(root, all_targets)
    record_type_headers = load_record_type_headers(root, cfg.records_file, headers)
    virtual_header_includes: dict[str, set[str]] = defaultdict(set)

    additions = build_module_additions(
        root,
        cfg,
        all_targets,
        headers,
        c_files,
        conflicts,
        decisions,
        data_by_target,
        data_owner_files,
        record_type_headers=record_type_headers,
        extra_includes_out=virtual_header_includes,
    )

    # Build virtual view of headers after planned additions
    virtual_decls: dict[str, dict[str, list[tuple[str, frozenset[str]]]]] = defaultdict(
        lambda: defaultdict(list)
    )
    virtual_types: dict[str, set[str]] = {}
    symbol_candidate_headers: dict[str, list[str]] = defaultdict(list)
    mod_hdr_set = set(cfg.module_headers.values())

    server_mods = {"SERVER", "SERVERDE"}
    all_mod_names = frozenset(t.module for t in all_targets)
    client_mods = frozenset(all_mod_names - server_mods)

    for h_rel, hinfo in headers.items():
        c_decls, vis = header_closure([h_rel], headers)
        for name, name_decls in c_decls.items():
            virtual_decls[h_rel][name].extend(name_decls)
        if h_rel in mod_hdr_set:
            for name in hinfo.decls_by_name:
                if h_rel not in symbol_candidate_headers[name]:
                    symbol_candidate_headers[name].append(h_rel)
        virtual_types[h_rel] = vis

    for h_rel, items in additions.items():
        if h_rel not in virtual_types:
            _, vis_extra = header_closure(
                sorted(virtual_header_includes.get(h_rel, set())), headers
            )
            virtual_types[h_rel] = vis_extra
        elif virtual_header_includes.get(h_rel):
            _, vis_extra = header_closure(sorted(virtual_header_includes[h_rel]), headers)
            virtual_types[h_rel] |= vis_extra
        for name, raw_decl, client_only, _fwds in items:
            tgs = client_mods if (client_only and client_mods) else all_mod_names
            if "(" in raw_decl and "(*" not in raw_decl:
                # parse proto norm_type
                p_open = raw_decl.find("(")
                p_close = _find_matching_paren(raw_decl, p_open)
                before = raw_decl[:p_open].strip()
                split_fn = _split_func_before_paren(before)
                nt = (
                    normalize_proto(
                        split_fn[0],
                        split_fn[1],
                        raw_decl[p_open + 1 : p_close],
                        cfg.c89_keywords,
                    )
                    if split_fn
                    else ""
                )
            else:
                nt = _parse_single_extern_norm_type(raw_decl)
            if nt:
                virtual_decls[h_rel][name].append((nt, tgs))
                if h_rel not in symbol_candidate_headers[name]:
                    symbol_candidate_headers[name].append(h_rel)

    for name in symbol_candidate_headers:
        symbol_candidate_headers[name].sort()

    # Filter target .c files
    selected_c: list[SourceFileInfo] = []
    if not target_paths:
        selected_c = [c_files[k] for k in sorted(c_files)]
    else:
        resolved_targets = [p.resolve() for p in target_paths]
        for k in sorted(c_files):
            abs_p = c_files[k].abs_path.resolve()
            if any(abs_p == tp or abs_p.is_relative_to(tp) for tp in resolved_targets):
                selected_c.append(c_files[k])

    file_changes: list[tuple[SourceFileInfo, str, int, int, list[str]]] = []
    used_new_headers: set[str] = set()
    total_ext_removed = 0
    total_proto_removed = 0

    for info in selected_c:
        if info.rel_to_root in cfg.preserve_order_files:
            continue
        new_text, ext_rem, proto_rem, added_incs = rewrite_c_file(
            info,
            headers,
            virtual_decls,
            virtual_types,
            symbol_candidate_headers,
            conflicts,
            decisions,
            virtual_header_includes=virtual_header_includes,
        )
        if new_text != info.raw_text:
            file_changes.append((info, new_text, ext_rem, proto_rem, added_incs))
            total_ext_removed += ext_rem
            total_proto_removed += proto_rem
            for inc in added_incs:
                used_new_headers.add(inc)
            for inc in info.includes:
                if inc in additions:
                    used_new_headers.add(inc)

    # Decide which headers to write: if target_paths was empty, write all with additions;
    # otherwise write headers referenced by changed files (or existing headers that gained additions used by selected files).
    headers_to_write: list[tuple[str, str]] = []
    src_dir = root / "src"
    for h_rel, items in sorted(additions.items()):
        # Also write if any selected .c file is inside that module and already includes h_rel
        if (
            target_paths
            and h_rel not in used_new_headers
            and not any(h_rel in info.includes for info in selected_c)
        ):
            continue
        new_h_text = render_updated_header(
            src_dir,
            h_rel,
            headers.get(h_rel),
            items,
            extra_includes=virtual_header_includes.get(h_rel),
        )
        old_h_text = (
            headers[h_rel].abs_path.read_text(encoding="latin-1") if h_rel in headers else ""
        )
        if new_h_text != old_h_text:
            headers_to_write.append((h_rel, new_h_text))

    if apply:
        for h_rel, content in headers_to_write:
            out_h = src_dir / h_rel
            out_h.parent.mkdir(parents=True, exist_ok=True)
            out_h.write_bytes(content.encode("latin-1"))
        for info, new_text, _, _, _ in file_changes:
            info.abs_path.write_bytes(new_text.encode("latin-1"))

    return {
        "headers_changed": [h for h, _ in headers_to_write],
        "files_changed": len(file_changes),
        "externs_removed": total_ext_removed,
        "protos_removed": total_proto_removed,
        "file_details": [
            {
                "file": info.rel_to_root,
                "externs_removed": ext_rem,
                "protos_removed": proto_rem,
                "added_includes": added_incs,
            }
            for info, _, ext_rem, proto_rem, added_incs in file_changes
        ],
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Consolidate duplicate externs and prototypes into module headers."
    )
    parser.add_argument("paths", nargs="*", help="Files or directories under src/ to rewrite")
    parser.add_argument("--apply", action="store_true", help="Write changes to disk")
    parser.add_argument(
        "--check",
        action="store_true",
        help="Exit with code 1 if any changes would be made",
    )
    parser.add_argument(
        "--decisions",
        action="append",
        default=None,
        help="Replace the configured decisions.tsv path(s); repeat for several files",
    )
    args = parser.parse_args(argv)

    target_paths = [Path(p) for p in args.paths]
    start = target_paths[0] if target_paths else None
    root = find_project_root(start)
    dec_paths = [Path(p) for p in args.decisions] if args.decisions else None
    report = run_consolidation(root, target_paths, apply=args.apply, decisions_override=dec_paths)

    mode = "APPLIED" if args.apply else "DRY-RUN"
    print(
        f"[{mode}] headers={len(report['headers_changed'])}, "
        f"files={report['files_changed']}, "
        f"externs_removed={report['externs_removed']}, "
        f"protos_removed={report['protos_removed']}"
    )
    for h in report["headers_changed"]:
        print(f"  header: src/{h}")
    for fd in report["file_details"][:30]:
        print(
            f"  file: {fd['file']} (-{fd['externs_removed']} ext, "
            f"-{fd['protos_removed']} proto, +inc={fd['added_includes']})"
        )
    if len(report["file_details"]) > 30:
        print(f"  ... and {len(report['file_details']) - 30} more files")

    if args.check and (report["headers_changed"] or report["files_changed"]):
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

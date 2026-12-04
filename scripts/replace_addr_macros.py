"""Replace edition `#define NAME 0x<address>` macros with named globals and remove empty edition #if blocks.

Handles both `ADDR_<GOLDTL hex>` macros and arbitrary edition address macros
(e.g. `ANGRIFF_VA_774800`, `CANNON_FLT_662CF8`, `ACTIVE_METHOD_COUNT` chained via `VA_*`).

Usage:
    uv run --frozen python scripts/replace_addr_macros.py [--apply] [--unnamed-out PATH] [PATHS...]

Without --apply, reports what would change and writes nothing.
Configuration lives in scripts/replace_addr_macros.toml next to this script.
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
import subprocess
import sys
import time
import tomllib
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

GENERATED_NAME_RE = re.compile(
    r"^(g|DAT|dword|byte|word|flt|dbl|unk|off|ptr|data|str|s)_[0-9a-fA-F]{5,8}\b|_[0-9a-fA-F]{6,8}$"
)
ADDR_NAME_RE = re.compile(r"^ADDR_([0-9A-Fa-f]+)$")
DEFINE_ANY_RE = re.compile(r"^[ \t]*#\s*define\s+([A-Za-z_]\w*)(?:\s|\(|$)")
DEFINE_HEX_RE = re.compile(
    r"^([ \t]*#\s*define\s+([A-Za-z_]\w*)\s+(\()?0x([0-9A-Fa-f]{6,8})(?(3)\))"
    r"[ \t]*(?:/\*.*?\*/[ \t]*|//[^\r\n]*)?)(\r?\n?)$"
)
DEFINE_ALIAS_RE = re.compile(
    r"^([ \t]*#\s*define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)"
    r"[ \t]*(?:/\*.*?\*/[ \t]*|//[^\r\n]*)?)(\r?\n?)$"
)
UNDEF_RE = re.compile(r"^[ \t]*#\s*undef\s+([A-Za-z_]\w*)\b[^\r\n]*\r?\n?$")
INCLUDE_QUOTED_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)

# Lexer for skipping C comments and string/char literals while rewriting code
C_SKIP_RE = re.compile(
    r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
    re.S,
)

# Patterns anchored immediately before a macro use
DEREF_CAST_RE = re.compile(
    r"\*\s*\(\s*([^()]+?)\s*\*\s*\)\s*(?:\(\s*)?$"
)
PTR_CAST_RE = re.compile(
    r"\(\s*([^()]+?)\s*\*\s*\)\s*(?:\(\s*(?:\(\s*int\s*\)\s*)?)?$"
)
FUNC_PTR_CAST_RE = re.compile(
    r"\(\s*[^()]+\(\s*(?:__(?:stdcall|cdecl)\s*)?\*\*\s*\)\s*\([^()]*\)\s*\)\s*$"
)

PRIMITIVE_TYPE_WORDS = frozenset(
    {
        "void",
        "char",
        "short",
        "int",
        "long",
        "float",
        "double",
        "signed",
        "unsigned",
        "const",
        "volatile",
    }
)

KNOWN_EDITION_MACROS = frozenset(
    {"REBREW_GOLD", "REBREW_GOLDDE", "REBREW_SERVER", "REBREW_SERVERDE"}
)
EDITION_ENVS: dict[str, frozenset[str]] = {
    "GOLDTL": frozenset(),
    "GOLD": frozenset({"REBREW_GOLD"}),
    "GOLDDE": frozenset({"REBREW_GOLDDE"}),
    "SERVER": frozenset({"REBREW_SERVER"}),
}
CLIENT_IMAGE_MIN_VA = 0x400000
CLIENT_IMAGE_MAX_VA = 0x1600000


@dataclass(frozen=True)
class DataRow:
    module: str
    va: int
    size: int
    name: str
    c_type: str | None
    storage_kind: str | None = None


@dataclass(frozen=True)
class DeclInfo:
    name: str
    decl_line: str
    kind: str  # "scalar", "char_array", "typed_array"
    base_type: str  # normalized C type (for scalar: type without const/volatile; for array: element type)
    is_const: bool
    is_volatile: bool
    elem_is_byte: bool  # True if array of char / signed char / unsigned char
    header: str | None = None


@dataclass
class IfBlock:
    start_line: int
    end_line: int
    depth: int
    has_deleted_define: bool = False
    branches: list[tuple[int, str]] = field(default_factory=list)


@dataclass(frozen=True)
class DefineSite:
    line_idx: int
    macro: str
    kind: str  # "hex" or "alias"
    value_va: int | None
    alias_target: str | None
    active_editions: frozenset[str]  # subset of {"GOLDTL", "GOLD", "GOLDDE", "SERVER"}
    unsupported_guard: bool
    in_edition_if: bool
    block: IfBlock | None
    enclosing_depth: int


@dataclass
class Disagreement:
    rel_path: str
    macro: str
    global_name: str
    offset: int
    details: str


@dataclass
class FileRewriteResult:
    rel_path: str
    changed: bool
    replaced_macros: list[str]
    uses_replaced: int
    blocks_removed: int
    disagreements: list[Disagreement]
    new_text: str


@dataclass
class UnnamedEntry:
    macro: str
    goldtl_va: int
    gold_vals: Counter[int] = field(default_factory=Counter)
    goldde_vals: Counter[int] = field(default_factory=Counter)
    goldtl_vals: Counter[int] = field(default_factory=Counter)
    uses: int = 0
    files: set[str] = field(default_factory=set)
    data_status: str = "no_row"


@dataclass
class TypeMismatchEntry:
    name: str
    declared_type: str
    access_types: Counter[str] = field(default_factory=Counter)
    files: set[str] = field(default_factory=set)


def find_project_root(start: Path | None = None) -> Path:
    candidates = [start] if start is not None else [Path(__file__).resolve(), Path.cwd()]
    for base in candidates:
        cur = base if base.is_dir() else base.parent
        for p in (cur, *cur.parents):
            if (p / "rebrew-project.toml").exists():
                return p
    raise FileNotFoundError("Could not locate rebrew-project.toml in parent directories")


def is_real_name(name: str | None) -> bool:
    if not name:
        return False
    return GENERATED_NAME_RE.search(name) is None


def normalize_c_type(raw: str) -> str:
    """Normalize whitespace and pointer spacing in a C type string."""
    s = re.sub(r"\s+", " ", raw.strip())
    s = re.sub(r"\s*\*\s*", "*", s)
    s = s.replace("*", " *")
    s = re.sub(r"\s+", " ", s).strip()
    return s


def strip_qualifiers(norm_type: str) -> tuple[str, bool, bool]:
    """Strip top-level const/volatile qualifiers from a normalized type string."""
    is_const = False
    is_volatile = False
    tokens = norm_type.split()
    kept: list[str] = []
    # Only strip qualifiers before any '*' (pointer target qualifiers matter)
    seen_star = False
    for tok in tokens:
        if "*" in tok:
            seen_star = True
        if not seen_star and tok == "const":
            is_const = True
            continue
        if not seen_star and tok == "volatile":
            is_volatile = True
            continue
        kept.append(tok)
    return normalize_c_type(" ".join(kept)), is_const, is_volatile


def parse_extern_decl(decl_line: str, name: str, header: str | None = None) -> DeclInfo:
    """Parse an extern declaration line for `name` into a DeclInfo."""
    clean = " ".join(COMMENT_RE.sub(" ", decl_line).split())
    clean = re.sub(r"^extern\s+", "", clean).rstrip(";").strip()

    # Function pointer declaration, e.g. int (__stdcall *imp_timeGetTime)(void)
    if re.search(r"\(\s*(?:__(?:stdcall|cdecl)\s*)?\*\s*" + re.escape(name) + r"\s*\)", clean):
        return DeclInfo(
            name=name,
            decl_line=f"extern {clean};",
            kind="scalar",
            base_type="__func_ptr__",
            is_const=False,
            is_volatile=False,
            elem_is_byte=False,
            header=header,
        )

    # Match `<type> <name>[<dims>]` (handling multi-declarator lists by isolating the declarator)
    m = re.search(
        r"^(?P<prefix>.*?)\b" + re.escape(name) + r"\b\s*(?P<arr>(?:\[[^\]]*\])*)\s*(?:,|$)",
        clean,
    )
    if not m:
        return DeclInfo(
            name=name,
            decl_line=f"extern char {name}[];",
            kind="char_array",
            base_type="char",
            is_const=False,
            is_volatile=False,
            elem_is_byte=True,
            header=header,
        )

    prefix = m.group("prefix").strip()
    if "," in prefix:
        parts = prefix.split(",")
        first_part = parts[0].strip()
        base_spec = re.sub(r"[\*\s]*[A-Za-z_]\w*(?:\[[^\]]*\])*$", "", first_part).strip()
        own_ptrs = parts[-1].strip()
        prefix = f"{base_spec} {own_ptrs}".strip()

    arr = m.group("arr").strip()
    norm_prefix = normalize_c_type(prefix)
    unqual, is_const, is_volatile = strip_qualifiers(norm_prefix)

    if arr:
        decl_text = f"extern {norm_prefix} {name}{arr};"
        decl_text = decl_text.replace(" * ", "* ")
        if unqual == "char" and not is_const and arr.count("[") == 1:
            return DeclInfo(
                name=name,
                decl_line=decl_text,
                kind="char_array",
                base_type="char",
                is_const=False,
                is_volatile=is_volatile,
                elem_is_byte=True,
                header=header,
            )
        elem_is_byte = (
            unqual in ("char", "signed char", "unsigned char") and arr.count("[") == 1
        )
        return DeclInfo(
            name=name,
            decl_line=decl_text,
            kind="typed_array",
            base_type=unqual,
            is_const=is_const,
            is_volatile=is_volatile,
            elem_is_byte=elem_is_byte,
            header=header,
        )

    decl_text = f"extern {norm_prefix} {name};"
    decl_text = decl_text.replace(" * ", "* ")
    return DeclInfo(
        name=name,
        decl_line=decl_text,
        kind="scalar",
        base_type=unqual,
        is_const=is_const,
        is_volatile=is_volatile,
        elem_is_byte=False,
        header=header,
    )


def decl_uses_only_primitive_types(decl_info: DeclInfo) -> bool:
    if decl_info.base_type == "__func_ptr__":
        return True
    words = [w for w in re.split(r"[\s\*]+", decl_info.base_type) if w]
    return bool(words) and all(w in PRIMITIVE_TYPE_WORDS for w in words)


def load_data_store(
    root: Path,
) -> tuple[list[DataRow], dict[str, dict[str, int]]]:
    """Load rebrew-data.toml (and rebrew-data.d/*.toml) without SQLite side effects."""
    raw_items: dict[str, Any] = {}
    main_toml = root / "rebrew-data.toml"
    if main_toml.exists():
        raw_items.update(tomllib.loads(main_toml.read_text(encoding="utf-8")))
    frag_dir = root / "rebrew-data.d"
    if frag_dir.is_dir():
        for frag in sorted(frag_dir.glob("*.toml")):
            raw_items.update(tomllib.loads(frag.read_text(encoding="utf-8")))

    goldtl_rows: list[DataRow] = []
    module_addrs: dict[str, dict[str, int]] = defaultdict(dict)

    for key, row in raw_items.items():
        if not isinstance(row, dict) or ".0x" not in key:
            continue
        mod, hex_va = key.split(".0x", 1)
        try:
            va = int(hex_va, 16)
        except ValueError:
            continue
        name = row.get("name") or ""
        size = int(row.get("size") or 0)
        c_type = row.get("type")
        storage_kind = row.get("storage_kind")
        if mod == "GOLDTL":
            goldtl_rows.append(
                DataRow(
                    module=mod,
                    va=va,
                    size=size,
                    name=name,
                    c_type=c_type,
                    storage_kind=str(storage_kind) if storage_kind is not None else None,
                )
            )
        if name and (mod not in module_addrs[name] or va < module_addrs[name][mod]):
            module_addrs[name][mod] = va

    goldtl_rows.sort(key=lambda r: r.va)
    return goldtl_rows, module_addrs


def load_tool_config(config_path: Path) -> dict[str, dict[str, str]]:
    """Load declaration metadata from scripts/replace_addr_macros.toml if present.

    Per-edition addresses are NEVER read from config: rebrew-data.toml is the sole
    authority for verifying and deleting edition #define blocks.
    """
    if not config_path.exists():
        return {}
    raw = tomllib.loads(config_path.read_text(encoding="utf-8"))
    decls: dict[str, dict[str, str]] = {}
    for name, entry in raw.get("declarations", {}).items():
        if isinstance(entry, dict):
            decls[name] = {str(k): str(v) for k, v in entry.items()}
    return decls


def scan_header_declarations(src_dir: Path) -> dict[str, list[DeclInfo]]:
    """Scan all .h files under src/ for extern variable declarations."""
    found: dict[str, list[DeclInfo]] = defaultdict(list)
    extern_re = re.compile(r"^\s*(extern\s+[^;{}()]+;)", re.M)
    for h_path in sorted(src_dir.rglob("*.h")):
        rel = h_path.relative_to(src_dir).as_posix()
        text = COMMENT_RE.sub(" ", h_path.read_text(encoding="latin-1"))
        for m in extern_re.finditer(text):
            line = " ".join(m.group(1).split())
            body = re.sub(r"^extern\s+", "", line).rstrip(";").strip()
            for part in body.split(","):
                nm = re.search(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*$", part.strip())
                if nm:
                    vname = nm.group(1)
                    if vname not in PRIMITIVE_TYPE_WORDS:
                        found[vname].append(parse_extern_decl(line, vname, header=rel))
    return found


def lookup_goldtl_owner(
    goldtl_rows: list[DataRow], starts: list[int], va: int
) -> tuple[DataRow, int] | None:
    idx = bisect.bisect_right(starts, va) - 1
    if idx < 0:
        return None
    row = goldtl_rows[idx]
    extent = max(row.size, 1)
    if va < row.va + extent:
        return (row, va - row.va)
    return None


# --- Preprocessor condition evaluator (recursive-descent boolean parser) ---

_PP_TOK_RE = re.compile(r"\s*(?:(&&|\|\||!|\(|\))|([A-Za-z_]\w*)|([01]))")


def _eval_bool_tokens(tokens: list[str]) -> bool | None:
    pos = 0

    def parse_or() -> bool | None:
        nonlocal pos
        left = parse_and()
        if left is None:
            return None
        while pos < len(tokens) and tokens[pos] == "||":
            pos += 1
            right = parse_and()
            if right is None:
                return None
            left = left or right
        return left

    def parse_and() -> bool | None:
        nonlocal pos
        left = parse_unary()
        if left is None:
            return None
        while pos < len(tokens) and tokens[pos] == "&&":
            pos += 1
            right = parse_unary()
            if right is None:
                return None
            left = left and right
        return left

    def parse_unary() -> bool | None:
        nonlocal pos
        if pos < len(tokens) and tokens[pos] == "!":
            pos += 1
            val = parse_unary()
            return None if val is None else (not val)
        return parse_primary()

    def parse_primary() -> bool | None:
        nonlocal pos
        if pos >= len(tokens):
            return None
        tok = tokens[pos]
        if tok == "(":
            pos += 1
            val = parse_or()
            if val is None or pos >= len(tokens) or tokens[pos] != ")":
                return None
            pos += 1
            return val
        if tok in ("1", "True"):
            pos += 1
            return True
        if tok in ("0", "False"):
            pos += 1
            return False
        return None

    res = parse_or()
    if res is None or pos != len(tokens):
        return None
    return res


def eval_pp_cond(cond: str, defines: frozenset[str]) -> bool | None:
    """Evaluate a preprocessor `#if/#elif/#ifdef/#ifndef` directive for known edition macros.

    Returns None if the condition references any unknown macro or unsupported operator.
    """
    s = COMMENT_RE.sub(" ", cond).strip()
    if s.startswith("#ifdef"):
        ident = s[6:].strip()
        if ident in KNOWN_EDITION_MACROS:
            return ident in defines
        return None
    if s.startswith("#ifndef"):
        ident = s[7:].strip()
        if ident in KNOWN_EDITION_MACROS:
            return ident not in defines
        return None
    if s.startswith("#elif"):
        expr = s[5:].strip()
    elif s.startswith("#if"):
        expr = s[3:].strip()
    else:
        return None

    # Substitute `defined(NAME)` and `defined NAME`
    unknown_found = False

    def _sub_defined(m: re.Match[str]) -> str:
        nonlocal unknown_found
        ident = m.group(1) or m.group(2)
        if ident not in KNOWN_EDITION_MACROS:
            unknown_found = True
            return "0"
        return "1" if ident in defines else "0"

    expr_sub = re.sub(
        r"\bdefined\s*\(\s*([A-Za-z_]\w*)\s*\)|\bdefined\s+([A-Za-z_]\w*)\b",
        _sub_defined,
        expr,
    )
    if unknown_found:
        return None

    # Tokenize strictly
    tokens: list[str] = []
    idx = 0
    while idx < len(expr_sub):
        if expr_sub[idx].isspace():
            idx += 1
            continue
        m = _PP_TOK_RE.match(expr_sub, idx)
        if not m or m.end() == idx:
            return None
        if m.group(1):
            tokens.append(m.group(1))
        elif m.group(3):
            tokens.append(m.group(3))
        else:
            # Bare identifier outside defined(...) -> unsupported
            return None
        idx = m.end()

    return _eval_bool_tokens(tokens)


def cond_mentions_edition_macro(cond: str) -> bool:
    return any(em in cond for em in KNOWN_EDITION_MACROS)


def parse_define_sites(
    lines: list[str],
) -> tuple[list[DefineSite], list[IfBlock], set[str], set[str], dict[str, list[int]]]:
    """Parse all `#if` blocks, bare-hex/alias `#define` sites, non-bare defines, macro refs, and `#undef` lines."""
    sites: list[DefineSite] = []
    all_blocks: list[IfBlock] = []
    other_defined_macros: set[str] = set()
    referenced_by_other_define: set[str] = set()
    undef_lines: dict[str, list[int]] = defaultdict(list)

    # Track per-edition preprocessor activation stacks:
    # For each open #if block: (IfBlock, has_edition_cond, per_ed_state, unsupported_flag)
    # where per_ed_state[ed] = [parent_active, any_branch_taken, cur_branch_active]
    stack: list[tuple[IfBlock, bool, dict[str, list[bool]], bool]] = []
    in_other_define_cont = False

    for idx, line in enumerate(lines):
        if in_other_define_cont:
            rhs_clean = COMMENT_RE.sub(" ", line)
            referenced_by_other_define.update(re.findall(r"\b[A-Za-z_]\w*\b", rhs_clean))
            in_other_define_cont = line.rstrip("\r\n").endswith("\\")
            continue

        s = line.strip()
        if s.startswith("#if"):
            cond = COMMENT_RE.sub(" ", s).strip()
            blk = IfBlock(start_line=idx, end_line=idx, depth=len(stack))
            blk.branches.append((idx, cond))
            all_blocks.append(blk)

            per_ed: dict[str, list[bool]] = {}
            unsup = stack[-1][3] if stack else False
            has_ed = cond_mentions_edition_macro(cond)
            for ed, defs in EDITION_ENVS.items():
                parent = stack[-1][2][ed][2] if stack else True
                val = eval_pp_cond(cond, defs)
                if val is None:
                    unsup = True
                    c = False
                else:
                    c = val
                per_ed[ed] = [parent, parent and c, parent and c]
            stack.append((blk, has_ed, per_ed, unsup))
        elif s.startswith("#elif"):
            if stack:
                blk, prev_has_ed, per_ed, prev_unsup = stack[-1]
                cond = COMMENT_RE.sub(" ", s).strip()
                blk.branches.append((idx, cond))
                has_ed = prev_has_ed or cond_mentions_edition_macro(cond)
                parent_unsup = stack[-2][3] if len(stack) >= 2 else False
                unsup = prev_unsup or parent_unsup
                new_per_ed: dict[str, list[bool]] = {}
                for ed, defs in EDITION_ENVS.items():
                    parent, taken, _ = per_ed[ed]
                    val = eval_pp_cond(cond, defs)
                    if val is None:
                        unsup = True
                        c = False
                    else:
                        c = val
                    cur = parent and (not taken) and c
                    new_per_ed[ed] = [parent, taken or cur, cur]
                stack[-1] = (blk, has_ed, new_per_ed, unsup)
        elif s.startswith("#else"):
            if stack:
                blk, has_ed, per_ed, unsup = stack[-1]
                blk.branches.append((idx, "#else"))
                new_per_ed = {}
                for ed in EDITION_ENVS:
                    parent, taken, _ = per_ed[ed]
                    cur = parent and (not taken)
                    new_per_ed[ed] = [parent, True, cur]
                stack[-1] = (blk, has_ed, new_per_ed, unsup)
        elif s.startswith("#endif"):
            if stack:
                blk, _, _, _ = stack.pop()
                blk.end_line = idx
        else:
            um = UNDEF_RE.match(line)
            if um:
                undef_lines[um.group(1)].append(idx)
                continue

            dm_hex = DEFINE_HEX_RE.match(line)
            dm_alias = DEFINE_ALIAS_RE.match(line) if dm_hex is None else None
            if dm_hex or (dm_alias and dm_alias.group(2) != dm_alias.group(3)):
                if stack:
                    active_eds = frozenset(
                        ed for ed in EDITION_ENVS if stack[-1][2][ed][2]
                    )
                    unsup = stack[-1][3]
                    in_ed_if = any(item[1] for item in stack)
                    top_block = stack[-1][0]
                    owner_block: IfBlock | None = top_block
                    enclosing_depth = top_block.depth
                else:
                    active_eds = frozenset(EDITION_ENVS.keys())
                    unsup = False
                    in_ed_if = False
                    owner_block = None
                    enclosing_depth = 0

                if dm_hex:
                    sites.append(
                        DefineSite(
                            line_idx=idx,
                            macro=dm_hex.group(2),
                            kind="hex",
                            value_va=int(dm_hex.group(4), 16),
                            alias_target=None,
                            active_editions=active_eds,
                            unsupported_guard=unsup,
                            in_edition_if=in_ed_if,
                            block=owner_block,
                            enclosing_depth=enclosing_depth,
                        )
                    )
                elif dm_alias:
                    sites.append(
                        DefineSite(
                            line_idx=idx,
                            macro=dm_alias.group(2),
                            kind="alias",
                            value_va=None,
                            alias_target=dm_alias.group(3),
                            active_editions=active_eds,
                            unsupported_guard=unsup,
                            in_edition_if=in_ed_if,
                            block=owner_block,
                            enclosing_depth=enclosing_depth,
                        )
                    )
            else:
                any_m = DEFINE_ANY_RE.match(line)
                if any_m:
                    other_defined_macros.add(any_m.group(1))
                    rhs = COMMENT_RE.sub(" ", line[any_m.end() :])
                    referenced_by_other_define.update(re.findall(r"\b[A-Za-z_]\w*\b", rhs))
                    in_other_define_cont = line.rstrip("\r\n").endswith("\\")

    return sites, all_blocks, other_defined_macros, referenced_by_other_define, undef_lines


def compute_brace_depths(lines: list[str]) -> list[int]:
    """Compute C brace nesting depth at the start of each line, ignoring comments/strings/directives."""
    depths: list[int] = []
    depth = 0
    in_block_comment = False
    # Save/restore brace depth across #if / #elif / #else / #endif to avoid split-brace drift
    pp_stack: list[tuple[int, int]] = []  # (entry_depth, max_branch_exit_depth)

    for line in lines:
        depths.append(depth)
        s = line.strip()
        if not in_block_comment and s.startswith("#"):
            if s.startswith("#if"):
                pp_stack.append((depth, depth))
            elif s.startswith("#elif") or s.startswith("#else"):
                if pp_stack:
                    entry_d, exit_d = pp_stack[-1]
                    pp_stack[-1] = (entry_d, max(exit_d, depth))
                    depth = entry_d
            elif s.startswith("#endif") and pp_stack:
                _, exit_d = pp_stack.pop()
                depth = max(exit_d, depth)
            continue

        i = 0
        n = len(line)
        in_str = False
        in_chr = False
        while i < n:
            ch = line[i]
            nxt = line[i + 1] if i + 1 < n else ""
            if in_block_comment:
                if ch == "*" and nxt == "/":
                    in_block_comment = False
                    i += 2
                    continue
                i += 1
                continue
            if in_str:
                if ch == "\\":
                    i += 2
                    continue
                if ch == '"':
                    in_str = False
                i += 1
                continue
            if in_chr:
                if ch == "\\":
                    i += 2
                    continue
                if ch == "'":
                    in_chr = False
                i += 1
                continue
            if ch == "/" and nxt == "*":
                in_block_comment = True
                i += 2
                continue
            if ch == "/" and nxt == "/":
                break
            if ch == '"':
                in_str = True
                i += 1
                continue
            if ch == "'":
                in_chr = True
                i += 1
                continue
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth = max(0, depth - 1)
            i += 1

    return depths


def resolve_include_path(src_root: Path, file_path: Path, inc: str) -> Path:
    for base in (file_path.parent, src_root / "Develop", src_root):
        cand = (base / inc).resolve()
        if cand.exists():
            return cand
    return (file_path.parent / inc).resolve()


def collect_unconditional_decls(
    src_root: Path,
    file_path: Path,
    lines: list[str],
    target_line: int,
    brace_depths: list[int],
) -> dict[str, DeclInfo]:
    """Collect file-scope extern declarations visible unconditionally (or in the same enclosing #if) before target_line."""
    decls: dict[str, DeclInfo] = {}
    seen_headers: set[Path] = set()

    def scan_header(h_path: Path) -> None:
        if h_path in seen_headers or not h_path.exists():
            return
        seen_headers.add(h_path)
        text = COMMENT_RE.sub(" ", h_path.read_text(encoding="latin-1"))
        for inc in INCLUDE_QUOTED_RE.findall(text):
            scan_header(resolve_include_path(src_root, h_path, inc))
        for m in re.finditer(r"^\s*(extern\s+[^;{}]+;)", text, re.M):
            stmt = " ".join(m.group(1).split())
            body = re.sub(r"^extern\s+", "", stmt).rstrip(";").strip()
            for part in body.split(","):
                nm = re.search(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*$", part.strip())
                if nm and nm.group(1) not in PRIMITIVE_TYPE_WORDS:
                    vname = nm.group(1)
                    decls[vname] = parse_extern_decl(stmt, vname)

    ancestors: list[tuple[int, int]] = []
    stack: list[list[int]] = []
    for idx, line in enumerate(lines):
        if idx == target_line:
            ancestors = [(b[0], b[1]) for b in stack]
            break
        s = line.strip()
        if s.startswith("#if"):
            stack.append([idx, idx])
        elif s.startswith("#elif") or s.startswith("#else"):
            if stack:
                stack[-1][1] = idx
        elif s.startswith("#endif") and stack:
            stack.pop()

    active_ancestor_branches = {b_start for _, b_start in ancestors}

    stack2: list[int] = []
    for idx, line in enumerate(lines):
        if idx >= target_line:
            break
        s = line.strip()
        if s.startswith("#if"):
            stack2.append(idx)
            continue
        if s.startswith("#elif") or s.startswith("#else"):
            if stack2:
                stack2[-1] = idx
            continue
        if s.startswith("#endif"):
            if stack2:
                stack2.pop()
            continue
        if not all(b in active_ancestor_branches for b in stack2):
            continue
        if idx < len(brace_depths) and brace_depths[idx] > 0:
            continue
        inc_m = INCLUDE_QUOTED_RE.match(line)
        if inc_m:
            scan_header(resolve_include_path(src_root, file_path, inc_m.group(1)))
            continue
        clean = COMMENT_RE.sub(" ", line).strip()
        if clean.startswith("extern ") and ";" in clean:
            for stmt in clean.split(";"):
                stmt = stmt.strip()
                if not stmt.startswith("extern "):
                    continue
                full_stmt = stmt + ";"
                fp = re.search(r"\(\s*(?:__(?:stdcall|cdecl)\s*)?\*\s*([A-Za-z_]\w*)\s*\)", stmt)
                if fp:
                    decls[fp.group(1)] = parse_extern_decl(full_stmt, fp.group(1))
                    continue
                if "(" in stmt:
                    continue
                body = re.sub(r"^extern\s+", "", stmt).strip()
                for part in body.split(","):
                    nm = re.search(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*$", part.strip())
                    if nm and nm.group(1) not in PRIMITIVE_TYPE_WORDS:
                        decls[nm.group(1)] = parse_extern_decl(full_stmt, nm.group(1))

    return decls


def choose_declaration(
    name: str,
    row: DataRow,
    existing_in_tu: dict[str, DeclInfo],
    header_decls: dict[str, list[DeclInfo]],
    config_decls: dict[str, dict[str, str]],
) -> tuple[DeclInfo, bool]:
    """Return (DeclInfo, needs_insert).

    If already declared in scope, respects the TU's declaration and sets needs_insert=False.
    Otherwise chooses from config_decls -> unique primitive header decl -> rebrew-data.toml -> char[].
    """
    if name in existing_in_tu:
        return existing_in_tu[name], False

    if name in config_decls:
        cfg = config_decls[name]
        decl_line = cfg["decl"]
        return parse_extern_decl(decl_line, name, header=cfg.get("header")), True

    h_list = header_decls.get(name, [])
    if h_list:
        prim = [d for d in h_list if decl_uses_only_primitive_types(d)]
        if prim:
            for d in prim:
                if d.header and d.header.endswith("game_data.h"):
                    return d, True
            return prim[0], True

    if row.c_type:
        cand = parse_extern_decl(f"extern {row.c_type} {name};", name)
        arr_m = re.match(r"^(.+?)\s*(\[[^\]]*\])$", row.c_type.strip())
        if arr_m:
            cand = parse_extern_decl(
                f"extern {arr_m.group(1).strip()} {name}{arr_m.group(2)};", name
            )
        if decl_uses_only_primitive_types(cand):
            return cand, True

    return parse_extern_decl(f"extern char {name}[];", name), True


def _is_inside_ptr_cast_parens(code: str, token_start: int) -> bool:
    """Check if `token_start` sits inside `(<T>*) ( ... MACRO ... )` where byte pointer arithmetic is safe."""
    depth = 0
    i = token_start - 1
    while i >= 0:
        ch = code[i]
        if ch == ")":
            depth += 1
        elif ch == "(":
            if depth == 0:
                prefix = code[:i].rstrip()
                return bool(DEREF_CAST_RE.search(prefix) or PTR_CAST_RE.search(prefix))
            depth -= 1
        elif ch in ";{}":
            return False
        i -= 1
    return False


def rewrite_code_segment(
    segment: str,
    replacements: dict[str, tuple[str, int, DeclInfo]],
    token_re: re.Pattern[str],
) -> tuple[str, int]:
    """Rewrite all replaced macro tokens in a non-comment, non-string C code segment."""
    matches = list(token_re.finditer(segment))
    if not matches:
        return segment, 0

    out = segment
    total_uses = 0
    for m in reversed(matches):
        macro = m.group(0)
        name, offset, decl = replacements[macro]
        start, end = m.start(), m.end()
        left = out[:start]
        right = out[end:]

        if offset == 0:
            rep_start, rep_end, rep_text = _rewrite_exact_site(
                left, right, start, end, name, decl
            )
        else:
            rep_start, rep_end, rep_text = _rewrite_interior_site(
                left, right, start, end, name, offset, decl
            )

        out = out[:rep_start] + rep_text + out[rep_end:]
        total_uses += 1

    return out, total_uses


def _rewrite_exact_site(
    left: str,
    right: str,
    start: int,
    end: int,
    name: str,
    decl: DeclInfo,
) -> tuple[int, int, str]:
    """Compute replacement span and text for an exact-address (offset == 0) macro use."""
    right_stripped = right.lstrip()
    followed_by_arith = bool(re.match(r"^[+\-*/%&|^<>]|^==|^!=|^\[", right_stripped))

    # 1. Check `*(<T> *) MACRO` or `*(<T> *) (MACRO)`
    dm = DEREF_CAST_RE.search(left)
    if dm:
        raw_t = dm.group(1)
        has_open_paren = dm.group(0).rstrip().endswith("(")
        if has_open_paren:
            cm = re.match(r"^\s*\)", right)
            if cm:
                cast_t = normalize_c_type(raw_t)
                if decl.kind == "scalar" and cast_t == decl.base_type:
                    return dm.start(), end + cm.end(), name
                if decl.kind == "char_array":
                    return start, end, name
                if decl.kind == "typed_array":
                    return start, end, name
                return start, end, f"&{name}"
            if decl.kind == "char_array" or (decl.kind == "typed_array" and decl.elem_is_byte):
                return start, end, name
            if decl.kind == "typed_array":
                return start, end, f"(char*) {name}"
            return start, end, f"(char*) &{name}"
        else:
            cast_t = normalize_c_type(raw_t)
            if decl.kind == "scalar":
                if cast_t == decl.base_type:
                    return dm.start(), end, name
                return start, end, f"&{name}"
            if decl.kind == "char_array":
                if cast_t == "char":
                    return dm.start(), end, f"{name}[0]"
                return start, end, name
            if cast_t == decl.base_type and not decl.is_const:
                return dm.start(), end, f"{name}[0]"
            return start, end, name

    # 2. Check function-pointer cast `(*(int (__stdcall **)(void)) MACRO)`
    if FUNC_PTR_CAST_RE.search(left):
        addr_expr = name if decl.kind != "scalar" else f"&{name}"
        return start, end, addr_expr

    # 3. Check `(<T> *) MACRO`, `(<T> *) (MACRO)`, `(<T> *) ((int) MACRO)`
    pm = PTR_CAST_RE.search(left)
    if pm:
        raw_t = pm.group(1)
        cast_t = normalize_c_type(raw_t)
        matched_tail = pm.group(0)
        after_cast = matched_tail[matched_tail.index(")") + 1 :]
        open_parens = after_cast.count("(") - after_cast.count(")")
        if open_parens > 0:
            close_pat = r"^\s*" + r"\)\s*" * open_parens
            cm = re.match(close_pat, right)
            if cm:
                close_end = end + len(cm.group(0).rstrip())
                if decl.kind == "char_array" and cast_t == "char":
                    return pm.start(), close_end, name
                if decl.kind == "typed_array" and cast_t == decl.base_type and not decl.is_const:
                    return pm.start(), close_end, name
                if decl.kind == "scalar" and cast_t == decl.base_type and not decl.is_const:
                    return pm.start(), close_end, f"&{name}"
                addr_expr = name if decl.kind != "scalar" else f"&{name}"
                return pm.start(), close_end, f"({raw_t.strip()}*) {addr_expr}"
            if decl.kind == "char_array" or (decl.kind == "typed_array" and decl.elem_is_byte):
                return start, end, name
            if decl.kind == "typed_array":
                return start, end, f"(char*) {name}"
            return start, end, f"(char*) &{name}"
        else:
            if decl.kind == "char_array" and cast_t == "char":
                return pm.start(), end, name
            if decl.kind == "typed_array" and cast_t == decl.base_type and not decl.is_const:
                return pm.start(), end, name
            if decl.kind == "scalar" and cast_t == decl.base_type and not decl.is_const and not followed_by_arith:
                return pm.start(), end, f"&{name}"
            addr_expr = name if decl.kind != "scalar" else f"&{name}"
            return start, end, addr_expr

    # 4. Inside enclosing `(<T> *) (... + MACRO)` or `*(<T> *) (... + MACRO)`
    if _is_inside_ptr_cast_parens(left, start):
        if decl.kind == "char_array" or (decl.kind == "typed_array" and decl.elem_is_byte):
            return start, end, name
        if decl.kind == "typed_array":
            return start, end, f"(char*) {name}"
        return start, end, f"(char*) &{name}"

    # 5. Bare integer context
    if decl.kind == "scalar":
        return start, end, f"(int) &{name}"
    return start, end, f"(int) {name}"


def _rewrite_interior_site(
    left: str,
    right: str,
    start: int,
    end: int,
    name: str,
    offset: int,
    decl: DeclInfo,
) -> tuple[int, int, str]:
    """Compute replacement span and text for an interior-address (offset > 0) macro use."""
    if decl.kind == "char_array" or (decl.kind == "typed_array" and decl.elem_is_byte):
        base_ptr = name
    elif decl.kind == "typed_array":
        base_ptr = f"(char*) {name}"
    else:
        base_ptr = f"(char*) &{name}"

    off_hex = f"0x{offset:x}"

    if _is_inside_ptr_cast_parens(left, start):
        return start, end, f"{base_ptr} + {off_hex}"

    if DEREF_CAST_RE.search(left) or PTR_CAST_RE.search(left):
        return start, end, f"({base_ptr} + {off_hex})"

    return start, end, f"((int) {base_ptr} + {off_hex})"


def _code_segments_without_defines(text: str) -> list[tuple[int, int]]:
    """Return merged skip spans covering comments, strings, char literals, and #define/#undef lines."""
    lines = text.splitlines(keepends=True)
    skip_spans: list[tuple[int, int]] = []
    pos = 0
    for line in lines:
        if DEFINE_ANY_RE.match(line) or UNDEF_RE.match(line):
            skip_spans.append((pos, pos + len(line)))
        pos += len(line)
    for m in C_SKIP_RE.finditer(text):
        skip_spans.append((m.start(), m.end()))
    skip_spans.sort()

    merged: list[tuple[int, int]] = []
    for s, e in skip_spans:
        if merged and s <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(merged[-1][1], e))
        else:
            merged.append((s, e))
    return merged


def rewrite_c_text(
    text: str,
    replacements: dict[str, tuple[str, int, DeclInfo]],
) -> tuple[str, int]:
    """Rewrite replaced macro uses in C source while skipping comments, strings, and #define/#undef lines."""
    if not replacements:
        return text, 0

    token_re = re.compile(
        r"\b(?:" + "|".join(re.escape(k) for k in sorted(replacements, key=len, reverse=True)) + r")\b"
    )
    merged = _code_segments_without_defines(text)

    out_parts: list[str] = []
    total_uses = 0
    cursor = 0
    for s, e in merged:
        if cursor < s:
            rewritten, n = rewrite_code_segment(text[cursor:s], replacements, token_re)
            out_parts.append(rewritten)
            total_uses += n
        out_parts.append(text[s:e])
        cursor = e
    if cursor < len(text):
        rewritten, n = rewrite_code_segment(text[cursor:], replacements, token_re)
        out_parts.append(rewritten)
        total_uses += n

    return "".join(out_parts), total_uses


def is_empty_line_or_comment(line: str) -> bool:
    s = COMMENT_RE.sub("", line).strip()
    return s == ""


def remove_defines_and_empty_blocks(
    lines: list[str],
    deleted_macros: set[str],
    all_blocks: list[IfBlock],
) -> tuple[list[str], int, int]:
    """Delete replaced `#define` / `#undef` lines and any `#if...#endif` blocks that become empty.

    Returns (new_lines, blocks_removed, insert_idx).
    """
    deleted: set[int] = set()
    first_removed = len(lines)

    for idx, line in enumerate(lines):
        dm_hex = DEFINE_HEX_RE.match(line)
        if dm_hex and dm_hex.group(2) in deleted_macros:
            deleted.add(idx)
            if idx < first_removed:
                first_removed = idx
            continue
        dm_alias = DEFINE_ALIAS_RE.match(line)
        if dm_alias and dm_alias.group(2) in deleted_macros:
            deleted.add(idx)
            if idx < first_removed:
                first_removed = idx
            continue
        um = UNDEF_RE.match(line)
        if um and um.group(1) in deleted_macros:
            deleted.add(idx)
            if idx < first_removed:
                first_removed = idx

    # Mark blocks containing any deleted #define/#undef, and pull first_removed
    # to the start of the innermost owning #if block so new externs are NEVER
    # inserted inside a surviving #if defined(REBREW_GOLDDE) branch.
    for idx in deleted:
        enclosing = [b for b in all_blocks if b.start_line < idx < b.end_line]
        for blk in enclosing:
            blk.has_deleted_define = True
        if enclosing:
            innermost = max(enclosing, key=lambda b: b.depth)
            if innermost.start_line < first_removed:
                first_removed = innermost.start_line

    # Prune empty blocks from innermost to outermost
    blocks_removed = 0
    for blk in sorted(all_blocks, key=lambda b: (-b.depth, b.start_line)):
        if not blk.has_deleted_define:
            continue
        has_content = False
        for idx in range(blk.start_line + 1, blk.end_line):
            if idx in deleted:
                continue
            s = lines[idx].strip()
            if s.startswith("#elif") or s.startswith("#else"):
                continue
            if is_empty_line_or_comment(lines[idx]):
                continue
            has_content = True
            break
        if not has_content:
            for idx in range(blk.start_line, blk.end_line + 1):
                deleted.add(idx)
            if blk.start_line < first_removed:
                first_removed = blk.start_line
            blocks_removed += 1

    new_lines = [ln for idx, ln in enumerate(lines) if idx not in deleted]
    insert_idx = sum(1 for idx in range(first_removed) if idx not in deleted)
    return new_lines, blocks_removed, insert_idx


def _find_file_scope_above_function(lines: list[str], pos: int, floor_idx: int) -> int:
    """Walk backwards from inside a function body to file scope immediately above its signature."""
    depths = compute_brace_depths(lines)
    if pos >= len(depths) or depths[pos] == 0:
        return pos

    # Find the line where brace depth first dropped back to 0 (the line with the opening `{`)
    i = pos
    while i > floor_idx and depths[i] > 0:
        i -= 1

    # Walk backwards over the function signature lines until we hit a prior statement/block/directive/blank line
    sig_start = i
    while sig_start > floor_idx:
        prev = lines[sig_start - 1].strip()
        if (
            not prev
            or prev.endswith(";")
            or prev.endswith("}")
            or prev.startswith("#")
            or prev.startswith("/*")
            or prev.startswith("//")
        ):
            break
        sig_start -= 1

    # Also step above immediately preceding `/* ADDRESS: ... */` annotation lines
    while sig_start > floor_idx and lines[sig_start - 1].strip().startswith("/* ADDRESS:"):
        sig_start -= 1

    return sig_start


def insert_extern_declarations(
    lines: list[str],
    decls_to_add: list[DeclInfo],
    insert_idx: int,
    enclosing_depth: int,
) -> list[str]:
    """Insert missing extern declarations at a clean, file-scope C89-safe position."""
    if not decls_to_add:
        return lines

    seen: set[str] = set()
    unique_lines: list[str] = []
    for d in sorted(decls_to_add, key=lambda x: x.name):
        if d.name in seen:
            continue
        seen.add(d.name)
        unique_lines.append(d.decl_line + "\n")

    depths = compute_brace_depths(lines)

    if enclosing_depth > 0:
        pos = min(insert_idx, len(lines))
        if pos < len(depths) and depths[pos] > 0:
            # Find the start of the enclosing #if/#elif/#else branch so we don't cross out of it
            floor_idx = 0
            pp_d = 0
            for idx in range(pos - 1, -1, -1):
                s = lines[idx].strip()
                if s.startswith("#endif"):
                    pp_d += 1
                elif s.startswith("#if"):
                    if pp_d == 0:
                        floor_idx = idx + 1
                        break
                    pp_d -= 1
                elif (s.startswith("#elif") or s.startswith("#else")) and pp_d == 0:
                    floor_idx = idx + 1
                    break
            pos = _find_file_scope_above_function(lines, pos, floor_idx)
        return lines[:pos] + unique_lines + lines[pos:]

    # At file scope (depth 0): insert right after the last top-level file-scope #include before insert_idx
    last_inc = -1
    pp_depth = 0
    for idx in range(min(insert_idx, len(lines))):
        s = lines[idx].strip()
        if s.startswith("#if"):
            pp_depth += 1
        elif s.startswith("#endif"):
            pp_depth = max(0, pp_depth - 1)
        elif pp_depth == 0 and depths[idx] == 0 and s.startswith("#include"):
            last_inc = idx

    if last_inc >= 0:
        pos = last_inc + 1
    else:
        pos = min(insert_idx, len(lines))
        if pos < len(depths) and depths[pos] > 0:
            pos = _find_file_scope_above_function(lines, pos, 0)
    return lines[:pos] + unique_lines + lines[pos:]


def collect_macro_deref_types(text: str, macro: str) -> Counter[str]:
    """Collect normalized dereference cast types `*(T*) MACRO` in non-comment, non-string C code."""
    counts: Counter[str] = Counter()
    merged = _code_segments_without_defines(text)

    macro_re = re.compile(r"\b" + re.escape(macro) + r"\b")
    cursor = 0
    segments: list[str] = []
    for s, e in merged:
        if cursor < s:
            segments.append(text[cursor:s])
        cursor = e
    if cursor < len(text):
        segments.append(text[cursor:])

    for seg in segments:
        if macro not in seg:
            continue
        for m in macro_re.finditer(seg):
            left = seg[: m.start()]
            right = seg[m.end() :]
            dm = DEREF_CAST_RE.search(left)
            if not dm:
                continue
            has_open_paren = dm.group(0).rstrip().endswith("(")
            if has_open_paren and not re.match(r"^\s*\)", right):
                continue
            counts[normalize_c_type(dm.group(1))] += 1
    return counts


def count_non_define_uses(text: str, macros: set[str]) -> Counter[str]:
    """Count token occurrences of `macros` in C code (excluding comments, strings, #define/#undef lines)."""
    counts: Counter[str] = Counter()
    if not macros:
        return counts
    merged = _code_segments_without_defines(text)
    tok_re = re.compile(
        r"\b(?:" + "|".join(re.escape(m) for m in sorted(macros, key=len, reverse=True)) + r")\b"
    )
    cursor = 0
    for s, e in merged:
        if cursor < s:
            for m in tok_re.finditer(text[cursor:s]):
                counts[m.group(0)] += 1
        cursor = e
    if cursor < len(text):
        for m in tok_re.finditer(text[cursor:]):
            counts[m.group(0)] += 1
    return counts


def _site_owning_modules(active_editions: frozenset[str]) -> list[str]:
    """Map the set of active client editions for a `#define` line to the rebrew-data.toml module(s) it defines."""
    tl = "GOLDTL" in active_editions
    gold = "GOLD" in active_editions
    de = "GOLDDE" in active_editions
    srv = "SERVER" in active_editions
    if not tl and not gold and not de:
        return ["SERVER"] if srv else ["DEAD"]
    if not tl:
        mods: list[str] = []
        if gold:
            mods.append("GOLD")
        if de:
            mods.append("GOLDDE")
        return mods
    return ["GOLDTL"]


def _resolve_macro_editions(
    by_macro: dict[str, list[DefineSite]],
) -> tuple[
    dict[str, dict[str, int]],
    dict[str, bool],
    dict[str, set[str]],
    dict[str, set[str]],
]:
    """Resolve effective hex values per client edition for every macro, following alias chains.

    Returns:
        resolved: macro -> {edition: va}
        multi_scoped: macro -> True if any edition assigns >1 distinct value in this file
        deps: macro -> set of direct/transitive alias target macro names
        reverse_deps: target_macro -> set of outer macro names aliasing it
    """
    raw_vals: dict[str, dict[str, list[int]]] = defaultdict(lambda: defaultdict(list))
    raw_aliases: dict[str, dict[str, list[str]]] = defaultdict(lambda: defaultdict(list))
    direct_deps: dict[str, set[str]] = defaultdict(set)
    reverse_deps: dict[str, set[str]] = defaultdict(set)

    for macro, msites in by_macro.items():
        for st in msites:
            for ed in ("GOLDTL", "GOLD", "GOLDDE"):
                if ed not in st.active_editions:
                    continue
                if st.kind == "hex" and st.value_va is not None:
                    raw_vals[macro][ed].append(st.value_va)
                elif st.kind == "alias" and st.alias_target is not None:
                    raw_aliases[macro][ed].append(st.alias_target)
                    direct_deps[macro].add(st.alias_target)
                    reverse_deps[st.alias_target].add(macro)

    # Transitive dependency closure (cycle-safe)
    deps: dict[str, set[str]] = {}
    for macro in by_macro:
        seen: set[str] = set()
        stack = list(direct_deps.get(macro, ()))
        while stack:
            cur = stack.pop()
            if cur in seen or cur == macro:
                continue
            seen.add(cur)
            stack.extend(direct_deps.get(cur, ()))
        deps[macro] = seen

    resolved: dict[str, dict[str, int]] = defaultdict(dict)
    multi_scoped: dict[str, bool] = defaultdict(bool)

    for macro in by_macro:
        for ed in ("GOLDTL", "GOLD", "GOLDDE"):
            vals = raw_vals[macro].get(ed, [])
            if len(set(vals)) > 1:
                multi_scoped[macro] = True
            elif len(set(vals)) == 1:
                resolved[macro][ed] = vals[0]

    # Fixed-point alias propagation
    for _ in range(8):
        changed = False
        for macro in by_macro:
            for ed in ("GOLDTL", "GOLD", "GOLDDE"):
                targets = raw_aliases[macro].get(ed, [])
                if not targets:
                    continue
                t_vals: set[int] = set()
                if ed in resolved[macro]:
                    t_vals.add(resolved[macro][ed])
                for tgt in targets:
                    if multi_scoped.get(tgt):
                        multi_scoped[macro] = True
                    if ed in resolved.get(tgt, {}):
                        t_vals.add(resolved[tgt][ed])
                if len(t_vals) > 1:
                    if not multi_scoped[macro]:
                        multi_scoped[macro] = True
                        changed = True
                elif len(t_vals) == 1:
                    v = next(iter(t_vals))
                    if resolved[macro].get(ed) != v:
                        resolved[macro][ed] = v
                        changed = True
        if not changed:
            break

    return resolved, multi_scoped, deps, reverse_deps


def _collect_contributing_sites(
    macro: str,
    by_macro: dict[str, list[DefineSite]],
    visited: set[str] | None = None,
) -> list[DefineSite]:
    """Collect all DefineSites of `macro` and any alias targets referenced by `macro`."""
    if visited is None:
        visited = set()
    if macro in visited:
        return []
    visited.add(macro)
    out: list[DefineSite] = []
    for st in by_macro.get(macro, []):
        out.append(st)
        if st.kind == "alias" and st.alias_target is not None:
            out.extend(_collect_contributing_sites(st.alias_target, by_macro, visited))
    return out


def process_file(
    root: Path,
    file_path: Path,
    goldtl_rows: list[DataRow],
    goldtl_starts: list[int],
    module_addrs: dict[str, dict[str, int]],
    header_decls: dict[str, list[DeclInfo]],
    config_decls: dict[str, dict[str, str]],
    unnamed_tracker: dict[tuple[str, int], UnnamedEntry],
    type_mismatch_tracker: dict[tuple[str, str], TypeMismatchEntry],
) -> FileRewriteResult:
    rel = file_path.relative_to(root).as_posix()
    text = file_path.read_text(encoding="latin-1")
    if "#define" not in text and "# define" not in text:
        return FileRewriteResult(rel, False, [], 0, 0, [], text)

    lines = text.splitlines(keepends=True)
    sites, all_blocks, other_defined_macros, referenced_by_other_define, _undef_lines = (
        parse_define_sites(lines)
    )
    if not sites:
        return FileRewriteResult(rel, False, [], 0, 0, [], text)

    by_macro: dict[str, list[DefineSite]] = defaultdict(list)
    for site in sites:
        by_macro[site.macro].append(site)

    resolved, multi_scoped, deps, reverse_deps = _resolve_macro_editions(by_macro)
    all_candidate_names = set(by_macro.keys())
    non_def_uses = count_non_define_uses(text, all_candidate_names)
    brace_depths = compute_brace_depths(lines)

    # Pure helper macros (e.g. VA_1008524 only referenced by #define ACTIVE_METHOD_COUNT VA_1008524)
    pure_helpers: set[str] = {
        m
        for m in all_candidate_names
        if non_def_uses[m] == 0 and bool(reverse_deps.get(m))
    }

    src_root = root / "src"
    disagreements: list[Disagreement] = []
    # macro -> (name, offset, DataRow, DeclInfo, needs_insert, first_site_line, enclosing_depth)
    eligible: dict[str, tuple[str, int, DataRow, DeclInfo, bool, int, int]] = {}

    for macro in sorted(by_macro.keys()):
        if macro in pure_helpers:
            continue
        if macro in other_defined_macros or any(d in other_defined_macros for d in deps.get(macro, ())):
            continue
        if macro in referenced_by_other_define:
            continue
        if multi_scoped.get(macro):
            continue

        ed_vals = resolved.get(macro, {})
        tl_va = ed_vals.get("GOLDTL")
        is_addr_macro = bool(ADDR_NAME_RE.match(macro))

        if tl_va is None:
            if is_addr_macro:
                m_addr = ADDR_NAME_RE.match(macro)
                assert m_addr is not None
                tl_va = int(m_addr.group(1), 16)
            else:
                continue

        # Filter out non-address constants and non-edition defines
        contrib_sites = _collect_contributing_sites(macro, by_macro)
        in_edition_if = any(st.in_edition_if for st in contrib_sites)
        distinct_client_vals = set(ed_vals.values())
        has_explicit_edition_branch = any(
            "GOLDTL" not in st.active_editions and bool(st.active_editions & {"GOLD", "GOLDDE"})
            for st in contrib_sites
        )

        if not is_addr_macro:
            if not (CLIENT_IMAGE_MIN_VA <= tl_va < CLIENT_IMAGE_MAX_VA):
                continue
            if not in_edition_if:
                continue
            if len(distinct_client_vals) <= 1 and not has_explicit_edition_branch:
                continue

        owner = lookup_goldtl_owner(goldtl_rows, goldtl_starts, tl_va)
        if owner is None:
            ukey = (macro, tl_va)
            entry = unnamed_tracker.setdefault(
                ukey, UnnamedEntry(macro=macro, goldtl_va=tl_va, data_status="no_row")
            )
            entry.uses += non_def_uses[macro]
            entry.files.add(rel)
            if "GOLD" in ed_vals and (
                ed_vals["GOLD"] != tl_va
                or any(_site_owning_modules(st.active_editions) == ["GOLD"] for st in contrib_sites)
            ):
                entry.gold_vals[ed_vals["GOLD"]] += 1
            if "GOLDDE" in ed_vals and (
                ed_vals["GOLDDE"] != tl_va
                or any(_site_owning_modules(st.active_editions) == ["GOLDDE"] for st in contrib_sites)
            ):
                entry.goldde_vals[ed_vals["GOLDDE"]] += 1
            entry.goldtl_vals[tl_va] += 1
            continue

        row, offset = owner
        if not is_real_name(row.name):
            continue
        if row.storage_kind == "literal":
            continue

        msites = by_macro[macro]
        first_line = min(st.line_idx for st in contrib_sites)
        min_depth = min(st.enclosing_depth for st in msites)
        existing_in_tu = collect_unconditional_decls(
            src_root, file_path, lines, first_line, brace_depths
        )
        decl_info, needs_insert = choose_declaration(
            row.name, row, existing_in_tu, header_decls, config_decls
        )

        # Check scalar dereference type mismatches
        type_mismatched = False
        deref_types: Counter[str] = Counter()
        if offset == 0 and decl_info.kind == "scalar" and decl_info.base_type != "__func_ptr__":
            deref_types = collect_macro_deref_types(text, macro)
            if deref_types and decl_info.base_type not in deref_types:
                type_mismatched = True
                tm_key = (row.name, decl_info.base_type)
                tm_entry = type_mismatch_tracker.setdefault(
                    tm_key,
                    TypeMismatchEntry(name=row.name, declared_type=decl_info.base_type),
                )
                tm_entry.access_types.update(deref_types)
                tm_entry.files.add(rel)

        # Strictly verify EVERY contributing edition branch against rebrew-data.toml ONLY
        reasons: list[str] = []
        checked_pairs: set[tuple[str, int]] = set()

        for st in contrib_sites:
            if st.unsupported_guard:
                val_s = f"0x{st.value_va:x}" if st.value_va is not None else str(st.alias_target)
                reasons.append(f"L{st.line_idx + 1}={val_s} (unsupported guard)")
                continue
            mods = _site_owning_modules(st.active_editions)
            if any(m not in ("GOLDTL", "GOLD", "GOLDDE") for m in mods):
                val_s = f"0x{st.value_va:x}" if st.value_va is not None else str(st.alias_target)
                reasons.append(f"{'/'.join(mods)}={val_s} (unsupported guard)")
                continue
            if st.kind == "hex" and st.value_va is not None:
                for mod in mods:
                    pair = (mod, st.value_va)
                    if pair in checked_pairs:
                        continue
                    checked_pairs.add(pair)
                    exp_base = module_addrs.get(row.name, {}).get(mod)
                    if exp_base is None:
                        reasons.append(f"{mod}=0x{st.value_va:x} (no rebrew-data.toml row)")
                    elif st.value_va != exp_base + offset:
                        reasons.append(
                            f"{mod}=0x{st.value_va:x} != expected 0x{exp_base + offset:x}"
                        )

        # Also check resolved per-edition values that differ from GOLDTL (covers chained aliases)
        for ed in ("GOLDTL", "GOLD", "GOLDDE"):
            if ed not in ed_vals:
                continue
            v = ed_vals[ed]
            if ed != "GOLDTL" and v == tl_va:
                continue
            pair = (ed, v)
            if pair in checked_pairs:
                continue
            checked_pairs.add(pair)
            exp_base = module_addrs.get(row.name, {}).get(ed)
            if exp_base is None:
                reasons.append(f"{ed}=0x{v:x} (no rebrew-data.toml row)")
            elif v != exp_base + offset:
                reasons.append(f"{ed}=0x{v:x} != expected 0x{exp_base + offset:x}")

        if type_mismatched:
            acc_str = ", ".join(f"{t}:{c}" for t, c in sorted(deref_types.items()))
            reasons.append(f"type mismatch (declared '{decl_info.base_type}', accesses {acc_str})")

        if reasons:
            disagreements.append(
                Disagreement(
                    rel_path=rel,
                    macro=macro,
                    global_name=row.name,
                    offset=offset,
                    details="; ".join(reasons),
                )
            )
            continue

        eligible[macro] = (row.name, offset, row, decl_info, needs_insert, first_line, min_depth)

    if not eligible:
        return FileRewriteResult(rel, False, [], 0, 0, disagreements, text)

    # Safety: never delete a macro if any surviving (non-deleted) #define aliases it
    changed_fp = True
    while changed_fp:
        changed_fp = False
        for macro in list(eligible.keys()):
            outers = reverse_deps.get(macro, set())
            if any(o not in eligible for o in outers):
                del eligible[macro]
                changed_fp = True

    if not eligible:
        return FileRewriteResult(rel, False, [], 0, 0, disagreements, text)

    # Determine helper alias macros whose referencing outer macros are ALL being deleted
    deleted_macros: set[str] = set(eligible.keys())
    added_helper = True
    while added_helper:
        added_helper = False
        for h in sorted(pure_helpers):
            if h in deleted_macros or h in referenced_by_other_define:
                continue
            outers = reverse_deps.get(h, set())
            if outers and all(o in deleted_macros for o in outers):
                deleted_macros.add(h)
                added_helper = True

    # Build replacement map and deduplicated extern insertions
    replacements: dict[str, tuple[str, int, DeclInfo]] = {}
    decls_to_add: list[DeclInfo] = []
    added_names: set[str] = set()
    insert_depth = min(info[6] for info in eligible.values())

    for macro, (name, offset, _row, decl_info, needs_insert, _, _) in sorted(eligible.items()):
        replacements[macro] = (name, offset, decl_info)
        if needs_insert and name not in added_names:
            decls_to_add.append(decl_info)
            added_names.add(name)

    # 1. Rewrite usages in code (preserving #define/#undef lines untouched for step 2)
    rewritten_text, uses_replaced = rewrite_c_text(text, replacements)

    # 2. Remove replaced #define / #undef lines (plus cleaned-up helper aliases) and empty #if blocks
    new_lines = rewritten_text.splitlines(keepends=True)
    _, new_blocks, _, _, _ = parse_define_sites(new_lines)
    pruned_lines, blocks_removed, insert_idx = remove_defines_and_empty_blocks(
        new_lines, deleted_macros, new_blocks
    )

    # 3. Insert missing extern declarations at file scope
    final_lines = insert_extern_declarations(
        pruned_lines, decls_to_add, insert_idx, insert_depth
    )
    final_text = "".join(final_lines)

    return FileRewriteResult(
        rel_path=rel,
        changed=(final_text != text),
        replaced_macros=sorted(eligible.keys()),
        uses_replaced=uses_replaced,
        blocks_removed=blocks_removed,
        disagreements=disagreements,
        new_text=final_text,
    )


def write_type_mismatch_tsv(
    path: Path, mismatches: dict[tuple[str, str], TypeMismatchEntry]
) -> None:
    """Write scalar type-mismatch report (name, declared_type, access_types, files)."""
    path.parent.mkdir(parents=True, exist_ok=True)
    rows = ["name\tdeclared_type\taccess_types\tfiles"]
    for entry in sorted(mismatches.values(), key=lambda e: (e.name, e.declared_type)):
        acc = ", ".join(
            f"{t}:{c}" for t, c in sorted(entry.access_types.items(), key=lambda kv: (-kv[1], kv[0]))
        )
        flist = ", ".join(sorted(entry.files))
        rows.append(f"{entry.name}\t{entry.declared_type}\t{acc}\t{flist}")
    path.write_text("\n".join(rows) + "\n", encoding="utf-8")


def write_unnamed_tsv(path: Path, unnamed: dict[tuple[str, int], UnnamedEntry]) -> None:
    """Write unnamed edition address macros report for lane 194."""
    path.parent.mkdir(parents=True, exist_ok=True)
    rows = [
        "macro\tgoldtl_va\tgold_va\tgoldde_va\tuses\tfiles\texample_file"
    ]
    for entry in sorted(unnamed.values(), key=lambda e: (-e.uses, e.goldtl_va, e.macro)):
        g_str = ",".join(f"0x{v:x}" for v, _ in entry.gold_vals.most_common()) or "-"
        de_str = ",".join(f"0x{v:x}" for v, _ in entry.goldde_vals.most_common()) or "-"
        ex = sorted(entry.files)[0] if entry.files else "-"
        rows.append(
            f"{entry.macro}\t0x{entry.goldtl_va:x}\t{g_str}\t{de_str}\t"
            f"{entry.uses}\t{len(entry.files)}\t{ex}"
        )
    path.write_text("\n".join(rows) + "\n", encoding="utf-8")


STATUS_RANK: dict[str, int] = {
    "EXACT": 5,
    "RELOC": 4,
    "NEAR_MATCHING": 3,
    "SIZE_MISMATCH": 2,
    "STUB": 1,
    "COMPILE_ERROR": 0,
    "ERROR": 0,
}

GATE_TARGETS: tuple[str, ...] = (
    "Europa1400Gold_TL.exe",
    "Europa1400Gold.exe",
    "GildeGold_TL.exe",
    "server.dll",
    "server_de.dll",
)


@dataclass(frozen=True)
class RowMetrics:
    status: str
    obj_size: int | None
    match_count: int | None
    reloc_count: int | None
    mismatch_count: int


def load_baselines(baselines_dir: Path) -> dict[tuple[str, str, str], RowMetrics]:
    """Load lead baseline JSON files (base-<target>.json) keyed by (target, rel_source, symbol)."""
    out: dict[tuple[str, str, str], RowMetrics] = {}
    for target in GATE_TARGETS:
        p = baselines_dir / f"base-{target}.json"
        if not p.exists():
            continue
        raw = json.loads(p.read_text(encoding="utf-8"))
        for r in raw.get("results", []):
            src = r.get("source") or r.get("filepath") or ""
            sym = r.get("symbol") or ""
            if src and sym:
                mm = r.get("mismatches")
                out[(target, src, sym)] = RowMetrics(
                    status=str(r.get("status") or ""),
                    obj_size=r.get("obj_size"),
                    match_count=r.get("match_count"),
                    reloc_count=r.get("reloc_count"),
                    mismatch_count=len(mm) if isinstance(mm, list) else 0,
                )
    return out


def _extract_target_rows(tobj: dict[str, Any]) -> list[dict[str, Any]]:
    if "skipped" in tobj:
        return []
    if "results" in tobj and isinstance(tobj["results"], list):
        return tobj["results"]
    if "symbol" in tobj or "status" in tobj:
        return [tobj]
    return []


def run_rebrew_test(root: Path, rel_path: str) -> tuple[dict[str, dict[str, RowMetrics]] | None, str]:
    """Run `.venv/bin/rebrew test FILE --source-targets --no-promote --json`."""
    rebrew_bin = root / ".venv" / "bin" / "rebrew"
    cmd = [str(rebrew_bin), "test", rel_path, "--source-targets", "--no-promote", "--json"]
    for attempt in range(3):
        proc = subprocess.run(cmd, cwd=root, capture_output=True, text=True, check=False)
        out = proc.stdout
        if (
            "ImportError" in out
            or "ImportError" in proc.stderr
            or "ModuleNotFoundError" in proc.stderr
        ) and attempt < 2:
            time.sleep(2)
            continue
        idx = out.find("{")
        if idx < 0:
            if attempt < 2:
                time.sleep(2)
                continue
            return None, f"no JSON from rebrew test (rc={proc.returncode}): {proc.stderr[:200]}"
        try:
            parsed = json.loads(out[idx:])
        except json.JSONDecodeError as exc:
            if attempt < 2:
                time.sleep(2)
                continue
            return None, f"JSON decode error: {exc}"
        targets_obj = parsed.get("targets")
        if not isinstance(targets_obj, dict):
            return None, "missing 'targets' in rebrew test JSON"
        result: dict[str, dict[str, RowMetrics]] = {}
        for target, tobj in targets_obj.items():
            if not isinstance(tobj, dict):
                continue
            if "error" in tobj:
                return None, f"{target}: {tobj['error']}"
            rows_map: dict[str, RowMetrics] = {}
            for r in _extract_target_rows(tobj):
                sym = str(r.get("symbol") or "")
                mm = r.get("mismatches")
                rows_map[sym] = RowMetrics(
                    status=str(r.get("status") or ""),
                    obj_size=r.get("obj_size"),
                    match_count=r.get("match_count"),
                    reloc_count=r.get("reloc_count"),
                    mismatch_count=len(mm) if isinstance(mm, list) else 0,
                )
            if rows_map:
                result[target] = rows_map
        return result, ""
    return None, "rebrew test exhausted retries"


def evaluate_step3_gate(
    before: dict[str, dict[str, RowMetrics]],
    after: dict[str, dict[str, RowMetrics]],
) -> tuple[bool, str]:
    """Check step-3 object-byte gate across every target and every row."""
    evidence_parts: list[str] = []
    passed = True

    all_targets = sorted(set(before.keys()) | set(after.keys()))
    for target in all_targets:
        b_rows = before.get(target, {})
        a_rows = after.get(target, {})
        if set(b_rows.keys()) != set(a_rows.keys()):
            passed = False
            evidence_parts.append(f"{target}:ROW_SET_DIFF")
            continue
        for sym in sorted(a_rows.keys()):
            b = b_rows[sym]
            a = a_rows[sym]
            evidence_parts.append(f"{target}:{sym}={a.status}/{a.obj_size}/{a.match_count}")
            if a.obj_size is None or a.obj_size != b.obj_size:
                passed = False
                evidence_parts.append(f"FAIL_SIZE({b.obj_size}->{a.obj_size})")
                continue
            b_rank = STATUS_RANK.get(b.status, -1)
            a_rank = STATUS_RANK.get(a.status, -1)
            if a_rank < b_rank:
                if (
                    b.status == "EXACT"
                    and a.status == "RELOC"
                    and target != "server.dll"
                    and a.match_count == b.match_count
                ):
                    pass
                else:
                    passed = False
                    evidence_parts.append(f"FAIL_STATUS({b.status}->{a.status})")
                    continue
            if b.status in ("EXACT", "RELOC") and (
                a.match_count != b.match_count or a.mismatch_count != 0
            ):
                passed = False
                evidence_parts.append(f"FAIL_MATCH({b.match_count}->{a.match_count})")
                continue
            if a.match_count is None or b.match_count is None:
                passed = False
                evidence_parts.append("FAIL_NULL_MC")
                continue
            if a.match_count < b.match_count:
                passed = False
                evidence_parts.append(f"FAIL_MC_DROP({b.match_count}->{a.match_count})")
                continue
            if a.match_count > b.match_count:
                b_rc = b.reloc_count or 0
                a_rc = a.reloc_count or 0
                if a_rc <= b_rc or (a.match_count - b.match_count) > 4 * (a_rc - b_rc):
                    passed = False
                    evidence_parts.append(
                        f"FAIL_UNEXPLAINED_MC({b.match_count}->{a.match_count},rc:{b_rc}->{a_rc})"
                    )
    return passed, "; ".join(evidence_parts)


def append_log_row(log_path: Path, rel_path: str, status: str, change: str, evidence: str) -> None:
    log_path.parent.mkdir(parents=True, exist_ok=True)
    with log_path.open("a", encoding="utf-8", newline="\n") as fh:
        fh.write(f"{rel_path}\t{status}\t{change}\t{evidence}\n")


def collect_target_files(root: Path, raw_paths: list[str]) -> list[Path]:
    if not raw_paths:
        return sorted((root / "src").rglob("*.[ch]"))
    out: list[Path] = []
    for raw in raw_paths:
        p = Path(raw)
        if not p.is_absolute():
            p = (root / p).resolve()
        if p.is_dir():
            out.extend(sorted(p.rglob("*.[ch]")))
        elif p.exists():
            out.append(p)
        else:
            raise FileNotFoundError(f"Path not found: {raw}")
    return out


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Replace edition `#define NAME 0x<address>` macros with named globals and remove empty edition #if blocks."
    )
    parser.add_argument(
        "--apply",
        action="store_true",
        help="Write changes to source files (default: dry run).",
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=None,
        help="Project root containing rebrew-project.toml (default: auto-detect).",
    )
    parser.add_argument(
        "--config",
        type=Path,
        default=None,
        help="Path to replace_addr_macros.toml (default: sibling of this script).",
    )
    parser.add_argument(
        "--unnamed-out",
        type=Path,
        default=None,
        help="Optional TSV path to write unnamed edition address macros (no data row) for lane 194.",
    )
    parser.add_argument(
        "--type-mismatch-out",
        type=Path,
        default=None,
        help="Optional TSV path to write scalar globals whose macro dereferences differ from declared type.",
    )
    parser.add_argument(
        "--gate",
        action="store_true",
        help="With --apply, gate every changed file via rebrew test and revert failures.",
    )
    parser.add_argument(
        "--baselines-dir",
        type=Path,
        default=None,
        help="Directory containing base-<target>.json lead baselines to skip re-measuring before.",
    )
    parser.add_argument(
        "--jobs",
        type=int,
        default=4,
        help="Concurrent rebrew test workers when --gate is set (default: 4).",
    )
    parser.add_argument(
        "--log",
        type=Path,
        default=None,
        help="Optional TSV path to append per-file kept/reverted/skipped gate results.",
    )
    parser.add_argument(
        "paths",
        nargs="*",
        help="Optional file or directory paths to process (default: src/).",
    )
    args = parser.parse_args(argv)

    root = find_project_root(args.root)
    config_path = args.config if args.config is not None else Path(__file__).with_suffix(".toml")

    goldtl_rows, module_addrs = load_data_store(root)
    goldtl_starts = [r.va for r in goldtl_rows]
    cfg_decls = load_tool_config(config_path)

    header_decls = scan_header_declarations(root / "src") if (root / "src").is_dir() else {}
    files = collect_target_files(root, args.paths)

    unnamed_tracker: dict[tuple[str, int], UnnamedEntry] = {}
    type_mismatch_tracker: dict[tuple[str, str], TypeMismatchEntry] = {}
    changed_results: list[tuple[Path, bytes, FileRewriteResult]] = []
    all_disagreements: list[Disagreement] = []

    for fpath in files:
        orig_bytes = fpath.read_bytes()
        res = process_file(
            root=root,
            file_path=fpath,
            goldtl_rows=goldtl_rows,
            goldtl_starts=goldtl_starts,
            module_addrs=module_addrs,
            header_decls=header_decls,
            config_decls=cfg_decls,
            unnamed_tracker=unnamed_tracker,
            type_mismatch_tracker=type_mismatch_tracker,
        )
        all_disagreements.extend(res.disagreements)
        if res.changed:
            changed_results.append((fpath, orig_bytes, res))

    kept_files = 0
    reverted_files = 0
    total_macros = 0
    total_uses = 0
    total_blocks = 0

    if not args.apply:
        for _, _, res in changed_results:
            kept_files += 1
            total_macros += len(res.replaced_macros)
            total_uses += res.uses_replaced
            total_blocks += res.blocks_removed
            print(
                f"WOULD CHANGE: {res.rel_path} "
                f"(macros={len(res.replaced_macros)}: {', '.join(res.replaced_macros)}; "
                f"uses={res.uses_replaced}; blocks_removed={res.blocks_removed})"
            )
    elif not args.gate:
        for fpath, _, res in changed_results:
            fpath.write_text(res.new_text, encoding="latin-1", newline="")
            kept_files += 1
            total_macros += len(res.replaced_macros)
            total_uses += res.uses_replaced
            total_blocks += res.blocks_removed
            print(
                f"APPLIED: {res.rel_path} "
                f"(macros={len(res.replaced_macros)}: {', '.join(res.replaced_macros)}; "
                f"uses={res.uses_replaced}; blocks_removed={res.blocks_removed})"
            )
    else:
        baselines = load_baselines(args.baselines_dir) if args.baselines_dir is not None else {}

        def _gate_one(
            fpath: Path, orig_bytes: bytes, res: FileRewriteResult
        ) -> tuple[FileRewriteResult, bool, str]:
            before_map: dict[str, dict[str, RowMetrics]] = defaultdict(dict)
            for (target, src_rel, sym), metrics in baselines.items():
                if src_rel == res.rel_path:
                    before_map[target][sym] = metrics
            if not before_map:
                live_before, b_err = run_rebrew_test(root, res.rel_path)
                if live_before is None:
                    return res, False, f"before_error: {b_err}"
                before_map = defaultdict(dict, live_before)

            fpath.write_text(res.new_text, encoding="latin-1", newline="")
            after_map, a_err = run_rebrew_test(root, res.rel_path)
            if after_map is None:
                fpath.write_bytes(orig_bytes)
                return res, False, f"after_error: {a_err}"

            ok, evidence = evaluate_step3_gate(dict(before_map), after_map)
            if not ok:
                fpath.write_bytes(orig_bytes)
            return res, ok, evidence

        gate_outcomes: list[tuple[FileRewriteResult, bool, str]] = []
        with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
            futs = [
                pool.submit(_gate_one, fpath, orig_bytes, res)
                for fpath, orig_bytes, res in changed_results
            ]
            for fut in as_completed(futs):
                gate_outcomes.append(fut.result())

        gate_outcomes.sort(key=lambda item: item[0].rel_path)
        for res, ok, evidence in gate_outcomes:
            change_desc = (
                f"macros={len(res.replaced_macros)} ({','.join(res.replaced_macros)}); "
                f"uses={res.uses_replaced}; blocks_removed={res.blocks_removed}"
            )
            if ok:
                kept_files += 1
                total_macros += len(res.replaced_macros)
                total_uses += res.uses_replaced
                total_blocks += res.blocks_removed
                print(f"KEPT: {res.rel_path} ({change_desc})")
                if args.log is not None:
                    append_log_row(args.log, res.rel_path, "kept", change_desc, evidence)
            else:
                reverted_files += 1
                print(f"REVERTED: {res.rel_path} ({change_desc}) -> {evidence}")
                if args.log is not None:
                    append_log_row(args.log, res.rel_path, "reverted", change_desc, evidence)

    if all_disagreements:
        print(f"\nDisagreements / unverified ({len(all_disagreements)}):")
        for d in all_disagreements:
            print(f"  LEAVE {d.rel_path}: {d.macro} ({d.global_name}+0x{d.offset:x}) -> {d.details}")

    if args.unnamed_out is not None:
        write_unnamed_tsv(args.unnamed_out, unnamed_tracker)
        print(f"\nWrote {len(unnamed_tracker)} unnamed macros to {args.unnamed_out}")

    if args.type_mismatch_out is not None:
        write_type_mismatch_tsv(args.type_mismatch_out, type_mismatch_tracker)
        print(f"Wrote {len(type_mismatch_tracker)} type mismatches to {args.type_mismatch_out}")

    mode = "APPLIED+GATED" if (args.apply and args.gate) else ("APPLIED" if args.apply else "DRY RUN")
    print(
        f"\nSummary ({mode}): {kept_files} kept, {reverted_files} reverted, "
        f"{total_macros} macro defs, {total_uses} uses, {total_blocks} empty #if blocks removed, "
        f"{len(all_disagreements)} disagreements, {len(unnamed_tracker)} unnamed macros, "
        f"{len(type_mismatch_tracker)} type mismatches."
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())

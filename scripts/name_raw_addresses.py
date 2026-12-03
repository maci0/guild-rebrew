"""Replace raw data-address casts and macros with named globals from rebrew-data.toml.

Usage:
    uv run --frozen python scripts/name_raw_addresses.py [--apply] [PATHS...]
    uv run --frozen python scripts/name_raw_addresses.py --apply --gate \
        --baseline-dir .scratch/readability-out --log .scratch/fleet/192/LOG.tsv [PATHS...]

Without ``--apply``, prints proposed changes and writes nothing. Finds the project root
by walking up for ``rebrew-project.toml`` and reads tool configuration from
``scripts/name_raw_addresses.json`` next to this file.
"""

from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import re
import subprocess
import sys
import threading
import time
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

import lief

from rebrew.c_syntax.parser import (
    ExternVar,
    find_extern_variables,
    find_function_name_in_node,
    mask_msvc_syntax,
    node_text,
    parse_c_source,
)
from rebrew.config import load_config, target_module
from rebrew.metadata.data import load_data_metadata
from rebrew.metadata.functions import load_metadata
from rebrew.source.selection import collect_target_sources
from rebrew.utils import atomic_write_text, is_safe_c_ident, parse_c_integer_literal
from rebrew.workspace import read_config, targets_table

COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
ADDR_ANCHOR_RE = re.compile(r"/\*\s*ADDRESS:\s*(\w+)\s+0x([0-9a-fA-F]+)\s*\*/")
PREPROC_LINE_RE = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
DEFINE_PLAIN_HEX_RE = re.compile(
    r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+\(?\s*0[xX]([0-9a-fA-F]{5,8})[uUlL]?\s*\)?\s*(?:/\*.*?\*/|//[^\n]*)?\s*$"
)
DEFINE_CAST_HEX_RE = re.compile(
    r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+\(?\s*(\*?)\s*\(\s*([^()]+?\*+)\s*\)\s*0[xX]([0-9a-fA-F]{5,8})[uUlL]?\s*\)?\s*(?:/\*.*?\*/|//[^\n]*)?\s*$"
)
DEFINE_SELECTOR_RE = re.compile(
    r"^\s*#\s*define\s+([A-Za-z_]\w*)\s*\(([^)]+)\)\s*\(?\s*([A-Za-z_]\w*)\s*\)?\s*(?:/\*.*?\*/|//[^\n]*)?\s*$"
)
TYPEDEF_NAME_RE = re.compile(r"\btypedef\b[^;{}]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;")
STRUCT_TAG_RE = re.compile(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)\s*\{")
HEX_LITERAL_RE = re.compile(r"(?<![\w&])0[xX]([0-9a-fA-F]{5,8})[uUlL]?\b")
PLAIN_HEX_TOKEN_RE = re.compile(r"^\s*0[xX]([0-9a-fA-F]{5,8})[uUlL]?\s*$")

BUILTIN_BASE_WORDS = frozenset(
    {
        "void",
        "char",
        "short",
        "int",
        "long",
        "signed",
        "unsigned",
        "float",
        "double",
        "const",
        "volatile",
        "__int64",
    }
)

STATUS_RANK: dict[str, int] = {
    "EXACT": 5,
    "RELOC": 4,
    "PROVEN": 3,
    "NEAR_MATCHING": 2,
    "SIZE_MISMATCH": 1,
    "STUB": 0,
    "COMPILE_ERROR": -1,
    "ERROR": -1,
}


@dataclass(frozen=True)
class ToolConfig:
    """Committed configuration loaded from scripts/name_raw_addresses.json."""

    stub_dirs: dict[str, str]
    preserve_exact_modules: frozenset[str]
    module_priority: tuple[str, ...]
    skip_files: frozenset[str]
    skip_sites: dict[str, frozenset[str]]


@dataclass(frozen=True)
class AddressRange:
    """Data-section address bounds for one target binary."""

    image_lo: int
    image_hi: int
    data_lo: int
    iat_lo: int
    iat_hi: int

    def contains_data(self, va: int) -> bool:
        return self.data_lo <= va < self.image_hi and not (self.iat_lo <= va < self.iat_hi)


@dataclass(frozen=True)
class DataRow:
    """One named data row from rebrew-data.toml."""

    module: str
    va: int
    explicit_size: int
    name: str
    link_c_name: str
    c_type: str
    storage_kind: str


@dataclass(frozen=True)
class DeclInfo:
    """Parsed C type information for a file-scope global variable."""

    name: str
    raw_type: str
    array_suffix: str
    base_type: str
    ptr_depth: int
    is_array: bool
    is_volatile: bool
    is_const: bool
    is_char_array: bool

    def extern_line(self) -> str:
        if self.raw_type.endswith("*"):
            return f"extern {self.raw_type} {self.name}{self.array_suffix};"
        return f"extern {self.raw_type} {self.name}{self.array_suffix};"


@dataclass
class RewriteResult:
    """Result of processing a single C source file."""

    rel_path: str
    changed: bool
    new_text: str
    rewrites: int = 0
    casts_removed: int = 0
    defines_removed: int = 0
    added_decls: list[str] = field(default_factory=list)
    symbols_used: list[str] = field(default_factory=list)
    unnamed: list[tuple[str, int]] = field(default_factory=list)
    missing_links: list[tuple[str, str, int]] = field(default_factory=list)


@dataclass
class ProjectIndex:
    """Precomputed project metadata, PE ranges, link definitions, and declarations."""

    root: Path
    config: ToolConfig
    target_to_mod: dict[str, str]
    mod_to_target: dict[str, str]
    mod_defines: dict[str, frozenset[str]]
    ranges: dict[str, AddressRange]
    rows_by_mod: dict[str, list[DataRow]]
    starts_by_mod: dict[str, list[int]]
    name_vas_by_mod: dict[str, dict[str, set[int]]]
    file_mods: dict[str, set[str]]
    exact_funcs_by_file: dict[str, dict[str, set[str]]]
    link_files: dict[str, set[Path]]
    link_defs: dict[str, dict[str, DeclInfo]]
    header_decls: dict[str, list[DeclInfo]]
    data_type_by_name: dict[str, str]


def find_project_root(start: Path) -> Path:
    """Walk up from *start* until a directory containing rebrew-project.toml is found."""
    cur = start.resolve()
    if cur.is_file():
        cur = cur.parent
    for candidate in (cur, *cur.parents):
        if (candidate / "rebrew-project.toml").is_file():
            return candidate
    raise FileNotFoundError(f"rebrew-project.toml not found above {start}")


def load_tool_config(script_path: Path | None = None) -> ToolConfig:
    """Load committed JSON configuration located beside this script."""
    base = (script_path or Path(__file__)).resolve()
    cfg_path = base.with_suffix(".json")
    raw: dict[str, Any] = {}
    if cfg_path.is_file():
        raw = json.loads(cfg_path.read_text(encoding="utf-8"))
    return ToolConfig(
        stub_dirs={str(k): str(v) for k, v in raw.get("stub_dirs", {}).items()},
        preserve_exact_modules=frozenset(raw.get("preserve_exact_modules", ["SERVER", "SERVERDE"])),
        module_priority=tuple(
            raw.get("module_priority", ["GOLDTL", "GOLD", "SERVER", "GOLDDE", "SERVERDE"])
        ),
        skip_files=frozenset(raw.get("skip_files", [])),
        skip_sites={
            str(k): frozenset(str(x).lower() for x in v)
            for k, v in raw.get("skip_sites", {}).items()
        },
    )


def normalize_c_type(type_str: str) -> tuple[str, int, bool, bool]:
    """Normalize a C type string into (base_without_cv, ptr_depth, is_volatile, is_const)."""
    s = re.sub(r"\s+", " ", type_str.strip())
    is_volatile = bool(re.search(r"\bvolatile\b", s))
    is_const = bool(re.search(r"\bconst\b", s))
    s = re.sub(r"\b(?:const|volatile|__cdecl|__stdcall|__fastcall)\b", "", s)
    s = re.sub(r"\s+", " ", s).strip()
    ptr_depth = 0
    while s.endswith("*"):
        ptr_depth += 1
        s = s[:-1].rstrip()
    # Canonicalize signed/unsigned integer spellings
    words = s.split()
    if words == ["unsigned"]:
        words = ["unsigned", "int"]
    elif words == ["signed"]:
        words = ["int"]
    elif words == ["signed", "int"]:
        words = ["int"]
    elif words == ["signed", "short"]:
        words = ["short"]
    elif words == ["short", "int"]:
        words = ["short"]
    elif words == ["unsigned", "short", "int"]:
        words = ["unsigned", "short"]
    elif words == ["long", "int"]:
        words = ["long"]
    elif words == ["unsigned", "long", "int"]:
        words = ["unsigned", "long"]
    elif words == ["unsigned", "char"]:
        words = ["unsigned", "char"]
    base = " ".join(words)
    return base, ptr_depth, is_volatile, is_const


def is_builtin_c_type(type_str: str) -> bool:
    """Return True if *type_str* uses only C89 builtin keywords, pointers, and array bounds."""
    stripped = re.sub(r"\[[^\]]*\]", "", type_str)
    stripped = stripped.replace("*", " ")
    words = stripped.split()
    if not words:
        return False
    return all(w in BUILTIN_BASE_WORDS for w in words)


def parse_decl_info(name: str, type_str: str, array_suffix: str) -> DeclInfo:
    """Build a normalized DeclInfo from parsed variable type and array suffix."""
    raw_type = re.sub(r"\s+", " ", type_str.strip())
    suffix = array_suffix.strip()
    is_array = bool(suffix)
    if "[" in raw_type:
        idx = raw_type.index("[")
        if not suffix:
            suffix = raw_type[idx:].strip()
        raw_type = raw_type[:idx].strip()
        is_array = True
    base, ptr_depth, is_volatile, is_const = normalize_c_type(raw_type)
    is_char_array = (
        is_array
        and ptr_depth == 0
        and suffix.count("[") == 1
        and base in ("char", "unsigned char", "signed char")
    )
    return DeclInfo(
        name=name,
        raw_type=raw_type,
        array_suffix=suffix,
        base_type=base,
        ptr_depth=ptr_depth,
        is_array=is_array,
        is_volatile=is_volatile,
        is_const=is_const,
        is_char_array=is_char_array,
    )


def parse_pe_range(bin_path: Path) -> AddressRange | None:
    """Extract image and data section VA bounds from a PE binary using LIEF."""
    if not bin_path.is_file():
        return None
    pe = lief.parse(str(bin_path))
    if pe is None:
        return None
    lo = int(pe.optional_header.imagebase)
    hi = lo + int(pe.optional_header.sizeof_image)
    text_sec = next((s for s in pe.sections if s.name == ".text"), None)
    data_lo = lo + int(text_sec.virtual_address) + int(text_sec.virtual_size) if text_sec else lo
    iat = pe.data_directory(lief.PE.DataDirectory.TYPES.IAT)
    iat_lo = lo + int(iat.rva) if iat and iat.size else 0
    iat_hi = iat_lo + int(iat.size) if iat and iat.size else 0
    return AddressRange(lo, hi, data_lo, iat_lo, iat_hi)


def _extract_file_defs(path: Path) -> dict[str, DeclInfo]:
    """Parse file-scope non-extern definitions from one C file."""
    defs: dict[str, DeclInfo] = {}
    try:
        text = path.read_text(encoding="latin-1")
    except OSError:
        return defs
    for var in find_extern_variables(text, include_definitions=True):
        if var.is_definition:
            defs.setdefault(var.name, parse_decl_info(var.name, var.type_str, var.array_suffix))
    return defs


def build_project_index(root: Path, tool_cfg: ToolConfig) -> ProjectIndex:
    """Load metadata, PE ranges, link symbol definitions, and header declarations."""
    proj_toml = read_config(root)
    targets_cfg = targets_table(proj_toml)

    target_to_mod: dict[str, str] = {}
    mod_to_target: dict[str, str] = {}
    mod_defines: dict[str, frozenset[str]] = {}
    ranges: dict[str, AddressRange] = {}

    for tname, tdata in targets_cfg.items():
        if not isinstance(tdata, dict):
            continue
        mod = str(tdata.get("module") or tname)
        target_to_mod[tname] = mod
        mod_to_target[mod] = tname
        mod_defines[mod] = frozenset(str(d) for d in (tdata.get("defines") or []))
        bin_rel = tdata.get("binary")
        if bin_rel:
            rng = parse_pe_range(root / str(bin_rel))
            if rng is not None:
                ranges[mod] = rng

    # Load data metadata
    data_meta = load_data_metadata(root, deepcopy=False)
    rows_by_mod: dict[str, list[DataRow]] = defaultdict(list)
    name_vas_by_mod: dict[str, dict[str, set[int]]] = defaultdict(lambda: defaultdict(set))
    data_type_by_name: dict[str, str] = {}

    for (mod, va), fields in data_meta.items():
        sk = str(fields.get("storage_kind") or "object")
        if sk in ("span", "import"):
            continue
        name = str(fields.get("name") or "")
        ls = str(fields.get("link_symbol") or "")
        link_c = ls[1:] if ls.startswith("_") and is_safe_c_ident(ls[1:]) else ""
        if not (is_safe_c_ident(name) or link_c):
            continue
        explicit_size = int(fields.get("size") or 0)
        c_type = str(fields.get("type") or "").strip()
        row = DataRow(
            module=mod,
            va=va,
            explicit_size=explicit_size,
            name=name if is_safe_c_ident(name) else "",
            link_c_name=link_c,
            c_type=c_type,
            storage_kind=sk,
        )
        rows_by_mod[mod].append(row)
        if row.name:
            name_vas_by_mod[mod][row.name].add(va)
            if c_type and row.name not in data_type_by_name:
                data_type_by_name[row.name] = c_type
        if row.link_c_name:
            name_vas_by_mod[mod][row.link_c_name].add(va)
            if c_type and row.link_c_name not in data_type_by_name:
                data_type_by_name[row.link_c_name] = c_type

    for mod, rows in rows_by_mod.items():
        rows.sort(key=lambda r: (r.va, r.name))
        if mod not in ranges and rows:
            lo = min(r.va for r in rows) & ~0xFFFF
            hi = max(r.va + max(r.explicit_size, 1) for r in rows) + 0x10000
            ranges[mod] = AddressRange(lo, hi, lo, 0, 0)

    starts_by_mod = {mod: [r.va for r in rows] for mod, rows in rows_by_mod.items()}

    # Load function metadata
    func_meta = load_metadata(root, deepcopy=False)
    file_mods: dict[str, set[str]] = defaultdict(set)
    exact_funcs_by_file: dict[str, dict[str, set[str]]] = defaultdict(lambda: defaultdict(set))
    for (mod, _va), fields in func_meta.items():
        rel = fields.get("file")
        if not rel:
            continue
        file_mods[str(rel)].add(mod)
        if fields.get("status") == "EXACT" and fields.get("name"):
            exact_funcs_by_file[str(rel)][str(fields["name"])].add(mod)

    # Compute linked sources and defined globals per linked target
    link_files: dict[str, set[Path]] = {}
    link_defs: dict[str, dict[str, DeclInfo]] = {}
    parsed_defs_cache: dict[Path, dict[str, DeclInfo]] = {}

    for tname, mod in target_to_mod.items():
        # Only targets with a link (has stub_dirs entry or is server / has raw_link or has sources)
        tdata = targets_cfg.get(tname, {})
        has_link = (
            tname in tool_cfg.stub_dirs
            or bool(tdata.get("raw_link"))
            or mod in ("SERVER", "SERVERDE")
        )
        if not has_link:
            continue
        try:
            cfg = load_config(root, target=tname)
            own, _ = collect_target_sources(cfg, target_module(cfg) or mod)
            src_paths = {p.resolve() for p in own}
        except (OSError, ValueError):
            src_paths = {
                (root / rel).resolve()
                for rel, mods in file_mods.items()
                if mod in mods and (root / rel).is_file()
            }
        link_files[tname] = src_paths
        all_paths = list(src_paths)
        stub_rel = tool_cfg.stub_dirs.get(tname)
        if stub_rel and (root / stub_rel).is_dir():
            all_paths.extend(sorted((root / stub_rel).glob("*.c")))
        defs: dict[str, DeclInfo] = {}
        for p in all_paths:
            rp = p.resolve()
            file_defs = parsed_defs_cache.get(rp)
            if file_defs is None:
                file_defs = _extract_file_defs(rp)
                parsed_defs_cache[rp] = file_defs
            for nm, info in file_defs.items():
                defs.setdefault(nm, info)
        link_defs[tname] = defs

    # Scan project headers for canonical extern declarations
    header_decls: dict[str, list[DeclInfo]] = defaultdict(list)
    src_dir = root / "src"
    if src_dir.is_dir():
        for h in sorted(src_dir.rglob("*.h")):
            try:
                htext = h.read_text(encoding="latin-1")
            except OSError:
                continue
            for var in find_extern_variables(htext, include_definitions=False):
                header_decls[var.name].append(
                    parse_decl_info(var.name, var.type_str, var.array_suffix)
                )

    return ProjectIndex(
        root=root,
        config=tool_cfg,
        target_to_mod=target_to_mod,
        mod_to_target=mod_to_target,
        mod_defines=mod_defines,
        ranges=ranges,
        rows_by_mod=rows_by_mod,
        starts_by_mod=starts_by_mod,
        name_vas_by_mod=name_vas_by_mod,
        file_mods=file_mods,
        exact_funcs_by_file=exact_funcs_by_file,
        link_files=link_files,
        link_defs=link_defs,
        header_decls=header_decls,
        data_type_by_name=data_type_by_name,
    )


# ---------------------------------------------------------------------------
# Preprocessor condition evaluator
# ---------------------------------------------------------------------------


def _eval_pp_expr(expr: str, defined_set: frozenset[str]) -> bool | None:
    """Evaluate a simple C #if expression over defined(NAME) / NAME / ! / && / ||.

    Returns None when the expression depends on unknown non-REBREW macros.
    """
    cleaned = COMMENT_RE.sub(" ", expr).strip()
    tokens = re.findall(r"defined\s*\(\s*[A-Za-z_]\w*\s*\)|defined\s+[A-Za-z_]\w*|&&|\|\||!|\(|\)|[A-Za-z_]\w*|0[xX][0-9a-fA-F]+|\d+", cleaned)
    if not tokens:
        return None
    pos = 0

    def peek() -> str | None:
        return tokens[pos] if pos < len(tokens) else None

    def parse_or() -> bool | None:
        left = parse_and()
        while peek() == "||":
            nonlocal pos
            pos += 1
            right = parse_and()
            if left is True or right is True:
                left = True
            elif left is False and right is False:
                left = False
            else:
                left = None
        return left

    def parse_and() -> bool | None:
        left = parse_unary()
        while peek() == "&&":
            nonlocal pos
            pos += 1
            right = parse_unary()
            if left is False or right is False:
                left = False
            elif left is True and right is True:
                left = True
            else:
                left = None
        return left

    def parse_unary() -> bool | None:
        nonlocal pos
        if peek() == "!":
            pos += 1
            val = parse_unary()
            return None if val is None else (not val)
        if peek() == "(":
            pos += 1
            val = parse_or()
            if peek() == ")":
                pos += 1
            return val
        tok = peek()
        if tok is None:
            return None
        pos += 1
        m = re.fullmatch(r"defined\s*\(?\s*([A-Za-z_]\w*)\s*\)?", tok)
        if m:
            sym = m.group(1)
            if sym.startswith("REBREW_") or sym == "__clang__":
                return sym in defined_set
            return None
        if re.fullmatch(r"0[xX][0-9a-fA-F]+|\d+", tok):
            return int(tok, 0) != 0
        if tok.startswith("REBREW_") or tok == "__clang__":
            return tok in defined_set
        return None

    res = parse_or()
    if pos != len(tokens):
        return None
    return res


def compute_line_active_modules(
    lines: list[str],
    file_mods: frozenset[str],
    mod_defines: dict[str, frozenset[str]],
) -> list[frozenset[str]]:
    """Return the active target module set for each 0-indexed line of *lines*."""
    # Stack entries: (parent_active, current_active, taken_so_far, is_known_condition)
    stack: list[tuple[frozenset[str], frozenset[str], frozenset[str], bool]] = []
    result: list[frozenset[str]] = []
    cur = file_mods

    for line in lines:
        m = PREPROC_LINE_RE.match(line)
        if m:
            directive, rest = m.group(1), m.group(2).strip()
            if directive in ("if", "ifdef", "ifndef"):
                if directive == "ifdef":
                    expr = f"defined({rest.split()[0]})" if rest.split() else ""
                elif directive == "ifndef":
                    expr = f"!defined({rest.split()[0]})" if rest.split() else ""
                else:
                    expr = rest
                known_any = False
                branch: set[str] = set()
                for mod in cur:
                    ev = _eval_pp_expr(expr, mod_defines.get(mod, frozenset()))
                    if ev is not None:
                        known_any = True
                    if ev is not False:
                        branch.add(mod)
                branch_fs = frozenset(branch)
                taken = branch_fs if known_any else frozenset()
                stack.append((cur, branch_fs, taken, known_any))
                cur = branch_fs
            elif directive == "elif" and stack:
                parent, _prev, taken, was_known = stack.pop()
                remaining = parent - taken if was_known else parent
                known_any = was_known
                branch = set()
                for mod in remaining:
                    ev = _eval_pp_expr(rest, mod_defines.get(mod, frozenset()))
                    if ev is not None:
                        known_any = True
                    if ev is not False:
                        branch.add(mod)
                branch_fs = frozenset(branch)
                new_taken = (taken | branch_fs) if known_any else frozenset()
                stack.append((parent, branch_fs, new_taken, known_any))
                cur = branch_fs
            elif directive == "else" and stack:
                parent, _prev, taken, was_known = stack.pop()
                branch_fs = (parent - taken) if was_known else parent
                stack.append((parent, branch_fs, parent, was_known))
                cur = branch_fs
            elif directive == "endif" and stack:
                parent, _prev, _taken, _known = stack.pop()
                cur = parent
            result.append(cur)
        else:
            result.append(cur)
    return result


# ---------------------------------------------------------------------------
# Include closure and declaration helpers
# ---------------------------------------------------------------------------


def resolve_local_include(path: Path, inc: str, root: Path) -> Path | None:
    """Resolve a quoted #include against the file's directory and project include dirs."""
    for base in (path.parent, root / "src/Develop", root / "src", root / "references/zlib-1.1.3"):
        cand = (base / inc).resolve()
        if cand.is_file():
            return cand
    return None


def _header_line_active_modules(
    lines: list[str],
    file_mods: frozenset[str],
    mod_defines: dict[str, frozenset[str]],
    c_defined_macros: frozenset[str],
) -> list[frozenset[str]]:
    """Evaluate #if guards in a header or source, treating unknown opt-in #if defined(X) as False."""
    # Detect top-of-file include guard `#ifndef GUARD_H`
    guard_name: str | None = None
    for ln in lines[:40]:
        gm = re.match(r"^\s*#\s*ifndef\s+([A-Za-z_]\w*)\s*$", ln)
        if gm:
            guard_name = gm.group(1)
            break

    def _eval_strict(expr: str, defined_set: frozenset[str]) -> bool | None:
        cleaned = COMMENT_RE.sub(" ", expr).strip()
        # Allow standard include guard `#ifndef FOO_H` to pass
        if guard_name and cleaned == f"!defined({guard_name})":
            return True
        tokens = re.findall(
            r"defined\s*\(\s*[A-Za-z_]\w*\s*\)|defined\s+[A-Za-z_]\w*|&&|\|\||!|\(|\)|[A-Za-z_]\w*|0[xX][0-9a-fA-F]+|\d+",
            cleaned,
        )
        if not tokens:
            return None
        pos = 0

        def peek() -> str | None:
            return tokens[pos] if pos < len(tokens) else None

        def parse_or() -> bool | None:
            left = parse_and()
            while peek() == "||":
                nonlocal pos
                pos += 1
                right = parse_and()
                if left is True or right is True:
                    left = True
                elif left is False and right is False:
                    left = False
                else:
                    left = None
            return left

        def parse_and() -> bool | None:
            left = parse_unary()
            while peek() == "&&":
                nonlocal pos
                pos += 1
                right = parse_unary()
                if left is False or right is False:
                    left = False
                elif left is True and right is True:
                    left = True
                else:
                    left = None
            return left

        def parse_unary() -> bool | None:
            nonlocal pos
            if peek() == "!":
                pos += 1
                val = parse_unary()
                return None if val is None else (not val)
            if peek() == "(":
                pos += 1
                val = parse_or()
                if peek() == ")":
                    pos += 1
                return val
            tok = peek()
            if tok is None:
                return None
            pos += 1
            m = re.fullmatch(r"defined\s*\(?\s*([A-Za-z_]\w*)\s*\)?", tok)
            if m:
                sym = m.group(1)
                if sym == guard_name:
                    return False
                return sym in defined_set
            if re.fullmatch(r"0[xX][0-9a-fA-F]+|\d+", tok):
                return int(tok, 0) != 0
            return tok in defined_set

        res = parse_or()
        return res if pos == len(tokens) else None

    stack: list[tuple[frozenset[str], frozenset[str], frozenset[str], bool]] = []
    result: list[frozenset[str]] = []
    cur = file_mods
    for line in lines:
        m = PREPROC_LINE_RE.match(line)
        if m:
            directive, rest = m.group(1), m.group(2).strip()
            if directive in ("if", "ifdef", "ifndef"):
                if directive == "ifdef":
                    expr = f"defined({rest.split()[0]})" if rest.split() else ""
                elif directive == "ifndef":
                    expr = f"!defined({rest.split()[0]})" if rest.split() else ""
                else:
                    expr = rest
                branch: set[str] = set()
                known_any = False
                for mod in cur:
                    dset = mod_defines.get(mod, frozenset()) | c_defined_macros
                    ev = _eval_strict(expr, dset)
                    if ev is not None:
                        known_any = True
                    if ev is True:
                        branch.add(mod)
                branch_fs = frozenset(branch)
                taken = branch_fs if known_any else frozenset()
                stack.append((cur, branch_fs, taken, known_any))
                cur = branch_fs
            elif directive == "elif" and stack:
                parent, _prev, taken, was_known = stack.pop()
                remaining = parent - taken if was_known else parent
                branch = set()
                known_any = was_known
                for mod in remaining:
                    dset = mod_defines.get(mod, frozenset()) | c_defined_macros
                    ev = _eval_strict(rest, dset)
                    if ev is not None:
                        known_any = True
                    if ev is True:
                        branch.add(mod)
                branch_fs = frozenset(branch)
                new_taken = (taken | branch_fs) if known_any else frozenset()
                stack.append((parent, branch_fs, new_taken, known_any))
                cur = branch_fs
            elif directive == "else" and stack:
                parent, _prev, taken, was_known = stack.pop()
                branch_fs = (parent - taken) if was_known else parent
                stack.append((parent, branch_fs, parent, was_known))
                cur = branch_fs
            elif directive == "endif" and stack:
                parent, _prev, _taken, _known = stack.pop()
                cur = parent
            result.append(cur)
        else:
            result.append(cur)
    return result


def collect_tu_context(
    path: Path,
    text: str,
    root: Path,
    file_mods: frozenset[str],
    mod_defines: dict[str, frozenset[str]],
) -> tuple[dict[str, tuple[DeclInfo, frozenset[str]]], set[str]]:
    """Collect active file-scope declarations (with active module sets) and typedef/struct names."""
    decls: dict[str, tuple[DeclInfo, frozenset[str]]] = {}
    type_names: set[str] = set()
    seen: set[Path] = set()
    c_defined_macros = frozenset(
        re.findall(r"^\s*#\s*define\s+([A-Za-z_]\w*)\b", text, re.M)
    )

    def visit(cur_path: Path, cur_text: str, active_parent: frozenset[str]) -> None:
        rp = cur_path.resolve()
        if rp in seen:
            return
        seen.add(rp)
        cur_lines = cur_text.splitlines(keepends=True)
        cur_line_mods = _header_line_active_modules(
            cur_lines, active_parent, mod_defines, c_defined_macros
        )
        no_comments = COMMENT_RE.sub(" ", cur_text)
        for m in TYPEDEF_NAME_RE.finditer(no_comments):
            type_names.add(m.group(1))
        for m in STRUCT_TAG_RE.finditer(no_comments):
            type_names.add(m.group(1))
        for li, ln in enumerate(cur_lines):
            inc_m = INCLUDE_RE.match(ln)
            if inc_m and cur_line_mods[li]:
                target = resolve_local_include(cur_path, inc_m.group(1), root)
                if target is not None:
                    try:
                        visit(target, target.read_text(encoding="latin-1"), cur_line_mods[li])
                    except OSError:
                        pass
        for var in find_extern_variables(cur_text, include_definitions=True):
            lidx = max(0, min(var.line - 1, len(cur_line_mods) - 1)) if cur_line_mods else 0
            vmods = cur_line_mods[lidx] if cur_line_mods else active_parent
            if not vmods:
                continue
            info = parse_decl_info(var.name, var.type_str, var.array_suffix)
            if var.name in decls:
                prev_info, prev_mods = decls[var.name]
                decls[var.name] = (prev_info, prev_mods | vmods)
            else:
                decls[var.name] = (info, vmods)

    visit(path, text, file_mods)
    return decls, type_names


def choose_decl_for_symbol(
    sym: str,
    active_mods: frozenset[str],
    tu_decls: dict[str, tuple[DeclInfo, frozenset[str]]],
    tu_types: set[str],
    index: ProjectIndex,
    active_links: list[str],
) -> tuple[DeclInfo | None, bool]:
    """Return (DeclInfo | None, needs_extern_declaration) for *sym* in this TU."""
    if sym in tu_decls:
        existing_info, existing_mods = tu_decls[sym]
        if active_mods <= existing_mods:
            return existing_info, False
        # Declared for some modules in the TU, missing for others: hoist only if builtin
        if is_builtin_c_type(existing_info.raw_type):
            return existing_info, True
        return None, False

    # 1. Try rebrew-data.toml type if it is a safe C89 builtin type (or typedef in TU)
    candidates: list[DeclInfo] = []
    dt = index.data_type_by_name.get(sym, "")
    if dt:
        d = parse_decl_info(sym, dt, "")
        candidates.append(d)

    # 2. Try defining C file's type from link_defs
    for tname in active_links:
        ld = index.link_defs.get(tname, {}).get(sym)
        if ld is not None:
            candidates.append(ld)
            break

    # 3. Try unanimous project header declaration
    hlist = index.header_decls.get(sym, [])
    if hlist:
        sigs = {(h.base_type, h.ptr_depth, h.is_array, h.is_volatile) for h in hlist}
        if len(sigs) == 1:
            candidates.append(hlist[0])

    for cand in candidates:
        # Reject function-pointer types or multi-dimensional arrays without full bounds in extern
        if "(" in cand.raw_type or ")" in cand.raw_type:
            continue
        if cand.array_suffix.count("[") > 1 and "[]" in cand.array_suffix:
            continue
        if is_builtin_c_type(cand.raw_type):
            return cand, True

    return parse_decl_info(sym, "char", "[]"), True


# ---------------------------------------------------------------------------
# Address lookup & expression formatting
# ---------------------------------------------------------------------------


def lookup_data_row(index: ProjectIndex, mod: str, va: int) -> tuple[DataRow, int] | None:
    """Find the exact or containing named DataRow for (mod, va)."""
    rows = index.rows_by_mod.get(mod)
    starts = index.starts_by_mod.get(mod)
    if not rows or not starts:
        return None
    idx = bisect.bisect_right(starts, va) - 1
    if idx < 0:
        return None
    # Check exact hit first (multiple rows could share a VA, pick non-literal object first)
    exact_matches: list[DataRow] = []
    j = idx
    while j >= 0 and rows[j].va == va:
        exact_matches.append(rows[j])
        j -= 1
    if exact_matches:
        exact_matches.sort(key=lambda r: (r.storage_kind == "literal", r.storage_kind == "alias", r.name))
        return exact_matches[0], 0
    # Interior hit: only rows with explicit_size > 1
    while idx >= 0:
        r = rows[idx]
        if r.explicit_size > 1 and va < r.va + r.explicit_size:
            return r, va - r.va
        if va - r.va > 0x200000:
            break
        idx -= 1
    return None


def resolve_va(
    index: ProjectIndex,
    va: int,
    active_mods: frozenset[str],
    file_links: list[str],
    rel_path: str,
    extra_mod_vas: dict[str, int] | None = None,
) -> tuple[str, int, str] | tuple[None, int, str | None]:
    """Resolve raw address *va* in *active_mods*.

    Returns:
      (sym, offset, prim_mod) when resolvable and defined in all active links.
      (None, -1, prim_mod) when *va* is in data range but has NO row (unnamed).
      (None, -2, missing_info) when named in rebrew-data.toml but missing from a link.
      (None, 0, None) when *va* is not a data address (e.g. code, IAT, small int).
    """
    skip_set = index.config.skip_sites.get(rel_path, frozenset())
    if f"0x{va:x}" in skip_set or f"0x{va:08x}" in skip_set:
        return None, 0, None

    prim = next((m for m in index.config.module_priority if m in active_mods), None)
    if prim is None:
        return None, 0, None

    rng = index.ranges.get(prim)
    if rng is None or not rng.contains_data(va):
        return None, 0, None

    hit = lookup_data_row(index, prim, va)
    if hit is None:
        return None, -1, prim

    row, offset = hit
    active_links = [t for t in file_links if index.target_to_mod.get(t) in active_mods]

    candidates = [c for c in (row.name, row.link_c_name) if c and is_safe_c_ident(c)]
    chosen: str | None = None
    missing_targets: list[str] = []

    for cand in candidates:
        # Check cross-module VA consistency if we know another module's VA (e.g. from selector macro)
        conflict = False
        if extra_mod_vas:
            for other_mod, other_va in extra_mod_vas.items():
                if other_mod == prim:
                    continue
                known_vas = index.name_vas_by_mod.get(other_mod, {}).get(cand)
                if known_vas and other_va not in known_vas:
                    # Allow interior offset match if exact offset matches
                    other_hit = lookup_data_row(index, other_mod, other_va)
                    if not (other_hit and other_hit[0].name == cand and other_hit[1] == offset):
                        conflict = True
                        break
        if conflict:
            continue
        if not active_links:
            if row.storage_kind != "literal":
                chosen = cand
                break
            continue
        missing = [t for t in active_links if cand not in index.link_defs.get(t, {})]
        if not missing:
            chosen = cand
            break
        missing_targets = missing

    if chosen is None:
        if row.storage_kind == "literal":
            return None, 0, None
        primary_cand = candidates[0] if candidates else ""
        miss_tag = f"{missing_targets[0]}:{primary_cand}" if missing_targets and primary_cand else None
        return None, -2, miss_tag

    return chosen, offset, prim


def _types_match(cast_type: str, decl: DeclInfo, *, for_deref: bool) -> bool:
    """Return True if a cast to pointer-to-*cast_type* matches *decl* cleanly."""
    c_base, c_ptr, c_vol, c_const = normalize_c_type(cast_type)
    if c_ptr < 1:
        return False
    target_ptr = c_ptr - 1
    if c_vol and not decl.is_volatile:
        return False
    if decl.is_const and not c_const:
        return False
    if decl.is_array:
        if decl.array_suffix.count("[") > 1:
            return False
        return c_base == decl.base_type and target_ptr == decl.ptr_depth
    return c_base == decl.base_type and target_ptr == decl.ptr_depth


def format_replacement(
    cast_type: str,
    is_deref: bool,
    sym: str,
    offset: int,
    decl: DeclInfo,
    *,
    allow_strip_cast: bool = True,
) -> tuple[str, bool]:
    """Format the C replacement expression and whether the cast was eliminated.

    *cast_type* is the pointer type inside ``(cast_type) 0xVA``, e.g. ``int *`` or ``char*``.
    """
    ct = re.sub(r"\s+", " ", cast_type.strip())
    if offset == 0:
        matched = allow_strip_cast and _types_match(ct, decl, for_deref=is_deref)
        if is_deref:
            if matched:
                if decl.is_array:
                    return f"{sym}[0]", True
                return sym, True
            if decl.is_array:
                return f"*({ct}) {sym}", False
            return f"*({ct}) &{sym}", False
        else:
            if matched:
                if decl.is_array:
                    return sym, True
                return f"&{sym}", True
            if decl.is_array:
                return f"({ct}) {sym}", False
            return f"({ct}) &{sym}", False
    else:
        base_ptr = sym if decl.is_char_array else (f"(char*) {sym}" if decl.is_array else f"(char*) &{sym}")
        off_expr = f"({base_ptr} + {offset:#x})"
        if is_deref:
            return f"*({ct}) {off_expr}", False
        c_base, c_ptr, c_vol, _ = normalize_c_type(ct)
        if allow_strip_cast and decl.is_char_array and c_ptr == 1 and c_base == decl.base_type and not c_vol:
            return off_expr, True
        return f"({ct}) {off_expr}", False


def _pad_ident_boundaries(raw: bytes, start: int, end: int, repl: str) -> bytes:
    """Ensure replacing raw[start:end] with *repl* does not merge adjacent C tokens."""
    out = repl
    if start > 0 and out and (chr(raw[start - 1]).isalnum() or raw[start - 1] == ord("_")):
        if out[0].isalnum() or out[0] == "_":
            out = " " + out
    if end < len(raw) and out and (chr(raw[end]).isalnum() or raw[end] == ord("_")):
        if out[-1].isalnum() or out[-1] == "_":
            out = out + " "
    return out.encode("utf-8")


# ---------------------------------------------------------------------------
# Preprocessor block cleanup
# ---------------------------------------------------------------------------


def _cleanup_empty_pp_blocks(lines: list[str]) -> list[str]:
    """Remove #if/#elif/#else/#endif blocks whose bodies contain only whitespace/comments."""
    changed = True
    cur = list(lines)
    while changed:
        changed = False
        stack: list[tuple[int, list[int]]] = []
        to_delete: set[int] = set()
        for i, line in enumerate(cur):
            m = PREPROC_LINE_RE.match(line)
            if not m:
                continue
            d = m.group(1)
            if d in ("if", "ifdef", "ifndef"):
                stack.append((i, [i]))
            elif d in ("elif", "else") and stack:
                stack[-1][1].append(i)
            elif d == "endif" and stack:
                start_idx, dir_lines = stack.pop()
                dir_set = set(dir_lines) | {i}
                # Check if every non-directive line between start_idx and i is blank or pure comment
                body_lines = [cur[k] for k in range(start_idx, i + 1) if k not in dir_set]
                stripped_body = COMMENT_RE.sub("", "".join(body_lines)).strip()
                if not stripped_body:
                    # Also ensure no nested unremoved directives exist
                    has_other_dir = any(
                        re.match(r"^\s*#", cur[k]) and k not in dir_set
                        for k in range(start_idx, i + 1)
                    )
                    if not has_other_dir:
                        for k in range(start_idx, i + 1):
                            to_delete.add(k)
        if to_delete:
            cur = [line for idx, line in enumerate(cur) if idx not in to_delete]
            changed = True
    return cur


# ---------------------------------------------------------------------------
# Pass A: Edition-selector function-like macros (e.g. SYSMSG_ADDRESS(tl, de, gold))
# ---------------------------------------------------------------------------


def _find_selector_macros(
    lines: list[str], line_mods: list[frozenset[str]]
) -> dict[str, tuple[list[str], dict[str, int], list[int]]]:
    """Detect function-like macros that select an argument by edition.

    Returns mapping: macro_name -> (param_names, mod_to_param_index, def_line_indices).
    """
    raw_defs: dict[str, list[tuple[int, list[str], str, frozenset[str]]]] = defaultdict(list)
    for i, line in enumerate(lines):
        m = DEFINE_SELECTOR_RE.match(line)
        if not m:
            continue
        name = m.group(1)
        params = [p.strip() for p in m.group(2).split(",")]
        body = m.group(3).strip()
        if len(params) >= 2 and body in params:
            raw_defs[name].append((i, params, body, line_mods[i]))

    selectors: dict[str, tuple[list[str], dict[str, int], list[int]]] = {}
    for name, entries in raw_defs.items():
        if len(entries) < 2:
            continue
        param_lens = {len(e[1]) for e in entries}
        if len(param_lens) != 1:
            continue
        mod_map: dict[str, int] = {}
        line_idxs: list[int] = []
        for idx, params, body, mods in entries:
            p_idx = params.index(body)
            line_idxs.append(idx)
            for mod in mods:
                mod_map[mod] = p_idx
        if mod_map:
            selectors[name] = (entries[0][1], mod_map, line_idxs)
    return selectors


def _resolve_macro_arg_va(
    arg: str, plain_macros: dict[str, dict[str, int]], mod: str
) -> int | None:
    s = arg.strip()
    m = PLAIN_HEX_TOKEN_RE.match(s)
    if m:
        return int(m.group(1), 16)
    if is_safe_c_ident(s) and s in plain_macros:
        return plain_macros[s].get(mod)
    return None


def _split_macro_args(s: str, start_paren: int) -> tuple[list[str], int] | None:
    """Parse balanced (...) arguments starting at *start_paren*."""
    if start_paren >= len(s) or s[start_paren] != "(":
        return None
    depth = 1
    i = start_paren + 1
    args: list[str] = []
    cur: list[str] = []
    while i < len(s) and depth > 0:
        ch = s[i]
        if ch == "(":
            depth += 1
            cur.append(ch)
        elif ch == ")":
            depth -= 1
            if depth == 0:
                args.append("".join(cur).strip())
                return args, i + 1
            cur.append(ch)
        elif ch == "," and depth == 1:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
        i += 1
    return None


# ---------------------------------------------------------------------------
# Core file rewriter
# ---------------------------------------------------------------------------


def _find_plain_hex_macros(
    lines: list[str], line_mods: list[frozenset[str]]
) -> tuple[dict[str, dict[str, int]], dict[str, list[int]]]:
    """Find #define NAME 0xVA lines and which modules each definition serves."""
    defs: dict[str, dict[str, int]] = defaultdict(dict)
    def_lines: dict[str, list[int]] = defaultdict(list)
    non_hex_defs: set[str] = set()
    any_def_re = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\b")

    for i, line in enumerate(lines):
        dm = any_def_re.match(line)
        if not dm:
            continue
        name = dm.group(1)
        m = DEFINE_PLAIN_HEX_RE.match(line)
        if m:
            va = int(m.group(2), 16)
            for mod in line_mods[i]:
                defs[name][mod] = va
            def_lines[name].append(i)
        else:
            non_hex_defs.add(name)

    for nm in non_hex_defs:
        defs.pop(nm, None)
        def_lines.pop(nm, None)
    return defs, def_lines


def _byte_offset_to_line(text_bytes: bytes, byte_pos: int) -> int:
    return text_bytes.count(b"\n", 0, byte_pos)


def _enclosing_func_preserves_exact(
    func_name: str,
    active_mods: frozenset[str],
    exact_funcs: dict[str, set[str]],
    preserve_exact: frozenset[str],
) -> bool:
    if not func_name:
        return False
    exact_mods = exact_funcs.get(func_name)
    if not exact_mods:
        return False
    return bool(active_mods & exact_mods & preserve_exact)


def _cast_pointer_type(cast_node: Any, parsed: bytes) -> str | None:
    """Return the pointer type text if *cast_node* is a non-function pointer cast."""
    kind = cast_node.child_by_field_name("type")
    if kind is None:
        return None
    decl = kind.child_by_field_name("declarator")
    if decl is None or decl.type != "abstract_pointer_declarator":
        return None
    type_txt = node_text(kind, parsed).strip()
    if "(" in type_txt or ")" in type_txt:
        return None
    return type_txt


def _unwrap_parens(node: Any) -> Any:
    while node is not None and node.type == "parenthesized_expression":
        inner = next((c for c in node.named_children), None)
        if inner is None:
            break
        node = inner
    return node


def _deref_ancestor(cast_node: Any) -> Any | None:
    """Return enclosing unary ``*`` pointer_expression if *cast_node* is directly dereferenced."""
    cur = cast_node
    parent = cur.parent
    while parent is not None and parent.type == "parenthesized_expression":
        cur = parent
        parent = cur.parent
    if parent is not None and parent.type == "pointer_expression":
        # Ensure operator is '*' (not '&')
        op = parent.child_by_field_name("operator")
        if op is not None and op.type == "*":
            return parent
        if parent.children and parent.children[0].type == "*":
            return parent
    return None


def _inside_sizeof(node: Any) -> bool:
    cur = node.parent
    while cur is not None:
        if cur.type == "sizeof_expression":
            return True
        if cur.type in ("function_definition", "compound_statement"):
            return False
        cur = cur.parent
    return False


def _insert_declarations(
    text: str,
    new_decls: list[DeclInfo],
    newline: str,
) -> str:
    """Insert missing extern declarations cleanly after top #includes/externs, before first function."""
    if not new_decls:
        return text
    lines = text.splitlines(keepends=True)
    # Find insertion index: after last #include or top-level extern before first ADDRESS/function/#if
    insert_at = 0
    pp_depth = 0
    tree, raw = parse_c_source(mask_msvc_syntax(text))
    first_fn_line = len(lines)
    for node in tree.root_node.named_children:
        if node.type == "function_definition":
            first_fn_line = min(first_fn_line, int(node.start_point.row))
            break

    last_include_or_extern = -1
    first_anchor_or_if = first_fn_line
    brace_depth = 0
    for i, line in enumerate(lines):
        if i >= first_fn_line:
            break
        m = PREPROC_LINE_RE.match(line)
        if m:
            d = m.group(1)
            if d in ("if", "ifdef", "ifndef"):
                if pp_depth == 0 and brace_depth == 0 and first_anchor_or_if == first_fn_line:
                    # Only stop before #if if it's not a clang pragma guard
                    if "__clang__" not in line:
                        first_anchor_or_if = i
                pp_depth += 1
            elif d == "endif" and pp_depth > 0:
                pp_depth -= 1
            continue
        no_c = COMMENT_RE.sub("", line)
        prev_brace = brace_depth
        brace_depth += no_c.count("{") - no_c.count("}")
        if pp_depth > 0 or prev_brace > 0 or brace_depth > 0:
            continue
        if ADDR_ANCHOR_RE.search(line):
            first_anchor_or_if = min(first_anchor_or_if, i)
            break
        if re.match(r"^\s*#\s*(?:include|pragma)\b", line):
            if i < first_anchor_or_if:
                last_include_or_extern = i
        elif re.match(r"^\s*extern\b.*;\s*(?:/\*.*\*/)?\s*$", line):
            if i < first_anchor_or_if:
                last_include_or_extern = i

    if last_include_or_extern >= 0:
        insert_at = last_include_or_extern + 1
    else:
        insert_at = min(first_anchor_or_if, first_fn_line)
    # Never insert inside an open typedef/struct brace block
    if insert_at > 0:
        bd = 0
        safe_pos = 0
        for i in range(insert_at):
            no_c = COMMENT_RE.sub("", lines[i])
            if bd == 0 and not PREPROC_LINE_RE.match(lines[i]):
                safe_pos = i
            bd += no_c.count("{") - no_c.count("}")
        if bd > 0:
            insert_at = safe_pos

    decl_lines = [f"{d.extern_line()}{newline}" for d in sorted(new_decls, key=lambda x: x.name)]
    lines[insert_at:insert_at] = decl_lines
    return "".join(lines)


def rewrite_source_text(
    path: Path,
    text: str,
    index: ProjectIndex,
) -> RewriteResult:
    """Deterministically rewrite raw data addresses in *text* to named globals."""
    try:
        rel_path = path.resolve().relative_to(index.root.resolve()).as_posix()
    except ValueError:
        rel_path = path.as_posix()

    is_skipped = rel_path in index.config.skip_files

    newline = "\r\n" if "\r\n" in text else "\n"
    mods = set(index.file_mods.get(rel_path, set()))
    if not mods:
        mods = {m.group(1) for m in ADDR_ANCHOR_RE.finditer(text)}
    if not mods:
        mods = set(index.target_to_mod.values()) or {"GOLDTL"}
    file_mods = frozenset(mods)

    resolved_path = path.resolve()
    file_links = [t for t, files in index.link_files.items() if resolved_path in files]
    exact_funcs = index.exact_funcs_by_file.get(rel_path, {})

    tu_decls, tu_types = collect_tu_context(path, text, index.root, file_mods, index.mod_defines)
    added_decls: dict[str, DeclInfo] = {}
    symbols_used: set[str] = set()
    unnamed: list[tuple[str, int]] = []
    missing_links: list[tuple[str, str, int]] = []
    rewrites = 0
    casts_removed = 0
    defines_removed = 0

    def ensure_decl(sym: str, active_mods: frozenset[str]) -> DeclInfo | None:
        if sym in added_decls:
            return added_decls[sym]
        active_links = [t for t in file_links if index.target_to_mod.get(t) in active_mods]
        decl, needs_extern = choose_decl_for_symbol(
            sym, active_mods, tu_decls, tu_types, index, active_links
        )
        if decl is None:
            return None
        if needs_extern:
            added_decls[sym] = decl
            tu_decls[sym] = (decl, file_mods)
        symbols_used.add(sym)
        return decl

    def record_unresolved(code: int, info: str | None, va: int) -> None:
        if code == -1 and info is not None:
            unnamed.append((info, va))
        elif code == -2 and info is not None and ":" in info:
            tgt, sym_name = info.split(":", 1)
            missing_links.append((tgt, sym_name, va))

    cur_text = text

    # ------------------------------------------------------------------
    # Pass A & B: Selector macros and plain-hex #define address macros
    # ------------------------------------------------------------------
    lines = cur_text.splitlines(keepends=True)
    line_mods = compute_line_active_modules(lines, file_mods, index.mod_defines)
    selectors = _find_selector_macros(lines, line_mods)
    plain_macros, plain_macro_lines = _find_plain_hex_macros(lines, line_mods)

    # First resolve selector macro calls like `*(int*) SYSMSG_ADDRESS(0x7f4c00, 0x79cca0, 0x770ae0)`
    if selectors:
        new_lines = list(lines)
        for sel_name, (_params, mod_map, def_line_idxs) in sorted(selectors.items()):
            def_line_set = set(def_line_idxs)
            call_re = re.compile(
                rf"(?:(\*)\s*)?(?:\(\s*([^()]+?\*+)\s*\)\s*)?\b{re.escape(sel_name)}\s*\("
            )
            sel_all_replaced = True
            for li, line in enumerate(new_lines):
                if li in def_line_set or sel_name not in line:
                    continue
                if line.lstrip().startswith("#"):
                    sel_all_replaced = False
                    continue
                active = line_mods[li]
                if active & index.config.preserve_exact_modules and any(
                    active & em & index.config.preserve_exact_modules
                    for em in exact_funcs.values()
                ):
                    sel_all_replaced = False
                    continue
                out_parts: list[str] = []
                pos = 0
                for m in call_re.finditer(line):
                    if m.start() < pos:
                        continue
                    paren_pos = m.end() - 1
                    parsed_args = _split_macro_args(line, paren_pos)
                    if parsed_args is None:
                        sel_all_replaced = False
                        continue
                    args, end_pos = parsed_args
                    mod_vas: dict[str, int] = {}
                    for mod, pidx in mod_map.items():
                        if mod in active and pidx < len(args):
                            v = _resolve_macro_arg_va(args[pidx], plain_macros, mod)
                            if v is not None:
                                mod_vas[mod] = v
                    prim = next((mp for mp in index.config.module_priority if mp in mod_vas), None)
                    if prim is None:
                        sel_all_replaced = False
                        continue
                    va = mod_vas[prim]
                    sym, off, info = resolve_va(
                        index, va, active, file_links, rel_path, extra_mod_vas=mod_vas
                    )
                    if sym is None:
                        record_unresolved(off, info, va)
                        sel_all_replaced = False
                        continue
                    decl = ensure_decl(sym, active)
                    if decl is None:
                        sel_all_replaced = False
                        continue
                    cast_type = m.group(2)
                    is_deref = bool(m.group(1)) and bool(cast_type)
                    if cast_type:
                        repl, stripped = format_replacement(cast_type, is_deref, sym, off, decl)
                        if stripped:
                            casts_removed += 1
                    else:
                        if off == 0:
                            repl = sym if decl.is_array else f"&{sym}"
                        else:
                            bp = sym if decl.is_char_array else (f"(char*) {sym}" if decl.is_array else f"(char*) &{sym}")
                            repl = f"({bp} + {off:#x})"
                    out_parts.append(line[pos : m.start()])
                    out_parts.append(repl)
                    pos = end_pos
                    rewrites += 1
                if pos > 0:
                    out_parts.append(line[pos:])
                    new_lines[li] = "".join(out_parts)
                if re.search(rf"\b{re.escape(sel_name)}\b", COMMENT_RE.sub("", new_lines[li])):
                    sel_all_replaced = False
            if sel_all_replaced:
                for li in def_line_idxs:
                    new_lines[li] = ""
                    defines_removed += 1
        new_lines = _cleanup_empty_pp_blocks([ln for ln in new_lines if ln != ""])
        cur_text = "".join(new_lines)

    # Pass B1: Plain-hex #define NAME 0xVA macros
    lines = cur_text.splitlines(keepends=True)
    line_mods = compute_line_active_modules(lines, file_mods, index.mod_defines)
    plain_macros, plain_macro_lines = _find_plain_hex_macros(lines, line_mods)

    if plain_macros:
        # Resolve which plain-hex macros map cleanly to a named global across all their modules
        resolved_macros: dict[str, tuple[str, int, frozenset[str]]] = {}
        for mname, mod_vas in sorted(plain_macros.items()):
            macro_mods = frozenset(mod_vas.keys())
            prim = next((mp for mp in index.config.module_priority if mp in macro_mods), None)
            if prim is None:
                continue
            prim_rng = index.ranges.get(prim)
            if prim_rng is None or not prim_rng.contains_data(mod_vas[prim]):
                continue
            # Reject if any other module with a known PE range places this VA outside data
            all_data = True
            for mod, va in mod_vas.items():
                rng = index.ranges.get(mod)
                if rng is not None and not rng.contains_data(va):
                    all_data = False
                    break
            if not all_data:
                continue
            va = mod_vas[prim]
            # Check that macro isn't used in #if or stringification
            def_set = set(plain_macro_lines[mname])
            bad_use = False
            use_lines: list[int] = []
            for li, ln in enumerate(lines):
                if li in def_set:
                    continue
                no_c = COMMENT_RE.sub("", ln)
                if re.search(rf"\b{re.escape(mname)}\b", no_c):
                    if ln.lstrip().startswith("#"):
                        bad_use = True
                        break
                    use_lines.append(li)
            if bad_use or not use_lines:
                continue
            # Union of active modules at all use sites
            use_mods = frozenset().union(*(line_mods[li] for li in use_lines))
            if use_mods & index.config.preserve_exact_modules and any(
                use_mods & em & index.config.preserve_exact_modules for em in exact_funcs.values()
            ):
                continue
            sym, off, info = resolve_va(
                index, va, use_mods, file_links, rel_path, extra_mod_vas=mod_vas
            )
            if sym is None:
                record_unresolved(off, info, va)
                continue
            resolved_macros[mname] = (sym, off, use_mods)

        if resolved_macros:
            new_lines = list(lines)
            for mname, (sym, off, use_mods) in sorted(resolved_macros.items()):
                decl = ensure_decl(sym, use_mods)
                if decl is None:
                    continue
                def_set = set(plain_macro_lines[mname])
                cast_use_re = re.compile(
                    rf"(?:(\*)\s*)?\(\s*([^()]+?\*+)\s*\)\s*\b{re.escape(mname)}\b"
                )
                bare_use_re = re.compile(rf"\b{re.escape(mname)}\b")
                all_uses_rewritten = True
                for li, ln in enumerate(new_lines):
                    if li in def_set or mname not in ln:
                        continue
                    # Replace `(T*) MACRO` and `*(T*) MACRO` first
                    def _repl_cast(cm: re.Match[str]) -> str:
                        nonlocal rewrites, casts_removed
                        is_deref = bool(cm.group(1))
                        ct = cm.group(2)
                        rep, stripped = format_replacement(ct, is_deref, sym, off, decl)
                        rewrites += 1
                        if stripped:
                            casts_removed += 1
                        return rep

                    # Preserve comments while replacing in code portion
                    updated = cast_use_re.sub(_repl_cast, ln)
                    # If bare MACRO remains (e.g. `(MACRO + off)` or `int x = MACRO;`)
                    if bare_use_re.search(COMMENT_RE.sub("", updated)):
                        def _repl_bare(bm: re.Match[str]) -> str:
                            nonlocal rewrites
                            rewrites += 1
                            if off == 0:
                                return f"(int) {sym}" if decl.is_array else f"(int) &{sym}"
                            bp = sym if decl.is_char_array else (f"(char*) {sym}" if decl.is_array else f"(char*) &{sym}")
                            return f"((int) {bp} + {off:#x})"

                        # Only replace outside comments
                        parts: list[str] = []
                        last = 0
                        for cm_c in COMMENT_RE.finditer(updated):
                            parts.append(bare_use_re.sub(_repl_bare, updated[last : cm_c.start()]))
                            parts.append(cm_c.group(0))
                            last = cm_c.end()
                        parts.append(bare_use_re.sub(_repl_bare, updated[last:]))
                        updated = "".join(parts)
                    new_lines[li] = updated
                    if bare_use_re.search(COMMENT_RE.sub("", updated)):
                        all_uses_rewritten = False
                if all_uses_rewritten:
                    for li in plain_macro_lines[mname]:
                        new_lines[li] = ""
                        defines_removed += 1
            new_lines = _cleanup_empty_pp_blocks([ln for ln in new_lines if ln != ""])
            cur_text = "".join(new_lines)

    # Pass B2: `#define NAME (*(T*) 0xVA)` or `#define NAME ((T*) 0xVA)`
    lines = cur_text.splitlines(keepends=True)
    line_mods = compute_line_active_modules(lines, file_mods, index.mod_defines)
    b2_changed = False
    for i, line in enumerate(lines):
        m = DEFINE_CAST_HEX_RE.match(line)
        if not m:
            continue
        mname, deref_star, cast_type, hex_str = m.group(1), m.group(2), m.group(3), m.group(4)
        va = int(hex_str, 16)
        active = line_mods[i]
        if active & index.config.preserve_exact_modules and any(
            active & em & index.config.preserve_exact_modules for em in exact_funcs.values()
        ):
            continue
        sym, off, info = resolve_va(index, va, active, file_links, rel_path)
        if sym is None:
            record_unresolved(off, info, va)
            continue
        # If the macro redefines an already-declared global to itself (e.g. #if defined(REBREW_GOLD) #define sym (*(T*)0xVA) #endif)
        if mname == sym and off == 0 and sym in tu_decls:
            decl, decl_mods = tu_decls[sym]
            if active <= decl_mods and _types_match(cast_type, decl, for_deref=bool(deref_star)):
                lines[i] = ""
                defines_removed += 1
                rewrites += 1
                casts_removed += 1
                symbols_used.add(sym)
                b2_changed = True
                continue
        # Avoid self-referential macro `#define foo foo` when foo wasn't already declared with matching type
        if mname == sym:
            continue
        decl = ensure_decl(sym, active)
        if decl is None:
            continue
        rep, stripped = format_replacement(cast_type, bool(deref_star), sym, off, decl)
        if not is_safe_c_ident(rep):
            rep = f"({rep})"
        nl = "\r\n" if line.endswith("\r\n") else ("\n" if line.endswith("\n") else "")
        lines[i] = f"#define {mname} {rep}{nl}"
        rewrites += 1
        if stripped:
            casts_removed += 1
        b2_changed = True

    if b2_changed:
        lines = _cleanup_empty_pp_blocks([ln for ln in lines if ln != ""])
        cur_text = "".join(lines)

    # ------------------------------------------------------------------
    # Pass C: Tree-sitter AST rewrite of direct casts `(T*) 0xVA`, `*(T*) 0xVA`,
    #         and `(T*) (0xVA + expr)` inside function bodies
    # ------------------------------------------------------------------
    lines = cur_text.splitlines(keepends=True)
    line_mods = compute_line_active_modules(lines, file_mods, index.mod_defines)
    masked = mask_msvc_syntax(cur_text)
    tree, parsed = parse_c_source(masked)
    raw = cur_text.encode("utf-8")

    # Collect non-overlapping byte edits: (start_byte, end_byte, replacement_str, stripped_cast)
    edits: list[tuple[int, int, str, bool]] = []
    handled_number_bytes: set[int] = set()

    def walk_body(body_node: Any, func_name: str) -> None:
        stack = [body_node]
        while stack:
            node = stack.pop()
            stack.extend(reversed(node.children))
            if node.type != "cast_expression":
                continue
            cast_type = _cast_pointer_type(node, parsed)
            if cast_type is None:
                continue
            val_node = node.child_by_field_name("value")
            if val_node is None:
                continue
            inner = _unwrap_parens(val_node)
            if inner is None:
                continue

            # Case C1: `(T*) 0xVA` or `*(T*) 0xVA`
            if inner.type == "number_literal":
                lit_txt = node_text(inner, parsed)
                if not lit_txt.lower().startswith("0x"):
                    continue
                try:
                    va = parse_c_integer_literal(lit_txt)
                except ValueError:
                    continue
                if va is None:
                    continue
                line_idx = _byte_offset_to_line(raw, int(inner.start_byte))
                active = line_mods[line_idx] if line_idx < len(line_mods) else file_mods
                if _enclosing_func_preserves_exact(
                    func_name, active, exact_funcs, index.config.preserve_exact_modules
                ):
                    continue
                handled_number_bytes.add(int(inner.start_byte))
                sym, off, info = resolve_va(index, va, active, file_links, rel_path)
                if sym is None:
                    record_unresolved(off, info, va)
                    continue
                decl = ensure_decl(sym, active)
                if decl is None:
                    continue
                deref_node = _deref_ancestor(node)
                allow_strip = not _inside_sizeof(node)
                if deref_node is not None:
                    rep, stripped = format_replacement(
                        cast_type, True, sym, off, decl, allow_strip_cast=allow_strip
                    )
                    edits.append((int(deref_node.start_byte), int(deref_node.end_byte), rep, stripped))
                else:
                    rep, stripped = format_replacement(
                        cast_type, False, sym, off, decl, allow_strip_cast=allow_strip
                    )
                    edits.append((int(node.start_byte), int(node.end_byte), rep, stripped))
                continue

            # Case C2: `(T*) (0xVA + expr)` or `(T*) (expr + 0xVA)`
            if inner.type == "binary_expression":
                op_node = inner.child_by_field_name("operator")
                if op_node is None or node_text(op_node, parsed) != "+":
                    continue
                left = inner.child_by_field_name("left")
                right = inner.child_by_field_name("right")
                num_node = None
                other_node = None
                if left is not None and left.type == "number_literal":
                    num_node = left
                    other_node = right
                elif right is not None and right.type == "number_literal":
                    num_node = right
                    other_node = left
                if num_node is None:
                    continue
                # Never produce pointer + pointer when the other operand is already a pointer cast
                other_unwrapped = _unwrap_parens(other_node) if other_node is not None else None
                if (
                    other_unwrapped is not None
                    and other_unwrapped.type == "cast_expression"
                    and _cast_pointer_type(other_unwrapped, parsed) is not None
                ):
                    continue
                lit_txt = node_text(num_node, parsed)
                if not lit_txt.lower().startswith("0x"):
                    continue
                try:
                    va = parse_c_integer_literal(lit_txt)
                except ValueError:
                    continue
                if va is None or bin(va).count("1") <= 1:
                    continue
                line_idx = _byte_offset_to_line(raw, int(num_node.start_byte))
                active = line_mods[line_idx] if line_idx < len(line_mods) else file_mods
                if _enclosing_func_preserves_exact(
                    func_name, active, exact_funcs, index.config.preserve_exact_modules
                ):
                    continue
                handled_number_bytes.add(int(num_node.start_byte))
                sym, off, info = resolve_va(index, va, active, file_links, rel_path)
                if sym is None:
                    record_unresolved(off, info, va)
                    continue
                decl = ensure_decl(sym, active)
                if decl is None:
                    continue
                if off == 0:
                    if decl.is_char_array:
                        rep = sym
                    elif decl.is_array:
                        rep = f"(char*) {sym}"
                    else:
                        rep = f"(char*) &{sym}"
                else:
                    bp = sym if decl.is_char_array else (f"(char*) {sym}" if decl.is_array else f"(char*) &{sym}")
                    rep = f"({bp} + {off:#x})"
                edits.append((int(num_node.start_byte), int(num_node.end_byte), rep, False))

    pending = [tree.root_node]
    while pending:
        node = pending.pop()
        if node.type == "function_definition":
            declarator = node.child_by_field_name("declarator")
            body = node.child_by_field_name("body")
            fn_name = find_function_name_in_node(declarator, parsed) if declarator else ""
            if body is not None:
                walk_body(body, fn_name or "")
        else:
            pending.extend(reversed(node.children))

    # Filter out any overlapping edits (keep outermost if nested)
    if edits:
        edits.sort(key=lambda e: (e[0], -(e[1] - e[0])))
        filtered: list[tuple[int, int, str, bool]] = []
        last_end = -1
        for start_b, end_b, rep, stripped in edits:
            if start_b < last_end:
                continue
            filtered.append((start_b, end_b, rep, stripped))
            last_end = end_b
        for start_b, end_b, rep, stripped in reversed(filtered):
            raw = raw[:start_b] + _pad_ident_boundaries(raw, start_b, end_b, rep) + raw[end_b:]
            rewrites += 1
            if stripped:
                casts_removed += 1
        cur_text = raw.decode("utf-8")

    # ------------------------------------------------------------------
    # Pass E: Insert missing extern declarations
    # ------------------------------------------------------------------
    if added_decls:
        cur_text = _insert_declarations(cur_text, list(added_decls.values()), newline)

    if is_skipped:
        return RewriteResult(
            rel_path=rel_path,
            changed=False,
            new_text=text,
            unnamed=unnamed,
            missing_links=missing_links,
        )

    changed = cur_text != text
    return RewriteResult(
        rel_path=rel_path,
        changed=changed,
        new_text=cur_text,
        rewrites=rewrites,
        casts_removed=casts_removed,
        defines_removed=defines_removed,
        added_decls=sorted(added_decls.keys()),
        symbols_used=sorted(symbols_used),
        unnamed=unnamed,
        missing_links=missing_links,
    )


# ---------------------------------------------------------------------------
# Gate verification & logging (optional --gate mode)
# ---------------------------------------------------------------------------


def load_baselines(baseline_dir: Path) -> dict[str, dict[tuple[str, int], dict[str, Any]]]:
    """Load precomputed base-<target>.json files keyed by target -> (filepath, va) -> row."""
    by_target: dict[str, dict[tuple[str, int], dict[str, Any]]] = {}
    if not baseline_dir.is_dir():
        return by_target
    for path in sorted(baseline_dir.glob("base-*.json")):
        target = path.stem.removeprefix("base-")
        payload = json.loads(path.read_text(encoding="utf-8"))
        rows: dict[tuple[str, int], dict[str, Any]] = {}
        for item in payload.get("results") or []:
            src = str(item.get("source") or item.get("filepath") or "")
            va_raw = item.get("va")
            if not src or va_raw is None:
                continue
            va = int(str(va_raw), 16) if isinstance(va_raw, str) else int(va_raw)
            rows[(src, va)] = item
        by_target[target] = rows
    return by_target


def run_rebrew_test(root: Path, rel_path: str) -> dict[str, Any]:
    """Run `.venv/bin/rebrew test FILE --source-targets --no-promote --json`."""
    rebrew_bin = root / ".venv/bin/rebrew"
    cmd = [
        str(rebrew_bin if rebrew_bin.is_file() else "rebrew"),
        "test",
        rel_path,
        "--source-targets",
        "--no-promote",
        "--json",
    ]
    last_err = ""
    for attempt in range(2):
        proc = subprocess.run(cmd, cwd=root, capture_output=True, text=True, check=False)
        stdout = proc.stdout
        idx = stdout.find("{")
        if idx >= 0:
            payload = json.loads(stdout[idx:])
            if "targets" in payload or attempt == 1:
                return payload
            last_err = str(payload.get("error") or payload)
        else:
            last_err = f"rebrew test returned no JSON (rc={proc.returncode}): {proc.stderr[:300]}"
        time.sleep(0.5)
    raise RuntimeError(last_err)


def _extract_test_rows(
    payload: dict[str, Any],
) -> tuple[dict[str, list[dict[str, Any]]], dict[str, str]]:
    """Normalize rebrew test --source-targets JSON into (target -> rows, target -> error)."""
    if "error" in payload and "targets" not in payload:
        return {}, {"<top>": str(payload["error"])}
    out: dict[str, list[dict[str, Any]]] = {}
    errors: dict[str, str] = {}
    targets = payload.get("targets") or {}
    for tname, tval in targets.items():
        if not isinstance(tval, dict) or "skipped" in tval:
            continue
        if "error" in tval and "status" not in tval and "results" not in tval:
            errors[tname] = str(tval["error"])
            continue
        if "results" in tval and isinstance(tval["results"], list):
            out[tname] = tval["results"]
        elif "status" in tval:
            out[tname] = [tval]
    return out, errors


def _check_gate(
    rel_path: str,
    before_rows: dict[str, list[dict[str, Any]]],
    after_rows: dict[str, list[dict[str, Any]]],
    after_errors: dict[str, str],
    preserve_exact_targets: frozenset[str],
    added_symbols: set[str],
) -> tuple[bool, str]:
    """Apply Step 3 gate: EXACT may become RELOC (except server targets); nothing else may fall."""
    if after_errors:
        err_str = "; ".join(f"{t}: {e}" for t, e in sorted(after_errors.items()))
        return False, f"test error ({err_str})"
    evidence_parts: list[str] = []
    if set(before_rows.keys()) != set(after_rows.keys()):
        return False, f"target set changed: {sorted(before_rows)} vs {sorted(after_rows)}"

    for tname in sorted(before_rows.keys()):
        b_by_va = {int(str(r["va"]), 16): r for r in before_rows[tname]}
        a_by_va = {int(str(r["va"]), 16): r for r in after_rows[tname]}
        if set(b_by_va.keys()) != set(a_by_va.keys()):
            return False, f"{tname}: VA set changed"
        for va in sorted(b_by_va.keys()):
            b = b_by_va[va]
            a = a_by_va[va]
            b_status = str(b.get("status") or "")
            a_status = str(a.get("status") or "")
            b_size = b.get("obj_size")
            a_size = a.get("obj_size")
            b_mc = b.get("match_count")
            a_mc = a.get("match_count")

            # Check relocation_bindings for any CONFLICT on newly added symbols when offsets align
            if added_symbols and a_status in ("EXACT", "RELOC"):
                for rb in a.get("relocation_bindings") or []:
                    sym = str(rb.get("symbol") or "").removeprefix("_")
                    if sym in added_symbols and rb.get("status") == "CONFLICT":
                        return False, f"{tname} 0x{va:x}: relocation CONFLICT on {sym}"

            if a_size != b_size:
                return False, f"{tname} 0x{va:x}: obj_size {b_size}->{a_size}"
            if b_status in ("EXACT", "RELOC"):
                if tname in preserve_exact_targets and b_status == "EXACT" and a_status != "EXACT":
                    return False, f"{tname} 0x{va:x}: server EXACT->{a_status}"
                if a_status not in ("EXACT", "RELOC") or a_mc != b_mc:
                    return False, f"{tname} 0x{va:x}: {b_status}({b_mc})->{a_status}({a_mc})"
            else:
                # Non-matching row: must not regress in status or match_count
                if STATUS_RANK.get(a_status, -1) < STATUS_RANK.get(b_status, -1):
                    return False, f"{tname} 0x{va:x}: {b_status}->{a_status}"
                if a_mc is not None and b_mc is not None and a_mc < b_mc:
                    return False, f"{tname} 0x{va:x}: match_count {b_mc}->{a_mc}"
            evidence_parts.append(f"{tname}:{a_status} {a_size} {a_mc}")
    return True, "; ".join(evidence_parts)


def _baseline_rows_for_file(
    rel_path: str,
    baselines: dict[str, dict[tuple[str, int], dict[str, Any]]],
    root: Path,
) -> dict[str, list[dict[str, Any]]] | None:
    """Look up precomputed baseline rows for *rel_path*; None if baselines unavailable."""
    if not baselines:
        return None
    out: dict[str, list[dict[str, Any]]] = {}
    for tname, rows in baselines.items():
        matched = [row for (src, _va), row in rows.items() if src == rel_path]
        if matched:
            out[tname] = matched
    return out if out else None


def collect_input_files(root: Path, paths: list[str]) -> list[Path]:
    """Resolve CLI path arguments (or default to all src/**/*.c) in sorted order."""
    if not paths:
        return sorted((root / "src").rglob("*.c"))
    found: list[Path] = []
    for raw_p in paths:
        p = Path(raw_p)
        if not p.is_absolute():
            cand = (Path.cwd() / p).resolve()
            if not cand.exists():
                cand = (root / p).resolve()
            p = cand
        if p.is_dir():
            found.extend(sorted(p.rglob("*.c")))
        elif p.is_file() and p.suffix == ".c":
            found.append(p)
    return sorted(set(found))


def write_unnamed_tsv(path: Path, counts: Counter[tuple[str, int]], files_by_va: dict[tuple[str, int], list[str]]) -> None:
    """Write unnamed raw data addresses with use counts for lane 194."""
    lines = ["module\tva\tuses\tsample_files\n"]
    for (mod, va), cnt in sorted(counts.items(), key=lambda kv: (-kv[1], kv[0][0], kv[0][1])):
        samples = ",".join(sorted(set(files_by_va[(mod, va)]))[:5])
        lines.append(f"{mod}\t0x{va:08x}\t{cnt}\t{samples}\n")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("".join(lines), encoding="utf-8")


def write_missing_links_tsv(path: Path, counts: Counter[tuple[str, str]], vas_by_pair: dict[tuple[str, str], set[int]]) -> None:
    """Write named data rows lacking definitions in a linked target."""
    lines = ["target\tsymbol\tuses\tvas\n"]
    for (tgt, sym), cnt in sorted(counts.items(), key=lambda kv: (-kv[1], kv[0][0], kv[0][1])):
        vas = ",".join(f"0x{v:08x}" for v in sorted(vas_by_pair[(tgt, sym)]))
        lines.append(f"{tgt}\t{sym}\t{cnt}\t{vas}\n")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("".join(lines), encoding="utf-8")


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Replace raw data-address casts and macros with named globals from rebrew-data.toml."
    )
    parser.add_argument("--apply", action="store_true", help="Write rewritten C files (default: dry run)")
    parser.add_argument("--gate", action="store_true", help="Run per-file rebrew test gate and revert failures")
    parser.add_argument("--baseline-dir", type=Path, default=None, help="Directory of base-<target>.json files")
    parser.add_argument("--log", type=Path, default=None, help="Append per-file TSV gate log to PATH")
    parser.add_argument("--jobs", type=int, default=1, help="Parallel worker threads for --gate (default: 1)")
    parser.add_argument("--unnamed-out", type=Path, default=None, help="Write unnamed data VAs TSV to PATH")
    parser.add_argument("--missing-links-out", type=Path, default=None, help="Write missing link symbols TSV to PATH")
    parser.add_argument("paths", nargs="*", help="C files or directories to process (default: src/)")
    return parser.parse_args(argv)


def _apply_and_gate_one(
    path: Path,
    orig_bytes: bytes,
    res: RewriteResult,
    root: Path,
    baselines: dict[str, dict[tuple[str, int], dict[str, Any]]],
    preserve_exact_targets: frozenset[str],
    log_path: Path | None,
    lock: threading.Lock,
) -> tuple[bool, RewriteResult, str]:
    """Apply *res* to *path*, run the Step 3 gate, revert on failure, and log."""
    before_rows = _baseline_rows_for_file(res.rel_path, baselines, root)
    if before_rows is None:
        before_rows, _ = _extract_test_rows(run_rebrew_test(root, res.rel_path))

    atomic_write_text(path, res.new_text, encoding="latin-1")

    try:
        after_payload = run_rebrew_test(root, res.rel_path)
        after_rows, after_errors = _extract_test_rows(after_payload)
        ok, evidence = _check_gate(
            res.rel_path,
            before_rows,
            after_rows,
            after_errors,
            preserve_exact_targets,
            set(res.symbols_used),
        )
    except Exception as exc:  # noqa: BLE001
        ok, evidence = False, f"gate error: {exc}"

    if not ok:
        # Revert by writing original bytes directly (never git restore)
        path.write_bytes(orig_bytes)

    verdict = "kept" if ok else "reverted"
    with lock:
        if ok:
            print(
                f"[kept] {res.rel_path}: {res.rewrites} rewrites ({res.casts_removed} casts removed)",
                flush=True,
            )
        else:
            print(f"[reverted] {res.rel_path}: {evidence}", flush=True)
        if log_path is not None:
            log_path.parent.mkdir(parents=True, exist_ok=True)
            summary = (
                f"rewrites={res.rewrites} casts_removed={res.casts_removed} "
                f"defines_removed={res.defines_removed} syms={','.join(res.symbols_used)}"
            )
            with log_path.open("a", encoding="utf-8") as fh:
                fh.write(f"{res.rel_path}\t{verdict}\t{summary}\t{evidence}\n")
    return ok, res, evidence


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    start = Path(args.paths[0]).resolve() if args.paths and Path(args.paths[0]).exists() else Path.cwd()
    root = find_project_root(start)
    tool_cfg = load_tool_config(Path(__file__))
    index = build_project_index(root, tool_cfg)
    files = collect_input_files(root, args.paths)

    baselines = load_baselines(args.baseline_dir) if args.gate and args.baseline_dir else {}
    preserve_exact_targets = frozenset(
        t for t, m in index.target_to_mod.items() if m in tool_cfg.preserve_exact_modules
    )

    unnamed_counts: Counter[tuple[str, int]] = Counter()
    unnamed_files: dict[tuple[str, int], list[str]] = defaultdict(list)
    missing_counts: Counter[tuple[str, str]] = Counter()
    missing_vas: dict[tuple[str, str], set[int]] = defaultdict(set)

    pending: list[tuple[Path, bytes, RewriteResult]] = []
    for path in files:
        orig_bytes = path.read_bytes()
        orig_text = orig_bytes.decode("latin-1")
        res = rewrite_source_text(path, orig_text, index)

        for mod, va in res.unnamed:
            unnamed_counts[(mod, va)] += 1
            unnamed_files[(mod, va)].append(res.rel_path)
        for tgt, sym, va in res.missing_links:
            missing_counts[(tgt, sym)] += 1
            missing_vas[(tgt, sym)].add(va)

        if res.changed:
            pending.append((path, orig_bytes, res))

    changed_files = len(pending)
    kept_files = 0
    reverted_files = 0
    total_rewrites = 0
    total_casts_removed = 0

    if not args.apply:
        for _path, _orig, res in pending:
            print(
                f"[dry-run] {res.rel_path}: {res.rewrites} rewrites, "
                f"{res.casts_removed} casts removed, {res.defines_removed} defines removed, "
                f"decls={res.added_decls}"
            )
            total_rewrites += res.rewrites
            total_casts_removed += res.casts_removed
    elif not args.gate:
        for path, _orig, res in pending:
            atomic_write_text(path, res.new_text, encoding="latin-1")
            kept_files += 1
            total_rewrites += res.rewrites
            total_casts_removed += res.casts_removed
            print(f"[applied] {res.rel_path}: {res.rewrites} rewrites ({res.casts_removed} casts removed)")
    else:
        lock = threading.Lock()
        workers = max(1, int(args.jobs))
        if workers == 1:
            for path, orig_bytes, res in pending:
                ok, r, _ev = _apply_and_gate_one(
                    path, orig_bytes, res, root, baselines, preserve_exact_targets, args.log, lock
                )
                if ok:
                    kept_files += 1
                    total_rewrites += r.rewrites
                    total_casts_removed += r.casts_removed
                else:
                    reverted_files += 1
        else:
            with ThreadPoolExecutor(max_workers=workers) as pool:
                futs = [
                    pool.submit(
                        _apply_and_gate_one,
                        path,
                        orig_bytes,
                        res,
                        root,
                        baselines,
                        preserve_exact_targets,
                        args.log,
                        lock,
                    )
                    for path, orig_bytes, res in pending
                ]
                for fut in as_completed(futs):
                    ok, r, _ev = fut.result()
                    if ok:
                        kept_files += 1
                        total_rewrites += r.rewrites
                        total_casts_removed += r.casts_removed
                    else:
                        reverted_files += 1

    if args.unnamed_out is not None:
        write_unnamed_tsv(args.unnamed_out, unnamed_counts, unnamed_files)
    if args.missing_links_out is not None:
        write_missing_links_tsv(args.missing_links_out, missing_counts, missing_vas)

    sha = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()[:12]
    mode = "applied+gated" if (args.apply and args.gate) else ("applied" if args.apply else "dry-run")
    print(
        f"name_raw_addresses ({sha}, {mode}): scanned={len(files)}, changed={changed_files}, "
        f"kept={kept_files}, reverted={reverted_files}, rewrites={total_rewrites}, "
        f"casts_removed={total_casts_removed}, unnamed_vas={len(unnamed_counts)}, "
        f"missing_link_pairs={len(missing_counts)}"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())

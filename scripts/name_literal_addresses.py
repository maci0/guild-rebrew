"""Replace remaining hard-coded literal addresses with verified Rebrew symbols.

Covers the three literal-address categories not handled by pointer-dereference
symbolizers or edition-macro rewriters:
  1. String / non-dereferenced char* addresses: ``(char*) 0x6a4618`` -> ``str_name``
  2. Code addresses: function-pointer calls ``((int (__cdecl*)(int)) 0x4a1230)(x)``
     and callbacks passed as integers/``void*``/fnptrs -> ``fn_name``
  3. Bare integer data addresses and paired table end-bounds:
     ``for (p = 0x14d0020; p < 0x14d0c20; ...)`` -> ``(int) sym`` / ``((int) sym + 0xc00)``

Native authority: a literal is treated as an address only when the reference
binary confirms it in the enclosing function's native machine code (PE ``.reloc``
entries + direct ``call``/``jmp`` targets on DLL targets; Capstone-decoded
32-bit operands + direct ``call``/``jmp`` targets on EXE targets).

Metadata authority: a literal is replaced only when ``rebrew-data.toml`` (data)
or ``rebrew-functions.toml`` (code) already has a named row for every active
target module at that address. Unrecorded addresses are left untouched and can
be exported via ``--report-missing DIR``.

Usage:
    uv run --frozen python scripts/name_literal_addresses.py [--apply] [PATHS...]
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
import tomllib
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any, Callable, Protocol

import capstone
import lief

from rebrew.cli import require_config
from rebrew.metadata.data import load_data_metadata
from rebrew.metadata.functions import load_metadata

HEX_RE = re.compile(r"(?<![\w])0[xX]([0-9a-fA-F]{6,8})\b")
IDENT_RE = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\b")
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
PP_DIR_RE = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
ADDR_ANCHOR_RE = re.compile(r"/\*\s*ADDRESS:\s*([A-Z0-9_]+)\s+0[xX]([0-9a-fA-F]+)\s*\*/")

FNPTR_CALL_END_RE = re.compile(
    r"\(\s*(?P<deref>\*\s*)?\(\s*(?P<ret>[^()]*?)\(\s*(?P<cc>__cdecl|__stdcall|__thiscall|__fastcall)?\s*\*+\s*\)\s*\((?P<params>[^()]*)\)\s*\)\s*$"
)
FNPTR_CAST_END_RE = re.compile(
    r"\(\s*(?P<ret>[^()]*?)\(\s*(?P<cc>__cdecl|__stdcall|__thiscall|__fastcall)?\s*\*+\s*\)\s*\((?P<params>[^()]*)\)\s*\)\s*$"
)
CHAR_CAST_END_RE = re.compile(
    r"(?P<cast>\(\s*(?P<const>const\s+)?(?P<sign>unsigned\s+|signed\s+)?char\s*\*\s*\))\s*(?P<lparen>\(\s*)?$"
)
VOID_CAST_END_RE = re.compile(
    r"(?P<cast>\(\s*(?:const\s+)?void\s*\*\s*\))\s*(?P<lparen>\(\s*)?$"
)
INT_CAST_END_RE = re.compile(
    r"(?P<cast>\(\s*(?:unsigned\s+|signed\s+)?(?:int|long|DWORD|UINT|uintptr_t|intptr_t)\s*\))\s*$"
)
ANY_SINGLE_CAST_END_RE = re.compile(
    r"\(\s*(?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*(?:\s*\*+)?\s*\)\s*$"
)
ANY_PTR_CAST_END_RE = re.compile(
    r"\(\s*(?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*\s*\*+\s*\)\s*\(?$"
)
DEREF_PTR_CAST_END_RE = re.compile(
    r"\*\s*\(\s*(?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*\s*\*+\s*\)\s*\(?$"
)
EXTERN_DATA_RE = re.compile(
    r"^\s*extern\s+([^;{}()]+?)\b([A-Za-z_]\w*)\b(\s*(?:\[[^\]]*\])*)\s*;",
    re.M,
)
FN_PROTO_RE = re.compile(
    r"^\s*(?:extern\s+)?([A-Za-z_][\w\s\*]*?)\b(__cdecl|__stdcall|__thiscall|__fastcall)\s+([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*;",
    re.M,
)


@dataclass(frozen=True)
class ToolConfig:
    table_bound_max_span: int
    same_line_bound_max_span: int
    deref_macros: tuple[str, ...]
    edition_macro_tokens: tuple[str, ...]
    non_address_constants: frozenset[int]
    builtin_c_keywords: frozenset[str]
    skip_files: frozenset[str]
    skip_sites: frozenset[tuple[str, int]]


@dataclass(frozen=True)
class TargetSpec:
    name: str
    module: str
    binary_rel: str
    defines: frozenset[str]


@dataclass(frozen=True)
class EditSite:
    start: int
    end: int
    replacement: str
    category: str
    va: int
    symbol: str
    line: int
    needs_decl: str | None = None


@dataclass(frozen=True)
class MissingDataRow:
    module: str
    va: int
    name: str
    c_type: str
    size: str
    evidence: str


@dataclass(frozen=True)
class UnnamedCodeRow:
    module: str
    va: int
    category: str
    evidence: str


@dataclass(frozen=True)
class TypeMismatchRow:
    file: str
    line: int
    module: str
    va: int
    symbol: str
    declared_type: str
    access_context: str


@dataclass
class FileRewriteResult:
    rel_path: str
    original_text: str
    new_text: str
    edits: list[EditSite] = field(default_factory=list)
    added_decls: list[str] = field(default_factory=list)
    missing_data: list[MissingDataRow] = field(default_factory=list)
    unnamed_code: list[UnnamedCodeRow] = field(default_factory=list)
    type_mismatches: list[TypeMismatchRow] = field(default_factory=list)

    @property
    def changed(self) -> bool:
        return self.new_text != self.original_text


class NativeVerifier(Protocol):
    def get_function_operands(self, module: str, fn_va: int, fn_size: int) -> set[int]: ...
    def classify_va(self, module: str, va: int) -> str | None: ...
    def read_ascii_string(self, module: str, va: int) -> tuple[str, int] | None: ...


class PeNativeVerifier:
    """Authoritative native binary verifier backed by LIEF and Capstone."""

    def __init__(self, root: Path, targets: dict[str, TargetSpec]) -> None:
        self.root = root
        self.targets = targets
        self._cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self._cs.detail = True
        self._pes: dict[str, lief.PE.Binary | None] = {}
        self._sec_ranges: dict[str, dict[str, tuple[int, int]]] = {}
        self._iat_ranges: dict[str, tuple[int, int]] = {}
        self._dll_relocs: dict[str, dict[int, int]] = {}
        self._fn_cache: dict[tuple[str, int, int], set[int]] = {}

    def _ensure_loaded(self, module: str) -> lief.PE.Binary | None:
        if module in self._pes:
            return self._pes[module]
        spec = self.targets.get(module)
        if spec is None:
            self._pes[module] = None
            return None
        bin_path = self.root / spec.binary_rel
        if not bin_path.exists():
            self._pes[module] = None
            return None
        pe = lief.parse(str(bin_path))
        self._pes[module] = pe
        if pe is None:
            return None
        ib = pe.optional_header.imagebase
        self._sec_ranges[module] = {
            s.name: (ib + s.virtual_address, ib + s.virtual_address + s.virtual_size)
            for s in pe.sections
        }
        iat = pe.data_directory(lief.PE.DataDirectory.TYPES.IAT)
        self._iat_ranges[module] = (ib + iat.rva, ib + iat.rva + iat.size)
        if pe.has_relocations:
            reloc_map: dict[int, int] = {}
            for block in pe.relocations:
                base_rva = block.virtual_address
                for entry in block.entries:
                    if entry.type == lief.PE.RelocationEntry.BASE_TYPES.HIGHLOW:
                        site_va = ib + base_rva + entry.position
                        raw = self._read_raw(pe, site_va, 4)
                        if raw is not None and len(raw) == 4:
                            reloc_map[site_va] = int.from_bytes(raw, "little")
            self._dll_relocs[module] = reloc_map
        return pe

    @staticmethod
    def _read_raw(pe: lief.PE.Binary, va: int, length: int) -> bytes | None:
        ib = pe.optional_header.imagebase
        rva = va - ib
        if rva < 0:
            return None
        sec = pe.section_from_rva(rva)
        if sec is None:
            return None
        off = rva - sec.virtual_address
        if off < 0 or off >= sec.sizeof_raw_data:
            return None
        avail = min(length, sec.sizeof_raw_data - off)
        return bytes(sec.content[off : off + avail])

    def classify_va(self, module: str, va: int) -> str | None:
        pe = self._ensure_loaded(module)
        if pe is None:
            return None
        iat_lo, iat_hi = self._iat_ranges[module]
        if iat_lo <= va < iat_hi:
            return None
        sr = self._sec_ranges[module]
        text_rng = sr.get(".text")
        if text_rng and text_rng[0] <= va < text_rng[1]:
            return "code"
        for sname in (".rdata", ".data", ".data1"):
            rng = sr.get(sname)
            if rng and rng[0] <= va < rng[1]:
                return "data"
        return None

    def read_ascii_string(self, module: str, va: int) -> tuple[str, int] | None:
        pe = self._ensure_loaded(module)
        if pe is None:
            return None
        raw = self._read_raw(pe, va, 256)
        if not raw:
            return None
        nul = raw.find(0)
        if nul == 0:
            return ("", 1)
        if nul == -1:
            return None
        s = raw[:nul]
        if len(s) >= 1 and all(b in (9, 10, 13) or 32 <= b < 127 or 160 <= b <= 255 for b in s):
            return (s.decode("latin-1", errors="replace"), nul + 1)
        return None

    def get_function_operands(self, module: str, fn_va: int, fn_size: int) -> set[int]:
        key = (module, fn_va, fn_size)
        if key in self._fn_cache:
            return self._fn_cache[key]
        pe = self._ensure_loaded(module)
        if pe is None or fn_va <= 0 or fn_size <= 0:
            self._fn_cache[key] = set()
            return set()
        code = self._read_raw(pe, fn_va, fn_size)
        if not code:
            self._fn_cache[key] = set()
            return set()

        result: set[int] = set()
        if pe.has_relocations:
            reloc_map = self._dll_relocs.get(module, {})
            for site_va, target_va in reloc_map.items():
                if fn_va <= site_va < fn_va + fn_size:
                    result.add(target_va)
            for insn in self._cs.disasm(code, fn_va):
                if (
                    insn.mnemonic in ("call", "jmp")
                    and insn.operands
                    and insn.operands[0].type == capstone.x86.X86_OP_IMM
                ):
                    result.add(insn.operands[0].imm & 0xFFFFFFFF)
        else:
            ib = pe.optional_header.imagebase
            hi = ib + pe.optional_header.sizeof_image
            iat_lo, iat_hi = self._iat_ranges[module]
            for insn in self._cs.disasm(code, fn_va):
                for op in insn.operands:
                    val: int | None = None
                    if op.type == capstone.x86.X86_OP_IMM:
                        val = op.imm & 0xFFFFFFFF
                    elif op.type == capstone.x86.X86_OP_MEM and op.mem.disp != 0:
                        val = op.mem.disp & 0xFFFFFFFF
                    if (
                        val is not None
                        and ib <= val < hi
                        and not (iat_lo <= val < iat_hi)
                        and bin(val).count("1") > 1
                    ):
                        result.add(val)

        self._fn_cache[key] = result
        return result


@dataclass
class ProjectIndex:
    root: Path
    config: ToolConfig
    targets: dict[str, TargetSpec]
    fmeta: dict[tuple[str, int], dict[str, Any]]
    dmeta: dict[tuple[str, int], dict[str, Any]]
    verifier: NativeVerifier
    header_data_decls: dict[str, str]
    header_fn_protos: dict[str, str]
    file_funcs: dict[str, dict[str, dict[str, tuple[int, int]]]] = field(init=False)
    file_mods: dict[str, set[str]] = field(init=False)
    fn_by_name: dict[str, dict[str, int]] = field(init=False)
    data_by_name: dict[str, dict[str, int]] = field(init=False)

    def __post_init__(self) -> None:
        self.file_funcs = defaultdict(lambda: defaultdict(dict))
        self.file_mods = defaultdict(set)
        self.fn_by_name = defaultdict(dict)
        self.data_by_name = defaultdict(dict)
        for (mod, va), row in self.fmeta.items():
            name = row.get("name")
            rel = row.get("file")
            size = int(row.get("size") or 0)
            if name and is_usable_c_fn_row(row):
                self.fn_by_name[name][mod] = va
            if rel and name:
                self.file_funcs[rel][name][mod] = (va, size)
                self.file_mods[rel].add(mod)
        for (mod, va), row in self.dmeta.items():
            name = row.get("name")
            if name and is_valid_c_ident(name):
                self.data_by_name[name][mod] = va


def find_project_root(start: Path | None = None) -> Path:
    candidates = [start.resolve()] if start is not None else [Path.cwd().resolve(), Path(__file__).resolve().parent]
    for base in candidates:
        for cur in (base, *base.parents):
            if (cur / "rebrew-project.toml").is_file():
                return cur
    raise FileNotFoundError("Could not find rebrew-project.toml in any parent directory")


def load_tool_config(config_path: Path | None = None) -> ToolConfig:
    path = config_path or Path(__file__).with_suffix(".toml")
    raw = tomllib.loads(path.read_text(encoding="utf-8"))
    sec = raw.get("settings", {})
    skip_sites: set[tuple[str, int]] = set()
    for item in sec.get("skip_sites", []):
        if isinstance(item, list) and len(item) == 2:
            val = int(item[1], 0) if isinstance(item[1], str) else int(item[1])
            skip_sites.add((str(item[0]), val))
    return ToolConfig(
        table_bound_max_span=int(sec.get("table_bound_max_span", 0x4000)),
        same_line_bound_max_span=int(sec.get("same_line_bound_max_span", 0x20000)),
        deref_macros=tuple(sec.get("deref_macros", ())),
        edition_macro_tokens=tuple(sec.get("edition_macro_tokens", ())),
        non_address_constants=frozenset(int(x) for x in sec.get("non_address_constants", ())),
        builtin_c_keywords=frozenset(sec.get("builtin_c_keywords", ())),
        skip_files=frozenset(sec.get("skip_files", ())),
        skip_sites=frozenset(skip_sites),
    )


def load_targets(root: Path) -> dict[str, TargetSpec]:
    proj = tomllib.loads((root / "rebrew-project.toml").read_text(encoding="utf-8"))
    targets: dict[str, TargetSpec] = {}
    for tname, tcfg in proj.get("targets", {}).items():
        if not isinstance(tcfg, dict):
            continue
        mod = str(tcfg.get("module") or "")
        binary = str(tcfg.get("binary") or "")
        defines = frozenset(str(d) for d in tcfg.get("defines", []))
        if mod:
            targets[mod] = TargetSpec(name=tname, module=mod, binary_rel=binary, defines=defines)
    return targets


def is_valid_c_ident(name: str) -> bool:
    return bool(re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name))


def is_usable_c_fn_row(row: dict[str, Any]) -> bool:
    name = row.get("name")
    if not isinstance(name, str) or not is_valid_c_ident(name):
        return False
    sym = row.get("symbol")
    if isinstance(sym, str) and sym:
        if sym == f"_{name}":
            return True
        if re.fullmatch(rf"_{re.escape(name)}@\d+", sym):
            return True
        return False
    return not name.startswith("_")


def strip_comments_and_strings_keep_len(text: str) -> str:
    """Mask C comments and string/char literals with spaces, preserving all offsets and newlines."""
    out = list(text)
    i = 0
    n = len(text)
    while i < n:
        ch = text[i]
        if ch == "/" and i + 1 < n and text[i + 1] == "*":
            out[i] = " "
            out[i + 1] = " "
            i += 2
            while i < n and not (text[i] == "*" and i + 1 < n and text[i + 1] == "/"):
                if out[i] != "\n":
                    out[i] = " "
                i += 1
            if i + 1 < n:
                out[i] = " "
                out[i + 1] = " "
                i += 2
        elif ch == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] != "\n":
                out[i] = " "
                i += 1
        elif ch == '"':
            out[i] = " "
            i += 1
            while i < n and text[i] != '"':
                if text[i] == "\\" and i + 1 < n:
                    if out[i] != "\n":
                        out[i] = " "
                    if out[i + 1] != "\n":
                        out[i + 1] = " "
                    i += 2
                else:
                    if out[i] != "\n":
                        out[i] = " "
                    i += 1
            if i < n:
                out[i] = " "
                i += 1
        elif ch == "'":
            out[i] = " "
            i += 1
            while i < n and text[i] != "'":
                if text[i] == "\\" and i + 1 < n:
                    out[i] = " "
                    out[i + 1] = " "
                    i += 2
                else:
                    out[i] = " "
                    i += 1
            if i < n:
                out[i] = " "
                i += 1
        else:
            i += 1
    return "".join(out)


def scan_headers(root: Path, builtin_keywords: frozenset[str]) -> tuple[dict[str, str], dict[str, str]]:
    """Scan src/**/*.h for unambiguous standalone extern data declarations and function prototypes."""
    data_cands: dict[str, set[str]] = defaultdict(set)
    fn_cands: dict[str, set[str]] = defaultdict(set)
    src_dir = root / "src"
    if not src_dir.is_dir():
        return {}, {}
    for hf in sorted(src_dir.rglob("*.h")):
        try:
            text = strip_comments_and_strings_keep_len(hf.read_text(encoding="latin-1"))
        except OSError:
            continue
        for m in EXTERN_DATA_RE.finditer(text):
            base_type = m.group(1).strip()
            name = m.group(2)
            dims = m.group(3).strip()
            if is_builtin_type_expr(base_type, builtin_keywords):
                decl = f"extern {normalize_ws(base_type)} {name}{dims};"
                data_cands[name].add(decl)
        for m in FN_PROTO_RE.finditer(text):
            ret = m.group(1).strip()
            cc = m.group(2)
            name = m.group(3)
            params = normalize_ws(m.group(4).strip())
            if is_builtin_type_expr(ret, builtin_keywords) and is_builtin_param_list(params, builtin_keywords):
                proto = f"{normalize_ws(ret)} {cc} {name}({params});"
                fn_cands[name].add(proto)

    data_decls = {k: sorted(v)[0] for k, v in data_cands.items() if len(v) == 1}
    fn_protos = {k: sorted(v)[0] for k, v in fn_cands.items() if len(v) == 1}
    return data_decls, fn_protos


def normalize_ws(s: str) -> str:
    return re.sub(r"\s+", " ", s).strip()


def is_builtin_type_expr(expr: str, builtin_keywords: frozenset[str]) -> bool:
    tokens = re.findall(r"[A-Za-z_]\w*", expr)
    if not tokens:
        return False
    return all(tok in builtin_keywords for tok in tokens)


def is_builtin_param_list(params: str, builtin_keywords: frozenset[str]) -> bool:
    if not params or params == "void":
        return True
    for part in params.split(","):
        p = part.strip()
        if p == "...":
            continue
        # Strip optional trailing parameter name if present (e.g. "char* buf" -> check type words)
        # Drop array brackets
        p = re.sub(r"\[[^\]]*\]", "", p).strip()
        toks = re.findall(r"[A-Za-z_]\w*", p)
        if not toks:
            return False
        # If the last token is not a builtin keyword, it might be a parameter name if preceded by a builtin type
        if toks[-1] not in builtin_keywords:
            if len(toks) == 1:
                return False
            toks = toks[:-1]
        if not all(t in builtin_keywords for t in toks):
            return False
    return True


def build_project_index(
    root: Path,
    config_path: Path | None = None,
    verifier: NativeVerifier | None = None,
) -> ProjectIndex:
    tool_cfg = load_tool_config(config_path)
    targets = load_targets(root)
    default_target = next(iter(targets.values())).name
    cfg = require_config(root=root, target=default_target, json_mode=True)
    fmeta = load_metadata(cfg.metadata_dir)
    dmeta = load_data_metadata(cfg.metadata_dir)
    nat_verifier = verifier if verifier is not None else PeNativeVerifier(root, targets)
    h_data, h_fns = scan_headers(root, tool_cfg.builtin_c_keywords)
    return ProjectIndex(
        root=root,
        config=tool_cfg,
        targets=targets,
        fmeta=fmeta,
        dmeta=dmeta,
        verifier=nat_verifier,
        header_data_decls=h_data,
        header_fn_protos=h_fns,
    )


def eval_pp_expr(expr: str, defines: frozenset[str]) -> bool | None:
    def repl_def(m: re.Match[str]) -> str:
        name = m.group(1) or m.group(2)
        if not name.startswith("REBREW_"):
            return "UNKNOWN"
        return "True" if name in defines else "False"

    s = re.sub(r"\bdefined\s*\(\s*(\w+)\s*\)|\bdefined\s+(\w+)", repl_def, expr.strip())
    if "UNKNOWN" in s:
        return None
    s = s.replace("&&", " and ").replace("||", " or ").replace("!", " not ")
    if re.search(r"[^TrueFalseandornot()\s01]", s):
        return None
    try:
        return bool(eval(s, {"__builtins__": {}}, {}))
    except Exception:
        return None


def active_mods_per_line(
    lines: list[str],
    candidate_mods: set[str],
    targets: dict[str, TargetSpec],
) -> list[set[str]]:
    stacks: dict[str, list[list[Any]]] = {m: [] for m in candidate_mods}
    result: list[set[str]] = []
    for line in lines:
        m = PP_DIR_RE.match(line)
        if m:
            kw, rest = m.group(1), m.group(2).strip()
            for mod in candidate_mods:
                st = stacks[mod]
                defs = targets[mod].defines if mod in targets else frozenset()
                if kw in ("if", "ifdef", "ifndef"):
                    if kw == "ifdef":
                        val = (rest in defs) if rest.startswith("REBREW_") else None
                    elif kw == "ifndef":
                        val = (rest not in defs) if rest.startswith("REBREW_") else None
                    else:
                        val = eval_pp_expr(rest, defs)
                    if val is None:
                        st.append([True, False, False])
                    else:
                        st.append([val, val, True])
                elif kw == "elif":
                    if st:
                        top = st[-1]
                        if not top[2]:
                            top[0] = True
                        elif top[1]:
                            top[0] = False
                        else:
                            val = eval_pp_expr(rest, defs)
                            if val is None:
                                top[0] = True
                                top[2] = False
                            else:
                                top[0] = val
                                top[1] = top[1] or val
                elif kw == "else":
                    if st:
                        top = st[-1]
                        if not top[2]:
                            top[0] = True
                        else:
                            top[0] = not top[1]
                            top[1] = True
                elif kw == "endif":
                    if st:
                        st.pop()
            result.append(set())
            continue
        result.append({mod for mod in candidate_mods if all(frame[0] for frame in stacks[mod])})
    return result


@dataclass(frozen=True)
class FuncSpan:
    name: str
    header_start: int
    body_start: int
    body_end: int
    start_line: int
    end_line: int


def build_line_offsets(text: str) -> list[int]:
    starts = [0]
    for i, ch in enumerate(text):
        if ch == "\n":
            starts.append(i + 1)
    return starts


def pos_to_line(line_starts: list[int], pos: int) -> int:
    lo, hi = 0, len(line_starts) - 1
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if line_starts[mid] <= pos:
            lo = mid
        else:
            hi = mid - 1
    return lo


def find_function_spans(masked: str, func_names: set[str]) -> list[FuncSpan]:
    """Find function definitions (including multiline signatures) in masked C text."""
    line_starts = build_line_offsets(masked)
    spans: list[FuncSpan] = []
    for name in sorted(func_names):
        pat = re.compile(rf"\b{re.escape(name)}\s*\(")
        for m in pat.finditer(masked):
            # Ensure we are at top-level brace depth (not inside another function body)
            # Quick check: line up to match must not start with # or look like a call/return/assignment
            ln = pos_to_line(line_starts, m.start())
            line_prefix = masked[line_starts[ln] : m.start()].strip()
            if line_prefix.startswith("#"):
                continue
            if re.search(r"[=;,(\[\{+\-*/&|^!<>?:]$", line_prefix) or re.match(
                r"^(return|if|while|for|switch|else|case)\b", line_prefix
            ):
                continue
            # Match balanced parameter list (...)
            i = m.end()
            pdepth = 1
            n = len(masked)
            while pdepth > 0 and i < n:
                ch = masked[i]
                if ch == "(":
                    pdepth += 1
                elif ch == ")":
                    pdepth -= 1
                i += 1
            if pdepth != 0:
                continue
            # Next non-whitespace token must be '{' (not ';')
            while i < n and masked[i].isspace():
                i += 1
            if i >= n or masked[i] != "{":
                continue
            body_start = i + 1
            j = body_start
            bdepth = 1
            while bdepth > 0 and j < n:
                ch = masked[j]
                if ch == "{":
                    bdepth += 1
                elif ch == "}":
                    bdepth -= 1
                j += 1
            if bdepth != 0:
                continue
            spans.append(
                FuncSpan(
                    name=name,
                    header_start=line_starts[ln],
                    body_start=body_start,
                    body_end=j,
                    start_line=ln,
                    end_line=pos_to_line(line_starts, j - 1),
                )
            )
    spans.sort(key=lambda s: s.body_start)
    return spans


def resolve_include(root: Path, path: Path, inc: str) -> Path:
    for base in (path.parent, root / "src/Develop", root / "src", root / "references/zlib-1.1.3"):
        cand = (base / inc).resolve()
        if cand.exists():
            return cand
    return (path.parent / inc).resolve()


def strip_comments_keep_len(text: str) -> str:
    """Mask C comments with spaces while keeping string literals intact (for #include scanning)."""
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)


def read_visible_closure_before(
    root: Path,
    path: Path | None,
    raw_lines: list[str],
    masked_lines: list[str],
    pp_mods: list[set[str]],
    before_line: int,
    required_mods: set[str],
) -> str:
    """Return masked text of declarations active for all required_mods strictly before before_line."""
    chunks: list[str] = []
    seen: set[Path] = {path.resolve()} if path is not None else set()

    def visit_inc(cur_path: Path, cur_raw: str) -> None:
        for inc in INCLUDE_RE.findall(strip_comments_keep_len(cur_raw)):
            inc_path = resolve_include(root, cur_path, inc)
            if inc_path in seen or not inc_path.exists():
                continue
            seen.add(inc_path)
            try:
                inc_raw = inc_path.read_text(encoding="latin-1")
            except OSError:
                continue
            chunks.append(strip_comments_and_strings_keep_len(inc_raw))
            visit_inc(inc_path, inc_raw)

    active_raw_prefix: list[str] = []
    active_masked_prefix: list[str] = []
    for ln in range(min(before_line, len(masked_lines))):
        if required_mods <= pp_mods[ln]:
            active_raw_prefix.append(raw_lines[ln])
            active_masked_prefix.append(masked_lines[ln])
        elif PP_DIR_RE.match(masked_lines[ln]):
            continue
        elif path is not None and re.match(r"^\s*#\s*include\b", masked_lines[ln]):
            # Check enclosing pp state for #include lines by looking at next/prev? Better: include directives are handled below
            pass
    chunks.append("\n".join(active_masked_prefix))
    if path is not None and path.exists():
        # Collect #include lines strictly before before_line that are active for required_mods
        # (Use a quick pp stack walk on raw_lines[:before_line])
        for inc in INCLUDE_RE.findall(strip_comments_keep_len("\n".join(active_raw_prefix))):
            inc_path = resolve_include(root, path.resolve(), inc)
            if inc_path in seen or not inc_path.exists():
                continue
            seen.add(inc_path)
            try:
                inc_raw = inc_path.read_text(encoding="latin-1")
            except OSError:
                continue
            chunks.append(strip_comments_and_strings_keep_len(inc_raw))
            visit_inc(inc_path, inc_raw)
    return "\n".join(chunks)


def read_tu_closure(root: Path, path: Path, raw_text: str) -> str:
    """Return comment/string-stripped text of path plus all transitively included local headers."""
    seen: set[Path] = {path.resolve()}
    masked_self = strip_comments_and_strings_keep_len(raw_text)
    chunks = [masked_self]

    def visit(cur_path: Path, cur_raw: str) -> None:
        for inc in INCLUDE_RE.findall(strip_comments_keep_len(cur_raw)):
            inc_path = resolve_include(root, cur_path, inc)
            if inc_path in seen or not inc_path.exists():
                continue
            seen.add(inc_path)
            try:
                inc_raw = inc_path.read_text(encoding="latin-1")
            except OSError:
                continue
            chunks.append(strip_comments_and_strings_keep_len(inc_raw))
            visit(inc_path, inc_raw)

    visit(path.resolve(), raw_text)
    return "\n".join(chunks)


def parse_tu_declared_symbols(closure: str) -> tuple[set[str], dict[str, str]]:
    """Return (all declared/defined identifiers, symbol -> declared C type string for extern data)."""
    declared: set[str] = set()
    data_types: dict[str, str] = {}

    for m in EXTERN_DATA_RE.finditer(closure):
        btype = normalize_ws(m.group(1))
        name = m.group(2)
        dims = m.group(3).strip()
        declared.add(name)
        data_types[name] = f"{btype}{dims}" if dims else btype

    for m in FN_PROTO_RE.finditer(closure):
        declared.add(m.group(3))

    # Also catch plain prototypes/definitions without explicit calling convention, and file-scope definitions
    for m in re.finditer(
        r"(?m)^\s*(?:extern\s+|static\s+)?[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*(?:\([^;{}]*\)\s*[;{]|(?:\[[^\]]*\])*\s*[=;])",
        closure,
    ):
        declared.add(m.group(1))
    return declared, data_types


def collect_local_names(func_header_and_body: str) -> set[str]:
    """Collect parameter names and local variable names to avoid shadowing globals/functions."""
    locals_set: set[str] = set()
    # Parameter list
    m_sig = re.match(r"^[^{]*\(([^)]*)\)", func_header_and_body, re.S)
    if m_sig:
        for param in m_sig.group(1).split(","):
            p = re.sub(r"\[[^\]]*\]", "", param).strip()
            toks = re.findall(r"[A-Za-z_]\w*", p)
            if len(toks) >= 2:
                locals_set.add(toks[-1])
    # Simple local declarations at block tops
    body_start = func_header_and_body.find("{")
    if body_start != -1:
        body = func_header_and_body[body_start + 1 :]
        for m in re.finditer(
            r"(?m)^[ \t]+(?:(?:const|volatile|register|unsigned|signed|short|long|struct)\s+)*"
            r"(?:void|char|short|int|long|float|double|[A-Z][A-Za-z0-9_]*)\s*\*?\s+"
            r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?:[;,=])",
            body,
        ):
            locals_set.add(m.group(1))
    return locals_set


def classify_c_type(c_type: str) -> str:
    """Classify a C type string as 'char_1d', 'uchar_1d', 'array', 'pointer', or 'scalar'."""
    t = normalize_ws(c_type)
    dims = re.findall(r"\[[^\]]*\]", t)
    base = normalize_ws(re.sub(r"\[[^\]]*\]", "", t))
    if len(dims) == 1:
        if re.fullmatch(r"(?:const\s+)?char", base):
            return "char_1d"
        if re.fullmatch(r"(?:const\s+)?unsigned\s+char", base):
            return "uchar_1d"
        return "array"
    if len(dims) > 1:
        return "array"
    if "*" in base:
        return "pointer"
    return "scalar"


def synthesize_data_decl(
    sym: str,
    row_type: str | None,
    header_decls: dict[str, str],
    builtin_keywords: frozenset[str],
) -> tuple[str, str]:
    """Return (extern declaration line, effective C type string)."""
    if sym in header_decls:
        decl = header_decls[sym]
        m = EXTERN_DATA_RE.match(decl)
        eff = f"{normalize_ws(m.group(1))}{m.group(3).strip()}" if m else "char[]"
        return decl, eff
    if row_type:
        t = normalize_ws(row_type)
        dims = "".join(re.findall(r"\[[^\]]*\]", t))
        base = normalize_ws(re.sub(r"\[[^\]]*\]", "", t))
        if base and is_builtin_type_expr(base, builtin_keywords):
            # Ensure proper spacing between pointer and name
            if base.endswith("*"):
                return f"extern {base}{sym}{dims};", t
            return f"extern {base} {sym}{dims};", t
    return f"extern char {sym}[];", "char[]"


def synthesize_fn_decl(
    sym: str,
    row: dict[str, Any],
    header_protos: dict[str, str],
    cast_sig: tuple[str, str, str] | None,
    builtin_keywords: frozenset[str],
) -> str:
    """Return a safe C89 function prototype declaration for sym."""
    if sym in header_protos:
        return header_protos[sym]
    if cast_sig is not None:
        ret, cc, params = cast_sig
        ret_n = normalize_ws(ret) or "void"
        cc_n = cc or "__cdecl"
        params_n = normalize_ws(params) or "void"
        return f"{ret_n} {cc_n} {sym}({params_n});"
    # Determine calling convention from symbol decoration if available
    raw_sym = str(row.get("symbol") or "")
    m_std = re.fullmatch(rf"_{re.escape(sym)}@(\d+)", raw_sym)
    if m_std:
        n_args = int(m_std.group(1)) // 4
        plist = ", ".join(["int"] * n_args) if n_args > 0 else "void"
        return f"void __stdcall {sym}({plist});"
    return f"void __cdecl {sym}(void);"


def find_decl_insert_offset(raw: str, masked: str) -> int:
    """Find the safest top-of-file byte offset (after top-level #includes, at #if depth 0) to insert declarations."""
    lines_raw = raw.splitlines(keepends=True)
    lines_masked = masked.splitlines(keepends=True)
    depth = 0
    offset = 0
    last_include_end = 0
    for rline, mline in zip(lines_raw, lines_masked):
        m_pp = PP_DIR_RE.match(mline)
        if m_pp:
            kw = m_pp.group(1)
            if kw in ("if", "ifdef", "ifndef"):
                depth += 1
            elif kw == "endif" and depth > 0:
                depth -= 1
            offset += len(rline)
            continue
        if depth == 0 and re.match(r"^\s*#\s*include\b", mline):
            offset += len(rline)
            last_include_end = offset
            continue
        # Stop scanning once we hit the first function body or ADDRESS anchor
        if depth == 0 and ("ADDRESS:" in rline or "{" in mline):
            break
        offset += len(rline)
    return last_include_end


def sanitize_string_name(va: int, text: str) -> str:
    cleaned = re.sub(r"[^A-Za-z0-9]+", "_", text).strip("_")[:28]
    if not cleaned:
        return f"s_{va:x}"
    return f"str_{cleaned}"


def is_in_deref_macro(line: str, pos: int, deref_macros: tuple[str, ...]) -> str | None:
    prefix = line[:pos].rstrip()
    for macro in deref_macros:
        if re.search(rf"\b{re.escape(macro)}\s*\(\s*$", prefix):
            return macro
    return None


def is_in_edition_macro(line: str, pos: int, tokens: tuple[str, ...]) -> bool:
    prefix = line[:pos]
    for m in re.finditer(r"\b([A-Z][A-Z0-9_]*)\s*\(", prefix):
        mname = m.group(1)
        if any(tok in mname for tok in tokens):
            # Check if matching ')' occurs before pos
            sub = prefix[m.end() :]
            depth = 1
            for ch in sub:
                if ch == "(":
                    depth += 1
                elif ch == ")":
                    depth -= 1
                    if depth == 0:
                        break
            if depth > 0:
                return True
    return False


def mask_inline_asm_keep_len(masked: str) -> str:
    """Replace MSVC __asm { ... } blocks and single-line __asm statements with spaces, keeping offsets."""
    out = list(masked)
    n = len(masked)
    for m in re.finditer(r"\b(?:__asm|_asm)\b", masked):
        i = m.end()
        while i < n and masked[i].isspace():
            i += 1
        if i < n and masked[i] == "{":
            depth = 1
            out[i] = " "
            i += 1
            while depth > 0 and i < n:
                ch = masked[i]
                if ch == "{":
                    depth += 1
                elif ch == "}":
                    depth -= 1
                if out[i] != "\n":
                    out[i] = " "
                i += 1
        else:
            while i < n and masked[i] not in ("\n", ";"):
                out[i] = " "
                i += 1
    return "".join(out)


def is_ordered_comparison_rhs(line: str, start: int) -> bool:
    pre = line[:start].rstrip()
    return bool(re.search(r"(?:<=|>=|<|>)\s*$", pre))


def is_comparison_context(line: str, start: int, end: int) -> bool:
    pre = line[:start].rstrip()
    post = line[end:].lstrip()
    if re.search(r"(?:<=|>=|==|!=|<|>)\s*$", pre):
        return True
    if re.match(r"^(?:<=|>=|==|!=|<|>)", post):
        return True
    return False


def rewrite_source_text(
    index: ProjectIndex,
    rel_path: str,
    raw_text: str,
    file_path: Path | None = None,
    *,
    collect_missing: bool = False,
) -> FileRewriteResult:
    result = FileRewriteResult(rel_path=rel_path, original_text=raw_text, new_text=raw_text)
    is_skipped = rel_path in index.config.skip_files
    if is_skipped and not collect_missing:
        return result

    fn_map = index.file_funcs.get(rel_path)
    if not fn_map:
        return result

    file_mods = set(index.file_mods.get(rel_path, set()))
    if not file_mods:
        return result

    masked = mask_inline_asm_keep_len(strip_comments_and_strings_keep_len(raw_text))
    masked_lines = masked.splitlines()
    raw_lines = raw_text.splitlines()
    line_starts = build_line_offsets(raw_text)
    pp_mods = active_mods_per_line(masked_lines, file_mods, index.targets)
    spans = find_function_spans(masked, set(fn_map.keys()))
    if not spans:
        return result

    closure = (
        read_tu_closure(index.root, file_path, raw_text)
        if file_path is not None and file_path.exists()
        else masked
    )
    full_declared_syms, full_declared_data_types = parse_tu_declared_symbols(closure)

    # Track new declarations needed at top of file (preserving deterministic insertion order)
    pending_decls: dict[str, str] = {}
    all_edits: list[EditSite] = []

    for span in spans:
        fmod_info = fn_map.get(span.name, {})
        if not fmod_info:
            continue
        local_names = collect_local_names(masked[span.header_start : span.body_end])

        # Compute declarations actually visible before this function (and active for its modules)
        vis_closure = read_visible_closure_before(
            index.root,
            file_path,
            raw_lines,
            masked_lines,
            pp_mods,
            span.start_line,
            set(fmod_info.keys()),
        )
        declared_syms, declared_data_types = parse_tu_declared_symbols(vis_closure)
        # Also include the function itself so self-recursive callbacks never redeclare it
        declared_syms.add(span.name)
        # If a symbol is declared later in the TU (e.g. via a mid-file #include like game_data.h),
        # remember its later type so we never emit a conflicting extern at the top of the file!
        later_only_data_types = {
            k: v for k, v in full_declared_data_types.items() if k not in declared_syms
        }

        # Pre-load native operands for every module owning this function
        native_ops: dict[str, set[int]] = {}
        for mod, (fn_va, fn_size) in fmod_info.items():
            native_ops[mod] = index.verifier.get_function_operands(mod, fn_va, fn_size)

        # First pass inside this function: collect verified array/table data bases
        # (both literal & already-named globals) with their line numbers so we can
        # accurately recognize paired loop end-bounds like `for (a = 0x14d0020; a < 0x14d0c20; ...)`.
        fn_bases: dict[str, list[tuple[int, str, dict[str, Any], int]]] = defaultdict(list)

        # Already-named globals referenced inside the function body (record each line where referenced)
        for ln in range(span.start_line, min(span.end_line + 1, len(masked_lines))):
            mline = masked_lines[ln]
            if not mline.strip() or mline.lstrip().startswith("#"):
                continue
            for ident in set(IDENT_RE.findall(mline)):
                if ident in local_names or ident not in index.data_by_name:
                    continue
                for mod in fmod_info:
                    if mod in index.data_by_name[ident]:
                        bva = index.data_by_name[ident][mod]
                        fn_bases[mod].append((bva, ident, index.dmeta[(mod, bva)], ln))

        # Collect candidate literal matches line-by-line inside this function body
        # Store per-line token info so we can do exact base+bound resolution cleanly.
        line_hex_records: list[tuple[int, re.Match[str], set[str], int]] = []
        for ln in range(span.start_line, min(span.end_line + 1, len(masked_lines))):
            mline = masked_lines[ln]
            if not mline.strip() or mline.lstrip().startswith("#"):
                continue
            eff_mods = set(pp_mods[ln]) & set(fmod_info.keys())
            if not eff_mods:
                continue
            lstart = line_starts[ln]
            for m in HEX_RE.finditer(mline):
                abs_start = lstart + m.start()
                abs_end = lstart + m.end()
                if abs_start < span.body_start or abs_end > span.body_end:
                    continue
                v = int(m.group(1), 16)
                if bin(v).count("1") <= 1:
                    continue
                if (rel_path, v) in index.config.skip_sites:
                    continue
                line_hex_records.append((ln, m, eff_mods, v))
                # Record exact data bases found in single-mod lines
                if len(eff_mods) == 1:
                    mod = next(iter(eff_mods))
                    if v in native_ops[mod] and (mod, v) in index.dmeta:
                        drow = index.dmeta[(mod, v)]
                        dname = drow.get("name")
                        if dname and is_valid_c_ident(dname) and dname not in local_names:
                            fn_bases[mod].append((v, dname, drow, ln))

        # Second pass: resolve each literal in the function
        for ln, m, eff_mods, v in line_hex_records:
            mline = masked_lines[ln]
            rline = raw_lines[ln]
            lstart = line_starts[ln]
            pre = mline[: m.start()].rstrip()
            post = mline[m.end() :].lstrip()

            if is_in_edition_macro(mline, m.start(), index.config.edition_macro_tokens):
                continue

            # Determine syntactic category
            deref_macro = is_in_deref_macro(mline, m.start(), index.config.deref_macros)
            m_fnptr_call = FNPTR_CALL_END_RE.search(pre)
            m_fnptr_cast = None if m_fnptr_call else FNPTR_CAST_END_RE.search(pre)
            is_deref_ptr = bool(DEREF_PTR_CAST_END_RE.search(pre)) and not bool(m_fnptr_call)
            m_char_cast = None if (m_fnptr_call or m_fnptr_cast or is_deref_ptr) else CHAR_CAST_END_RE.search(pre)
            m_void_cast = None if (m_fnptr_call or m_fnptr_cast or is_deref_ptr or m_char_cast) else VOID_CAST_END_RE.search(pre)
            is_other_ptr = (
                bool(ANY_PTR_CAST_END_RE.search(pre))
                and not (m_fnptr_call or m_fnptr_cast or m_char_cast or m_void_cast)
            )

            # Confirm whether m_fnptr_call is actually followed by `)(` (a direct call)
            is_fnptr_call = False
            fnptr_close_end = m.end()
            if m_fnptr_call is not None:
                m_close = re.match(r"^\s*\)\s*(?=\()", mline[m.end() :])
                if m_close:
                    is_fnptr_call = True
                    fnptr_close_end = m.end() + m_close.end()
                else:
                    # Not a call; treat as fnptr cast if inner pattern matches
                    m_fnptr_cast = FNPTR_CAST_END_RE.search(pre)

            if is_other_ptr or is_deref_ptr:
                continue

            is_bare = not (is_fnptr_call or m_fnptr_cast or m_char_cast or m_void_cast)
            if is_bare and deref_macro is None:
                if v in index.config.non_address_constants:
                    continue
                # Reject obvious pointer+offset (`g + 0x1321320`) and bitwise masks
                if re.search(r"[A-Za-z0-9_\)\]]\s*[+-]\s*$", pre):
                    continue
                if re.search(r"[&|^~]\s*$", pre) or re.match(r"^[&|^]", post):
                    continue

            # Resolve against native binary & metadata
            if len(eff_mods) == 1:
                mod = next(iter(eff_mods))
                if v not in native_ops[mod]:
                    continue
                va_kind = index.verifier.classify_va(mod, v)
                if va_kind is None:
                    continue

                # Handle deref macro like I32(0xfc2dec): never emit I32(&sym); log type-mismatch if row exists
                if deref_macro is not None:
                    if va_kind == "data" and (mod, v) in index.dmeta:
                        drow = index.dmeta[(mod, v)]
                        dname = str(drow.get("name") or "")
                        dtype = declared_data_types.get(dname) or str(drow.get("type") or "")
                        if dname:
                            result.type_mismatches.append(
                                TypeMismatchRow(
                                    file=rel_path,
                                    line=ln + 1,
                                    module=mod,
                                    va=v,
                                    symbol=dname,
                                    declared_type=dtype,
                                    access_context=f"{deref_macro}(0x{v:x})",
                                )
                            )
                    continue

                if va_kind == "code":
                    frow = index.fmeta.get((mod, v))
                    if frow is None or not is_usable_c_fn_row(frow):
                        # For bare_code, only report to unnamed.tsv when metadata has an entry
                        # (retired/unnamed function); explicit fnptr/void* casts are always code pointers.
                        if frow is not None or is_fnptr_call or m_fnptr_cast or m_void_cast:
                            cat_label = (
                                "fnptr_call"
                                if is_fnptr_call
                                else ("fnptr_cast" if m_fnptr_cast else ("voidptr_code" if m_void_cast else "bare_code"))
                            )
                            result.unnamed_code.append(
                                UnnamedCodeRow(
                                    module=mod,
                                    va=v,
                                    category=cat_label,
                                    evidence=f"{rel_path}:{ln + 1} {rline.strip()[:80]}",
                                )
                            )
                        continue
                    sym = str(frow["name"])
                    if sym in local_names:
                        continue

                    edit = _build_code_edit(
                        index=index,
                        sym=sym,
                        frow=frow,
                        va=v,
                        ln=ln,
                        lstart=lstart,
                        mline=mline,
                        m=m,
                        pre=pre,
                        is_fnptr_call=is_fnptr_call,
                        m_fnptr_call=m_fnptr_call,
                        fnptr_close_end=fnptr_close_end,
                        m_fnptr_cast=m_fnptr_cast,
                        m_void_cast=m_void_cast,
                        declared_syms=declared_syms,
                        pending_decls=pending_decls,
                    )
                    if edit is not None:
                        all_edits.append(edit)
                    continue

                # va_kind == "data"
                if is_fnptr_call or m_fnptr_cast or m_void_cast:
                    continue

                if m_char_cast is not None:
                    drow = index.dmeta.get((mod, v))
                    if drow is None or not drow.get("name") or not is_valid_c_ident(str(drow["name"])):
                        str_info = index.verifier.read_ascii_string(mod, v)
                        if str_info is not None:
                            sval, ssize = str_info
                            result.missing_data.append(
                                MissingDataRow(
                                    module=mod,
                                    va=v,
                                    name=sanitize_string_name(v, sval),
                                    c_type="char[]",
                                    size=str(ssize),
                                    evidence=f"{rel_path}:{ln + 1} string={sval!r}",
                                )
                            )
                        else:
                            result.missing_data.append(
                                MissingDataRow(
                                    module=mod,
                                    va=v,
                                    name=f"g_{v:x}",
                                    c_type="char[]",
                                    size="",
                                    evidence=f"{rel_path}:{ln + 1} {rline.strip()[:80]}",
                                )
                            )
                        continue

                    sym = str(drow["name"])
                    if sym in local_names:
                        continue
                    edit, tm = _build_charptr_edit(
                        index=index,
                        rel_path=rel_path,
                        mod=mod,
                        sym=sym,
                        drow=drow,
                        va=v,
                        ln=ln,
                        lstart=lstart,
                        mline=mline,
                        m=m,
                        pre=pre,
                        m_char_cast=m_char_cast,
                        declared_syms=declared_syms,
                        declared_data_types=declared_data_types,
                        later_only_data_types=later_only_data_types,
                        pending_decls=pending_decls,
                    )
                    if tm is not None:
                        result.type_mismatches.append(tm)
                    if edit is not None:
                        all_edits.append(edit)
                    continue

                # Bare integer data address (exact row or paired end-of-table bound)
                edit = _build_bare_data_edit(
                    index=index,
                    mod=mod,
                    va=v,
                    ln=ln,
                    lstart=lstart,
                    mline=mline,
                    m=m,
                    pre=pre,
                    fn_bases=fn_bases[mod],
                    local_names=local_names,
                    declared_syms=declared_syms,
                    declared_data_types=declared_data_types,
                    later_only_data_types=later_only_data_types,
                    pending_decls=pending_decls,
                )
                if edit is not None:
                    all_edits.append(edit)
                else:
                    if (mod, v) not in index.dmeta:
                        str_info = index.verifier.read_ascii_string(mod, v)
                        if str_info is not None:
                            sval, ssize = str_info
                            result.missing_data.append(
                                MissingDataRow(
                                    module=mod,
                                    va=v,
                                    name=sanitize_string_name(v, sval),
                                    c_type="char[]",
                                    size=str(ssize),
                                    evidence=f"{rel_path}:{ln + 1} bare string={sval!r}",
                                )
                            )
                        else:
                            result.missing_data.append(
                                MissingDataRow(
                                    module=mod,
                                    va=v,
                                    name=f"g_{v:x}",
                                    c_type="char[]",
                                    size="",
                                    evidence=f"{rel_path}:{ln + 1} {rline.strip()[:80]}",
                                )
                            )
            else:
                # Multi-module active line: replace ONLY if EVERY active module has a named row
                # for the same symbol AND verifies that module's VA in its native function bytes!
                if deref_macro is not None:
                    continue
                # Check code symbol
                code_hits = [
                    (mod, index.fmeta[(mod, v)])
                    for mod in sorted(eff_mods)
                    if (mod, v) in index.fmeta and is_usable_c_fn_row(index.fmeta[(mod, v)])
                ]
                if code_hits and not m_char_cast:
                    sym = str(code_hits[0][1]["name"])
                    if sym in local_names:
                        continue
                    mod_vas = index.fn_by_name.get(sym, {})
                    if eff_mods <= set(mod_vas.keys()) and all(mod_vas[m2] in native_ops[m2] for m2 in eff_mods):
                        edit = _build_code_edit(
                            index=index,
                            sym=sym,
                            frow=code_hits[0][1],
                            va=v,
                            ln=ln,
                            lstart=lstart,
                            mline=mline,
                            m=m,
                            pre=pre,
                            is_fnptr_call=is_fnptr_call,
                            m_fnptr_call=m_fnptr_call,
                            fnptr_close_end=fnptr_close_end,
                            m_fnptr_cast=m_fnptr_cast,
                            m_void_cast=m_void_cast,
                            declared_syms=declared_syms,
                            pending_decls=pending_decls,
                        )
                        if edit is not None:
                            all_edits.append(edit)
                    else:
                        missing_m = sorted(eff_mods - set(mod_vas.keys()))
                        for mm in missing_m:
                            result.unnamed_code.append(
                                UnnamedCodeRow(
                                    module=mm,
                                    va=v,
                                    category="multimod_code",
                                    evidence=f"{rel_path}:{ln + 1} sym={sym} missing in {mm}",
                                )
                            )
                    continue

                # Check data symbol (must exist in EVERY active module AND be verified in native bytes)
                data_hits = [
                    (mod, index.dmeta[(mod, v)])
                    for mod in sorted(eff_mods)
                    if (mod, v) in index.dmeta and index.dmeta[(mod, v)].get("name")
                ]
                if data_hits and not (is_fnptr_call or m_fnptr_cast or m_void_cast):
                    sym = str(data_hits[0][1]["name"])
                    if sym in local_names or not is_valid_c_ident(sym):
                        continue
                    mod_vas = index.data_by_name.get(sym, {})
                    if eff_mods <= set(mod_vas.keys()) and all(mod_vas[m2] in native_ops[m2] for m2 in eff_mods):
                        if m_char_cast is not None:
                            edit, tm = _build_charptr_edit(
                                index=index,
                                rel_path=rel_path,
                                mod=data_hits[0][0],
                                sym=sym,
                                drow=data_hits[0][1],
                                va=v,
                                ln=ln,
                                lstart=lstart,
                                mline=mline,
                                m=m,
                                pre=pre,
                                m_char_cast=m_char_cast,
                                declared_syms=declared_syms,
                                declared_data_types=declared_data_types,
                                later_only_data_types=later_only_data_types,
                                pending_decls=pending_decls,
                            )
                            if tm is not None:
                                result.type_mismatches.append(tm)
                            if edit is not None:
                                all_edits.append(edit)
                        else:
                            edit = _build_bare_data_edit(
                                index=index,
                                mod=data_hits[0][0],
                                va=v,
                                ln=ln,
                                lstart=lstart,
                                mline=mline,
                                m=m,
                                pre=pre,
                                fn_bases=fn_bases[data_hits[0][0]],
                                local_names=local_names,
                                declared_syms=declared_syms,
                                declared_data_types=declared_data_types,
                                later_only_data_types=later_only_data_types,
                                pending_decls=pending_decls,
                            )
                            if edit is not None:
                                all_edits.append(edit)

    if is_skipped or not all_edits:
        return result

    # Apply non-overlapping edits from right to left
    all_edits.sort(key=lambda e: (e.start, e.end))
    filtered_edits: list[EditSite] = []
    last_end = -1
    for ed in all_edits:
        if ed.start >= last_end:
            filtered_edits.append(ed)
            last_end = ed.end

    new_text = raw_text
    for ed in reversed(filtered_edits):
        new_text = new_text[: ed.start] + ed.replacement + new_text[ed.end :]

    # Insert missing declarations at the safe top-of-file offset
    used_syms = {ed.symbol for ed in filtered_edits}
    decls_to_add = [decl for sym, decl in pending_decls.items() if sym in used_syms]
    if decls_to_add:
        ins_off = find_decl_insert_offset(new_text, strip_comments_and_strings_keep_len(new_text))
        block = "".join(f"{d}\n" for d in decls_to_add)
        # Keep clean separation if inserting after #includes
        if ins_off > 0 and not new_text[ins_off - 1 : ins_off] == "\n":
            block = "\n" + block
        new_text = new_text[:ins_off] + block + new_text[ins_off:]

    result.new_text = new_text
    result.edits = filtered_edits
    result.added_decls = decls_to_add
    return result


def _build_code_edit(
    *,
    index: ProjectIndex,
    sym: str,
    frow: dict[str, Any],
    va: int,
    ln: int,
    lstart: int,
    mline: str,
    m: re.Match[str],
    pre: str,
    is_fnptr_call: bool,
    m_fnptr_call: re.Match[str] | None,
    fnptr_close_end: int,
    m_fnptr_cast: re.Match[str] | None,
    m_void_cast: re.Match[str] | None,
    declared_syms: set[str],
    pending_decls: dict[str, str],
) -> EditSite | None:
    cast_sig: tuple[str, str, str] | None = None
    if is_fnptr_call and m_fnptr_call is not None:
        cast_sig = (
            m_fnptr_call.group("ret") or "void",
            m_fnptr_call.group("cc") or "__cdecl",
            m_fnptr_call.group("params") or "void",
        )
        # Replace entire `((ret (__cc*)(params)) 0xVA)` or `(*(ret (__cc*)(params)) 0xVA)`
        start = lstart + m_fnptr_call.start()
        end = lstart + fnptr_close_end
        rep = sym
        cat = "code_fnptr_call"
    elif m_fnptr_cast is not None:
        cast_sig = (
            m_fnptr_cast.group("ret") or "void",
            m_fnptr_cast.group("cc") or "__cdecl",
            m_fnptr_cast.group("params") or "void",
        )
        # Keep the fnptr cast unless header prototype is guaranteed identical; always safe in C89
        start = lstart + m.start()
        end = lstart + m.end()
        rep = sym
        cat = "code_fnptr_cast"
    elif m_void_cast is not None:
        start = lstart + m.start()
        end = lstart + m.end()
        rep = sym
        cat = "code_voidptr"
    else:
        has_cast = bool(INT_CAST_END_RE.search(pre) or ANY_SINGLE_CAST_END_RE.search(pre))
        start = lstart + m.start()
        end = lstart + m.end()
        rep = sym if has_cast else f"(int) {sym}"
        cat = "code_bare"

    needs_decl: str | None = None
    if sym not in declared_syms and sym not in pending_decls:
        decl = synthesize_fn_decl(sym, frow, index.header_fn_protos, cast_sig, index.config.builtin_c_keywords)
        pending_decls[sym] = decl
        needs_decl = decl

    return EditSite(
        start=start,
        end=end,
        replacement=rep,
        category=cat,
        va=va,
        symbol=sym,
        line=ln + 1,
        needs_decl=needs_decl,
    )


def _build_charptr_edit(
    *,
    index: ProjectIndex,
    rel_path: str,
    mod: str,
    sym: str,
    drow: dict[str, Any],
    va: int,
    ln: int,
    lstart: int,
    mline: str,
    m: re.Match[str],
    pre: str,
    m_char_cast: re.Match[str],
    declared_syms: set[str],
    declared_data_types: dict[str, str],
    later_only_data_types: dict[str, str],
    pending_decls: dict[str, str],
) -> tuple[EditSite | None, TypeMismatchRow | None]:
    if sym in declared_syms:
        eff_type = declared_data_types.get(sym) or str(drow.get("type") or "char[]")
        needs_decl: str | None = None
    elif sym in pending_decls:
        m_ex = EXTERN_DATA_RE.match(pending_decls[sym])
        eff_type = f"{normalize_ws(m_ex.group(1))}{m_ex.group(3).strip()}" if m_ex else "char[]"
        needs_decl = None
    else:
        decl, eff_type = synthesize_data_decl(
            sym,
            drow.get("type"),
            index.header_data_decls,
            index.config.builtin_c_keywords,
        )
        later_t = later_only_data_types.get(sym)
        if later_t is not None and normalize_ws(later_t) != normalize_ws(eff_type):
            return None, None
        pending_decls[sym] = decl
        needs_decl = decl

    kind = classify_c_type(eff_type)
    cast_str = m_char_cast.group("cast")
    is_unsigned_cast = bool(m_char_cast.group("sign") and "unsigned" in m_char_cast.group("sign"))
    is_signed_cast = bool(m_char_cast.group("sign") and "signed" in m_char_cast.group("sign"))
    has_lparen = bool(m_char_cast.group("lparen"))

    end_col = m.end()
    if has_lparen:
        m_rp = re.match(r"^\s*\)", mline[end_col:])
        if m_rp:
            end_col += m_rp.end()
        else:
            # Unmatched paren; be conservative
            return None, None

    start_col = m_char_cast.start()

    # Check if wrapped in redundant outer parens like `((char*)0x600444)`
    if (
        start_col > 0
        and mline[start_col - 1] == "("
        and end_col < len(mline)
        and mline[end_col] == ")"
        and not re.search(r"[\*A-Za-z0-9_]\s*$", mline[: start_col - 1])
    ):
        # Only collapse outer parens when emitting plain symbol (not a cast)
        can_collapse_outer = True
    else:
        can_collapse_outer = False

    if kind == "char_1d" and not is_unsigned_cast and not is_signed_cast:
        rep = sym
        if can_collapse_outer:
            start_col -= 1
            end_col += 1
        cat = "string_charptr" if index.verifier.read_ascii_string(mod, va) is not None else "data_charptr"
    elif kind == "uchar_1d" and is_unsigned_cast:
        rep = sym
        if can_collapse_outer:
            start_col -= 1
            end_col += 1
        cat = "data_charptr"
    elif kind in ("array", "char_1d", "uchar_1d"):
        rep = f"{cast_str} {sym}"
        cat = "string_charptr" if index.verifier.read_ascii_string(mod, va) is not None else "data_charptr"
    else:
        # Scalar or pointer declared type accessed via (char*) 0xVA -> record type mismatch
        # and still safely refer to its address only if not dereferenced. Actually, wait:
        # for scalar/pointer, `(char*) &sym` is a pointer-cast of `&sym`; report mismatch and skip
        # to avoid emitting `(char*) &name` casts on mismatched scalar globals.
        if sym in pending_decls and needs_decl is not None:
            del pending_decls[sym]
        return (
            None,
            TypeMismatchRow(
                file=rel_path,
                line=ln + 1,
                module=mod,
                va=va,
                symbol=sym,
                declared_type=eff_type,
                access_context=f"{cast_str} 0x{va:x}",
            ),
        )

    return (
        EditSite(
            start=lstart + start_col,
            end=lstart + end_col,
            replacement=rep,
            category=cat,
            va=va,
            symbol=sym,
            line=ln + 1,
            needs_decl=needs_decl,
        ),
        None,
    )


def _build_bare_data_edit(
    *,
    index: ProjectIndex,
    mod: str,
    va: int,
    ln: int,
    lstart: int,
    mline: str,
    m: re.Match[str],
    pre: str,
    fn_bases: list[tuple[int, str, dict[str, Any], int]],
    local_names: set[str],
    declared_syms: set[str],
    declared_data_types: dict[str, str],
    later_only_data_types: dict[str, str],
    pending_decls: dict[str, str],
) -> EditSite | None:
    # First check if `va` is a loop/comparison end-bound of a nearby array/table base in the same function
    # (prefer `base + offset` over an adjacent unrelated global at `base + size`!).
    in_cmp = is_comparison_context(mline, m.start(), m.end())
    ordered_rhs = is_ordered_comparison_rhs(mline, m.start())
    best_bound: tuple[int, int, str, dict[str, Any]] | None = None
    if in_cmp:
        # Check whether the same line has an unnamed earlier hex literal base (e.g. `for (idx = 0x6f58b0; idx < 0x6f5a70; ...)`)
        same_line_hexes = [int(hm.group(1), 16) for hm in HEX_RE.finditer(mline[: m.start()])]
        same_line_earlier_unnamed = [
            hv for hv in same_line_hexes if hv < va and va - hv <= index.config.same_line_bound_max_span and (mod, hv) not in index.dmeta
        ]
        for bva, bsym, brow, bln in fn_bases:
            if bva >= va:
                continue
            # Require the base to be an array/table type (never a scalar/pointer like `int gm_LocalPlayerSlot`)
            btype = declared_data_types.get(bsym) or str(brow.get("type") or "")
            if btype and classify_c_type(btype) in ("scalar", "pointer"):
                continue
            off = va - bva
            # Never pair with an older base if the same line initializes a closer unnamed base
            if any(bva < uv < va for uv in same_line_earlier_unnamed):
                continue
            bsize = brow.get("size")
            max_span = index.config.same_line_bound_max_span if bln == ln else index.config.table_bound_max_span
            if isinstance(bsize, int) and bsize > 0:
                if off <= bsize:
                    if best_bound is None or off < best_bound[0]:
                        best_bound = (off, bva, bsym, brow)
            elif off <= max_span and 0 <= ln - bln <= 40:
                if best_bound is None or off < best_bound[0]:
                    best_bound = (off, bva, bsym, brow)

    # Prefer `best_bound` when on the RHS of `<`, `<=`, `>=`, `>` (loop upper bound),
    # or when `exact_row` is absent, or when `off == brow["size"]`.
    exact_row = index.dmeta.get((mod, va))
    use_bound = False
    if best_bound is not None:
        off, _bva, _bsym, brow = best_bound
        if ordered_rhs or exact_row is None or (isinstance(brow.get("size"), int) and off == brow["size"]):
            use_bound = True

    if use_bound and best_bound is not None:
        off, _bva, sym, drow = best_bound
        cat = "bare_data_bound"
    elif ordered_rhs:
        # Never replace an ordered loop upper bound (`p < 0xEND`, `p >= 0xEND`) with an
        # unrelated adjacent global that happens to sit right after an unnamed table!
        return None
    elif exact_row is not None and exact_row.get("name") and is_valid_c_ident(str(exact_row["name"])):
        sym = str(exact_row["name"])
        if sym in local_names:
            return None
        drow = exact_row
        off = 0
        cat = "bare_data_exact"
    else:
        return None

    if sym in declared_syms:
        eff_type = declared_data_types.get(sym) or str(drow.get("type") or "char[]")
        needs_decl: str | None = None
    elif sym in pending_decls:
        m_ex = EXTERN_DATA_RE.match(pending_decls[sym])
        eff_type = f"{normalize_ws(m_ex.group(1))}{m_ex.group(3).strip()}" if m_ex else "char[]"
        needs_decl = None
    else:
        decl, eff_type = synthesize_data_decl(
            sym,
            drow.get("type"),
            index.header_data_decls,
            index.config.builtin_c_keywords,
        )
        later_t = later_only_data_types.get(sym)
        if later_t is not None and normalize_ws(later_t) != normalize_ws(eff_type):
            return None
        pending_decls[sym] = decl
        needs_decl = decl

    kind = classify_c_type(eff_type)
    addr_expr = sym if kind in ("char_1d", "uchar_1d", "array") else f"&{sym}"
    m_int_cast = INT_CAST_END_RE.search(pre)

    if off == 0:
        if m_int_cast is not None:
            start = lstart + m.start()
            end = lstart + m.end()
            rep = addr_expr
        else:
            start = lstart + m.start()
            end = lstart + m.end()
            rep = f"(int) {addr_expr}"
    else:
        if m_int_cast is not None:
            start = lstart + m_int_cast.start()
            end = lstart + m.end()
        else:
            start = lstart + m.start()
            end = lstart + m.end()
        rep = f"((int) {addr_expr} + 0x{off:x})"

    return EditSite(
        start=start,
        end=end,
        replacement=rep,
        category=cat,
        va=va,
        symbol=sym,
        line=ln + 1,
        needs_decl=needs_decl,
    )


def collect_target_files(root: Path, paths: list[str]) -> list[Path]:
    if not paths:
        return sorted((root / "src").rglob("*.c"))
    out: list[Path] = []
    for p_str in paths:
        p = Path(p_str)
        if not p.is_absolute():
            p = (root / p).resolve()
        if p.is_dir():
            out.extend(sorted(p.rglob("*.c")))
        elif p.is_file():
            out.append(p)
    return sorted(set(out))


def revert_file_to_head(root: Path, rel_path: str) -> None:
    """Restore a file to HEAD's exact bytes without running git restore."""
    proc = subprocess.run(
        ["git", "show", f"HEAD:{rel_path}"],
        cwd=root,
        check=True,
        capture_output=True,
    )
    (root / rel_path).write_bytes(proc.stdout)


def write_missing_reports(
    report_dir: Path,
    results: list[FileRewriteResult],
) -> tuple[int, int, int]:
    report_dir.mkdir(parents=True, exist_ok=True)

    # Deduplicate data-rows by (module, va)
    data_map: dict[tuple[str, int], MissingDataRow] = {}
    for res in results:
        for r in res.missing_data:
            key = (r.module, r.va)
            if key not in data_map:
                data_map[key] = r
    data_lines = ["module\tva\tname\tc_type\tsize\tevidence\n"]
    for _, r in sorted(data_map.items()):
        data_lines.append(f"{r.module}\t0x{r.va:x}\t{r.name}\t{r.c_type}\t{r.size}\t{r.evidence}\n")
    (report_dir / "data-rows.tsv").write_text("".join(data_lines), encoding="utf-8")

    # Deduplicate unnamed code by (module, va)
    unnamed_map: dict[tuple[str, int], UnnamedCodeRow] = {}
    for res in results:
        for r in res.unnamed_code:
            key = (r.module, r.va)
            if key not in unnamed_map:
                unnamed_map[key] = r
    unnamed_lines = ["module\tva\tcategory\tevidence\n"]
    for _, r in sorted(unnamed_map.items()):
        unnamed_lines.append(f"{r.module}\t0x{r.va:x}\t{r.category}\t{r.evidence}\n")
    (report_dir / "unnamed.tsv").write_text("".join(unnamed_lines), encoding="utf-8")

    # Type mismatches
    tm_seen: set[tuple[str, int, str, int]] = set()
    tm_lines = ["file\tline\tmodule\tva\tsymbol\tdeclared_type\taccess_context\n"]
    tm_count = 0
    for res in results:
        for r in res.type_mismatches:
            key = (r.file, r.line, r.module, r.va)
            if key in tm_seen:
                continue
            tm_seen.add(key)
            tm_count += 1
            tm_lines.append(
                f"{r.file}\t{r.line}\t{r.module}\t0x{r.va:x}\t{r.symbol}\t{r.declared_type}\t{r.access_context}\n"
            )
    (report_dir / "type-mismatch.tsv").write_text("".join(tm_lines), encoding="utf-8")

    return len(data_map), len(unnamed_map), tm_count


def process_paths(
    index: ProjectIndex,
    files: list[Path],
    *,
    apply: bool = False,
    collect_missing: bool = False,
) -> list[FileRewriteResult]:
    results: list[FileRewriteResult] = []
    for path in files:
        try:
            rel_path = str(path.resolve().relative_to(index.root.resolve()))
        except ValueError:
            rel_path = str(path)
        raw = path.read_text(encoding="latin-1")
        res = rewrite_source_text(index, rel_path, raw, file_path=path, collect_missing=collect_missing)
        if res.changed and apply:
            path.write_text(res.new_text, encoding="latin-1", newline="")
        results.append(res)
    return results


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Replace hard-coded string, code, and bare integer addresses with verified Rebrew symbols."
    )
    parser.add_argument("--apply", action="store_true", help="Write changes to disk (default: dry run).")
    parser.add_argument("--config", type=Path, default=None, help="Path to tool TOML configuration.")
    parser.add_argument("--root", type=Path, default=None, help="Project root (default: walk up for rebrew-project.toml).")
    parser.add_argument(
        "--report-missing",
        type=Path,
        default=None,
        help="Write data-rows.tsv, unnamed.tsv, and type-mismatch.tsv to this directory.",
    )
    parser.add_argument(
        "--revert-file",
        action="append",
        default=[],
        help="Restore relative file path(s) to HEAD's exact bytes and exit.",
    )
    parser.add_argument("paths", nargs="*", help="Optional .c files or directories to process (default: src/).")
    return parser.parse_args(argv)


def main(
    argv: list[str] | None = None,
    *,
    verifier_factory: Callable[[Path, dict[str, TargetSpec]], NativeVerifier] | None = None,
) -> int:
    args = parse_args(argv)
    root = find_project_root(args.root)

    if args.revert_file:
        for rel in args.revert_file:
            revert_file_to_head(root, rel)
            print(f"reverted {rel}")
        return 0

    targets = load_targets(root)
    verifier = verifier_factory(root, targets) if verifier_factory is not None else PeNativeVerifier(root, targets)
    index = build_project_index(root, config_path=args.config, verifier=verifier)
    files = collect_target_files(root, args.paths)
    results = process_paths(
        index,
        files,
        apply=args.apply,
        collect_missing=args.report_missing is not None,
    )

    changed_files = [r for r in results if r.changed]
    total_sites = sum(len(r.edits) for r in changed_files)
    by_cat: dict[str, int] = defaultdict(int)
    for res in changed_files:
        for ed in res.edits:
            by_cat[ed.category] += 1
        cats = ", ".join(sorted({ed.category for ed in res.edits}))
        print(f"{'APPLIED' if args.apply else 'WOULD EDIT'} {res.rel_path}: {len(res.edits)} sites ({cats})")

    if args.report_missing is not None:
        n_data, n_code, n_tm = write_missing_reports(args.report_missing, results)
        print(
            f"Missing reports written to {args.report_missing}: "
            f"{n_data} data rows, {n_code} unnamed code addresses, {n_tm} type mismatches"
        )

    cat_summary = ", ".join(f"{k}={v}" for k, v in sorted(by_cat.items()))
    mode = "applied" if args.apply else "dry run"
    print(f"Summary ({mode}): {len(files)} scanned, {len(changed_files)} changed, {total_sites} sites ({cat_summary})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

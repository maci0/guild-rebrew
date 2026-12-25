"""Type raw pointer-cast record accesses into packed C89 structs via clang's AST.

Usage:
    uv run --frozen python scripts/type_records.py [--apply] [--messages]
        [--record ID ...] [--config PATH] [--scan-root PATH] [--gate]
        [--baseline-dir PATH] [--log PATH] [--jobs N] [--print-seeds]
        [PATHS...]

Without ``--apply``, prints what would change (generated headers and rewritten C
files) and writes nothing. ``--messages`` additionally runs
``type_messages.run_tool`` with the same apply/gate settings. Requires clang
on ``PATH`` (falls back to ``/usr/bin/clang``).
Configuration (record strides, tables, producer functions, out-parameters,
field-to-record links, and field name sources) lives in
``scripts/records.toml`` unless ``--config`` overrides it.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import shutil
import subprocess
import sys
import tomllib
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

# Resolve via PATH: the old hardcoded /usr/bin/clang skipped the whole
# type_records test module on hosts where clang lives elsewhere (nix,
# Homebrew /opt/homebrew/bin/clang), and failed with FileNotFoundError
# there instead of a clean gate message.
CLANG_BIN = shutil.which("clang") or "/usr/bin/clang"

TARGET_DEFINES: dict[str, tuple[str, ...]] = {
    "GOLDTL": ("-DREBREW_GOLDTL",),
    "GOLD": ("-DREBREW_GOLD",),
    "GOLDDETL": ("-DREBREW_GOLDDETL",),
    "SERVER": ("-DREBREW_SERVER", "-DREBREW_LEGACY_SERVER_LAYOUT"),
    "SERVERDE": ("-DREBREW_SERVER", "-DREBREW_SERVERDE"),
}

# Portable C89 types allowed inside generated packed record structs:
# canonical_type -> (byte_size, union_member_suffix)
PORTABLE_TYPES: dict[str, tuple[int, str]] = {
    "char": (1, "c"),
    "signed char": (1, "s8"),
    "unsigned char": (1, "u8"),
    "short": (2, "s16"),
    "unsigned short": (2, "u16"),
    "int": (4, "s32"),
    "unsigned int": (4, "u32"),
    "long": (4, "l32"),
    "unsigned long": (4, "ul32"),
    "float": (4, "f32"),
    "double": (8, "f64"),
    "char *": (4, "p"),
    "unsigned char *": (4, "up"),
    "signed char *": (4, "sp"),
    "void *": (4, "vp"),
    "int *": (4, "ip"),
    "unsigned int *": (4, "uip"),
    "short *": (4, "s16p"),
    "unsigned short *": (4, "u16p"),
    "float *": (4, "fp"),
    "double *": (4, "dp"),
    "char **": (4, "pp"),
    "void **": (4, "vpp"),
}

SCALAR_SIZES: dict[str, int] = {
    "char": 1,
    "signed char": 1,
    "unsigned char": 1,
    "short": 2,
    "unsigned short": 2,
    "int": 4,
    "unsigned int": 4,
    "long": 4,
    "unsigned long": 4,
    "float": 4,
    "double": 8,
    "__int64": 8,
    "long long": 8,
    "unsigned long long": 8,
    "unsigned __int64": 8,
}

UNTYPED_VAR_TYPES: frozenset[str] = frozenset(
    {
        "char *",
        "unsigned char *",
        "signed char *",
        "void *",
        "int",
        "unsigned int",
        "short *",
        "unsigned short *",
        "int *",
        "unsigned int *",
    }
)

PLACEHOLDER_FIELD_RE = re.compile(
    r"^(pad|unk_|f_|field_|value_|ptr_|flags_|class_|rank_|state_|level_|name_|x[0-9a-f]+$)",
    re.IGNORECASE,
)

C_IDENT_CHAR_RE = re.compile(rb"[A-Za-z0-9_]")


@dataclass(frozen=True)
class OutParamSpec:
    """One out-parameter: the producer function and its parameter index."""

    function: str
    param_index: int


@dataclass(frozen=True)
class NameSourceSpec:
    """Where a field name is taken from: header, struct, or type binding."""

    header: str | None = None
    struct: str | None = None
    type_id: str | None = None


@dataclass(frozen=True)
class RecordSpec:
    """One record type from ``records.toml``: struct, tables, and producers."""

    record_id: str
    struct_name: str
    header: str
    include: str
    stride: int
    tables: tuple[str, ...]
    table_addrs: tuple[int, ...]
    table_struct_types: tuple[str, ...]
    producer_functions: tuple[str, ...]
    out_params: tuple[OutParamSpec, ...]
    field_records: dict[int, str]
    name_sources: tuple[NameSourceSpec, ...]
    field_names: dict[int, str] = field(default_factory=dict)
    byte_span_names: dict[int, str] = field(default_factory=dict)
    seed_params: tuple[tuple[str, int], ...] = ()
    skip_files: tuple[str, ...] = ()
    targets: tuple[str, ...] = ()
    existing_header: bool = False
    seed_locals: tuple[tuple[str, str], ...] = ()
    consumer_params: tuple[OutParamSpec, ...] = ()
    stack_storage: bool = False
    field_limit: int | None = None
    access_views: bool = False
    access_macros: tuple[tuple[str, str], ...] = ()


@dataclass(frozen=True)
class ByteEdit:
    """One byte-span replacement in a rewritten source file."""

    start: int
    end: int
    replacement: bytes


@dataclass
class StructLayout:
    """Resolved struct layout: generated header text and the access map."""

    spec: RecordSpec
    header_text: str
    # (offset, canonical_c_type) -> member expression suffix (e.g. "entity_id" or "home_building.p")
    access_map: dict[tuple[int, str], str]
    untyped_conflicts: list[str]


@dataclass
class FileRewriteResult:
    """Outcome of one file rewrite: before/after bytes and edit counts."""

    path: Path
    rel_path: str
    changed: bool
    new_bytes: bytes
    orig_bytes: bytes
    casts_before: int
    casts_after: int
    casts_removed: int
    casts_added: int
    vars_rewritten: int
    derefs_rewritten: int


@dataclass
class GateRowVerdict:
    """One function row's verification verdict, for the gate comparison."""

    va: int
    status: str
    obj_size: int | None
    match_count: int | None
    reloc_count: int | None
    mismatches: list[dict[str, Any]] | None


def find_project_root(start: Path) -> Path:
    """Walk up from ``start`` until a directory containing ``rebrew-project.toml`` is found."""
    cur = start.resolve()
    if cur.is_file():
        cur = cur.parent
    for parent in (cur, *cur.parents):
        if (parent / "rebrew-project.toml").is_file():
            return parent
    msg = f"Could not find rebrew-project.toml above {start}"
    raise FileNotFoundError(msg)


def load_records_config(config_path: Path) -> tuple[list[str], dict[str, RecordSpec]]:
    """Load record specifications from ``records.toml``."""
    raw = tomllib.loads(config_path.read_text(encoding="utf-8"))
    settings = raw.get("settings", {})
    default_records = list(settings.get("default_records", []))
    records: dict[str, RecordSpec] = {}
    for rec_id, table in raw.get("records", {}).items():
        out_params = tuple(
            OutParamSpec(function=str(op["function"]), param_index=int(op["param_index"]))
            for op in table.get("out_params", [])
        )
        field_records = {int(str(k), 0): str(v) for k, v in table.get("field_records", {}).items()}
        field_names = {int(str(k), 0): str(v) for k, v in table.get("field_names", {}).items()}
        byte_span_names = {
            int(str(k), 0): str(v) for k, v in table.get("byte_span_names", {}).items()
        }
        name_sources = tuple(
            NameSourceSpec(
                header=ns.get("header"),
                struct=ns.get("struct"),
                type_id=ns.get("type_id"),
            )
            for ns in table.get("name_sources", [])
        )
        seed_params_list: list[tuple[str, int]] = []
        for entry in table.get("seed_params", []):
            fn_name, idx_str = str(entry).rsplit(":", 1)
            seed_params_list.append((fn_name, int(idx_str)))
        seed_locals_list: list[tuple[str, str]] = []
        for entry in table.get("seed_locals", []):
            fn_name, var_name = str(entry).rsplit(":", 1)
            seed_locals_list.append((fn_name, var_name))
        records[rec_id] = RecordSpec(
            record_id=rec_id,
            struct_name=str(table["struct_name"]),
            header=str(table["header"]),
            include=str(table["include"]),
            stride=int(table["stride"]),
            tables=tuple(str(x) for x in table.get("tables", [])),
            table_addrs=tuple(int(x) for x in table.get("table_addrs", [])),
            table_struct_types=tuple(str(x) for x in table.get("table_struct_types", [])),
            producer_functions=tuple(str(x) for x in table.get("producer_functions", [])),
            out_params=out_params,
            field_records=field_records,
            name_sources=name_sources,
            field_names=field_names,
            byte_span_names=byte_span_names,
            seed_params=tuple(seed_params_list),
            skip_files=tuple(str(x) for x in table.get("skip_files", [])),
            targets=tuple(str(x) for x in table.get("targets", [])),
            existing_header=bool(table.get("existing_header", False)),
            seed_locals=tuple(seed_locals_list),
            consumer_params=tuple(
                OutParamSpec(str(cp["function"]), int(cp["param_index"]))
                for cp in table.get("consumer_params", [])
            ),
            stack_storage=bool(table.get("stack_storage", False)),
            field_limit=int(table["field_limit"]) if "field_limit" in table else None,
            access_views=bool(table.get("access_views", False)),
            access_macros=tuple(
                (str(k), str(v)) for k, v in settings.get("access_macros", {}).items()
            ),
        )
    if not default_records:
        default_records = list(records.keys())
    return default_records, records


def normalize_type(raw_type: str) -> str:
    """Normalize a clang qualType string into a canonical C89 type spelling."""
    s = re.sub(r"\b(const|volatile|restrict)\b", "", raw_type)
    s = re.sub(r"\s+", " ", s).strip()
    # Normalize pointer spacing: "char*" -> "char *", "char * *" -> "char **"
    s = re.sub(r"\s*\*", " *", s)
    s = re.sub(r"\*\s+\*", "**", s)
    s = re.sub(r"\*\s+\*", "**", s)
    s = re.sub(r"\s+", " ", s).strip()
    aliases = {
        "signed short": "short",
        "short int": "short",
        "signed short int": "short",
        "unsigned short int": "unsigned short",
        "signed int": "int",
        "signed": "int",
        "unsigned": "unsigned int",
        "signed long": "long",
        "long int": "long",
        "signed long int": "long",
        "unsigned long int": "unsigned long",
        "signed short *": "short *",
        "signed int *": "int *",
        "signed long *": "long *",
    }
    return aliases.get(s, s)


def node_qual_type(node: dict[str, Any]) -> str:
    t = node.get("type")
    if not isinstance(t, dict):
        return ""
    raw = str(t.get("desugaredQualType") or t.get("qualType") or "")
    return normalize_type(raw)


def node_written_type(node: dict[str, Any]) -> str:
    t = node.get("type")
    if not isinstance(t, dict):
        return ""
    return normalize_type(str(t.get("qualType") or ""))


def ptr_elem_size(type_str: str) -> int | None:
    """Element byte size for pointer arithmetic (1 for integer arithmetic)."""
    t = normalize_type(type_str)
    array = re.fullmatch(r"(.+)\[\d+\]", t)
    if array is not None:
        return SCALAR_SIZES.get(array[1])
    if t in SCALAR_SIZES:
        return 1
    if t.endswith("*"):
        inner = t[:-1].strip()
        if inner.endswith("*"):
            return 4
        if inner == "void":
            return 1
        return SCALAR_SIZES.get(inner)
    return None


def strip_parens_implicit(node: dict[str, Any]) -> dict[str, Any]:
    cur = node
    while cur.get("kind") in ("ImplicitCastExpr", "ParenExpr") and cur.get("inner"):
        cur = cur["inner"][0]
    return cur


def strip_all_casts(node: dict[str, Any]) -> dict[str, Any]:
    cur = node
    while cur.get("kind") in ("ImplicitCastExpr", "ParenExpr", "CStyleCastExpr") and cur.get(
        "inner"
    ):
        cur = cur["inner"][0]
    return cur


def eval_int(node: dict[str, Any]) -> int | None:
    n = strip_parens_implicit(node)
    k = n.get("kind")
    if k == "IntegerLiteral":
        val = n.get("value")
        return int(val) if val is not None else None
    if k == "UnaryOperator" and n.get("opcode") == "-" and n.get("inner"):
        v = eval_int(n["inner"][0])
        return -v if v is not None else None
    if k == "UnaryOperator" and n.get("opcode") == "+" and n.get("inner"):
        return eval_int(n["inner"][0])
    if k == "BinaryOperator" and len(n.get("inner", [])) == 2:
        a = eval_int(n["inner"][0])
        b = eval_int(n["inner"][1])
        if a is not None and b is not None:
            op = n.get("opcode")
            if op == "+":
                return a + b
            if op == "-":
                return a - b
            if op == "*":
                return a * b
    return None


def is_null_literal_expr(node: dict[str, Any]) -> bool:
    """Return True if node is 0, NULL, or (T*)0."""
    n = strip_all_casts(node)
    return eval_int(n) == 0


def is_macro_loc(spot: dict[str, Any] | None) -> bool:
    if not isinstance(spot, dict):
        return True
    return "expansionLoc" in spot or "spellingLoc" in spot or "offset" not in spot


def node_byte_span(node: dict[str, Any]) -> tuple[int, int] | None:
    rng = node.get("range")
    if not isinstance(rng, dict):
        return None
    begin = rng.get("begin")
    end = rng.get("end")
    if is_macro_loc(begin) or is_macro_loc(end):
        return None
    assert isinstance(begin, dict) and isinstance(end, dict)
    b = int(begin["offset"])
    e = int(end["offset"]) + int(end.get("tokLen", 0))
    if e < b:
        return None
    return (b, e)


def decl_name_span(node: dict[str, Any]) -> tuple[int, int] | None:
    loc = node.get("loc")
    if is_macro_loc(loc):
        return None
    assert isinstance(loc, dict)
    b = int(loc["offset"])
    return (b, b + int(loc.get("tokLen", 0)))


def clang_flags_for(
    root: Path, defines: tuple[str, ...], extra_includes: tuple[Path, ...] = ()
) -> list[str]:
    flags = [
        CLANG_BIN,
        "-fsyntax-only",
        "-Xclang",
        "-ast-dump=json",
        "--target=i686-pc-windows-msvc",
        "-fms-extensions",
        "-fms-compatibility",
        "-std=c89",
        "-w",
        *defines,
        "-D_WIN32_WINNT=0x0400",
        f"-I{root / 'src/Develop'}",
        f"-I{root / 'references/zlib-1.1.3'}",
        f"-I{root / 'src'}",
    ]
    flags.extend(f"-I{inc}" for inc in extra_includes)
    return flags


def parse_clang_ast(
    path: Path,
    root: Path,
    defines: tuple[str, ...] = ("-DREBREW_GOLDTL",),
    extra_includes: tuple[Path, ...] = (),
) -> dict[str, Any] | None:
    res = subprocess.run(
        [*clang_flags_for(root, defines, extra_includes), str(path)],
        capture_output=True,
        text=True,
        check=False,
    )
    if not res.stdout.strip():
        return None
    try:
        parsed: dict[str, Any] = json.loads(res.stdout)
    except json.JSONDecodeError:
        return None
    else:
        return parsed


def needed_target_configs(raw_bytes: bytes) -> list[str]:
    """Return the subset of target preprocessor configs relevant to a source file."""
    configs = ["GOLDTL"]
    if re.search(rb"\bREBREW_GOLD\b", raw_bytes):
        configs.append("GOLD")
    if b"REBREW_GOLDDETL" in raw_bytes:
        configs.append("GOLDDETL")
    if re.search(rb"\bREBREW_SERVER\b", raw_bytes):
        configs.append("SERVER")
    if b"REBREW_SERVERDE" in raw_bytes:
        configs.append("SERVERDE")
    return configs


def track_node_file(node: dict[str, Any], inherited: str) -> str:
    for key in ("loc", "range"):
        spot = node.get(key)
        if isinstance(spot, dict):
            if key == "range":
                spot = spot.get("begin")
            if isinstance(spot, dict) and "file" in spot:
                return str(spot["file"])
    return inherited


def compute_record_field_offsets(
    record_decl: dict[str, Any],
    packed: bool = False,
) -> list[tuple[str, int, str, int, bool]]:
    """Estimate (field_name, byte_offset, c_type, size, is_array) for a RecordDecl."""
    is_union = record_decl.get("tagUsed") == "union"
    fields: list[tuple[str, int, str, int, bool]] = []
    offset = 0
    for child in record_decl.get("inner", []) or []:
        if child.get("kind") != "FieldDecl":
            continue
        fname = str(child.get("name") or "")
        qtype = node_qual_type(child)
        # Check array type like "int[8]" or "unsigned char[0x10]"
        arr_m = re.match(r"^(.+?)\s*\[(\d+)\]$", qtype)
        is_array = arr_m is not None
        if arr_m is not None:
            elem_t = normalize_type(arr_m.group(1))
            count = int(arr_m.group(2))
            elem_sz = 4 if elem_t.endswith("*") else SCALAR_SIZES.get(elem_t, 1)
            align = 1 if packed else min(elem_sz, 4)
            size = elem_sz * count
        elif qtype.endswith("*"):
            size = 4
            align = 1 if packed else 4
        else:
            size = SCALAR_SIZES.get(qtype, 4)
            align = 1 if packed else min(size, 4)

        if not is_union:
            if align > 1 and offset % align != 0:
                offset += align - (offset % align)
            cur_off = offset
            offset += size
        else:
            cur_off = 0
        fields.append((fname, cur_off, qtype, size, is_array))
    return fields


def harvest_field_names(spec: RecordSpec, root: Path) -> dict[int, tuple[str, bool]]:
    """Harvest offset -> (field_name, is_array) from rebrew-types.toml and configured headers."""
    names: dict[int, tuple[str, bool]] = {}
    types_toml_path = root / "rebrew-types.toml"
    types_data: dict[str, Any] = {}
    if types_toml_path.is_file():
        types_data = tomllib.loads(types_toml_path.read_text(encoding="utf-8")).get("types", {})

    for src in spec.name_sources:
        if src.type_id and src.type_id in types_data:
            t_entry = types_data[src.type_id]
            for target_key in ("GOLDTL", "GOLD", "GOLDDETL", "SERVER", "SERVERDE"):
                if target_key in t_entry:
                    offsets_tbl = t_entry[target_key].get("offsets", {})
                    for fname, off_val in offsets_tbl.items():
                        off_int = int(off_val)
                        if off_int not in names and not PLACEHOLDER_FIELD_RE.match(str(fname)):
                            names[off_int] = (str(fname), False)
                    break

        if src.header and src.struct:
            hpath = root / src.header
            if not hpath.is_file():
                continue
            htext = hpath.read_text(encoding="latin-1")
            packed = "#pragma pack(push, 1)" in htext
            ast = parse_clang_ast(hpath, root)
            if ast is None:
                continue
            target_struct = src.struct
            for decl in ast.get("inner", []) or []:
                if decl.get("kind") == "RecordDecl" and decl.get("name") == target_struct:
                    for fname, off_int, _qtype, _sz, is_arr in compute_record_field_offsets(
                        decl, packed=packed
                    ):
                        if fname and off_int not in names and not PLACEHOLDER_FIELD_RE.match(fname):
                            names[off_int] = (fname, is_arr)
    for offset, field_name in (*spec.field_names.items(), *spec.byte_span_names.items()):
        if offset < 0 or offset >= spec.stride:
            message = f"{spec.record_id}: field offset {offset:#x} outside stride {spec.stride:#x}"
            raise ValueError(message)
        if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", field_name) is None:
            message = f"{spec.record_id}: invalid C field name {field_name!r}"
            raise ValueError(message)
    for offset, field_name in spec.field_names.items():
        names[offset] = (field_name, False)
    return names


def _is_unnamed_record_type(qtype: str) -> bool:
    return qtype.startswith(("union ", "struct ")) and (
        "(unnamed" in qtype or "(anonymous" in qtype
    )


def harvest_accesses_from_existing_header(
    header_path: Path,
    struct_name: str,
    root: Path,
    defines: tuple[str, ...] = ("-DREBREW_GOLDTL",),
    *,
    byte_span_names: dict[int, str] | None = None,
) -> dict[int, set[str]]:
    """Read back (offset -> set of C types) from an already-generated packed struct header."""
    accesses: dict[int, set[str]] = defaultdict(set)
    if not header_path.is_file():
        return accesses
    ast = parse_clang_ast(header_path, root, defines=defines)
    if ast is None:
        return accesses

    def walk_fields(record: dict[str, Any], base_off: int) -> int:
        is_union = record.get("tagUsed") == "union"
        off = 0
        max_sz = 0
        pending_anon: dict[str, dict[str, Any]] = {}
        for child in record.get("inner", []) or []:
            ck = child.get("kind")
            if ck == "RecordDecl":
                cid = str(child.get("id") or "")
                pending_anon[cid] = child
                continue
            if ck != "FieldDecl":
                continue
            fname = str(child.get("name") or "")
            qtype = node_qual_type(child)
            # Check if this FieldDecl uses an anonymous nested union/struct
            anon_rec: dict[str, Any] | None = None
            if _is_unnamed_record_type(qtype) and pending_anon:
                # Match the most recently defined inner RecordDecl
                _, anon_rec = pending_anon.popitem()
            if anon_rec is not None:
                cur_base = base_off if is_union else base_off + off
                sub_sz = walk_fields(anon_rec, cur_base)
                if is_union:
                    max_sz = max(max_sz, sub_sz)
                else:
                    off += sub_sz
                continue

            arr_m = re.match(r"^(.+?)\s*\[(\d+)\]$", qtype)
            if arr_m is not None:
                elem_t = normalize_type(arr_m.group(1))
                cnt = int(arr_m.group(2))
                elem_sz = PORTABLE_TYPES[elem_t][0] if elem_t in PORTABLE_TYPES else 1
                sz = elem_sz * cnt
                cur_base = base_off if is_union else base_off + off
                named_span = byte_span_names is not None and byte_span_names.get(cur_base) == fname
                if (
                    not named_span
                    and not fname.startswith("pad_")
                    and elem_t in PORTABLE_TYPES
                    and elem_sz == 1
                ):
                    for delta in range(cnt):
                        accesses[cur_base + delta].add(elem_t)
            else:
                sz = PORTABLE_TYPES[qtype][0] if qtype in PORTABLE_TYPES else 1
                if not fname.startswith("pad_") and qtype in PORTABLE_TYPES:
                    cur_base = base_off if is_union else base_off + off
                    accesses[cur_base].add(qtype)
            if is_union:
                max_sz = max(max_sz, sz)
            else:
                off += sz
        return max_sz if is_union else off

    for decl in ast.get("inner", []) or []:
        if (
            decl.get("kind") == "RecordDecl"
            and decl.get("name") == struct_name
            and decl.get("completeDefinition")
        ):
            walk_fields(decl, 0)
            break
    return accesses


def harvest_existing_struct_access_map(
    header_path: Path,
    struct_name: str,
    root: Path,
    defines: tuple[str, ...] = ("-DREBREW_GOLDTL",),
) -> dict[tuple[int, str], str]:
    """Read ``(byte_offset, normalized_type) -> member_path`` from an existing verified struct header."""
    amap: dict[tuple[int, str], str] = {}
    if not header_path.is_file():
        return amap
    ast = parse_clang_ast(header_path, root, defines=defines)
    if ast is None:
        return amap

    def walk_fields(record: dict[str, Any], base_off: int, prefix: str) -> int:
        is_union = record.get("tagUsed") == "union"
        off = 0
        max_sz = 0
        pending_anon: dict[str, dict[str, Any]] = {}
        for child in record.get("inner", []) or []:
            ck = child.get("kind")
            if ck == "RecordDecl":
                cid = str(child.get("id") or "")
                pending_anon[cid] = child
                continue
            if ck != "FieldDecl":
                continue
            fname = str(child.get("name") or "")
            qtype = node_qual_type(child)
            anon_rec: dict[str, Any] | None = None
            if _is_unnamed_record_type(qtype) and pending_anon:
                _, anon_rec = pending_anon.popitem()
            if anon_rec is not None:
                cur_base = base_off if is_union else base_off + off
                sub_prefix = f"{prefix}{fname}." if fname else prefix
                sub_sz = walk_fields(anon_rec, cur_base, sub_prefix)
                if is_union:
                    max_sz = max(max_sz, sub_sz)
                else:
                    off += sub_sz
                continue

            arr_m = re.match(r"^(.+?)\s*\[(\d+)\]$", qtype)
            if arr_m is not None:
                elem_t = normalize_type(arr_m.group(1))
                cnt = int(arr_m.group(2))
                elem_sz = PORTABLE_TYPES[elem_t][0] if elem_t in PORTABLE_TYPES else 1
                sz = elem_sz * cnt
            else:
                sz = PORTABLE_TYPES[qtype][0] if qtype in PORTABLE_TYPES else 4
                if (
                    fname
                    and not fname.startswith(("pad", "unk_", "unbekannt"))
                    and qtype in PORTABLE_TYPES
                ):
                    cur_base = base_off if is_union else base_off + off
                    amap.setdefault((cur_base, qtype), f"{prefix}{fname}")
            if is_union:
                max_sz = max(max_sz, sz)
            else:
                off += sz
        return max_sz if is_union else off

    for decl in ast.get("inner", []) or []:
        if (
            decl.get("kind") == "RecordDecl"
            and decl.get("name") == struct_name
            and decl.get("completeDefinition")
        ):
            walk_fields(decl, 0, "")
            break
    if not amap:
        alias_ids = {
            str(node.get("decl", {}).get("id"))
            for alias in ast.get("inner", [])
            if alias.get("kind") == "TypedefDecl" and alias.get("name") == struct_name
            for node in iter_ast(alias)
            if node.get("kind") == "RecordType"
        }
        for decl in ast.get("inner", []):
            if (
                decl.get("kind") == "RecordDecl"
                and str(decl.get("id")) in alias_ids
                and decl.get("completeDefinition")
            ):
                walk_fields(decl, 0, "")
                break
    return amap


def target_guard_expr(targets: tuple[str, ...]) -> str | None:
    """Return a C preprocessor ``#if`` condition matching ``targets``, or None for all targets."""
    if not targets:
        return None
    tset = set(targets)
    if tset == {"GOLDTL", "GOLDDETL"}:
        return "!defined(REBREW_GOLD) && !defined(REBREW_SERVER)"
    if tset == {"GOLD"}:
        return "defined(REBREW_GOLD)"
    parts = [f"defined(REBREW_{t})" for t in sorted(tset)]
    return " || ".join(parts)


def format_decl(c_type: str, name: str, array_len: int | None = None) -> str:
    suffix = f"[{array_len}]" if array_len is not None else ""
    if c_type.endswith("*"):
        return f"{c_type}{name}{suffix}"
    return f"{c_type} {name}{suffix}"


def _select_weighted_intervals(
    clean: dict[int, list[str]],
    weights: dict[tuple[int, str], int],
) -> tuple[list[tuple[int, int, list[tuple[int, list[str]]]]], list[str]]:
    """Select maximum-weight mutually disjoint field spans via exact DP.

    For each offset ``off`` and each distinct type width ``w`` present at ``off``,
    forms candidate span ``[off, off + w)`` containing all types at ``off`` with
    width <= ``w`` plus any 1-byte accesses inside ``(off, off + w)``.
    Any ``(off, tp)`` not covered by the optimal disjoint set is reported as an
    untyped conflict.
    """
    # Build candidate spans: (start, end, weight, primary_types, interior_bytes)
    cands: list[tuple[int, int, int, list[str], list[tuple[int, list[str]]]]] = []
    for off, tlist in sorted(clean.items()):
        widths = sorted({PORTABLE_TYPES[t][0] for t in tlist})
        for w in widths:
            end = off + w
            primary = [t for t in tlist if PORTABLE_TYPES[t][0] <= w]
            wt = sum(weights.get((off, t), 1) for t in primary)
            interior: list[tuple[int, list[str]]] = []
            for ioff in range(off + 1, end):
                if ioff in clean:
                    btypes = [t for t in clean[ioff] if PORTABLE_TYPES[t][0] == 1]
                    if btypes:
                        interior.append((ioff, btypes))
                        wt += sum(weights.get((ioff, t), 1) for t in btypes)
            cands.append((off, end, wt, primary, interior))

    if not cands:
        return ([], [])

    # Sort by (end, start, -weight) for standard weighted interval scheduling DP
    cands.sort(key=lambda c: (c[1], c[0], -c[2]))
    n = len(cands)
    ends = [c[1] for c in cands]

    # Binary search for latest candidate j < i with cands[j].end <= cands[i].start
    prev: list[int] = [-1] * n
    for i in range(n):
        st = cands[i][0]
        lo, hi = 0, i - 1
        ans = -1
        while lo <= hi:
            mid = (lo + hi) // 2
            if ends[mid] <= st:
                ans = mid
                lo = mid + 1
            else:
                hi = mid - 1
        prev[i] = ans

    dp: list[int] = [0] * (n + 1)
    take: list[bool] = [False] * n
    for i in range(n):
        w_take = cands[i][2] + (dp[prev[i] + 1] if prev[i] >= 0 else 0)
        w_skip = dp[i]
        if w_take > w_skip:
            dp[i + 1] = w_take
            take[i] = True
        else:
            dp[i + 1] = w_skip

    chosen_idx: list[int] = []
    cur = n - 1
    while cur >= 0:
        if take[cur]:
            chosen_idx.append(cur)
            cur = prev[cur]
        else:
            cur -= 1
    chosen_idx.reverse()

    components: list[tuple[int, int, list[tuple[int, list[str]]]]] = []
    covered: set[tuple[int, str]] = set()
    for idx in chosen_idx:
        st, end, _wt, primary, interior = cands[idx]
        items: list[tuple[int, list[str]]] = [(st, primary), *interior]
        components.append((st, end, items))
        for t in primary:
            covered.add((st, t))
        for ioff, btypes in interior:
            for t in btypes:
                covered.add((ioff, t))

    conflicts: list[str] = []
    for off, tlist in sorted(clean.items()):
        for tp in tlist:
            if (off, tp) not in covered:
                sz = PORTABLE_TYPES[tp][0]
                overlaps = [
                    f"+0x{cs:x}..+0x{ce:x}"
                    for cs, ce, _ in components
                    if cs < off + sz and off < ce
                ]
                ov_str = ", ".join(overlaps) if overlaps else f"+0x{off:x}"
                conflicts.append(f"+0x{off:x} ({tp}) overlaps {ov_str}; left untyped")

    return (components, conflicts)


def build_struct_layout(
    spec: RecordSpec,
    raw_accesses: dict[int, set[str]],
    harvested_names: dict[int, tuple[str, bool]],
    access_weights: dict[tuple[int, str], int] | None = None,
) -> StructLayout:
    """Build a deterministic packed C89 struct layout and access map from collected accesses."""
    # Filter to portable types inside [0, stride)
    clean: dict[int, list[str]] = {}
    for off in sorted(raw_accesses):
        valid_types: list[str] = []
        for tp in sorted(raw_accesses[off]):
            nt = normalize_type(tp)
            if nt not in PORTABLE_TYPES:
                continue
            sz = PORTABLE_TYPES[nt][0]
            if off >= 0 and off + sz <= spec.stride and nt not in valid_types:
                valid_types.append(nt)
        if valid_types:
            clean[off] = valid_types

    weights = access_weights if access_weights is not None else {}
    components, untyped_conflicts = _select_weighted_intervals(clean, weights)

    access_map: dict[tuple[int, str], str] = {}
    used_field_names: set[str] = set()

    def pick_field_name(off: int, is_multi_offset: bool, *, byte_span: bool = False) -> str:
        fallback = f"pad_{off:x}" if byte_span else f"f_{off:x}"
        candidate = fallback
        if byte_span:
            candidate = spec.byte_span_names.get(off, fallback)
        elif off in harvested_names:
            hname, is_arr = harvested_names[off]
            # Avoid naming a scalar field after an array when following offsets are separate scalars
            if not (is_arr and not is_multi_offset):
                candidate = hname
        if candidate in used_field_names:
            candidate = fallback
        used_field_names.add(candidate)
        return candidate

    lines: list[str] = []
    guard = re.sub(r"[^A-Z0-9]+", "_", spec.struct_name.upper()).strip("_") + "_H"
    tguard = target_guard_expr(spec.targets)
    lines.append("/* Auto-generated by scripts/type_records.py from scripts/records.toml. */")
    lines.append(f"#ifndef {guard}")
    lines.append(f"#define {guard}")
    lines.append("")
    if tguard is not None:
        lines.append(f"#if {tguard}")
    lines.append("#pragma pack(push, 1)")
    lines.append(f"/* SIZE 0x{spec.stride:x} */")
    lines.append(f"typedef struct {spec.struct_name} {{")

    cursor = 0
    for comp_start, comp_end, items in components:
        if comp_start > cursor:
            gap = comp_start - cursor
            fname = pick_field_name(cursor, is_multi_offset=True, byte_span=True)
            lines.append(f"    unsigned char {fname}[0x{gap:x}]; /* +0x{cursor:03x} */")
            cursor = comp_start

        span = comp_end - comp_start
        if len(items) == 1:
            off, tlist = items[0]
            fname = pick_field_name(off, is_multi_offset=False)
            if len(tlist) == 1:
                tp = tlist[0]
                lines.append(f"    {format_decl(tp, fname)}; /* +0x{off:03x} */")
                access_map[(off, tp)] = fname
            else:
                lines.append(f"    union {{ /* +0x{off:03x} */")
                for tp in sorted(
                    tlist, key=lambda t: (-PORTABLE_TYPES[t][0], PORTABLE_TYPES[t][1])
                ):
                    suf = PORTABLE_TYPES[tp][1]
                    lines.append(f"        {format_decl(tp, suf)};")
                    access_map[(off, tp)] = f"{fname}.{suf}"
                lines.append(f"    }} {fname};")
            cursor = comp_end
        else:
            # Multi-offset overlapping component
            fname = pick_field_name(comp_start, is_multi_offset=True)
            start_types: list[str] = []
            byte_array_types: set[str] = set()
            for off, tlist in items:
                delta = off - comp_start
                for tp in tlist:
                    sz = PORTABLE_TYPES[tp][0]
                    if delta == 0:
                        if tp not in start_types:
                            start_types.append(tp)
                    elif sz == 1:
                        byte_array_types.add(tp)
                    else:
                        untyped_conflicts.append(
                            f"+0x{off:x} ({tp}) overlaps +0x{comp_start:x}..+0x{comp_end:x}; left untyped"
                        )
            lines.append(f"    union {{ /* +0x{comp_start:03x}..+0x{comp_end - 1:03x} */")
            emitted_members: set[str] = set()
            for tp in sorted(
                start_types, key=lambda t: (-PORTABLE_TYPES[t][0], PORTABLE_TYPES[t][1])
            ):
                suf = PORTABLE_TYPES[tp][1]
                # If a 1-byte type at delta==0 is ALSO used as a byte array across the component,
                # emit the byte array and address delta==0 as arr[0]
                if tp in byte_array_types:
                    continue
                lines.append(f"        {format_decl(tp, suf)};")
                emitted_members.add(suf)
                access_map[(comp_start, tp)] = f"{fname}.{suf}"
            for bt in sorted(byte_array_types, key=lambda t: PORTABLE_TYPES[t][1]):
                suf = PORTABLE_TYPES[bt][1]
                lines.append(f"        {format_decl(bt, suf, array_len=span)};")
                emitted_members.add(suf)
                for off, tlist in items:
                    if bt in tlist:
                        delta = off - comp_start
                        access_map[(off, bt)] = f"{fname}.{suf}[{delta}]"
            # Ensure union covers full span even if widest inner access was left untyped
            max_covered = max(
                [PORTABLE_TYPES[t][0] for t in start_types if t not in byte_array_types]
                + ([span] if byte_array_types else [0])
            )
            if max_covered < span:
                lines.append(f"        unsigned char raw[0x{span:x}];")
            lines.append(f"    }} {fname};")
            cursor = comp_end

    if cursor < spec.stride:
        tail = spec.stride - cursor
        fname = pick_field_name(cursor, is_multi_offset=True, byte_span=True)
        lines.append(f"    unsigned char {fname}[0x{tail:x}]; /* +0x{cursor:03x} */")

    lines.append(f"}} {spec.struct_name};")
    lines.append("#pragma pack(pop)")
    lines.append("")
    lines.append(
        f"typedef char {spec.struct_name}_size_check"
        f"[(sizeof({spec.struct_name}) == 0x{spec.stride:x}) ? 1 : -1];"
    )
    if tguard is not None:
        lines.append("#endif")
    lines.append("")
    lines.append(f"#endif /* {guard} */")
    lines.append("")

    return StructLayout(
        spec=spec,
        header_text="\n".join(lines),
        access_map=access_map,
        untyped_conflicts=untyped_conflicts,
    )


def match_seed_expr(node: dict[str, Any], records: dict[str, RecordSpec]) -> str | None:
    """Return record_id if ``node`` is a direct seed expression (table+idx*stride, producer call, etc.)."""
    n = strip_all_casts(node)
    k = n.get("kind")

    # 1. Producer function call
    if k == "CallExpr" and n.get("inner"):
        callee = strip_all_casts(n["inner"][0])
        if callee.get("kind") == "DeclRefExpr":
            cname = str(callee.get("referencedDecl", {}).get("name", ""))
            for rec_id, spec in records.items():
                if cname in spec.producer_functions:
                    return rec_id

    # Helper to check table expression
    def table_record(expr: dict[str, Any]) -> str | None:
        e = strip_all_casts(expr)
        if e.get("kind") == "UnaryOperator" and e.get("opcode") == "&" and e.get("inner"):
            e = strip_all_casts(e["inner"][0])
        if e.get("kind") == "DeclRefExpr":
            tname = str(e.get("referencedDecl", {}).get("name", ""))
            for rec_id, spec in records.items():
                if tname in spec.tables:
                    return rec_id
        iv = eval_int(e)
        if iv is not None:
            for rec_id, spec in records.items():
                if iv in spec.table_addrs:
                    return rec_id
        return None

    def is_stride_mul(expr: dict[str, Any], stride: int) -> bool:
        e = strip_all_casts(expr)
        if (
            e.get("kind") == "BinaryOperator"
            and e.get("opcode") == "*"
            and len(e.get("inner", [])) == 2
        ):
            a, b = e["inner"]
            return eval_int(a) == stride or eval_int(b) == stride
        return False

    # 2. table + idx * stride (or table + const_multiple_of_stride)
    if k == "BinaryOperator" and n.get("opcode") == "+" and len(n.get("inner", [])) == 2:
        a, b = n["inner"]
        for tbl_side, idx_side in ((a, b), (b, a)):
            tbl_rec = table_record(tbl_side)
            if tbl_rec is not None:
                spec = records[tbl_rec]
                if is_stride_mul(idx_side, spec.stride):
                    return tbl_rec
                iv = eval_int(idx_side)
                if iv is not None and iv >= 0 and iv % spec.stride == 0:
                    return tbl_rec

    # 3. &table[idx * stride] or &((KnownStruct*)table)[idx]
    if k == "UnaryOperator" and n.get("opcode") == "&" and n.get("inner"):
        inner = strip_parens_implicit(n["inner"][0])
        if inner.get("kind") == "ArraySubscriptExpr" and len(inner.get("inner", [])) == 2:
            arr_raw, idx_raw = inner["inner"]
            arr_rec = table_record(arr_raw)
            if arr_rec is not None:
                spec = records[arr_rec]
                if is_stride_mul(idx_raw, spec.stride):
                    return arr_rec
                # Check if arr_raw is cast to a known struct pointer of this record
                arr_t = node_written_type(strip_parens_implicit(arr_raw))
                arr_base = arr_t[:-1].strip() if arr_t.endswith("*") else arr_t
                arr_base = arr_base.removeprefix("struct ").strip()
                if arr_base == spec.struct_name or arr_base in spec.table_struct_types:
                    return arr_rec
    return None


def extract_var_plus_byte_offset(expr: dict[str, Any]) -> tuple[str, int] | None:
    """If ``expr`` evaluates to ``var + byte_offset`` (or ``&var[K]``), return ``(var_id, byte_offset)``."""
    e = strip_parens_implicit(expr)
    k = e.get("kind")
    if k == "UnaryOperator" and e.get("opcode") == "&" and e.get("inner"):
        sub = strip_parens_implicit(e["inner"][0])
        if sub.get("kind") == "ArraySubscriptExpr" and len(sub.get("inner", [])) == 2:
            base_raw, idx_raw = sub["inner"]
            base_s = strip_parens_implicit(base_raw)
            iv = eval_int(idx_raw)
            if base_s.get("kind") == "DeclRefExpr" and iv is not None:
                scale = ptr_elem_size(node_qual_type(base_raw))
                vid = str(base_s.get("referencedDecl", {}).get("id", ""))
                if vid and scale is not None:
                    return (vid, iv * scale)
        return None
    if k == "CStyleCastExpr" and e.get("inner"):
        inner = strip_all_casts(e["inner"][0])
        if inner.get("kind") == "DeclRefExpr":
            vid = str(inner.get("referencedDecl", {}).get("id", ""))
            return (vid, 0) if vid else None
        return None
    if k == "DeclRefExpr":
        vid = str(e.get("referencedDecl", {}).get("id", ""))
        return (vid, 0) if vid else None
    if k == "BinaryOperator" and e.get("opcode") in ("+", "-") and len(e.get("inner", [])) == 2:
        op = str(e["opcode"])
        lhs_raw, rhs_raw = e["inner"]
        lhs_s = strip_parens_implicit(lhs_raw)
        rhs_s = strip_parens_implicit(rhs_raw)
        rv = eval_int(rhs_s)
        lv = eval_int(lhs_s)
        if rv is not None:
            scale = ptr_elem_size(node_qual_type(lhs_raw))
            base = strip_all_casts(lhs_s)
            if base.get("kind") == "DeclRefExpr" and scale is not None:
                vid = str(base.get("referencedDecl", {}).get("id", ""))
                off = rv * scale if op == "+" else -rv * scale
                return (vid, off) if vid else None
        elif lv is not None and op == "+":
            scale = ptr_elem_size(node_qual_type(rhs_raw))
            base = strip_all_casts(rhs_s)
            if base.get("kind") == "DeclRefExpr" and scale is not None:
                vid = str(base.get("referencedDecl", {}).get("id", ""))
                return (vid, lv * scale) if vid else None
    return None


def extract_field_read_source(
    expr: dict[str, Any],
    struct_offsets_by_name: dict[str, dict[str, int]],
) -> tuple[str, int] | None:
    """If ``expr`` reads a pointer/int field at offset K from variable ``v``, return ``(var_id, K)``."""
    e = strip_all_casts(expr)
    k = e.get("kind")
    if k == "UnaryOperator" and e.get("opcode") == "*" and e.get("inner"):
        c = strip_parens_implicit(e["inner"][0])
        if c.get("kind") == "CStyleCastExpr" and c.get("inner"):
            return extract_var_plus_byte_offset(c["inner"][0])
        return extract_var_plus_byte_offset(e["inner"][0])
    if k == "MemberExpr" and e.get("inner"):
        # Handle v->field or v->field.p
        chain: list[dict[str, Any]] = []
        cur = e
        while cur.get("kind") == "MemberExpr" and cur.get("inner"):
            chain.append(cur)
            cur = strip_parens_implicit(cur["inner"][0])
        if cur.get("kind") == "DeclRefExpr":
            vid = str(cur.get("referencedDecl", {}).get("id", ""))
            base_t = node_written_type(cur)
            sname = base_t[:-1].strip().removeprefix("struct ").strip()
            top_member = str(chain[-1].get("name", ""))
            if sname in struct_offsets_by_name and top_member in struct_offsets_by_name[sname]:
                return (vid, struct_offsets_by_name[sname][top_member])
    return None


@dataclass
class FunctionSummary:
    """Per-function AST summary: params, decls, assignments, and calls."""

    file_rel: str
    name: str
    params: list[dict[str, Any]]
    decls: dict[str, dict[str, Any]]
    # var_id -> list of ("seed", rec_id) | ("copy", src_id) | ("field", src_id, offset) | ("other", "")
    assignments: dict[str, list[tuple[str, str, int]]]
    mutated_vars: set[str]
    addr_taken_params: set[str]
    derefs: dict[str, list[tuple[int, str, str]]]  # var_id -> [(offset, c_type, kind)]
    calls: list[dict[str, Any]]


def collect_struct_member_offsets_from_ast(ast: dict[str, Any]) -> dict[str, dict[str, int]]:
    """Map struct_name -> {top_level_field_name: byte_offset} for RecordDecls visible in AST."""
    result: dict[str, dict[str, int]] = {}
    for decl in ast.get("inner", []) or []:
        if decl.get("kind") == "RecordDecl" and decl.get("completeDefinition"):
            sname = str(decl.get("name") or "")
            if not sname:
                continue
            # Treat our generated packed structs as packed
            fmap: dict[str, int] = {}
            off = 0
            pending: dict[str, dict[str, Any]] = {}
            for child in decl.get("inner", []) or []:
                ck = child.get("kind")
                if ck == "RecordDecl":
                    pending[str(child.get("id") or "")] = child
                    continue
                if ck != "FieldDecl":
                    continue
                fname = str(child.get("name") or "")
                qtype = node_qual_type(child)
                if _is_unnamed_record_type(qtype) and pending:
                    _, sub = pending.popitem()
                    # Calculate packed union size
                    sub_max = 0
                    for sc in sub.get("inner", []) or []:
                        if sc.get("kind") != "FieldDecl":
                            continue
                        sq = node_qual_type(sc)
                        am = re.match(r"^(.+?)\s*\[(\d+)\]$", sq)
                        if am:
                            et = normalize_type(am.group(1))
                            sub_max = max(
                                sub_max, PORTABLE_TYPES.get(et, (1, ""))[0] * int(am.group(2))
                            )
                        else:
                            sub_max = max(sub_max, PORTABLE_TYPES.get(sq, (4, ""))[0])
                    if fname:
                        fmap[fname] = off
                    off += sub_max
                else:
                    am = re.match(r"^(.+?)\s*\[(\d+)\]$", qtype)
                    if am:
                        et = normalize_type(am.group(1))
                        sz = PORTABLE_TYPES.get(et, (1, ""))[0] * int(am.group(2))
                    else:
                        sz = PORTABLE_TYPES.get(qtype, (4, ""))[0]
                    if fname:
                        fmap[fname] = off
                    off += sz
            result[sname] = fmap
    return result


def _summarize_single_function(
    decl: dict[str, Any],
    rel: str,
    records: dict[str, RecordSpec],
    struct_offsets: dict[str, dict[str, int]],
    struct_to_rec: dict[str, str],
    out_param_map: dict[tuple[str, int], str],
) -> FunctionSummary | None:
    inner = decl.get("inner", []) or []
    body = next((c for c in inner if c.get("kind") == "CompoundStmt"), None)
    if body is None:
        return None

    fn_name = str(decl.get("name", ""))
    params: list[dict[str, Any]] = []
    decls_by_id: dict[str, dict[str, Any]] = {}
    assignments: dict[str, list[tuple[str, str, int]]] = defaultdict(list)
    mutated_vars: set[str] = set()
    addr_taken_params: set[str] = set()
    derefs: dict[str, list[tuple[int, str, str]]] = defaultdict(list)
    calls: list[dict[str, Any]] = []
    consumers = {
        (cp.function, cp.param_index): rid
        for rid, spec in records.items()
        for cp in spec.consumer_params
    }

    for c in inner:
        if c.get("kind") == "ParmVarDecl":
            pid = str(c.get("id", ""))
            wt = node_written_type(c)
            pinfo: dict[str, Any] = {
                "id": pid,
                "name": str(c.get("name", "")),
                "type": node_qual_type(c),
                "written_type": wt,
                "role": "param",
                "param_index": len(params),
            }
            params.append(pinfo)
            decls_by_id[pid] = pinfo
            base_s = wt[:-1].strip().removeprefix("struct ").strip() if wt.endswith("*") else ""
            if base_s in struct_to_rec:
                assignments[pid].append(("seed", struct_to_rec[base_s], 0))

    def record_rhs(vid: str, rhs: dict[str, Any]) -> None:
        if is_null_literal_expr(rhs):
            return
        seed_rec = match_seed_expr(rhs, records)
        if seed_rec is not None:
            assignments[vid].append(("seed", seed_rec, 0))
            return
        r = strip_all_casts(rhs)
        if r.get("kind") == "DeclRefExpr":
            sid = str(r.get("referencedDecl", {}).get("id", ""))
            if sid in decls_by_id:
                assignments[vid].append(("copy", sid, 0))
                return
        fr = extract_field_read_source(rhs, struct_offsets)
        if fr is not None and fr[0] in decls_by_id:
            assignments[vid].append(("field", fr[0], fr[1]))
            return
        assignments[vid].append(("other", "", 0))

    def walk(node: dict[str, Any], parent: dict[str, Any] | None) -> None:
        k = str(node.get("kind", ""))
        children = node.get("inner", []) or []

        if k == "VarDecl":
            vid = str(node.get("id", ""))
            wt = node_written_type(node)
            decls_by_id[vid] = {
                "id": vid,
                "name": str(node.get("name", "")),
                "type": node_qual_type(node),
                "written_type": wt,
                "role": "local",
            }
            base_s = wt[:-1].strip().removeprefix("struct ").strip() if wt.endswith("*") else ""
            if base_s in struct_to_rec:
                assignments[vid].append(("seed", struct_to_rec[base_s], 0))
            if children:
                record_rhs(vid, children[0])

        elif k == "BinaryOperator" and node.get("opcode") == "=" and len(children) == 2:
            lhs = strip_parens_implicit(children[0])
            if lhs.get("kind") == "DeclRefExpr":
                vid = str(lhs.get("referencedDecl", {}).get("id", ""))
                if vid in decls_by_id:
                    record_rhs(vid, children[1])

        elif k == "CallExpr" and children:
            callee = strip_all_casts(children[0])
            cname = (
                str(callee.get("referencedDecl", {}).get("name", ""))
                if callee.get("kind") == "DeclRefExpr"
                else ""
            )
            args_info: list[dict[str, Any]] = []
            for idx, arg in enumerate(children[1:]):
                a_info: dict[str, Any] = {"idx": idx}
                seed_rec = match_seed_expr(arg, records)
                if seed_rec is not None:
                    a_info["seed"] = seed_rec
                else:
                    a_s = strip_all_casts(arg)
                    if a_s.get("kind") == "DeclRefExpr":
                        a_info["var_id"] = str(a_s.get("referencedDecl", {}).get("id", ""))
                        rid = consumers.get((cname, idx))
                        if rid is not None and a_info["var_id"] in decls_by_id:
                            assignments[a_info["var_id"]].append(("seed", rid, 0))
                    elif (
                        a_s.get("kind") == "UnaryOperator"
                        and a_s.get("opcode") == "&"
                        and a_s.get("inner")
                    ):
                        ia = strip_all_casts(a_s["inner"][0])
                        if ia.get("kind") == "DeclRefExpr":
                            aid = str(ia.get("referencedDecl", {}).get("id", ""))
                            if (cname, idx) in out_param_map and aid in decls_by_id:
                                if decls_by_id[aid]["role"] == "param":
                                    addr_taken_params.add(aid)
                                else:
                                    assignments[aid].append(
                                        ("seed", out_param_map[(cname, idx)], 0)
                                    )
                    else:
                        fr = extract_field_read_source(arg, struct_offsets)
                        if fr is not None and fr[0] in decls_by_id:
                            a_info["field"] = (fr[0], fr[1])
                args_info.append(a_info)
            if cname:
                calls.append({"callee": cname, "args": args_info})

        elif k == "UnaryOperator" and node.get("opcode") == "&" and children:
            ia = strip_all_casts(children[0])
            if ia.get("kind") == "DeclRefExpr":
                aid = str(ia.get("referencedDecl", {}).get("id", ""))
                if aid in decls_by_id and decls_by_id[aid]["role"] == "param":
                    addr_taken_params.add(aid)

        elif k == "UnaryOperator" and node.get("opcode") == "*" and children:
            c = strip_parens_implicit(children[0])
            if c.get("kind") == "CStyleCastExpr" and c.get("inner"):
                ct = node_qual_type(c)
                if ct.endswith("*"):
                    pointee = normalize_type(ct[:-1])
                    res_off = extract_var_plus_byte_offset(c["inner"][0])
                    if res_off is not None and res_off[0] in decls_by_id:
                        derefs[res_off[0]].append((res_off[1], pointee, "cast_deref"))
            else:
                res_off = extract_var_plus_byte_offset(children[0])
                if res_off is not None and res_off[0] in decls_by_id:
                    derefs[res_off[0]].append((res_off[1], node_qual_type(node), "direct_deref"))

        elif (
            k == "ArraySubscriptExpr"
            and len(children) == 2
            and not (
                parent is not None
                and parent.get("kind") == "UnaryOperator"
                and parent.get("opcode") == "&"
            )
        ):
            base_raw, idx_raw = children
            sub_base = strip_parens_implicit(base_raw)
            iv = eval_int(idx_raw)
            if sub_base.get("kind") == "DeclRefExpr" and iv is not None:
                vid = str(sub_base.get("referencedDecl", {}).get("id", ""))
                scale = ptr_elem_size(node_qual_type(base_raw))
                if vid in decls_by_id and scale is not None:
                    derefs[vid].append((iv * scale, node_qual_type(node), "subscript"))

        elif (
            k == "MemberExpr"
            and children
            and not (parent is not None and parent.get("kind") == "MemberExpr")
        ):
            chain: list[dict[str, Any]] = []
            cur_m: dict[str, Any] = node
            while cur_m.get("kind") == "MemberExpr" and cur_m.get("inner"):
                chain.append(cur_m)
                cur_m = strip_parens_implicit(cur_m["inner"][0])
            if cur_m.get("kind") == "DeclRefExpr":
                vid = str(cur_m.get("referencedDecl", {}).get("id", ""))
                if vid in decls_by_id:
                    base_t = str(decls_by_id[vid]["written_type"])
                    sname = (
                        base_t[:-1].strip().removeprefix("struct ").strip()
                        if base_t.endswith("*")
                        else ""
                    )
                    top_m = str(chain[-1].get("name", ""))
                    if sname in struct_offsets and top_m in struct_offsets[sname]:
                        base_off = struct_offsets[sname][top_m]
                        leaf_type = node_qual_type(node)
                        if (
                            parent is not None
                            and parent.get("kind") == "ArraySubscriptExpr"
                            and len(parent.get("inner", [])) == 2
                        ):
                            iv = eval_int(parent["inner"][1])
                            if iv is not None:
                                derefs[vid].append(
                                    (base_off + iv, node_qual_type(parent), "member")
                                )
                        elif leaf_type in PORTABLE_TYPES:
                            derefs[vid].append((base_off, leaf_type, "member"))

        elif (
            k in ("CompoundAssignOperator", "UnaryOperator")
            and node.get("opcode") in ("+=", "-=", "++", "--")
            and children
        ):
            lhs = strip_parens_implicit(children[0])
            if lhs.get("kind") == "DeclRefExpr":
                vid = str(lhs.get("referencedDecl", {}).get("id", ""))
                if vid in decls_by_id:
                    mutated_vars.add(vid)

        for ch in children:
            walk(ch, node)

    walk(body, None)
    return FunctionSummary(
        file_rel=rel,
        name=fn_name,
        params=params,
        decls=decls_by_id,
        assignments=dict(assignments),
        mutated_vars=mutated_vars,
        addr_taken_params=addr_taken_params,
        derefs=dict(derefs),
        calls=calls,
    )


def summarize_file_worker(
    args: tuple[Path, Path, dict[str, RecordSpec], str],
) -> tuple[str, list[FunctionSummary]]:
    """Parse one C file with clang for ``target_name`` and extract function summaries."""
    path, root, records, target_name = args
    rel = str(path.relative_to(root))
    defs = TARGET_DEFINES.get(target_name, TARGET_DEFINES["GOLDTL"])
    ast = parse_clang_ast(path, root, defines=defs)
    if ast is None:
        return (rel, [])

    abs_str = str(path)
    struct_offsets = collect_struct_member_offsets_from_ast(ast)
    struct_to_rec: dict[str, str] = {}
    for rec_id, spec in records.items():
        struct_to_rec[spec.struct_name] = rec_id
        for ts in spec.table_struct_types:
            struct_to_rec[ts] = rec_id

    out_param_map: dict[tuple[str, int], str] = {}
    for rec_id, spec in records.items():
        for op in spec.out_params:
            out_param_map[(op.function, op.param_index)] = rec_id

    summaries: list[FunctionSummary] = []
    cur_file = ""

    for decl in ast.get("inner", []) or []:
        cur_file = track_node_file(decl, cur_file)
        if cur_file != abs_str or decl.get("kind") != "FunctionDecl":
            continue
        summary = _summarize_single_function(
            decl, rel, records, struct_offsets, struct_to_rec, out_param_map
        )
        if summary is not None:
            summaries.append(summary)
    return (rel, summaries)


def find_header_declared_functions(root: Path) -> set[str]:
    """Return function names that have a declaration in any .h file under src/."""
    declared: set[str] = set()
    src_dir = root / "src"
    if not src_dir.is_dir():
        return declared
    proto_re = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{]*\)\s*;")
    for hpath in sorted(src_dir.rglob("*.h")):
        text = hpath.read_text(encoding="latin-1", errors="replace")
        for m in proto_re.finditer(text):
            declared.add(m.group(1))
    return declared


def find_provenance_protected_definitions(root: Path) -> set[tuple[str, str]]:
    """Return ``(rel_path, fn_name)`` pairs with reviewed ``[source.definitions]`` entries.

    Definitions recorded under ``[source.definitions]`` in ``rebrew-functions.toml``
    (or ``rebrew-functions.d/*.toml``) carry original-assembly provenance keyed to the
    definition text; rewriting them would make that evidence stale (W031/W020).
    """
    protected: set[tuple[str, str]] = set()
    candidates: list[Path] = []
    main_toml = root / "rebrew-functions.toml"
    if main_toml.is_file():
        candidates.append(main_toml)
    frag_dir = root / "rebrew-functions.d"
    if frag_dir.is_dir():
        candidates.extend(sorted(frag_dir.glob("*.toml")))
    for path in candidates:
        raw = path.read_text(encoding="utf-8", errors="replace")
        hdr_lines = [
            line.strip() + "\n"
            for line in raw.splitlines()
            if line.lstrip().startswith("[source.definitions")
        ]
        if not hdr_lines:
            continue
        parsed = tomllib.loads("".join(hdr_lines))
        defs = parsed.get("source", {}).get("definitions", {})
        if isinstance(defs, dict):
            for rel_file, fn_map in defs.items():
                if isinstance(fn_map, dict):
                    for fn_name in fn_map:
                        protected.add((str(rel_file), str(fn_name)))
    return protected


def find_file_bound_targets(root: Path) -> dict[str, set[str]]:
    """Return ``rel_path -> set of target module names`` from ``rebrew-functions.toml``."""
    bound: dict[str, set[str]] = defaultdict(set)
    candidates: list[Path] = []
    main_toml = root / "rebrew-functions.toml"
    if main_toml.is_file():
        candidates.append(main_toml)
    frag_dir = root / "rebrew-functions.d"
    if frag_dir.is_dir():
        candidates.extend(sorted(frag_dir.glob("*.toml")))
    hdr_re = re.compile(r'^\["([A-Za-z0-9_]+)\.0x[0-9a-fA-F]+"\]')
    file_re = re.compile(r'^file\s*=\s*"([^"]+)"')
    known_targets = set(TARGET_DEFINES.keys())
    for path in candidates:
        cur_mod: str | None = None
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            s = line.strip()
            if s.startswith("["):
                m = hdr_re.match(s)
                cur_mod = m.group(1) if (m and m.group(1) in known_targets) else None
            elif cur_mod is not None and s.startswith("file"):
                fm = file_re.match(s)
                if fm is not None:
                    bound[fm.group(1)].add(cur_mod)
    return dict(bound)


def run_fixed_point_propagation(
    summaries: list[FunctionSummary],
    records: dict[str, RecordSpec],
    header_declared_fns: set[str],
) -> tuple[dict[tuple[str, str, str], str], dict[str, set[tuple[str, int]]]]:
    """Run deterministic fixed-point type propagation across all function summaries.

    Returns:
        var_records: ``(file_rel, fn_name, var_name) -> record_id`` for every clean,
            compatible variable (locals and parameters).
        discovered_params: ``record_id -> set of (fn_name, param_index)`` discovered
            via all-callers propagation (or pinned in ``records.toml``).

    """
    fn_by_name: dict[str, list[FunctionSummary]] = defaultdict(list)
    for fn in summaries:
        fn_by_name[fn.name].append(fn)

    # State per (file_rel, fn_name, var_id): record_id or "CONFLICT"
    state: dict[tuple[str, str, str], str] = {}
    discovered_params: dict[str, set[tuple[str, int]]] = defaultdict(set)

    # Apply pinned seed_params from records.toml
    for rec_id, spec in records.items():
        for fn_name, pidx in spec.seed_params:
            discovered_params[rec_id].add((fn_name, pidx))
            for fn in fn_by_name.get(fn_name, []):
                if pidx < len(fn.params):
                    pid = fn.params[pidx]["id"]
                    if pid not in fn.addr_taken_params and pid not in fn.mutated_vars:
                        state[(fn.file_rel, fn.name, pid)] = rec_id

    # Helper: merge a candidate record_id into a variable's state
    def merge_var(key: tuple[str, str, str], rec_id: str) -> bool:
        cur = state.get(key)
        if cur == "CONFLICT":
            return False
        if cur is None:
            state[key] = rec_id
            return True
        if cur != rec_id:
            state[key] = "CONFLICT"
            return True
        return False

    # Step 0: mark any variable with "other" assignment, mutation, or &param as CONFLICT,
    # and apply direct seeds.
    for fn in summaries:
        for vid in fn.decls:
            key = (fn.file_rel, fn.name, vid)
            if vid in fn.mutated_vars or vid in fn.addr_taken_params:
                state[key] = "CONFLICT"
                continue
            assigns = fn.assignments.get(vid, [])
            if any(kind == "other" for kind, _, _ in assigns):
                state[key] = "CONFLICT"
                continue
            for kind, val, _off in assigns:
                if kind == "seed":
                    merge_var(key, val)

    # Reviewed local views allow one use of a polymorphic allocator without
    # pretending every return from that allocator has the same type.
    local_views: set[tuple[str, str, str]] = set()
    for rec_id, spec in records.items():
        for fn_name, var_name in spec.seed_locals:
            for fn in fn_by_name.get(fn_name, []):
                for vid, decl in fn.decls.items():
                    if (
                        decl["role"] == "local"
                        and decl["name"] == var_name
                        and (vid not in fn.mutated_vars or spec.access_views)
                    ):
                        key = (fn.file_rel, fn.name, vid)
                        state[key] = rec_id
                        local_views.add(key)

    # Fixed-point loop
    for _iteration in range(16):
        changed = False

        # 1. Local copy & field-read propagation
        for fn in summaries:
            for vid, assigns in fn.assignments.items():
                dst_key = (fn.file_rel, fn.name, vid)
                if dst_key in local_views or state.get(dst_key) == "CONFLICT":
                    continue
                for kind, src_id, off in assigns:
                    if kind == "copy":
                        src_state = state.get((fn.file_rel, fn.name, src_id))
                        if src_state == "CONFLICT":
                            state[dst_key] = "CONFLICT"
                            changed = True
                        elif src_state is not None and merge_var(dst_key, src_state):
                            changed = True
                    elif kind == "field":
                        src_state = state.get((fn.file_rel, fn.name, src_id))
                        if src_state is not None and src_state != "CONFLICT":
                            target_rec = records[src_state].field_records.get(off)
                            if target_rec is not None and target_rec in records:
                                if merge_var(dst_key, target_rec):
                                    changed = True
                            # Reading an untyped field into dst makes dst unknown/incompatible
                            elif dst_key in state:
                                state[dst_key] = "CONFLICT"
                                changed = True

        # 2. Check deref offset compatibility against assigned record stride
        for fn in summaries:
            for vid, dlist in fn.derefs.items():
                key = (fn.file_rel, fn.name, vid)
                cur = state.get(key)
                if cur is None or cur == "CONFLICT":
                    continue
                stride = records[cur].stride
                # Stack aliases may describe just a common header; the original
                # buffer and accesses beyond the view remain untouched.
                if "[" in str(fn.decls[vid]["type"]) or (
                    fn.decls[vid]["role"] == "local"
                    and (fn.name, str(fn.decls[vid]["name"])) in records[cur].seed_locals
                ):
                    continue
                for off, tp, _kind in dlist:
                    sz = PORTABLE_TYPES[tp][0] if tp in PORTABLE_TYPES else 1
                    if off < 0 or off + sz > stride:
                        state[key] = "CONFLICT"
                        changed = True
                        break

        # 3. Interprocedural all-callers parameter propagation
        call_arg_records: dict[tuple[str, int], list[str | None]] = defaultdict(list)
        for fn in summaries:
            for call in fn.calls:
                cname = call["callee"]
                for a in call["args"]:
                    arg_rec: str | None = None
                    if "seed" in a:
                        arg_rec = a["seed"]
                    elif "var_id" in a:
                        st = state.get((fn.file_rel, fn.name, a["var_id"]))
                        if st is not None and st != "CONFLICT":
                            arg_rec = st
                    elif "field" in a:
                        fvid, foff = a["field"]
                        st = state.get((fn.file_rel, fn.name, fvid))
                        if st is not None and st != "CONFLICT":
                            trec = records[st].field_records.get(foff)
                            if trec in records:
                                arg_rec = trec
                    call_arg_records[(cname, a["idx"])].append(arg_rec)

        for (cname, pidx), arg_recs in call_arg_records.items():
            if not arg_recs:
                continue
            unique = set(arg_recs)
            if len(unique) == 1:
                only_rec = next(iter(unique))
                if only_rec is not None:
                    # Record as discovered param if callee is not declared in a header
                    if cname not in header_declared_fns:
                        discovered_params[only_rec].add((cname, pidx))
                    for target_fn in fn_by_name.get(cname, []):
                        if pidx < len(target_fn.params):
                            pid = target_fn.params[pidx]["id"]
                            tkey = (target_fn.file_rel, target_fn.name, pid)
                            if state.get(tkey) != "CONFLICT" and merge_var(tkey, only_rec):
                                changed = True

        if not changed:
            break

    # Final map keyed by (file_rel, fn_name, var_name) for stability across multi-target AST parses
    var_records: dict[tuple[str, str, str], str] = {}
    ambiguous: set[tuple[str, str, str]] = set()
    for fn in summaries:
        for vid, decl in fn.decls.items():
            vname = str(decl["name"])
            if not vname:
                continue
            st = state.get((fn.file_rel, fn.name, vid))
            out_key = (fn.file_rel, fn.name, vname)
            if st is None or st == "CONFLICT":
                if out_key in var_records:
                    ambiguous.add(out_key)
                continue
            if out_key in var_records and var_records[out_key] != st:
                ambiguous.add(out_key)
            else:
                var_records[out_key] = st
    for k in ambiguous:
        var_records.pop(k, None)

    return var_records, dict(discovered_params)


def collect_record_accesses(
    summaries: list[FunctionSummary],
    var_records: dict[tuple[str, str, str], str],
    active_records: set[str],
    records: dict[str, RecordSpec] | None = None,
) -> dict[str, dict[int, dict[str, int]]]:
    """Collect all portable (offset, c_type) access counts per active record from known variables."""
    per_record: dict[str, dict[int, dict[str, int]]] = {
        r: defaultdict(lambda: defaultdict(int)) for r in active_records
    }
    for fn in summaries:
        for vid, decl in fn.decls.items():
            vname = str(decl["name"])
            rec_id = var_records.get((fn.file_rel, fn.name, vname))
            if rec_id is None or rec_id not in active_records:
                continue
            if records is not None and fn.file_rel in records[rec_id].skip_files:
                continue
            for off, tp, _kind in fn.derefs.get(vid, []):
                nt = normalize_type(tp)
                limit = records[rec_id].field_limit if records is not None else None
                if nt in PORTABLE_TYPES and (limit is None or off + PORTABLE_TYPES[nt][0] <= limit):
                    per_record[rec_id][off][nt] += 1
    return per_record


def count_casts_in_ast(ast: dict[str, Any], abs_path: str) -> int:
    """Count explicit CStyleCastExpr nodes written directly in ``abs_path``."""
    count = 0
    cur_file = ""

    def walk(node: dict[str, Any]) -> None:
        nonlocal count, cur_file
        cur_file = track_node_file(node, cur_file)
        if (
            node.get("kind") == "CStyleCastExpr"
            and cur_file == abs_path
            and node_byte_span(node) is not None
        ):
            count += 1
        for ch in node.get("inner", []) or []:
            walk(ch)

    walk(ast)
    return count


def get_callee_param_types(call_node: dict[str, Any]) -> tuple[str, list[str] | None, bool]:
    """Return (callee_name, param_types_or_None, is_variadic) for a CallExpr."""
    inner = call_node.get("inner", []) or []
    if not inner:
        return ("", None, False)
    callee = strip_all_casts(inner[0])
    if callee.get("kind") != "DeclRefExpr":
        return ("", None, False)
    ref = callee.get("referencedDecl", {})
    cname = str(ref.get("name", ""))
    ftype = str(ref.get("type", {}).get("qualType", ""))
    ftype_clean = re.sub(r"\s*__attribute__\s*\(\([^)]*\)\)", "", ftype).strip()
    m = re.match(r"^[^(]*\((.*)\)$", ftype_clean)
    if m is None:
        return (cname, None, False)
    plist_str = m.group(1).strip()
    if plist_str in ("", "void"):
        return (cname, [], False)
    # Bail if nested function pointer parameter
    if "(" in plist_str:
        return (cname, None, False)
    parts = [p.strip() for p in plist_str.split(",")]
    variadic = bool(parts and parts[-1] == "...")
    if variadic:
        parts = parts[:-1]
    return (cname, [normalize_type(p) for p in parts], variadic)


def _ancestor_skip(
    stack: list[dict[str, Any]], start_idx: int
) -> tuple[int, dict[str, Any] | None]:
    j = start_idx - 1
    while j >= 0 and stack[j].get("kind") in ("ImplicitCastExpr", "ParenExpr"):
        j -= 1
    return j, (stack[j] if j >= 0 else None)


def _collect_local_decls(
    node: dict[str, Any],
    decl_nodes: dict[str, dict[str, Any]],
    decl_stmts: dict[str, dict[str, Any]],
) -> None:
    if node.get("kind") == "DeclStmt":
        for ch in node.get("inner", []) or []:
            if ch.get("kind") == "VarDecl":
                vid = str(ch.get("id", ""))
                decl_nodes[vid] = ch
                decl_stmts[vid] = node
    for ch in node.get("inner", []) or []:
        _collect_local_decls(ch, decl_nodes, decl_stmts)


def _collect_var_uses_and_producer_calls(
    node: dict[str, Any],
    stack: list[dict[str, Any]],
    cand_rec_by_id: dict[str, str],
    producer_to_rec: dict[str, str],
    uses_by_var: dict[str, list[tuple[dict[str, Any], list[dict[str, Any]]]]],
    producer_call_nodes: list[tuple[str, dict[str, Any], dict[str, Any] | None]],
) -> None:
    k = node.get("kind")
    if k == "DeclRefExpr":
        vid = str(node.get("referencedDecl", {}).get("id", ""))
        if vid in cand_rec_by_id:
            uses_by_var[vid].append((node, list(stack)))
    elif k == "CallExpr" and node.get("inner"):
        cal = strip_all_casts(node["inner"][0])
        if cal.get("kind") == "DeclRefExpr":
            cname = str(cal.get("referencedDecl", {}).get("name", ""))
            if cname in producer_to_rec:
                i = len(stack) - 1
                while i >= 0 and stack[i].get("kind") in ("ImplicitCastExpr", "ParenExpr"):
                    i -= 1
                producer_call_nodes.append((cname, node, stack[i] if i >= 0 else None))
    for ch in node.get("inner", []) or []:
        _collect_var_uses_and_producer_calls(
            ch, [*stack, node], cand_rec_by_id, producer_to_rec, uses_by_var, producer_call_nodes
        )


def record_access_span(
    node: dict[str, Any], raw: bytes, spec: RecordSpec
) -> tuple[int, int] | None:
    """Locate an ordinary access or an explicitly reviewed pure accessor macro."""
    direct = node_byte_span(node)
    if direct is not None:
        return direct
    begin = node.get("range", {}).get("begin", {})
    spelling = begin.get("spellingLoc", {}).get("offset")
    expansion = begin.get("expansionLoc", {}).get("offset")
    if spelling is None or expansion is None:
        return None
    line = raw[raw.rfind(b"\n", 0, spelling) + 1 : raw.find(b"\n", spelling)]
    definition = re.fullmatch(rb"\s*#\s*define\s+(\w+)(\([^)]*\))\s+(.+)", line)
    if definition is None:
        return None

    def compact(value: bytes) -> bytes:
        return re.sub(rb"\s+", b"", value)

    signature = compact(definition[1] + definition[2]).decode()
    expected = dict(spec.access_macros).get(signature)
    if expected is None or compact(definition[3]) != compact(expected.encode()):
        return None

    def invocation(start: int) -> tuple[int, int] | None:
        opening = raw.find(b"(", start)
        if opening < 0:
            return None
        depth = 0
        for pos in range(opening, len(raw)):
            char = raw[pos : pos + 1]
            if re.fullmatch(rb"[\w\s()+*,\-&\[\]]", char) is None:
                return None
            depth += int(char == b"(") - int(char == b")")
            if depth == 0:
                return start, pos + 1
        return None

    outer = invocation(int(expansion))
    if outer is None:
        return None
    positions: list[int] = []
    for child in iter_ast(node):
        for edge in ("begin", "end"):
            pos = child.get("range", {}).get(edge, {}).get("spellingLoc", {}).get("offset")
            if pos is not None and outer[0] <= pos < outer[1]:
                positions.append(pos)
    if not positions:
        return None
    candidates: list[tuple[int, int]] = []
    for match in re.finditer(
        rb"\b" + re.escape(definition[1]) + rb"\s*\(", raw[outer[0] : outer[1]]
    ):
        span = invocation(outer[0] + match.start())
        if span is not None and all(span[0] <= pos < span[1] for pos in positions):
            candidates.append(span)
    return min(candidates, key=lambda span: span[1] - span[0]) if candidates else None


def plan_stack_record_view(
    raw: bytes,
    decl: dict[str, Any],
    body: dict[str, Any],
    layout: StructLayout,
    local_names: set[str],
) -> tuple[list[ByteEdit], int, int, int] | None:
    """Keep stack storage/uses intact and name evidenced fields through a packed view."""
    array = re.fullmatch(r"(.+)\[(\d+)\]", node_qual_type(decl))
    size = SCALAR_SIZES.get(array[1], 0) * int(array[2]) if array else 0
    original_type = node_qual_type(decl)
    base_type = original_type.removesuffix(" *").removeprefix("struct ")
    typed_view = base_type in (layout.spec.struct_name, *layout.spec.table_struct_types)
    pointer_view = layout.spec.access_views and (original_type in UNTYPED_VAR_TYPES or typed_view)
    if not pointer_view and (array is None or size < layout.spec.stride or decl.get("inner")):
        return None
    span = node_byte_span(decl)
    if span is None or (not layout.spec.access_views and raw[span[1] : span[1] + 1] != b";"):
        return None
    name = str(decl["name"])
    alias = name + "_record"
    storage = layout.spec.stack_storage
    if storage and size != layout.spec.stride:
        return None
    if not storage and not layout.spec.access_views and alias in local_names:
        return None
    edits: list[ByteEdit] = []
    removed = 0
    for node in iter_ast(body):
        if node.get("kind") != "UnaryOperator" or node.get("opcode") != "*":
            continue
        children = node.get("inner", [])
        if not children:
            continue
        cast = strip_parens_implicit(children[0])
        if cast.get("kind") != "CStyleCastExpr" or not cast.get("inner"):
            continue
        offset = extract_var_plus_byte_offset(cast["inner"][0])
        if offset is None or offset[0] != decl["id"]:
            continue
        member = layout.access_map.get((offset[1], node_qual_type(node)))
        access_span = record_access_span(node, raw, layout.spec)
        if member is None or access_span is None:
            continue
        prefix = (
            b" "
            if access_span[0] and C_IDENT_CHAR_RE.match(raw[access_span[0] - 1 : access_span[0]])
            else b""
        )
        access = f"{name}.{member}" if storage else f"{alias}->{member}"
        if layout.spec.access_views:
            access = (
                f"{name}->{member}"
                if base_type == layout.spec.struct_name
                else f"(({layout.spec.struct_name}*) {name})->{member}"
            )
        edits.append(ByteEdit(*access_span, prefix + access.encode("latin-1")))
        removed += sum(
            n.get("kind") == "CStyleCastExpr" and node_byte_span(n) is not None
            for n in iter_ast(node)
        )
    if layout.spec.access_views:
        added = 0 if base_type == layout.spec.struct_name else len(edits)
        return (edits, removed, added, len(edits)) if edits else None
    if removed <= 1:
        return None
    derefs = len(edits)
    if storage:
        # storage passed the size == stride check above, and only an array declaration sets size
        assert array is not None
        covered = [(edit.start, edit.end) for edit in edits]
        added = 0

        def raw_uses(node: dict[str, Any], parents: list[dict[str, Any]]) -> None:
            nonlocal added
            if (
                node.get("kind") == "DeclRefExpr"
                and node.get("referencedDecl", {}).get("id") == decl["id"]
            ):
                ref_span = node_byte_span(node)
                if ref_span is None or any(a <= ref_span[0] < b for a, b in covered):
                    return
                significant = [
                    p for p in parents if p.get("kind") not in ("ImplicitCastExpr", "ParenExpr")
                ]
                parent = significant[-1] if significant else {}
                if (
                    parent.get("kind") == "UnaryExprOrTypeTraitExpr"
                    and parent.get("name") == "sizeof"
                ):
                    return
                if parent.get("kind") == "UnaryOperator" and parent.get("opcode") == "&":
                    return
                if parent.get("kind") == "CStyleCastExpr":
                    replacement = f"&{name}"
                elif parent.get("kind") == "CallExpr":
                    _, types, _ = get_callee_param_types(parent)
                    args = parent.get("inner", [])[1:]
                    index = next(
                        (i for i, arg in enumerate(args) if strip_parens_implicit(arg) is node), -1
                    )
                    if types is None or (0 <= index < len(types) and types[index] == "void *"):
                        replacement = f"&{name}"
                    else:
                        replacement = f"(({array[1]}*) &{name})"
                        added += 1
                else:
                    replacement = f"(({array[1]}*) &{name})"
                    added += 1
                edits.append(ByteEdit(*ref_span, replacement.encode("latin-1")))
            for child in node.get("inner", []):
                raw_uses(child, [*parents, node])

        raw_uses(body, [])
        edits.append(ByteEdit(*span, f"{layout.spec.struct_name} {name}".encode("latin-1")))
        return edits, removed, added, derefs
    pos = span[1] + 1
    declaration = f"\n\t{layout.spec.struct_name}* {alias} = ({layout.spec.struct_name}*) {name};"
    edits.append(ByteEdit(pos, pos, declaration.encode("latin-1")))
    return edits, removed, 1, derefs


def plan_edits_for_single_ast(
    raw_bytes: bytes,
    abs_path: str,
    rel_path: str,
    ast: dict[str, Any],
    var_records: dict[tuple[str, str, str], str],
    layouts: dict[str, StructLayout],
    records: dict[str, RecordSpec],
    header_declared_fns: set[str],
    protected_defs: set[tuple[str, str]] | None = None,
    upgraded_producers: set[str] | None = None,
    target_name: str = "GOLDTL",
) -> tuple[
    dict[tuple[int, int], tuple[str, list[ByteEdit], int, int, int, list[tuple[str, int]]]],
    dict[str, list[tuple[int, int, str, str]]],
    set[str],
]:
    """Plan AST-exact byte edits per candidate variable for one preprocessor parse of a file.

    Returns:
        var_plans: keyed by ``(decl_begin, decl_end)`` ->
            ``(rec_id, edits, casts_removed, casts_added, derefs_rewritten, param_proto_updates)``
        producer_protos: ``fn_name -> [(ret_start, ret_end, old_ret, rec_id), ...]``
        unsafe_producers: producer functions that have a non-compatible call site in this parse

    """
    var_plans: dict[
        tuple[int, int], tuple[str, list[ByteEdit], int, int, int, list[tuple[str, int]]]
    ] = {}
    producer_protos: dict[str, list[tuple[int, int, str, str]]] = defaultdict(list)
    unsafe_producers: set[str] = set()

    # Map producer function name -> rec_id
    producer_to_rec: dict[str, str] = {}
    for rec_id, spec in records.items():
        if rec_id in layouts and (not spec.targets or target_name in spec.targets):
            if spec.access_views:
                continue
            for pf in spec.producer_functions:
                producer_to_rec[pf] = rec_id

    # Gather top-level FunctionDecls in this file (prototypes and definitions)
    header_protos_in_tu: set[str] = set()
    local_protos: dict[str, list[dict[str, Any]]] = defaultdict(list)
    local_defs: list[dict[str, Any]] = []
    cur_file = ""
    for decl in ast.get("inner", []) or []:
        cur_file = track_node_file(decl, cur_file)
        if decl.get("kind") != "FunctionDecl":
            continue
        fname = str(decl.get("name", ""))
        if cur_file != abs_path:
            header_protos_in_tu.add(fname)
            continue
        inner = decl.get("inner", []) or []
        has_body = any(c.get("kind") == "CompoundStmt" for c in inner)
        if has_body:
            local_defs.append(decl)
        else:
            local_protos[fname].append(decl)
            if fname in producer_to_rec and fname not in header_protos_in_tu:
                # Find return type byte span before __cdecl / fname
                dspan = node_byte_span(decl)
                nspan = decl_name_span(decl)
                if dspan is not None and nspan is not None:
                    prefix = raw_bytes[dspan[0] : nspan[0]]
                    # Stop before __cdecl / __stdcall if present
                    cc_m = re.search(rb"\b__(?:cdecl|stdcall|fastcall)\b", prefix)
                    ret_end = dspan[0] + cc_m.start() if cc_m else nspan[0]
                    while ret_end > dspan[0] and raw_bytes[ret_end - 1 : ret_end] in (b" ", b"\t"):
                        ret_end -= 1
                    old_ret = raw_bytes[dspan[0] : ret_end].decode("latin-1").strip()
                    if old_ret in (
                        "char*",
                        "char *",
                        "unsigned short*",
                        "unsigned short *",
                        "void*",
                        "void *",
                        "int",
                        "unsigned char*",
                        "unsigned char *",
                        "short*",
                        "short *",
                        "int*",
                        "int *",
                    ):
                        producer_protos[fname].append(
                            (dspan[0], ret_end, old_ret, producer_to_rec[fname])
                        )

    # Never upgrade local prototypes for producers that are defined in this TU or declared in a header
    local_def_names = {str(d.get("name", "")) for d in local_defs}
    for fn_name in list(producer_protos.keys()):
        if fn_name in local_def_names or fn_name in header_protos_in_tu:
            del producer_protos[fn_name]

    # Check if any function in this file is referenced as a non-call function pointer with typed target
    fn_addr_unsafe: set[str] = set()

    def scan_fn_refs(node: dict[str, Any], stack: list[dict[str, Any]]) -> None:
        if node.get("kind") == "DeclRefExpr":
            ref = node.get("referencedDecl", {})
            if ref.get("kind") == "FunctionDecl":
                rname = str(ref.get("name", ""))
                # Find first non-ImplicitCast/Paren parent
                i = len(stack) - 1
                while i >= 0 and stack[i].get("kind") in ("ImplicitCastExpr", "ParenExpr"):
                    i -= 1
                p = stack[i] if i >= 0 else {}
                if (
                    p.get("kind") == "CallExpr"
                    and p.get("inner")
                    and strip_all_casts(p["inner"][0]) is node
                ):
                    pass  # normal direct call
                elif p.get("kind") == "CallExpr":
                    # Passed as function pointer argument; allow only if expected param is void *
                    _, ptypes, _ = get_callee_param_types(p)
                    arg_idx = -1
                    for ai, a in enumerate(p.get("inner", [])[1:]):
                        if strip_all_casts(a) is node:
                            arg_idx = ai
                            break
                    if (
                        ptypes is None
                        or arg_idx < 0
                        or arg_idx >= len(ptypes)
                        or ptypes[arg_idx] != "void *"
                    ):
                        fn_addr_unsafe.add(rname)
                elif p.get("kind") == "CStyleCastExpr":
                    pass  # explicit cast
                else:
                    fn_addr_unsafe.add(rname)
        for ch in node.get("inner", []) or []:
            scan_fn_refs(ch, [*stack, node])

    for fdef in local_defs:
        scan_fn_refs(fdef, [])

    prot = protected_defs if protected_defs is not None else set()

    # Pre-identify local definitions whose parameters are candidates for rewriting
    local_candidate_params: set[tuple[str, int, str]] = set()
    for fdef in local_defs:
        df_name = str(fdef.get("name", ""))
        if (
            df_name in header_declared_fns
            or df_name in fn_addr_unsafe
            or (rel_path, df_name) in prot
        ):
            continue
        p_i = 0
        for c in fdef.get("inner", []) or []:
            if c.get("kind") == "ParmVarDecl":
                pname = str(c.get("name", ""))
                prec = var_records.get((rel_path, df_name, pname))
                if prec is not None and prec in layouts and node_qual_type(c) in UNTYPED_VAR_TYPES:
                    local_candidate_params.add((df_name, p_i, prec))
                p_i += 1

    # Track calls to producer functions to see whether upgrading local prototype is safe
    producer_call_nodes: list[tuple[str, dict[str, Any], dict[str, Any] | None]] = []

    for fdef in local_defs:
        fn_name = str(fdef.get("name", ""))
        fn_ret_type = normalize_type(str(fdef.get("type", {}).get("qualType", "")).split("(")[0])
        inner = fdef.get("inner", []) or []
        body = next((c for c in inner if c.get("kind") == "CompoundStmt"), None)
        if body is None:
            continue

        # Protected definitions with reviewed [source.definitions] provenance must stay untouched;
        # still collect their producer calls so prototype upgrades cannot break them.
        if (rel_path, fn_name) in prot:
            _collect_var_uses_and_producer_calls(
                body, [], {}, producer_to_rec, defaultdict(list), producer_call_nodes
            )
            continue

        # Collect all local & param decls in this function
        decl_nodes: dict[str, dict[str, Any]] = {}
        decl_stmts: dict[str, dict[str, Any]] = {}
        param_index_by_id: dict[str, int] = {}

        p_idx = 0
        for c in inner:
            if c.get("kind") == "ParmVarDecl":
                pid = str(c.get("id", ""))
                decl_nodes[pid] = c
                param_index_by_id[pid] = p_idx
                p_idx += 1

        _collect_local_decls(body, decl_nodes, decl_stmts)

        # Determine which variables in this function are candidates for active records
        cand_rec_by_id: dict[str, str] = {}
        for vid, dnode in decl_nodes.items():
            vname = str(dnode.get("name", ""))
            if not vname:
                continue
            found_rec = var_records.get((rel_path, fn_name, vname))
            if found_rec is None or found_rec not in layouts:
                continue
            if records[found_rec].targets and target_name not in records[found_rec].targets:
                continue
            if rel_path in records[found_rec].skip_files:
                continue
            orig_t = node_qual_type(dnode)
            if ("[" in orig_t and dnode.get("kind") == "VarDecl") or records[
                found_rec
            ].access_views:
                if str(dnode.get("storageClass") or "") in ("static", "extern"):
                    continue
                stack_plan = plan_stack_record_view(
                    raw_bytes,
                    dnode,
                    body,
                    layouts[found_rec],
                    {str(d.get("name", "")) for d in decl_nodes.values()},
                )
                dspan = node_byte_span(dnode)
                if stack_plan is not None and dspan is not None:
                    stack_edits, removed, added, derefs = stack_plan
                    var_plans[dspan] = (found_rec, stack_edits, removed, added, derefs, [])
                continue
            if orig_t not in UNTYPED_VAR_TYPES:
                continue
            sc = str(dnode.get("storageClass") or "")
            if sc in ("static", "extern"):
                continue
            if dnode.get("kind") == "ParmVarDecl":
                if fn_name in header_declared_fns or fn_name in fn_addr_unsafe:
                    continue
                # Check if any local prototype has incompatible parameter count or macro loc
                protos = local_protos.get(fn_name, [])
                pidx = param_index_by_id[vid]
                proto_ok = True
                for pr in protos:
                    pr_params = [
                        c for c in pr.get("inner", []) or [] if c.get("kind") == "ParmVarDecl"
                    ]
                    if not pr_params and "()" in node_qual_type(pr):
                        continue  # K&R empty-paren forward decl is compatible with any param types
                    if pidx >= len(pr_params) or node_byte_span(pr_params[pidx]) is None:
                        proto_ok = False
                        break
                if not proto_ok:
                    continue
            cand_rec_by_id[vid] = found_rec

        # Collect all uses of candidate variables (and all calls to producer functions)
        uses_by_var: dict[str, list[tuple[dict[str, Any], list[dict[str, Any]]]]] = defaultdict(
            list
        )
        _collect_var_uses_and_producer_calls(
            body, [], cand_rec_by_id, producer_to_rec, uses_by_var, producer_call_nodes
        )

        # Group multi-declarator DeclStmts so we know if splitting is safe
        decl_stmt_vars: dict[int, list[str]] = defaultdict(list)
        for vid, dstmt in decl_stmts.items():
            decl_stmt_vars[id(dstmt)].append(vid)

        active_upgraded = (
            upgraded_producers if upgraded_producers is not None else set(producer_protos.keys())
        )

        # Plan edits per candidate variable
        for vid, rec_id in cand_rec_by_id.items():
            dnode = decl_nodes[vid]
            vname = str(dnode.get("name", ""))
            orig_t = node_qual_type(dnode)
            layout = layouts[rec_id]
            spec = layout.spec
            dspan = node_byte_span(dnode)
            nspan = decl_name_span(dnode)
            if dspan is None or nspan is None:
                continue

            edits: list[ByteEdit] = []
            casts_removed = 0
            casts_added = 0
            derefs_rewritten = 0
            aborted = False
            param_proto_updates: list[tuple[str, int]] = []

            # 1. Declaration edit
            is_param = dnode.get("kind") == "ParmVarDecl"
            sc = str(dnode.get("storageClass") or "")
            sc_prefix = f"{sc} " if sc else ""
            new_decl_prefix = f"{sc_prefix}{spec.struct_name}* {vname}".encode("latin-1")

            if is_param:
                edits.append(ByteEdit(dspan[0], nspan[1], new_decl_prefix))
                pidx = param_index_by_id[vid]
                for pr in local_protos.get(fn_name, []):
                    pr_params = [
                        c for c in pr.get("inner", []) or [] if c.get("kind") == "ParmVarDecl"
                    ]
                    if not pr_params and "()" in node_qual_type(pr):
                        continue
                    pspan = node_byte_span(pr_params[pidx])
                    assert pspan is not None
                    pr_name = str(pr_params[pidx].get("name") or "")
                    rep = f"{spec.struct_name}* {pr_name}".rstrip().encode("latin-1")
                    edits.append(ByteEdit(pspan[0], pspan[1], rep))
                param_proto_updates.append((fn_name, pidx))
            else:
                cur_dstmt: dict[str, Any] | None = decl_stmts.get(vid)
                # Multi-declarator DeclStmt: skip for safety unless single VarDecl in DeclStmt
                if cur_dstmt is not None and len(decl_stmt_vars[id(cur_dstmt)]) > 1:
                    continue
                edits.append(ByteEdit(dspan[0], nspan[1], new_decl_prefix))
                # Handle initializer expression if present
                vchildren = dnode.get("inner", []) or []
                if vchildren:
                    init_expr = vchildren[0]
                    ok_rhs, rhs_edits, cr, ca = plan_assignment_rhs_edit(
                        init_expr,
                        spec,
                        rec_id,
                        cand_rec_by_id,
                        producer_to_rec,
                        active_upgraded,
                    )
                    if not ok_rhs:
                        continue
                    edits.extend(rhs_edits)
                    casts_removed += cr
                    casts_added += ca

            # 2. Every DeclRefExpr use of vid
            handled_outer_spans: set[tuple[int, int]] = set()
            for ref_node, stack in uses_by_var.get(vid, []):
                rspan = node_byte_span(ref_node)
                if rspan is None:
                    aborted = True
                    break

                # Walk up past ParenExpr / ImplicitCastExpr
                idx = len(stack) - 1
                while idx >= 0 and stack[idx].get("kind") in ("ImplicitCastExpr", "ParenExpr"):
                    idx -= 1
                p = stack[idx] if idx >= 0 else None
                pk = str(p.get("kind", "")) if p else ""
                pop = str(p.get("opcode", "")) if p else ""

                gp_idx, gp = _ancestor_skip(stack, idx)
                gpk = str(gp.get("kind", "")) if gp else ""
                gpop = str(gp.get("opcode", "")) if gp else ""

                # Case A: Assignment LHS `v = rhs`
                if (
                    pk == "BinaryOperator"
                    and pop == "="
                    and p is not None
                    and strip_parens_implicit(p["inner"][0]) is ref_node
                ):
                    ok_rhs, rhs_edits, cr, ca = plan_assignment_rhs_edit(
                        p["inner"][1],
                        spec,
                        rec_id,
                        cand_rec_by_id,
                        producer_to_rec,
                        active_upgraded,
                    )
                    if not ok_rhs:
                        aborted = True
                        break
                    edits.extend(rhs_edits)
                    casts_removed += cr
                    casts_added += ca
                    continue

                # Case B: `*(T*)(v + K)` or `*(T*)((U)v + K)` or `*(T*)v` or `*(T*)&v[K]`
                deref_node: dict[str, Any] | None = None
                deref_inner_casts = 0
                deref_offset: int | None = None
                deref_type: str | None = None

                # Subcase B1: v inside `v + K` inside `(T*)` inside `*`
                if pk == "BinaryOperator" and pop in ("+", "-") and gpk == "CStyleCastExpr":
                    gg_idx, ggp = _ancestor_skip(stack, gp_idx)
                    if (
                        ggp is not None
                        and ggp.get("kind") == "UnaryOperator"
                        and ggp.get("opcode") == "*"
                    ):
                        ct = node_qual_type(gp) if gp else ""
                        if ct.endswith("*"):
                            res_off = extract_var_plus_byte_offset(p) if p else None
                            if res_off is not None and res_off[0] == vid:
                                deref_node = ggp
                                deref_inner_casts = 1
                                deref_offset = res_off[1]
                                deref_type = normalize_type(ct[:-1])

                # Subcase B2: v inside `(U)v` inside `+ K` inside `(T*)` inside `*`
                elif pk == "CStyleCastExpr" and gpk == "BinaryOperator" and gpop in ("+", "-"):
                    gg_idx, ggp = _ancestor_skip(stack, gp_idx)
                    if ggp is not None and ggp.get("kind") == "CStyleCastExpr":
                        _ggg_idx, gggp = _ancestor_skip(stack, gg_idx)
                        if (
                            gggp is not None
                            and gggp.get("kind") == "UnaryOperator"
                            and gggp.get("opcode") == "*"
                        ):
                            ct = node_qual_type(ggp)
                            if ct.endswith("*"):
                                res_off = extract_var_plus_byte_offset(gp) if gp else None
                                if res_off is not None and res_off[0] == vid:
                                    deref_node = gggp
                                    deref_inner_casts = 2
                                    deref_offset = res_off[1]
                                    deref_type = normalize_type(ct[:-1])

                # Subcase B3: `*(T*) v`
                elif pk == "CStyleCastExpr" and gpk == "UnaryOperator" and gpop == "*":
                    ct = node_qual_type(p) if p else ""
                    if ct.endswith("*"):
                        deref_node = gp
                        deref_inner_casts = 1
                        deref_offset = 0
                        deref_type = normalize_type(ct[:-1])

                # Subcase B4: `*(T*) &v[K]`
                elif pk == "ArraySubscriptExpr" and gpk == "UnaryOperator" and gpop == "&":
                    gg_idx, ggp = _ancestor_skip(stack, gp_idx)
                    if ggp is not None and ggp.get("kind") == "CStyleCastExpr":
                        _ggg_idx, gggp = _ancestor_skip(stack, gg_idx)
                        if (
                            gggp is not None
                            and gggp.get("kind") == "UnaryOperator"
                            and gggp.get("opcode") == "*"
                        ):
                            ct = node_qual_type(ggp)
                            if ct.endswith("*"):
                                res_off = extract_var_plus_byte_offset(gp) if gp else None
                                if res_off is not None and res_off[0] == vid:
                                    deref_node = gggp
                                    deref_inner_casts = 1
                                    deref_offset = res_off[1]
                                    deref_type = normalize_type(ct[:-1])

                # Subcase B5: direct `*v` or `*(v + K)` without cast
                elif pk == "UnaryOperator" and pop == "*":
                    deref_node = p
                    deref_inner_casts = 0
                    deref_offset = 0
                    deref_type = node_qual_type(p) if p else ""
                elif (
                    pk == "BinaryOperator"
                    and pop in ("+", "-")
                    and gpk == "UnaryOperator"
                    and gpop == "*"
                ):
                    res_off = extract_var_plus_byte_offset(p) if p else None
                    if res_off is not None and res_off[0] == vid:
                        deref_node = gp
                        deref_inner_casts = 0
                        deref_offset = res_off[1]
                        deref_type = node_qual_type(gp) if gp else ""

                # Subcase B6: constant subscript `v[K]`
                elif (
                    pk == "ArraySubscriptExpr"
                    and p is not None
                    and strip_parens_implicit(p["inner"][0]) is ref_node
                ):
                    iv = eval_int(p["inner"][1])
                    scale = ptr_elem_size(orig_t)
                    if iv is not None and scale is not None:
                        deref_node = p
                        deref_inner_casts = 0
                        deref_offset = iv * scale
                        deref_type = node_qual_type(p)

                if deref_node is not None and deref_offset is not None and deref_type is not None:
                    d_span = node_byte_span(deref_node)
                    if d_span is None:
                        aborted = True
                        break
                    member = layout.access_map.get((deref_offset, deref_type))
                    if member is not None:
                        if d_span not in handled_outer_spans:
                            handled_outer_spans.add(d_span)
                            need_space = (
                                d_span[0] > 0
                                and C_IDENT_CHAR_RE.match(raw_bytes[d_span[0] - 1 : d_span[0]])
                                is not None
                            )
                            prefix_sp = b" " if need_space else b""
                            edits.append(
                                ByteEdit(
                                    d_span[0],
                                    d_span[1],
                                    prefix_sp + f"{vname}->{member}".encode("latin-1"),
                                )
                            )
                            casts_removed += deref_inner_casts
                            derefs_rewritten += 1
                        continue
                    # Local struct deref at offset 0 `*(Snap*) v` stays valid on STRUCT*!
                    if deref_offset == 0 and deref_inner_casts >= 1:
                        continue
                    # Explicit inner cast `*(T*)((char*) v + K)` stays valid on STRUCT*!
                    if deref_inner_casts >= 2:
                        continue
                    # Unmapped or conflicted offset deref (e.g. local struct pointer `*(Vert**)(v + K)`
                    # or overlapping byte view `v[K]`): fall back to `((orig_t) v)` at this site only.
                    if pk in ("BinaryOperator", "ArraySubscriptExpr", "UnaryOperator"):
                        edits.append(
                            ByteEdit(rspan[0], rspan[1], f"(({orig_t}) {vname})".encode("latin-1"))
                        )
                        casts_added += 1
                        continue
                    aborted = True
                    break

                # Case C: Explicit C-style cast of `v`, e.g. `(char*) v`, `(int) v`, `((STRUCT*) v)->field`
                if pk == "CStyleCastExpr" and p is not None:
                    cast_t = node_qual_type(p)
                    if (
                        cast_t == f"{spec.struct_name} *"
                        and gpk == "MemberExpr"
                        and gp is not None
                        and gp.get("isArrow")
                    ):
                        mname = str(gp.get("name") or "")
                        mtype = node_qual_type(gp)
                        # Check for redundant `*(T*) &((STRUCT*) v)->field` where field already has type T
                        unwrap_outer = False
                        k_up = gp_idx - 1
                        while k_up >= 0 and stack[k_up].get("kind") in (
                            "ImplicitCastExpr",
                            "ParenExpr",
                        ):
                            k_up -= 1
                        if (
                            k_up >= 0
                            and stack[k_up].get("kind") == "UnaryOperator"
                            and stack[k_up].get("opcode") == "&"
                        ):
                            k2 = k_up - 1
                            while k2 >= 0 and stack[k2].get("kind") in (
                                "ImplicitCastExpr",
                                "ParenExpr",
                            ):
                                k2 -= 1
                            if k2 >= 0 and stack[k2].get("kind") == "CStyleCastExpr":
                                outer_ct = node_qual_type(stack[k2])
                                k3 = k2 - 1
                                while k3 >= 0 and stack[k3].get("kind") in (
                                    "ImplicitCastExpr",
                                    "ParenExpr",
                                ):
                                    k3 -= 1
                                if (
                                    k3 >= 0
                                    and stack[k3].get("kind") == "UnaryOperator"
                                    and stack[k3].get("opcode") == "*"
                                    and outer_ct == f"{mtype} *"
                                ):
                                    osp = node_byte_span(stack[k3])
                                    if osp is not None and osp not in handled_outer_spans:
                                        handled_outer_spans.add(osp)
                                        need_sp = (
                                            osp[0] > 0
                                            and C_IDENT_CHAR_RE.match(
                                                raw_bytes[osp[0] - 1 : osp[0]]
                                            )
                                            is not None
                                        )
                                        pfx = b" " if need_sp else b""
                                        edits.append(
                                            ByteEdit(
                                                osp[0],
                                                osp[1],
                                                pfx + f"{vname}->{mname}".encode("latin-1"),
                                            )
                                        )
                                        casts_removed += 2
                                        derefs_rewritten += 1
                                        unwrap_outer = True
                        if not unwrap_outer:
                            # Unwrap `((STRUCT*) v)` -> `v` directly from the MemberExpr base child
                            c_node = gp["inner"][0] if gp.get("inner") else p
                            csp = node_byte_span(c_node)
                            if csp is not None and csp not in handled_outer_spans:
                                handled_outer_spans.add(csp)
                                edits.append(ByteEdit(csp[0], csp[1], vname.encode("latin-1")))
                                casts_removed += 1
                                derefs_rewritten += 1
                    # Still completely valid when v is STRUCT*!
                    continue

                # Case D: Boolean / null comparison
                if pk == "UnaryOperator" and pop == "!":
                    continue
                if pk in ("IfStmt", "WhileStmt", "ForStmt", "DoStmt", "ConditionalOperator"):
                    continue
                if pk == "BinaryOperator" and pop in ("&&", "||"):
                    continue
                if pk == "BinaryOperator" and pop in ("==", "!=") and p is not None:
                    other_side = (
                        p["inner"][1]
                        if strip_parens_implicit(p["inner"][0]) is ref_node
                        else p["inner"][0]
                    )
                    if is_null_literal_expr(other_side):
                        # If other_side is `(char*)0`, replace with `0`
                        os_stripped = strip_parens_implicit(other_side)
                        if os_stripped.get("kind") == "CStyleCastExpr":
                            osp = node_byte_span(os_stripped)
                            if osp is not None:
                                edits.append(ByteEdit(osp[0], osp[1], b"0"))
                                casts_removed += 1
                        continue
                    other_s = strip_parens_implicit(other_side)
                    if other_s.get("kind") == "DeclRefExpr":
                        oid = str(other_s.get("referencedDecl", {}).get("id", ""))
                        if cand_rec_by_id.get(oid) == rec_id:
                            continue
                    if node_qual_type(other_side) == "void *":
                        continue
                    edits.append(
                        ByteEdit(rspan[0], rspan[1], f"(({orig_t}) {vname})".encode("latin-1"))
                    )
                    casts_added += 1
                    continue

                # Case E: Bare `v + K` or `v - K` in non-deref context (e.g. `strcpy(buf, v + 0x30)`)
                if pk == "BinaryOperator" and pop in ("+", "-") and p is not None:
                    # Cast v back to orig_t so pointer scaling is unchanged
                    edits.append(
                        ByteEdit(rspan[0], rspan[1], f"(({orig_t}) {vname})".encode("latin-1"))
                    )
                    casts_added += 1
                    continue

                # Case F: Bare `v` passed as a CallExpr argument
                if pk == "CallExpr" and p is not None:
                    cname, ptypes, variadic = get_callee_param_types(p)
                    arg_idx = -1
                    for ai, a in enumerate(p.get("inner", [])[1:]):
                        if strip_parens_implicit(a) is ref_node:
                            arg_idx = ai
                            break
                    if arg_idx < 0:
                        aborted = True
                        break
                    # If callee is defined in this file and its param is being rewritten to rec_id, pass directly
                    if (cname, arg_idx, rec_id) in local_candidate_params:
                        continue
                    if ptypes is None or (variadic and arg_idx >= len(ptypes)):
                        # Unprototyped or variadic arg: 32-bit pointer passes identically
                        continue
                    if arg_idx < len(ptypes) and ptypes[arg_idx] in (
                        "void *",
                        f"{spec.struct_name} *",
                    ):
                        continue
                    # Otherwise cast argument to orig_t
                    edits.append(
                        ByteEdit(rspan[0], rspan[1], f"({orig_t}) {vname}".encode("latin-1"))
                    )
                    casts_added += 1
                    continue

                # Case G: Bare `&v`
                if pk == "UnaryOperator" and pop == "&" and p is not None:
                    if gpk == "CStyleCastExpr":
                        # `(void**) &v` stays valid!
                        continue
                    if gpk == "CallExpr" and gp is not None:
                        _, ptypes, _ = get_callee_param_types(gp)
                        pspan = node_byte_span(p)
                        if pspan is not None and ptypes is not None:
                            arg_idx = -1
                            for ai, a in enumerate(gp.get("inner", [])[1:]):
                                if strip_parens_implicit(a) is p:
                                    arg_idx = ai
                                    break
                            if 0 <= arg_idx < len(ptypes) and ptypes[arg_idx] == "void **":
                                edits.append(
                                    ByteEdit(
                                        pspan[0], pspan[1], f"(void**) &{vname}".encode("latin-1")
                                    )
                                )
                                casts_added += 1
                                continue
                    aborted = True
                    break

                # Case H: Bare `v` on RHS of another assignment `dst = v`
                if (
                    pk == "BinaryOperator"
                    and pop == "="
                    and p is not None
                    and strip_parens_implicit(p["inner"][1]) is ref_node
                ):
                    dst_e = strip_parens_implicit(p["inner"][0])
                    if dst_e.get("kind") == "DeclRefExpr":
                        did = str(dst_e.get("referencedDecl", {}).get("id", ""))
                        if cand_rec_by_id.get(did) == rec_id:
                            continue
                    if node_qual_type(dst_e) in ("void *", f"{spec.struct_name} *"):
                        continue
                    edits.append(
                        ByteEdit(rspan[0], rspan[1], f"({orig_t}) {vname}".encode("latin-1"))
                    )
                    casts_added += 1
                    continue

                # Case I: Bare `v` in `return v;`
                if pk == "ReturnStmt":
                    if fn_ret_type in ("void *", f"{spec.struct_name} *"):
                        continue
                    edits.append(
                        ByteEdit(rspan[0], rspan[1], f"({orig_t}) {vname}".encode("latin-1"))
                    )
                    casts_added += 1
                    continue

                # Unhandled use -> conservatively abort rewriting this variable
                aborted = True
                break

            if aborted:
                continue
            if derefs_rewritten == 0:
                continue
            # Keep plan keyed by declaration byte range
            var_plans[dspan] = (
                rec_id,
                edits,
                casts_removed,
                casts_added,
                derefs_rewritten,
                param_proto_updates,
            )

    # Check producer call safety across all calls in this parse
    # (Only upgrade a local producer prototype if every call in the file is compatible!)
    kept_var_ids_by_decl = set(var_plans.keys())
    for cname, call_node, pnode in producer_call_nodes:
        if cname not in producer_protos:
            continue
        if pnode is None:
            unsafe_producers.add(cname)
            continue
        pk = str(pnode.get("kind", ""))
        pop = str(pnode.get("opcode", ""))
        if pk == "CStyleCastExpr":
            continue  # explicit cast works for any return pointer type
        if pk == "UnaryOperator" and pop == "!":
            continue
        if pk == "BinaryOperator" and pop in ("==", "!="):
            other = (
                pnode["inner"][1]
                if strip_parens_implicit(pnode["inner"][0]) is call_node
                else pnode["inner"][0]
            )
            if is_null_literal_expr(other):
                continue
        if pk in ("IfStmt", "WhileStmt", "ForStmt") or (
            pk == "BinaryOperator" and pop in ("&&", "||")
        ):
            continue
        if pk == "BinaryOperator" and pop == "=":
            lhs = strip_parens_implicit(pnode["inner"][0])
            if lhs.get("kind") == "DeclRefExpr":
                # Check if LHS is a variable whose decl is in kept_var_ids_by_decl
                ref_id = str(lhs.get("referencedDecl", {}).get("id", ""))
                # Find its decl span by matching in local_defs
                found_kept = False
                for fdef in local_defs:
                    for n in iter_ast(fdef):
                        if (
                            n.get("kind") in ("VarDecl", "ParmVarDecl")
                            and str(n.get("id", "")) == ref_id
                        ):
                            sp = node_byte_span(n)
                            if sp in kept_var_ids_by_decl:
                                found_kept = True
                            break
                if found_kept:
                    continue
        if pk == "VarDecl":
            sp = node_byte_span(pnode)
            if sp in kept_var_ids_by_decl:
                continue
        unsafe_producers.add(cname)

    return var_plans, dict(producer_protos), unsafe_producers


def iter_ast(node: dict[str, Any]) -> list[dict[str, Any]]:
    out: list[dict[str, Any]] = []
    stack = [node]
    while stack:
        cur = stack.pop()
        out.append(cur)
        stack.extend(cur.get("inner", []) or [])
    return out


def call_callee_name(node: dict[str, Any]) -> str:
    n = strip_parens_implicit(node)
    if n.get("kind") == "CallExpr" and n.get("inner"):
        cal = strip_all_casts(n["inner"][0])
        if cal.get("kind") == "DeclRefExpr":
            return str(cal.get("referencedDecl", {}).get("name", ""))
    return ""


def plan_assignment_rhs_edit(
    rhs: dict[str, Any],
    spec: RecordSpec,
    rec_id: str,
    cand_rec_by_id: dict[str, str],
    producer_to_rec: dict[str, str],
    upgraded_producers: set[str],
) -> tuple[bool, list[ByteEdit], int, int]:
    """Plan edits on the RHS of ``v = rhs`` when ``v`` becomes ``STRUCT_NAME*``."""
    r_strip = strip_parens_implicit(rhs)
    if is_null_literal_expr(rhs):
        if r_strip.get("kind") == "CStyleCastExpr":
            sp = node_byte_span(r_strip)
            if sp is not None:
                return (True, [ByteEdit(sp[0], sp[1], b"0")], 1, 0)
        return (True, [], 0, 0)

    # Check if RHS is another candidate variable of the same record
    if r_strip.get("kind") == "DeclRefExpr":
        sid = str(r_strip.get("referencedDecl", {}).get("id", ""))
        if cand_rec_by_id.get(sid) == rec_id:
            return (True, [], 0, 0)

    # Check if RHS is a direct call to a locally-upgraded producer returning STRUCT_NAME*
    callee_name = call_callee_name(r_strip)
    if (
        callee_name
        and callee_name in upgraded_producers
        and producer_to_rec.get(callee_name) == rec_id
    ):
        return (True, [], 0, 0)

    # If RHS already has type void * or STRUCT_NAME *, no cast needed
    rt = node_qual_type(r_strip)
    if rt in ("void *", f"{spec.struct_name} *"):
        return (True, [], 0, 0)

    # If RHS is a CStyleCastExpr `(T) inner`
    if r_strip.get("kind") == "CStyleCastExpr" and r_strip.get("inner"):
        # Unwrap ImplicitCastExpr only (keep ParenExpr!) so we never delete an opening `(`
        raw_operand = r_strip["inner"][0]
        while raw_operand.get("kind") == "ImplicitCastExpr" and raw_operand.get("inner"):
            raw_operand = raw_operand["inner"][0]
        inner = strip_parens_implicit(raw_operand)
        sp = node_byte_span(r_strip)
        osp = node_byte_span(raw_operand)
        if sp is None or osp is None:
            return (False, [], 0, 0)
        inner_t = node_qual_type(inner)
        inner_callee = call_callee_name(inner)
        # If inner is void*, upgraded producer, or another rewritten var of same record, strip cast!
        if inner_t in ("void *", f"{spec.struct_name} *"):
            return (True, [ByteEdit(sp[0], osp[0], b"")], 1, 0)
        if (
            inner_callee
            and inner_callee in upgraded_producers
            and producer_to_rec.get(inner_callee) == rec_id
        ):
            return (True, [ByteEdit(sp[0], osp[0], b"")], 1, 0)
        if inner.get("kind") == "DeclRefExpr":
            sid = str(inner.get("referencedDecl", {}).get("id", ""))
            if cand_rec_by_id.get(sid) == rec_id:
                return (True, [ByteEdit(sp[0], osp[0], b"")], 1, 0)
        # Replace only the cast prefix `(old_type)` with `(STRUCT_NAME*) ` -> 0 net casts added
        return (
            True,
            [ByteEdit(sp[0], osp[0], f"({spec.struct_name}*) ".encode("latin-1"))],
            0,
            0,
        )

    # Otherwise wrap RHS in `(STRUCT_NAME*)` using non-overlapping boundary edits
    sp = node_byte_span(r_strip)
    if sp is None:
        return (False, [], 0, 0)
    if r_strip.get("kind") in (
        "CallExpr",
        "DeclRefExpr",
        "ParenExpr",
        "UnaryOperator",
        "MemberExpr",
        "ArraySubscriptExpr",
    ):
        return (
            True,
            [ByteEdit(sp[0], sp[0], f"({spec.struct_name}*) ".encode("latin-1"))],
            0,
            1,
        )
    return (
        True,
        [
            ByteEdit(sp[0], sp[0], f"({spec.struct_name}*) (".encode("latin-1")),
            ByteEdit(sp[1], sp[1], b")"),
        ],
        0,
        1,
    )


def insert_include_bytes(raw_bytes: bytes, include_path: str) -> bytes:
    """Insert ``#include "<include_path>"`` before any top-level declarations/prototypes."""
    inc_line = f'#include "{include_path}"'.encode("latin-1")
    if inc_line in raw_bytes:
        return raw_bytes
    eol = b"\r\n" if b"\r\n" in raw_bytes else b"\n"
    lines = raw_bytes.splitlines(keepends=True)

    # Advance past leading comments, blank lines, and contiguous top-level #include lines
    idx = 0
    in_block = False
    while idx < len(lines):
        st = lines[idx].strip()
        if in_block:
            if b"*/" in st:
                in_block = False
            idx += 1
            continue
        if st == b"" or st.startswith(b"//") or re.match(rb"^#\s*include\b", st):
            idx += 1
            continue
        if st.startswith(b"/* ADDRESS:"):
            break
        if st.startswith(b"/*"):
            if b"*/" not in st[2:]:
                in_block = True
            idx += 1
            continue
        break
    insert_bytes = inc_line + eol
    return b"".join(lines[:idx]) + insert_bytes + b"".join(lines[idx:])


def apply_byte_edits(raw_bytes: bytes, edits: list[ByteEdit]) -> bytes | None:
    """Apply non-overlapping byte edits; return None if any edits overlap inconsistently."""
    # Deduplicate identical edits (from multiple preprocessor parses seeing the same range)
    unique_map: dict[tuple[int, int], bytes] = {}
    for ed in edits:
        key = (ed.start, ed.end)
        if key in unique_map and unique_map[key] != ed.replacement:
            return None
        unique_map[key] = ed.replacement

    sorted_edits = sorted(unique_map.items(), key=lambda x: (x[0][0], x[0][1]))
    for i in range(len(sorted_edits) - 1):
        if sorted_edits[i][0][1] > sorted_edits[i + 1][0][0]:
            return None

    buf = bytearray(raw_bytes)
    for (start, end), repl in reversed(sorted_edits):
        buf[start:end] = repl
    return bytes(buf)


def wrap_long_c_lines(raw: bytes) -> bytes:
    """Break at existing whitespace outside literals; preserve macro logical lines."""
    output: list[bytes] = []
    continuation = False
    token = re.compile(rb'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|/\*.*?\*/|//[^\n]*|([ \t]+)')
    for raw_line in raw.splitlines(keepends=True):
        line = raw_line
        macro = continuation or line.lstrip().startswith(b"#")
        continuation = line.rstrip(b"\r\n").endswith(b"\\")
        indent = line[: len(line) - len(line.lstrip(b" \t"))] + b"\t"
        while not macro and len(line.rstrip(b"\r\n")) > 200:
            spaces = [m for m in token.finditer(line) if m[1] and len(indent) < m.start() <= 160]
            if not spaces:
                break
            cut = spaces[-1]
            output.append(line[: cut.start()] + b"\n")
            line = indent + line[cut.end() :]
        output.append(line)
    return b"".join(output)


def rewrite_one_file(
    path: Path,
    root: Path,
    var_records_by_target: dict[str, dict[tuple[str, str, str], str]],
    layouts: dict[str, StructLayout],
    records: dict[str, RecordSpec],
    header_declared_fns: set[str],
    protected_defs: set[tuple[str, str]],
    bound_targets: set[str] | None = None,
) -> FileRewriteResult:
    """Plan and compute the rewritten bytes for a single C source file across all its target defines."""
    rel = str(path.relative_to(root))
    orig_bytes = path.read_bytes()
    abs_str = str(path)
    raw_targets = list(needed_target_configs(orig_bytes))
    has_target_restricted = any(layouts[rid].spec.targets for rid in layouts)
    if bound_targets:
        bound_valid = [
            t
            for t in ("GOLDTL", "GOLD", "GOLDDETL", "SERVER", "SERVERDE")
            if t in bound_targets and t in TARGET_DEFINES
        ]
        if bound_valid:
            targets = [t for t in raw_targets if t in bound_targets]
            if has_target_restricted:
                for bt in bound_valid:
                    if bt not in targets:
                        targets.append(bt)
            if not targets:
                targets = [bound_valid[0]]
        else:
            targets = raw_targets
    else:
        targets = raw_targets

    # Parse all relevant target configs for this file
    asts_per_target: list[tuple[str, dict[str, Any]]] = []
    all_decl_spans_per_target: list[set[tuple[int, int]]] = []
    casts_before = 0
    have_casts_before = False

    for tname in targets:
        ast = parse_clang_ast(path, root, defines=TARGET_DEFINES[tname])
        if ast is None:
            return FileRewriteResult(
                path,
                rel,
                changed=False,
                orig_bytes=orig_bytes,
                new_bytes=orig_bytes,
                casts_before=0,
                casts_after=0,
                casts_removed=0,
                casts_added=0,
                vars_rewritten=0,
                derefs_rewritten=0,
            )
        if tname == "GOLDTL" or not have_casts_before:
            casts_before = count_casts_in_ast(ast, abs_str)
            have_casts_before = True
        asts_per_target.append((tname, ast))

        seen_decls: set[tuple[int, int]] = set()
        cur_f = ""
        for decl in ast.get("inner", []) or []:
            cur_f = track_node_file(decl, cur_f)
            if cur_f == abs_str and decl.get("kind") == "FunctionDecl":
                for n in iter_ast(decl):
                    if n.get("kind") in ("VarDecl", "ParmVarDecl"):
                        sp = node_byte_span(n)
                        if sp is not None:
                            seen_decls.add(sp)
        all_decl_spans_per_target.append(seen_decls)

    def _plan_all(
        allowed_producers: set[str] | None,
    ) -> tuple[
        list[
            dict[tuple[int, int], tuple[str, list[ByteEdit], int, int, int, list[tuple[str, int]]]]
        ],
        dict[str, list[tuple[int, int, str, str]]],
        set[str],
    ]:
        plans_list: list[
            dict[tuple[int, int], tuple[str, list[ByteEdit], int, int, int, list[tuple[str, int]]]]
        ] = []
        merged_protos: dict[str, list[tuple[int, int, str, str]]] = defaultdict(list)
        merged_unsafe: set[str] = set()
        for tname, ast_t in asts_per_target:
            vr_t = var_records_by_target.get(tname, var_records_by_target["GOLDTL"])
            vp, pp, us = plan_edits_for_single_ast(
                orig_bytes,
                abs_str,
                rel,
                ast_t,
                vr_t,
                layouts,
                records,
                header_declared_fns,
                protected_defs=protected_defs,
                upgraded_producers=allowed_producers,
                target_name=tname,
            )
            plans_list.append(vp)
            for k_fn, entries in pp.items():
                for ent in entries:
                    if ent not in merged_protos[k_fn]:
                        merged_protos[k_fn].append(ent)
            merged_unsafe.update(us)
        return plans_list, dict(merged_protos), merged_unsafe

    # Pass 1: optimistically allow all local producer prototypes, then prune unsafe ones
    per_target_plans, all_pprotos, all_unsafe = _plan_all(None)
    safe_producers = {fn for fn in all_pprotos if fn not in all_unsafe}
    if all_unsafe & set(all_pprotos.keys()):
        per_target_plans, all_pprotos, all_unsafe = _plan_all(safe_producers)
        safe_producers = {fn for fn in all_pprotos if fn not in all_unsafe}

    # Merge variable plans across all targets:
    # A declaration `dspan` is kept ONLY if for every target where `dspan` is visible,
    # it has a valid plan for the SAME rec_id, AND its combined net cast reduction > 0!
    candidate_dspans: set[tuple[int, int]] = set()
    for vp in per_target_plans:
        candidate_dspans.update(vp.keys())

    final_edits: list[ByteEdit] = []
    used_includes: set[str] = set()
    total_removed = 0
    total_added = 0
    total_vars = 0
    total_derefs = 0
    kept_dspans: set[tuple[int, int]] = set()

    for dspan in sorted(candidate_dspans):
        rec_ids: set[str] = set()
        ok_all = True
        var_edits: list[ByteEdit] = []
        v_rem = 0
        v_add = 0
        v_derefs = 0
        for t_idx, vp in enumerate(per_target_plans):
            if dspan not in all_decl_spans_per_target[t_idx]:
                continue
            if dspan not in vp:
                ok_all = False
                break
            rec_id, eds, cr, ca, dr, _pp = vp[dspan]
            rec_ids.add(rec_id)
            var_edits.extend(eds)
            v_rem = max(v_rem, cr)
            v_add = max(v_add, ca)
            v_derefs = max(v_derefs, dr)

        if not ok_all or len(rec_ids) != 1:
            continue
        view_only = any(layouts[rid].spec.access_views for rid in rec_ids)
        if v_derefs == 0 or (v_rem <= v_add and not view_only):
            continue

        if apply_byte_edits(orig_bytes, var_edits) is None:
            continue
        if apply_byte_edits(orig_bytes, [*final_edits, *var_edits]) is None:
            continue

        only_rec = next(iter(rec_ids))
        final_edits.extend(var_edits)
        used_includes.add(layouts[only_rec].spec.include)
        total_removed += v_rem
        total_added += v_add
        total_vars += 1
        total_derefs += v_derefs
        kept_dspans.add(dspan)

    # Check if any variable that wasn't kept causes a safe_producer to become unsafe
    # (e.g., a variable was skipped by v_rem <= v_add, so its call still expects the old return type)
    if safe_producers and len(kept_dspans) < len(candidate_dspans):
        # Conservative: re-plan without producer upgrades if any candidate was dropped
        per_target_plans, _, _ = _plan_all(set())
        final_edits = []
        used_includes = set()
        total_removed = 0
        total_added = 0
        total_vars = 0
        total_derefs = 0
        safe_producers = set()
        for dspan in sorted(candidate_dspans):
            rec_ids = set()
            ok_all = True
            var_edits = []
            v_rem = 0
            v_add = 0
            v_derefs = 0
            for t_idx, vp in enumerate(per_target_plans):
                if dspan not in all_decl_spans_per_target[t_idx]:
                    continue
                if dspan not in vp:
                    ok_all = False
                    break
                rec_id, eds, cr, ca, dr, _pp = vp[dspan]
                rec_ids.add(rec_id)
                var_edits.extend(eds)
                v_rem = max(v_rem, cr)
                v_add = max(v_add, ca)
                v_derefs = max(v_derefs, dr)
            view_only = any(layouts[rid].spec.access_views for rid in rec_ids)
            if (
                not ok_all
                or len(rec_ids) != 1
                or v_derefs == 0
                or (v_rem <= v_add and not view_only)
            ):
                continue
            if apply_byte_edits(orig_bytes, [*final_edits, *var_edits]) is None:
                continue
            only_rec = next(iter(rec_ids))
            final_edits.extend(var_edits)
            used_includes.add(layouts[only_rec].spec.include)
            total_removed += v_rem
            total_added += v_add
            total_vars += 1
            total_derefs += v_derefs
    elif safe_producers and final_edits:
        # Apply prototype return-type upgrades for safe local producer prototypes
        for pf in sorted(safe_producers):
            for ret_start, ret_end, _old_ret, pf_rec in all_pprotos[pf]:
                if pf_rec in layouts:
                    rep = f"{layouts[pf_rec].spec.struct_name}*".encode("latin-1")
                    ed = ByteEdit(ret_start, ret_end, rep)
                    if apply_byte_edits(orig_bytes, [*final_edits, ed]) is not None:
                        final_edits.append(ed)
                        used_includes.add(layouts[pf_rec].spec.include)

    if not final_edits:
        wrapped = wrap_long_c_lines(orig_bytes)
        return FileRewriteResult(
            path,
            rel,
            wrapped != orig_bytes,
            wrapped,
            orig_bytes,
            casts_before,
            casts_before,
            0,
            0,
            0,
            0,
        )

    rewritten = apply_byte_edits(orig_bytes, final_edits)
    if rewritten is None or rewritten == orig_bytes:
        return FileRewriteResult(
            path,
            rel,
            changed=False,
            orig_bytes=orig_bytes,
            new_bytes=orig_bytes,
            casts_before=casts_before,
            casts_after=casts_before,
            casts_removed=0,
            casts_added=0,
            vars_rewritten=0,
            derefs_rewritten=0,
        )

    for inc in sorted(used_includes):
        rewritten = insert_include_bytes(rewritten, inc)
    rewritten = wrap_long_c_lines(rewritten)

    casts_after = max(0, casts_before - total_removed + total_added)
    return FileRewriteResult(
        path=path,
        rel_path=rel,
        changed=(rewritten != orig_bytes),
        new_bytes=rewritten,
        orig_bytes=orig_bytes,
        casts_before=casts_before,
        casts_after=casts_after,
        casts_removed=total_removed,
        casts_added=total_added,
        vars_rewritten=total_vars,
        derefs_rewritten=total_derefs,
    )


def rewrite_worker(
    args: tuple[
        Path,
        Path,
        dict[str, dict[tuple[str, str, str], str]],
        dict[str, StructLayout],
        dict[str, RecordSpec],
        set[str],
        set[tuple[str, str]],
        set[str] | None,
    ],
) -> FileRewriteResult:
    return rewrite_one_file(*args)


def load_baselines(baseline_dir: Path) -> dict[str, dict[str, list[dict[str, Any]]]]:
    """Load lead baseline JSONs keyed by target -> rel_source_path -> list of row dicts."""
    out: dict[str, dict[str, list[dict[str, Any]]]] = {}
    if not baseline_dir.is_dir():
        return out
    for p in sorted(baseline_dir.glob("base-*.json")):
        data = json.loads(p.read_text(encoding="utf-8"))
        tgt = str(data.get("target", ""))
        if not tgt:
            continue
        by_src: dict[str, list[dict[str, Any]]] = defaultdict(list)
        for row in data.get("results", []):
            src = str(row.get("source") or "")
            if not src and row.get("filepath"):
                src = "src/" + str(row["filepath"])
            if src:
                by_src[src].append(row)
        out[tgt] = dict(by_src)
    return out


def parse_rebrew_test_targets(stdout: str) -> dict[str, list[GateRowVerdict]] | None:
    """Parse ``rebrew test FILE --source-targets --no-promote --json`` stdout."""
    idx = stdout.find("{")
    if idx < 0:
        return None
    try:
        obj = json.loads(stdout[idx:])
    except json.JSONDecodeError:
        return None
    targets = obj.get("targets")
    if not isinstance(targets, dict):
        return None
    parsed: dict[str, list[GateRowVerdict]] = {}
    for tgt, outcome in targets.items():
        if not isinstance(outcome, dict) or "skipped" in outcome:
            continue
        # A failed target keeps its rows under "result", beside "error".
        nested = outcome.get("result")
        has_rows = isinstance(nested, dict) and ("results" in nested or "status" in nested)
        val: dict[str, Any] = nested if has_rows else outcome
        rows_raw: list[dict[str, Any]]
        if "results" in val and isinstance(val["results"], list):
            rows_raw = val["results"]
        else:
            rows_raw = [val]
        verdicts: list[GateRowVerdict] = []
        for r in rows_raw:
            va_raw = r.get("va")
            va_int = int(str(va_raw), 0) if va_raw is not None else 0
            verdicts.append(
                GateRowVerdict(
                    va=va_int,
                    status=str(r.get("status") or r.get("error") or "ERROR"),
                    obj_size=r.get("obj_size"),
                    match_count=r.get("match_count"),
                    reloc_count=r.get("reloc_count"),
                    mismatches=r.get("mismatches"),
                )
            )
        verdicts.sort(key=lambda v: v.va)
        parsed[tgt] = verdicts
    return parsed


def _has_transient_exit_error(parsed: dict[str, list[GateRowVerdict]] | None) -> bool:
    if parsed is None:
        return True
    for rows in parsed.values():
        for r in rows:
            if "target command exited with code" in r.status:
                return True
    return False


def run_rebrew_test(root: Path, rel_path: str) -> dict[str, list[GateRowVerdict]] | None:
    rebrew_bin = root / ".venv/bin/rebrew"
    parsed: dict[str, list[GateRowVerdict]] | None = None
    for attempt in range(2):
        proc = subprocess.run(
            [str(rebrew_bin), "test", rel_path, "--source-targets", "--no-promote", "--json"],
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
        )
        parsed = parse_rebrew_test_targets(proc.stdout)
        if attempt == 0 and _has_transient_exit_error(parsed):
            continue
        break
    return parsed


def baseline_covers_file_exact_or_reloc(
    baselines: dict[str, dict[str, list[dict[str, Any]]]],
    rel_path: str,
) -> dict[str, list[GateRowVerdict]] | None:
    """Return baseline verdicts if every target row for ``rel_path`` is EXACT/RELOC (mismatches == [])."""
    if not baselines:
        return None
    found: dict[str, list[GateRowVerdict]] = {}
    for tgt, by_src in baselines.items():
        rows = by_src.get(rel_path)
        if not rows:
            continue
        verdicts: list[GateRowVerdict] = []
        for r in rows:
            st = str(r.get("status", ""))
            if st not in ("EXACT", "RELOC"):
                return None
            va_raw = r.get("va")
            va_int = int(str(va_raw), 0) if va_raw is not None else 0
            verdicts.append(
                GateRowVerdict(
                    va=va_int,
                    status=st,
                    obj_size=r.get("obj_size"),
                    match_count=r.get("match_count"),
                    reloc_count=r.get("reloc_count"),
                    mismatches=[],
                )
            )
        verdicts.sort(key=lambda v: v.va)
        found[tgt] = verdicts
    return found or None


def verdicts_identical(
    before: dict[str, list[GateRowVerdict]],
    after: dict[str, list[GateRowVerdict]],
) -> bool:
    if not before or set(before.keys()) != set(after.keys()):
        return False
    if any(r.status == "COMPILE_ERROR" for rows in before.values() for r in rows):
        return False  # nothing was measured
    for tgt, b_rows in before.items():
        a_rows = after[tgt]
        if len(b_rows) != len(a_rows):
            return False
        for br, ar in zip(b_rows, a_rows, strict=True):
            if (
                br.va != ar.va
                or br.status != ar.status
                or br.obj_size != ar.obj_size
                or br.match_count != ar.match_count
                or br.reloc_count != ar.reloc_count
                or (br.mismatches or []) != (ar.mismatches or [])
            ):
                return False
    return True


def format_gate_evidence(verdicts: dict[str, list[GateRowVerdict]] | None) -> str:
    if not verdicts:
        return "ERROR"
    parts: list[str] = []
    for tgt in sorted(verdicts):
        short_t = tgt.replace("Europa1400", "").replace(".exe", "").replace(".dll", "")
        row_strs = [f"{r.status} {r.obj_size} {r.match_count}" for r in verdicts[tgt]]
        parts.append(f"{short_t}: {', '.join(row_strs)}")
    return "; ".join(parts)


def collect_c_files(paths: list[Path], root: Path) -> list[Path]:
    files: list[Path] = []
    targets = paths or [root / "src"]
    for p in targets:
        resolved = p if p.is_absolute() else (root / p)
        if not resolved.exists():
            resolved = Path.cwd() / p
        if resolved.is_dir():
            files.extend(sorted(resolved.rglob("*.c")))
        elif resolved.is_file() and resolved.suffix == ".c":
            files.append(resolved.resolve())
    # Deduplicate preserving order
    seen: set[Path] = set()
    uniq: list[Path] = []
    for f in files:
        rf = f.resolve()
        if rf not in seen:
            seen.add(rf)
            uniq.append(rf)
    return uniq


def run_tool(
    paths: list[Path],
    apply: bool = False,
    record_ids: list[str] | None = None,
    config_path: Path | None = None,
    scan_root: Path | None = None,
    gate: bool = False,
    baseline_dir: Path | None = None,
    log_path: Path | None = None,
    jobs: int = 8,
    print_seeds: bool = False,
) -> int:
    """Run the main programmatic entry point for scripts/type_records.py."""
    script_dir = Path(__file__).resolve().parent
    start_for_root = paths[0] if paths else Path.cwd()
    try:
        root = find_project_root(start_for_root)
    except FileNotFoundError:
        root = find_project_root(script_dir)

    cfg_file = config_path if config_path is not None else (script_dir / "records.toml")
    try:
        default_records, records = load_records_config(cfg_file)
    except (ValueError, KeyError) as exc:
        print(f"ERROR: invalid records config {cfg_file}: {exc}", file=sys.stderr)
        return 2
    selected = record_ids or default_records
    for rid in selected:
        if rid not in records:
            print(f"ERROR: unknown record id '{rid}' in {cfg_file}", file=sys.stderr)
            return 2
    active_set = set(selected)

    target_files = collect_c_files(paths, root)
    if not target_files:
        print("No C files found.")
        return 0

    # Determine files to scan for propagation + layout discovery
    scan_files = collect_c_files([scan_root], root) if scan_root is not None else target_files

    header_declared_fns = find_header_declared_functions(root)
    protected_defs = find_provenance_protected_definitions(root)
    file_bound_targets = find_file_bound_targets(root)

    # Phase 1 & 2: Summarize and run fixed-point propagation per target layout family
    def _run_propagation_for(
        tname: str, t_recs: dict[str, RecordSpec]
    ) -> tuple[
        list[FunctionSummary], dict[tuple[str, str, str], str], dict[str, set[tuple[str, int]]]
    ]:
        w_args = [(f, root, t_recs, tname) for f in scan_files]
        sums: list[FunctionSummary] = []
        if jobs > 1 and len(w_args) > 4:
            with ProcessPoolExecutor(max_workers=jobs) as pex:
                for _rel, fns in pex.map(summarize_file_worker, w_args):
                    sums.extend(fns)
        else:
            for wa in w_args:
                _rel, fns = summarize_file_worker(wa)
                sums.extend(fns)
        vr, dp = run_fixed_point_propagation(sums, t_recs, header_declared_fns)
        return sums, vr, dp

    tl_records = {
        rid: spec for rid, spec in records.items() if not spec.targets or "GOLDTL" in spec.targets
    }
    all_summaries, var_records_tl, discovered_params = _run_propagation_for("GOLDTL", tl_records)
    var_records_by_target: dict[str, dict[tuple[str, str, str], str]] = {"GOLDTL": var_records_tl}

    need_gold_prop = any(
        records[rid].targets
        and "GOLD" in records[rid].targets
        and "GOLDTL" not in records[rid].targets
        for rid in selected
    )
    gold_summaries: list[FunctionSummary] = []
    if need_gold_prop:
        gold_records = {
            rid: spec for rid, spec in records.items() if not spec.targets or "GOLD" in spec.targets
        }
        gold_summaries, var_records_gold, discovered_gold = _run_propagation_for(
            "GOLD", gold_records
        )
        var_records_by_target["GOLD"] = var_records_gold
        for rid, pset in discovered_gold.items():
            if rid not in discovered_params or not discovered_params[rid]:
                discovered_params[rid] = pset

    if print_seeds:
        for rid in selected:
            ps = sorted(discovered_params.get(rid, set()))
            print(f"# Discovered seed_params for {rid} ({len(ps)}):")
            for fn_name, pidx in ps:
                print(f'    "{fn_name}:{pidx}",')

    # Phase 3: Layout collection + packed struct header synthesis
    tl_active = {rid for rid in active_set if rid in tl_records}
    collected = collect_record_accesses(all_summaries, var_records_tl, tl_active, records)
    if need_gold_prop:
        gold_only_active = active_set - tl_active
        if gold_only_active:
            collected_gold = collect_record_accesses(
                gold_summaries, var_records_by_target["GOLD"], gold_only_active, records
            )
            collected.update(collected_gold)
    layouts: dict[str, StructLayout] = {}
    headers_changed = 0
    for rid in selected:
        spec = records[rid]
        hpath = root / spec.header
        t_defs = (
            TARGET_DEFINES[spec.targets[0]]
            if spec.targets and spec.targets[0] in TARGET_DEFINES
            else TARGET_DEFINES["GOLDTL"]
        )
        if spec.existing_header:
            amap = harvest_existing_struct_access_map(hpath, spec.struct_name, root, defines=t_defs)
            layouts[rid] = StructLayout(
                spec=spec,
                header_text="",
                access_map=amap,
                untyped_conflicts=[],
            )
            continue
        merged_accesses: dict[int, set[str]] = defaultdict(set)
        access_weights: dict[tuple[int, str], int] = {}
        # Merge existing generated header accesses first with dominant weight for monotonic stability
        existing: dict[int, set[str]] = {}
        locked_scalar_spans: list[tuple[int, int]] = []
        if hpath.is_file():
            existing = harvest_accesses_from_existing_header(
                hpath, spec.struct_name, root, defines=t_defs, byte_span_names=spec.byte_span_names
            )
            # Identify single-type scalar fields so expanding the header never turns a scalar into a union
            for off, tset in existing.items():
                merged_accesses[off].update(tset)
                for tp in tset:
                    access_weights[(off, tp)] = 10_000_000
                if len(tset) == 1:
                    only_t = next(iter(tset))
                    sz = PORTABLE_TYPES[only_t][0]
                    has_interior = any(ioff in existing for ioff in range(off + 1, off + sz))
                    if not has_interior:
                        locked_scalar_spans.append((off, off + sz))
        for off, tcounts in collected[rid].items():
            for tp, cnt in tcounts.items():
                sz = PORTABLE_TYPES[tp][0]
                if tp not in existing.get(off, set()) and any(
                    ls < off + sz and off < le for ls, le in locked_scalar_spans
                ):
                    continue
                merged_accesses[off].add(tp)
                access_weights[(off, tp)] = access_weights.get((off, tp), 0) + cnt

        names = harvest_field_names(spec, root)
        layout = build_struct_layout(spec, merged_accesses, names, access_weights=access_weights)
        layouts[rid] = layout

        has_new_accepted_access = any(
            tp not in existing.get(off, set()) for (off, tp) in layout.access_map
        )
        existing_text = hpath.read_text(encoding="latin-1") if hpath.is_file() else ""
        names_changed = (
            bool(spec.field_names or spec.byte_span_names)
            and existing_text.split() != layout.header_text.split()
        )
        if (
            not hpath.is_file() or has_new_accepted_access or names_changed
        ) and existing_text != layout.header_text:
            headers_changed += 1
            action = "WRITE" if apply else "WOULD WRITE"
            print(
                f"[{action} HEADER] {spec.header} "
                f"({len(layout.access_map)} typed views, {len(layout.untyped_conflicts)} conflicts)"
            )
            for c in layout.untyped_conflicts:
                print(f"  conflict: {c}")
            if apply:
                hpath.parent.mkdir(parents=True, exist_ok=True)
                hpath.write_text(layout.header_text, encoding="latin-1", newline="\n")

    # Phase 4: Plan AST-exact rewrites for target files
    rw_args = [
        (
            f,
            root,
            var_records_by_target,
            layouts,
            records,
            header_declared_fns,
            protected_defs,
            file_bound_targets.get(str(f.relative_to(root))),
        )
        for f in target_files
    ]
    results: list[FileRewriteResult] = []
    if jobs > 1 and len(rw_args) > 4:
        with ProcessPoolExecutor(max_workers=jobs) as ex:
            results = list(ex.map(rewrite_worker, rw_args))
    else:
        for rwa in rw_args:
            results = [*results, rewrite_worker(rwa)]

    changed_results = [r for r in results if r.changed]
    total_removed = sum(r.casts_removed for r in changed_results)
    total_added = sum(r.casts_added for r in changed_results)
    total_vars = sum(r.vars_rewritten for r in changed_results)
    total_derefs = sum(r.derefs_rewritten for r in changed_results)

    if not apply:
        for r in changed_results:
            print(
                f"[WOULD REWRITE] {r.rel_path}: vars={r.vars_rewritten} "
                f"derefs={r.derefs_rewritten} casts={r.casts_before}->{r.casts_after} "
                f"(-{r.casts_removed}/+{r.casts_added})"
            )
        print(
            f"Dry run complete: {headers_changed} header(s), "
            f"{len(changed_results)}/{len(target_files)} file(s) would change, "
            f"{total_vars} var(s), {total_derefs} deref(s), "
            f"net casts -{total_removed - total_added} (-{total_removed}/+{total_added})."
        )
        return 0

    # Apply mode
    baselines = load_baselines(baseline_dir) if (gate and baseline_dir) else {}
    kept_count = 0
    reverted_count = 0
    kept_net_casts = 0
    partial_files = 0

    def recover_view_groups(
        item: FileRewriteResult, before: dict[str, list[GateRowVerdict]]
    ) -> tuple[int, int]:
        """Recover view groups: a rejected TU may still admit independent views."""
        kept_groups = 0
        net_casts = 0
        ids = sorted(
            {
                rid
                for variables in var_records_by_target.values()
                for (file_rel, _fn, _var), rid in variables.items()
                if file_rel == item.rel_path and rid in layouts and layouts[rid].spec.access_views
            }
        )
        for rid in ids:
            partial = rewrite_one_file(
                item.path,
                root,
                var_records_by_target,
                {rid: layouts[rid]},
                records,
                header_declared_fns,
                protected_defs,
                file_bound_targets.get(item.rel_path),
            )
            if not partial.changed:
                continue
            item.path.write_bytes(partial.new_bytes)
            after = run_rebrew_test(root, item.rel_path)
            keep = after is not None and verdicts_identical(before, after)
            if keep:
                kept_groups += 1
                net_casts += partial.casts_removed - partial.casts_added
            else:
                item.path.write_bytes(partial.orig_bytes)
            status = "kept" if keep else "reverted"
            change = f"record={rid}; {partial.casts_before} -> {partial.casts_after}; {partial.derefs_rewritten} field accesses"
            evidence = format_gate_evidence(after)
            print(f"[{status.upper()} GROUP] {item.rel_path}: {change} | {evidence}", flush=True)
            if log_path is not None:
                with log_path.open("a", encoding="utf-8") as stream:
                    stream.write(f"{item.rel_path}\t{status}\t{change}\t{evidence}\n")
        return kept_groups, net_casts

    if not gate:
        for r in changed_results:
            r.path.write_bytes(r.new_bytes)
            kept_count += 1
            kept_net_casts += r.casts_removed - r.casts_added
            print(
                f"[REWRITTEN] {r.rel_path}: vars={r.vars_rewritten} "
                f"derefs={r.derefs_rewritten} casts={r.casts_before}->{r.casts_after}"
            )
    else:
        # Phase 5a: Collect "before" verdicts (from baselines when all EXACT/RELOC, else live test)
        before_map: dict[str, dict[str, list[GateRowVerdict]] | None] = {}
        need_live_before: list[FileRewriteResult] = []
        for r in changed_results:
            base_v = baseline_covers_file_exact_or_reloc(baselines, r.rel_path)
            if base_v is not None:
                before_map[r.rel_path] = base_v
            else:
                need_live_before.append(r)

        if need_live_before:
            print(
                f"Measuring live 'before' baseline on {len(need_live_before)} non-EXACT/RELOC file(s)..."
            )
            if jobs > 1 and len(need_live_before) > 1:
                with ThreadPoolExecutor(max_workers=jobs) as tex:
                    live_before = list(
                        tex.map(lambda item: run_rebrew_test(root, item.rel_path), need_live_before)
                    )
            else:
                live_before = [run_rebrew_test(root, item.rel_path) for item in need_live_before]
            for item, bv in zip(need_live_before, live_before, strict=True):
                before_map[item.rel_path] = bv

        # Phase 5b: Write all candidate rewrites and run "after" gate in parallel
        for r in changed_results:
            r.path.write_bytes(r.new_bytes)

        print(
            f"Gating {len(changed_results)} rewritten file(s) across all targets (jobs={jobs})..."
        )
        if jobs > 1 and len(changed_results) > 1:
            with ThreadPoolExecutor(max_workers=jobs) as tex2:
                after_list = list(
                    tex2.map(lambda item: run_rebrew_test(root, item.rel_path), changed_results)
                )
        else:
            after_list = [run_rebrew_test(root, item.rel_path) for item in changed_results]

        # Phase 5c: Compare verdicts, revert failures to original bytes, and log deterministically
        for r, after in zip(changed_results, after_list, strict=True):
            before = before_map.get(r.rel_path)
            ok = before is not None and after is not None and verdicts_identical(before, after)
            status_word = "kept" if ok else "reverted"
            if ok:
                kept_count += 1
                kept_net_casts += r.casts_removed - r.casts_added
            else:
                r.path.write_bytes(r.orig_bytes)
                reverted_count += 1

            evidence = format_gate_evidence(after)
            change_desc = (
                f"{r.casts_before} -> {r.casts_after} "
                f"(-{r.casts_removed}/+{r.casts_added}, {r.vars_rewritten} vars)"
            )
            print(f"[{status_word.upper()}] {r.rel_path}: {change_desc} | {evidence}", flush=True)
            if log_path is not None:
                log_path.parent.mkdir(parents=True, exist_ok=True)
                with log_path.open("a", encoding="utf-8") as lf:
                    lf.write(f"{r.rel_path}\t{status_word}\t{change_desc}\t{evidence}\n")

            if not ok and before:
                groups, net = recover_view_groups(r, before)
                if groups:
                    partial_files += 1
                    kept_count += 1
                    reverted_count -= 1
                    kept_net_casts += net

    sha = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()[:12]
    print(
        f"Apply complete (tool sha256={sha}): {headers_changed} header(s), "
        f"kept={kept_count}, reverted={reverted_count}, partial_files={partial_files}, "
        f"net casts removed={kept_net_casts}."
    )
    return 0


def build_arg_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        description="Type raw pointer-cast record accesses into packed C89 structs via clang AST."
    )
    p.add_argument(
        "paths",
        nargs="*",
        type=Path,
        help="C files or directories to rewrite (defaults to src/).",
    )
    p.add_argument(
        "--apply",
        action="store_true",
        help="Write generated headers and rewritten C files (default is dry-run).",
    )
    p.add_argument(
        "--messages",
        action="store_true",
        help="Then recover type-selected stack packets via type_messages.run_tool with the same gate.",
    )
    p.add_argument(
        "--record",
        action="append",
        dest="records",
        help="Record ID(s) from records.toml to apply (repeatable; defaults to settings.default_records).",
    )
    p.add_argument(
        "--config",
        type=Path,
        default=None,
        help="Path to records.toml (defaults to scripts/records.toml).",
    )
    p.add_argument(
        "--scan-root",
        type=Path,
        default=None,
        help="Directory to scan for interprocedural propagation and layout discovery (defaults to PATHS).",
    )
    p.add_argument(
        "--gate",
        action="store_true",
        help="Gate every rewritten file with rebrew test --source-targets --no-promote --json and revert failures.",
    )
    p.add_argument(
        "--baseline-dir",
        type=Path,
        default=None,
        help="Directory containing base-<target>.json baselines to skip re-measuring EXACT/RELOC files.",
    )
    p.add_argument(
        "--log",
        type=Path,
        default=None,
        help="Append per-file gate log TSV rows to this path.",
    )
    p.add_argument(
        "--jobs",
        type=int,
        default=8,
        help="Parallel worker count for clang AST analysis (default: 8).",
    )
    p.add_argument(
        "--print-seeds",
        action="store_true",
        help="Print discovered interprocedural seed_params for records.toml.",
    )
    return p


def main(argv: list[str] | None = None) -> int:
    args = build_arg_parser().parse_args(argv)
    result = run_tool(
        paths=args.paths,
        apply=args.apply,
        record_ids=args.records,
        config_path=args.config,
        scan_root=args.scan_root,
        gate=args.gate,
        baseline_dir=args.baseline_dir,
        log_path=args.log,
        jobs=args.jobs,
        print_seeds=args.print_seeds,
    )
    if result == 0 and args.messages:
        from type_messages import run_tool as run_messages

        return run_messages(args.paths, args.apply, args.gate, args.log, args.jobs)
    return result


if __name__ == "__main__":
    raise SystemExit(main())

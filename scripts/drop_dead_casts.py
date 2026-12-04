"""Delete dead C casts using Clang's AST across all configured targets.

Usage:
    uv run --frozen python scripts/drop_dead_casts.py [--apply | --check] [-j N] [PATHS...]

A cast is dead only if, in every target configuration from ``rebrew-project.toml``
that compiles its source range, its source range and its operand's start are plain
locations in the file (not inside a macro expansion), and it is either:
- same-type: the operand already has the target type (preserving pointee const/volatile), or
- implicit-would: an assignment (=), variable initializer, return statement, or
  prototyped function call argument converts to the exact target type implicitly via
  an arithmetic conversion or a safe object-pointer conversion to/from ``void *``.

When a dead cast sits inside ``*(T *) (p + K)`` where ``p`` is a plain identifier
and ``K`` is a plain integer literal, the dereference is simplified to ``p[K]``.
``*(T *) p`` becomes ``*p``.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shlex
import subprocess
import sys
import tomllib
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
from typing import Any

CLANG_BIN = "/usr/bin/clang"
MAX_PASSES = 8

ARITH_RE = re.compile(
    r"^(?:unsigned |signed )?(?:char|short|int|long|long long|__int64|float|double|long double)$"
)
FN_PTR_RE = re.compile(r"\(\s*\*[^)]*\)\s*\(")
PLAIN_IDENT_RE = re.compile(rb"^[A-Za-z_][A-Za-z0-9_]*$")
CALLCONV_RE = re.compile(
    r"\s*__attribute__\(\((?:cdecl|stdcall|fastcall|thiscall|vectorcall)\)\)"
    r"|\b(?:__cdecl|__stdcall|__fastcall|__thiscall)\b"
)
RESTRICT_RE = re.compile(r"\b(?:__restrict__|__restrict|restrict)\b")
TOKEN_HAZARD_PAIRS: frozenset[tuple[str, str]] = frozenset(
    {
        ("-", "-"),
        ("+", "+"),
        ("/", "*"),
        ("/", "/"),
        ("-", ">"),
        ("<", "<"),
        (">", ">"),
        ("=", "="),
        ("!", "="),
        ("&", "&"),
        ("|", "|"),
        ("*", "="),
        ("/", "="),
        ("+", "="),
        ("-", "="),
        ("%", "="),
        ("^", "="),
        ("&", "="),
        ("|", "="),
    }
)


@dataclass(frozen=True)
class TargetConfig:
    """Clang flags for one target configuration from rebrew-project.toml."""

    name: str
    module: str
    clang_flags: tuple[str, ...]


@dataclass(frozen=True)
class PlainLoc:
    """A non-macro, in-file byte source location."""

    offset: int
    tok_len: int
    line: int
    col: int


@dataclass(frozen=True)
class Edit:
    """A single byte-range replacement in a source file."""

    start: int
    end: int
    replacement: bytes
    cast_key: tuple[int, int]
    kind: str
    line: int
    col: int


@dataclass(frozen=True)
class CastObs:
    """Observed CStyleCastExpr in one target configuration."""

    anchor_offset: int | None  # plain begin offset in file if plain, else None
    blocked_offsets: tuple[int, ...]  # any in-file begin offsets when not plain
    key: tuple[int, int] | None  # (begin_offset, end_offset) if both plain, else None
    is_plain: bool
    dead_kind: str | None  # "same-type", "implicit-would", or None
    edit: Edit | None
    target_type: str
    source_type: str
    cast_kind: str
    line: int
    col: int


@dataclass
class LocationState:
    """Tracks Clang JSONNodeDumper's stateful filename and line compression."""

    file: str | None = None
    line: int = 1


@dataclass(frozen=True)
class FileReport:
    """Outcome of analyzing (and optionally rewriting) one C file."""

    path: Path
    total_casts_before: int
    total_casts_after: int
    edits: tuple[Edit, ...]
    changed: bool
    error: str | None = None


def find_project_root(start: Path | None = None) -> Path:
    """Walk upward to locate rebrew-project.toml."""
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


def load_target_configs(root: Path) -> tuple[TargetConfig, ...]:
    """Read target defines and base_cflags from rebrew-project.toml."""
    toml_path = root / "rebrew-project.toml"
    data = tomllib.loads(toml_path.read_text(encoding="utf-8"))
    comp = data.get("compiler", {})
    default_includes = str(comp.get("includes", ""))
    default_base_cflags = str(comp.get("base_cflags", ""))
    shared_dir = str(data.get("project", {}).get("shared_dir", "src"))

    configs: list[TargetConfig] = []
    targets = data.get("targets", {})
    for target_name, tcfg in targets.items():
        module = str(tcfg.get("module", target_name))
        tcomp = tcfg.get("compiler", {})
        base_cflags = str(tcomp.get("base_cflags", default_base_cflags))
        includes_dir = str(tcomp.get("includes", default_includes))
        reversed_dir = str(tcfg.get("reversed_dir", shared_dir))

        flags: list[str] = [
            "-fsyntax-only",
            "-Xclang",
            "-ast-dump=json",
            "--target=i686-pc-windows-msvc",
            "-fms-extensions",
            "-fms-compatibility",
            "-std=c89",
            "-w",
        ]
        inc_dirs: list[Path] = []
        if includes_dir:
            inc_path = root / includes_dir
            inc_dirs.append(inc_path)
            flags.append(f"-I{inc_path}")

        tokens = shlex.split(base_cflags)
        i = 0
        while i < len(tokens):
            tok = tokens[i]
            if tok == "/D" and i + 1 < len(tokens):
                flags.append(f"-D{tokens[i + 1]}")
                i += 2
            elif tok.startswith("/D") and len(tok) > 2:
                flags.append(f"-D{tok[2:]}")
                i += 1
            elif tok == "/I" and i + 1 < len(tokens):
                inc_path = root / tokens[i + 1]
                inc_dirs.append(inc_path)
                flags.append(f"-I{inc_path}")
                i += 2
            elif tok.startswith("/I") and len(tok) > 2:
                inc_path = root / tok[2:]
                inc_dirs.append(inc_path)
                flags.append(f"-I{inc_path}")
                i += 1
            elif tok == "/FI" and i + 1 < len(tokens):
                fi_name = tokens[i + 1]
                fi_path = _resolve_forced_include(root, inc_dirs, fi_name)
                flags.extend(["-include", str(fi_path)])
                i += 2
            elif tok.startswith("/FI") and len(tok) > 2:
                fi_name = tok[3:]
                fi_path = _resolve_forced_include(root, inc_dirs, fi_name)
                flags.extend(["-include", str(fi_path)])
                i += 1
            else:
                i += 1

        if reversed_dir:
            rev_path = root / reversed_dir
            if rev_path not in inc_dirs:
                flags.append(f"-I{rev_path}")

        for define in tcfg.get("defines", []):
            flags.append(f"-D{define}")

        configs.append(TargetConfig(name=target_name, module=module, clang_flags=tuple(flags)))
    return tuple(configs)


def _resolve_forced_include(root: Path, inc_dirs: list[Path], name: str) -> Path:
    for d in inc_dirs:
        candidate = d / name
        if candidate.exists():
            return candidate
    return root / name


def normalize_type(raw_type: str) -> str:
    """Canonicalize a Clang qualType string while preserving pointee const/volatile."""
    t = CALLCONV_RE.sub("", raw_type)
    t = RESTRICT_RE.sub("", t)
    t = re.sub(r"\s+", " ", t).strip()
    if not t or "<dependent" in t or "error-type" in t:
        return ""
    # Normalize spacing around '*'
    t = re.sub(r"\s*\*\s*", " *", t)
    t = re.sub(r"\* \*", "**", t)
    # Strip ONLY top-level qualifiers (either trailing after last '*', or leading on non-pointer).
    if "*" in t:
        if not FN_PTR_RE.search(t):
            t = re.sub(r"(\*+)(?:\s*(?:const|volatile))+\s*$", r"\1", t)
    elif "[" not in t:
        t = re.sub(r"^(?:(?:const|volatile)\s+)+", "", t)
        t = re.sub(r"(?:\s+(?:const|volatile))+$", "", t)
    return re.sub(r"\s+", " ", t).strip()


def node_type(node: dict[str, Any]) -> str:
    """Return the normalized canonical type of an AST node."""
    t = node.get("type")
    if not isinstance(t, dict):
        return ""
    raw = str(t.get("desugaredQualType") or t.get("qualType") or "")
    return normalize_type(raw)


def is_fn_pointer_type(t: str) -> bool:
    return bool(FN_PTR_RE.search(t))


def is_object_pointer_type(t: str) -> bool:
    return t.endswith("*") and not is_fn_pointer_type(t)


def pointer_pointee_quals(t: str) -> tuple[str, frozenset[str]]:
    """Split an object pointer type into (unqualified pointee base, pointee qualifiers)."""
    assert t.endswith("*")
    # Peel the single outermost '*'
    inner = t[:-1].strip()
    if inner.endswith("*"):
        # Pointer to pointer (e.g. "char **"): top-level qualifiers on the immediate pointee
        quals: set[str] = set()
        while True:
            if inner.endswith(" const"):
                quals.add("const")
                inner = inner[:-6].strip()
            elif inner.endswith(" volatile"):
                quals.add("volatile")
                inner = inner[:-9].strip()
            else:
                break
        return inner, frozenset(quals)
    quals = set()
    tokens = inner.split()
    kept: list[str] = []
    for tok in tokens:
        if tok in ("const", "volatile"):
            quals.add(tok)
        else:
            kept.append(tok)
    return " ".join(kept), frozenset(quals)


def is_implicitly_convertible(src: str, dst: str) -> bool:
    """True if C89 converts src to dst implicitly via arithmetic or safe void* conversion."""
    if not src or not dst:
        return False
    if ARITH_RE.match(src) and ARITH_RE.match(dst):
        return True
    if is_object_pointer_type(src) and is_object_pointer_type(dst):
        src_base, src_quals = pointer_pointee_quals(src)
        dst_base, dst_quals = pointer_pointee_quals(dst)
        if not src_quals.issubset(dst_quals):
            return False
        return "void" in (src_base, dst_base)
    return False


def _split_top_level_commas(text: str) -> list[str]:
    parts: list[str] = []
    depth = 0
    start = 0
    for idx, ch in enumerate(text):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == "," and depth == 0:
            parts.append(text[start:idx].strip())
            start = idx + 1
    tail = text[start:].strip()
    if tail:
        parts.append(tail)
    return parts


def _extract_top_level_param_span(fn_type: str) -> tuple[int, int] | None:
    """Find the (open_idx, close_idx) of the outermost function parameter list."""
    cleaned = CALLCONV_RE.sub("", fn_type).strip()
    if not cleaned.endswith(")"):
        return None
    depth = 0
    for idx in range(len(cleaned) - 1, -1, -1):
        ch = cleaned[idx]
        if ch == ")":
            depth += 1
        elif ch == "(":
            depth -= 1
            if depth == 0:
                return idx, len(cleaned) - 1
    return None


def function_return_type(fn_node: dict[str, Any]) -> str | None:
    """Extract normalized return type from a FunctionDecl node."""
    t = fn_node.get("type")
    if not isinstance(t, dict):
        return None
    raw = str(t.get("desugaredQualType") or t.get("qualType") or "")
    cleaned = CALLCONV_RE.sub("", raw).strip()
    span = _extract_top_level_param_span(cleaned)
    if span is None:
        return None
    ret_part = cleaned[: span[0]].strip()
    if "(" in ret_part or ")" in ret_part:
        return None
    ret = normalize_type(ret_part)
    if not ret or ret == "void":
        return None
    return ret


def prototyped_param_types(callee_node: dict[str, Any]) -> list[str] | None:
    """Return fixed parameter types of a prototyped callee, or None if unprototyped."""
    t = callee_node.get("type")
    if not isinstance(t, dict):
        return None
    raw = str(t.get("desugaredQualType") or t.get("qualType") or "")
    cleaned = CALLCONV_RE.sub("", raw).strip()
    span = _extract_top_level_param_span(cleaned)
    if span is None:
        return None
    # Reject function-returning-function-pointer ambiguity
    prefix = cleaned[: span[0]].strip()
    # Allow either `R (A, B)` or `R (*)(A, B)`
    if "(" in prefix and not re.search(r"\(\s*\*[^)]*\)\s*$", prefix):
        return None
    param_body = cleaned[span[0] + 1 : span[1]].strip()
    if param_body == "":
        # C89 unprototyped `int f()`
        return None
    if param_body == "void":
        return []
    raw_params = _split_top_level_commas(param_body)
    fixed: list[str] = []
    for p in raw_params:
        if p == "...":
            break
        fixed.append(normalize_type(p))
    return fixed


def _advance_loc_obj(
    loc_obj: dict[str, Any], state: LocationState, target_file: str
) -> tuple[PlainLoc | None, tuple[int, ...]]:
    """Update LocationState and return (PlainLoc if non-macro in target_file, all in-file offsets)."""
    if not loc_obj:
        return None, ()
    if "spellingLoc" in loc_obj or "expansionLoc" in loc_obj:
        offsets: list[int] = []
        spelling = loc_obj.get("spellingLoc")
        if isinstance(spelling, dict):
            _, sp_offs = _advance_loc_obj(spelling, state, target_file)
            offsets.extend(sp_offs)
        expansion = loc_obj.get("expansionLoc")
        if isinstance(expansion, dict):
            _, ex_offs = _advance_loc_obj(expansion, state, target_file)
            offsets.extend(ex_offs)
        return None, tuple(offsets)
    if "file" in loc_obj:
        state.file = str(loc_obj["file"])
    if "line" in loc_obj:
        state.line = int(loc_obj["line"])
    if (
        "offset" in loc_obj
        and "includedFrom" not in loc_obj
        and state.file == target_file
    ):
        off = int(loc_obj["offset"])
        return (
            PlainLoc(
                offset=off,
                tok_len=int(loc_obj.get("tokLen", 0)),
                line=state.line,
                col=int(loc_obj.get("col", 0)),
            ),
            (off,),
        )
    return None, ()


def _advance_node_locs(
    node: dict[str, Any], state: LocationState, target_file: str
) -> tuple[PlainLoc | None, PlainLoc | None, PlainLoc | None, tuple[int, ...]]:
    """Advance LocationState for a node's loc and range in Clang's exact key order."""
    loc_plain: PlainLoc | None = None
    begin_plain: PlainLoc | None = None
    end_plain: PlainLoc | None = None
    begin_offsets: tuple[int, ...] = ()
    for key, val in node.items():
        if key == "loc" and isinstance(val, dict):
            loc_plain, _ = _advance_loc_obj(val, state, target_file)
        elif key == "range" and isinstance(val, dict):
            b = val.get("begin")
            if isinstance(b, dict):
                begin_plain, begin_offsets = _advance_loc_obj(b, state, target_file)
            e = val.get("end")
            if isinstance(e, dict):
                end_plain, _ = _advance_loc_obj(e, state, target_file)
    return loc_plain, begin_plain, end_plain, begin_offsets


def _collect_implicit_nonbuiltin_funcs(ast: dict[str, Any]) -> set[str]:
    """Collect IDs of implicitly-declared non-builtin FunctionDecls (C89 implicit int())."""
    result: set[str] = set()

    def walk(node: dict[str, Any]) -> None:
        if node.get("kind") == "FunctionDecl" and node.get("isImplicit"):
            inner = node.get("inner") or []
            has_builtin = any(
                isinstance(c, dict) and c.get("kind") == "BuiltinAttr" for c in inner
            )
            if not has_builtin:
                nid = node.get("id")
                if isinstance(nid, str):
                    result.add(nid)
        for child in node.get("inner") or []:
            if isinstance(child, dict):
                walk(child)

    walk(ast)
    return result


def _needs_space_between(before: str, after: str) -> bool:
    """True if removing text between before and after would merge two C tokens."""
    if not before or not after or before.isspace() or after.isspace():
        return False
    if (before.isalnum() or before == "_") and (after.isalnum() or after == "_"):
        return True
    return (before, after) in TOKEN_HAZARD_PAIRS


def _find_matching_rparen(raw: bytes, lparen: int, limit: int) -> int | None:
    """Find the closing ')' matching raw[lparen] == '(', respecting comments/strings."""
    if lparen >= len(raw) or raw[lparen : lparen + 1] != b"(":
        return None
    depth = 0
    i = lparen
    end = min(limit, len(raw))
    while i < end:
        b = raw[i : i + 1]
        if b == b"/" and i + 1 < end and raw[i + 1 : i + 2] == b"*":
            close = raw.find(b"*/", i + 2, end)
            if close == -1:
                return None
            i = close + 2
            continue
        if b == b"/" and i + 1 < end and raw[i + 1 : i + 2] == b"/":
            nl = raw.find(b"\n", i + 2, end)
            i = end if nl == -1 else nl + 1
            continue
        if b in (b'"', b"'"):
            quote = b
            i += 1
            while i < end:
                if raw[i : i + 1] == b"\\":
                    i += 2
                    continue
                if raw[i : i + 1] == quote:
                    i += 1
                    break
                i += 1
            continue
        if b == b"(":
            depth += 1
        elif b == b")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return None


def _compute_delete_cast_edit(
    raw: bytes,
    cast_begin: PlainLoc,
    cast_end: PlainLoc,
    op_begin: PlainLoc,
    dead_kind: str,
) -> Edit | None:
    """Build an Edit that deletes `(T) ` from cast_begin to op_begin safely."""
    c_start = cast_begin.offset
    o_start = op_begin.offset
    if c_start < 0 or o_start <= c_start or o_start >= len(raw):
        return None
    if raw[c_start : c_start + 1] != b"(":
        return None
    rparen = _find_matching_rparen(raw, c_start, o_start)
    if rparen is None:
        return None

    between = raw[rparen + 1 : o_start]
    # If there is a comment between `)` and operand, preserve the comment by stopping after `)` (+ 1 space).
    if not between or not between.strip():
        del_end = o_start
    else:
        del_end = rparen + 1
        if del_end < o_start and raw[del_end : del_end + 1] in (b" ", b"\t"):
            del_end += 1

    before_ch = raw[c_start - 1 : c_start].decode("latin-1") if c_start > 0 else ""
    after_ch = raw[del_end : del_end + 1].decode("latin-1") if del_end < len(raw) else ""
    replacement = b" " if _needs_space_between(before_ch, after_ch) else b""
    return Edit(
        start=c_start,
        end=del_end,
        replacement=replacement,
        cast_key=(cast_begin.offset, cast_end.offset + cast_end.tok_len),
        kind=dead_kind,
        line=cast_begin.line,
        col=cast_begin.col,
    )


def _strip_parens(node: dict[str, Any]) -> dict[str, Any]:
    while node.get("kind") == "ParenExpr" and node.get("inner"):
        node = node["inner"][0]
    return node


def _strip_parens_and_lval_decay(node: dict[str, Any]) -> dict[str, Any]:
    while node.get("inner") and (
        node.get("kind") == "ParenExpr"
        or (
            node.get("kind") == "ImplicitCastExpr"
            and node.get("castKind")
            in ("LValueToRValue", "ArrayToPointerDecay", "FunctionToPointerDecay", "NoOp")
        )
    ):
        node = node["inner"][0]
    return node


def _has_error_subtree(node: dict[str, Any]) -> bool:
    return bool(node.get("containsErrors") or node.get("kind") == "RecoveryExpr")


def _operand_uses_implicit_nonbuiltin_call(
    node: dict[str, Any], implicit_funcs: set[str]
) -> bool:
    """True if the cast operand is a call to an implicitly-declared non-builtin function."""
    cur = _strip_parens_and_lval_decay(node)
    if cur.get("kind") != "CallExpr":
        return False
    inner = cur.get("inner") or []
    if not inner:
        return False
    callee = _strip_parens_and_lval_decay(inner[0])
    ref = callee.get("referencedDecl")
    return bool(isinstance(ref, dict) and ref.get("id") in implicit_funcs)


def _node_plain_range(
    node: dict[str, Any],
    plain_ranges: dict[int, tuple[PlainLoc | None, PlainLoc | None]],
) -> tuple[PlainLoc, PlainLoc] | None:
    pair = plain_ranges.get(id(node))
    if pair is None or pair[0] is None or pair[1] is None:
        return None
    return pair[0], pair[1]


def _try_subscript_edit(
    raw: bytes,
    deref_node: dict[str, Any],
    cast_node: dict[str, Any],
    cast_begin: PlainLoc,
    cast_end: PlainLoc,
    plain_ranges: dict[int, tuple[PlainLoc | None, PlainLoc | None]],
    dead_kind: str,
) -> Edit | None:
    """Rewrite `*(T *) (p + K)` to `p[K]` when p is a plain ident and K a plain int literal."""
    if deref_node.get("kind") != "UnaryOperator" or deref_node.get("opcode") != "*":
        return None
    if deref_node.get("isPostfix"):
        return None
    deref_rng = _node_plain_range(deref_node, plain_ranges)
    if deref_rng is None:
        return None
    d_begin, d_end = deref_rng
    if raw[d_begin.offset : d_begin.offset + 1] != b"*":
        return None

    cast_inner = cast_node.get("inner") or []
    if len(cast_inner) != 1:
        return None
    paren = cast_inner[0]
    if paren.get("kind") != "ParenExpr":
        return None
    if _node_plain_range(paren, plain_ranges) is None:
        return None
    paren_inner = paren.get("inner") or []
    if len(paren_inner) != 1:
        return None
    binop = paren_inner[0]
    if binop.get("kind") != "BinaryOperator" or binop.get("opcode") != "+":
        return None
    bin_inner = binop.get("inner") or []
    if len(bin_inner) != 2:
        return None

    lhs, rhs = bin_inner
    while lhs.get("kind") == "ImplicitCastExpr" and lhs.get("castKind") in (
        "LValueToRValue",
        "ArrayToPointerDecay",
        "NoOp",
    ):
        lhs_inner = lhs.get("inner") or []
        if len(lhs_inner) != 1:
            return None
        lhs = lhs_inner[0]

    if lhs.get("kind") != "DeclRefExpr" or rhs.get("kind") != "IntegerLiteral":
        return None
    lhs_rng = _node_plain_range(lhs, plain_ranges)
    rhs_rng = _node_plain_range(rhs, plain_ranges)
    if lhs_rng is None or rhs_rng is None:
        return None

    p_bytes = raw[lhs_rng[0].offset : lhs_rng[1].offset + lhs_rng[1].tok_len]
    k_bytes = raw[rhs_rng[0].offset : rhs_rng[1].offset + rhs_rng[1].tok_len]
    if not PLAIN_IDENT_RE.match(p_bytes):
        return None
    if not k_bytes or not k_bytes[0:1].isdigit():
        return None

    start = d_begin.offset
    end = d_end.offset + d_end.tok_len
    if end <= start or end > len(raw):
        return None
    before_ch = raw[start - 1 : start].decode("latin-1") if start > 0 else ""
    prefix = b" " if _needs_space_between(before_ch, p_bytes[0:1].decode("latin-1")) else b""
    replacement = prefix + p_bytes + b"[" + k_bytes + b"]"
    return Edit(
        start=start,
        end=end,
        replacement=replacement,
        cast_key=(cast_begin.offset, cast_end.offset + cast_end.tok_len),
        kind=f"{dead_kind}:subscript",
        line=cast_begin.line,
        col=cast_begin.col,
    )


def analyze_ast_for_config(
    ast: dict[str, Any], raw: bytes, target_file: str
) -> list[CastObs]:
    """Walk one Clang AST JSON tree and classify every CStyleCastExpr in target_file."""
    implicit_funcs = _collect_implicit_nonbuiltin_funcs(ast)

    # Pass 1: traverse in exact Clang dump order to record plain locations for every node.
    state = LocationState()
    plain_ranges: dict[int, tuple[PlainLoc | None, PlainLoc | None]] = {}
    begin_offsets_map: dict[int, tuple[int, ...]] = {}
    node_in_file: set[int] = set()

    def record_locs(node: dict[str, Any]) -> None:
        _, b_plain, e_plain, b_offs = _advance_node_locs(node, state, target_file)
        plain_ranges[id(node)] = (b_plain, e_plain)
        begin_offsets_map[id(node)] = b_offs
        if state.file == target_file:
            node_in_file.add(id(node))
        for child in node.get("inner") or []:
            if isinstance(child, dict):
                record_locs(child)

    record_locs(ast)

    observations: list[CastObs] = []

    def walk(
        node: dict[str, Any],
        ancestors: list[dict[str, Any]],
        current_fn: dict[str, Any] | None,
    ) -> None:
        next_fn = node if node.get("kind") == "FunctionDecl" else current_fn
        if node.get("kind") == "CStyleCastExpr" and id(node) in node_in_file:
            obs = _classify_cast(
                node,
                ancestors,
                current_fn,
                raw,
                plain_ranges,
                begin_offsets_map,
                implicit_funcs,
            )
            observations.append(obs)
        ancestors.append(node)
        for child in node.get("inner") or []:
            if isinstance(child, dict):
                walk(child, ancestors, next_fn)
        ancestors.pop()

    walk(ast, [], None)
    return observations


def _classify_cast(
    cast: dict[str, Any],
    ancestors: list[dict[str, Any]],
    current_fn: dict[str, Any] | None,
    raw: bytes,
    plain_ranges: dict[int, tuple[PlainLoc | None, PlainLoc | None]],
    begin_offsets_map: dict[int, tuple[int, ...]],
    implicit_funcs: set[str],
) -> CastObs:
    cast_rng = _node_plain_range(cast, plain_ranges)
    all_begin_offs = begin_offsets_map.get(id(cast), ())
    cast_kind = str(cast.get("castKind") or "")
    target = node_type(cast)
    inner = cast.get("inner") or []
    child: dict[str, Any] | None = inner[0] if inner and isinstance(inner[0], dict) else None

    # Compute operand type right before the explicit cast acts on it.
    source = ""
    if child is not None:
        source_node = _strip_parens(child)
        source = node_type(source_node)

    op_begin: PlainLoc | None = None
    if child is not None:
        child_pair = plain_ranges.get(id(child))
        if child_pair is not None:
            op_begin = child_pair[0]

    is_plain = cast_rng is not None and op_begin is not None
    anchor_offset = cast_rng[0].offset if is_plain and cast_rng is not None else None
    blocked_offsets = () if is_plain else all_begin_offs
    key = (
        (cast_rng[0].offset, cast_rng[1].offset + cast_rng[1].tok_len)
        if cast_rng is not None
        else None
    )
    line = cast_rng[0].line if cast_rng is not None else 0
    col = cast_rng[0].col if cast_rng is not None else 0

    def non_dead() -> CastObs:
        return CastObs(
            anchor_offset=anchor_offset,
            blocked_offsets=blocked_offsets,
            key=key,
            is_plain=is_plain,
            dead_kind=None,
            edit=None,
            target_type=target,
            source_type=source,
            cast_kind=cast_kind,
            line=line,
            col=col,
        )

    if (
        not is_plain
        or cast_rng is None
        or op_begin is None
        or child is None
        or not target
        or target == "void"
        or is_fn_pointer_type(target)
        or _has_error_subtree(cast)
        or cast_kind == "Dependent"
        or _has_error_subtree(child)
        or _operand_uses_implicit_nonbuiltin_call(child, implicit_funcs)
    ):
        return non_dead()

    # Find effective enclosing non-ParenExpr parent.
    effective: dict[str, Any] = cast
    parent: dict[str, Any] | None = None
    for anc in reversed(ancestors):
        if anc.get("kind") == "ParenExpr":
            effective = anc
            continue
        parent = anc
        break

    # Never drop a cast directly inside sizeof/alignof or address-of.
    if parent is not None:
        pkind = parent.get("kind")
        if pkind == "UnaryExprOrTypeTraitExpr":
            return non_dead()
        if pkind == "UnaryOperator" and parent.get("opcode") == "&":
            return non_dead()

    # Check if stripped operand is an error or address literal.
    stripped = _strip_parens_and_lval_decay(child)
    if _has_error_subtree(stripped):
        return non_dead()

    dead_kind: str | None = None

    # 1. same-type
    if source and source == target and cast_kind == "NoOp":
        # Avoid stripping array-to-pointer decay if parent is an array VarDecl initializer.
        if not (
            parent is not None
            and parent.get("kind") == "VarDecl"
            and "[" in node_type(parent)
        ):
            dead_kind = "same-type"
    elif cast_kind == "ArrayToPointerDecay" and source.endswith("]") and is_object_pointer_type(target):
        # Clang occasionally puts ArrayToPointerDecay directly on CStyleCastExpr.
        elem_type = normalize_type(re.sub(r"\[[^\]]*\]$", "", source).strip())
        if f"{elem_type} *" == target:
            dead_kind = "same-type"

    # 2. implicit-would (keep address literals `(T *) 0x1234` and `(void *) 0`).
    if (
        dead_kind is None
        and parent is not None
        and not _has_error_subtree(parent)
        and not (stripped.get("kind") == "IntegerLiteral" and target.endswith("*"))
    ):
        dest: str | None = None
        pkind = parent.get("kind")
        p_inner = parent.get("inner") or []
        if (
            pkind == "BinaryOperator"
            and parent.get("opcode") == "="
            and len(p_inner) == 2
            and p_inner[1] is effective
            and not _has_error_subtree(p_inner[0])
        ):
            dest = node_type(p_inner[0])
        elif pkind == "VarDecl" and p_inner and p_inner[-1] is effective:
            dest = node_type(parent)
        elif pkind == "ReturnStmt" and current_fn is not None:
            dest = function_return_type(current_fn)
        elif pkind == "CallExpr" and len(p_inner) >= 2 and effective in p_inner[1:]:
            arg_idx = p_inner.index(effective) - 1
            callee = _strip_parens_and_lval_decay(p_inner[0])
            ps = prototyped_param_types(callee)
            if ps is not None and arg_idx < len(ps):
                dest = ps[arg_idx]

        if dest is not None and dest == target and is_implicitly_convertible(source, target):
            dead_kind = "implicit-would"

    if dead_kind is None:
        return non_dead()

    # Check if direct parent (no intervening parens) is `*(T *) (p + K)`.
    direct_parent = ancestors[-1] if ancestors else None
    edit: Edit | None = None
    if dead_kind == "same-type" and direct_parent is not None:
        edit = _try_subscript_edit(
            raw, direct_parent, cast, cast_rng[0], cast_rng[1], plain_ranges, dead_kind
        )
    if edit is None:
        edit = _compute_delete_cast_edit(raw, cast_rng[0], cast_rng[1], op_begin, dead_kind)
    if edit is None:
        return non_dead()

    return CastObs(
        anchor_offset=anchor_offset,
        blocked_offsets=(),
        key=key,
        is_plain=True,
        dead_kind=dead_kind,
        edit=edit,
        target_type=target,
        source_type=source,
        cast_kind=cast_kind,
        line=line,
        col=col,
    )


def parse_file_with_clang(path: Path, cfg: TargetConfig) -> dict[str, Any] | None:
    """Invoke clang to dump AST JSON for one file and one target config."""
    done = subprocess.run(
        [CLANG_BIN, *cfg.clang_flags, str(path)],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        check=False,
    )
    out = done.stdout.strip()
    if not out:
        return None
    try:
        parsed = json.loads(out)
    except json.JSONDecodeError:
        return None
    return parsed if isinstance(parsed, dict) else None


def collect_observations_across_configs(
    path: Path, raw: bytes, configs: tuple[TargetConfig, ...]
) -> dict[str, list[CastObs]]:
    """Parse path across every target configuration and return per-config cast observations."""
    target_file = str(path)
    per_cfg: dict[str, list[CastObs]] = {}
    for cfg in configs:
        ast = parse_file_with_clang(path, cfg)
        if ast is None:
            continue
        per_cfg[cfg.module] = analyze_ast_for_config(ast, raw, target_file)
    return per_cfg


def select_dead_edits(per_cfg: dict[str, list[CastObs]]) -> list[Edit]:
    """Select casts that are dead in every configuration compiling their source range."""
    if not per_cfg:
        return []
    blocked: set[int] = set()
    by_anchor: dict[int, list[CastObs]] = {}
    for obs_list in per_cfg.values():
        for obs in obs_list:
            blocked.update(obs.blocked_offsets)
            if obs.anchor_offset is not None:
                by_anchor.setdefault(obs.anchor_offset, []).append(obs)

    candidates: list[Edit] = []
    for anchor in sorted(by_anchor):
        if anchor in blocked:
            continue
        group = by_anchor[anchor]
        if not all(
            o.is_plain and o.key is not None and o.dead_kind is not None and o.edit is not None
            for o in group
        ):
            continue
        first_edit = group[0].edit
        assert first_edit is not None
        if not all(
            o.edit is not None
            and o.edit.start == first_edit.start
            and o.edit.end == first_edit.end
            and o.edit.replacement == first_edit.replacement
            for o in group
        ):
            continue
        candidates.append(first_edit)

    # Resolve any overlapping spans by preferring the inner (larger start) edit; outer waits for next pass.
    candidates.sort(key=lambda e: (e.start, -(e.end - e.start)))
    non_overlapping: list[Edit] = []
    for edit in candidates:
        if non_overlapping and edit.start < non_overlapping[-1].end:
            prev = non_overlapping[-1]
            # If current edit is strictly inside prev, replace prev with inner edit for this pass.
            if edit.end <= prev.end:
                non_overlapping[-1] = edit
            continue
        non_overlapping.append(edit)
    return non_overlapping


def apply_edits_backwards(raw: bytes, edits: list[Edit]) -> bytes:
    """Apply non-overlapping byte edits from the end of the file backwards."""
    buf = bytearray(raw)
    for edit in sorted(edits, key=lambda e: e.start, reverse=True):
        buf[edit.start : edit.end] = edit.replacement
    return bytes(buf)


def _shift_offset(offset: int, edits_asc: list[Edit], *, is_end: bool) -> int:
    """Compute the shifted byte offset after applying non-overlapping edits_asc."""
    delta = 0
    for edit in edits_asc:
        if is_end:
            if edit.end <= offset:
                delta += len(edit.replacement) - (edit.end - edit.start)
        else:
            if edit.end <= offset:
                delta += len(edit.replacement) - (edit.end - edit.start)
    return offset + delta


def verify_untouched_casts(
    before_per_cfg: dict[str, list[CastObs]],
    after_per_cfg: dict[str, list[CastObs]],
    applied_edits: list[Edit],
) -> str | None:
    """Verify no cast that was not meant to be touched changed after editing."""
    deleted_keys = {e.cast_key for e in applied_edits}
    edits_asc = sorted(applied_edits, key=lambda e: e.start)

    for module, before_list in before_per_cfg.items():
        if module not in after_per_cfg:
            return f"config {module} failed to re-parse after editing"
        after_list = after_per_cfg[module]

        expected_plain: list[tuple[int, int, str, str, str]] = []
        expected_macro: list[tuple[str, str, str]] = []
        for obs in before_list:
            if obs.key is not None and obs.key in deleted_keys:
                continue
            if obs.key is not None:
                exp_start = _shift_offset(obs.key[0], edits_asc, is_end=False)
                exp_end = _shift_offset(obs.key[1], edits_asc, is_end=True)
                expected_plain.append(
                    (exp_start, exp_end, obs.target_type, obs.source_type, obs.cast_kind)
                )
            else:
                expected_macro.append((obs.target_type, obs.source_type, obs.cast_kind))

        actual_plain: list[tuple[int, int, str, str, str]] = []
        actual_macro: list[tuple[str, str, str]] = []
        for obs in after_list:
            if obs.key is not None:
                actual_plain.append(
                    (obs.key[0], obs.key[1], obs.target_type, obs.source_type, obs.cast_kind)
                )
            else:
                actual_macro.append((obs.target_type, obs.source_type, obs.cast_kind))

        if expected_plain != actual_plain:
            return (
                f"config {module}: untouched plain casts changed "
                f"(expected {len(expected_plain)}, got {len(actual_plain)})"
            )
        if expected_macro != actual_macro:
            return (
                f"config {module}: untouched macro casts changed "
                f"(expected {len(expected_macro)}, got {len(actual_macro)})"
            )
    return None


def _count_unique_casts(per_cfg: dict[str, list[CastObs]]) -> int:
    keys: set[tuple[int, int]] = set()
    macro_max = 0
    for obs_list in per_cfg.values():
        macro_cnt = 0
        for obs in obs_list:
            if obs.key is not None:
                keys.add(obs.key)
            else:
                macro_cnt += 1
        macro_max = max(macro_max, macro_cnt)
    return len(keys) + macro_max


def process_file(
    path: Path, configs: tuple[TargetConfig, ...], *, apply: bool
) -> FileReport:
    """Analyze one file and optionally apply dead-cast deletions to fixed point."""
    original_bytes = path.read_bytes()
    current_bytes = original_bytes
    all_edits: list[Edit] = []

    first_per_cfg = collect_observations_across_configs(path, current_bytes, configs)
    if not first_per_cfg:
        return FileReport(
            path=path,
            total_casts_before=0,
            total_casts_after=0,
            edits=(),
            changed=False,
            error="clang failed to parse in all configurations",
        )

    total_before = _count_unique_casts(first_per_cfg)
    current_per_cfg = first_per_cfg

    if not apply:
        edits = select_dead_edits(current_per_cfg)
        return FileReport(
            path=path,
            total_casts_before=total_before,
            total_casts_after=total_before - len(edits),
            edits=tuple(edits),
            changed=bool(edits),
        )

    for _pass_idx in range(MAX_PASSES):
        edits = select_dead_edits(current_per_cfg)
        if not edits:
            break
        new_bytes = apply_edits_backwards(current_bytes, edits)
        path.write_bytes(new_bytes)
        after_per_cfg = collect_observations_across_configs(path, new_bytes, configs)
        err = verify_untouched_casts(current_per_cfg, after_per_cfg, edits)
        if err is not None:
            path.write_bytes(original_bytes)
            return FileReport(
                path=path,
                total_casts_before=total_before,
                total_casts_after=total_before,
                edits=(),
                changed=False,
                error=f"post-edit AST verification failed ({err}); restored original file",
            )
        all_edits.extend(edits)
        current_bytes = new_bytes
        current_per_cfg = after_per_cfg

    total_after = _count_unique_casts(current_per_cfg)
    return FileReport(
        path=path,
        total_casts_before=total_before,
        total_casts_after=total_after,
        edits=tuple(all_edits),
        changed=current_bytes != original_bytes,
    )


def collect_c_files(paths: list[str], root: Path) -> list[Path]:
    """Expand CLI paths (files or directories) into a sorted list of .c files."""
    if not paths:
        return sorted((root / "src").rglob("*.c"))
    collected: list[Path] = []
    seen: set[Path] = set()
    for raw_p in paths:
        p = Path(raw_p)
        p = (Path.cwd() / p).resolve() if not p.is_absolute() else p.resolve()
        if p.is_dir():
            for child in sorted(p.rglob("*.c")):
                if child not in seen:
                    seen.add(child)
                    collected.append(child)
        elif p.is_file():
            if p not in seen:
                seen.add(p)
                collected.append(p)
        else:
            raise FileNotFoundError(f"Path not found: {raw_p}")
    return sorted(collected)


def _format_edit_preview(raw: bytes, edit: Edit) -> str:
    before = raw[edit.start : edit.end].decode("latin-1").replace("\n", "\\n")
    after = edit.replacement.decode("latin-1").replace("\n", "\\n")
    return f"{edit.kind}: {before!r} -> {after!r}"


def run_cli(argv: list[str] | None = None) -> int:
    """CLI entry point for drop_dead_casts.py."""
    parser = argparse.ArgumentParser(
        description="Delete dead C casts verified across all configured Clang targets."
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--apply",
        action="store_true",
        help="Rewrite files in place and re-parse to verify untouched casts.",
    )
    mode.add_argument(
        "--check",
        action="store_true",
        help="List dead casts and exit 1 if any are found (writes nothing).",
    )
    parser.add_argument(
        "-j",
        "--jobs",
        type=int,
        default=min(8, os.cpu_count() or 4),
        help="Number of files to analyze in parallel (default: up to 8).",
    )
    parser.add_argument(
        "paths",
        nargs="*",
        help="C files or directories to process (default: src/).",
    )
    args = parser.parse_args(argv)

    first_path = Path(args.paths[0]) if args.paths else None
    root = find_project_root(first_path)
    configs = load_target_configs(root)
    files = collect_c_files(args.paths, root)

    jobs = max(1, min(args.jobs, len(files))) if files else 1
    pre_raw: dict[Path, bytes] = {}
    if not args.apply:
        for f in files:
            pre_raw[f] = f.read_bytes()

    if jobs == 1:
        reports = [process_file(f, configs, apply=args.apply) for f in files]
    else:
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            reports = list(pool.map(lambda f: process_file(f, configs, apply=args.apply), files))

    total_edits = 0
    changed_files = 0
    errors: list[FileReport] = []

    for report in reports:
        try:
            rel = str(report.path.relative_to(root))
        except ValueError:
            rel = str(report.path)
        if report.error is not None:
            errors.append(report)
            print(f"ERROR {rel}: {report.error}", file=sys.stderr)
            continue
        if report.edits:
            changed_files += 1
            total_edits += len(report.edits)
            if args.check:
                raw = pre_raw[report.path]
                for edit in report.edits:
                    print(f"{rel}:{edit.line}:{edit.col}: {_format_edit_preview(raw, edit)}")
            elif not args.apply:
                raw = pre_raw[report.path]
                print(
                    f"{rel}: {report.total_casts_before} -> {report.total_casts_after} "
                    f"({len(report.edits)} dead cast(s))"
                )
                for edit in report.edits:
                    print(f"  L{edit.line}:{edit.col} {_format_edit_preview(raw, edit)}")
            else:
                print(
                    f"APPLIED {rel}: {report.total_casts_before} -> {report.total_casts_after} "
                    f"({len(report.edits)} dead cast(s))"
                )

    if errors:
        return 2
    if args.check:
        return 1 if total_edits > 0 else 0
    mode_label = "applied" if args.apply else "dry-run"
    print(
        f"Summary ({mode_label}): {len(files)} file(s) scanned, "
        f"{changed_files} file(s) with dead casts, {total_edits} dead cast(s)"
    )
    return 0


def main() -> None:
    sys.exit(run_cli())


if __name__ == "__main__":
    main()

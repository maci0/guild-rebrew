"""Recover type-selected packet views, reusing type_records' layouts and byte gate.

Usage:
    uv run --frozen python scripts/type_messages.py [--apply] [--gate]
        [--log PATH] [--jobs N] [PATHS...]

Packet families, sinks, and the minimum-access threshold live in
``scripts/message_views.toml``. Without ``--apply``, prints what would change
and writes nothing; with ``--gate``, each rewritten file must keep the same
verdicts or its edit is reverted.
"""

from __future__ import annotations

import argparse
import re
import tomllib
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Any

import type_records as records

PacketAccess = tuple[str, int, str, int, str, tuple[int, int], int]


def constant_value(node: dict[str, Any], values: dict[str, int]) -> int | None:
    value = records.eval_int(node)
    if value is not None:
        return value
    node = records.strip_all_casts(node)
    if node.get("kind") == "DeclRefExpr":
        return values.get(str(node.get("referencedDecl", {}).get("id")))
    if node.get("kind") in ("ConstantExpr", "CharacterLiteral") and "value" in node:
        return int(node["value"])
    return None


def packet_regions(
    body: dict[str, Any], decl: dict[str, Any], family: dict[str, Any], constants: dict[str, int]
) -> list[tuple[int, list[dict[str, Any]]]]:
    """Only accept literal type writes between successive sends of this buffer."""
    vid = decl["id"]
    tags: list[tuple[int, int | None, int]] = []
    sends: list[tuple[int, int, int]] = []
    accesses: list[dict[str, Any]] = []
    nodes = records._iter_ast(body)
    parents = {id(child): node for node in nodes for child in node.get("inner", [])}
    stores = {
        id(records.strip_parens_implicit(n["inner"][0]))
        for n in nodes
        if n.get("kind") == "BinaryOperator" and n.get("opcode") == "="
    }

    def block(node: dict[str, Any], require_unguarded: bool = True) -> int:
        while id(node) in parents:
            node = parents[id(node)]
            if node.get("kind") == "CompoundStmt":
                return id(node)
            if require_unguarded and (
                node.get("kind")
                in (
                    "IfStmt",
                    "ConditionalOperator",
                    "BinaryConditionalOperator",
                    "WhileStmt",
                    "ForStmt",
                    "DoStmt",
                )
                or (node.get("kind") == "BinaryOperator" and node.get("opcode") in ("&&", "||"))
            ):
                return 0
        return 0

    for node in nodes:
        span = records.node_byte_span(node)
        if span is None and node.get("kind") == "BinaryOperator" and node.get("opcode") == "=":
            location = node.get("range", {}).get("begin", {})
            begin = location.get("offset", location.get("expansionLoc", {}).get("offset"))
            if begin is not None:
                span = (int(begin), int(begin))
        if span is None:
            continue
        inner = node.get("inner", [])
        if node.get("kind") == "BinaryOperator" and node.get("opcode") == "=":
            lhs = records.strip_parens_implicit(inner[0])
            children = lhs.get("inner", [])
            tag_write = False
            if (
                lhs.get("kind") == "ArraySubscriptExpr"
                and records.node_qual_type(lhs) in ("char", "unsigned char", "signed char")
                and len(children) == 2
            ):
                base = records.strip_all_casts(children[0])
                if (
                    base.get("referencedDecl", {}).get("id") == vid
                    and records.eval_int(children[1]) == family["discriminator_offset"]
                ):
                    tag_write = True
            if (
                lhs.get("kind") == "UnaryOperator"
                and lhs.get("opcode") == "*"
                and children
                and records.node_qual_type(lhs) in ("char", "unsigned char", "signed char")
            ):
                offset = records.extract_var_plus_byte_offset(records.strip_all_casts(children[0]))
                tag_write |= offset == (vid, family["discriminator_offset"])
            if tag_write:
                value = constant_value(inner[1], constants)
                tags.append(
                    (
                        span[0],
                        value & family["tag_mask"] if value is not None else None,
                        block(node),
                    )
                )
        if (
            node.get("kind") == "CallExpr"
            and records._call_callee_name(node) in family["sinks"]
            and any(
                records.strip_all_casts(arg).get("referencedDecl", {}).get("id") == vid
                for arg in inner[1:]
            )
        ):
            sends.append((*span, block(node, require_unguarded=False)))
        if (
            id(node) in stores
            and node.get("kind") == "UnaryOperator"
            and node.get("opcode") == "*"
            and inner
        ):
            cast = records.strip_parens_implicit(inner[0])
            if cast.get("kind") == "CStyleCastExpr" and cast.get("inner"):
                offset = records.extract_var_plus_byte_offset(cast["inner"][0])
                if offset is not None and offset[0] == vid:
                    accesses.append(node)
    result: list[tuple[int, list[dict[str, Any]]]] = []
    start = 0
    for send_start, send_end, send_block in sorted(set(sends)):
        kinds = {kind for pos, kind, _block in tags if start <= pos < send_start}
        dominates = any(
            start <= pos < send_start and tag_block != 0 and tag_block == send_block
            for pos, _kind, tag_block in tags
        )
        if dominates and len(kinds) == 1 and None not in kinds:
            kind = next(iter(kinds))
            assert kind is not None
            result.append(
                (
                    kind,
                    [
                        n
                        for n in accesses
                        if (n_span := records.node_byte_span(n)) is not None
                        and start <= n_span[0] < send_start
                    ],
                )
            )
        start = send_end
    return result


def inspect_file(
    path: Path,
    root: Path,
    families: dict[str, dict[str, Any]],
    protected: set[tuple[str, str]],
    bound: set[str],
) -> dict[str, list[PacketAccess]]:
    """Return target -> (family, kind, buffer, byte offset, scalar type, span)."""
    raw = path.read_bytes()
    output: dict[str, list[PacketAccess]] = {}
    targets = list(records.needed_target_configs(raw))
    if bound:
        targets = sorted(bound & records.TARGET_DEFINES.keys())
    for target in targets:
        ast = records.parse_clang_ast(path, root, records.TARGET_DEFINES[target])
        if ast is None:
            continue
        found: list[PacketAccess] = []
        constants: dict[str, int] = {}
        for enumeration in records._iter_ast(ast):
            if enumeration.get("kind") != "EnumDecl":
                continue
            value = -1
            for item in enumeration.get("inner", []):
                if item.get("kind") == "EnumConstantDecl":
                    inner = item.get("inner", [])
                    explicit = constant_value(inner[0], constants) if inner else None
                    value = explicit if explicit is not None else value + 1
                    constants[str(item["id"])] = value
        current = ""
        for function in ast.get("inner", []):
            current = records.track_node_file(function, current)
            if current != str(path) or function.get("kind") != "FunctionDecl":
                continue
            if (str(path.relative_to(root)), str(function.get("name"))) in protected:
                continue
            body = next(
                (n for n in function.get("inner", []) if n.get("kind") == "CompoundStmt"), None
            )
            if body is None:
                continue
            for decl in records._iter_ast(body):
                array = re.fullmatch(r"(.+)\[(\d+)\]", records.node_qual_type(decl))
                if decl.get("kind") != "VarDecl" or array is None:
                    continue
                for family_id, family in families.items():
                    if (
                        records.SCALAR_SIZES.get(array[1], 0) * int(array[2])
                        not in family["buffer_sizes"]
                    ):
                        continue
                    for kind, nodes in packet_regions(body, decl, family, constants):
                        for node in nodes:
                            cast = records.strip_parens_implicit(node["inner"][0])
                            offset = records.extract_var_plus_byte_offset(cast["inner"][0])
                            assert offset is not None
                            scalar = records.node_qual_type(node)
                            if (
                                scalar not in records.PORTABLE_TYPES
                                or not 0 <= offset[1] < family["stride"]
                            ):
                                continue
                            if offset[1] == family["discriminator_offset"] and scalar in (
                                "char",
                                "unsigned char",
                                "signed char",
                            ):
                                continue
                            span = records.node_byte_span(node)
                            if span is not None:
                                removed = sum(
                                    n.get("kind") == "CStyleCastExpr"
                                    for n in records._iter_ast(node)
                                )
                                found.append(
                                    (
                                        family_id,
                                        kind,
                                        str(decl["name"]),
                                        offset[1],
                                        scalar,
                                        span,
                                        removed,
                                    )
                                )
        output[target] = found
    return output


def run_tool(
    paths: list[Path],
    apply: bool = False,
    gate: bool = False,
    log: Path | None = None,
    jobs: int = 8,
) -> int:
    root = records.find_project_root(paths[0] if paths else Path.cwd())
    config = tomllib.loads((Path(__file__).with_name("message_views.toml")).read_text())
    families = config["families"]
    files = [
        p
        for p in records.collect_c_files(paths, root)
        if any(
            sink.encode() in p.read_bytes()
            for family in families.values()
            for sink in family["sinks"]
        )
    ]
    protected = records.find_provenance_protected_definitions(root)
    bound_targets = records.find_file_bound_targets(root)
    with ThreadPoolExecutor(jobs) as pool:
        parsed = dict(
            zip(
                files,
                pool.map(
                    lambda p: inspect_file(
                        p,
                        root,
                        families,
                        protected,
                        bound_targets.get(str(p.relative_to(root)), set()),
                    ),
                    files,
                ),
                strict=True,
            )
        )
    fields: dict[tuple[str, int], dict[int, set[str]]] = defaultdict(lambda: defaultdict(set))
    counts: Counter[tuple[str, int]] = Counter()
    counted: set[tuple[Path, str, int, tuple[int, int]]] = set()
    for path, targets in parsed.items():
        for accesses in targets.values():
            for family, kind, _name, offset, scalar, _span, _removed in accesses:
                fields[(family, kind)][offset].add(scalar)
                key = (path, family, kind, _span)
                if key not in counted:
                    counts[(family, kind)] += 1
                    counted.add(key)
    layouts: dict[tuple[str, int], records.StructLayout] = {}
    for (family_id, kind), offsets in sorted(fields.items()):
        family = families[family_id]
        if counts[(family_id, kind)] < config["settings"]["minimum_accesses"]:
            print(f"[BELOW THRESHOLD] {family_id} {kind:#x}: {counts[(family_id, kind)]}")
            continue
        name = f'{family["type_prefix"]}_{kind:02X}'
        header = f'{family["header_dir"]}/{name.lower()}.h'
        spec = records.RecordSpec(
            name.lower(),
            name,
            header,
            header.removeprefix("src/"),
            family["stride"],
            (),
            (),
            (),
            (),
            (),
            {},
            (),
        )
        target = root / header
        if target.is_file():
            layouts[(family_id, kind)] = records.StructLayout(
                spec,
                target.read_text(),
                records.harvest_existing_struct_access_map(target, name, root),
                [],
            )
            continue
        built = records.build_struct_layout(spec, offsets, {})
        built.header_text = built.header_text.replace(
            "scripts/type_records.py from scripts/records.toml",
            "scripts/type_messages.py from scripts/message_views.toml",
        )
        layouts[(family_id, kind)] = built
        if not target.exists() or target.read_text() != built.header_text:
            print(f'[{"WRITE" if apply else "WOULD WRITE"} HEADER] {header}')
            if apply:
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_text(built.header_text)
    candidates: list[tuple[Path, bytes, bytes, int]] = []
    for path, targets in parsed.items():
        original = path.read_bytes()
        by_span: dict[tuple[int, int], set[bytes]] = defaultdict(set)
        includes: set[str] = set()
        derefs = 0
        for accesses in targets.values():
            for family, kind, name, offset, scalar, span, _removed in accesses:
                layout = layouts.get((family, kind))
                if layout is None:
                    continue
                member = layout.access_map.get((offset, scalar))
                if member is None:
                    continue
                prefix = (
                    b" "
                    if span[0] and records.C_IDENT_CHAR_RE.match(original[span[0] - 1 : span[0]])
                    else b""
                )
                by_span[span].add(
                    prefix + f"(({layout.spec.struct_name}*) {name})->{member}".encode()
                )
                includes.add(layout.spec.include)
        if any(len(values) != 1 for values in by_span.values()):
            print(f"[SKIPPED] {path.relative_to(root)}: target-specific layout conflict")
            continue
        edits = [
            records.ByteEdit(*span, next(iter(values))) for span, values in sorted(by_span.items())
        ]
        rewritten = records.apply_byte_edits(original, edits)
        if not edits or rewritten is None:
            continue
        derefs = len(edits)
        for include in sorted(includes):
            rewritten = records.insert_include_bytes(rewritten, include)
        rewritten = records.wrap_long_c_lines(rewritten)
        print(
            f'[{"REWRITE" if apply else "WOULD REWRITE"}] {path.relative_to(root)}: {derefs} raw scalar dereferences -> typed message members',
            flush=True,
        )
        candidates.append((path, original, rewritten, derefs))

    def gate_file(item: tuple[Path, bytes, bytes, int]) -> tuple[Path, bool, int, str]:
        path, original, rewritten, derefs = item
        before = records.run_rebrew_test(root, str(path.relative_to(root))) if gate else None
        path.write_bytes(rewritten)
        after = records.run_rebrew_test(root, str(path.relative_to(root))) if gate else None
        keep = not gate or (
            before is not None and after is not None and records.verdicts_identical(before, after)
        )
        if not keep:
            path.write_bytes(original)
        return path, keep, derefs, records.format_gate_evidence(after)

    changed = 0
    if apply:
        with ThreadPoolExecutor(jobs) as pool:
            for path, keep, derefs, evidence in pool.map(gate_file, candidates):
                changed += int(keep)
                status = "kept" if keep else "reverted"
                print(
                    f"[{status.upper()}] {path.relative_to(root)}: {derefs} raw scalar dereferences | {evidence}",
                    flush=True,
                )
                if log is not None:
                    with log.open("a") as stream:
                        stream.write(
                            f"{path.relative_to(root)}\t{status}\traw scalar dereferences {derefs} -> 0; per-use struct casts retained\t{evidence}\n"
                        )
    print(f"Message views complete: kept={changed}; candidate kind counts={dict(counts)}")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "paths", type=Path, nargs="*", help="C files or directories to rewrite (defaults to src/)."
    )
    parser.add_argument(
        "--apply", action="store_true", help="Write rewritten C files (default is dry-run)."
    )
    parser.add_argument(
        "--gate",
        action="store_true",
        help="Gate every rewritten file and revert failures (see module docstring).",
    )
    parser.add_argument("--log", type=Path, help="Append per-file gate log TSV rows to this path.")
    parser.add_argument(
        "--jobs", type=int, default=8, help="Parallel worker count (default: 8)."
    )
    args = parser.parse_args()
    return run_tool(args.paths, args.apply, args.gate, args.log, args.jobs)


if __name__ == "__main__":
    raise SystemExit(main())

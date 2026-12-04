"""Census constant value sets and apply reviewed enum names using clang source ranges.

Dry run: uv run --frozen python scripts/apply_enums.py [PATHS...]
Census: add --census (JSON on stdout; no writes).
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import tomllib
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Any, Iterator

from type_records import (TARGET_DEFINES, find_project_root, insert_include_bytes,
                          needed_target_configs, parse_clang_ast)


def walk(node: dict[str, Any]) -> Iterator[dict[str, Any]]:
    yield node
    for child in node.get("inner", []):
        yield from walk(child)


def unroll(node: dict[str, Any]) -> dict[str, Any]:
    while node.get("kind") in ("ImplicitCastExpr", "ParenExpr", "ConstantExpr") and node.get("inner"):
        node = node["inner"][0]
    return node


def span(node: dict[str, Any]) -> tuple[int, int] | None:
    r = node.get("range", {})
    a, b = r.get("begin", {}), r.get("end", {})
    if "offset" not in a or "offset" not in b or "spellingLoc" in a or "expansionLoc" in a:
        return None
    return a["offset"], b["offset"] + b.get("tokLen", 0)


def spelling(node: dict[str, Any], source: bytes) -> str:
    bounds = span(node)
    return re.sub(r"\s+", "", source[slice(*bounds)].decode()) if bounds else ""


def functions(ast: dict[str, Any], path: Path, source: bytes) -> Iterator[dict[str, Any]]:
    for node in ast.get("inner", []):
        loc = node.get("loc", {})
        if node.get("kind") != "FunctionDecl" or loc.get("includedFrom"):
            continue
        if loc.get("file") and Path(loc["file"]).resolve() != path.resolve():
            continue
        offset = loc.get("offset", -1)
        name = node.get("name", "")
        if offset >= 0 and source[offset:offset + len(name)] == name.encode():
            if any(c.get("kind") == "CompoundStmt" for c in node.get("inner", [])):
                yield node


def constants(fn: dict[str, Any]) -> Iterator[tuple[dict[str, Any], dict[str, Any], str]]:
    """Yield subject, integer literal and operation; switch cases inherit their subject."""
    def visit(node: dict[str, Any], subject: dict[str, Any] | None = None) -> Iterator[tuple[dict[str, Any], dict[str, Any], str]]:
        children = node.get("inner", [])
        kind = node.get("kind")
        if kind == "SwitchStmt" and children:
            subject = children[0]
        if kind == "CaseStmt" and subject is not None and children:
            literal = unroll(children[0])
            if literal.get("kind") == "IntegerLiteral":
                yield subject, literal, "case"
        if kind == 'VarDecl' and children:
            literal = unroll(children[-1])
            if literal.get('kind') == 'IntegerLiteral':
                yield {'kind': 'DeclRefExpr', 'referencedDecl': node}, literal, 'initializer'
        if kind in ("BinaryOperator", "CompoundAssignOperator") and len(children) == 2:
            op = node.get("opcode", "")
            if op in ("=", "==", "!=", "<", ">", "<=", ">=", "&", "|", "^", "&=", "|=", "^="):
                a, b = (unroll(c) for c in children)
                if b.get("kind") == "IntegerLiteral":
                    yield a, b, op
                elif op in ('&', '|', '^', '&=', '|=', '^=') and b.get('kind') == 'UnaryOperator' and b.get('opcode') == '~':
                    literal = unroll(b['inner'][0])
                    if literal.get('kind') == 'IntegerLiteral':
                        yield a, literal, op
                elif a.get("kind") == "IntegerLiteral" and op in ("==", "!=", "<", ">", "<=", ">=", "&", "|", "^"):
                    yield b, a, op
        for child in children:
            yield from visit(child, subject)
    yield from visit(fn)


def census_configuration(path: Path, root: Path, target: str) -> list[dict[str, Any]]:
    source = path.read_bytes()
    ast = parse_clang_ast(path, root, TARGET_DEFINES[target])
    rows: list[dict[str, Any]] = []
    if ast is None:
        return [{"file": str(path.relative_to(root)), "parse": "failed"}]
    for fn in functions(ast, path, source):
        locals_ = {n['id'] for n in walk(fn) if n.get('kind') == 'VarDecl'}
        for subject, literal, op in constants(fn):
            subject = unroll(subject)
            key = ""
            if subject.get("kind") == "MemberExpr":
                members = [subject.get('name', '')]
                while subject.get('inner') and unroll(subject['inner'][0]).get('kind') == 'MemberExpr':
                    subject = unroll(subject['inner'][0])
                    members.insert(0, subject.get('name', ''))
                base = subject.get("inner", [{}])[0].get("type", {}).get("qualType", "")
                base = re.sub(r'\s*\*\s*$', '', base)
                key = f"field:{base}:{'.'.join(members)}"
            elif subject.get("kind") == "DeclRefExpr":
                decl = subject.get("referencedDecl", {})
                scope = fn['name'] if decl.get('kind') == 'ParmVarDecl' else (
                    f"{path.relative_to(root)}:{fn['name']}" if decl.get('id') in locals_ else 'global')
                key = f"{decl.get('kind')}:{scope}:{decl.get('name')}"
            else:
                key = f"expression:{fn['name']}:{spelling(subject, source)}"
            rows.append({"subject": key, "value": int(literal["value"]), "op": op,
                         "file": str(path.relative_to(root)), "function": fn["name"],
                         "offset": span(literal)[0] if span(literal) else None})
    for node in ast.get('inner', []):
        if node.get('kind') != 'VarDecl' or node.get('loc', {}).get('includedFrom'):
            continue
        if node.get('loc', {}).get('file') and Path(node['loc']['file']).resolve() != path.resolve():
            continue
        for subject, literal, op in constants(node):
            rows.append({'subject': f"VarDecl:global:{node.get('name')}",
                         'value': int(literal['value']), 'op': op,
                         'file': str(path.relative_to(root)), 'function': '',
                         'offset': span(literal)[0] if span(literal) else None})
    return rows


def census_file(path: Path, root: Path) -> list[dict[str, Any]]:
    rows: list[dict[str, Any]] = []
    for target in needed_target_configs(path.read_bytes()):
        for row in census_configuration(path, root, target):
            rows.append({**row, 'configuration': target})
    return rows


def rewrite(path: Path, root: Path, sets: list[dict[str, Any]]) -> tuple[bytes, int, set[str]]:
    source = path.read_bytes()
    relevant = [s for s in sets if str(path.relative_to(root)) in s["files"]]
    if not relevant:
        return source, 0, set()
    edits: dict[tuple[int, int], str] = {}
    headers: set[str] = set()
    for target in needed_target_configs(source):
        ast = parse_clang_ast(path, root, TARGET_DEFINES[target])
        if ast is None:
            raise ValueError(f"clang did not produce an AST for {path} ({target})")
        for fn in functions(ast, path, source):
            for subject, literal, op in constants(fn):
                for spec in relevant:
                    selectors = spec["selectors"]
                    if not any(sel["function"] == fn["name"] and sel["expression"] == spelling(subject, source)
                               and op in sel["operations"] for sel in selectors):
                        continue
                    value = int(literal["value"])
                    match = next((v for v in spec["values"] if v["value"] == value), None)
                    bounds = span(literal)
                    if match and bounds and re.fullmatch(rb"(?:0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*", source[slice(*bounds)]):
                        if bounds in edits and edits[bounds] != match["name"]:
                            raise ValueError(f"conflicting enum sets at {path}:{bounds[0]}")
                        edits[bounds] = match["name"]
                        headers.add(spec["header"])
    for (a, b), name in sorted(edits.items(), reverse=True):
        source = source[:a] + name.encode() + source[b:]
    for header in sorted(headers):
        source = insert_include_bytes(source, header.removeprefix("src/"))
    return source, len(edits), headers


def header_text(spec: dict[str, Any]) -> bytes:
    guard = spec["type"] + "_H"
    if spec.get('kind') == 'flags':
        values = '\n'.join(f"#define {v['name']} {hex(v['value'])}" for v in spec['values'])
        return (f"#ifndef {guard}\n#define {guard}\n\n/* Inferred names; evidence: {spec['evidence']} */\n"
                f"{values}\n\n#endif\n").encode()
    values = ",\n".join(f"    {v['name']} = {hex(v['value'])}" for v in spec["values"])
    return (f"#ifndef {guard}\n#define {guard}\n\n/* Inferred names; evidence: {spec['evidence']} */\n"
            f"typedef enum {spec['type']} {{\n{values}\n}} {spec['type']};\n\n#endif\n").encode()


def revert(root: Path, path: Path) -> None:
    """Restore a rejected file's committed bytes without changing git state."""
    original = subprocess.run(["git", "show", f"HEAD:{path.relative_to(root)}"], cwd=root,
                              capture_output=True, check=True).stdout
    path.write_bytes(original)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--census", action="store_true")
    parser.add_argument("--config", type=Path, default=Path(__file__).with_suffix(".toml"))
    parser.add_argument("paths", nargs="*", type=Path)
    args = parser.parse_args()
    root = find_project_root(Path.cwd())
    paths = args.paths or [root / "src"]
    files = sorted({p.resolve() for entry in paths for p in (entry.rglob("*.c") if entry.is_dir() else [entry])})
    if args.census:
        rows: list[dict[str, Any]] = []
        with ThreadPoolExecutor(max_workers=4) as pool:
            for result in pool.map(lambda p: census_file(p, root), files):
                rows.extend(result)
        groups: dict[str, list[dict[str, Any]]] = defaultdict(list)
        for row in rows:
            groups[row.get("subject", "parse-failed")].append(row)
        ordered = sorted(groups, key=lambda k: (-len({r.get("value") for r in groups[k]}), k))
        print(json.dumps([{ "subject": k, "values": sorted({r['value'] for r in groups[k] if 'value' in r}),
                           "uses": groups[k]} for k in ordered], indent=2))
        return
    specs = tomllib.loads(args.config.read_text())["enums"]
    needed: set[str] = set()
    plans: list[tuple[Path, bytes]] = []
    for path in files:
        output, count, headers = rewrite(path, root, specs)
        if count:
            print(f"{path.relative_to(root)}: {count} literals -> enum names")
            needed.update(headers)
            plans.append((path, output))
    for spec in specs:
        path = root / spec["header"]
        if spec["header"] in needed:
            output = header_text(spec)
            if path.exists() and path.read_bytes() != output:
                raise ValueError(f"refusing to overwrite existing header {path}")
            if not path.exists():
                print(f"{spec['header']}: enum {spec['type']}")
                plans.insert(0, (path, output))
    if args.apply:
        for path, output in plans:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(output)


if __name__ == "__main__":
    main()

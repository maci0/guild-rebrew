"""Remove German ADDRESS anchors from definitions their target does not compile.

usage: uv run --frozen python scripts/de_dedupe_anchors.py [--apply]

`de_bind_twins.py` placed a German anchor above every definition of the bound name; where a file
holds alternative definitions under #if (server / client / Gold), only one is compiled for the
German target. The #if stack above each copy is evaluated with that target's defines (GOLDDETL:
REBREW_GOLDDETL; GOLDDE: REBREW_GOLD, REBREW_GOLDDE; SERVERDE: REBREW_SERVER, REBREW_SERVERDE);
the anchor is kept on the compiled copy and removed from the others. Ambiguous cases are
reported and left alone.
"""

import ast
import re
import sys
from collections import defaultdict
from pathlib import Path

DEFINES: dict[str, set[str]] = {
    "GOLDDETL": {"REBREW_GOLDDETL"},
    "GOLDDE": {"REBREW_GOLD", "REBREW_GOLDDE"},
    "SERVERDE": {"REBREW_SERVER", "REBREW_SERVERDE"},
}
ANCHOR = re.compile(r"^/\* ADDRESS: (GOLDDETL|GOLDDE|SERVERDE) (0x[0-9a-f]+) \*/\n", re.MULTILINE)


def _eval_node(node: ast.expr) -> bool:
    if isinstance(node, ast.Constant) and node.value in (0, 1):
        return bool(node.value)
    if isinstance(node, ast.BoolOp):
        values = [_eval_node(v) for v in node.values]
        return all(values) if isinstance(node.op, ast.And) else any(values)
    if isinstance(node, ast.UnaryOp) and isinstance(node.op, ast.Not):
        return not _eval_node(node.operand)
    msg = f"unsupported preprocessor node: {node!r}"
    raise ValueError(msg)


def evaluate(expr: str, defs: set[str]) -> bool:
    expr = re.sub(r"/\*.*?\*/|//.*", "", expr)
    expr = re.sub(
        r"defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)",
        lambda m: "1" if (m.group(1) or m.group(2)) in defs else "0",
        expr,
    )
    expr = re.sub(r"\b[A-Za-z_]\w*\b", "0", expr)
    # Only 0/1, parentheses and and/or/not survive substitution above, so
    # parse the expression instead of evaluating it.
    tree = ast.parse(
        expr.replace("&&", " and ").replace("||", " or ").replace("!", " not ").strip(),
        mode="eval",
    )
    return _eval_node(tree.body)


def active_lines(text: str, defs: set[str]) -> list[bool]:
    """For each line, whether it is compiled under defs (only this file's conditionals)."""
    stack: list[list[bool]] = []
    out: list[bool] = []
    for line in text.split("\n"):
        m = re.match(r"\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)", line)
        if m:
            kw, rest = m.group(1), m.group(2)
            if kw in ("if", "ifdef", "ifndef"):
                cond = (
                    evaluate(rest, defs)
                    if kw == "if"
                    else ((rest.split()[0] in defs) == (kw == "ifdef"))
                )
                stack.append([cond, cond])  # [current branch active, any branch taken]
            elif kw == "elif":
                taken = stack[-1][1]
                c = (not taken) and evaluate(rest, defs)
                stack[-1] = [c, taken or c]
            elif kw == "else":
                stack[-1] = [not stack[-1][1], True]
            elif kw == "endif":
                stack.pop()
        out.append(all(s[0] for s in stack))
    return out


def main() -> None:
    apply = "--apply" in sys.argv
    where: dict[tuple[str, str], list[tuple[Path, int]]] = defaultdict(list)
    for path in sorted(Path("src").rglob("*.c")):
        text = path.read_text(encoding="latin-1")
        for m in ANCHOR.finditer(text):
            where[(m.group(1), m.group(2))].append((path, m.start()))
    edits: dict[Path, list[int]] = defaultdict(list)
    report: list[tuple[tuple[str, str], list[tuple[str, bool]]]] = []
    for key, sites in sorted(where.items()):
        if len(sites) < 2:
            continue
        mod = key[0]
        status: list[bool] = []
        for path, pos in sites:
            text = path.read_text(encoding="latin-1")
            line = text.count("\n", 0, pos)
            status.append(active_lines(text, DEFINES[mod])[line])
        if sum(status) == 1:
            for (path, pos), act in zip(sites, status, strict=True):
                if not act:
                    edits[path].append(pos)
        else:
            report.append((key, [(str(p), s) for (p, _), s in zip(sites, status, strict=True)]))
    for key, s in report:
        print("left alone:", key, s)
    n = sum(len(v) for v in edits.values())
    print(f"remove {n} inactive anchors in {len(edits)} files")
    if apply:
        for path, poss in edits.items():
            text = path.read_text(encoding="latin-1")
            for pos in sorted(poss, reverse=True):
                end = text.index("\n", pos) + 1
                text = text[:pos] + text[end:]
            path.write_text(text, encoding="latin-1", newline="")


if __name__ == "__main__":
    main()

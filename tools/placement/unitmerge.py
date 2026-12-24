#!/usr/bin/env python3
"""Merge the C files of one original unit into one file.

    uv run --frozen python tools/placement/unitmerge.py plan  UNIT
    uv run --frozen python tools/placement/unitmerge.py merge UNIT [--out FILE]
    uv run --frozen python tools/placement/unitmerge.py apply UNIT --from FILE

UNIT is a path of docs/placement/units.tsv (columns unit, client, first, last, evidence).
`plan` lists the files, the common native order and what contradicts it. `merge` writes one
file: includes, macros, types and declarations once, then the functions in native order. Every
conflict it had to work around is listed; the owning header has to settle it. `apply` takes the
finished FILE as the unit: it removes the old files and moves the rows, link order entries and paths.
"""

import argparse
import collections
import csv
import itertools
import os
import re
import sys
import tomllib
from dataclasses import dataclass, field

import tree_sitter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import csource  # noqa: E402
from csource import CLIENTS, DEFINES, TARGETS, Item, Signature, squeeze  # noqa: E402

UNITS = "docs/placement/units.tsv"
ROWS = "rebrew-functions.toml"
BASE = "src/Develop/"


@dataclass
class Function:
    name: str
    path: str
    addresses: dict[str, int] = field(default_factory=dict)
    sizes: dict[str, int] = field(default_factory=dict)


@dataclass
class Report:
    lines: list[tuple[str, str, str]] = field(default_factory=list)

    def add(self, kind: str, name: str, text: str) -> None:
        if (kind, name, text) not in self.lines:
            self.lines.append((kind, name, text))


def load_rows(path: str = ROWS) -> dict[tuple[str, str], Function]:
    with open(path, "rb") as handle:
        table = tomllib.load(handle)
    out: dict[tuple[str, str], Function] = {}
    for key, row in table.items():
        module, _, address = key.rpartition(".")
        if (
            module not in TARGETS
            or not isinstance(row, dict)
            or not (row.get("file") or "").endswith(".c")
        ):
            continue
        ident = (row["file"], row.get("name") or "")
        entry = out.setdefault(ident, Function(ident[1], ident[0]))
        entry.addresses[module] = int(address, 16)
        entry.sizes[module] = row.get("size") or 0
    return out


def load_ranges(unit: str, path: str) -> dict[str, tuple[int, int]]:
    ranges: dict[str, tuple[int, int]] = {}
    with open(path, encoding="utf-8", newline="") as handle:
        for row in csv.DictReader(handle, delimiter="\t"):
            if row["unit"] == unit:
                if row["client"] in ranges:
                    sys.exit(f"{unit}: two ranges for {row['client']}; one unit is one block")
                ranges[row["client"]] = (int(row["first"], 16), int(row["last"], 16))
    if not ranges:
        sys.exit(f"{unit}: no line in {path}")
    return ranges


def load_evidence(unit: str, path: str) -> str:
    """The evidence of GOLDTL, or of the first client."""
    with open(path, encoding="utf-8", newline="") as handle:
        table = csv.DictReader(handle, delimiter="\t")
        found = {row["client"]: row["evidence"] for row in table if row["unit"] == unit}
    return found.get("GOLDTL") or next(iter(found.values()))


def select(
    rows: dict[tuple[str, str], Function], ranges: dict[str, tuple[int, int]], report: Report
) -> list[Function]:
    """Functions of the unit in their common native order."""
    chosen: list[Function] = []
    where: list[dict[str, int]] = []  # addresses inside the unit
    for function in rows.values():
        inside = {
            t: a
            for t, a in function.addresses.items()
            if t in ranges and ranges[t][0] <= a <= ranges[t][1]
        }
        outside = {t for t in function.addresses if t in ranges} - set(inside)
        if not inside:
            continue
        text = " ".join(f"{t} 0x{function.addresses[t]:08x}" for t in sorted(outside))
        # LINK folds equal bodies of GOLD, GOLDDE and GOLDDETL into one address; GOLDTL keeps each
        if "GOLDTL" in outside:
            report.add("FOLDED", function.name, f"belongs to another unit: {text}")
            continue
        if outside:
            kind = "FOLDED" if "GOLDTL" in inside else "RANGE"
            report.add(kind, function.name, "outside the unit in " + text)
        chosen.append(function)
        where.append(inside)
    before: dict[int, set[int]] = collections.defaultdict(set)
    for client in ranges:
        chain = sorted((a[client], i) for i, a in enumerate(where) if client in a)
        for (_, a), (_, b) in itertools.pairwise(chain):
            if a != b:
                before[b].add(a)
    key = lambda i: min(
        (TARGETS.index(t) != 2, a) for t, a in chosen[i].addresses.items()
    )  # noqa: E731
    left, out = set(range(len(chosen))), []
    while left:
        ready = [i for i in left if not before[i] & left]
        if not ready:
            names = ", ".join(sorted(chosen[i].name for i in left)[:12])
            report.add(
                "ORDER",
                unit_names(chosen, left),
                "the clients disagree about the order of: " + names,
            )
            ready = [min(left, key=key)]
        pick = min(ready, key=key)
        left.remove(pick)
        out.append(chosen[pick])
    return out


def unit_names(functions: list[Function], indexes: set[int]) -> str:
    return functions[min(indexes)].name


# types ----------------------------------------------------------------------------------------------------------------

_SHORT = {
    "unsignedint": "uint",
    "unsigned": "uint",
    "unsignedchar": "uchar",
    "unsignedshort": "ushort",
}
_NARROW = {"char", "uchar", "short", "ushort", "signedchar", "BYTE", "WORD"}


def plain(kind: str) -> str:
    text = re.sub(r"\b(const|struct|union|enum|register|volatile|extern|static)\b", "", kind)
    stars = text[len(text.rstrip("* ")) :].replace(" ", "")
    base = re.sub(r"\s+", "", text.rstrip("* "))
    return _SHORT.get(base, base) + stars


def register_class(kind: str) -> str:
    text = plain(kind)
    if text.endswith("*") or text.endswith("]"):
        return "pointer"
    if text in ("float", "double", "void"):
        return text
    return "narrow" if text in _NARROW else "word"


def same_signature(a: Signature, b: Signature) -> bool:
    return plain(a.returns) == plain(b.returns) and [plain(p) for p in a.params] == [
        plain(p) for p in b.params
    ]


def composes(a: Signature, b: Signature) -> bool:
    """C89 compatible: an empty parameter list goes with promoted parameters."""
    if plain(a.returns) != plain(b.returns):
        return False
    if a.params and b.params:
        return [plain(p) for p in a.params] == [plain(p) for p in b.params]
    full = a.params or b.params
    return all(register_class(p) not in ("narrow", "float") and p != "..." for p in full)


# what the headers say -------------------------------------------------------------------------------------------------


class Known:
    """Names in force, each with the targets that see it."""

    def __init__(self) -> None:
        self.table: dict[tuple[str, str], list[Item]] = collections.defaultdict(list)

    def add(self, item: Item) -> None:
        self.table[self.space(item), item.name].append(item)

    @staticmethod
    def space(item: Item) -> str:
        return {"func": "name", "proto": "name", "extern": "name", "data": "name"}.get(
            item.kind, item.kind
        )

    def find(self, item: Item) -> list[Item]:
        return [
            i for i in self.table.get((self.space(item), item.name), []) if i.targets & item.targets
        ]

    def get(self, space: str, name: str, targets: frozenset[str]) -> list[Item]:
        return [i for i in self.table.get((space, name), []) if i.targets & targets]


_CACHE: dict[str, list[Item]] = {}


def parsed(path: str) -> list[Item]:
    if path not in _CACHE:
        _CACHE[path] = csource.parse(path)
    return _CACHE[path]


def scan(path: str, targets: frozenset[str], known: Known, seen: dict[str, frozenset[str]]) -> None:
    targets = targets - seen.get(path, frozenset())
    if not targets:
        return
    seen[path] = seen.get(path, frozenset()) | targets
    for item in parsed(path):
        here = item.targets & targets
        if not here:
            continue
        if item.kind == "include":
            inner = csource.resolve(item.name, path)
            if inner:
                scan(inner, here, known, seen)
        elif item.kind == "undef":
            for old in known.get("define", item.name, here):
                old.targets = old.targets - here
        else:
            known.add(item.with_targets(here))


# rewriting ------------------------------------------------------------------------------------------------------------


def identifiers(text: str) -> set[str]:
    text = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', " ", csource.strip_comments(text))
    return set(re.findall(r"\b[A-Za-z_]\w*", text))


def rename(text: str, old: str, new: str) -> str:
    parts = re.split(r'("(?:\\.|[^"\\\n])*"|/\*.*?\*/)', text, flags=re.S)
    pattern = re.compile(r"(?<![\w.])(?<!->)%s\b" % re.escape(old))
    return "".join(p if i % 2 else pattern.sub(new, p) for i, p in enumerate(parts))


def spaced(kind: str) -> str:
    """`char**` as the project writes it in a cast."""
    kind = re.sub(r"\s+", " ", kind).strip()
    return kind


@dataclass
class Local:
    """How one file spells names that the unit declares differently."""

    calls: dict[str, tuple[Signature, Signature]] = field(default_factory=dict)
    variables: dict[str, tuple[str, str]] = field(default_factory=dict)  # local type, type in force


def cast_variable(name: str, mine: str, other: str) -> str:
    source = name if other.endswith("]") else "&" + name
    if mine.endswith("]"):
        inner = mine[: mine.index("[")]
        rest = mine[mine.index("]") + 1 :]
        return f"(({spaced(inner)}{'(*)' + rest if rest else '*'}) {source})"
    return f"(*({spaced(mine)}*) {source})"


def through(mine: Signature, other: Signature, given: int, used: bool) -> bool:
    """The two signatures pass or return a value in another way, which no cast of a value expresses."""
    if used and plain(mine.returns) != plain(other.returns):
        if not {register_class(mine.returns), register_class(other.returns)} <= {"word", "pointer"}:
            return True
    fixed = [p for p in other.params if p not in ("...", "void")]
    if other.params and given != len(fixed) and not ("..." in other.params and given >= len(fixed)):
        return True
    for index in range(given):
        p = (
            mine.params[index]
            if index < len(mine.params) and "..." not in mine.params[: index + 1]
            else ""
        )
        q = fixed[index] if index < len(fixed) else ""
        a, b = (register_class(k) if k else "word" for k in (p, q))
        if a != b and not {a, b} <= {"word", "pointer"}:
            return True
    return False


def neutral(call: tree_sitter.Node) -> bool:
    """The value is only stored, passed on or compared with zero, so word and pointer give the same code."""
    parent = call.parent
    if parent.type in (
        "assignment_expression",
        "init_declarator",
        "argument_list",
        "return_statement",
        "cast_expression",
    ):
        return True
    if parent.type == "unary_expression" and parent.children[0].type == "!":
        return True
    if parent.type == "parenthesized_expression" and parent.parent.type in (
        "if_statement",
        "while_statement",
    ):
        return True
    if parent.type == "binary_expression" and parent.children[1].type in ("==", "!="):
        return b"0" in (parent.children[0].text, parent.children[2].text)
    return False


def rewrite(item: Item, local: Local, report: Report) -> str:
    """The function with casts where its file saw another declaration."""
    if not local.calls and not local.variables:
        return item.text
    code = item.text.encode()
    root = csource._PARSER.parse(csource.mask(code)).root_node
    edits: list[tuple[int, int, str]] = []
    shadow: set[str] = set()

    def collect(node: tree_sitter.Node) -> None:
        if (
            node.type in ("parameter_declaration", "declaration")
            and node.parent
            and node.parent.type != "translation_unit"
        ):
            for declarator in node.children_by_field_name("declarator"):
                shadow.add(csource.declared_name(declarator))
        for child in node.children:
            collect(child)

    def visit(node: tree_sitter.Node) -> None:
        if node.type == "call_expression":
            function = node.child_by_field_name("function")
            name = function.text.decode()
            if function.type == "identifier" and name in local.calls and name not in shadow:
                mine, other = local.calls[name]
                parent = node.parent
                a, b = register_class(mine.returns), register_class(other.returns)
                given = [
                    n
                    for n in node.child_by_field_name("arguments").named_children
                    if n.type != "comment"
                ]
                if through(mine, other, len(given), parent.type != "expression_statement"):
                    edits.append(
                        (
                            function.start_byte,
                            function.end_byte,
                            f"(({mine.returns}(*)({', '.join(mine.params)})) {name})",
                        )
                    )
                    report.add(
                        "CALL",
                        name,
                        f"{item.name} calls it as {show(mine)}, the unit declares {show(other)}",
                    )
                    for child in node.children:
                        visit(child)
                    return
                if (
                    plain(mine.returns) != plain(other.returns)
                    and parent.type != "expression_statement"
                ):
                    if {a, b} <= {"word", "pointer"}:
                        if not neutral(node):
                            edits.append(
                                (node.start_byte, node.start_byte, f"(({spaced(mine.returns)}) ")
                            )
                            edits.append((node.end_byte, node.end_byte, ")"))
        elif node.type == "identifier":
            name = node.text.decode()
            if name in local.variables and name not in shadow:
                mine, other = local.variables[name]
                parent = node.parent
                if parent.type == "pointer_expression" and parent.children[0].type == "&":
                    if not mine.endswith("]") and parent.parent.type != "cast_expression":
                        edits.append(
                            (parent.start_byte, parent.end_byte, f"(({spaced(mine)}*) &{name})")
                        )
                else:
                    edits.append((node.start_byte, node.end_byte, cast_variable(name, mine, other)))
        for child in node.children:
            visit(child)

    collect(root)
    for name in shadow & set(local.variables):
        report.add("SHADOW", name, f"{item.name} has a local of this name")
    visit(root)
    for start, end, text in sorted(edits, key=lambda e: (e[0], e[1]), reverse=True):
        code = code[:start] + text.encode() + code[end:]
    return code.decode()


# target sets as preprocessor conditions -------------------------------------------------------------------------------


def _conditions() -> list[tuple[str, frozenset[str]]]:
    macros = ("REBREW_GOLD", "REBREW_GOLDDETL", "REBREW_GOLDDE", "REBREW_SERVER", "REBREW_SERVERDE")
    atoms = []
    for macro in macros:
        on = frozenset(t for t in TARGETS if macro in DEFINES[t])
        atoms += [(f"defined({macro})", on), (f"!defined({macro})", frozenset(TARGETS) - on)]
    out = list(atoms)
    for size in (2, 3):
        for group in itertools.combinations(atoms, size):
            out.append(
                (" && ".join(a for a, _ in group), frozenset.intersection(*(s for _, s in group)))
            )
            out.append((" || ".join(a for a, _ in group), frozenset.union(*(s for _, s in group))))
    return out


CONDITIONS = _conditions()


def condition(targets: frozenset[str], domain: frozenset[str]) -> str:
    """Shortest condition that selects `targets` out of `domain`; empty for all."""
    if targets >= domain:
        return ""
    for text, selected in CONDITIONS:
        if selected & domain == targets & domain:
            return text
    alone = [next(c for c, s in CONDITIONS if s & domain == {t}) for t in sorted(targets & domain)]
    return " || ".join(f"({c})" for c in alone)


# the merge ------------------------------------------------------------------------------------------------------------


@dataclass
class Options:
    domain: frozenset[str]
    unused: bool  # GOLDTL functions without a twin stay visible in every client


class Merger:
    def __init__(
        self, unit: str, functions: list[Function], options: Options, report: Report
    ) -> None:
        self.unit, self.functions, self.options, self.report = unit, functions, options, report
        self.domain = options.domain
        self.files = list(dict.fromkeys(f.path for f in functions))
        self.rank = {(f.path, f.name): i for i, f in enumerate(functions)}
        self.serves = {  # the servers that compile each file
            p: frozenset(t for (q, _), f in ROWS_ALL.items() if q == p for t in f.addresses)
            - CLIENTS
            for p in self.files
        }
        self.known = Known()
        self.headers: list[Item] = []
        self.removed: dict[str, frozenset[str]] = {}  # header macros that hold for some files only
        self.wrapped: dict[str, list[Item]] = collections.defaultdict(
            list
        )  # and the files that had them
        self.helpers: dict[str, list[tuple[str, frozenset[str]]]] = collections.defaultdict(list)
        self.top: dict[str, list[Item]] = {"define": [], "type": [], "name": []}
        self.blocks: list[tuple[int, int, str, frozenset[str]]] = (
            []
        )  # rank, position, text, targets

    def run(self) -> str:
        items = {p: [i for i in parsed(p) if i.targets & self.domain] for p in self.files}
        self.order_headers(items)
        seen: dict[str, frozenset[str]] = {}
        for header in self.headers:
            path = csource.resolve(header.name, "src/x.c")
            if path:
                scan(path, header.targets, self.known, seen)
        self.header_macros(items)
        # the definitions of the unit are the first word about its own functions
        for path, content in items.items():
            for item in content:
                if item.kind == "func" and (
                    (path, item.name) in self.rank
                    or (path == BASE + self.unit and self.stays(path, item.name))
                ):
                    self.define(item)
        for path, content in items.items():
            for item in content:
                if item.kind == "data" and any(
                    i.kind in ("extern", "data") and i.name == item.name
                    for p, c in items.items()
                    if p != path
                    for i in c
                ):
                    self.keep(item.with_targets(item.targets & self.domain))
        for path, content in items.items():
            self.file(path, content, items)
        self.forward(items)
        return self.write()

    def forward(self, items: dict[str, list[Item]]) -> None:
        """A prototype for each function of the unit that is used above its definition and nowhere declared."""
        first: dict[str, int] = {}
        for (path, name), rank in self.rank.items():
            for item in items[path]:
                if item.kind == "func" and item.name == name:
                    for word in identifiers(item.text):
                        first[word] = min(rank, first.get(word, rank))
        for (path, name), rank in self.rank.items():
            for item in items[path]:
                if item.kind != "func" or item.name != name or first.get(name, rank) >= rank:
                    continue
                here = item.targets & self.domain
                have = [o for o in self.known.get("name", name, here) if o.kind == "proto"]
                if have and frozenset().union(*(o.targets for o in have)) >= here:
                    continue
                head = csource.strip_comments(item.text[: item.body - item.start]).strip()
                self.top["name"].append(
                    Item("proto", name, re.sub(r"\s+", " ", head) + ";", here, sig=item.sig)
                )

    def order_headers(self, items: dict[str, list[Item]]) -> None:
        targets: dict[str, frozenset[str]] = {}
        after: dict[str, set[str]] = collections.defaultdict(set)
        for path, content in items.items():
            line: list[str] = []
            for item in content:
                if item.kind != "include":
                    continue
                name = item.name
                found = csource.resolve(name, path)
                if name.startswith('"') and not found:
                    self.report.add("INCLUDE", name, f"not found from {path}")
                if found:
                    name = '"%s"' % found.removeprefix("src/")
                    if found == BASE + self.unit:
                        continue
                    if found.endswith(".c"):
                        self.report.add("INCLUDE", name, f"{path} includes a C file")
                targets[name] = targets.get(name, frozenset()) | (item.targets & self.domain)
                for earlier in line:
                    if (
                        earlier != name
                        and earlier not in after.get(name, ())
                        and name not in after[earlier]
                    ):
                        after[name].add(earlier)
                line.append(name)
        left = list(targets)
        while left:
            pick = next((n for n in left if n.startswith("<") and not after[n] & set(left)), None)
            pick = pick or next((n for n in left if not after[n] & set(left)), left[0])
            left.remove(pick)
            self.headers.append(Item("include", pick, "#include " + pick, targets[pick]))

    def header_macros(self, items: dict[str, list[Item]]) -> None:
        """A macro of a header that a file did not include replaces that file's names."""
        macros = {n for (space, n) in self.known.table if space == "define"}
        visible: dict[str, Known] = {}
        for path, content in items.items():
            own = Known()
            seen: dict[str, frozenset[str]] = {}
            for item in content:
                if item.kind == "include" and (found := csource.resolve(item.name, path)):
                    scan(found, item.targets & self.domain, own, seen)
            visible[path] = own
            words = set().union(
                *(identifiers(i.text) for i in content if i.kind != "include"), set()
            )
            for name in sorted(words & macros):
                if not own.table.get(("define", name)) and not any(
                    i.kind == "define" and i.name == name for i in content
                ):
                    origin = self.known.table["define", name][0]
                    if not origin.path.startswith("<"):
                        self.removed[name] = frozenset().union(
                            *(o.targets for o in self.known.table["define", name])
                        )
                    self.report.add(
                        "HEADER-MACRO", name, f"{path} uses the name without {origin.path}"
                    )
        for name in self.removed:
            for path, own in visible.items():
                self.wrapped[path] += own.table.get(("define", name), [])
            self.known.table.pop(("define", name))

    def define(self, item: Item) -> None:
        for old in self.known.find(item):
            if (
                old.kind in ("proto", "func")
                and old.sig
                and item.sig
                and not composes(old.sig, item.sig)
            ):
                self.report.add(
                    "DEFINITION",
                    item.name,
                    f"defined as {show(item.sig)}, {old.path} declares {show(old.sig)}",
                )
                return
            if old.kind == "proto":
                return
        if item.sig:
            self.known.add(item)

    def file(self, path: str, content: list[Item], items: dict[str, list[Item]]) -> None:
        suffix = next(i.name for i in content if i.kind == "func" and (path, i.name) in self.rank)
        local = Local()
        names: dict[str, str] = {}
        scoped = list(self.wrapped[path])  # macros in force only around the functions of this file
        others = [i for p, c in items.items() if p != path for i in c]
        for item in content:
            if (
                item.kind == "func"
                and (path, item.name) not in self.rank
                and not self.stays(path, item.name)
            ):
                clash = [
                    t
                    for t, on in self.helpers[item.name]
                    if on & item.targets and t != squeeze(item.text)
                ]
                if clash or any(p != path and n == item.name for p, n in self.rank):
                    names[item.name] = f"{item.name}_{suffix}"
                    self.report.add(
                        "HELPER",
                        item.name,
                        f"{path} has another body; written as {names[item.name]}",
                    )
            if item.kind not in ("type", "define"):
                continue
            if item.kind == "define" and squeeze(item.text) in {
                squeeze(o.text) for o in self.known.find(item)
            }:
                continue
            clash = [
                o
                for o in self.known.find(item)
                if squeeze(o.text) != squeeze(item.text) or o.pack != item.pack
            ]
            if item.kind == "define" and not clash:
                same = {
                    squeeze(o.text) for o in others if o.kind == "define" and o.name == item.name
                }
                used = any(o.kind != "define" and item.name in identifiers(o.text) for o in others)
                if used and same != {squeeze(item.text)}:
                    clash = [item]
            if clash and item.kind == "define":
                scoped.append(item)
                origin = "names in other files" if clash[0] is item else clash[0].path
                self.report.add(
                    "MACRO",
                    item.name,
                    f"{path} differs from {origin}; defined around its functions only",
                )
            elif clash:
                bare = item.name.split()[-1]
                names[bare] = f"{bare}_{suffix}"
                self.report.add(
                    "TYPE",
                    item.name,
                    f"{path} differs from {clash[0].path}; written as {names[bare]}",
                )

        def fixed(text: str) -> str:
            for old, new in names.items():
                text = rename(text, old, new)
            return text

        def around(text: str) -> tuple[str, str]:
            """Definitions and #undef lines of the scoped macros a piece of code uses."""
            words, used = identifiers(text), []
            while more := [m for m in scoped if m.name in words and m not in used]:
                used += more
                words |= set().union(*(identifiers(m.text) for m in more))
            head = tail = ""
            for macro in (m for m in scoped if m in used):
                test = condition(macro.targets & self.domain, self.domain)
                hidden = self.known.get("define", macro.name, macro.targets)
                lines = ["#undef " + macro.name] * bool(hidden) + [
                    "\n".join([*macro.lead, macro.text])
                ]
                back = ["#undef " + macro.name] + [o.text for o in hidden[:1]]
                head += "\n".join([f"#if {test}", *lines, "#endif"] if test else lines) + "\n"
                tail = "\n" + "\n".join([f"#if {test}", *back, "#endif"] if test else back) + tail
            return head, tail

        optimize: list[str] = []
        pending: list[Item] = []
        last = 0
        for item in content:
            here = item.targets & self.domain
            if item in scoped or (
                item.kind == "undef" and any(m.name == item.name for m in scoped)
            ):
                continue
            if item.kind == "include":
                continue
            if (
                item.name.split()
                and item.name.split()[-1] in names
                and item.kind in ("type", "define")
            ):
                item = Item(
                    item.kind,
                    fixed(item.name),
                    fixed(item.text),
                    here,
                    item.lead,
                    path=path,
                    pack=item.pack,
                )
            else:
                item = Item(
                    item.kind,
                    item.name,
                    fixed(item.text),
                    here,
                    item.lead,
                    item.sig,
                    item.start,
                    item.body,
                    path,
                    item.pack,
                    item.type,
                )
            if item.kind in ("type", "define"):
                if not self.covered(item):
                    self.keep(item)
            elif item.kind == "proto":
                self.prototype(item, local)
            elif item.kind == "extern":
                self.variable(item, local)
            elif item.kind == "pragma" and "intrinsic" in item.text:
                self.report.add("PRAGMA", "intrinsic", f"{path}: dropped, /O2 has it")
            elif item.kind == "pragma" and (
                match := re.search(r"optimize\(\s*\"(\w*)\"\s*,\s*(\w+)", item.text)
            ):
                letters, state = match.groups()
                if letters == "" and state == "on":
                    optimize.clear()
                else:
                    optimize.append(item.text)
            elif item.kind == "func":
                rank = self.rank.get((path, item.name))
                if rank is None and self.stays(path, item.name):
                    if path != BASE + self.unit:
                        self.report.add("RANGE", item.name, f"stays in {path}: outside the unit")
                        pending.clear()
                        continue
                    # the unit replaces this file, so the function keeps its place behind its neighbour
                    self.report.add("GUEST", item.name, "outside the unit, kept in its file")
                    rank = last
                if rank is None:
                    held = [on for t, on in self.helpers[item.name] if t == squeeze(item.text)]
                    if not held or not frozenset().union(*held) >= here:
                        self.helpers[item.name].append((squeeze(item.text), here))
                        pending.append(item)
                    continue
                last = rank
                rows = frozenset(ROWS_ALL[path, item.name].addresses)
                # a server compiles its whole file, also the functions it has no row for
                targets = here & (rows | self.serves[path])
                if self.options.unused and rows & CLIENTS == {"GOLDTL"}:
                    targets = here & (CLIENTS | self.serves[path])
                text = rewrite(item, local, self.report)
                head, tail = around(text)
                for part in pending:
                    body = rewrite(part, local, self.report) if part.kind == "func" else part.text
                    self.blocks.append(
                        (rank, len(self.blocks), "\n".join([*part.lead, body]), part.targets)
                    )
                pending.clear()
                if optimize:
                    head = "\n".join(optimize) + "\n" + head
                    tail += '\n#pragma optimize("", on)'
                self.blocks.append(
                    (rank, len(self.blocks), head + "\n".join([*item.lead, text]) + tail, targets)
                )
            elif item.kind == "comment":
                self.report.add(
                    "COMMENT", path, "comment at the end of the file: " + squeeze_comment(item.text)
                )
            else:
                if item.kind in ("raw", "undef", "pragma"):
                    self.report.add(
                        item.kind.upper(), item.name, f"{path}: kept in place: {item.text[:60]!r}"
                    )
                if item.kind == "data":
                    if self.covered(item):
                        continue
                    if any(
                        o.kind in ("extern", "data") and o.name == item.name for o in others
                    ) or self.known.find(item):
                        self.keep(item)
                        continue
                    self.known.add(item)
                pending.append(item)
        for part in pending:
            self.report.add("REST", part.name, f"{path}: nothing follows it: {part.text[:60]!r}")
            self.blocks.append(
                (
                    len(self.functions),
                    len(self.blocks),
                    "\n".join([*part.lead, part.text]),
                    part.targets,
                )
            )

    @staticmethod
    def stays(path: str, name: str) -> bool:
        return (path, name) in ROWS_ALL

    def covered(self, item: Item) -> bool:
        have = [o for o in self.known.find(item) if squeeze(o.text) == squeeze(item.text)]
        return bool(have) and frozenset().union(*(o.targets for o in have)) >= item.targets

    def keep(self, item: Item) -> None:
        space = Known.space(item)
        for old in self.top[space]:
            if (
                old.name == item.name
                and squeeze(old.text) == squeeze(item.text)
                and old.kind == item.kind
            ):
                old.targets = old.targets | item.targets
                self.known.add(item)
                return
        self.top[space].append(item)
        self.known.add(item)

    def prototype(self, item: Item, local: Local) -> None:
        found = [o for o in self.known.find(item) if o.sig]
        clash = [o for o in found if not composes(o.sig, item.sig)]
        if clash:
            other = clash[0]
            local.calls[item.name] = (item.sig, other.sig)
            self.report.add(
                "PROTOTYPE",
                item.name,
                f"{show(item.sig)} in {item.path}, {show(other.sig)} in {other.path}",
            )
            return
        full = [o for o in found if o.sig.params or not item.sig.params]
        headers = [o for o in found if o.path.endswith(".h")]
        covered = frozenset().union(*(o.targets for o in found)) if found else frozenset()
        if headers and full and covered >= item.targets:
            return
        if any(o in self.top["name"] for o in full) and covered >= item.targets:
            return
        self.keep(item)

    def variable(self, item: Item, local: Local) -> None:
        found = self.known.find(item)
        for other in found:
            if other.sig:
                self.report.add(
                    "VARIABLE", item.name, f"variable in {item.path}, function in {other.path}"
                )
                return
            if same_variable(other.type, item.type):
                continue
            local.variables[item.name] = (item.type, other.type)
            self.report.add(
                "VARIABLE", item.name, f"{item.type} in {item.path}, {other.type} in {other.path}"
            )
            return
        if found and frozenset().union(*(o.targets for o in found)) >= item.targets:
            return
        self.keep(item)

    def write(self) -> str:
        out: list[str] = []
        guard = ""

        def emit(text: str, targets: frozenset[str], gap: bool) -> None:
            nonlocal guard
            wanted = condition(targets & self.domain, self.domain)
            if wanted != guard:
                if guard:
                    out.append("#endif")
                if wanted:
                    out.append(("" if not out or not out[-1] else "\n") + f"#if {wanted}")
                guard = wanted
            out.append(text + ("\n" if gap else ""))

        def close() -> None:
            nonlocal guard
            if guard:
                out.append("#endif")
            guard = ""
            if out and out[-1]:
                out.append("")

        out.append("/* clang-format off */")
        for header in self.headers:
            emit(header.text, header.targets, False)
        if guard:
            out.append("#endif")
            guard = ""
        for name, targets in self.removed.items():
            emit("#undef " + name, targets, False)
        if guard:
            out.append("#endif")
            guard = ""
        out.append("/* clang-format on */\n")
        for space in ("define", "type", "name"):
            pack = ""
            for item in self.top[space]:
                if space == "type" and item.pack != pack:
                    if pack:
                        out.append("#pragma pack(pop)")
                    if item.pack:
                        out.append(f"#pragma pack(push, {item.pack})")
                    pack = item.pack
                emit("\n".join([*item.lead, item.text]), item.targets, space == "type")
            close()
            if pack:
                out.append("#pragma pack(pop)\n")
        for _, _, text, targets in sorted(self.blocks, key=lambda b: b[:2]):
            emit(text, targets, True)
        close()
        return re.sub(r"\n{3,}", "\n\n", "\n".join(out)).rstrip("\n") + "\n"


def squeeze_comment(text: str) -> str:
    return re.sub(r"\s+", " ", text)[:80]


def show(sig: Signature) -> str:
    return f"{sig.returns}({', '.join(sig.params)})"


def same_variable(a: str, b: str) -> bool:
    if a.endswith("]") != b.endswith("]"):
        return False
    base = lambda t: plain(re.sub(r"\[.*", "", t))  # noqa: E731
    inner = lambda t: t[t.index("]") + 1 :] if "[" in t else ""  # noqa: E731
    return base(a) == base(b) and inner(a) == inner(b)


ROWS_ALL: dict[tuple[str, str], Function] = {}


def main() -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("command", choices=("plan", "merge", "apply"))
    parser.add_argument("unit")
    parser.add_argument("--units", default=UNITS)
    parser.add_argument("--out", help="write here instead of src/Develop/UNIT")
    parser.add_argument("--from", dest="source", help="apply: the finished unit file")
    parser.add_argument(
        "--unused", action="store_true", help="compile functions only GOLDTL kept in every client"
    )
    options = parser.parse_args()
    report = Report()
    ranges = load_ranges(options.unit, options.units)
    ROWS_ALL.update(load_rows())
    functions = select(ROWS_ALL, ranges, report)
    domain = frozenset().union(*(f.addresses for f in functions))
    # a server that compiles the present file of this name also compiles the unit
    domain |= {
        t for (p, _), f in ROWS_ALL.items() if p == BASE + options.unit for t in f.addresses
    } - CLIENTS
    if options.command == "plan":
        for function in functions:
            places = " ".join(f"{t}:{a:x}" for t, a in sorted(function.addresses.items()))
            print(f"{function.name}\t{function.path}\t{places}")
    elif options.command == "apply":
        import unitapply

        with open(
            options.source or sys.exit("apply needs --from FILE"), encoding="utf-8"
        ) as handle:
            text = handle.read()
        paths = {f.path for f in functions}
        names = {(f.path, f.name) for f in functions}
        left = {key for key in ROWS_ALL if key[0] in paths and key not in names}
        moved = [(f.name, f.path, f.addresses) for f in functions]
        for note in unitapply.apply(
            options.unit, text, moved, left, load_evidence(options.unit, options.units)
        ):
            print(note)
        return 0
    else:
        text = Merger(options.unit, functions, Options(domain, options.unused), report).run()
        target = options.out or BASE + options.unit
        os.makedirs(os.path.dirname(target) or ".", exist_ok=True)
        with open(target, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
        files = len({f.path for f in functions})
        print(f"{target}: {len(functions)} functions from {files} files")
    for kind, name, text in sorted(report.lines):
        print(f"{kind}\t{name}\t{text}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())

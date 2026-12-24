"""Top level items of a project C file, each with the targets it is compiled for."""

import os
import re
from dataclasses import dataclass, field, replace

import tree_sitter
import tree_sitter_c

DEFINES = {
    "GOLD": {"REBREW_GOLD"},
    "GOLDDE": {"REBREW_GOLD", "REBREW_GOLDDE"},
    "GOLDTL": set(),
    "GOLDDETL": {"REBREW_GOLDDETL"},
    "SERVER": {"REBREW_SERVER", "REBREW_LEGACY_SERVER_LAYOUT"},
    "SERVERDE": {"REBREW_SERVER", "REBREW_SERVERDE"},
}
TARGETS = tuple(DEFINES)
ALL = frozenset(TARGETS)
CLIENTS = frozenset(("GOLD", "GOLDDE", "GOLDTL", "GOLDDETL"))
_PARSER = tree_sitter.Parser(tree_sitter.Language(tree_sitter_c.language()))
_CALLING = rb"__stdcall|__cdecl|__fastcall|__inline|WINAPI|CALLBACK|__declspec\s*\(\s*\w+(?:\s*\([^)]*\))?\s*\)"


@dataclass(frozen=True)
class Signature:
    name: str
    returns: str
    params: tuple[str, ...]  # () is an empty list, ("void",) no parameters


@dataclass
class Item:
    kind: str  # include define undef pragma type proto extern data func raw
    name: str
    text: str  # as written, without the comments in front
    targets: frozenset[str]
    lead: list[str] = field(default_factory=list)
    sig: Signature | None = None
    start: int = 0
    body: int = 0  # offset of the function body
    path: str = ""
    pack: str = ""  # argument of the pragma pack in force
    type: str = ""  # type of a variable, "[]" at the end for arrays

    def with_targets(self, targets: frozenset[str]) -> "Item":
        return replace(self, targets=targets)


# strings, characters and comments
_TOKENS = re.compile(r""""(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])+'|/\*.*?\*/""", re.S)
_TOKENS_B = re.compile(_TOKENS.pattern.encode(), re.S)


def strip_comments(text: str) -> str:
    """Blank for each comment; a /* inside a string is text."""
    return _TOKENS.sub(lambda m: " " if m[0][0] == "/" else m[0], text)


def squeeze(text: str) -> str:
    """Text without comments and layout, for comparison."""
    text = re.sub(r"\s+", " ", strip_comments(text)).strip()
    return re.sub(r" ?([^\w\s\"']) ?", r"\1", text)


def mask(source: bytes) -> bytes:
    """Blank what the C grammar does not know, with every offset unchanged."""

    def blank(match: re.Match[bytes]) -> bytes:
        return re.sub(rb"[^\n]", b" ", match[0])

    # the grammar ends the body of a macro at /*, even inside a string
    source = _TOKENS_B.sub(
        lambda m: m[0] if m[0][:1] == b"/" else m[0].replace(b"/*", b"  "), source
    )
    source = re.sub(rb"__asm\s*\{[^}]*\}", blank, source)
    source = re.sub(rb"__asm\b[^\n]*", blank, source)
    return re.sub(rb"\b(?:%s)" % _CALLING, blank, source)


def holds(condition: str, defines: set[str]) -> bool:
    """Value of a conditional line; names that are not a target define are undefined."""
    line = strip_comments(condition).replace("\\\n", " ").strip()
    if match := re.match(r"#\s*ifdef\s+(\w+)", line):
        return match[1] in defines
    if match := re.match(r"#\s*ifndef\s+(\w+)", line):
        return match[1] not in defines
    text = re.sub(r"^#\s*(?:el)?if", "", line)
    tokens = re.findall(
        r"defined\s*\(\s*\w+\s*\)|defined\s+\w+|\w+|&&|\|\||==|!=|>=|<=|[!()<>]", text
    )
    position = 0

    def atom() -> int:
        nonlocal position
        token = tokens[position]
        position += 1
        if token == "!":
            return int(not atom())
        if token == "(":
            value = either()
            position += 1
            return value
        if token.startswith("defined"):
            return int(re.sub(r"defined|[()\s]", "", token) in defines)
        return int(token, 0) if token[0].isdigit() else 0

    def compare() -> int:
        nonlocal position
        left = atom()
        while position < len(tokens) and tokens[position] in ("==", "!=", ">=", "<=", "<", ">"):
            operator = tokens[position]
            position += 1
            right = atom()
            left = int(
                {
                    "==": left == right,
                    "!=": left != right,
                    ">=": left >= right,
                    "<=": left <= right,
                    "<": left < right,
                    ">": left > right,
                }[operator]
            )
        return left

    def both() -> int:
        nonlocal position
        value = compare()
        while position < len(tokens) and tokens[position] == "&&":
            position += 1
            value = compare() & value
        return value

    def either() -> int:
        nonlocal position
        value = both()
        while position < len(tokens) and tokens[position] == "||":
            position += 1
            value = both() | value
        return value

    return bool(either())


def declared_name(node: tree_sitter.Node | None) -> str:
    while node is not None and node.type not in (
        "identifier",
        "type_identifier",
        "field_identifier",
    ):
        inner = node.child_by_field_name("declarator")
        if inner is None:
            inner = next(
                (
                    c
                    for c in node.children
                    if c.type.endswith("declarator") or c.type in ("identifier", "type_identifier")
                ),
                None,
            )
        node = inner
    return node.text.decode() if node is not None and node.text else ""


def _type_text(node: tree_sitter.Node, declarator: tree_sitter.Node | None) -> str:
    words = [
        c.text.decode()
        for c in node.children
        if c.type not in ("storage_class_specifier", "comment", "type_qualifier", ";", ",", "=")
        and (declarator is None or c.end_byte <= declarator.start_byte)
    ]
    return re.sub(r"\s+", " ", " ".join(words)).strip()


def first_constant(node: tree_sitter.Node) -> tree_sitter.Node | None:
    body = node.child_by_field_name("body")
    first = body.named_children[0] if body and body.named_children else None
    return first.child_by_field_name("name") if first and first.type == "enumerator" else None


def signature(node: tree_sitter.Node) -> Signature | None:
    """Name, result and parameter types of a prototype or a definition."""
    outer = declarator = node.child_by_field_name("declarator")
    stars = ""
    while declarator is not None and declarator.type == "pointer_declarator":
        stars += "*"
        declarator = declarator.child_by_field_name("declarator")
    if declarator is None or declarator.type != "function_declarator":
        return None
    if declarator.child_by_field_name("declarator").type != "identifier":
        return None
    params: list[str] = []
    for param in declarator.child_by_field_name("parameters").named_children:
        if param.type == "comment":
            continue
        if param.type == "variadic_parameter":
            params.append("...")
            continue
        inner = param.child_by_field_name("declarator")
        text = _type_text(param, inner)
        depth = 0
        while inner is not None and "declarator" in inner.type:
            if inner.type in ("function_declarator", "abstract_function_declarator"):
                text += "()"
            elif "parenthesized" not in inner.type:
                depth += 1
            inner = inner.child_by_field_name("declarator") or next(
                (c for c in inner.named_children if c.type.endswith("declarator")), None
            )
        params.append(text + "*" * depth)
    return Signature(declared_name(declarator), _type_text(node, outer) + stars, tuple(params))


def retype(item: Item, result: str, params: dict[int, str]) -> Item:
    """The definition with other types for its result ("" keeps it) and some parameters."""
    code = item.text.encode()
    root = _PARSER.parse(mask(code)).root_node
    function = next(n for n in root.children if n.type == "function_definition")
    outer = declarator = function.child_by_field_name("declarator")
    while declarator.type != "function_declarator":
        declarator = declarator.child_by_field_name("declarator")
    edits = []
    if result:
        edits.append((function.child_by_field_name("type").start_byte, outer.start_byte, result))
    given = [
        c
        for c in declarator.child_by_field_name("parameters").named_children
        if c.type != "comment"
    ]
    for index, kind in params.items():
        name = given[index].child_by_field_name("declarator")
        edits.append((given[index].child_by_field_name("type").start_byte, name.start_byte, kind))
    for start, end, kind in sorted(edits, reverse=True):
        code = code[:start] + kind.encode() + b" " + code[end:]
    text = code.decode()
    sig = signature(
        next(
            n
            for n in _PARSER.parse(mask(code)).root_node.children
            if n.type == "function_definition"
        )
    )
    return replace(item, text=text, sig=sig, body=item.body + len(text) - len(item.text))


def _variable_type(node: tree_sitter.Node, declarator: tree_sitter.Node) -> str:
    text = _type_text(node, node.child_by_field_name("declarator"))
    suffix = ""
    while declarator is not None and declarator.type != "identifier":
        if declarator.type == "pointer_declarator":
            text += "*"
        elif declarator.type == "array_declarator":
            size = declarator.child_by_field_name("size")
            suffix += "[%s]" % (size.text.decode() if size is not None else "")
        elif declarator.type == "function_declarator":
            suffix += "()"
        declarator = declarator.child_by_field_name("declarator") or next(
            (
                c
                for c in declarator.named_children
                if c.type.endswith("declarator") or c.type == "identifier"
            ),
            None,
        )
    return text + suffix


def select_lines(source: bytes, target: str) -> bytes:
    """The source as one target compiles it: conditional and inactive lines blank, offsets unchanged."""
    out, stack = [], []
    for line in source.split(b"\n"):
        text = line.decode("utf-8", "replace")
        if match := re.match(r"\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b", text):
            word = match[1]
            if word in ("if", "ifdef", "ifndef"):
                outer = all(on for on, _ in stack)
                on = holds(text.strip(), DEFINES[target])
                stack.append((on, on or not outer))
            elif word == "endif":
                stack.pop()
            else:
                _, taken = stack.pop()
                on = not taken and (word == "else" or holds(text.strip(), DEFINES[target]))
                stack.append((on, taken or on))
            out.append(b" " * len(line))
        else:
            out.append(line if all(on for on, _ in stack) else b" " * len(line))
    return b"\n".join(out)


def _broken(items: list[Item]) -> bool:
    """Text outside every item, or a definition that swallowed the next one."""
    return any(
        item.kind == "raw" or (item.kind == "func" and re.search(r"^\}.*\n", item.text, re.M))
        for item in items
    )


def parse(path: str, source: bytes | None = None) -> list[Item]:
    """Items of a file in source order; conditionals are resolved into target sets."""
    if source is None:
        with open(path, "rb") as handle:
            source = handle.read()
    source = source.replace(b"\r\n", b"\n")
    out = _parse(path, source)
    if not _broken(out):
        return out
    # a conditional splits a definition: parse what each target sees and join the pieces by position
    pieces: dict[tuple[str, str, int], Item] = {}
    for target in TARGETS:
        for item in _parse(path, select_lines(source, target)):
            end = item.start + len(item.text.encode())
            key = (item.kind, item.name, end if item.kind == "func" else item.start)
            old = pieces.get(key)
            if old:
                old.targets = old.targets | {target}
                old.start = min(old.start, item.start)
                if item.kind == "func":
                    old.text = source[old.start : end].decode("utf-8", "replace")
            else:
                item.targets = frozenset({target})
                if item.kind == "func":
                    item.text = source[item.start : end].decode("utf-8", "replace")
                pieces[key] = item
    joined = sorted(pieces.values(), key=lambda i: i.start)
    return out if _broken(joined) else joined


def _parse(path: str, source: bytes) -> list[Item]:
    root = _PARSER.parse(mask(source)).root_node
    out: list[Item] = []
    lead: list[str] = []
    packs: list[str] = [""]

    def text_of(node: tree_sitter.Node) -> str:
        return source[node.start_byte : node.end_byte].decode("utf-8", "replace").rstrip("\n")

    def push(
        kind: str, name: str, node: tree_sitter.Node, targets: frozenset[str], **extra: object
    ) -> None:
        text = text_of(node)
        # a masked calling convention can stand in front of the first token
        out.append(
            Item(
                kind,
                name,
                text,
                targets,
                lead[:],
                start=node.start_byte,
                path=path,
                pack=packs[-1],
                **extra,
            )
        )
        lead.clear()

    def walk(nodes: list[tree_sitter.Node], targets: frozenset[str]) -> None:
        index = 0
        while index < len(nodes):
            node = nodes[index]
            index += 1
            kind = node.type
            if kind in ("\n", ";", "#endif", "#else"):
                continue
            if kind == "comment":
                if "clang-format" not in text_of(node):
                    lead.append(text_of(node))
            elif kind in ("preproc_if", "preproc_ifdef", "preproc_elif", "preproc_else"):
                condition = text_of(node).split("\n")[0]
                here = targets
                if kind != "preproc_else":
                    here = frozenset(t for t in targets if holds(condition, DEFINES[t]))
                other = node.child_by_field_name("alternative")
                head = node.child_by_field_name("condition") or node.child_by_field_name("name")
                content = [
                    c
                    for c in node.children[1:]
                    if (other is None or c.start_byte != other.start_byte)
                    and (head is None or c.start_byte != head.start_byte)
                ]
                walk(content, here)
                if other is not None:
                    walk([other], targets - here if kind != "preproc_else" else targets)
            elif kind == "preproc_include":
                push("include", node.child_by_field_name("path").text.decode(), node, targets)
            elif kind in ("preproc_def", "preproc_function_def"):
                push("define", node.child_by_field_name("name").text.decode(), node, targets)
            elif kind == "preproc_call":
                line = text_of(node)
                if match := re.match(r"#\s*undef\s+(\w+)", line):
                    push("undef", match[1], node, targets)
                elif match := re.match(r"#\s*pragma\s+pack\s*\((.*)\)", line):
                    argument = match[1].replace(" ", "")
                    if argument.startswith("push"):
                        packs.append(argument.split(",")[-1] if "," in argument else packs[-1])
                    elif argument.startswith("pop"):
                        packs.pop()
                        packs[:] = packs or [""]
                    else:
                        packs[-1] = argument
                else:
                    push("pragma", re.sub(r"\s+", " ", line), node, targets)
            elif kind == "function_definition":
                body = node.child_by_field_name("body").start_byte
                sig = signature(node)
                push(
                    "func",
                    sig.name if sig else declared_name(node.child_by_field_name("declarator")),
                    node,
                    targets,
                    sig=sig,
                    body=body,
                )
            elif kind == "type_definition":
                push(
                    "type",
                    declared_name(node.children_by_field_name("declarator")[0]),
                    node,
                    targets,
                )
            elif kind in ("struct_specifier", "union_specifier", "enum_specifier"):
                # an unnamed enum goes by its first constant
                name = node.child_by_field_name("name") or first_constant(node)
                push(
                    "type",
                    kind.split("_")[0] + " " + (name.text.decode() if name else ""),
                    node,
                    targets,
                )
                out[-1].text += ";"
            elif kind == "declaration":
                sig = signature(node)
                text = text_of(node)
                if sig:
                    push("proto", sig.name, node, targets, sig=sig)
                    continue
                declarators = node.children_by_field_name("declarator")
                if not declarators:
                    push("type", squeeze(text).split("{")[0].strip(";"), node, targets)
                    continue
                if len(declarators) == 1 or not text.startswith("extern"):
                    external = (
                        text.startswith("extern") and declarators[0].type != "init_declarator"
                    )
                    push(
                        "extern" if external else "data",
                        declared_name(declarators[0]),
                        node,
                        targets,
                        type=_variable_type(node, declarators[0]),
                    )
                    continue
                base = text[: declarators[0].start_byte - node.start_byte].rstrip()
                for declarator in declarators:
                    piece = (
                        base
                        + " "
                        + source[declarator.start_byte : declarator.end_byte].decode()
                        + ";"
                    )
                    out.append(
                        Item(
                            "extern",
                            declared_name(declarator),
                            piece,
                            targets,
                            lead[:],
                            start=node.start_byte,
                            path=path,
                            pack=packs[-1],
                            type=_variable_type(node, declarator),
                        )
                    )
                    lead.clear()
            else:
                push("raw", kind, node, targets)

    walk(root.children, ALL)
    # masked words in front of the first token belong to the item
    previous = 0
    for item in out:
        if item.kind in ("proto", "extern", "func", "data"):
            line = source.rfind(b"\n", 0, item.start) + 1
            words = source[max(line, previous) : item.start]
            if words.strip() and re.fullmatch(rb"\s*(?:%s|\s)+\s*" % _CALLING, words):
                shift = item.start - line - (len(words) - len(words.lstrip()))
                item.text = words.lstrip().decode() + item.text
                item.start -= shift
        previous = item.start
    if lead:
        out.append(Item("comment", "", "\n".join(lead), ALL, start=len(source), path=path))
    return out


def resolve(include: str, origin: str) -> str | None:
    """Project file named by an include line, None for a system header."""
    name = include.strip('"<>')
    if include.startswith("<"):
        return None
    for base in (os.path.dirname(origin), "src", "src/Develop"):
        path = os.path.normpath(os.path.join(base, name))
        if os.path.exists(path):
            return path
    return None

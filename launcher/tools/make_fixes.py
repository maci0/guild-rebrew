"""Generate launcher/src/fix_table.c and fix_table.h from launcher/fixes/fixes.toml.

Usage: make_fixes.py [--check]
--check writes nothing and fails when a generated file is missing or stale.
"""

import argparse
import re
import sys
import tomllib
from dataclasses import dataclass, field
from itertools import pairwise
from pathlib import Path

LAUNCHER = Path(__file__).resolve().parent.parent
SOURCE = LAUNCHER / "fixes" / "fixes.toml"
TABLE_C = LAUNCHER / "src" / "fix_table.c"
TABLE_H = LAUNCHER / "src" / "fix_table.h"

MODULES = ("GOLD", "GOLDTL", "GOLDDE", "GOLDDETL")
KINDS = ("comfort", "rule")
TITLE_MAX = 34
TEXT_MAX = 130
SPAN_MAX = 255
BIT_MAX = 31


class FixError(ValueError):
    """fixes.toml breaks a rule of the format."""

    def __init__(self, where: str, problem: str) -> None:
        """Name the place, then the problem."""
        super().__init__(f"{where}: {problem}")


@dataclass(frozen=True)
class Patch:
    """One byte span in one EXE."""

    module: str
    function: str
    va: int
    old: bytes
    new: bytes


@dataclass(frozen=True)
class Fix:
    """One switch in the launcher."""

    id: str
    bit: int
    kind: str
    default: bool
    title: tuple[str, str]
    text: tuple[str, str]
    source: str
    patches: tuple[Patch, ...] = field(default=())

    def spans(self, module: str) -> list[Patch]:
        """Return the spans of one EXE in file order."""
        return [p for p in self.patches if p.module == module]


def _get[T](table: dict[str, object], key: str, kind: type[T], where: str) -> T:
    value = table.get(key)
    if not isinstance(value, kind) or (kind is int and isinstance(value, bool)):
        raise FixError(where, f"{key} must be a {kind.__name__}")
    return value


def _tables(table: dict[str, object], key: str, where: str) -> list[dict[str, object]]:
    value = table.get(key)
    if not isinstance(value, list) or not value or not all(isinstance(v, dict) for v in value):
        raise FixError(where, f"needs at least one [[{key}]]")
    return value


def _known(table: dict[str, object], keys: set[str], where: str) -> None:
    unknown = sorted(set(table) - keys)
    if unknown:
        raise FixError(where, f"unknown keys {', '.join(unknown)}")


def _line(value: str, limit: int, where: str) -> str:
    if not value or len(value) > limit or not value.isprintable():
        raise FixError(where, f"needs 1 to {limit} printable characters")
    return value


def _patch(raw: dict[str, object], where: str) -> Patch:
    _known(raw, {"module", "function", "va", "old", "new"}, where)
    module = _get(raw, "module", str, where)
    if module not in MODULES:
        raise FixError(where, f"unknown module {module}")
    try:
        old = bytes.fromhex(_get(raw, "old", str, where))
        new = bytes.fromhex(_get(raw, "new", str, where))
    except ValueError as error:
        raise FixError(where, f"{error}") from error
    if len(old) != len(new) or not 0 < len(old) <= SPAN_MAX:
        raise FixError(where, f"old and new need the same length, 1 to {SPAN_MAX} bytes")
    if old == new:
        raise FixError(where, "old and new are equal")
    va = _get(raw, "va", int, where)
    if not 0 < va < 1 << 32:
        raise FixError(where, "va is not a 32-bit address")
    return Patch(module, _get(raw, "function", str, where), va, old, new)


def _fix(raw: dict[str, object], where: str) -> Fix:
    keys = {"id", "bit", "kind", "default", "source", "patch"}
    _known(raw, keys | {"title_en", "title_de", "text_en", "text_de"}, where)
    fix_id = _get(raw, "id", str, where)
    if not re.fullmatch(r"[a-z0-9]+(-[a-z0-9]+)*", fix_id):
        raise FixError(where, "id must be kebab-case")
    where = fix_id
    kind = _get(raw, "kind", str, where)
    if kind not in KINDS:
        raise FixError(where, f"kind must be one of {', '.join(KINDS)}")
    bit = _get(raw, "bit", int, where)
    if not 0 <= bit <= BIT_MAX:
        raise FixError(where, f"bit must be 0 to {BIT_MAX}")
    title = tuple(
        _line(_get(raw, k, str, where), TITLE_MAX, f"{where}: {k}")
        for k in ("title_en", "title_de")
    )
    text = tuple(
        _line(_get(raw, k, str, where), TEXT_MAX, f"{where}: {k}") for k in ("text_en", "text_de")
    )
    return Fix(
        fix_id,
        bit,
        kind,
        _get(raw, "default", bool, where),
        (title[0], title[1]),
        (text[0], text[1]),
        _get(raw, "source", str, where),
        tuple(_patch(p, f"{where}: patch") for p in _tables(raw, "patch", where)),
    )


def load_fixes(path: Path = SOURCE) -> list[Fix]:
    """Parse and validate fixes.toml. The list keeps the order of the file."""
    with path.open("rb") as stream:
        document = tomllib.load(stream)
    _known(document, {"fix"}, path.name)
    fixes = [_fix(raw, f"fix {n}") for n, raw in enumerate(_tables(document, "fix", path.name))]
    for name, values in (("id", [f.id for f in fixes]), ("bit", [f.bit for f in fixes])):
        if len(set(values)) != len(values):
            raise FixError(path.name, f"duplicate {name}")
    for module in MODULES:
        spans = sorted((p.va, p.va + len(p.old), f.id) for f in fixes for p in f.spans(module))
        for (_, end, first), (start, _, second) in pairwise(spans):
            if start < end:
                raise FixError(module, f"{first} and {second} overlap at 0x{start:X}")
    return fixes


def c_string(value: str) -> str:
    """UTF-8 as a C89 literal. Octal escapes end after three digits, hex ones do not."""
    out = []
    for byte in value.encode("utf-8"):
        if byte in b'"\\?' or not 0x20 <= byte < 0x7F:
            out.append(f"\\{byte:03o}")
        else:
            out.append(chr(byte))
    return '"' + "".join(out) + '"'


def c_bytes(name: str, value: bytes) -> list[str]:
    lines = [f"static const unsigned char {name}[] = {{"]
    for start in range(0, len(value), 12):
        row = ", ".join(f"0x{b:02X}" for b in value[start : start + 12])
        lines.append(f"\t{row}{',' if start + 12 < len(value) else ''}")
    return [*lines, "};"]


BANNER = """/* Generated by tools/make_fixes.py from fixes/fixes.toml. Do not edit. */
/* clang-format off */"""


def render_header() -> str:
    enum = ",\n".join(f"\tFIX_{m}" for m in (*MODULES, "MODULES"))
    return f"""{BANNER}
#ifndef FIX_TABLE_H
#define FIX_TABLE_H

/* Game EXE, index into Fix.spans and Fix.span_count. */
enum {{
{enum}
}};

typedef struct {{
	unsigned long address;
	unsigned char length;
	const unsigned char* before;
	const unsigned char* after;
}} FixSpan;

typedef struct {{
	const char* id;
	unsigned char bit;
	unsigned char rule; /* 1: changes shared game state */
	unsigned char on; /* default */
	const char* title[2]; /* UTF-8, English then German */
	const char* text[2];
	const FixSpan* spans[FIX_MODULES]; /* 0: the bug is not in this EXE */
	unsigned char span_count[FIX_MODULES];
}} Fix;

extern const Fix fix_table[];
extern const int fix_count;

#endif
"""


def render_table(fixes: list[Fix]) -> str:
    data: list[str] = []
    table: list[str] = []
    for fix in fixes:
        stem = fix.id.replace("-", "_")
        names: list[str] = []
        counts: list[str] = []
        for module in MODULES:
            spans = fix.spans(module)
            counts.append(str(len(spans)))
            if not spans:
                names.append("0")
                continue
            name = f"{stem}_{module.lower()}"
            rows = []
            for n, p in enumerate(spans):
                data += [f"/* {p.function} */", *c_bytes(f"{name}_{n}_before", p.old)]
                data += c_bytes(f"{name}_{n}_after", p.new)
                rows.append(
                    f"\t{{0x{p.va:08X}UL, {len(p.old)}, {name}_{n}_before, {name}_{n}_after}}"
                )
            data += [
                f"static const FixSpan {name}[] = {{",
                ",\n".join(rows),
                "};",
                "",
            ]
            names.append(name)
        table.append(
            "\t{\n"
            f"\t\t{c_string(fix.id)}, {fix.bit}, {int(fix.kind == 'rule')}, {int(fix.default)},\n"
            f"\t\t{{\n\t\t\t{c_string(fix.title[0])},\n\t\t\t{c_string(fix.title[1])}\n\t\t}},\n"
            f"\t\t{{\n\t\t\t{c_string(fix.text[0])},\n\t\t\t{c_string(fix.text[1])}\n\t\t}},\n"
            f"\t\t{{{', '.join(names)}}},\n"
            f"\t\t{{{', '.join(counts)}}}\n"
            "\t}"
        )
    lines = [BANNER, '#include "fix_table.h"', "", *data, "const Fix fix_table[] = {"]
    lines += [",\n".join(table), "};", ""]
    lines += ["const int fix_count = sizeof(fix_table) / sizeof(fix_table[0]);", ""]
    return "\n".join(lines)


def outputs(fixes: list[Fix]) -> dict[Path, str]:
    return {TABLE_H: render_header(), TABLE_C: render_table(fixes)}


def stale(fixes: list[Fix]) -> list[Path]:
    """Return the generated files that no longer match fixes.toml."""
    return [
        path
        for path, text in outputs(fixes).items()
        if not path.is_file() or path.read_bytes() != text.encode("ascii")
    ]


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate src/fix_table.c and .h.")
    parser.add_argument("--check", action="store_true", help="only report stale files")
    args = parser.parse_args()
    try:
        fixes = load_fixes()
    except (OSError, ValueError) as error:
        print(f"{SOURCE}: {error}", file=sys.stderr)
        return 1
    old = stale(fixes)
    for path in old:
        if args.check:
            print(f"{path} is stale, run tools/make_fixes.py", file=sys.stderr)
        else:
            path.write_bytes(outputs(fixes)[path].encode("ascii"))
            print(f"wrote {path}")
    return 1 if args.check and old else 0


if __name__ == "__main__":
    sys.exit(main())

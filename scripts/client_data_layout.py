"""Give the client variables without a source definition zero-filled storage in native order.

``rebrew build symbol-stubs`` defines each unresolved variable as an object of its own, so two
names of one native table lie apart and an array has room for its first element only. This script
moves every such name that has an address into ``stubs/<edition>/data-layout.s``: one block of
zeros with each name at its native distance from the start. Names without an address stay in
``symbol_stubs.c``. No byte of the reference is written, only addresses.

Usage:
    uv run --frozen python scripts/client_data_layout.py build EDITION
    uv run --frozen python scripts/client_data_layout.py check EDITION --map build/x/Client.map
    uv run --frozen python scripts/client_data_layout.py addresses EDITION --objects DIR [--apply]

``build`` follows each run of ``rebrew build symbol-stubs``. ``check`` compares the link map with
the native distances and lists where a source definition and a placed name share native bytes.
With ``--reference`` it also lists the placed names whose native start value is not zero.
``addresses`` reads the operands of matched functions. It names the address of a variable
without a data row, and records a second name of a named address in ``stubs/aliases.toml``. A
``function`` line is a variable name used for code: the source must name the function instead.
"""

from __future__ import annotations

import argparse
import re
import struct
import sys
import tomllib
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
OBJECT = "data-layout"
PAGE = 0x1000
DIR32 = 6

DEFINITION_RE = re.compile(
    r"^(?!typedef\b|extern\b|static\b)(?P<type>[A-Za-z_][\w \t*]*?)\b(?P<name>\w+)"
    r"(?P<array>(?:\[[^\]]*\])*)\s*=\s*(?P<value>[^;]*);\n",
    re.MULTILINE,
)
ZERO_RE = re.compile(r'\{?\s*(?:0|0\.0f?|""|\{0\})?\s*\}?')
MAP_RE = re.compile(
    r"^ ([0-9a-f]{4}):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)$"
)


@dataclass(frozen=True)
class Edition:
    """The names one client goes by."""

    module: str
    target: str


EDITIONS = {
    "gold": Edition("GOLD", "Europa1400Gold.exe"),
    "goldde": Edition("GOLDDE", "GildeGold.exe"),
    "goldtl": Edition("GOLDTL", "Europa1400Gold_TL.exe"),
    "golddetl": Edition("GOLDDETL", "GildeGold_TL.exe"),
}


@dataclass(frozen=True)
class Row:
    """A named native object. ``size`` is 1 when no extent is recorded."""

    address: int
    size: int
    section: str = ""
    kind: str = ""

    @property
    def end(self) -> int:
        """The first address after the object."""
        return self.address + self.size


@dataclass(frozen=True)
class Public:
    """One line of a link map."""

    address: int
    provider: str


def data_rows(root: Path, module: str) -> dict[str, Row]:
    """Return the data rows of ``module`` by C name."""
    from rebrew.data.layout import data_symbol_size

    rows: dict[str, Row] = {}
    stores = [root / "rebrew-data.toml", *sorted((root / "rebrew-data.d").glob("*.toml"))]
    for store in stores:
        for key, entry in tomllib.loads(store.read_text(encoding="utf-8")).items():
            if not key.startswith(f"{module}.0x") or not entry.get("name"):
                continue
            row = Row(
                int(key.partition(".")[2], 16),
                max(1, data_symbol_size(entry)),
                str(entry.get("section") or ""),
                str(entry.get("storage_kind") or ""),
            )
            rows.setdefault(str(entry["name"]), row)
    return rows


def load_aliases(root: Path, edition: str) -> dict[str, str]:
    """Return the names that stand for the object of another data row, with that row's name."""
    path = root / "stubs/aliases.toml"
    if not path.is_file():
        return {}
    return dict(tomllib.loads(path.read_text(encoding="utf-8")).get(edition, {}))


def save_aliases(root: Path, edition: str, aliases: dict[str, str]) -> None:
    """Replace the aliases of one edition."""
    path = root / "stubs/aliases.toml"
    tables = tomllib.loads(path.read_text(encoding="utf-8")) if path.is_file() else {}
    tables[edition] = aliases
    lines = [
        '# Second C names of one native object: name = "name of its data row".',
        "# Written by scripts/client_data_layout.py addresses. Renaming the uses to the name of",
        "# the row makes an entry obsolete.",
    ]
    for table in EDITIONS:
        if tables.get(table):
            lines += ["", f"[{table}]"]
            lines += [f'{name} = "{row}"' for name, row in sorted(tables[table].items())]
    path.write_text("\n".join([*lines, ""]), encoding="utf-8")


def named_rows(root: Path, edition: str) -> dict[str, Row]:
    """Return the data rows of one edition by C name, second names included."""
    rows = data_rows(root, EDITIONS[edition].module)
    second = {n: rows[r] for n, r in load_aliases(root, edition).items() if r in rows}
    return second | rows


def is_placeable(row: Row) -> bool:
    """Whether ``row`` is a variable. The import library owns IAT slots, functions own .text."""
    return row.kind != "import" and row.section != ".text"


def split_stubs(
    text: str, rows: dict[str, Row]
) -> tuple[str, dict[str, Row], list[str], list[str]]:
    """Return the stubs without the placed names, those names, and the names that stay.

    The first list holds the variables without an address, the second those that keep a value
    other than zero from ``specials.toml``.
    """
    placed: dict[str, Row] = {}
    unknown: list[str] = []
    valued: list[str] = []

    def take(match: re.Match[str]) -> str:
        name = match["name"]
        row = rows.get(name)
        if row is None or not is_placeable(row):
            unknown.append(name)
        elif ZERO_RE.fullmatch(match["value"]) is None:
            valued.append(name)
        else:
            placed[name] = row
            return ""
        return match[0]

    kept = re.sub(r"\n{3,}", "\n\n", DEFINITION_RE.sub(take, text))
    return kept, placed, unknown, valued


def placed_names(text: str) -> dict[str, int]:
    """Return the names and native addresses of a ``data-layout.s``."""
    return {
        n: int(a, 16) for n, a in re.findall(r"^VAR _(\w+), (0x[0-9a-f]+)$", text, re.MULTILINE)
    }


def render(placed: dict[str, int], end: int) -> str:
    """Return the assembler source for one zero-filled block from the first name to ``end``."""
    start = min(placed.values()) & -PAGE
    lines = [
        "# Generated by scripts/client_data_layout.py. Change the data rows, not this file.",
        "# Zero-filled storage for the variables that no source file defines. Each name lies at",
        "# its native distance from the others, so tables and views of one object share bytes.",
        f".set START, {start:#x}",
        ".macro VAR name, address",
        ".globl \\name",
        ".set \\name, block + \\address - START",
        ".endm",
        '.section .bss,"bw"',
        ".p2align 12",
        "block:",
        f".zero {end - start:#x}",
        "",
    ]
    order = sorted(placed.items(), key=lambda item: (item[1], item[0]))
    return "\n".join([*lines, *(f"VAR _{name}, {address:#x}" for name, address in order), ""])


def build(root: Path, edition: str) -> int:
    """Move the placeable variables of one edition from its stub file to its data layout."""
    folder = root / "stubs" / edition
    rows = named_rows(root, edition)
    stubs, layout = folder / "symbol_stubs.c", folder / f"{OBJECT}.s"
    text, placed, unknown, valued = split_stubs(stubs.read_text(encoding="utf-8"), rows)
    if not placed:
        print(f"{edition}: symbol_stubs.c defines no variable with an address", file=sys.stderr)
        return 1
    end = max(row.end for row in rows.values() if is_placeable(row))
    layout.write_text(render({n: r.address for n, r in placed.items()}, end), encoding="utf-8")
    stubs.write_text(text, encoding="utf-8")
    print(f"{edition}: {len(placed)} placed")
    for label, names in (("without an address", unknown), ("with a value", valued)):
        print(f"{len(names)} {label}: {' '.join(sorted(names))}")
    return 0


def read_map(text: str) -> dict[str, Public]:
    """Return the public symbols of an MSVC link map by decorated name."""
    publics: dict[str, Public] = {}
    for line in text.splitlines():
        if match := MAP_RE.match(line.rstrip()):
            publics.setdefault(match[2], Public(int(match[3], 16), match[4]))
    return publics


def misplaced(placed: dict[str, int], publics: dict[str, Public]) -> list[str]:
    """Return the placed names whose distance in the image differs from the native one."""
    shifts: dict[str, int] = {}
    wrong: list[str] = []
    for name, address in placed.items():
        public = publics.get(f"_{name}")
        if public is None or OBJECT not in public.provider:
            wrong.append(f"{name}: {public.provider if public else 'not in the map'}")
        else:
            shifts[name] = public.address - address
    base = Counter(shifts.values()).most_common(1)[0][0] if shifts else 0
    return wrong + [
        f"{name}: {shift - base:+#x}" for name, shift in shifts.items() if shift != base
    ]


def overlaps(
    placed: dict[str, int], rows: dict[str, Row], publics: dict[str, Public]
) -> list[tuple[int, str, str, list[str]]]:
    """Return the source-defined objects that share native bytes with placed names, largest first.

    Each entry is the size, the source-defined name, its object file and the placed names.
    """
    found = []
    for name, row in rows.items():
        public = publics.get(f"_{name}")
        if public is None or name in placed or OBJECT in public.provider:
            continue
        shared = [
            other
            for other, address in placed.items()
            if address < row.end
            and row.address < address + (rows[other].size if other in rows else 1)
        ]
        if shared:
            size = max([row.size, *(rows[o].size for o in shared if o in rows)])
            found.append((size, name, public.provider, sorted(shared)))
    return sorted(found, reverse=True)


def initialised(placed: dict[str, int], rows: dict[str, Row], reference: Path) -> list[str]:
    """Return the placed names that hold a value other than zero when the original starts."""
    from rebrew.formats.binary_loader import extract_bytes_many

    order = sorted(placed, key=lambda name: (placed[name], name))
    extents = [(placed[name], rows[name].size if name in rows else 1) for name in order]
    native = extract_bytes_many(reference, extents)
    return [name for name, code in zip(order, native, strict=True) if any(code)]


def check(root: Path, edition: str, link_map: Path, reference: Path | None = None) -> int:
    """Verify the linked positions of one edition and print the shared native bytes.

    With ``reference``, also print the names whose native start value is not zero.
    """
    placed = placed_names((root / "stubs" / edition / f"{OBJECT}.s").read_text(encoding="utf-8"))
    publics = read_map(link_map.read_text(encoding="latin-1"))
    wrong = misplaced(placed, publics)
    print(f"{edition}: {len(placed) - len(wrong)} of {len(placed)} names at their native distance")
    for line in wrong:
        print(f"wrong: {line}")
    rows = named_rows(root, edition)
    for name in initialised(placed, rows, reference) if reference else []:
        print(f"needs a value: {name} {placed[name]:#x} {rows[name].size if name in rows else 1}")
    for size, name, provider, shared in overlaps(placed, rows, publics):
        print(f"overlap: {size} {name} {provider} {' '.join(shared)}")
    return bool(wrong)


def operand_votes(
    root: Path, edition: str, objects: Path, reference: Path
) -> dict[str, Counter[int]]:
    """Count the native addresses the matched functions use for each symbol of their objects."""
    from rebrew.formats.binary_loader import extract_bytes_many
    from rebrew.matcher.parsers import parse_obj_symbol_and_relocs

    module = EDITIONS[edition].module
    wanted: list[tuple[int, int, Path, str]] = []
    rows = tomllib.loads((root / "rebrew-functions.toml").read_text(encoding="utf-8"))
    for key, row in rows.items():
        if not key.startswith(f"{module}.0x") or row.get("status") not in ("EXACT", "RELOC"):
            continue
        path = objects / f"{row.get('file', '')}.obj"
        if row.get("symbol") and row.get("size") and path.is_file():
            wanted.append((int(key.partition(".")[2], 16), int(row["size"]), path, row["symbol"]))
    native = extract_bytes_many(reference, [(va, size) for va, size, _, _ in wanted])
    votes: dict[str, Counter[int]] = defaultdict(Counter)
    for (_, size, path, symbol), code in zip(wanted, native, strict=True):
        ours, _, records = parse_obj_symbol_and_relocs(path, symbol)
        if ours is None or len(code) != size:
            continue
        for record in records:
            at = record.offset
            if record.type == DIR32 and at + 4 <= min(size, len(ours)):
                addend = struct.unpack_from("<i", ours, at)[0]
                votes[record.symbol][struct.unpack_from("<I", code, at)[0] - addend] += 1
    return votes


def declared(match: re.Match[str]) -> str:
    """Return the type of a stub definition.

    The generator writes ``[1]`` for a declaration without an extent, so ``[1]`` is no evidence.
    """
    array = "[]" if match["array"] == "[1]" else match["array"]
    return re.sub(r"\bconst\b\s*", "", match["type"]).strip() + array


def new_rows(found: dict[str, tuple[int, str]], rows: dict[str, Row]) -> dict[int, dict[str, Any]]:
    """Return the data fields for ``found``, a name to address and type map, by address.

    A name inside another object is a view of it. A declared extent that covers an existing row
    is not recorded: the declaration and the row disagree.
    """
    from rebrew.data.layout import data_symbol_size

    objects = [(name, row) for name, row in rows.items() if row.kind != "alias"]
    recorded = [row.address for _, row in objects]
    fields: dict[int, dict[str, Any]] = {}
    for name, (address, kind) in sorted(found.items(), key=lambda item: item[1][0]):
        size = data_symbol_size({"type": kind})
        fields[address] = {"name": name}
        backing = next((n for n, o in objects if o.address < address < o.end), None)
        if backing:
            fields[address] |= {"storage_kind": "alias", "backing": backing}
        elif any(address < other < address + size for other in recorded):
            continue
        else:
            objects.append((name, Row(address, max(1, size))))
        fields[address] |= {"type": kind} | ({"size": size} if size else {})
    return fields


def addresses(root: Path, edition: str, objects: Path, reference: Path, *, apply: bool) -> int:
    """Print, and with ``apply`` record, what the operands say about the stub variables."""
    from rebrew.formats.binary_loader import load_binary

    module = EDITIONS[edition].module
    code = [part for part in load_binary(reference).sections.values() if part.is_code]
    rows = data_rows(root, module)
    text = (root / "stubs" / edition / "symbol_stubs.c").read_text(encoding="utf-8")
    votes = operand_votes(root, edition, objects, reference)
    taken = {row.address: name for name, row in rows.items()}
    aliases = load_aliases(root, edition)
    found: dict[str, tuple[int, str]] = {}
    for match in DEFINITION_RE.finditer(text):
        name = match["name"]
        seen = votes.get(f"_{name}", Counter())
        if name in rows:
            if seen and set(seen) != {rows[name].address}:
                print(f"row differs: {name} {rows[name].address:#x} {votes_text(seen)}")
        elif len(seen) != 1:
            print(f"{'conflict' if seen else 'no operand'}: {name} {votes_text(seen)}")
        elif any(part.va <= (address := next(iter(seen))) < part.va + part.size for part in code):
            print(f"function: {name} {address:#x}")
        elif address in taken:
            print(f"second name: {name} {address:#x} {taken[address]}")
            aliases[name] = taken[address]
        else:
            taken[address] = name
            print(f"address: {name} {address:#x} {seen[address]}")
            found[name] = (address, declared(match))
    if apply:
        from rebrew.metadata.data import set_data_fields_batch

        fields = new_rows(found, rows)
        set_data_fields_batch(
            root, [{"module": module, "va": va, "fields": entry} for va, entry in fields.items()]
        )
        save_aliases(root, edition, aliases)
    return 0


def votes_text(seen: Counter[int]) -> str:
    """Return the addresses of ``seen`` with their number of operands."""
    return " ".join(f"{address:#x}*{count}" for address, count in seen.most_common())


def main(argv: list[str] | None = None) -> int:
    """Run one subcommand."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--root", type=Path, default=ROOT, help="checkout to work on")
    commands = parser.add_subparsers(dest="command", required=True)
    for name in ("build", "check", "addresses"):
        command = commands.add_parser(name)
        command.add_argument("edition", choices=EDITIONS)
        if name == "check":
            command.add_argument("--map", type=Path, required=True, help="link map of the client")
            command.add_argument(
                "--reference", type=Path, help="original client: list start values"
            )
        if name == "addresses":
            command.add_argument(
                "--objects", type=Path, required=True, help="CMake object directory"
            )
            command.add_argument("--reference", type=Path, required=True, help="original client")
            command.add_argument("--apply", action="store_true", help="record the data rows")
    options = parser.parse_args(argv)
    if options.command == "build":
        return build(options.root, options.edition)
    if options.command == "check":
        return check(options.root, options.edition, options.map, options.reference)
    return addresses(
        options.root, options.edition, options.objects, options.reference, apply=options.apply
    )


if __name__ == "__main__":
    raise SystemExit(main())

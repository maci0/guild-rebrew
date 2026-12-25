"""Bookkeeping of a merged unit: old files, metadata rows, link order entries, moves.tsv, paths in other files."""

import collections
import os
import re
import subprocess
from pathlib import Path

import csource

BASE = "src/Develop/"
IMAGES = {
    "GOLDTL": "Europa1400Gold_TL.exe",
    "GOLD": "Europa1400Gold.exe",
    "GOLDDE": "GildeGold.exe",
    "GOLDDETL": "GildeGold_TL.exe",
    "SERVER": "server.dll",
    "SERVERDE": "server_de.dll",
}
ORDER = "cmake/client-order.cmake"
CLIENTS = "cmake/clients.cmake"
MOVES = "docs/placement/moves.tsv"
# written by other tools, or a record of the past
SKIPPED = re.compile(
    r"^(docs/(statemachines|placement|provenance|goal-history|archive|name-ledger)|rebrew-|db/|goal\.md|build"
    r"|cmake/client-order\.cmake|stubs/.*/unresolved\.txt|docs/.*-20\d\d-\d\d-\d\d)"
)
TEXT = re.compile(r"\.(c|h|cmake|txt|md|py|toml|sh|ts|rsp|tsv|json|yml|yaml)$")


def git(*args: str) -> str:
    return subprocess.run(("git", *args), capture_output=True, text=True, check=True).stdout


def cut(path: str, names: set[str]) -> None:
    """Remove the moved functions from a file that keeps others."""
    source = Path(path).read_bytes().replace(b"\r\n", b"\n")
    for item in reversed(csource.parse(path)):
        if item.kind != "func" or item.name not in names:
            continue
        start, end = item.start, item.start + len(item.text.encode())
        head = source[:start]
        while match := re.search(rb"/\*(?:(?!\*/).)*\*/\s*$", head, flags=re.S):
            head = head[: match.start()]
        source = head.rstrip() + b"\n\n" + source[end:].lstrip()
    Path(path).write_bytes(source)


def link_order(gone: list[str], unit: str) -> list[str]:
    """The unit takes the place of its first file in Gold; every other entry of an old file goes."""
    notes = []
    order = Path(ORDER)
    if order.exists():
        text = order.read_text()
        slots = dict(re.findall(r'^      "([^"|$]+)\|([^"$]+)"$', text, re.M))
        keys = [slots.pop(p.removeprefix(BASE), p.removeprefix(BASE)) for p in gone]
        name = unit.removeprefix(BASE)
        if keys and name not in slots and keys[0] != name:
            slots[name] = keys[0]
        lines = "".join(f'      "{a}|{b}"\n' for a, b in sorted(slots.items()))
        block = re.search(r'(  set\(relocated\n)((?:      "[^"\n]*"\n)*)', text)
        if block:
            order.write_text(text[: block.start(2)] + lines + text[block.end(2) :])
    clients = Path(CLIENTS)
    text = clients.read_text()
    first = gone[0] if gone else unit
    for match in list(re.finditer(r"  rebrew_gold_source_before\((\S+)\s+(\S+)\)\n", text)):
        source, anchor = match.groups()
        if source in gone and source != first:
            text = text.replace(match[0], "")
        elif source in gone or anchor in gone:
            new = (
                match[0].replace(source, unit) if source in gone else match[0].replace(anchor, unit)
            )
            if new.count(unit) > 1:
                new = ""
            text = text.replace(match[0], new)
            notes.append(f"link order entry changed: {source} before {anchor}")
    clients.write_text(text)
    return notes


def rows(
    unit: str,
    moved: list[tuple[str, str, dict[str, int]]],
    gone: list[str],
    renamed: dict[str, str],
) -> list[str]:
    """Function rows and the data rows of the removed files name the unit; written in batches."""
    from rebrew.config import load_config
    from rebrew.metadata.data import data_file_index, set_data_fields_batch
    from rebrew.source.rehome import rehome_functions

    notes = []
    for module, image in IMAGES.items():
        specs = [
            f"{a[module]:#x}={unit}" + (f":{renamed[name]}" if name in renamed else "")
            for name, old, a in moved
            if module in a and (old != unit or name in renamed)
        ]
        if specs:
            changed = rehome_functions(load_config(target=image), specs)
            notes.append(f"{module}: {len(changed)} function rows")
    index = data_file_index(Path("."), copy=False)
    entries = [
        {
            "module": module,
            "va": va,
            "fields": {"file": unit, "moved_from": entry["file"]},
            "updated_by": "rehome",
        }
        for path in gone
        for module, va, entry in index.get(path, ())
    ]
    if entries:
        set_data_fields_batch(Path("."), entries)
        notes.append(f"{len(entries)} data rows")
    return notes


def references(gone: list[str], unit: str) -> list[str]:
    """Rewrite the path of a removed file in tracked text and list bare mentions of its name."""
    if not gone:
        return []
    names = [p.removeprefix(BASE) for p in gone]
    paths = re.compile("|".join(re.escape(n) + r"(?!\w)" for n in names))
    bare = re.compile(
        r"(?<![\w.])(%s)(?!\w)" % "|".join(re.escape(os.path.basename(n)) for n in names)
    )
    notes = []
    for path in git("ls-files").splitlines():
        if SKIPPED.search(path) or not TEXT.search(path) or not os.path.isfile(path):
            continue
        text = Path(path).read_text(encoding="utf-8", errors="surrogateescape", newline="")
        new = paths.sub(unit.removeprefix(BASE), text)
        if new != text:
            Path(path).write_text(new, encoding="utf-8", errors="surrogateescape", newline="")
            notes.append(f"path changed in {path}")
            keys = collections.Counter(re.findall(r'^\s*["\']([^"\']+)["\']\s*:', new, re.M))
            if path.endswith(".py") and any(
                n > 1 and unit.removeprefix(BASE) in key for key, n in keys.items()
            ):
                notes.append(f"join by hand: two equal keys, Python keeps the last one: {path}")
        notes += [
            f"mentions an old file: {path}: {line.strip()[:110]}"
            for line in new.splitlines()
            if bare.search(line)
        ]
    return notes


def types(gone: list[str]) -> list[str]:
    """Types whose definition stood in a removed file have to be bound again."""
    text = Path("rebrew-types.toml").read_text() if Path("rebrew-types.toml").exists() else ""
    out = []
    for block in re.split(r"^(?=\[)", text, flags=re.M):
        match = re.match(r'\[types\."([^"]+)"\.(\w+)\]\n', block)
        file = match and re.search(r'^file = "([^"]*)"$', block, re.M)
        if file and file[1] in gone:
            out.append(f"bind again: type {match[1]} {match[2]} (was in {file[1]})")
    return out


def apply(
    unit: str,
    text: str,
    moved: list[tuple[str, str, dict[str, int]]],
    left: set[tuple[str, str]],
    evidence: str,
    renamed: dict[str, str],
) -> list[str]:
    """Write the unit and update everything that names its old files. `left` are functions that stay behind."""
    target = BASE + unit
    old = list(dict.fromkeys(path for _, path, _ in moved))
    keeps = {path for path, _ in left}
    dirty = [
        p for p in git("status", "--porcelain", "--", *old).splitlines() if not p.startswith("??")
    ]
    if dirty:
        raise SystemExit("uncommitted changes in: " + ", ".join(p[3:] for p in dirty))
    gone = [p for p in old if p not in keeps and p != target]
    for path in old:
        if path in keeps and path != target:
            cut(path, {name for name, p, _ in moved if p == path})
    Path(target).parent.mkdir(parents=True, exist_ok=True)
    Path(target).write_text(text, encoding="utf-8", newline="\n")
    if gone:
        git("rm", "-q", "--", *gone)
    git("add", "--", target)
    notes = rows(target, moved, gone, renamed)
    notes += link_order(gone, target)
    with Path(MOVES).open("a", encoding="utf-8", newline="\n") as handle:
        for name, path, _ in moved:
            if path != target:
                handle.write(
                    "\t".join((path, target, "moved", evidence.split(":")[0], name, evidence))
                    + "\n"
                )
    return notes + references(gone, target) + types(gone)

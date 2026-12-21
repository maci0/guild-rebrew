"""Bind German v2.06 twins (GOLDDETL, GOLDDE, SERVERDE) to the shared English definitions.

The `gold` mode pairs identical code, so it also binds STUB and unmeasured definitions and
copies LIBRARY rows (without anchors). Pairs with different code take SIZE from the German
inventory.

usage: uv run --frozen python scripts/de_bind_twins.py [client|gold|server] [--apply]

For every EN->DE pair in the mode's maps (docs/de/) whose English row (GOLDTL, GOLD or SERVER)
has a C definition (status EXACT, RELOC, NEAR_MATCHING or SIZE_MISMATCH) and whose German
identity is still unbound, add `/* ADDRESS: <German module> 0x... */` above that definition in
the shared source. The German rows (same file, name and symbol) and their SIZE (plus any
per-function compiler options, both taken from the English twin) are written through
Rebrew's locked metadata writers. No STATUS is written:
`rebrew test --all --target <mode target>` measures the German bytes.
Sources change only by the added comments; English objects are unaffected.
The anchor goes above every definition of the name; run scripts/de_dedupe_anchors.py --apply
afterwards to keep it only on the copy the German target compiles (#if alternatives).
"""

import csv
import json
import sys
from collections import defaultdict
from pathlib import Path
from typing import Any, TypedDict

from rebrew.cli import require_config
from rebrew.metadata.anchors import add_address_anchor
from rebrew.metadata.functions import load_metadata, record_function_rows, set_fields_batch

ROOT = Path(__file__).resolve().parent.parent


class Mode(TypedDict):
    """One EN->DE binding mode: target binary, English/German modules, map files."""

    target: str
    en_target: str
    en: str
    de: str
    maps: list[str]
    # Pairs hold identical code: also bind STUB and unmeasured definitions and LIBRARY rows.
    all_rows: bool


MODES: dict[str, Mode] = {
    "client": Mode(
        target="GildeGold_TL.exe",
        en_target="Europa1400Gold_TL.exe",
        en="GOLDTL",
        de="GOLDDETL",
        maps=[
            "docs/de/map-en-de.csv",
            "docs/de/map-en-de-aligned.csv",
            "docs/de/map-en-de-native.csv",
            "docs/de/map-en-de-sig.csv",
            "docs/de/map-en-de-measured.csv",
            "docs/de/map-en-de-gapmnem.csv",
            "docs/de/map-en-de-callee.csv",
            "docs/de/map-en-de-global.csv",
            "docs/de/map-en-de-review.csv",
        ],
        all_rows=False,
    ),
    "gold": Mode(
        target="GildeGold.exe",
        en_target="Europa1400Gold.exe",
        en="GOLD",
        de="GOLDDE",
        maps=["docs/de/map-en-de-gold.csv"],
        all_rows=True,
    ),
    "server": Mode(
        target="server_de.dll",
        en_target="server.dll",
        en="SERVER",
        de="SERVERDE",
        maps=[
            "docs/de/map-server-en-de.csv",
            "docs/de/map-server-en-de-native.csv",
            "docs/de/map-server-en-de-callee.csv",
            "docs/de/map-server-en-de-review.csv",
        ],
        all_rows=False,
    ),
}
BINDABLE = {"EXACT", "RELOC", "NEAR_MATCHING", "SIZE_MISMATCH"}
COPIED_FIELDS = ("cflags", "toolchain")


def pair_rank(name: str, row: dict[str, str]) -> int:
    """Rank pair by review/method/signature.

    Review (-1) first; empty/``hash`` method (0; ``map-en-de.csv`` has no
    method column); native/measured/callee (1); other method rows (2;
    gap/dup, gap-mnemonic, global-mnemonic); signature (3). Ties keep map
    order, then English VA, then German VA.
    """
    if "review" in name:
        return -1
    if "native" in name or "measured" in name or "callee" in name:
        return 1
    if "-sig" in name:
        return 3
    return 0 if row.get("method", "") in ("", "hash") else 2


def read_csv(path: Path) -> list[dict[str, str]]:
    with path.open(encoding="utf-8") as handle:
        return list(csv.DictReader(handle))


def pairs(maps: list[str]) -> dict[int, int]:
    ranked = sorted(
        (pair_rank(name, row), i, int(row["en_va"], 16), int(row["de_va"], 16))
        for name in maps
        for i, row in enumerate(read_csv(ROOT / name))
    )
    out: dict[int, int] = {}
    used: set[int] = set()
    # pairs bound once, measured, and deliberately left unbound
    exclude = ROOT / "docs/de/map-exclude.csv"
    skip = set()
    if exclude.exists():
        for row in read_csv(exclude):
            # only this pair; either side may pair elsewhere
            skip.add((int(row["en_va"], 16), int(row["de_va"], 16)))
    for _, _, en, de in ranked:
        if (en, de) in skip:
            continue
        if en not in out and de not in used:
            out[en] = de
            used.add(de)
    return dict(out)


def inventory_sizes(target: str) -> dict[int, int]:
    path = ROOT / f"db/inventory-{target}.json"
    return {row["va"]: row["size"] for row in json.loads(path.read_text(encoding="utf-8"))}


def native_size(row: dict[str, Any], en_size: int, de_size: int) -> int:
    """German size when the English row spans its whole inventory extent (less padding)."""
    size: int = row.get("size", en_size)
    return size if en_size - size >= 16 else de_size


def main() -> int:
    apply = "--apply" in sys.argv
    mode = MODES[next((a for a in sys.argv[1:] if a in MODES), "client")]
    en_mod, de_mod = mode["en"], mode["de"]
    cfg = require_config(target=mode["target"], json_mode=True)
    meta = load_metadata(cfg.metadata_dir)
    by_file: dict[str, list[tuple[int, int, dict[str, Any]]]] = defaultdict(list)
    skipped: dict[str, int] = defaultdict(int)
    libraries: list[tuple[int, int, dict[str, Any]]] = []
    for en, de in sorted(pairs(mode["maps"]).items()):
        row = meta.get((en_mod, en))
        if mode["all_rows"] and row and row.get("kind") == "LIBRARY" and row.get("file"):
            if not meta.get((de_mod, de), {}).get("file"):
                libraries.append((en, de, row))
            continue
        if not row or row.get("kind") != "FUNCTION" or not row.get("file") or not row.get("name"):
            skipped[f"no {en_mod} definition"] += 1
            continue
        if row.get("status") not in BINDABLE and not mode["all_rows"]:
            skipped[f"{en_mod} {row.get('status')}"] += 1
            continue
        # a row with only a SIZE (from repair-extents --sync-rows) is not a binding
        if meta.get((de_mod, de), {}).get("file"):
            skipped[f"{de_mod} already bound"] += 1
            continue
        by_file[row["file"]].append((en, de, row))

    changed: dict[Path, str] = {}
    bound: list[tuple[int, int, dict[str, Any]]] = []
    for rel, items in sorted(by_file.items()):
        path = ROOT / rel
        if not path.is_file():
            skipped["source missing"] += len(items)
            continue
        text = original = path.read_text(encoding="latin-1")
        for en, de, row in items:
            try:
                text = add_address_anchor(text, de_mod, de, row["name"])
            except ValueError:
                skipped["definition not found"] += 1
                continue
            bound.append((en, de, row))
        if text != original:
            changed[path] = text

    print(
        f"bind {len(bound)} {de_mod} twins in {len(changed)} files; "
        f"{len(libraries)} library rows; skipped {dict(skipped)}"
    )
    if not apply:
        return 0
    for path, text in changed.items():
        path.write_text(text, encoding="latin-1", newline="")
    # Same row shape as `rebrew source register`, restricted to the German anchors added here
    # (registering whole files would also re-validate unrelated pre-existing anchors).
    functions = [
        {
            "module": de_mod,
            "va": de,
            "identity": {
                "file": row["file"],
                "name": row["name"],
                "kind": row["kind"],
                "symbol": row["symbol"],
            },
        }
        for _en, de, row in bound + libraries
    ]
    record_function_rows(cfg.metadata_dir, functions)
    updates = []
    differing: set[int] = set()
    en_sizes: dict[int, int] = {}
    de_sizes: dict[int, int] = {}
    if mode["all_rows"]:
        differing = {
            int(pair["de_va"], 16)
            for name in mode["maps"]
            for pair in read_csv(ROOT / name)
            if pair["method"] != "body"
        }
        en_sizes = inventory_sizes(mode["en_target"])
        de_sizes = inventory_sizes(mode["target"])
    for en, de, row in bound + libraries:
        fields = {k: row[k] for k in ("size", *COPIED_FIELDS) if k in row}
        if de in differing:
            fields["size"] = native_size(row, en_sizes[en], de_sizes[de])
        if not fields:
            continue
        updates.append({"module": de_mod, "va": de, "fields": fields})
    set_fields_batch(cfg.metadata_dir, updates)
    print(f"registered {len(functions)} function rows; sizes set for {len(updates)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

"""Apply reviewed union/view repairs from unions.json; preview unless --apply.

The manifest records exact, reviewed source fragments rather than guessing a
type from an access width. A stale fragment stops the whole batch before writes.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

from type_records import find_project_root


def plan(root: Path, manifest: Path, paths: list[Path]) -> dict[Path, str]:
    changes: dict[Path, str] = {}
    records = json.loads(manifest.read_text())["files"]
    selected = {
        r["path"] for r in records
        if not paths or any(
            (root / r["path"]).resolve() == p
            or (root / r["path"]).resolve().is_relative_to(p) for p in paths
        )
    }
    # A changed header and every rewritten user must travel together.
    while True:
        groups = {g for r in records if r["path"] in selected for g in r.get("groups", [])}
        expanded = selected | {
            r["path"] for r in records if groups.intersection(r.get("groups", []))
        }
        if expanded == selected:
            break
        selected = expanded
    for record in records:
        path = (root / record["path"]).resolve()
        if not path.is_relative_to(root):
            raise ValueError(f"outside project: {path}")
        if record["path"] not in selected:
            continue
        original = path.read_text()
        text = original
        for edit in record["edits"]:
            old, new = edit["old"], edit["new"]
            if old not in text:
                if text.count(new) != edit.get("after_count", edit["count"]):
                    raise ValueError(f"stale view repair in {path}: {old!r}")
                continue
            if text.count(old) != edit["count"]:
                raise ValueError(f"unexpected occurrence count in {path}: {old!r}")
            text = text.replace(old, new)
        if text != original:
            changes[path] = text
    return changes


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--config", type=Path, default=Path(__file__).with_name("unions.json"))
    parser.add_argument("paths", nargs="*", type=Path)
    args = parser.parse_args()
    root = find_project_root(Path.cwd()).resolve()
    try:
        changes = plan(root, args.config, [p.resolve() for p in args.paths])
    except (OSError, ValueError, KeyError) as error:
        parser.exit(1, f"{error}\n")
    for path, text in changes.items():
        print(f"{'apply' if args.apply else 'would change'} {path.relative_to(root)}")
        if args.apply:
            path.write_text(text)
    print(f"{len(changes)} files")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

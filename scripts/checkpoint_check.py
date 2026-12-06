"""Refuse a checkpoint whose function metadata falls, overclaims or leaves a finished STUB.

usage: uv run --frozen python scripts/checkpoint_check.py [--base REV] [--exceptions FILE] [--jobs N]

Compares the working tree's function rows with the rows at REV (default HEAD) and with
`rebrew verify --no-promote --json` on every configured target. Findings, one line each:

- fall: a (module, va) row whose status ranks below its REV status
  (EXACT > RELOC > PROVEN > NEAR_MATCHING > SIZE_MISMATCH > STUB > any other or none),
  or that lost its status or its file binding;
- overclaim: a stored status above the measured one. A RELOC measurement of an EXACT row whose
  verification records a linked image (the raw-link verify in scripts/gate.sh) counts as EXACT;
- stub: a STUB row whose compiled size already equals the target size.

Rows in the exceptions file (`MODULE 0xVA reason`, `#` comments) are printed as excepted and do not
fail. Exit status: 0 without findings, 1 with findings.
"""

import argparse
import json
import subprocess
import sys
import tomllib
from dataclasses import dataclass
from pathlib import Path
from typing import Any

from rebrew.cli import require_config
from rebrew.metadata.functions import load_metadata

STATUS_RANK = {
    "EXACT": 6,
    "RELOC": 5,
    "PROVEN": 4,
    "NEAR_MATCHING": 3,
    "SIZE_MISMATCH": 2,
    "STUB": 1,
}
DEFAULT_EXCEPTIONS = "scripts/checkpoint_exceptions.txt"
DEFAULT_JOBS = 4
STORE = "rebrew-functions.toml"
STORE_DIR = "rebrew-functions.d"

Key = tuple[str, int]
# Any: metadata rows and verify results are heterogeneous TOML/JSON tables owned by rebrew.
Row = dict[str, Any]


@dataclass(frozen=True)
class Finding:
    kind: str
    key: Key
    name: str
    old: str
    new: str


def rank(status: str | None) -> int:
    return STATUS_RANK.get(status or "", 0)


def git(root: Path, *args: str) -> str:
    # No in-process reader for a committed tree.
    return subprocess.run(
        ["git", *args], cwd=root, capture_output=True, text=True, check=True
    ).stdout


def base_rows(root: Path, rev: str) -> dict[Key, Row]:
    """Function rows of the store and its direct drop-in fragments at *rev*."""
    rows: dict[Key, Row] = {}
    listed = git(root, "ls-tree", "-r", "--name-only", rev, "--", STORE, STORE_DIR)
    for path in listed.splitlines():
        if path != STORE and not (Path(path).parent == Path(STORE_DIR) and path.endswith(".toml")):
            continue
        for key, value in tomllib.loads(git(root, "show", f"{rev}:{path}")).items():
            module, dot, va = key.partition(".")
            if isinstance(value, dict) and dot and va.startswith("0x"):
                rows[(module, int(va, 16))] = value
    return rows


def measure(root: Path, target: str, jobs: int) -> list[Row]:
    # rebrew exposes verification as a CLI; its --json report is the supported interface.
    cmd = ["rebrew", "verify", "--no-promote", "--json", "--jobs", str(jobs), "--target", target]
    proc = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
    try:
        results: list[Row] = json.loads(proc.stdout)["results"]
    except json.JSONDecodeError, KeyError, TypeError:
        sys.exit(f"{' '.join(cmd)} gave no report (exit {proc.returncode}):\n{proc.stderr[-2000:]}")
    return results


def measured_rows(root: Path, targets: list[str], jobs: int) -> dict[Key, Row]:
    """Verify results by row; a row measured twice keeps its lower verdict."""
    measured: dict[Key, Row] = {}
    for target in targets:
        for result in measure(root, target, jobs):
            key = (result["module"], int(result["va"], 16))
            if key not in measured or rank(result["status"]) < rank(measured[key]["status"]):
                measured[key] = result
    return measured


def effective_status(row: Row, result: Row) -> str:
    status: str = result["status"]
    linked = row.get("verification", {}).get("linked_image_hash")
    if status == "RELOC" and row.get("status") == "EXACT" and linked:
        return "EXACT"
    return status


def findings(old: dict[Key, Row], cur: dict[Key, Row], measured: dict[Key, Row]) -> list[Finding]:
    found: list[Finding] = []
    for key in sorted(old.keys() | cur.keys()):
        before, now = old.get(key, {}), cur.get(key, {})
        name = now.get("name") or before.get("name") or "?"
        old_status, status = before.get("status"), now.get("status")
        unbound = bool(before.get("file")) and not now.get("file")
        if rank(status) < rank(old_status) or (old_status and not status) or unbound:
            new = (status or "none") + (" (unbound)" if unbound else "")
            found.append(Finding("fall", key, name, old_status or "none", new))
        result = measured.get(key)
        if result is None or not status:
            continue
        actual = effective_status(now, result)
        if rank(status) > rank(actual):
            found.append(Finding("overclaim", key, name, status, actual))
        size = result.get("size")
        if status == "STUB" and size is not None and result.get("obj_size") == size:
            found.append(Finding("stub", key, name, status, f"{actual} size {size}"))
    return found


def load_exceptions(path: Path) -> dict[Key, str]:
    exceptions: dict[Key, str] = {}
    for number, line in enumerate(path.read_text().splitlines(), 1):
        text = line.split("#", 1)[0].strip()
        if not text:
            continue
        parts = text.split(maxsplit=2)
        if len(parts) != 3 or not parts[1].lower().startswith("0x"):
            sys.exit(f"{path}:{number}: expected 'MODULE 0xVA reason', got {line!r}")
        exceptions[(parts[0], int(parts[1], 16))] = parts[2]
    return exceptions


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--base", default="HEAD", help="git revision to compare with (HEAD)")
    parser.add_argument("--exceptions", help=f"reviewed exceptions file ({DEFAULT_EXCEPTIONS})")
    parser.add_argument("--jobs", type=int, default=DEFAULT_JOBS, help="verify jobs per target")
    args = parser.parse_args()

    cfg = require_config(json_mode=True)
    root = Path(cfg.root)
    exceptions = load_exceptions(Path(args.exceptions or root / DEFAULT_EXCEPTIONS))
    cur = load_metadata(cfg.metadata_dir)
    measured = measured_rows(root, cfg.all_targets, args.jobs)
    failed = 0
    for f in findings(base_rows(root, args.base), cur, measured):
        reason = exceptions.get(f.key)
        line = f"{f.kind:9} {f.key[0]} 0x{f.key[1]:08x} {f.name}: {f.old} -> {f.new}"
        print(line + (f"  [excepted: {reason}]" if reason else ""))
        if reason is None:
            failed += 1
    unmeasured = sum(1 for key, row in cur.items() if row.get("status") and key not in measured)
    print(f"{unmeasured} stored statuses have no verify result on any target")
    print(f"checkpoint vs {args.base}: {failed} finding(s)")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())

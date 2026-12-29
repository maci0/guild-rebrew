"""Write a combined decompilati.onl report from the reconstruction-status figure.

The figure is the committed per-binary source: `refresh_readme_status.py`
rewrites it from `rebrew status`. This script needs only that SVG, so CI can
run it without game binaries.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from html import unescape
from pathlib import Path
from typing import Any, NoReturn
from xml.etree import ElementTree as ET

BINARIES = (
    "server.dll",
    "Europa1400Gold_TL.exe",
    "Europa1400Gold.exe",
    "server_de.dll",
    "GildeGold_TL.exe",
    "GildeGold.exe",
)
STATUS_SVG = Path("docs/assets/reconstruction-status.svg")
COUNT = r"([\d,]+)"
COUNT_PAIR = COUNT + r" (?:/|of) " + COUNT
ROW = re.compile(
    r"(?P<name>"
    + "|".join(re.escape(name) for name in BINARIES)
    + r") \([^)]+\): (?:Code accounting|Matched code with alignment fill): "
    + COUNT_PAIR
    + r" bytes.*?C function matches: "
    + COUNT_PAIR
    + r" functions.*?Raw file, original offsets: "
    + COUNT_PAIR
    + r" bytes",
    re.DOTALL,
)


def fail(message: str) -> NoReturn:
    raise SystemExit(message)


def project_root() -> Path:
    here = Path(__file__).resolve()
    for parent in here.parents:
        if (parent / "rebrew-project.toml").exists():
            return parent
    fail("rebrew-project.toml not found above " + str(here))


def parse_count(text: str) -> int:
    return int(text.replace(",", ""))


def status_description(svg_path: Path) -> str:
    root = ET.parse(svg_path).getroot()  # noqa: S314 - committed repository figure
    desc = root.find("{http://www.w3.org/2000/svg}desc")
    if desc is None or not (desc.text or "").strip():
        fail(f"{svg_path}: missing reconstruction status description")
    return unescape(desc.text or "")


def parse_status(svg_path: Path) -> list[dict[str, Any]]:
    found: dict[str, dict[str, Any]] = {}
    for match in ROW.finditer(status_description(svg_path)):
        name = match.group("name")
        code_matching, code_total, fn_matching, fn_total, file_matching, file_total = (
            parse_count(match.group(i)) for i in range(2, 8)
        )
        found[name] = {
            "name": name,
            "code_matching": code_matching,
            "code_total": code_total,
            "fn_matching": fn_matching,
            "fn_total": fn_total,
            "file_matching": file_matching,
            "file_total": file_total,
        }
    missing = [name for name in BINARIES if name not in found]
    if missing:
        fail(f"{svg_path}: missing binaries: {', '.join(missing)}")
    extra = sorted(set(found) - set(BINARIES))
    if extra:
        fail(f"{svg_path}: unexpected binaries: {', '.join(extra)}")
    return [found[name] for name in BINARIES]


def area_from_row(row: dict[str, Any]) -> dict[str, Any]:
    matching = row["code_matching"]
    total = row["code_total"]
    identical = row["file_total"] > 0 and row["file_matching"] == row["file_total"]
    linked = min(total, max(matching, total if identical else matching))
    return {
        "name": row["name"],
        "code": {
            "total": total,
            "matching": matching,
            "non_matching": total - matching,
            "linked": linked,
        },
        "functions": {"total": row["fn_total"], "matching": row["fn_matching"]},
    }


def combine(areas: list[dict[str, Any]]) -> dict[str, Any]:
    code = {
        key: sum(area["code"][key] for area in areas)
        for key in ("total", "matching", "non_matching", "linked")
    }
    functions = {
        key: sum(area["functions"][key] for area in areas) for key in ("total", "matching")
    }
    return {"unit": "bytes", "code": code, "functions": functions, "areas": areas}


def require_count(value: object, label: str) -> int:
    if not isinstance(value, int) or isinstance(value, bool) or value < 0:
        fail(f"{label} must be a non-negative integer")
    return value


def validate_code(code: object, label: str) -> dict[str, int]:
    if not isinstance(code, dict):
        fail(f"{label} must be an object")
    counts = {
        key: require_count(code.get(key), f"{label}.{key}")
        for key in ("total", "matching", "non_matching", "linked")
    }
    if counts["matching"] + counts["non_matching"] > counts["total"]:
        fail(f"{label}: matching + non_matching exceeds total")
    if counts["linked"] > counts["total"]:
        fail(f"{label}: linked exceeds total")
    if counts["linked"] < counts["matching"]:
        fail(f"{label}: linked is below matching")
    return counts


def validate_functions(functions: object, label: str) -> dict[str, int]:
    if not isinstance(functions, dict):
        fail(f"{label} must be an object")
    counts = {
        key: require_count(functions.get(key), f"{label}.{key}") for key in ("total", "matching")
    }
    if counts["matching"] > counts["total"]:
        fail(f"{label}: matching exceeds total")
    return counts


def validate_report(report: object) -> dict[str, Any]:
    if not isinstance(report, dict):
        fail("report must be an object")
    if report.get("unit") != "bytes":
        fail('unit must be "bytes"')
    areas = report.get("areas")
    if not isinstance(areas, list) or [area.get("name") for area in areas] != list(BINARIES):
        fail("areas must list the six binaries in order")
    totals = {"total": 0, "matching": 0, "non_matching": 0, "linked": 0}
    fn_totals = {"total": 0, "matching": 0}
    for area in areas:
        if not isinstance(area, dict):
            fail("each area must be an object")
        name = area["name"]
        code = validate_code(area.get("code"), f"{name}.code")
        functions = validate_functions(area.get("functions"), f"{name}.functions")
        for key, value in code.items():
            totals[key] += value
        for key, value in functions.items():
            fn_totals[key] += value
    code = validate_code(report.get("code"), "code")
    functions = validate_functions(report.get("functions"), "functions")
    if code != totals:
        fail("combined code counts must equal the sum of areas")
    if functions != fn_totals:
        fail("combined function counts must equal the sum of areas")
    return report


def build_report(svg_path: Path) -> dict[str, Any]:
    return validate_report(combine([area_from_row(row) for row in parse_status(svg_path)]))


def main(argv: list[str] | None = None) -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--svg", type=Path, default=None, help="reconstruction-status.svg path")
    parser.add_argument("--output", type=Path, default=Path("report.json"))
    args = parser.parse_args(argv)
    root = project_root()
    svg_path = args.svg if args.svg is not None else root / STATUS_SVG
    report = build_report(svg_path)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    matching = report["code"]["matching"]
    total = report["code"]["total"]
    percent = 100.0 * matching / total if total else 0.0
    print(f"Wrote {args.output} ({matching} / {total} code bytes, {percent:.4f}%)")


if __name__ == "__main__":
    main(sys.argv[1:])

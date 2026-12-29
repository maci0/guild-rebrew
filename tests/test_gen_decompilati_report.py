"""Report generation from the committed reconstruction-status figure."""

from __future__ import annotations

import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import gen_decompilati_report as gen  # noqa: E402 - needs the sys.path insert above

SVG = ROOT / "docs/assets/reconstruction-status.svg"


def test_committed_status_builds_a_valid_combined_report() -> None:
    report = gen.build_report(SVG)
    assert report["unit"] == "bytes"
    assert [area["name"] for area in report["areas"]] == list(gen.BINARIES)
    matching = report["code"]["matching"]
    total = report["code"]["total"]
    assert 0 < matching <= total
    assert matching == sum(area["code"]["matching"] for area in report["areas"])
    assert total == sum(area["code"]["total"] for area in report["areas"])
    assert report["code"]["linked"] >= matching
    assert report["code"]["matching"] + report["code"]["non_matching"] <= total
    assert report["functions"]["matching"] <= report["functions"]["total"]


def test_identical_files_report_linked_code_as_the_full_text() -> None:
    rows = {row["name"]: row for row in gen.parse_status(SVG)}
    report = gen.build_report(SVG)
    areas = {area["name"]: area for area in report["areas"]}
    for name in ("server.dll", "Europa1400Gold_TL.exe", "server_de.dll"):
        assert rows[name]["file_matching"] == rows[name]["file_total"]
        assert areas[name]["code"]["linked"] == areas[name]["code"]["total"]
        assert areas[name]["code"]["matching"] == areas[name]["code"]["total"]


def test_validate_report_rejects_broken_invariants() -> None:
    report = gen.build_report(SVG)
    broken = json.loads(json.dumps(report))
    broken["code"]["linked"] = broken["code"]["matching"] - 1
    with pytest.raises(SystemExit, match="linked"):
        gen.validate_report(broken)
    broken = json.loads(json.dumps(report))
    broken["unit"] = "functions"
    with pytest.raises(SystemExit, match="unit"):
        gen.validate_report(broken)


def test_main_writes_report_json(tmp_path: Path) -> None:
    output = tmp_path / "report.json"
    gen.main(["--svg", str(SVG), "--output", str(output)])
    written = json.loads(output.read_text(encoding="utf-8"))
    assert written == gen.build_report(SVG)

"""Unit tests for scripts/de_bind_twins.py pair ranking and selection.

pairs() picks one German twin per English function from 9 overlapping
client maps (13 server maps share the code). A wrong rank binds the wrong
German body to a shared definition, and a dropped uniqueness guard binds
one English function to two German addresses. These tests pin the ranking
order from pair_rank's docstring and the one-to-one invariants on the real
maps, instead of only exercising the maps by running the binder.
"""

from __future__ import annotations

import sys
from pathlib import Path
from typing import TYPE_CHECKING

ROOT = Path(__file__).resolve().parents[1]

if TYPE_CHECKING:
    from _pytest.monkeypatch import MonkeyPatch
sys.path.insert(0, str(ROOT / "scripts"))
import de_bind_twins as bind  # noqa: E402 - needs the sys.path insert above


def test_pair_rank_order_matches_docstring() -> None:
    # Reviewed pairs first, then hash/aligned, then measured/native/callee,
    # then other methods, then signature pairs last.
    assert bind.pair_rank("map-en-de-review.csv", {"method": "sig"}) == -1
    assert bind.pair_rank("map-en-de.csv", {"method": "hash"}) == 0
    assert bind.pair_rank("map-en-de.csv", {"method": ""}) == 0
    assert bind.pair_rank("map-en-de-aligned.csv", {}) == 0
    assert bind.pair_rank("map-en-de-native.csv", {}) == 1
    assert bind.pair_rank("map-en-de-measured.csv", {}) == 1
    assert bind.pair_rank("map-en-de-callee.csv", {}) == 1
    assert bind.pair_rank("map-en-de.csv", {"method": "other"}) == 2
    assert bind.pair_rank("map-en-de-sig.csv", {}) == 3
    # Rank is a strict order: every reviewed rank beats every sig rank.
    assert bind.pair_rank("x-review.csv", {}) < bind.pair_rank("x-sig.csv", {})


def test_pairs_are_one_to_one_and_respect_exclusions() -> None:
    for mode in ("client", "server"):
        selected = bind.pairs(bind.MODES[mode]["maps"])
        assert selected, mode
        assert len(selected) == len(set(selected)), mode
        assert len(selected) == len(set(selected.values())), mode
    exclude = ROOT / "docs/de/map-exclude.csv"
    assert exclude.is_file()
    client = bind.pairs(bind.MODES["client"]["maps"])
    for row in bind.read_csv(exclude):
        en, de = int(row["en_va"], 16), int(row["de_va"], 16)
        assert client.get(en) != de, (en, de)


def test_pairs_prefers_higher_ranked_map_on_conflict(
    tmp_path: Path, monkeypatch: MonkeyPatch
) -> None:
    # One English VA in two maps: the reviewed pair must win over the
    # signature pair regardless of map order in the list.
    maps_dir = tmp_path / "docs/de"
    maps_dir.mkdir(parents=True)
    (maps_dir / "map-en-de-review.csv").write_text("en_va,de_va\n0x1000,0x2000\n", encoding="utf-8")
    (maps_dir / "map-en-de-sig.csv").write_text("en_va,de_va\n0x1000,0x3000\n", encoding="utf-8")
    (maps_dir / "map-exclude.csv").write_text("en_va,de_va\n", encoding="utf-8")
    monkeypatch.setattr(bind, "ROOT", tmp_path)
    selected = bind.pairs(["docs/de/map-en-de-sig.csv", "docs/de/map-en-de-review.csv"])
    assert selected == {0x1000: 0x2000}

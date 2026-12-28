"""Drive shipped cross-import on one function that already lives in both clients.

The fixture is a real source file with one body and one metadata binding per client.
The test loads both binaries through rebrew, builds the signatures cross-import
uses, and asks cross_match whether the destination bytes are that source function.
A dry-run of import_shared_function must name the same file.
"""

from __future__ import annotations

from pathlib import Path

import pytest
from rebrew.cli import require_config
from rebrew.config import load_config
from rebrew.cross_import import (
    cross_match,
    import_shared_function,
    signature_for,
    target_bytes_by_va,
)
from rebrew.metadata.bindings import SourceBinding, read_source_bindings
from rebrew.metadata.replication import MetadataConflictError

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "src" / "Develop" / "Units" / "character" / "character.c"


def _bindings(target: str) -> list[SourceBinding]:
    cfg = load_config(root=ROOT, target=target)
    return read_source_bindings(
        SOURCE,
        target_name=cfg.module,
        base_dir=cfg.reversed_dir,
        metadata_dir=cfg.metadata_dir,
        project_root=cfg.root,
    )


def test_shared_bound_function_is_the_transferred_body() -> None:
    try:
        gold = _bindings("Europa1400Gold.exe")
        goldtl = _bindings("Europa1400Gold_TL.exe")
    except MetadataConflictError as exc:
        # Live replica conflict (e.g. lane worktree sqlite/toml diverge):
        # bindings unreadable, nothing proven. Skip naming the cause, like
        # the missing-binary skip below; the operator reconciles replicas.
        pytest.skip(f"metadata replicas conflict, bindings unreadable: {exc}")
    assert len(gold) >= 1 and len(goldtl) >= 1
    gold_hit = [b for b in gold if b.va == 0x0040ABD0]
    tl_hit = [b for b in goldtl if b.va == 0x0040BA00]
    assert len(gold_hit) == 1 and len(tl_hit) == 1
    gold = gold_hit
    goldtl = tl_hit
    assert gold[0].module == "GOLD"
    assert goldtl[0].module == "GOLDTL"
    # One body, one name in both clients; the name itself is naming's to change.
    assert gold[0].name and gold[0].name == goldtl[0].name
    assert f" {gold[0].name}(" in SOURCE.read_text(encoding="utf-8")
    assert gold[0].va != goldtl[0].va
    assert gold[0].size and gold[0].size == goldtl[0].size

    cfg_gold = require_config(target="Europa1400Gold.exe", root=ROOT)
    cfg_tl = require_config(target="Europa1400Gold_TL.exe", root=ROOT)
    missing = [
        str(cfg.target_binary) for cfg in (cfg_gold, cfg_tl) if not cfg.target_binary.is_file()
    ]
    if missing:
        # Skips only the live-binary half (signature match at score 100),
        # after the binding/size asserts; the reason names the absent file
        # so -rs shows what is unproven.
        pytest.skip(f"original client binaries not present: {', '.join(missing)}")
    gold_bytes = target_bytes_by_va(cfg_gold, {gold[0].va: gold[0].size})
    tl_bytes = target_bytes_by_va(cfg_tl, {goldtl[0].va: goldtl[0].size})
    assert set(gold_bytes) == {gold[0].va}
    assert set(tl_bytes) == {goldtl[0].va}

    src_sig = signature_for(cfg_gold, gold_bytes[gold[0].va], gold[0].va)
    dst_sig = signature_for(cfg_tl, tl_bytes[goldtl[0].va], goldtl[0].va)
    assert src_sig is not None and dst_sig is not None
    matched = cross_match(
        {goldtl[0].va: dst_sig},
        {gold[0].va: src_sig},
        min_score=95.0,
        min_gap=5.0,
    )
    assert goldtl[0].va in matched
    src_va, score = matched[goldtl[0].va]
    assert src_va == gold[0].va
    assert score == 100.0

    rel = SOURCE.relative_to(cfg_gold.reversed_dir).as_posix()
    preview = import_shared_function(
        cfg_tl,
        cfg_gold,
        goldtl[0].va,
        gold[0].va,
        rel,
        goldtl[0].size,
        dry_run=True,
    )
    assert preview["action"] == "would-import-shared"
    assert Path(preview["filepath"]).name == SOURCE.name
    assert preview["dst_va"] == f"0x{goldtl[0].va:08x}"
    assert preview["src_va"] == f"0x{gold[0].va:08x}"

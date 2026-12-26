# Current work

## 2026-12-11 snapshot (UTC)

`uv run --frozen rebrew status --all-targets --json` reports stored verdicts. C matches = object `EXACT` + `RELOC` minus whole-function assembly; README SVGs are canonical (`scripts/refresh_readme_status.py`). Client raw builds live under `build/consolidation-baseline-pp/` (absent in this worktree, so accounted `.text`/raw scores are omitted).

- English server: byte-identical (286,720 bytes); 545/548 data rows verified (3 unchecked `.data`); 251/251 functions covered (22 `EXACT`, 229 `RELOC`; all also have linked `EXACT`).
- German server: 249/249 functions matched (22 `EXACT`, 227 `RELOC`); 672/675 data rows verified (3 unchecked `.data`).
- [Server gate](build.md#run-the-server-gate) · [Client comparison](../stubs/README.md). Snapshot under Rebrew 6.134.0 (`pyproject.toml`); run `uv run --frozen rebrew lint --warnings-as-errors --all-targets` for current warnings (`W020`: undocumented inline `__asm`; `W031`: stale/unchecked type bindings).

## Open work

1. **Replace [client placeholders](../stubs/README.md#placeholder-stubs)** with verified providers and data owners. Top GoldTL data actions: displaced `gm_EntityRelationMatrix` (`0x00869480`), `gm_RelationDeltaMatrix` (`0x0090e0a0`). Review camera-track floats `d3_CamLastTrackedPosY`/`Z` (`0x00773e18`/`0x00773e1c`) and string overlap `str_Beamed_home` (`0x006a42f8`, Gold view `g_6a42fc` `0x006253b0`) before allocating storage; establish full extents/backing objects, relink, and verify placement, imports, data, and full file ([data-ownership.md](data-ownership.md)). Both clients also hold two law-table placeholders: 4-byte `gm_LawEntries` (`symbol_stubs.c`) and zeroed `g_68ff68[0x105]` (1,044 bytes, `specials.toml`); native tables (GoldTL `0x0068ff68`, Gold `0x00611238`) contain 29 initialized 36-byte callback records; recover source owner and records before merging.
2. **Recover GoldTL/Gold bodies** from native evidence (`rebrew todo --target Europa1400Gold_TL.exe --json`; check blockers first; [codegen-walls.md](codegen-walls.md)). Gold twin pairing by aligned calls and equal-size link-order slots is exhausted (2026-12-09). ~100 paired names remain blocked in `rebrew source binding rebind` by mismatched local caller prototypes (e.g., `he_AssignActionSlot` 55 callers, `gm_GetEntityUiFlags` 19, `gm_MatchesTargetFilter` `unsigned short` args). Align caller prototypes only after comparing GoldTL, GoldDETL, and Gold (`ai_CalcMeisterLager` lost 5 bytes otherwise; [provenance.md](provenance.md)).
3. **Recheck shared-source candidates** across all affected targets (prior regressions: `gm_SubObjekt`, `gm_AllocBuildingDefaults`, `cm_ExProdObjekt`, `gm_ResolveEntityRecord`, `gm_AssignBuildingOwner`, `gm_ResolveEntitySlot`; incomplete review: `gm_QueryEntities`). Verify current bindings and whole-TU results first ([provenance.md](provenance.md)).
4. **Review unknown names and placement** as evidence emerges; check shared declarations and data bindings before renaming ([naming_conventions.md](naming_conventions.md), [source-layout.md](source-layout.md)).
5. **Match original unused-function linking**: test `/DEBUG` on GoldTL (confirming 32-byte `.rdata` constant shift) and `/OPT:REF` on Gold and both German clients (currently `/OPT:NOREF`). Neither is tested on a full client; compare imports, sections, and verdicts ([msvc6-link-layout.md](msvc6-link-layout.md#unused-and-identical-functions)).

## Choose work from canonical inputs

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
```

Verify evidence applies to the selected target.

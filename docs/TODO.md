# Current work

## 2026-12-11 snapshot (UTC)

`uv run --frozen rebrew status --all-targets --json` reports stored verdicts. C matches = object `EXACT` + `RELOC` minus whole-function assembly; README SVGs are canonical (`scripts/refresh_readme_status.py`). Client raw builds live under `build/consolidation-baseline-pp/` (absent in this worktree, so accounted `.text`/raw scores are omitted).

- **English server**: byte-identical (286,720 bytes); 545/548 data rows verified (3 unchecked `.data`); 251/251 functions covered (22 `EXACT`, 229 `RELOC`; all also have linked `EXACT`).
- **German server**: 249/249 functions matched (22 `EXACT`, 227 `RELOC`); 672/675 data rows verified (3 unchecked `.data`).
- [Server gate](build.md#run-the-server-gate) · [Client comparison](../stubs/README.md). Snapshot under Rebrew 6.134.0 (`pyproject.toml`); run `uv run --frozen rebrew lint --warnings-as-errors --all-targets` for current warnings (`W020`: undocumented inline `__asm`; `W031`: stale/unchecked type bindings).

## Open work

1. **Replace [client placeholders](../stubs/README.md#placeholder-stubs)** with verified providers and data owners. Top GoldTL data actions: displaced `gm_EntityRelationMatrix` (`0x00869480`), `gm_RelationDeltaMatrix` (`0x0090e0a0`). Review camera-track floats `d3_CamLastTrackedPosY`/`Z` (`0x00773e18`/`0x00773e1c`) and string overlap `str_Beamed_home` (`0x006a42f8`, Gold view `g_6a42fc` `0x006253b0`) before allocating storage; establish full extents/backing objects, relink, and verify placement, imports, data, and full file ([data-ownership.md](data-ownership.md)). Both clients also hold two law-table placeholders: 4-byte `gm_LawEntries` (`symbol_stubs.c`) and zeroed `g_68ff68[0x105]` (1,044 bytes, `specials.toml`); native tables (GoldTL `0x0068ff68`, Gold `0x00611238`) contain 29 initialized 36-byte callback records; recover source owner and records before merging.
2. **Recover GoldTL/Gold bodies** from native evidence (`rebrew todo --target Europa1400Gold_TL.exe --json`; check blockers first; [HANDOFF.md](HANDOFF.md), [codegen-walls.md](codegen-walls.md)). Gold twin pairing by aligned calls and equal-size link-order slots is exhausted (2026-12-09). ~100 paired names remain blocked in `rebrew source binding rebind` by mismatched local caller prototypes (e.g., `he_AssignActionSlot` 55 callers, `gm_GetEntityUiFlags` 19, `gm_MatchesTargetFilter` `unsigned short` args). Align caller prototypes only after comparing GoldTL, GoldDETL, and Gold (`ai_CalcMeisterLager` lost 5 bytes otherwise; [provenance.md](provenance.md)).
3. **Recheck shared-source candidates** across all affected targets (prior regressions: `gm_SubObjekt`, `gm_AllocBuildingDefaults`, `cm_ExProdObjekt`, `gm_ResolveEntityRecord`, `gm_AssignBuildingOwner`, `gm_ResolveEntitySlot`; incomplete review: `gm_QueryEntities`). Verify current bindings and whole-TU results first ([provenance.md](provenance.md)).
4. **Review unknown names and placement** as evidence emerges; check shared declarations and data bindings before renaming ([naming_conventions.md](naming_conventions.md), [source-layout.md](source-layout.md)).
5. **Match original unused-function linking**: test `/DEBUG` on GoldTL (confirming 32-byte `.rdata` constant shift) and `/OPT:REF` on Gold and both German clients (currently `/OPT:NOREF`). Neither is tested on a full client; compare imports, sections, and verdicts ([msvc6-link-layout.md](msvc6-link-layout.md#unused-and-identical-functions)).

## Matching leads

Check current diffs before retrying:

| GoldTL VA | What to check |
| --- | --- |
| 0x00499950 | 250B `RELOC`; all 8 method operands validate inside the 0x49-record table. Recover table owner/placement (placeholders allocate 4B). |
| 0x00494820 | Native init gives `am_MethodIniPath` `0x104` capacity (extent/owner unresolved); client placeholders allocate 1B followed 4B later by `am_Methods` (overwrite risk). Review both together. Initializer is 1697/1700B (header-write error exits/loop setup differ; separate returns and shared close label failed). |
| 0x004f0eb0 | Gold reads float `0x5eb9fc` (`0.002f`) via raw address; literal matches Gold object but links at `0x5906fc`. Recover native literal placement first. |
| 0x004f4830 | `gm_GetLawEntry` takes signed 32-bit index and returns `int` (`game_law.h`, `gm_law_entries.c`). Local declarations in `gm_SetLawValue.c`/`gm_RebuildCrimeGrid.c` keep `unsigned char` (and `void` return in the latter) because fixing them alters compiled bytes; retain until regression-free. |
| 0x004a4410 | `ai_ComputeBaseActionScore` has shared 7-arg decl (`0x4967ee` call + selector result buffers); forwarding wrappers still pass pointers as ints and callback field is opaque. Keep `ChangeProfession` in `game_data.h` (moving shifted 98 GoldTL bytes) and `spiel.h` scoring prototype (editing shifted 3 linked bytes in `d2_ShowGebaeudeRoundBalance`) until sensitivity is understood. |
| 0x00495180 | 623/625B: emits `test eax, eax` vs native `cmp eax, esi` (redundant zero check matched in scratch; seek faithful single-check form). End cursor is method-table end + `0x28`; table-relative form validates in all 3 editions once table sits at native VA (displaced table + fixed cursor can overrun 73 records). |
| 0x00495400 | `ai_SelectBestMethod` takes 32-bit index (`client_method_selector.h`: `int ai_SelectBestMethod(int who, int idx, int arg, void* firstResult, void* secondResult)`). `ai_StartBeatUp.c`/`ai_StartAnschwaerzen.c` keep `unsigned short` 2nd param to avoid byte regressions. |
| 0x00418210 | 880/904B (Nov 11): native reuses dead `obj` arg slot for `len`, conversion temps, and `alive`; decl order and added scopes failed. |
| 0x004cf000, 0x004da170, 0x005d0460 | Review x87 scheduling and tail-call formation vs native TU neighbors (related `0x004cefb0` is `EXACT`). |
| 0x00446540, 0x004a0bb0 | Review SIB base/index allocation (operand swaps/pointer arithmetic failed; related `0x0041bf90` is `RELOC`). |

## Choose work from canonical inputs

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
```

Verify evidence applies to the selected target. Prior queues: [goal-history.md](goal-history.md#full-notebooks).

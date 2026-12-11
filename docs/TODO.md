# Current work

## 2026-12-11 snapshot (UTC)

`uv run --frozen rebrew status --all-targets --json` reads stored function
verdicts. C matches are object `EXACT` plus `RELOC` stored statuses, minus
whole-function assembly matches; the README status graphics are the canonical
count (refresh them with `scripts/refresh_readme_status.py`). Client raw
builds live under `build/consolidation-baseline-pp/` (absent in this
worktree), so accounted `.text` and raw-byte scores are absent here.

The English server remains byte-identical to its reference (286,720 bytes;
545 of 548 stored data rows verified (3 unchecked rows, all `.data`), 251 of
251 catalog functions covered: 22 stored `EXACT`, 229 `RELOC`; linked `EXACT`
is recorded separately and every server function also has a linked `EXACT`).
The German server matches 249 of its 249 functions (22 stored `EXACT`,
227 `RELOC`) and 672 of 675 data rows verified (3 unchecked rows, all
`.data`).
[Server gate](build.md#run-the-server-gate) · [Client comparison](../stubs/README.md)

Snapshot under pinned Rebrew 6.134.0 (`pyproject.toml`). Re-run
`uv run --frozen rebrew lint --warnings-as-errors --all-targets` for current
warnings (W020: inline `__asm` without recorded original-assembly
provenance; W031: unchecked/stale type bindings).

## Open work

1. Replace [client placeholders](../stubs/README.md#placeholder-stubs) with
   verified function providers and data owners. GoldTL's two top data actions
   are displaced `gm_EntityRelationMatrix` (0x00869480) and
   `gm_RelationDeltaMatrix` (0x0090e0a0). Review the camera-track floats at
   `d3_CamLastTrackedPosY`/`d3_CamLastTrackedPosZ` (0x00773e18/0x00773e1c) and
   the string overlap at `str_Beamed_home` (0x006a42f8, Gold view
   `g_6a42fc` at 0x006253b0) before allocating storage. Establish complete extents and
   backing objects, then relink and check placement, imports, data and the whole
   file. [Data ownership](data-ownership.md)
   The law table has two distinct linked placeholders in both clients: a
   4-byte `gm_LawEntries` (`int gm_LawEntries = 0` in each
   `symbol_stubs.c`) and a zeroed `g_68ff68[0x105]` (1,044 bytes, from each
   `specials.toml`). The native GoldTL table at `0x0068ff68` and Gold table
   at `0x00611238` each contain 29 initialized 36-byte records with callback
   pointers. Establish their source owner and reconstruct the initialized
   records before merging placeholders.
2. Recover GoldTL and Gold bodies from native evidence. Run
   `rebrew todo --target Europa1400Gold_TL.exe --json` for the current top
   actions and read their blockers before trying another source shape.
   [Unfinished reviews](HANDOFF.md) · [Compiler probes](codegen-walls.md)
   Gold twins of bound GoldTL bodies: pairing by aligned direct calls and by
   link-order slot (equal sizes) is exhausted as of 2026-12-09. About 100
   paired names remain refused by `rebrew source binding rebind` because a
   caller carries a local prototype that differs from the definition (for
   example `he_AssignActionSlot`, 55 callers; `gm_GetEntityUiFlags`, 19;
   `gm_MatchesTargetFilter`, which callers declare with `unsigned short`
   arguments). Align a caller prototype only after comparing that caller
   before and after on GoldTL, GoldDE and Gold; `ai_CalcMeisterLager` lost
   5 bytes this way. [Provenance](provenance.md)
3. Recheck shared-source candidates against all affected targets. Prior
   regressions involved `gm_SubObjekt`, `gm_AllocBuildingDefaults`,
   `cm_ExProdObjekt`, `gm_ResolveEntityRecord`, `gm_AssignBuildingOwner` and
   `gm_ResolveEntitySlot`. The earlier `gm_ff_Objekt` review was incomplete.
   Check current bindings and whole-TU results first. [Provenance](provenance.md)
4. Resolve two GoldTL zlib candidates still bound to loose game sources.
   The vendored `deflateCopy` and `deflate_fast` bodies compare as `RELOC` at
   the native addresses below, but their relocation bindings remain unresolved.
   The current GoldTL link map contains both the vendored and loose bodies at
   different addresses. Trace their callers, selected object contributions and
   placement before replacing a provider; removing a duplicate must preserve
   the existing linked bytes.
   The other rows formerly listed here are already bound elsewhere:
   `inflate_set_dictionary`, `zError` and `zcfree` as `LIBRARY`, and
   `0x0045fd70` / `0x004616e0` as the game bodies `InflateClientBlocks` and
   `vfs_InflateClientStream` in `src/Develop/Units/vfs/`. The comparison found
   no vendor match for `fcn_00401000`.
   [Vendoring](vendoring.md) · [Provenance](provenance.md)

   | GoldTL VA | Vendored candidate | Current loose verdict |
   | --- | --- | --- |
   | 0x0045dfd0 | `deflateCopy` | `RELOC` (`CopyClientDeflateStream`) |
   | 0x0045e520 | `deflate_fast` | `RELOC` (`vfs_DeflateClientFast`) |

5. Review unknown names and source placement as evidence becomes available.
   Check shared declarations and data bindings before renaming a file or
   symbol. [Naming conventions](naming_conventions.md) · [Source layout](source-layout.md)

## Matching leads

These are leads from earlier comparisons. Check current diffs before retrying.

| GoldTL VA | What to check |
| --- | --- |
| 0x00499950 | The 250-byte body is `RELOC`, and all eight method operands validate inside the evidenced 0x49-record table. Recover the table's storage owner and native placement; the client placeholders allocate only four bytes. In the current raw links, Gold's native table address lies inside the linked COMMON contribution `_dpad_aed32c`, and GoldTL's lies inside `_dpad_b0d740`, both defined in `Units/vfs/ls_WaitAndLoadNetSave.c`. These are linked placement overlaps, not evidence that the pads own the native table. Review their extents and surrounding objects together before changing allocations. |
| 0x00494820 | Native initialization supplies a `0x104` capacity for `am_MethodIniPath`, whose complete native extent and owner remain unresolved. Each linked client placeholder declares one byte and is followed four bytes later by its `am_Methods` placeholder, so a longer path can overwrite neighboring storage. Review this path and the method table together. The initializer remains 1697/1700 bytes; header-write error exits and loop setup differ from native code. Separate returns and a shared close label did not recover the match. |
| 0x004f0eb0 | Gold uses the float at 0x5eb9fc through a raw address. The native bytes encode `0.002f`; a literal produces a matching Gold object, but its linked operand is 0x5906fc. In the current Gold image, 0x5eb9fc instead falls inside `_dpad_6ed98c` in the zero-filled tail of `.data`. Recover the literal's native placement and the overlapping storage before replacing the operand. |
| 0x004f4830 | `gm_GetLawEntry` reads a signed 32-bit index and returns `int` (`game_law.h`, `gm_law_entries.c`). File-local declarations in `gm_SetLawValue.c` and `gm_RebuildCrimeGrid.c` still declare it with an `unsigned char` index (and `void` return in the latter), because correcting those declarations changes their compiled bodies. Keep the existing forms until they can be corrected without a binary regression. |
| 0x004a4410 | `ai_ComputeBaseActionScore` now has a shared seven-argument declaration, supported by the native call at 0x4967ee and the selector's result-buffer arguments. Several forwarding wrappers still represent pointer arguments as integers, and the record's callback field remains opaque. Keep the ChangeProfession declaration in place in `game_data.h`: moving it changed 98 GoldTL text bytes in unrelated functions. A scoring prototype edit to `spiel.h` changed three GoldTL bytes in the linked `d2_ShowGebaeudeRoundBalance`; preserve the existing declarations until its compiler sensitivity is understood. |
| 0x00495180 | The retained form matches 623 of 625 bytes. It emits `test eax, eax` where the reference reuses zero in `cmp eax, esi`. A redundant zero check matched the bytes in scratch. Look for a faithful form with one check. Its end cursor is the native method-table end plus 0x28; a table-relative form validates that operand in all three editions but needs the linked table at its native address. The current displaced table and fixed end cursor can make the built loop scan beyond the native 73 records. |
| 0x00495400 | `ai_SelectBestMethod` reads its entity index as a 32-bit argument (`client_method_selector.h`: `int ai_SelectBestMethod(int who, int idx, int arg, void* firstResult, void* secondResult)`). `ai_StartBeatUp.c` and `ai_StartAnschwaerzen.c` still declare it with an `unsigned short` second parameter, because correcting those declarations changes their compiled bodies; keep the existing forms pending a byte-preserving correction. |
| 0x00418210 | The November 11 result matched 880 of 904 bytes. The native code reuses the dead `obj` argument slot for `len`, conversion temporaries and `alive`. Declaration order and added scopes did not recover the stack slots. |
| 0x004cf000, 0x004da170, 0x005d0460 | Review x87 scheduling and tail-call formation against native TU neighbours. The related 0x004cefb0 now has stored `EXACT`. |
| 0x00446540, 0x004a0bb0 | Review SIB base/index allocation. Operand swaps and pointer-arithmetic rewrites failed in earlier probes. The related 0x0041bf90 now has stored `RELOC`. |

## Choose work from canonical inputs

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
```

Use the selected address for the findings lookup and check that the evidence applies to your target. See the
[research archive](goal-history.md#full-notebooks) for previous work queues.

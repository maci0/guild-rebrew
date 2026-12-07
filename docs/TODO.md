# Current work

## 2026-11-26 snapshot (UTC)

`uv run --frozen rebrew status --all-targets --json` reads stored function
verdicts and compares the configured raw builds with the references. The client
builds are under `build/consolidation-baseline-pp/`.

| Target | C matches / game functions | Accounted `.text` | Raw bytes equal at original offsets |
| --- | ---: | ---: | ---: |
| server.dll | 251 / 251 | 100.0% | 286,720 |
| GoldTL | 4,334 / 5,260 | 60.9% | 136,917 |
| Gold | 2,179 / 4,430 | 24.0% | 27,114 |

C matches count `EXACT` and `RELOC` and exclude seven Gold whole-function assembly
matches. Code accounting includes libraries and padding. Inventory totals
include functions without source and can change when native extents or
attribution change.

The existing server build matches the reference byte for byte. A read-only
verification of that image also passed all 652 data comparisons and all
whole-binary checks. The [1.25.0 release](releases/1.25.0.md#validation) records
the full gate, including compilation and Wine. Both client images still differ
and use placeholders. Rebuild before reporting a new working-tree result. [Server gate](build.md) · [Client comparison](../stubs/README.md)

`uv run --frozen rebrew lint --all-targets --json` (Rebrew 6.102.0, 2026-12-02) reported
5,256 files passed per target and zero lint findings.

## Open work

1. Replace [client placeholders](../stubs/README.md#placeholder-stubs) with
   verified function providers and data owners. GoldTL's two top data actions
   are displaced `g_869480` and `g_90e0a0`. Review the interior vector addresses
   `g_773e18` and `g_773e1c` and the string overlap at
   `g_6a42f8`/`g_6a42fc` before allocating storage. Establish complete extents and
   backing objects, then relink and check placement, imports, data and the whole
   file. Gold's `ai_ComputeActionScore` placeholder has a void return while
   the shared interface and reconstructed implementations return an integer.
   Nine native Gold calls target the 529-byte function at `0x004a4c10`,
   including calls at `0x00499610` and `0x0049c113`. Its prologue reads the
   law record at offset `0x0c`, and its return copies a result to EAX. The
   current Gold inventory includes this entry, although an older source-binding
   retirement says it was absorbed into a merged extent. The related shared C
   implementation currently emits 527 bytes for Gold and does not match.
   Recover the Gold body and reconcile its binding and link placement before
   replacing the placeholder. [Data ownership](data-ownership.md)
   The law table has two distinct linked placeholders: a one-byte
   `gm_LawEntries` and a 1,044-byte zeroed `g_68ff68`. The native GoldTL
   table at `0x0068ff68` and Gold table at `0x00611238` each contain 29
   initialized 36-byte records with callback pointers. Establish their source
   owner and reconstruct the initialized records before merging placeholders.
2. Recover GoldTL and Gold bodies from native evidence. The top GoldTL function
   actions on November 24 were `fcn_005ba910` (`SIZE_MISMATCH`),
   `cut_RunProzess` (0x004dcf50, `STUB`) and `io_AppendText` (`STUB`).
   Read their blockers before trying another source shape.
   [Unfinished reviews](HANDOFF.md) · [Compiler probes](codegen-walls.md)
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
| 0x004f4830 | `gm_GetLawEntry` reads a signed 32-bit index and returns `int`. `gm_SetLawValue` and `gm_RebuildCrimeGrid` still declare an 8-bit index, and the latter also declares a `void` return, because correcting those declarations changes their compiled bodies. Keep the existing forms until they can be corrected without a binary regression. |
| 0x004a4410 | `ai_ComputeBaseActionScore` now has a shared seven-argument declaration, supported by the native call at 0x4967ee and the selector's result-buffer arguments. Several forwarding wrappers still represent pointer arguments as integers, and the record's callback field remains opaque. Keep the ChangeProfession declaration in place in `game_data.h`: moving it changed 98 GoldTL text bytes in unrelated functions. A scoring prototype edit to `spiel.h` changed three GoldTL bytes in the linked `d2_ShowGebaeudeRoundBalance`; preserve the existing declarations until its compiler sensitivity is understood. |
| 0x00495180 | The retained form matches 623 of 625 bytes. It emits `test eax, eax` where the reference reuses zero in `cmp eax, esi`. A redundant zero check matched the bytes in scratch. Look for a faithful form with one check. Its end cursor is the native method-table end plus 0x28; a table-relative form validates that operand in all three editions but needs the linked table at its native address. The current displaced table and fixed end cursor can make the built loop scan beyond the native 73 records. |
| 0x00495400 | `ai_SelectBestMethod` reads its entity index as a 32-bit argument. `ai_StartAnschwaerzen` and `ai_StartBeatUp` still declare that parameter as `unsigned short`: correcting either declaration changes its compiled body, so both retain their previous declarations pending a byte-preserving correction. |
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

# German targets: decisions, assumptions and open questions

**Taken** items follow [goal.md](../../goal.md)/[AGENTS.md](../../AGENTS.md)/ledger/objective (reversible); **Open** items need the owner's answer.

**Objective** (Lennard agreed; maci pending): a faithful C89 tree reproducing EN (`server.dll`, `Europa1400Gold_TL.exe`, `Europa1400Gold.exe`) and DE v2.06 (`GildeGold_TL.exe`, `server_de.dll`, `GildeGold.exe` D21) with original toolchains, nothing from reference files at build time, and readable names/types. Lennard's non-identical hybrid only supplies names/types/behavior.

## Taken

- **D1**: DE targets (`GildeGold_TL.exe`/`GOLDDETL`, `server_de.dll`/`SERVERDE`) share this tree; no source copies.
- **D2**: Stacked `ADDRESS: GOLDDETL/SERVERDE` anchors above shared defs; locked writers only.
- **D3**: Lennard Ghidra twins rank exact hash > normalized body > link-order alignment (`gap`/`dup`), wrong where native pairs disagreed (6/8 `RELOC` after rebinding).
- **D4**: `SIZE` from EN twin, not coarser DE inventory (124/232 sampled differed; EN gave `RELOC`).
- **D5**: Raw EN string VAs cast to pointers become literals when unnamed elsewhere (VC6 without `/GF`: identical push).
- **D6**: Raw EN data VAs in non-matching DE twins become `g_<va>` only if every link compiling the file already defines it and no EN/Gold row is `EXACT` (ledger 2026-11-10/11).
- **D7**: Wrong/unsupported DE bindings get `source binding retire` with reason, never silent deletion.
- **D8**: Lint-flagged non-matching DE rows carry a `BLOCKER` with the measured difference; matching asm twins cite EN evidence (W005/W020).
- **D9**: DE-only behavior/constants: `#if` in shared defs or DE-only TU, no copied functions.
- **D10**: `REBREW_GOLDDETL`; versioned constants as `prefix_UPPER_SNAKE` macros (`d2_ELEMENT_CAPACITY` 768 DE/1024 EN in `d2_capacity.h`); EN unchanged.
- **D11**: DE server uses `msvc-6.0-sp5-pp` (`rebrew toolchain detect`: 9 PP x87, 0 plain, `aligned`; EN: plain).
- **D12**: Raw EN data VAs in non-matching DE twins may name new `g_<va>` (excl. code VAs, import slots, files where any verdict falls; interior/end VAs use the function's base global, as offsets within `0x4000` above another body literal; single-bit ints stay numeric; bare literals since 2026-11-28; reuses `rebrew-data.toml`). `rebrew source symbolize` replaced `symbolize_{interior,bare}_addresses.py`; `stubs/goldtl/symbol_stubs.c` retired.
- **D13**: Retired onboarding rules (CSVs, `de_{callee_pairs,gap_align,inventory_plan}.py` removed): (a) `EXACT`/`RELOC` twins' callees (ranked with `native`) if callers agree and DE VA is unbound (2,482/2,548 agreed, 0 conflicts); (b) gap rows with Capstone mnemonic similarity >=0.9 (ranked with `gap`/`dup`; look-alike siblings pair only as equal-count clusters in link order, since greedy matching mispaired `ch_RegisterScriptCommands`); (c) DE inventory follows `EXACT`/`RELOC` extents (shrink overlaps, admit missing starts/post-padding code; D4).
- **D14**: DE server: `REBREW_SERVERDE`, `/FI Units/Error/serverde_build.h` in `base_cflags` (`err_DoLog` becomes empty `static __inline`, keeps `sprintf` side effects, leaves 18 callers untouched; `err_DoMessage(path,line,msg)` in `error.h`). Inline: `REBREW_SERVER && !REBREW_SERVERDE` (`ahm_CheckFlag`, `m_alloc`), `!REBREW_SERVERDE` (`m_free_debug` underflow check; `err_DoLog`, after `#undef` in `Error.c`, is discarded by LINK); `err_DoOut` shares one `for` loop. DE lacks `err_DoLog` literals (`"Memory freed more than once"`, `"gm_AddObjekt(): obj == ob_NULL"`, `"not open crashdump"`, `Time:%8lu`/`Module`) but keeps `"gm_AddObjekt(): Parent not found"`.
- **D15**: Client constants not derivable from EN use `#if defined(REBREW_GOLDDETL)` with evidence (`opt_ReleaseOptionBackground` `g_774670` 3 vs 6, `d2_ShowExpelWorkerDialog` text `0x1ddc`); capacities use `d2_ELEMENT_CAPACITY` (`d2_AllocateElement`, `d2_Open`, `vfs_ShutdownResources`).
- **D16** (D16-D19: maci, PR #15; D16 comment 7311839892): name raw EN VAs in DE twins even if EN/Gold drops `EXACT`->`RELOC`, except in servers (raw link must stay identical); none left in non-matching twins (2026-12-01).
- **D17**: Folded DE VAs bind lowest dispatch-index EN def; alias others: `0x4a5b10` (0x12/0x13)->`gm_ApplyWealthPercentCredit` (`RELOC` 248B); `0x4a9a90` (0x42–0x44)->`gm_HandleMsg42PostNews`.
- **D18**: Named EN globals need no DE branch; raw EN VAs get raw DE VAs in the same macro, commented; other diffs stay inline; split files only on evidence (codegen, O10).
- **D19**: Differing server defs merge under edition macros, avoiding `#if` rebind issues: `cm_ExSetGebBesitzer` (`REBREW_SERVER`-guarded logs, `RELOC` 5 targets: 151B clients/DE, 206B EN; `SERVERDE 0x1000e290`).
- **D20**: `server_de_dll` (`REBREW_BUILD_SERVERDE=OFF`): `cmake-sources`, `order-sources --module SERVERDE` (zlib/minizip by lowest VA), PP, D14 `/FI`, `/MT`, native timestamps, `msvc-6.0-sp5-crt` linker, `binary score` (2026-12-02).
- **D21**: 6th target `GildeGold.exe` (`GOLDDE`, `REBREW_GOLDDE`) mirrors `Europa1400Gold.exe` (`/ML`, libs, recipe; `body`/`order`/`review` pairing CSV retired; D18 applies).

## Assumptions

**A1**: Unpacked Steam DE has GOG DE `GildeGold_TL.exe`'s sections (`.text` `52877ae2...`); container differs (whole-file checks need GOG's). **A2**: Equal normalized bodies are one function; `RELOC` proves no operand identities. **A3**: DE predates EN (2004-01); diffs may be code, not just strings.

## Open

- **O1** (maci): DE targets merged to `main`. **O2** (maci): raw EN VAs in shared C (all 6 link pure C) become backing object/extent as ownership is confirmed. **O3** (maci): ~~EN->DE CSVs~~ retired; bindings in `rebrew-functions.toml`. **O4** (user): Lennard approved publishing here 2026-11-28 (no `LICENSE` file; [note](../../README.md#license)). **O5** (maci): ~~DE define~~: D10. **O6**: ~~relinks~~ done 2026-11-28 (EN server identical, clients 0 errors, on `main` and clean upstream; [DX8.1/DDK libs](../directx-inputs.md)). **O7** (maci): 10 EN `RELOC` rows via `_cm_ExProdObjekt` measure `NEAR_MATCHING` on clean upstream (stale; reported only). **O8**: static/variant zlib (`deflateInit2_`, `destroy`, `inflateInit2_`, `inflate`, `inflate_trees_dynamic`, `zcalloc`, `zcfree`) lack `bind-source`'s required external symbol; 2026-11-28: `LIBRARY` rows (client 7, server 6 `EXACT`/`RELOC`; `zcfree` unpaired). **O9**: `DE_ADDRESS_...` macros not ported (need build-time reference).
- **O10** (maci/us): DE server `amt_ValidateAndAssignOffice` (`aemter.c`), `gm_FreeObjectListRecursive` (`spiel.c`) initially matched only plain SP5, siblings PP (Rich header rules out plain TUs, O19); solved 2026-12-03 without TU split (`c2.dll` 13.00.9044 drops calls to empty functions unless an empty `if` remains: `gm_ClearObjektResources` under `REBREW_SERVERDE`).
- **O11**: 294 twinless DE rows (tails, `jmp m_FreeTracked`, thunks, DE-only); 2026-11-28: 33 repaired (27 merge, 3 pad, 2 split, 3 cont); 309 unbound left (252 unpaired 147KB, 34 EN `STUB`, rest zlib/unverified).
- **O12** (maci): DE server diffs (D9/D14) done 2026-12-05: 314/314 `EXACT` (incl. `inflate_blocks`; 65/65 lib, 0 `NO_SOURCE`), all sections match ([below](#german-server-file-identity)); `gm_AllocGebaeude` block fill keeps source-provenance blocker; DE shapes: slot-number indexing, separate error returns, `0x90`-padded extents.
- **O14** (audit): folded bodies done (D17); DE `d2_RunWirtshausTableMenu` (`0x5885a0`/TL `0x5a3820`: no name buf, `ob_KARTENTISCH`, `test ah,2`) `RELOC` 426B.
- **O15**: DE server borrows EN data TUs (`bss_layout/*.c`, `net.c`, `readonly_strings.c`, `spiel_data.c`; `cmake/server.cmake` shortcut; [TODO](../TODO.md)). 58,524 initialized and 49,152 raw `.data` bytes match; 674 verified (668 exact), 6 private CRT match; BSS spans/IAT imports recorded; `gm_CurrentYear` `0x10032470` via 16B BSS align (original declaration unknown).
- **O16** (user): DE Rich Implib 7.10 (`0x5d`: 2179×7, 2067×2) vs EN `0x13/8034`×9: VS2003 PSDK (2026-12-02; `user32.lib`=2067, all named import hints match, [platform-sdk-inputs.md](../platform-sdk-inputs.md)), `cmake/server.cmake` default since 2026-12-03.
- **O17**: DE `LIBCMT` (`native-archive-includes.rsp`, 110 objs; both static `strncnt` fold to `a_map.obj` `0x1001df35` under `/OPT:ICF`) resolved by splitting CRT extraction around `vfs.c`, matching native text order (discarded game code can flip `a_map.obj` #139 vs `a_cmp.obj` #205).
- **O18**: DE `.rdata` in `trees`/`inftrees`/`game_float_constants` reverses PP definition order (from EN `selectany` patch 0003, data-owner TUs; DE matches stock `trees.h`); partial: `layout/server_de.dll/common-data-order.txt` (floats open).
- **O19**: DE server Rich `0x0030/9044`×37, 0 plain VC6, LINK `0x0004/8447`: D11 toolchain (`cl` 12.00.8804, `c1` 12.00.8867, `c2` 13.00.9044), `0x000a/8047` `LIBCMT`; `_inflate_blocks` (`0x10003c00`, 3,140B) `RELOC` `/O2 /Gd /Op` (`/Op` fixes 2 spill-reload swaps; 2026-12-05).

### Discarded-code storage and command packet queue

PP `/O2 /DLL /OPT:REF /INCREMENTAL:NO` control: tentative `int a[145];` drops with uncalled reader; `= {0}` keeps 580B BSS; undefined `extern` fails `LNK2001` even when discarded. The two unmapped 16B broadcast socket addresses may be tentative (compiling client init added 2 imports, 129 vs 127; sender flipped `strncnt` folding; neither reproduced the DLL).

DE client queues (32,768×153B packets, 32,768×10B status, 1,024B staging 1,022B+2B) sit at `0x00a95300`, `0x00f5d320`, `0x00a949c0` above CRT BSS `__adbgmsg` (`0x0071f334`), fitting discarded tentative defs. Compiling transmit (flush 304B, enqueue 288B, staging 80B), 6 delta builders, 3 senders (124B messages), and 210+14B reassembler in client definition order around `cm_CheckCommandGroup` matches client bytes, keeps DE sections identical, raises `.reloc` `VirtualSize` to 60,660B (576B below ref; appending alters CRT folding; EN server with them: 66,816B).

### German server file identity

Final differing bytes (`0x260`–`0x261`): `.reloc` `VirtualSize` (all 4 sections, 6,564B/3,099 relocs matched). LINK 6.00.8447 reserves 12B per COFF `DIR32` fixup across all objects incl. `/OPT:REF`-discarded code; net +48 raised 60,660 to 61,236B: command senders/speed/save-buffer receiver (+16), `sim.c` `gm_ApplyEntityHealthDelta` (8 `gm_CurrentYear` refs, discarded, +19), graveyard decay (+3), market price sender (+8), broadcast sender (`sendto` thunk `0x100011ba`; clients call IAT directly, +2), stock zlib `compress.c.obj` (pools `ZLIB_VERSION` `0x10026034`, +1), network sender 16-bit send offset (-1).

These 17 routines match 2,448 client bytes (masked). Adjacent difficulty defaults (`1.0`, `0.5`; read by the entity-copy sender; between office and alchemy data; unreferenced in both servers) and exact discarded-function set stay inferred. VFS supplies its 42B extension table; EN keeps its `ZLIB_VERSION` binding. Two independent builds reproduced all 266,240B (`b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06`).

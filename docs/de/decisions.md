# German targets: decisions, assumptions and open questions

DE notes on `main`. **Taken** items follow [goal.md](../../goal.md)/[AGENTS.md](../../AGENTS.md)/ledger (reversible); **Open** items need owner approval.

**Objective** (Lennard agreed; maci pending): one faithful C89 tree reproducing EN (`server.dll`, `Europa1400Gold_TL.exe`, `Europa1400Gold.exe`) and DE v2.06 (`GildeGold_TL.exe`, `server_de.dll`, `GildeGold.exe` D21) with original toolchains and nothing taken from reference files at build time. Readable names and types are part of the result. Port names/types/behavior from Lennard's hybrid without extending it.

## Taken

- **D1**: DE targets (`GildeGold_TL.exe`/`GOLDDETL`, `server_de.dll`/`SERVERDE`) share this tree; no source copies (`goal.md`).
- **D2**: Stacked `ADDRESS: GOLDDETL/SERVERDE` anchors above shared defs; locked writers only (`AGENTS.md`).
- **D3**: Lennard Ghidra twin ranking: exact hash > normalized body > link-order alignment (`gap`/`dup`); where it disagreed with native pairs, alignment was wrong (6/8 `RELOC` after rebinding).
- **D4**: `SIZE` from EN twin, not coarser DE inventory (124/232 extents differed; EN size gave `RELOC`).
- **D5**: Raw EN string VAs as `(char *)`/`(void *)` -> literals when unnamed elsewhere (VC6 w/o `/GF` emits identical push).
- **D6**: Raw EN data VAs in non-matching DE twins -> `g_<va>` only when every link compiling the file already defines it & no EN/Gold row is `EXACT` (ledger 2026-11-10/11; 0 new `LNK2001/2019/2005`).
- **D7**: Retire bad DE bindings via `source binding retire` + reason (`AGENTS.md`).
- **D8**: Lint-flagged non-matching DE rows carry a `BLOCKER` naming the measured difference; matching DE asm twins cite EN evidence (W005/W020).
- **D9**: DE-only behavior/constants use `#if` in shared defs or DE-only TU; no copied functions (`goal.md`).
- **D10**: `REBREW_GOLDDETL`; versioned constants as macros (`d2_ELEMENT_CAPACITY` 768 DE/1024 EN in `d2_capacity.h`); EN unchanged (`naming_conventions.md`).
- **D11**: DE server uses `msvc-6.0-sp5-pp` (`rebrew toolchain detect`: 9 PP x87, 0 plain, `aligned`; EN = plain).
- **D12**: Raw EN data VAs in non-matching DE twins may name new `g_<va>` (excl. code VAs, import slots, files where any verdict falls; interior/end VAs within `0x4000` above another body literal become offsets; single-bit ints stay numeric; extended 2026-11-28 to bare literals; reuses `rebrew-data.toml`). Superseded by `rebrew source symbolize --dry-run`; `symbolize_{interior,bare}_addresses.py` & `stubs/goldtl/symbol_stubs.c` retired.
- **D13**: Retired onboarding rules (CSVs & `de_{callee_pairs,gap_align,inventory_plan}.py` removed): (a) callees from `EXACT`/`RELOC` twins' refs if all callers agree and DE VA is unbound (2,482/2,548 agreed, 0 conflicts); (b) gapmnem >=0.9 Capstone similarity (equal-count clusters for look-alike siblings after `ch_RegisterScriptCommands`); (c) DE inventory follows `EXACT`/`RELOC` extents (D4).
- **D14**: DE server: `REBREW_SERVERDE` + `/FI Units/Error/serverde_build.h` (`err_DoLog` -> empty `static __inline`, keeps `sprintf` side effects, leaves 18 callers untouched; `err_DoMessage(path,line,msg)` in `error.h`). Inline `#if`: `ahm_CheckFlag`, `m_alloc`, `m_free_debug`, `err_DoLog` after `#undef` in `Error.c`, shared `for` in `err_DoOut`. DE omits `err_DoLog` literals (`"Memory freed more than once"`, `"gm_AddObjekt(): obj == ob_NULL"`, `"not open crashdump"`, `Time:%8lu`/`Module`) while keeping `"gm_AddObjekt(): Parent not found"`.
- **D15**: Unrelated DE client constants use `#if defined(REBREW_GOLDDETL)` + comment (`opt_ReleaseOptionBackground` `g_774670` 3 vs 6, `d2_ShowExpelWorkerDialog` `0x1ddc`); capacities use `d2_ELEMENT_CAPACITY` (`d2_AllocateElement`, `d2_Open`, `vfs_ShutdownResources`).
- **D16**: Name raw EN VAs in DE twins even if EN/Gold drops `EXACT`->`RELOC` (excl. servers, whose raw link must stay identical); 2026-12-01: 0 left in non-matching DE twins (`source symbolize` supersedes scripts; maci PR #15 comment 7311839892).
- **D17**: Folded DE VAs bind lowest dispatch-index EN def; alias others: `0x4a5b10` (0x12/0x13)->`gm_ApplyWealthPercentCredit` (`RELOC` 248B); `0x4a9a90` (0x42–0x44)->`gm_HandleMsg42PostNews` (maci PR #15).
- **D18**: Named EN globals need no DE branch; raw EN VAs get raw DE VAs in same macro + comment; split files only on codegen evidence (O10; maci PR #15).
- **D19**: Merge differing server defs with edition macros: `cm_ExSetGebBesitzer` (`REBREW_SERVER`-guarded logs, `RELOC` 5 targets: 151B clients/DE, 206B EN; `SERVERDE 0x1000e290`; maci PR #15).
- **D20**: `server_de_dll` (`REBREW_BUILD_SERVERDE=OFF`): `cmake-sources`, `order-sources --module SERVERDE` (zlib/minizip by lowest VA), PP, D14 `/FI`, `/MT`, native timestamps, `msvc-6.0-sp5-crt`, `binary score` (2026-12-02).
- **D21**: 6th target `GildeGold.exe` (`GOLDDE`, `REBREW_GOLDDE`) mirrors `Europa1400Gold.exe` (`/ML`, libs, recipe; pairing CSV retired; D18 applies).

## Assumptions

**A1**: Unpacked Steam DE = GOG DE `GildeGold_TL.exe` sections (`.text` `52877ae2...`); container differs (whole-file needs GOG). **A2**: Equal normalized body = same function; `RELOC` proves no operand identities. **A3**: DE predates EN (2004-01); diffs may be code, not only strings.

## Open

- **O1** (maci): DE targets on `main` -> merged. **O2** (maci): remaining raw EN VAs in shared C (all 6 pure-C linked) -> incremental cleanup. **O3** (maci): ~~EN->DE CSVs~~ -> retired; bindings in `rebrew-functions.toml`. **O4** (user): Lennard publish approval -> done 2026-11-28. **O5** (maci): ~~DE define~~ -> D10 (`REBREW_GOLDDETL`). **O6**: ~~relinks~~ -> done 2026-11-28 (DX8.1 `d3dx8.lib` + 4 XP SP1 DDK archives). **O7** (maci): 10 EN `RELOC` rows via `_cm_ExProdObjekt` measure `NEAR_MATCHING` on clean upstream (stale stored status; reported only). **O8**: static/variant zlib (`deflateInit2_`, `destroy`, `inflateInit2_`, `inflate`, `inflate_trees_dynamic`, `zcalloc`, `zcfree`) -> done 2026-11-28 as `LIBRARY` rows (client 7, server 6 `EXACT`/`RELOC`; `zcfree` unpaired). **O9**: Lennard `DE_ADDRESS_...` macros -> not ported (need build-time ref).
- **O10** (maci/us): DE server `amt_ValidateAndAssignOffice` (`aemter.c`) & `gm_FreeObjectListRecursive` (`spiel.c`) initially matched plain SP5 (DE Rich has 37 PP `0x30/9044`, 0 plain) -> solved 2026-12-03 w/o TU split (`c2.dll` 13.00.9044 drops calls to empty functions unless an empty `if` remains, as in `gm_ClearObjektResources` under `REBREW_SERVERDE`); 314/314 `EXACT`.
- **O11**: 294 twinless DE rows (tails, `jmp m_FreeTracked`, thunks, DE-only) -> 2026-11-28: 33 repaired (27 merge, 3 pad, 2 split, 3 cont); 309 unbound left (252 unpaired 147KB, 34 EN `STUB`, rest zlib/unverified).
- **O12** (maci): DE server diffs (D9/D14) -> done 2026-12-05: 314/314 `EXACT` (incl. `inflate_blocks` `/O2 /Gd /Op`, 65/65 lib, 0 `NO_SOURCE`), all sections + `.reloc` match ([below](#german-server-file-identity)); `gm_AllocGebaeude` keeps asm blocker; common DE shapes: slot indexing, separate error returns, `0x90`-padded extents.
- **O14** (audit): folded DE bodies (`0x4a5b10`, `0x4a9a90`) + DE `d2_RunWirtshausTableMenu` (`0x5885a0`/TL `0x5a3820`: no name buf, `ob_KARTENTISCH`, `test ah,2`) -> done (D17 + `RELOC` 426B).
- **O15**: DE server borrows EN data TUs (`bss_layout/*.c`, `net.c`, `readonly_strings.c`, `spiel_data.c`; `cmake/server.cmake` shortcut; `TODO.md`). 58,524 init B & 49,152B raw `.data` match; 674 verified (668 exact), 6 CRT match; `gm_CurrentYear` `0x10032470` via 16B BSS align (original declaration unknown).
- **O16** (user): DE Rich Implib 7.10 (`0x5d`: 2179×7, 2067×2) vs EN `0x13/8034`×9 -> done 2026-12-02: VS2003 PSDK (`user32.lib`=2067, [platform-sdk-inputs.md](../platform-sdk-inputs.md)), auto-selected.
- **O17**: DE `LIBCMT` (`native-archive-includes.rsp`, 110 objs; both static `strncnt` fold to `a_map.obj` `0x1001df35` under `/OPT:ICF`) -> resolved by splitting CRT extraction around `vfs.c` (discarded game code changes can flip `a_map.obj` #139 vs `a_cmp.obj` #205).
- **O18**: DE `.rdata` in `trees`/`inftrees`/`game_float_constants` reverses PP definition order (caused by EN `selectany` patch 0003 and data-owner TUs; DE matches stock `trees.h`) -> partial: `layout/server_de.dll/common-data-order.txt` (floats open).
- **O19**: DE server Rich `0x0030/9044`×37 + LINK `0x0004/8447` = `msvc-6.0-sp5-pp` (`cl` 12.00.8804, `c1` 12.00.8867, `c2` 13.00.9044), `0x000a/8047` `LIBCMT`; `_inflate_blocks` (`0x10003c00`, 3,140B) `RELOC` `/O2 /Gd /Op` (`/Op` fixes 2 spill-reload swaps) -> 65/65 lib (2026-12-05).

### Discarded-code storage & command packet queue

PP `/O2 /DLL /OPT:REF /INCREMENTAL:NO` control: tentative `int a[145];` drops with uncalled reader; `= {0}` keeps 580B BSS; undefined `extern` fails `LNK2001` even when discarded. Thus the two absent 16B broadcast socket addresses may be tentative defs (DE init trial added 2 imports 129 vs 127; sender flipped `strncnt` folding; neither reproduced the DLL).

Client queues (32,768×153B packets, 32,768×10B status, 1,024B staging 1,022B+2B) sit at DE `0x00a95300`, `0x00f5d320`, `0x00a949c0` above CRT BSS `__adbgmsg` (`0x0071f334`), fitting tentative defs discarded when unused. Compiling transmit (304/288/80B), 6 delta builders + 3 senders (124B), and 210+14B reassembler in client definition order around `cm_CheckCommandGroup` matches client bytes, keeps all 4 DE sections identical, and raises `.reloc` VSize to 60,660B (576B below ref; appending alters CRT folding; EN server with them reaches 66,816B).

### German server file identity

Final 2 differing bytes (`0x260`–`0x261`) were `.reloc` `VirtualSize` (all 4 sections & 6,564B/3,099 relocs matched). LINK 6.00.8447 reserves 12B per COFF `DIR32` fixup across all objects incl. `/OPT:REF`-discarded code; net +48 fixups raised 60,660->61,236B (+576B): command senders/speed/save-buffer (+16), `sim.c` `gm_ApplyEntityHealthDelta` (8 `gm_CurrentYear` refs, discarded, +19), graveyard decay (+3), market price sender (+8), broadcast sender (`sendto` thunk `0x100011ba`, +2), stock zlib `compress.c.obj` (pools `ZLIB_VERSION` `0x10026034`, +1), 16-bit send offset (-1).

These 17 routines match 2,448 client bytes (masked). Adjacent difficulty defaults (`1.0`, `0.5`, between office & alchemy, unreferenced in both servers) and the exact discarded-function set stay inferred. VFS supplies its 42B extension table; EN keeps its `ZLIB_VERSION` binding. Two independent DE builds reproduced all 266,240B (`b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06`).

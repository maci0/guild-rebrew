# German targets: decisions, assumptions and open questions

Working notes for the German targets on `main`. Decisions marked **taken** follow from
[goal.md](../../goal.md), [AGENTS.md](../../AGENTS.md), the provenance ledger or the
agreed objective; each is reversible. **Open** items need an owner's answer.

## Objective (agreed with Lennard, maci not yet asked)

One faithful C89 source tree that reproduces, with the original toolchains and
nothing taken from the reference files at build time:

- English: `server.dll`, `Europa1400Gold_TL.exe`, `Europa1400Gold.exe` (maci's targets)
- German v2.06: `GildeGold_TL.exe` (D3D8) and `server.dll`; `GildeGold.exe` (DirectDraw) since D21

Readable names and types are part of the result. The non-byte-identical hybrid
reconstruction in Lennard's work is not extended; its names, types and
behavioural knowledge are ported into this tree.

## Taken

| # | Decision | Basis |
|---|---|---|
| D1 | German targets live in this tree as `GildeGold_TL.exe` (GOLDDETL) and `server_de.dll` (SERVERDE); no source copies. | goal.md "one source tree", root-config comment "ported to #ifdef or stacked ADDRESS anchors" |
| D2 | A German twin is bound with a stacked `ADDRESS: GOLDDETL/SERVERDE` anchor above the shared definition; rows only through Rebrew's locked writers. | AGENTS.md "Stack one address per target", "Never hand-edit stores" |
| D3 | Twin pairs come from the Ghidra export of Lennard's work, ranked exact body hash > normalized native body > link-order alignment (`gap`/`dup`). | measured: the alignment pairs that disagreed with native pairs were wrong (6/8 RELOC after rebinding) |
| D4 | Row SIZE comes from the English twin, not the coarser German inventory. | inventory extents differ for 124 of 232 sampled twins; the English size reproduced RELOC |
| D5 | Raw English string addresses passed as `(char *)`/`(void *)` become string literals when no other site names the address. | goal.md "faithful C"; VC6 without /GF emits the same relocated push |
| D6 | Raw English data addresses in non-matching German twins become named globals `g_<va>` only when every link that compiles the file already defines the name, and no English/Gold row of that definition is EXACT. | ledger precedent (2026-11-10/11: raw casts to existing `g_<va>` globals); AGENTS.md "zero new LNK2001/2019/2005"; gate "no stored status fell" |
| D7 | Wrong or unsupported German bindings are retired with `source binding retire` and a reason, never deleted silently. | AGENTS.md reviewed source claim changes |
| D8 | Non-matching German rows that lint flags carry a BLOCKER naming the measured difference; matching German twins of documented assembly carry GOLDDETL evidence citing the English evidence. | lint W005/W020 rules; all-target lint must stay clean |
| D9 | German-only behaviour or constants will be expressed in the shared definition (`#if` on a German define) or in a German-only TU, never as a copy of a whole function. | goal.md "no drifting copies"; root-config comment |
| D11 | The German server target uses `msvc-6.0-sp5-pp`: `rebrew toolchain detect original/de/server.dll` finds 9 Processor-Pack x87 compares and 0 plain (the English server is plain), and with that profile the target reports `aligned`. | detect output; gate's code-generator check; goal.md "original toolchains" |
| D12 | Raw English data VAs in non-matching DE twins may name new `g_<va>` globals; GoldTL placeholders come from `rebrew build symbol-stubs --log` (`stubs/goldtl/symbol_stubs.c`). Excluded: code VAs, import slots, files where any EN/Gold/DE verdict falls. Interior/end VAs use the function's base global (within `0x4000` above another body literal -> offset; single-bit values stay numbers). Now handled by `rebrew source symbolize FILE --dry-run` (`docs/tooling-upstream.md`); one-off scripts (`symbolize_interior_addresses.py`, `symbolize_bare_addresses.py`) deleted. | Ledger placeholder precedent; AGENTS.md import ownership; extended 2026-11-28 to bare literals; reused renamed GoldTL data names from `rebrew-data.toml`. |
| D10 | German client defines `REBREW_GOLDDETL`. Version-dependent constants use named macros in small headers (e.g., `d2_ELEMENT_CAPACITY`: 768 DE / 1024 EN in `Develop/Units/d2.v1/d2_capacity.h`); English codegen unchanged. | Existing target defines; `prefix_UPPER_SNAKE` (`naming_conventions.md`). |
| D13 | Pair sources & inventory rule: (a) `map-en-de-callee.csv`: zipped code refs from `EXACT`/`RELOC` DE twins (ranked with `native`, kept only if all callers agree and DE VA unbound); (b) `map-en-de-gapmnem.csv`: gap rows with Capstone mnemonic similarity >= 0.9 (ranked with `gap`/`dup`; look-alike siblings pair only as equal-count clusters in link order); (c) DE inventory follows proven `EXACT`/`RELOC` extents (shrink overlapping rows, admit missing starts/post-padding code). One-off generators (`de_callee_pairs.py`, `de_gap_align.py`, `de_inventory_plan.py`) deleted; CSVs committed under `docs/de/`. | (a) 2,482/2,548 agreed, 0 conflicts; (b) greedy matcher mispaired siblings in `ch_RegisterScriptCommands`, motivating cluster rule; (c) inherited inventory merges neighbors (D4). |
| D14 | German server defines `REBREW_SERVERDE` and force-includes `src/Develop/Units/Error/serverde_build.h` (`/FI` in `base_cflags`), redirecting `LogMessageInternal` to an empty `static __inline` stub (drops log calls/literals while preserving side-effecting `sprintf` args). Other diffs stay inline: `#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)` (`ahm_CheckFlag`, `m_alloc`), `#if !defined(REBREW_SERVERDE)` (`m_FreeTracked` underflow check; `LogMessageInternal` left after `#undef` in `Error.c` for LINK discard), and shared `for` loop (`DispatchLogOutput`). | German `server.dll` lacks `LogMessageInternal` literals (`"Memory freed more than once"`, `"gm_AddObjekt(): obj == ob_NULL"`, `"not open crashdump"`, `Time:%8lu`/`Module`) while keeping `sprintf` formats (`"gm_AddObjekt(): Parent not found"`). `/FI` leaves 18 caller files untouched; `ReportFatalError` stays variadic in `error.h`. |
| D15 | Edition-only DE client constants without EN derivation use `#if defined(REBREW_GOLDDETL)` with evidence comment (`d2_RestoreHudAfterPause` counter `g_774670` 3 vs 6; `d2_ShowExpelWorkerDialog` text id `0x1ddc`); capacities use `d2_ELEMENT_CAPACITY` (`d2_AllocateElement`, `d2_Open`, `vfs_ShutdownResources`). | Mirrors `#ifdef REBREW_GOLD`. |
| D16 | Name raw EN addresses in DE twins even when EN/Gold drops `EXACT` -> `RELOC`; exclude server rows (raw link must stay identical). One-off `--allow-exact` scripts deleted (`rebrew source symbolize` supersedes). As of 2026-12-01: 0 raw EN addresses left in non-matching DE twins. | maci, PR #15 (comment 7311839892) |
| D17 | Folded DE addresses bind to the lowest dispatch-index EN definition; others record aliases in source (resolves O14): `0x4a5b10` (0x12/0x13) -> `gm_ApplyWealthPercentCredit` (`RELOC` 248/248); `0x4a9a90` (0x42/0x43/0x44) -> `gm_HandleMsg42PostNews`. | maci, PR #15 |
| D18 | DE values/addresses mirror EN: named EN globals need no DE branch; raw EN addresses get raw DE addresses in the same macro with evidence comment. Split files only on evidence (e.g., different codegen, O10); keep other diffs as inline branches. | maci, PR #15 |
| D19 | Differing server definitions share one definition with edition macros (avoiding `#if` rebind issues): `cm_ExSetGebBesitzer` merged with `REBREW_SERVER`-guarded logs (`RELOC` on all 5 targets: 151B clients/DE server, 206B EN server; `SERVERDE 0x1000e290` rebound). | maci, PR #15 |
| D20 | German server CMake target `server_de_dll` (`REBREW_BUILD_SERVERDE`, default OFF) builds from shared tree via `rebrew build cmake-sources --target server_de.dll` and `order-sources --module SERVERDE` (zlib/minizip ordered by lowest `SERVERDE` VA), Processor Pack, D14 `/FI`, `/MT`, native timestamps, and `msvc-6.0-sp5-crt` linker; scored with `rebrew binary score`. | user 2026-12-02; `goal.md` |
| D21 | German DirectDraw client `GildeGold.exe` (`GOLDDE`, 6th target) mirrors `Europa1400Gold.exe` (`/ML`, libs, recipe; `REBREW_GOLDDE` for DE diffs). `map-en-de-gold.csv` pairs via `body`/`order`/`review`; D18 applies. | us |

## Assumptions

- A1: The unpacked Steam DE exe stands in for GOG DE `GildeGold_TL.exe`: all sections are
  byte-identical (`.text` SHA-256 `52877ae2...`), only the file container differs. Whole-file
  checks need the GOG file.
- A2: German twins with the same normalized body are the same original function; a RELOC match
  does not prove operand identities (reported separately, as for the English targets).
- A3: The German build is an older code version than the English one (EN exe 2004-01), not only
  a translation. German differences may therefore be code changes, not just strings.

## Open

| # | Question | Owner | Current handling |
|---|---|---|---|
| O1 | Does maci accept German targets and PRs here, or prefer a tracking repo? | maci | merged to `main` |
| O2 | Raw English addresses that are still numbers in C. (a) taken 2026-11-28 as D12 for German twins; the rest of (a) and (b) remain: pointer casts whose `g_<va>` name no link defines yet (about 400 sites): new placeholder globals in `stubs/` or proper data definitions first? (b) interior/end addresses in integer arithmetic, e.g. `(int) p < 0x14d0c20` (= `ch_CharacterSlots` + 0xc00) or `0x7f4ca0 + id * 0x21c`: these need the backing object and its extent (AGENTS.md "An interior address is a view"), but only 62 of 470 GOLDTL data rows record a size. About 250 German misses depend on (a) or (b). | maci | left as written |
| O3 | Tracked home for the EN->DE maps (`db/*` is git-ignored; placed in `docs/de/` for now). | maci | `docs/de/` |
| O4 | Licence/permission to publish inventories, maps and C taken from Lennard's work in this repo (no LICENSE file; see root README license note). | user | done 2026-11-28: Lennard agrees to publishing in guild-rebrew. |
| O5 | ~~Name for the German define~~: taken as D10 (`REBREW_GOLDDETL`). A German server define is not needed yet. | maci (review) | done |
| O6 | ~~Relinks~~: done. Server gate (raw link byte-identical), Gold and GoldTL clients link with 0 errors on `main` and on clean upstream. DirectX inputs: d3dx8.lib from the DirectX 8.1 SDK, the four XP SP1 archives from the Windows XP SP1 DDK (hashes match docs/directx-inputs.md). | done | ledger 2026-11-28 |
| O7 | Ten English RELOC rows bound through `_cm_ExProdObjekt` measure NEAR_MATCHING on clean upstream (stale stored status). | maci | reported only |
| O8 | Static or differently shaped zlib helpers cannot be bound (client 6, server 7: `deflateInit2_`, `destroy`, `inflateInit2_`, `inflate`, `inflate_trees_dynamic`, `zcalloc`, `zcfree`) with `library bind-source` (it needs an external symbol); how does the English target bind them? | us | done 2026-11-28: written as LIBRARY rows with the English identity shape through the locked writer; client 7 and server 6 verify EXACT/RELOC (provenance.md). zcfree has no map pair. |
| O9 | Lennard's work solved several German raw-address cases with hard-coded German addresses (`DE_ADDRESS_...` macros). These are not ported: they would need information from the reference at build time. | us | not ported |
| O10 | German server `amt_ValidateAndAssignOffice` (`aemter.c`) and `gm_FreeObjectListRecursive` (`spiel.c`) initially matched only plain SP5 while sibling rows matched Processor Pack. | maci / us | German Rich header has 37 Processor Pack objects (`0x30/9044`) and 0 plain VC6, ruling out plain-SP5 TUs. 2026-12-03: `gm_FreeObjectListRecursive` resolved without TU split: `c2.dll` 13.00.9044 drops calls to empty functions but preserves them when an empty conditional remains (`gm_ClearObjektResources` retains its condition under `REBREW_SERVERDE`, staying `EXACT` 1B while `gm_RemoveLinkedNodeById` and `gm_FreeObjectListRecursive` hit `RELOC`). `amt_ValidateAndAssignOffice` remained 108/425 (423B) under PP. Note: `rebrew test <va>` without `--toolchain` reads `build/compile_commands.json` (English server `/REBREW_TOOLCHAIN:msvc-6.0-sp5`), producing plain-SP5 results on shared server files (whole-file tests use target profile; rebrew issue draft 06). |
| O12 | German server bodies differing from English need variants (D9, D14). | maci | Function matches complete (2026-12-05): all 314 eligible functions verify `EXACT` (including `inflate_blocks` under `/O2 /Gd /Op`, 65/65 library functions, 0 `NO_SOURCE`); all on-disk sections and final 2 `.reloc` header bytes match ([German server file identity](#german-server-file-identity)). Pre-existing block fill in `gm_AllocGebaeude` retains its source-provenance blocker. Recurring German shapes: slot-number indexing, separate failure returns, inventory extents with `0x90` padding. |
| O11 | 294 German inventory entries without EN twins include function tails/error paths (`rebrew binary repair-extents --merge`), tail-call wrappers (`jmp m_FreeTracked`), import thunks, and some German-only bodies. | us | 2026-11-28: 33 fragments repaired (27 merged, 3 padding, 2 split, 3 continuation). Of 309 remaining unbound game rows: 252 unpaired in maps (147 KB), 34 paired with EN `STUB`s, rest zlib statics (O8) or unverified EN rows. |
| O14 | Folded German handler bodies: `0x4a5b10` (0x12/0x13: `gm_ApplyWealthPercentCredit`/`Debit`) and `0x4a9a90` (0x42/0x43/0x44: `gm_HandleMsg42/43/44PostNews`); plus German `d2_RunWirtshausTableMenu` (`0x5885a0` / TL `0x5a3820`: no name buffer, `ob_KARTENTISCH`, `test ah,2`). | Copilot audit | Done: folded per D17; `d2_RunWirtshausTableMenu` is `RELOC` 426/426 on `main`. |
| O15 | German data owners: link borrows EN data-owner TUs (`bss_head.c`, `bss_head2.c`, `bss_late.c`, `net.c`, `readonly_strings.c`, `spiel_data.c` incl. `game_float_constants.c`/`type_adjustments.c`), totaling 37 objects. | us | Shortcut in `cmake/server.cmake`. All 58,524 initialized bytes and 49,152-byte raw `.data` match; 674 verified records (668 exact placement), 6 private CRT records match, BSS spans/IAT imports recorded. `gm_CurrentYear` at `0x10032470` via 16B BSS alignment (original decl unknown). |
| O16 | German Rich header has Implib 7.10 (`0x5d`, builds 2179 x7, 2067 x2) vs EN VC6 `0x13/8034` x9. | user | Resolved 2026-12-02: VS .NET 2003 Platform SDK (`user32.lib` = 2067; all named import hints match; [platform-sdk-inputs.md](../platform-sdk-inputs.md)). Auto-selected by `cmake/server.cmake` since 2026-12-03. |
| O17 | German `LIBCMT` order & folding: `layout/server_de.dll/native-archive-includes.rsp` anchors all 110 objects; both static `strncnt` copies fold onto `a_map.obj` (`0x1001df35`) under `/OPT:ICF`. | us | Resolved: splitting CRT extraction around `vfs.c` matches native text order and folds `strncnt` to `0x1001df35` (discarded game code changes can flip selection between `a_map.obj` #139 and `a_cmp.obj` #205). |
| O18 | German `.rdata` order inside `trees.c`/`inftrees.c`/`game_float_constants.c` is reverse of PP definition order (caused by EN `selectany` patch 0003 and data-owner TUs; DE matches stock `trees.h` order). | us | Partly done: `layout/server_de.dll/common-data-order.txt` orders named tables/constants (float literal order remains open). |
| O19 | German server Rich header: `0x0030/9044` (37 TUs) + LINK `0x0004/8447` = `msvc-6.0-sp5-pp` (`cl` 12.00.8804, `c1` 12.00.8867, `c2` 13.00.9044); `0x000a/8047` is `LIBCMT`. `_inflate_blocks` (`0x10003c00`, 3,140B) matches `RELOC` under `/O2 /Gd /Op` (resolves 2 spill-reload swaps), reaching 65/65 library matches. | us | Documented 2026-12-05 |

### Storage referenced only by discarded functions

Control (PP compiler `/O2`, `/DLL /OPT:REF /INCREMENTAL:NO`, uncalled reader): tentative `int array[145];` is discarded with its reader (no map entry); zero-initialized `int array[145] = {0};` retains 580B BSS; `extern` without definition fails `LNK2001` even when discarded.

Thus the two 16B broadcast socket addresses (absent from server map) may be tentative definitions. German trials compiling client init added 2 imports (129 vs 127); compiling the sender flipped `strncnt` folding. Neither reproduced the shipped DLL.

### Command packet queue

Clients allocate 32,768 outgoing 153B packets, 32,768 10B status records, and a 1,024B staging buffer (1,022B payload + 2B length). German client VAs (`0x00a95300`, `0x00f5d320`, `0x00a949c0`) sit above CRT BSS `__adbgmsg` (`0x0071f334`), consistent with tentative definitions discarded when unused.

Compiling transmit routines (flush 304B, enqueue 288B, staging 80B), six field-delta builders + three senders (124B messages), and the 210B+14B reassembler in client definition order around `cm_CheckCommandGroup` reproduces client object bytes, keeps all four German section payloads identical, and raises LINK's `.reloc` virtual reservation to 60,660B (576B below reference). Appending them alters CRT folding; including them in EN server raises EN reservation to 66,816B.

### German server file identity

The final 2 differing bytes (`0x260`-`0x261`) were `.reloc` `VirtualSize` (all 4 section payloads and the 6,564B / 3,099-entry relocation directory already matched). LINK 6.00.8447 reserves 12B per x86 COFF `DIR32` fixup across all input objects, including `/OPT:REF`-discarded functions. Adding a net +48 fixups raised the reservation from 60,660 to 61,236B (+576B), matching the header directly:

| Compiled input | Net `DIR32` fixups |
| --- | ---: |
| Command senders, game speed controls, save-buffer receiver | +16 |
| Entity health update in `sim.c` (`gm_ApplyEntityHealthDelta`, 8 refs to `gm_CurrentYear`, discarded) | +19 |
| Graveyard health decay | +3 |
| Market price update sender | +8 |
| Broadcast sender (calls `sendto` thunk `0x100011ba`; clients call IAT directly) | +2 |
| Stock zlib compression API (`compress.c.obj` pools `ZLIB_VERSION` at `0x10026034`) | +1 |
| 16-bit send offset in network sender | -1 |

These 17 routines reproduce 2,448 client bytes (masked operands). The adjacent difficulty defaults (`1.0`, `0.5`, read by entity-copy sender) sit in initialized data between office and alchemy units unreferenced in both servers, so their identity and exact discarded-function set remain inferred. VFS supplies its 42B extension table; English server keeps its existing zlib version binding. Two independent German builds reproduced all 266,240 bytes (`b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06`).

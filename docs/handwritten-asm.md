# Hand-written inline assembly

Functions likely originally written as C with MSVC6 inline `__asm` blocks. Reconstructions retain C frames and mnemonic `__asm` blocks (no `_emit`/raw bytes), with purpose and per-instruction comments plus a compiling `#ifdef NOASM` pure-C fallback (does not byte-match unless noted). Test `NOASM` by adding `#define NOASM` at file top, running `uv run --frozen rebrew test <file> --source-targets --no-promote`, then removing the define.

## How the evidence was gathered

Scanned non-library inventories (`db/`) of `Europa1400Gold_TL.exe`, `Europa1400Gold.exe`, and `GildeGold_TL.exe` with Capstone for `pushaw`/`popaw`/`pushad`/`popad`, `66`-prefixed 16-bit math, manual register saves after `push ebp; mov ebp, esp`, `bswap`, non-pair `xchg`, `loop*`, `jecxz`, non-`rep` string ops, `adc`/`sbb`, `shld`/`shrd`, `cld`/`std`, and `bt`. False positives excluded: `neg ax`/`sbb`/`adc` and isolated 16-bit ops (ordinary compiler short/comparison code); lone `pushad`/`popad`/`loop*`/`daa`/`aaa` in C-matched functions (switch tables/strings). Strong evidence: compiler frame + 7 manual pushes, `ebp` as data register, `bt ecx, 0`, 16-bit ops on 32-bit values.

## dd_UnColword

- GoldTL `0x41bb70`, GoldDETL `0x419810`.
- Native: two `66 60`/`66 61` (`pushaw`/`popaw`) pairs around 16-bit `and ax`/`shr ax` masks for RGB565 (`0x17`) and X1R5G5B5 (`0x18`) inside a compiler prologue.
- Reconstruction: C dispatch on `d3_RenderPixelFormat`; 16-bit branches use block-scoped byte locals + `__asm { pusha ... popa }` (MSVC6 assembles `pusha`/`popa` as `66 60`/`66 61`); 32-bit branches stay C.
- `SIZE_MISMATCH` 144/317 -> `RELOC` 317/317 (both targets). `NOASM`: compiles, non-matching plain C.

## shp_ShowShapeBit16

- GoldTL `0x47a320` (586B; no GoldDETL binding; see Gold RLE blitters below for Gold/GoldDE 772B).
- Native: compiler `ebp`/`ebx`/`esi`/`edi` prologue + 7 manual pushes (`0x47a326`); args read `[ebp+8..0x14]` before `ebp` becomes row skip (`0x47a362`); 16-bit ops on 32-bit values (`sub bp, word ptr [esi+6]`, `add ax, word ptr [esi+0xa]`); `bt ecx, 0` + `rep movsd` (`0x47a422-0x47a436`); three unreachable loops past `0x47a440` (`0x47a445`/`0x47a4a5` blend, `0x47a502` shadow--Gold's mode dispatch removed).
- Reconstruction: single `__asm` block (including dead loops); scratch globals `d2_RleSpriteRowSkip` (`0x100eb60`), `d2_RleSpriteRows` (`0x100eb68`), `shp_HalfPixelMask32` (`0x100f1b0`) avoid inline-asm `ds:[addr]` `3e` prefix.
- `SIZE_MISMATCH` 25/586 -> `RELOC` 586/586. `NOASM`: previous plain C copy loop (no dead loops).

## d2_DrawScaledSprite16

- GoldTL `0x478eb0` (236B; no Gold/GoldDETL binding).
- Native: EBP frame + two row loops (`0x478f02` opaque, `0x478f4c` zero-keyed) reading 8.8 integer via `ch`/`bh`, `shl eax, 1` (`d1 e0`), `cmp ax, 0` (`66 3d 00 00`; C gives `test`), `mul dword ptr [ebp+8]`.
- Reconstruction: C frame/setup + one `__asm` per branch. `SIZE_MISMATCH` 26/236 -> `EXACT` 236/236. `NOASM`: plain C.

## Gold DirectDraw RLE blitters

Both Gold DirectDraw clients retain these assembly blocks. The five routines use `shp_ShowShapeBit16`'s frame with seven manual saves, `ebp` as a working register and one `__asm` block. Added Gold globals include `d2_ClipBottom` (`0x5fed60`), `d2_RleSpriteDataOffset` (`0x5feee0`), `d2_RleClipCurX`/`Y`/`StartX` (`0xf8a108-0xf8a110`), `d2_RleSpriteRowSkip` (`0xf8a114`), `d2_RleSpriteRows` (`0xf8a118`), `d2_DarkenRectWidth` (`0xf8a634`), `shp_FillColor32` (`0xf8a638`), `shp_HalfPixelMask32` (`0xf8a640`), `shp_PaletteLookup16` (`0xf8a644`) and `shp_ColorRemapTable16` (`0x6f0460`). `NOASM` keeps prior compiling C.

The German base v1.01 `gilde.dbg` names these routines in `Units/d2/shapes/`.
The verified base entries are `0x180` below the catalog code labels.
The run lengths count consecutive matching instructions with branch targets
and absolute image addresses masked. Each run was checked against both Gold
DirectDraw reference images.

| Base assembly file | Function | Validated base entry | Longest run |
| --- | --- | --- | ---: |
| `shapes_bit8.asm` | `shp_ShowShapeBit8` | `0x005F26B4` | 70 |
| `shapes_bit16_clipped.asm` | `shp_ShowShapeBit16Clipped` | `0x005F27A0` | 292 |
| `shapes_bit8onbit16.asm` | `shp_ShowShapeBit8OnBit16` | `0x005F2B64` | 180 |
| `shapes_bit16.asm` | `shp_ShowShapeBit16` | `0x005F2D90` | 199 |
| `shadebox.asm` | `shp_ShadeBoxAsm` | `0x005F307C` | 35 |

Gold definitions use these spellings in `Units/d2.v1/shp_blit.c`. The archive
establishes the base assembly paths. Gold object boundaries need their own evidence.

Gold T&L `shp_ShowShapeBit16` retains a 107-instruction run from the base 16-bit
routine. Its three short shape entry points have separate implementations.

| Function | Gold VA | Native evidence | Before | After |
|---|---|---|---|---|
| `shp_ShowShapeBit16` | `0x47cef0` | hand pushes (`0x47cef6`), mode dispatch on header+0xd (copy/blend/shadow/remap/fill), `bt`, 16-bit `and bp` | `SIZE_MISMATCH` 17/788 | `RELOC` 772/772 |
| `shp_ShowShapeBit16Clipped` | `0x47d200` | above + per-pixel ClipLeft/ClipRight column counter | `SIZE_MISMATCH` 52/1037 | `RELOC` 994/994 |
| `shp_ShowShapeBit8` | `0x47d5f0` | hand pushes, `rep movsw` 8-bit pairs, 16-bit add of 32-bit row offset | `SIZE_MISMATCH` 25/284 | `RELOC` 258/258 |
| `shp_ShowShapeBit8OnBit16` | `0x47d700` | hand pushes, `mov bx, [ebx+edx*2]` palette lookup, shadow loop | `SIZE_MISMATCH` 32/594 | `RELOC` 585/585 |
| `shp_ShadeBoxAsm` | `0x47d950` | hand pushes, width from `edx` (`0x47d95d`), reads unloaded `esi` | `SIZE_MISMATCH` 6/121 | `RELOC` 121/121 |

`shp_ShowShapeBit16Clipped` (`0x47d302`/`0a`/`1a`/`22`/`2a`) and `shp_ShowShapeBit8OnBit16` (3 sites after `cmp al, 0..2`) emit 6-byte `0f 84 00000000` jumps to next instruction (removed mode code). Since MSVC shrinks `jz LABEL` to 2 bytes and ignores `near` (C4403), sources use `JZ_NEXT_LONG` (`jz $+6` in MSVC, `nop` under clang/clang-tidy where `$` is unsupported).

## Block-fill and block-copy prelude

- 395 blocks across 55 files (`and ecx, 3 ` in `src/`), all targets; `rebrew-functions.toml` blockers cite archived `codegen-walls` §6b (138 entries).
- Native: `mov edi, p; mov ebx, n; xor eax, eax; lea ecx, [edi+edi*2]; and ecx, 3; sub ebx, ecx; jle L; rep stosb; mov ecx, ebx; and ebx, 3; shr ecx, 2; rep stosd; L: add ecx, ebx; rep stosb` (copy: `esi` + `movs`). Stack-homed operands + callee-saved `ebx` scratch match two-variable `__asm` (`d2_ShowHistoryScrollDialog` Gold `0x4b36dd-0x4b3741`); no `memset`/`memcpy` matches (probes listed above `m_pool_alloc` in `m_alloc.c`). Three sites (`d3_InflateObject`, `ts_LoadBMP` x2) replicate fill byte via `mov ah, al; shl eax, 16`.
- Unchanged bytes; standardized comments across copies. `NOASM`: positive-count byte loop (native negative counts run huge `rep stosb`; `NOASM` no-ops).

Both DirectDraw editions use the prelude in 11 `d3_d3d.c` routines for format enumeration, renderer setup, and texture preparation. All 24 blocks per edition retain their byte, dword, and tail operations.

The four clients use the same prelude in texture allocation, cloning, bitmap loading, and floor reading. T&L floor rebuilds use three aligned copies per edition. English T&L also uses the prelude to clear the texture bank and to copy state in `HandleKeys`. Both DirectDraw clients use a fill in `fltx_CacheInvalidate`.

The German T&L link discards the bitmap writer callers, so its bitmap fill helper uses the C loop. The other clients retain their reviewed fill sequence.

DirectDraw history parsing and context selection use the same fill and copy prelude. Each native `hst_ParseDate` has eight blocks, including two inlined fills and three inlined copies from its local helpers.

DirectDraw event, disaster, scene, and sound handlers also retain this prelude. The disaster handlers use it to copy records, while the reviewed event and scene handlers use it to clear temporary storage.

Native scene-context, AI planning, and dialog routines contain 214 verified fill and copy sequences across 27 client bindings. Each DirectDraw `am_Open1` contains 60 sequences, as does the English T&L build.

Object collection, particle emitter creation, and the T&L graphics device setup retain the alignment prelude. Each DirectDraw edition also uses it for 11, nine, and five zero fills in tutorial chapters one, two, and four.

## d3_FloatToInt

- 64 sites in 12 Gold functions, 20 in 3 GoldTL functions (e.g., `d3fl_Draw` Gold `0x4439e0` x30, `d3fl_CalcLight` GoldTL `0x43ef20` x13, `AdvanceRandomLight` Gold `0x451f00` x7).
- Native: `fld value; mov edx, out; fistp dword ptr [edx]` (stack-homed; same functions call `_ftol` elsewhere, ruling out cast/`/QIfist`; rounds to nearest).
- Inline helper in `src/Develop/Units/d3/d3_float_to_int.h` (34 call sites across 5 files: `d3_light.c` x20, `d3_floor.c` x6, `d3_engine.c` x6, `d3_floor_chunk.h` x1, `d3_scan.c` x1; plus 1 inline `fistp` in `d3_floor.c:4232`). `NOASM`: half-to-even via `floor`.

## Fixed-point helpers of the software rasterizer

- `d3_SetupLeftEdgeStep`, `d3_SetupRightEdgeStep`, `d3_SetupShadowLeftEdgeStep`, `d3_RasterizeHeightRows` (Gold `0x459d70-0x45a2c7`, `0x45a660`).
- Native: stack-homed `imul edx; shrd eax, edx, n` and `sar edx, 16; shl eax, 16; idiv ebx` (MSVC `__int64` emits `__allmul`/`__alldiv`/`__allshr`); `d3_RasterizeHeightRows` also uses `clc`/`ror 16`/`adc`. T&L uses unparenthesized macro `(x1 - x0 * slope) >> 14` (GoldTL `0x456441-0x45645b`).
- Reconstruction: `imul14`/`imul16`/`idiv16` in `src/Develop/Units/d3/d3_fixed_math.h` (inferred tutorial names) and `d3_FillHeightSpan`; edge functions match all editions from one source.

## d3_FillFlatTriangleRows

- Gold `0x45a730`, GoldDE `0x45a740` (absent in T&L).
- Native: stack-homed pixel ptr -> `edi`, reloads `d3_RasterRowWidth` -> `ecx` and `d3_ShadowRasterColor` -> `eax`; 8-bit `rep stosb` (`0x45a790`), 16-bit lone `rep stosw` (`0x45a826`; C loops emit `rep stosd` + tail).
- One `__asm` per branch; 61.5 graded -> `RELOC` 318/318 both targets. `NOASM`: plain C loops.

## dd_Init

GOLD/GOLDDE `0x41d2e0` check CPUID fn 1 MMX bit via `pushfd`/`popfd`/`cpuid` (no C spelling in MSVC6), returning 0 without MMX. Inline helper `dd_HasMmx` (`NOASM` returns 1).

## d2_ShowHistoryScrollDialog

Gold `0x4b36d0`, GoldTL `0x4b3810`, GoldDETL `0x4a1b30`: two top-of-body block-fill preludes. `RELOC` before/after; `NOASM` byte loops.

## SortPolys

Gold/GoldDE `0x43b300`: `lea ebx,[0xfc29c0]` (`0x43b381`), `inc`/`dec dword ptr [ebx]`, and 4 block-fill preludes (`0x43b33a`/`3f0`/`4b3`/`569`). 4 passes; 40% -> `RELOC`; `NOASM` C loops.

## fltx_MMXCreateTile

Gold/GoldDE `0x43ed70`: 35 MMX instructions (no `emms`), `push ebp` inside `ebp` frame (`ebp` = weight ptr/column counter). Single block with `align 16` before both loops; 18% -> `RELOC`; `NOASM` prior C.

`fltx_CreateTexture` clears MMX state through the compiler intrinsic. Both MSVC and Clang emit `EMMS`.

## DrawPolys_D3D

Gold/GoldDE `0x43a7d0`: 6 plain vertex copies (`0x43aa6b`...) and 3 clipped (`0x43ae05`/`aebf`/`af2b`, overlapping `fdiv` with integer moves) + fan-vertex block copy (`0x43ae78`). Inline `d3_EmitVertex` + macro `D3_EMIT_CLIPPED_VERTEX` (shares caller `vertex` stack slot); 60% -> `RELOC`.

The clipped-vertex copy preserves 11 instructions from German base v1.01
(`0x005A55F9`) in both Gold DirectDraw clients (`0x0043AE81`), including
LEA scaling, the masked byte count and three REP MOVS operations. The base
debug catalog supplies the function name.

## int 3 checks

34 blocks across 9 files (e.g., `ai_meister.c`, `debug_dump.c`, `ch_AssertValidCharacterSlot`, `ch_ValidateQueueSlotPointers`, `evt_AllocVar`): lone `cc` -> commented `__asm { int 3 }` (no MSVC6 intrinsic). `NOASM`: block-scoped `DebugBreak()`.

Gold T&L `main_ReturnFromDebugBreak` executes `INT3` then `RET` at `0x00525e80`. Both DirectDraw editions use reachable `INT3` guards in `he_OpenForm`, `he_CloseForm`, and `ai_MeisterTradeFernEinkauf`. With MSVC 6.0 SP5 Processor Pack `/O2 /Gd /Oi`, `__debugbreak()` emits an external jump and `DebugBreak()` emits an import jump. Inline assembly emits the native breakpoint instruction.

Both DirectDraw editions also trigger `INT3` when `ls_SaveFiguresAndAnimQueue` encounters an invalid figure pointer and when `he_TransportStadtStadt` fails to find the transporter in transit. The latter retries the lookup if execution resumes.

## ls_AssignSavegameSlot (plain C, checked)

Gold `0x5d3b50`, GoldDE `0x5d3a00`, GoldTL `0x5e0090`, GoldDETL `0x5c15f0`: ordinary compiler code, no asm evidence. Now matched in plain C across all 4 client targets (`EXACT` 161B GoldTL, `RELOC` 161B Gold/GoldDE/GoldDETL). No asm added.

# Hand-written inline assembly

Functions likely C + MSVC6 inline `__asm`. Keep C frames, mnemonic `__asm` (no `_emit`), purpose/line comments, and compiling `#ifdef NOASM` pure-C fallback (test via temporary `#define NOASM` + `uv run --frozen rebrew test <file> --source-targets --no-promote`).

**Scan method**: Capstone scan of `db/` non-lib inventories (`Europa1400Gold_TL.exe`, `Europa1400Gold.exe`, `GildeGold_TL.exe`) for `pusha*/popa*`, `66` 16-bit math, manual saves post-`push ebp; mov ebp,esp`, `bswap`, non-pair `xchg`, `loop*`, `jecxz`, non-`rep` string ops, `adc`/`sbb`, `shld`/`shrd`, `cld`/`std`, `bt`. Excluded: `neg ax`/`sbb`/`adc`, isolated 16-bit ops, lone `pushad`/`popad`/`loop*`/`daa`/`aaa` in switch/string data. Strong signals: C frame + 7 pushes, `ebp` as data reg, `bt ecx,0`, 16-bit ops on 32-bit values.

## Functions

- **`dd_UnColword`** (GoldTL `0x41bb70`, GoldDETL `0x419810`): two `66 60`/`66 61` (`pushaw`/`popaw`) pairs around RGB565 (`0x17`)/X1R5G5B5 (`0x18`) masks. C `d3_RenderPixelFormat` dispatch + `__asm { pusha ... popa }` (`NOASM`: C). 144/317 -> `RELOC` 317/317 both.
- **`shp_ShowShapeBit16`** (GoldTL `0x47a320`, 586B; Gold 772B below): C prologue + 7 pushes (`0x47a326`), args `[ebp+8..0x14]` before `ebp` = row skip (`0x47a362`), 16-bit ops (`sub bp,[esi+6]`, `add ax,[esi+0xa]`), `bt ecx,0` + `rep movsd` (`0x47a422`–`0x47a436`), 3 dead loops past `0x47a440` (`0x47a445`/`0x47a4a5` blend, `0x47a502` shadow). Single `__asm`; `d2_RleSpriteRowSkip`(`0x100eb60`), `d2_RleSpriteRows`(`0x100eb68`), `shp_HalfPixelMask32`(`0x100f1b0`) avoid `3e` prefix. 25/586 -> `RELOC` 586/586 (`NOASM`: copy loop).
- **`d2_DrawScaledSprite16`** (GoldTL `0x478eb0`, 236B): opaque (`0x478f02`) & zero-keyed (`0x478f4c`) loops, `ch`/`bh` 8.8 int, `shl eax,1` (`d1 e0`), `cmp ax,0` (`66 3d 00 00`), `mul [ebp+8]`. 1 `__asm`/branch: 26/236 -> `EXACT` 236/236 (`NOASM`: C).
- **`d3_FloatToInt`**: 64 sites/12 Gold (`d3fl_Draw` `0x4439e0` ×30, `AdvanceRandomLight` `0x451f00` ×7), 20/3 GoldTL (`d3fl_CalcLight` `0x43ef20` ×13). `fld; mov edx,out; fistp [edx]` (round-to-nearest; coexists with `_ftol`, ruling out `/QIfist`). `Units/d3/d3_float_to_int.h` (34 calls: `d3_light.c` ×20, `d3_floor.c` ×6, `d3_engine.c` ×6, `d3_floor_chunk.h` ×1, `d3_scan.c` ×1; +1 `fistp` `d3_floor.c:4232`); `NOASM`: `floor`.
- **Software rasterizer fixed-point** (`d3_Setup{Left,Right,ShadowLeft}EdgeStep`, `d3_RasterizeHeightRows`; Gold `0x459d70`–`0x45a2c7`, `0x45a660`): `imul edx; shrd eax,edx,n`, `sar edx,16; shl eax,16; idiv ebx` (`__int64` emits `__all*`), plus `clc`/`ror 16`/`adc`. T&L: `(x1 - x0 * slope) >> 14` (`0x456441`–`0x45645b`). `imul14`/`imul16`/`idiv16` in `Units/d3/d3_fixed_math.h` + `d3_FillHeightSpan`.
- **`d3_FillFlatTriangleRows`** (Gold `0x45a730`, GoldDE `0x45a740`): `d3_RasterRowWidth`->`ecx`, `d3_ShadowRasterColor`->`eax`, 8-bit `rep stosb` (`0x45a790`), 16-bit lone `rep stosw` (`0x45a826`). 61.5 -> `RELOC` 318/318 (`NOASM`: C).
- **`dd_Init`** (GOLD/GOLDDE `0x41d2e0`): `pushfd`/`popfd`/`cpuid` fn 1 MMX bit -> `dd_HasMmx` (`NOASM`: 1).
- **`d2_ShowHistoryScrollDialog`** (Gold `0x4b36d0`, GoldTL `0x4b3810`, GoldDETL `0x4a1b30`): 2 top block-fills (`RELOC`; `NOASM`: loops).
- **`SortPolys`** (Gold/GoldDE `0x43b300`): `lea ebx,[0xfc29c0]` (`0x43b381`), `inc`/`dec [ebx]`, 4 block-fills (`0x43b33a`/`3f0`/`4b3`/`569`), 4 passes; 40% -> `RELOC` (`NOASM`: C).
- **`fltx_MMXCreateTile`** (Gold/GoldDE `0x43ed70`): 35 MMX ops (no `emms`), `push ebp` (`ebp` = weight ptr/col), `align 16` ×2; 18% -> `RELOC` (`NOASM`: C). `fltx_CreateTexture` emits `EMMS` via intrinsic.
- **`DrawPolys_D3D`** (Gold/GoldDE `0x43a7d0`): 6 plain (`0x43aa6b`..) + 3 clipped (`0x43ae05`/`aebf`/`af2b`, overlapping `fdiv`) + fan copy (`0x43ae78`; keeps 11 base v1.01 insns `0x005A55F9` at `0x0043AE81`). `d3_EmitVertex` + `D3_EMIT_CLIPPED_VERTEX`: 60% -> `RELOC`.
- **`ls_AssignSavegameSlot`** (Gold `0x5d3b50`, GoldDE `0x5d3a00`, GoldTL `0x5e0090`, GoldDETL `0x5c15f0`): plain C (`EXACT` 161B GoldTL, `RELOC` others); no asm.

## Gold DirectDraw RLE blitters

Both Gold DD clients in `Units/d2.v1/shp_blit.c` (same frame + 7 saves + `ebp` working reg + 1 `__asm`; `NOASM` = C). Globals: `d2_ClipBottom`(`0x5fed60`), `d2_RleSpriteDataOffset`(`0x5feee0`), `d2_RleClipCur{X,Y}`/`StartX`(`0xf8a108`–`0xf8a110`), `d2_RleSpriteRowSkip`(`0xf8a114`), `d2_RleSpriteRows`(`0xf8a118`), `d2_DarkenRectWidth`(`0xf8a634`), `shp_FillColor32`(`0xf8a638`), `shp_HalfPixelMask32`(`0xf8a640`), `shp_PaletteLookup16`(`0xf8a644`), `shp_ColorRemapTable16`(`0x6f0460`).

Base v1.01 `gilde.dbg` names `Units/d2/shapes/*.asm` (entries `0x180` below catalog; run = consecutive masked matching insns vs both Gold DD; GoldTL `shp_ShowShapeBit16` keeps 107-insn run):

| Base `.asm` (entry, run) | Function (Gold VA) | Evidence | Before -> After |
|---|---|---|---|
| `shapes_bit16.asm` (`0x005F2D90`, 199) | `shp_ShowShapeBit16` (`0x47cef0`) | 7 pushes (`0x47cef6`), `hdr+0xd` modes, `bt`, 16-bit `and bp` | 17/788 -> `RELOC` 772 |
| `shapes_bit16_clipped.asm` (`0x005F27A0`, 292) | `shp_ShowShapeBit16Clipped` (`0x47d200`) | Above + ClipLeft/Right col counter | 52/1037 -> `RELOC` 994 |
| `shapes_bit8.asm` (`0x005F26B4`, 70) | `shp_ShowShapeBit8` (`0x47d5f0`) | 7 pushes, `rep movsw` 8-bit pairs, 16-bit row-off add | 25/284 -> `RELOC` 258 |
| `shapes_bit8onbit16.asm` (`0x005F2B64`, 180) | `shp_ShowShapeBit8OnBit16` (`0x47d700`) | 7 pushes, `mov bx,[ebx+edx*2]` palette, shadow loop | 32/594 -> `RELOC` 585 |
| `shadebox.asm` (`0x005F307C`, 35) | `shp_ShadeBoxAsm` (`0x47d950`) | 7 pushes, width `edx` (`0x47d95d`), unloaded `esi` | 6/121 -> `RELOC` 121 |

`shp_ShowShapeBit16Clipped` (`0x47d302`/`0a`/`1a`/`22`/`2a`) & `shp_ShowShapeBit8OnBit16` (3 sites post-`cmp al,0..2`) emit 6B `0f 84 00000000` -> `JZ_NEXT_LONG` (`jz $+6` MSVC, `nop` clang; MSVC shrinks `jz LABEL` & ignores `near` C4403).

## Block-fill/copy prelude & `int 3` checks

- **Block-fill/copy**: 395 blocks/55 files (`and ecx, 3 ` in `src/`; 138 blockers cite `codegen-walls` §6b): `mov edi,p; mov ebx,n; xor eax,eax; lea ecx,[edi+edi*2]; and ecx,3; sub ebx,ecx; jle L; rep stosb; mov ecx,ebx; and ebx,3; shr ecx,2; rep stosd; L: add ecx,ebx; rep stosb` (copy: `esi`+`movs`; `d3_InflateObject` & `ts_LoadBMP` ×2 add `mov ah,al; shl eax,16`; 2-var `__asm` e.g. `d2_ShowHistoryScrollDialog` Gold `0x4b36dd`–`0x4b3741`; probes above `m_pool_alloc` rule out `memset`/`memcpy`; `NOASM` = positive-count loop). Verified: DD `d3_d3d.c` (24/edition, 11 fns), `fltx_CacheInvalidate`, T&L floor rebuilds (3/edition), EN T&L texture-bank clear & `HandleKeys`, texture/bitmap/floor ops (GOLDDETL discards bitmap writers -> C), DD history (`hst_ParseDate` 8 blocks: 2 fills + 3 copies)/events/disasters/scenes/sound, 214 blocks across 27 scene/AI/dialog bindings (`am_Open1` 60 in DD & EN T&L), object collection, emitters, T&L device setup, DD tutorial ch 1/2/4 (11/9/5 fills).
- **`int 3`**: 34 blocks/9 files (`ai_meister.c`, `debug_dump.c`, `ch_AssertValidCharacterSlot`, `ch_ValidateQueueSlotPointers`, `evt_AllocVar`): lone `cc` -> `__asm { int 3 }` (MSVC6 `/O2 /Gd /Oi` turns `__debugbreak()`/`DebugBreak()` into jumps; `NOASM`: `DebugBreak()`). Also GOLDTL `main_ReturnFromDebugBreak` (`0x00525e80`: `INT3; RET`) and DD `he_OpenForm`, `he_CloseForm`, `ai_MeisterTradeFernEinkauf`, `ls_SaveFiguresAndAnimQueue`, `he_TransportStadtStadt` (retries on resume).

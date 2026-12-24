# Hand-written inline assembly

These functions were most likely C with hand-written MSVC 6 inline `__asm`
blocks. Each reconstruction keeps the C function and its compiler frame and
writes the hand-written part as an `__asm` block of mnemonics. No block uses
`_emit` or raw bytes. Every block has a purpose comment and per-instruction
comments. A pure C version of the same behaviour sits under `#ifdef NOASM`
inside the same function body; it compiles but does not match unless noted.

To check a NOASM body, add `#define NOASM` at the top of the file, run
`uv run --frozen rebrew test <file> --source-targets --no-promote`, then
remove the define.

## How the evidence was gathered

All three clients (Europa1400Gold_TL.exe, Europa1400Gold.exe,
GildeGold_TL.exe) were scanned function by function with capstone over the
inventories in `db/` for pushaw/popaw/pushad/popad, `66`-prefixed 16-bit
arithmetic, hand register saves after a `push ebp; mov ebp, esp` frame,
bswap, non-register-pair xchg, loop/loope/loopne, jecxz, lods/stos/movs
outside `rep`, adc/sbb, shld/shrd, cld/std and bt. Library code was
excluded. Most hits are compiler output or data decoded as code:

- `neg ax`, `sbb` and `adc` come from ordinary short and comparison C.
- Single `pushad`, `popad`, `loop*`, `daa` or `aaa` hits inside functions
  that already reach RELOC from C are switch tables or strings decoded as
  code.
- Isolated 16-bit `add`, `sub`, `xor` and `inc` in large dialog and
  simulation functions sit in compiler code (short locals). Not asm.

The strong evidence is the blitter family below: a compiler frame followed
by seven hand register pushes, ebp used as a data register, `bt ecx, 0`,
and 16-bit math on 32-bit values.

## gfx_UnpackPixelRgb

- GoldTL 0x41bb70, GoldDETL 0x419810.
- Native: two `66 60` pushaw / `66 61` popaw pairs around 16-bit
  `and ax`/`shr ax` channel masks for RGB565 (format 0x17) and X1R5G5B5
  (0x18), with the channel bytes written through per-branch stack slots
  inside a normal compiler prologue.
- Reconstruction: C dispatch on `d3_RenderPixelFormat`; each 16-bit branch
  has block-scoped byte locals and one `__asm { pusha ... popa }` block.
  MSVC 6 inline `pusha`/`popa` assemble as the 16-bit `66 60`/`66 61`
  (there is no `pushaw` mnemonic). The 32-bit formats stay C.
- Status: SIZE_MISMATCH 144/317 (plain C) to RELOC 317/317 on both targets.
- NOASM: compiles; plain C, does not match.

## d2_BlitRleSprite

- GoldTL 0x47a320 (586 bytes). No Gold or GoldDETL binding.
- Native: `push ebp; mov ebp, esp; push ebx; push esi; push edi` (compiler)
  then `push edi, esi, eax, ebx, edx, ecx, ebp` by hand at 0x47a326; the
  arguments are loaded from `[ebp+8..0x14]` before ebp becomes the row skip
  register (0x47a362); `sub bp, word ptr [esi+6]` and `add ax, word ptr
  [esi+0xa]` are 16-bit adds of 32-bit values; `bt ecx, 0` and `rep movsd`
  copy each span (0x47a422-0x47a436). Three loops after the `jmp` at
  0x47a440 (0x47a445 and 0x47a4a5 blend, 0x47a502 shadow) are unreachable:
  this is the Gold d2_BlitRleSprite with its mode dispatch removed.
- Reconstruction: one `__asm` block for the whole body, dead loops
  included. The scratch words became the named globals
  `d2_RleSpriteRowSkip` (0x100eb60), `d2_RleSpriteRows` (0x100eb68) and
  `shp_HalfPixelMask32` (0x100f1b0) because inline asm `ds:[addr]` adds a
  `3e` segment prefix the native code lacks.
- Status: SIZE_MISMATCH 25/586 (plain C) to RELOC 586/586.
- NOASM: compiles; the previous plain C copy loop, without the dead loops.

## d2_DrawScaledSprite16

- GoldTL 0x478eb0 (236 bytes). No Gold or GoldDETL binding.
- Native: an EBP compiler frame computes the source, destination and step
  slots, then two row loops (0x478f02 opaque, 0x478f4c zero-keyed) read the
  8.8 integer part through `ch`/`bh` (`mov al, ch`, `cmp ch, byte ptr
  [ebp+0x13]`), scale by `shl eax, 1` (`d1 e0`), test the pixel with
  `cmp ax, 0` (`66 3d 00 00`; C gives `test`) and step rows with
  `mul dword ptr [ebp+8]`.
- Reconstruction: C frame and setup, one `__asm` block per branch.
- Status: SIZE_MISMATCH 26/236 (plain C) to EXACT 236/236.
- NOASM: compiles; plain C, does not match.

## Gold RLE blitters

All five sit in Europa1400Gold.exe only and share the d2_BlitRleSprite
frame: compiler prologue, seven hand pushes, arguments read from the frame,
ebp as a register, hand pops, compiler epilogue. Each is one `__asm` block
holding the whole body. Gold data names added for them: `d2_ClipBottom`
(0x5fed60), `d2_RleSpriteDataOffset` (0x5feee0), `d2_RleClipCurX`,
`d2_RleClipY`, `d2_RleClipStartX` (0xf8a108-0xf8a110),
`d2_RleSpriteRowSkip` (0xf8a114), `d2_RleSpriteRows` (0xf8a118),
`d2_DarkenRectWidth` (0xf8a634), `shp_FillColor32` (0xf8a638),
`shp_HalfPixelMask32` (0xf8a640), `shp_PaletteLookup16` (0xf8a644) and
`shp_ColorRemapTable16` (0x6f0460). NOASM bodies are the previous C; all
compile.

| Function | Gold VA | Native evidence | Before | After |
|---|---|---|---|---|
| d2_BlitRleSprite | 0x47cef0 | hand pushes at 0x47cef6, mode dispatch on header byte 0xd (copy, blend, shadow, remap, fill), bt, 16-bit `and bp` | SIZE_MISMATCH 17/788 | RELOC 772/772 |
| d2_BlitRleShape16Clipped | 0x47d200 | as above plus per-pixel ClipLeft/ClipRight column counter | SIZE_MISMATCH 52/1037 | RELOC 994/994 |
| d2_BlitRleShape8 | 0x47d5f0 | hand pushes, `rep movsw` of 8-bit pairs, 16-bit add of the 32-bit row table offset | SIZE_MISMATCH 25/284 | RELOC 258/258 |
| d2_BlitRleShapePal16 | 0x47d700 | hand pushes, palette lookup `mov bx, [ebx+edx*2]`, shadow loop | SIZE_MISMATCH 32/594 | RELOC 585/585 |
| d2_DarkenRect16 | 0x47d950 | hand pushes, width taken from edx at entry (0x47d95d), reads through an esi it never loads | SIZE_MISMATCH 6/121 | RELOC 121/121 |

d2_BlitRleShape16Clipped (0x47d302, 0x47d30a, 0x47d31a, 0x47d322, 0x47d32a)
and d2_BlitRleShapePal16 (three sites after `cmp al, 0..2`) dispatch through
6-byte `0f 84 00000000` jumps to the next instruction: the mode code they once
reached was removed. The inline assembler shrinks every `jz LABEL` to the
2-byte form, and `near` is ignored (warning C4403). `jz $+6` is kept as a
fixed instruction and assembles to the 6-byte form, which the sources
spell through a `JZ_NEXT_LONG` macro (a `nop` under clang, whose inline
assembler parser, used by clang-tidy, has no `$`).

## Block-fill and block-copy prelude

- 410 blocks in 156 files (`and ecx, 3 ` in `src/`) across all client targets
  and the servers; the
  per-function rows are in `rebrew-functions.toml` with the shared blocker
  text pointing at section 6b of the archived codegen-walls notes.
- Native: `mov edi, p; mov ebx, n; xor eax, eax; lea ecx, [edi+edi*2];
  and ecx, 3; sub ebx, ecx; jle L; rep stosb; mov ecx, ebx; and ebx, 3;
  shr ecx, 2; rep stosd; L: add ecx, ebx; rep stosb` (copy: esi source,
  `movs`). Both operands are homed to stack slots and reloaded into edi and
  ebx, and callee-saved ebx is the scratch register, as an `__asm` block
  naming two C variables produces (d2_ShowHistoryScrollDialog, Gold
  0x4b36dd-0x4b3741, shows two fills with `[ebp-8]`/`[ebp-4]` homing). No
  memset or memcpy spelling reproduces it (the probe list is in the
  comment above `m_PoolAlloc` in `src/Develop/Units/m_alloc/m_alloc.c`).
  Three blocks (d3_InflateObject, d3_LoadOrReuseTexture twice) fill with a
  byte value replicated into eax by `mov ah, al; shl eax, 16`.
- Reconstruction: unchanged instructions; each block now has the same
  purpose comment and the same per-instruction comments in every copy.
- Status: unchanged (the bytes are identical).
- NOASM: a byte loop with the same result for positive counts. The native
  code with a negative count runs `rep stosb` with a huge count; NOASM does
  nothing.

## d3_FloatToInt

- 64 places in 12 Gold functions and 20 in 3 GoldTL functions of the renderer,
  among them d3_RenderFloor (Gold 0x4439e0, 30), d3_UpdateFloorLighting (GoldTL
  0x43ef20, 13) and d3_ApplyLightFlicker (Gold 0x451f00, 7).
- Native: `fld value; mov edx, out; fistp dword ptr [edx]`, with both operands
  homed to stack slots. The same functions call `_ftol` for other
  conversions, so this is neither a cast nor `/QIfist`. It rounds to nearest
  where a cast truncates.
- Reconstruction: the inline helper in
  `src/Develop/Units/d3/d3_float_to_int.h`, used at 58 places in 13 files and
  in d3_RasterizeHeightTriangle. 24 places in d3_RenderFloor have no C yet.
- NOASM: rounds half to even with `floor`.

## Fixed-point helpers of the software rasterizer

- d3_SetupLeftEdgeStep, d3_SetupRightEdgeStep, d3_SetupShadowLeftEdgeStep and
  d3_RasterizeHeightRows (Gold 0x459d70-0x45a2c7, 0x45a660).
- Native: each operand is stored to its stack slot and loaded again before
  `imul edx; shrd eax, edx, n`, or before `sar edx, 16; shl eax, 16; idiv ebx`
  with ebx saved around it. MSVC 6 compiles the same `__int64` expressions to
  calls of `__allmul`, `__alldiv` and `__allshr`, which these functions lack.
  d3_RasterizeHeightRows also fills a row with `clc`, `ror` by 16 and an
  `adc` loop.
- The T&L clients compute the same expressions with macros that do not
  parenthesize the first argument: GoldTL 0x456441-0x45645b is
  `(x1 - x0 * slope) >> 14`.
- Reconstruction: `imul14`, `imul16` and `idiv16` in
  `src/Develop/Units/d3/d3_fixed_math.h` (names from public texture mapping
  tutorials, not from the binary) and d3_FillHeightSpan. The edge functions
  match in every edition from one source.

## d3_FillFlatTriangleRows

- Gold 0x45a730 and GoldDE 0x45a740. The T&L clients do not have it.
- Native: each span fill stores its first pixel address to the stack slot of
  the parameter and loads it into edi, then loads `d3_RasterRowWidth` again
  into ecx, which already holds it, and `d3_ShadowRasterColor` into eax. The
  8-bit branch runs `rep stosb` (0x45a790) and the 16-bit branch a lone
  `rep stosw` (0x45a826). MSVC 6 compiles the C loops to `rep stosd` with a
  tail.
- Reconstruction: one `__asm` block per branch.
- Status: 61.5 graded similarity (plain C) to RELOC 318/318 on both targets.
- NOASM: compiles; plain C loops, does not match.

## dd_InitDisplayMode

GOLD and GOLDDE 0x41d2e0 read the MMX bit of CPUID function 1 through
`pushfd`, `popfd` and `cpuid`, which no C spelling of MSVC 6 emits. The function
returns 0 without MMX. The C keeps the check in the inline helper `dd_HasMmx`;
its NOASM body returns 1.

## d2_ShowHistoryScrollDialog

- Gold 0x4b36d0, GoldTL 0x4b3810, GoldDETL 0x4a1b30.
- Native: two block-fill preludes at the top of the body (above).
- Status: RELOC before and after. NOASM: byte loops, compiles.

## d3_RadixSortRenderEntries

- Gold and GoldDE 0x43b300.
- Native: `lea ebx,[0xfc29c0]` at 0x43b381, `inc dword ptr [ebx]` while
  counting, `lea ebx,[eax*4+table]` and `dec dword ptr [ebx]` while placing,
  and four block-fill preludes (0x43b33a, 0x43b3f0, 0x43b4b3, 0x43b569).
- Reconstruction: four passes, each a fill, a count loop, a prefix sum and
  a placing loop.
- Status: 40 % before, RELOC after. NOASM: C loops.

## d3_BlitWeightedFloorRows16

- Gold and GoldDE 0x43ed70.
- Native: 35 MMX instructions, no `emms`; `push ebp` inside an ebp frame, then
  ebp serves as weight pointer and column counter.
- Reconstruction: one block for the whole body. `align 16` gives the padding in
  front of both pixel loops.
- Status: 18 % before, RELOC after. NOASM: the earlier C.

## d3_RenderSortedTrianglesHW

- Gold and GoldDE 0x43a7d0.
- Native: six equal copies of the plain vertex output (first at 0x43aa6b) and
  three of the clipped one (0x43ae05, 0x43aebf, 0x43af2b). Each reloads its
  pointers from the stack into edi, esi and edx (and ecx), then moves the
  fields through eax. The clipped one runs `fdiv` during the integer moves.
  A block copy (0x43ae78) duplicates the first vertex of the fan.
- Reconstruction: inline helper `d3_EmitVertex` and macro
  `D3_EMIT_CLIPPED_VERTEX`. The macro reads the caller's `vertex`: native keeps
  all three clipped vertices in one stack slot.
- Status: 60 % before, RELOC after.

## int 3 checks

- 31 blocks in 18 files (pointer and slot validators such as
  ch_AssertValidCharacterSlot, ch_ValidateQueueSlotPointers,
  evt_AllocVariable).
- Native: a lone `cc` inside compiler code after a failed check.
- Reconstruction: `__asm { int 3 }`, now commented. MSVC 6 has no
  breakpoint intrinsic.
- Status: unchanged. NOASM: calls `DebugBreak()` through a block-scope
  declaration; compiles.

## ls_AssignSavegameSlot (plain C, checked)

- Gold 0x5d3b50, GoldTL 0x5e0090, GoldDETL 0x5c15f0.
- Native: ordinary compiler code; no asm evidence. The residual is the
  tail-merged shared `_strcmpi` call site for the QUICKSAVE/AUTOSAVE
  re-check.
- Status: SIZE_MISMATCH 47/176 (GoldTL), 46/176 (Gold, GoldDETL),
  unchanged. Returning -1 directly from both re-checks scored worse (172
  bytes, 46). No asm added.

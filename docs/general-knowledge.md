# Original build facts

Checked against local references (2026-11-24, 2026-12-02, 2026-12-21). Status: [TODO.md](TODO.md); setup/hashes: [build.md](build.md).

## Original project

Embedded paths show one shared tree (case varies within a client by project reference, not machine): server `D:\Develop\DieGildeAddOnServer\server.c`, `D:\Develop\DieGildeAddOn\{game,command,auxillary,loadsave}\...`, `D:\Develop\Units\{vfs,net,m_alloc,Error}\...`; GoldTL `D:\develop\DieGildeAddOnVc\Release\Europa1400Exp_TL.pdb`, `D:\develop\units\{Msx\msx.c,net\net.c}`; Gold `D:\develop\{units,Units}\...`. Keep attested case; verify placement independently ([source-layout.md](source-layout.md), [naming_conventions.md](naming_conventions.md)).

## Configured build

`rebrew-project.toml`: EN server `msvc-6.0-sp5`, `/MT` (`LIBCMT.lib`); T&L/DE server `msvc-6.0-sp5-pp`, `/MT`; Gold/GoldDE `msvc-6.0-sp5-pp`, `/ML` (`LIBC.lib`). The images' CRTs agree.

Same `CL.EXE` pairs with different `c2.dll` backends. Game-only x87 compares and same-source controls separate plain VC6 from Processor Pack (PP; round 1379: EN server plain, GoldTL game code outside the D3DX8 band PP; identical bodies occur, so 1 function never proves a profile; Rich also covers libs). Default game flags: `/O2 /Gd` (overrides in `rebrew-project.toml`/metadata; flag probes never override; external libs keep own flags).

## Original toolchains and SDKs

From `rebrew binary pe --json`, `rebrew toolchain detect`, SDK `@comp.id`, import hints, strings.

Per image: link time (UTC); game C objects; x87 compares PP/plain; Windows import libs; third-party code; source paths. Unless noted, game C is PP (`0x30` 9044) and import libs are VS2003 `0x5d`, 2179×13, 2067×2.

- `server.dll` EN: 2003-12-15 09:53; plain `0x0a` 8966 ×37; 0/10; `0x13` 8034 ×9 (`VC98\Lib`); zlib 1.1.3, minizip `unzip.c`; 14 `__FILE__` (logs on)
- `server.dll` DE: 2003-10-01 07:36; ×37; 9/0; 2179×7, 2067×2; as EN; none (logs off, [D14](de/decisions.md))
- `Europa1400Gold_TL.exe`: 2004-01-09 16:09; ×154; 849/0; DX8.1 `d3dx8`, VS2003 `d3d8`/`ddraw`/`dinput8`/`dxguid`/`strmiids`, Miles 6.1c, zlib, minizip; 2 `Units` (`net`, `Msx`), PDB
- `GildeGold_TL.exe` DE: 2003-10-01 07:52; ×154; 797/0; as GoldTL; same 2 `Units`
- `Europa1400Gold.exe`: 2004-01-08 11:04; ×157; 834/0; VS2003 `dinput`/`ddraw` (9210)/`dxguid`/`strmiids`, Miles, zlib, minizip; 10 `Units` (`net`, `Msx`, `dd_vesa`, 5 `d3`, `d3_tools`, `d2.v1`)
- `GildeGold.exe` DE: 2003-10-01 07:47; ×157; 834/0; also `0x13` 9049×3; as Gold, except DX7.0 `dinput.lib`; same 10 `Units`

All used VC6, not VC7; VS .NET 2003 (2003-04-24) supplied only `Vc7\PlatformSDK\Lib` on `LIB` (except EN server).

### Linker, CodeView record, and Rich entries

All 6: LINK 6.00.8447 (`0x04`, opt hdr 6.00), GUI 4.0, OS 4.0, image 0.0, align `0x1000`, stack/heap `0x100000`/`0x1000`, checksum 0, no DLL characteristics, line numbers and local symbols stripped. DLLs: base `0x10000000`, `.reloc`, exports `Exit`(1)/`Init`(2). EXEs: base `0x400000`, no `.reloc`, `0x508`B `.rsrc` (icon 101, lang `0x407`); T&L adds 2,272B `.data1` (`d3dx8.lib` SSE).

<a id="codeview-record"></a>
**CodeView record** (only `Europa1400Gold_TL.exe`, final 72 unmapped bytes; identifies a PDB, holds no symbols; PDB unavailable): `NB10` off 0, sig `0x3ffd22bc` (2004-01-08 09:28:28 UTC), age 2 (relink 2004-01-09 16:09:22 UTC), PDB path above (default naming implies `Europa1400Exp_TL.exe` was renamed). Linked `/DEBUG` ([unused/duplicate fns](msvc6-link-layout.md#unused-and-identical-functions)). `scripts/goldtl_link.py` reproduces both timestamps, age 2, and 72B `NB10` purely via `LINK.EXE` in a Wine sandbox mapping `D:` ([epochs](msvc6-link-layout.md#goldtl-debug-dir--layout-validation)).

**Rich entries** (id, tool, build, counts): `0x04` Linker600 8447 (DLL ×1, client ×53, `mss32`); `0x0a` Utc12_C 8966 (EN server; reproduced byte-identically by `msvc-6.0-sp5`); `0x30` Utc12_2_C 9044 (DE server, clients, `mss32` ×1); `0x0a`/`0x0b` 8047 (CRT; DE server +1 `_beginthread`); `0x0e` Masm613 7299 (CRT asm); `0x0c` AliasObj60 7291 (`OLDNAMES`, one per old name called; T&L ×10); `0x01` Import0 0 (EN server 126, DE 127); `0x13` Linker512 8034 (EN server), 9049 (GoldDE DX7 `dinput.lib`, [inputs](directx-inputs.md#directinput-of-german-gold)); `0x5d` Implib710 2179/2067 (`user32.lib`=2067, [inputs](platform-sdk-inputs.md)); `0x5f` Utc1310_C 2179 (T&L ×1 `uuid`); `0x06` Cvtres500 1735 (resources); `0x19` Implib700 9210 (VS2003 DX: T&L ×6 `d3d8`/`ddraw`/`dinput8`, Gold ×4 `dinput`/`ddraw`, GoldDE ×2 `ddraw`); `0x1d`/`0x1c` Utc13_CPP/C 9178 (T&L ×81: 80 `d3dx8`, `dxguid`; ×4 `strmiids`/`dinput8`, Gold ×1 `dxguid`, ×3 `strmiids`, 2 `dinput` data formats, GoldDE ×1/×1); `0x12` Masm614 8444 (T&L ×1 `d3dx8`); `0x00` unstamped (T&L ×8 `d3dx8`, GoldDE ×2 DX7 `dinput`).

### Import libraries

Hints identify the library read. VS .NET 2003 matches all KERNEL32/USER32/WINMM/ADVAPI32/GDI32/OLE32 hints in DE server (82/2/1), GoldTL (124/49/6/6/11/3), GoldDETL (103/46/6/6/11/3), Gold (88/48/6/5/7/3); WS2_32 is ordinal-only. Feb 2003 PSDK, Win2003 RTM DDK share stamp 2179 but have later export lists (DE KERNEL32 56/82, GoldTL USER32 31/49); XP SP1 DDK is Implib 7.00 9210; EN server matches 0 of 81/2/1.

### Why the English server differs

DE images linked within 16 min, one release build. Default `SERVER_GAME_PATH`: `\project\DieGilde\game\` (EN) vs `\project\DieGildeAddon\game\` (DE). `rebrew toolchain detect` agrees with the [configured profiles](#configured-build). Options are established by matching, not recorded in binaries: `/O2 /Gd` + runtime, including server zlib/minizip except DE `inflate_blocks` (`/Op`); recorded per-fn `cflags` `/G6`/`/Oa`/`/Oy-`/`/O1` are matching measurements, not original settings.

- **Established**: PP replaces `c2.dll` install-wide (no switch); import libs follow `LIB` (default `VC98\Lib`). EN server's install lacked PP and VS2003 on `LIB`.
- **Inferred, unproven**: Likely built on a separate dev workstation/checkout (fits logging, base `DieGilde` path; no SIMD/D3D, so runtime behavior matched), or after a release-machine change affecting only the server relink.
- **Ruled out**: VC6 SP6 (matches 251 EN server fns but grows CRT formatting +93B); identical setup across all 6.
- **Resolved**: DE `amt_ValidateAndAssignOffice`/`gm_FreeObjectListRecursive` first matched only plain SP5, now PP; no mixed toolchain ([O10](de/decisions.md)).

### Why the Processor Pack

VC6 SP5 add-on (removed by SP6; [KB 872907](https://ftp.zx.net.nz/pub/archive/ftp.microsoft.com/MISC/KB/en-us/872/907.HTM), [compat](https://kiwix.lema.org/stackoverflow.com_en_all_2023-11/questions/186207/visual-studio-6-processor-pack-compatibility)) adding MMX/SSE/SSE2/3DNow! intrinsics/headers (`mmintrin.h`, `xmmintrin.h`, `mm3dnow.h`), assembler support, and `c2.dll` 13.00.9044 (with `cl` 12.00.8804, `c1` 12.00.8867, [O19](de/decisions.md)), changing non-SIMD codegen too, chiefly x87 compares (`fnstsw ax; test ah,0x44/0x05` vs plain `0x40/0x01`).

`.text` `objdump -d` SIMD counts (2026-12-21; linear sweep can decode data, so single hits prove nothing): Gold/GoldDE >=22 MMX, 1 `emms` (floor blitter), 2 `movups` (unattributed), 0 3DNow!; GoldTL ~3,600 MMX, ~2,300 SSE, ~2,300 3DNow! (mostly `d3dx8.lib`, game code unattributed); GoldDETL ~3,400, ~1,500, ~2,200; servers only 1 `movups` (unattributed).

DD dispatch: `fltx_Init` (Gold `0x0043f180`) stores `fltx_MMXCreateTile` (`0x0043ed70`, 8-reg MMX `pcmpeqb`/`psrlw`/`punpcklbw`/`pmaddwd`/`movd`/`movq`) in `0x005fb970` when flag `0x00631220` (presumed MMX capability, writer unidentified) is set, else `fltx_CreateTile` (`0x0043eab0`); `fltx_CreateTexture` (`0x0043eef0`) emits `emms` (`_mm_empty()`) under the same flag. No binary instruction strictly requires PP: plain VC6 inline asm accepts MMX ([Q154853](https://jeffpar.github.io/kbarchive/kb/154/Q154853)) and the loop looks hand-written, though intrinsics need PP headers. Why developers had PP is unproven: perhaps unshipped intrinsics, team D3D setup, or newer codegen.

## Cross-target recovery

Verify bytes, calls, fields, and literals before sharing bodies (names/score 100 prove neither layout nor provider). Gold uses DirectInput 7, GoldTL DirectInput 8 (`game/client_input.h` shares observed ABI prefixes; factories/versions differ). Client data may be absent from servers; lib bands mix generators; adjacency/VA shifts prove no counterparts. Always compile and verify full operands on the destination target (`uv run --frozen rebrew source import-related --help`).

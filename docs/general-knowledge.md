# Original build facts

Native and compiler observations. [Current work](TODO.md) has status.
[Build instructions](build.md) have setup and reference hashes. Paths below
were checked in the local reference images on 2026-11-24.

## Original project

The server image embeds `D:\Develop\DieGildeAddOnServer\server.c` and paths
under `D:\Develop\DieGildeAddOn` and `D:\Develop\Units`. GoldTL embeds
`D:\develop\DieGildeAddOnVc\Release\Europa1400Exp_TL.pdb` and source paths such
as `D:\develop\units\Msx\msx.c` and `D:\develop\units\net\net.c`. Gold has
paths under `D:\develop\units` and `D:\develop\Units`.

Preserve the case of attested paths. Check function placement independently of
the presence of a source-unit string. [Source layout](source-layout.md) · [Naming](naming_conventions.md)

## Configured build

Compiler profiles and runtimes in `rebrew-project.toml`

| Context | Server | GoldTL | Gold |
| --- | --- | --- | --- |
| Project compiler profile | `msvc-6.0-sp5` | `msvc-6.0-sp5-pp` | `msvc-6.0-sp5-pp` |
| Configured runtime | `/MT`, `LIBCMT.lib` | `/MT`, `LIBCMT.lib` | `/ML`, `LIBC.lib` |

The same `CL.EXE` version can use different code generators. Game-only x87
compare patterns and complete same-source controls distinguish plain VC6 from
the Processor Pack. Rich headers also describe library objects. Some bodies
are identical under both generators, so one matching function cannot select
the profile. The project file records the lock from round 1379: the server
image has the plain VC6 compare idiom, and GoldTL game code (outside the
declared D3DX8 band) has the Processor Pack idiom.

Default game optimization is `/O2 /Gd`. Effective per-target and per-TU inputs
live in `rebrew-project.toml` and managed metadata. Independently built
libraries can have other evidenced contexts. Historical flag probes are not
production overrides.

## Original toolchains and SDKs

What the original developers built with, read from the six reference images
(`rebrew binary pe --json`: PE headers and Rich headers), from the `@comp.id`
stamps of candidate SDK archives, and from import hints compared with import
libraries. Checked 2026-12-02. A Rich entry is (product id, build, object
count); the linker writes one per tool and build that contributed an object.

| Image | Linked (UTC) | Game C compiler | C runtime | Windows import libraries | Third-party code |
| --- | --- | --- | --- | --- | --- |
| `server.dll` (English) | 2003-12-15 | VC6 C, build 8966, plain code generator (37 objects) | LIBCMT (`/MT`) | VC6 `VC98\Lib` (Linker512 8034, 9 objects) | zlib 1.1.3, minizip `unzip.c` |
| `server.dll` (German) | 2003-10-01 | VC6 Processor Pack C, build 9044 (37 objects) | LIBCMT (`/MT`) | Visual Studio .NET 2003 Platform SDK subset (Implib 7.10: 7 x 2179, 2 x 2067) | zlib 1.1.3, minizip `unzip.c` |
| `Europa1400Gold_TL.exe` | 2004-01-09 | Processor Pack, build 9044 (154 objects) | LIBCMT (`/MT`) | VS .NET 2003 subset (13 x 2179, 2 x 2067) | DirectX 8.1 SDK `d3dx8.lib`; `d3d8.lib`, `ddraw.lib`, `dinput8.lib`, `dxguid.lib` and `strmiids.lib` of VS .NET 2003; Miles 6.1c `mss32.lib`, zlib, minizip |
| `GildeGold_TL.exe` (German) | 2003-10-01 | same Rich entries as `Europa1400Gold_TL.exe` | LIBCMT | same | same |
| `Europa1400Gold.exe` | 2004-01-08 | Processor Pack, build 9044 (157 objects) | LIBC (`/ML`) | VS .NET 2003 subset (13 x 2179, 2 x 2067) | `dinput.lib`, `ddraw.lib` (Implib 7.00 9210), `dxguid.lib` and `strmiids.lib` of VS .NET 2003, Miles `mss32.lib`, zlib, minizip |
| `GildeGold.exe` (German) | 2003-10-01 | Processor Pack, build 9044 (157 objects) | LIBC (`/ML`) | VS .NET 2003 subset (13 x 2179, 2 x 2067), plus three VC6 import objects of build 9049 | as `Europa1400Gold.exe`, but `dinput.lib` of the DirectX 7.0 SDK |

The code was compiled with VC6, not VC7. Visual Studio .NET 2003 (released
2003-04-24) contributed only import libraries: its `Vc7\PlatformSDK\Lib` was
on the LIB path of the German build, both T&L builds and Gold, but not of the
English server build two months later.

### Linker and image options

All six images: LINK 6.00.8447 (Rich product 0x04 and optional header
6.00), subsystem Windows GUI 4.0, OS version 4.0, image version 0.0, section
and file alignment 0x1000, stack and heap 0x100000 reserved and 0x1000
committed, checksum 0, no DLL characteristics, line numbers and local symbols
stripped. The DLLs keep relocations at base 0x10000000 and export `Exit` (1)
and `Init` (2); the EXEs strip relocations at base 0x400000.
`Europa1400Gold_TL.exe` alone has a debug directory. The clients have a 0x508-byte
resource section with the same icon 101 in language 0x407; the T&L clients also have a
`.data1` section (2,272 bytes, from the SSE objects of `d3dx8.lib`).

### CodeView record

`Europa1400Gold_TL.exe` has one debug directory entry pointing to the final 72 unmapped file bytes (identifies a PDB; contains no symbols/names/types):

| Field | Value |
| --- | --- |
| Format | `NB10`, offset 0 |
| Signature | `0x3ffd22bc` (PDB created 2004-01-08 09:28:28 UTC) |
| Age | 2 |
| Path | `D:\develop\DieGildeAddOnVc\Release\Europa1400Exp_TL.pdb` |

- Linked with `/DEBUG` (explains unused/duplicate functions; [msvc6-link-layout.md](msvc6-link-layout.md#unused-and-identical-functions)).
- Age 2 means one relink at 2004-01-09 16:09:22 UTC after PDB creation (age 1). Two links at those timestamps reproduce the record byte-for-byte; Wine needs drive `D:` for path resolution. PDB format caps at 1,024 objects (`LNK1140`), blocking `/DEBUG` until TUs match original count.
- Default PDB naming implies build output `Europa1400Exp_TL.exe` renamed for release. No copy of this PDB is available.

### Rich entries

| Product id | Tool | Builds | Images and source |
| --- | --- | --- | --- |
| 0x04 Linker600 | LINK 6.00 | 8447 | all: x1 in the DLLs, x53 in each client. The `references/mss-6.1c/mss32.lib` members also carry 0x04/8447 |
| 0x0a Utc12_C | VC6 C | 8966 | English server game objects; `msvc-6.0-sp5` reproduces them (the English raw link is byte-identical) |
| 0x30 Utc12_2_C | VC6 Processor Pack C | 9044 | German server, all clients; the German comparison link with `msvc-6.0-sp5-pp` writes 0x30/9044 x37. `mss32.lib` also holds one such object |
| 0x0a Utc12_C, 0x0b Utc12_CPP | VC6 C and C++ | 8047 | runtime library objects (LIBCMT, LIBC) in every image; the German server has one more (its `_beginthread`) |
| 0x0e Masm613 | MASM 6.13 | 7299 | runtime library assembler objects |
| 0x0c AliasObj60 | alias objects | 7291 | OLDNAMES, one per old runtime name the sources call (T&L clients x10) |
| 0x01 Import0 | short import members | 0 | every image (English server 126, German server 127) |
| 0x13 Linker512 | VC6 import libraries | 8034, 9049 | English server x9 (8034); `GildeGold.exe` x3 (9049): `dinput.lib` of the DirectX 7.0 SDK ([inputs](directx-inputs.md#directinput-of-german-gold)) |
| 0x5d Implib710 | VS .NET 2003 import libraries | 2179, 2067 | German server and all clients; `user32.lib` is the only 2067 library ([inputs](platform-sdk-inputs.md)) |
| 0x5f Utc1310_C | VC 7.1 C | 2179 | T&L clients x1: a `uuid.lib` member of the same SDK |
| 0x06 Cvtres500 | CVTRES 5.00 | 1735 | clients (resources) |
| 0x19 Implib700 | VS .NET 2003 DirectX import libraries | 9210 | T&L clients x6 (`d3d8.lib`, `ddraw.lib`, `dinput8.lib`), Gold x4 (`dinput.lib`, `ddraw.lib`), German Gold x2 (`ddraw.lib`) |
| 0x1d Utc13_CPP, 0x1c Utc13_C | VC 7.0 C++ and C | 9178 | T&L clients x81 and x4: 80 `d3dx8.lib` members and `dxguid.lib`; `strmiids.lib` and `dinput8.lib`. Gold x1 (`dxguid.lib`) and x3 (`strmiids.lib`, two data-format objects of `dinput.lib`), German Gold x1 and x1 (its `dinput.lib` objects are unstamped) |
| 0x12 Masm614 | MASM 6.14 | 8444 | T&L clients x1, matching the one in `d3dx8.lib` |
| 0x00 | unstamped objects | 0 | T&L clients x8: `d3dx8.lib` members; German Gold x2: `dinput.lib` of the DirectX 7.0 SDK |

### Import libraries

Each named import's hint comes from the import library, so hints identify the
library contents the linker read. The Visual Studio .NET 2003 libraries match
every named import of KERNEL32, USER32, WINMM, ADVAPI32, GDI32 and OLE32 in
the German server (82, 2 and 1 names), English GoldTL (124, 49, 6, 6, 11, 3),
the German client (103, 46, 6, 6, 11, 3) and Gold (88, 48, 6, 5, 7, 3).
WS2_32 is imported by ordinal only. Other candidates fail: the February 2003
Platform SDK and the Windows Server 2003 RTM DDK have the same 2179 stamp but
later export lists (German server KERNEL32 56 of 82, GoldTL USER32 31 of 49);
the XP SP1 DDK libraries are Implib 7.00 9210. The English server matches
none of the 2003 libraries' hints (KERNEL32 0 of 81, USER32 0 of 2, WINMM 0 of 1).

### Compiler options

Established by matching, not recorded by the binaries:

- Game code `/O2 /Gd` with the image's runtime option above; the servers' zlib
  and minizip rows match with the same default.
- The English server uses the plain VC6 x87 compare idiom, every other image
  the Processor Pack idiom ([configured build](#configured-build),
  [why](#why-the-english-server-differs)).
- The German server compiles diagnostic logging out
  ([D14](de/decisions.md)).
- Function rows with other recorded `cflags` (for example `/G6`, `/Oa`,
  `/Oy-`, `/O1` on some client rows) are matching measurements, not established
  original project settings.

### Why the English server differs

Five images used VC6 SP5 + Processor Pack + VS .NET 2003 Platform SDK import libraries; English `server.dll` used plain VC6 SP5 + `VC98\Lib` (checked 2026-12-21 via `rebrew binary pe --json`, `rebrew toolchain detect`, and binary strings):

| Image | Linked (UTC) | Game C compiler (Rich) | x87 compares (PP / plain) | Windows import libs (Rich) | Source paths in strings |
| --- | --- | --- | --- | --- | --- |
| `server.dll` (English) | 2003-12-15 09:53 | 0x0a Utc12_C 8966 x37, plain | 0 / 10 | 0x13 Linker512 8034 x9 (`VC98\Lib`) | 14 `__FILE__` paths (logging enabled) |
| `server.dll` (German) | 2003-10-01 07:36 | 0x30 Utc12_2_C 9044 x37, PP | 9 / 0 | 0x5d Implib710 2179 x7, 2067 x2 | none (logging compiled out; [D14](de/decisions.md)) |
| `GildeGold.exe` (German) | 2003-10-01 07:47 | 0x30 9044 x157 | 834 / 0 | 0x5d 2179 x13, 2067 x2; 0x13 9049 x3 | 10 Units paths (`net`, `Msx`, `dd_vesa`, five `d3`, `d3_tools`, `d2.v1`) |
| `GildeGold_TL.exe` (German) | 2003-10-01 07:52 | 0x30 9044 x154 | 797 / 0 | 0x5d 2179 x13, 2067 x2 | 2 Units paths (`net`, `Msx`) |
| `Europa1400Gold.exe` (English) | 2004-01-08 11:04 | 0x30 9044 x157 | 834 / 0 | 0x5d 2179 x13, 2067 x2 | 10 Units paths (as `GildeGold.exe`) |
| `Europa1400Gold_TL.exe` (English) | 2004-01-09 16:09 | 0x30 9044 x154 | 849 / 0 | 0x5d 2179 x13, 2067 x2 | 2 Units paths (as `GildeGold_TL.exe`) + PDB path |

All six share LINK 6.00.8447 and LIBCMT or LIBC objects of build 8047. The
German server and both German clients were linked within 16 minutes of each
other on 2003-10-01, one release build. The English clients follow three
weeks after the English server. Compare counts come from
`rebrew toolchain detect`, which accepts `msvc-6.0-sp5` for the English
server only and `msvc-6.0-sp5-pp` for the other five. `GildeGold.exe`'s
three 0x13 build 9049 import objects are not in `Europa1400Gold.exe`: it linked the
`dinput.lib` of the DirectX 7.0 SDK. The default `GamePath` in `server.c`
(`SERVER_GAME_PATH`) is `\project\DieGilde\game\` in the English server and
`\project\DieGildeAddon\game\` in the German one.

Embedded paths (`D:\Develop\DieGildeAddOnServer\server.c`, `D:\Develop\DieGildeAddOn\{game,command,auxillary,loadsave}\...`, `D:\Develop\Units\{vfs,net,m_alloc,Error}\...`, client `D:\develop\units\net\net.c`, `D:\develop\Units\d3\...`, PDB path) show one shared source tree (case varies within a single client and reflects project references, not machines).

- **Established:** Processor Pack replaces `c2.dll` install-wide (no `CL.EXE` switch toggles it); import libs follow `LIB` path (default `VC98\Lib`). Thus English `server.dll` built on a plain VC6 SP5 install without Processor Pack or .NET 2003 SDK on `LIB`.
- **Inferred (unproven):** Likely built outside the main release setup (e.g., server maintainer's workstation or separate checkout, matching retained logging and base-game `DieGilde` path; server uses no SIMD/D3D so runtime behavior matched), or after a release-machine change affecting only the server relink.
- **Ruled out:** compiler switch (none exists); VC6 SP6 (matches all 251 English server functions but lengthens CRT formatting by 93 bytes, `rebrew-project.toml`); identical project setup for all six (German server has Processor Pack Rich entries).
- **Open item:** German `amt_ValidateAndAssignOffice` and `gm_FreeObjectListRecursive` matched plain SP5 while sibling functions matched Processor Pack ([O10](de/decisions.md); mixed toolchain unproven).

### Why the Processor Pack

**What it is:** VC6 SP5 add-on (removed by SP6; [KB 872907](https://ftp.zx.net.nz/pub/archive/ftp.microsoft.com/MISC/KB/en-us/872/907.HTM), [compatibility](https://kiwix.lema.org/stackoverflow.com_en_all_2023-11/questions/186207/visual-studio-6-processor-pack-compatibility)) adding MMX/SSE/SSE2/3DNow! intrinsics/headers (`mmintrin.h`, `xmmintrin.h`, `mm3dnow.h`), assembler support, and `c2.dll` 13.00.9044 (VC .NET generation; `msvc-6.0-sp5-pp` pairs `cl.exe` 12.00.8804 + `c1.dll` 12.00.8867 + `c2.dll` 13.00.9044, [O19](de/decisions.md)). The newer backend changes non-SIMD codegen too (notably x87 `fnstsw ax; test ah,0x44/0x05` vs plain `test ah,0x40/0x01`).

**SIMD instructions** (`.text` `objdump -d` mnemonic counts, 2026-12-21; linear sweep can decode data, so single hits are non-evidence):

| Image | MMX | SSE | 3DNow! | Source |
| --- | ---: | ---: | ---: | --- |
| `Europa1400Gold.exe`, `GildeGold.exe` | >=22, 1 `emms` | 2 `movups` (unattributed) | 0 | MMX floor blitter below |
| `Europa1400Gold_TL.exe` | ~3,600 | ~2,300 | ~2,300 | mostly `d3dx8.lib` (Rich 0x1c/0x1d 9178); game code unattributed |
| `GildeGold_TL.exe` | ~3,400 | ~1,500 | ~2,200 | as GoldTL |
| both `server.dll` | 0 | 1 `movups` (unattributed) | 0 | unattributed |

DirectDraw clients select floor blitters at runtime: `d3_InitFloorTileCache` (Gold `0x0043f180`) stores `d3_BlitWeightedFloorRows16` (`0x0043ed70`, MMX loop `pcmpeqb`/`psrlw`/`punpcklbw`/`pmaddwd`/`movd`/`movq` across all 8 MMX regs) into `0x005fb970` when flag byte `0x00631220` (presumed MMX capability, writer unidentified) is set, else plain blitter `0x0043eab0`. `d3_BlitFloorTileCells` (`0x0043eef0`) emits `emms` (`_mm_empty()` in reconstruction) when set.

**Why developers had it (inferred):** No binary instruction strictly requires Processor Pack (plain VC6 inline asm accepts MMX, [Q154853](https://jeffpar.github.io/kbarchive/kb/154/Q154853), and the MMX loop looks hand-written; `_mm_empty()`/intrinsics would need its headers). Plausible causes (unproven): intrinsics in unshipped code, standard team D3D setup, or preferring the newer code generator.

**Consequences:** Match each image's generator (`msvc-6.0-sp5-pp` for five targets, `msvc-6.0-sp5` for English server); SP6 cannot host Processor Pack. Single-function matches do not establish a profile ([configured build](#configured-build)).

## Cross-target recovery

Verify reference bytes, native calls, fields, and literals before sharing a body (equal names or score 100 do not prove identical layouts/providers). Gold uses DirectInput 7, GoldTL uses DirectInput 8 (`src/Develop/DieGildeAddOn/game/client_input.h` shares observed ABI prefixes; factories/versions differ). Client data can be absent from servers despite adjacent shared code; library bands can mix generators; neither adjacency nor constant VA shifts prove counterparts.

Use `uv run --frozen rebrew source import-related --help` for reviewed imports; always compile and verify full operands on the destination target.

Older write-ups: [archive](goal-history.md#full-notebooks).

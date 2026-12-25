# DirectX archive inputs

The T&L clients link `d3dx8.lib` of the DirectX 8.1 SDK and the import and GUID
libraries of the Visual Studio .NET 2003 Platform SDK
([download](platform-sdk-inputs.md)). `rebrew-project.toml` names them in
`external_libs`, in the original's order. Gold and German Gold select only
`references/dxsdk8/lib/ddraw.lib` (`DDRAW`): the `DDRAW.lib` of the compiler image
lacks `DirectDrawEnumerateExA`, which both originals import. The original German Gold
also took `dinput.lib` from the [DirectX 7.0 SDK](#directinput-of-german-gold).

CMake never fetches these files. A T&L configure fails when one is missing, and
`cmake/verify-sdk-inputs.cmake` fails when a present archive mismatches its pinned
hash or size.

## Local archives

Supply these local inputs under `references/dxsdk8/`; they are not release assets.

| Path | Bytes | SHA-256 | Used by |
| --- | ---: | --- | --- |
| `lib/d3dx8.lib` | 2,150,226 | `39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28` | T&L clients |
| `lib/ddraw.lib` | 4,540 | `372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f` | Gold pair |

`lib/d3dx8.lib` comes from the DirectX 8.1 SDK (`dx81sdk_full.exe`,
archive.org item `dx81sdk_full`, member `DXF/DXSDK/lib/d3dx8.lib`). Visual Studio
.NET 2003 carries the same file as `d3dx8_lib` in the merge module
`_2759_SDK_DirectX_BLD.common.msm`. `lib/ddraw.lib` comes from the Windows XP SP1
DDK (`en_winxp_sp1_ddk.exe`, archive.org item `en_winxp_sp1_ddk.exe`), whose cabinet
`COMMON/X86DLIB3.CAB` stores it under a generic member name.

### Download and extract

Needs `curl`, `7z` and `cabextract`. Work in an empty directory outside the
checkout and run nothing from it; `7z` only unpacks the installers. Set
`checkout` to your checkout root:

```sh
(
  set -eu
  checkout=/path/to/guild-rebrew
  curl -fL --proto '=https' -o dx81sdk_full.exe https://archive.org/download/dx81sdk_full/dx81sdk_full.exe
  curl -fL --proto '=https' -o en_winxp_sp1_ddk.exe \
    https://archive.org/download/en_winxp_sp1_ddk.exe/en_winxp_sp1_ddk.exe
  sha256sum -c <<'SUMS'
73f6791e0ae7f8a1d74f71d8ebe517a79c0cbf03fd344424696fd7a3816d2d02  dx81sdk_full.exe
6f3113bd2d9667fe5a1e2e0c3b84dec75f199d7187e7b730c003a07cf5902b6b  en_winxp_sp1_ddk.exe
SUMS
  7z e -olib dx81sdk_full.exe 'DXF/DXSDK/lib/d3dx8.lib'
  7z e -ocab en_winxp_sp1_ddk.exe COMMON/X86DLIB3.CAB
  cabextract -d cab -F X86dLIB3_FILE_17 cab/X86DLIB3.CAB
  mv cab/X86dLIB3_FILE_17 lib/ddraw.lib
  sha256sum -c <<'SUMS'
39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28  lib/d3dx8.lib
372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f  lib/ddraw.lib
SUMS
  mkdir -p "$checkout/references/dxsdk8/lib"
  cp lib/*.lib "$checkout/references/dxsdk8/lib/"
)
```

Keep these files unchanged.

### DirectInput of German Gold

`GildeGold.exe` holds three Rich records of build 9049 (product 0x13) and two unstamped
objects that `Europa1400Gold.exe` lacks. They are the import objects and the two
data-format objects of the DirectX 7.0 SDK's `dinput.lib`. English Gold linked the
[Visual Studio .NET 2003 file](platform-sdk-inputs.md); the DirectX 8.0 SDK's (0x25/8755) fits
neither. The CMake link does not select this file yet; it
takes `DINPUT.lib` of the compiler image.

| Path | Bytes | SHA-256 |
| --- | ---: | --- |
| `references/dxsdk7/lib/dinput.lib` | 19,022 | `ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332` |

archive.org serves the file from the SDK's disc image (item `ms-dx70-sdk`). From the
checkout root:

```sh
(
  set -eu
  mkdir -p references/dxsdk7/lib
  curl -fL --proto '=https' -o references/dxsdk7/lib/dinput.lib \
    https://archive.org/download/ms-dx70-sdk/Dx7.iso/DXF/lib/dinput.lib
  sha256sum -c <<'SUMS'
ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332  references/dxsdk7/lib/dinput.lib
SUMS
)
```

## Library order

Both T&L originals were linked with

`kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 winmm ws2_32 mss32 d3d8 d3dx8 dxguid ddraw strmiids dinput8`

and then the default libraries LIBCMT and OLDNAMES that the objects name. The first
twelve are VC6's project default. The evidence, checked on 2026-12-25 with a link of
our objects against this list:

| Part of the image | What it shows | Our link |
| --- | --- | --- |
| Import directory | DLL order KERNEL32 to DINPUT8; descriptors follow the first reference to each library | GOLDTL: 11 DLLs with 275 names, order and hints equal |
| Rich header | libraries in load order; the one 0x5f/2179 object is a `uuid.lib` member (a link without that library has none) and precedes the Miles members, so `uuid.lib` stood before `mss32.lib` | same records in the same order, except the number of C objects |
| `.text` | import thunks in library order, `d3dx8.lib` before the DDRAW thunk, then `dinput8.lib` | all 1,379 `d3dx8.lib` parts with one possible place are in the original's order |
| `.rdata` | GUIDs of `dxguid.lib`, `strmiids.lib`, then `dinput8.lib` | equal distances from `dxguid.lib` to LIBCMT |
| LIBCMT | members in the order the C objects first refer to them | all 179 members with one possible place in the original's order |

Some places rest on less. `winspool`, `comdlg32`, `shell32`, `oleaut32`,
`odbc32` and `odbccp32` supply nothing; only the default list names them. The place of
`ddraw.lib` between `dxguid.lib` and `strmiids.lib` is taken from Gold, whose Rich header
shows it; T&L allows any place after `d3dx8.lib` and before `dinput8.lib`.

`GildeGold_TL.exe` has the same Rich records as GOLDTL. GOLDTL's objects linked with
`/OPT:REF` give the German import directory in every name, order and hint, so both
clients were linked from one set of sources and libraries. LINK discarded the unused
parts of the German client, DDRAW among them.

LINK orders the names inside a DLL with the `qsort` of its C runtime. The clients
therefore link with the image that has Microsoft's (`msvc-6.0-sp5-crt`).

Functions that the original's sources call by an old runtime name (`itoa`, `strupr`,
`strcmpi`, `strnicmp`, `stricmp`) reach LIBCMT through OLDNAMES and stand behind the
members of the first pass. The ten alias records and the late place of `xtoa.obj`,
`stricmp.obj`, `strnicmp.obj` and `strupr.obj` show that no T&L source calls `_itoa`,
`_strupr`, `_strcmpi`, `_strnicmp` or `_stricmp`. The servers differ in one name: their
six alias records leave no room for `strupr`, so their `vfs.c` calls `_strupr`.

# DirectX archive inputs

GoldTL selects `references/dxsdk8/lib/d3dx8.lib` in `rebrew-project.toml`
(`D3DX8`); the file must already be present locally. CMake never fetches
it, and `cmake/verify-sdk-inputs.cmake` (included at configure) fails when
a present DirectX or Platform SDK archive mismatches its pinned hash/size.
An absent archive passes that check; the XP archive below still fails at
configure when missing. CMake also links the three import
libraries below, all objects matching `references/dxsdk8/supp/*.obj`, and two
members extracted from `references/dxsdk8/lib/d3dx8-xpsp1.lib`. Gold and
German Gold select `lib/ddraw.lib` (`DDRAW`): the `DDRAW.lib` of the
compiler image lacks `DirectDrawEnumerateExA`, which both originals import.
German Gold also takes `dinput.lib` from the [DirectX 7.0 SDK](#directinput-of-german-gold).

## Local archives

Supply these local inputs under `references/dxsdk8/`; they are not release assets.
Paths in the tables are relative to that directory.

| Path | Bytes | SHA-256 |
| --- | ---: | --- |
| `lib/d3dx8.lib` | 2,150,226 | `39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28` |
| `lib/d3dx8-xpsp1.lib` | 3,844,186 | `c02e4fedf3e2e0964a1eed98ca02b28d68a0a7ac184594b04212216253bfbd9d` |
| `lib/ddraw.lib` | 4,540 | `372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f` |
| `lib/dinput8.lib` | 19,928 | `8492ccaf3e8fdee6777aa21a6b693b3389450c290e3ae1de525956811614c97d` |
| `lib/d3d8.lib` | 2,466 | `90c3a046e41deef54eb8a68b01b527d1b2639dccee30135f1c7c72b835bc96a4` |

`lib/d3dx8.lib` comes from the DirectX 8.1 SDK (`dx81sdk_full.exe`,
archive.org item `dx81sdk_full`, member `DXF/DXSDK/lib/d3dx8.lib`). The other
four come from the Windows XP SP1 DDK (`en_winxp_sp1_ddk.exe`, archive.org item
`en_winxp_sp1_ddk.exe`), whose cabinets `COMMON/X86DLIB2.CAB` and
`COMMON/X86DLIB3.CAB` store them under generic member names. The October 25
entry records the SDK extraction and link results. [Archive provenance](provenance.md#2026-10-25-session-round-34-d3dx8-provider-replaced-with-directx-81-sdk-archive)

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
  7z e -ocab en_winxp_sp1_ddk.exe COMMON/X86DLIB2.CAB COMMON/X86DLIB3.CAB
  cabextract -d cab -F X86dLIB2_FILE_19 cab/X86DLIB2.CAB
  cabextract -d cab -F 'X86dLIB3_FILE_1[567]' cab/X86DLIB3.CAB
  mv cab/X86dLIB2_FILE_19 lib/dinput8.lib
  mv cab/X86dLIB3_FILE_15 lib/d3d8.lib
  mv cab/X86dLIB3_FILE_16 lib/d3dx8-xpsp1.lib
  mv cab/X86dLIB3_FILE_17 lib/ddraw.lib
  sha256sum -c <<'SUMS'
39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28  lib/d3dx8.lib
c02e4fedf3e2e0964a1eed98ca02b28d68a0a7ac184594b04212216253bfbd9d  lib/d3dx8-xpsp1.lib
372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f  lib/ddraw.lib
8492ccaf3e8fdee6777aa21a6b693b3389450c290e3ae1de525956811614c97d  lib/dinput8.lib
90c3a046e41deef54eb8a68b01b527d1b2639dccee30135f1c7c72b835bc96a4  lib/d3d8.lib
SUMS
  mkdir -p "$checkout/references/dxsdk8/lib"
  cp lib/*.lib "$checkout/references/dxsdk8/lib/"
)
```

Then extract the [supplementary objects](#supplementary-objects) from the
checkout root.

### DirectInput of German Gold

`GildeGold.exe` holds three Rich records of build 9049 (product 0x13) and two unstamped
objects that `Europa1400Gold.exe` lacks. They are the import objects and the two
data-format objects of the DirectX 7.0 SDK's `dinput.lib`. English Gold linked the
[Visual Studio .NET 2003 file](platform-sdk-inputs.md); the DirectX 8.0 SDK's (0x25/8755) fits
neither. Without the local copy the link takes the next `dinput.lib` on the library path.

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

The archive label and matching bytes do not establish the provider selected by
the original game linker. Keep these files unchanged.

## XP archive members

CMake requires `llvm-ar` and extracts these exact members from
`lib/d3dx8-xpsp1.lib`. Configuration checks the archive hash above and both
member hashes below.

| Member | Bytes | SHA-256 |
| --- | ---: | --- |
| `obj\i386\cd3dximage.obj` | 22,584 | `d0c91f1bf7550ae39709f738416a48710e75aba61749203d8c7b03d5a07fe592` |
| `obj\i386\jerror.obj` | 26,570 | `e1203fbdc8cb43231d4952b24843030fdd4f332c51e858807bdaf6cbda0516ba` |

## Supplementary objects

From the checkout root, extract these 23 members into an empty `supp/` directory.
CMake links every `.obj` in that directory. The selection excludes
`pngpread.obj` and includes both occurrences of `pchintel.obj`.

```sh
(
  set -eu
  archive="$PWD/references/dxsdk8/lib/d3dx8-xpsp1.lib"
  out=references/dxsdk8/supp
  mkdir -p "$out"
  for member in jcomapi jdapimin jdapistd jdmarker jdmaster jdtrans \
                png pngerror pngget pngmem pngread pngrio pngrtran pngrutil \
                pngset pngtrans pngwio pngwrite pngwtran pngwutil; do
    llvm-ar p "$archive" "obj\\i386\\${member}.obj" > "$out/$member.obj"
  done
  llvm-ar p "$archive" 'objd\i386\pchamd.obj' > "$out/pchamd.obj"
  llvm-ar p "$archive" 'objd\i386\pchintel.obj' > "$out/pchintel.obj"
  cd "$out"
  llvm-ar xN 2 "$archive" 'objd\i386\pchintel.obj'
  mv 'objd\i386\pchintel.obj' pchintel-2.obj
)
```

CMake checks the XP archive and the two members it extracts itself, and
`cmake/verify-sdk-inputs.cmake` checks every present archive above at
configure. An absent non-XP archive passes that check, so supply it before
linking GoldTL.

## Import libraries

CMake links `lib/ddraw.lib`, `lib/dinput8.lib` and `lib/d3d8.lib` directly.
`llvm-ar t` lists DLL-named members in all three. `dinput8.lib` also contains
`obj\i386\dilib1.obj` through `obj\i386\dilib5.obj`; these archives contain
more than import descriptors alone.

Among the imports forced by
`layout/Europa1400Gold_TL.exe/import-includes.rsp` are the DirectX entries
`__imp__DirectDrawCreateEx@16` and `__imp__Direct3DCreate8@4`. Selecting these
inputs does not establish a matching complete import table. See the
[client comparison commands](../stubs/README.md#compare).

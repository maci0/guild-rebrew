# DirectX archive inputs

T&L links DX8.1 `d3dx8.lib` + VS2003 PSDK ([platform-sdk-inputs.md](platform-sdk-inputs.md)) in `rebrew-project.toml` `external_libs` order. Gold/GoldDE prefer PSDK archives when present, else VC6's, and select `references/dxsdk8/lib/ddraw.lib` (VC6's lacks `DirectDrawEnumerateExA`, which both originals import). CMake never downloads SDKs; T&L configure fails if one is missing, and `cmake/verify-sdk-inputs.cmake` rejects present archives with wrong sizes/hashes.

## Local archives

Ignored under `references/dxsdk8/` (keep unmodified):
- `lib/d3dx8.lib` (T&L): 2,150,226B, SHA-256 `39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28` (DX8.1 `dx81sdk_full.exe` `DXF/DXSDK/lib/d3dx8.lib` = VS2003 `_2759_SDK_DirectX_BLD.common.msm` `d3dx8_lib`).
- `lib/ddraw.lib` (Gold pair): 4,540B, SHA-256 `372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f` (XP SP1 DDK `en_winxp_sp1_ddk.exe` `COMMON/X86DLIB3.CAB` `X86dLIB3_FILE_17`).

Extract in an empty directory outside the checkout (`curl`, `7z`, `cabextract`; never run installers):
```sh
(
  set -eu; checkout=/path/to/guild-rebrew
  curl -fL --proto '=https' -o dx81sdk_full.exe https://archive.org/download/dx81sdk_full/dx81sdk_full.exe
  curl -fL --proto '=https' -o en_winxp_sp1_ddk.exe https://archive.org/download/en_winxp_sp1_ddk.exe/en_winxp_sp1_ddk.exe
  sha256sum -c <<'SUMS'
73f6791e0ae7f8a1d74f71d8ebe517a79c0cbf03fd344424696fd7a3816d2d02  dx81sdk_full.exe
6f3113bd2d9667fe5a1e2e0c3b84dec75f199d7187e7b730c003a07cf5902b6b  en_winxp_sp1_ddk.exe
SUMS
  7z e -olib dx81sdk_full.exe 'DXF/DXSDK/lib/d3dx8.lib'
  7z e -ocab en_winxp_sp1_ddk.exe COMMON/X86DLIB3.CAB && cabextract -d cab -F X86dLIB3_FILE_17 cab/X86DLIB3.CAB && mv cab/X86dLIB3_FILE_17 lib/ddraw.lib
  sha256sum -c <<'SUMS'
39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28  lib/d3dx8.lib
372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f  lib/ddraw.lib
SUMS
  mkdir -p "$checkout/references/dxsdk8/lib" && cp lib/*.lib "$checkout/references/dxsdk8/lib/"
)
```

### DirectInput of German Gold

`GildeGold.exe` carries 3 `0x13/9049` Rich records + 2 unstamped objects from DX7.0 `dinput.lib` (Gold used VS2003; DX8.0 `0x25/8755` fits neither; CMake still uses compiler `DINPUT.lib`). `references/dxsdk7/lib/dinput.lib`: 19,022B, `ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332`; from the checkout root:
```sh
(set -eu; mkdir -p references/dxsdk7/lib
  curl -fL --proto '=https' -o references/dxsdk7/lib/dinput.lib https://archive.org/download/ms-dx70-sdk/Dx7.iso/DXF/lib/dinput.lib
  echo 'ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332  references/dxsdk7/lib/dinput.lib' | sha256sum -c)
```

## Library order

T&L (12 VC6 defaults + libs -> `LIBCMT`, `OLDNAMES`): `kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 winmm ws2_32 mss32 d3d8 d3dx8 dxguid ddraw strmiids dinput8`.

Verified on `Europa1400Gold_TL.exe`: 11 DLLs / 275 imports (order/hints identical); Rich `0x5f/2179` (`uuid`) before `mss32`; `.text` thunks `d3dx8`->`ddraw`->`dinput8` (all 1,379 constrained `d3dx8` parts in order); `.rdata` GUIDs `dxguid`->`strmiids`->`dinput8` (equal distances to LIBCMT); all 179 constrained LIBCMT members in order. Unproven empty slots: `winspool`/`comdlg32`/`shell32`/`oleaut32`/`odbc32`/`odbccp32`; `ddraw` slot from Gold Rich (T&L permits any between `d3dx8` and `dinput8`).

`GildeGold_TL.exe` shares GOLDTL Rich; GOLDTL objects linked with `/OPT:REF` reproduce its imports exactly, so both share sources/libs. Clients link via `msvc-6.0-sp5-crt` for LINK's CRT `qsort` import sort. `itoa`/`strupr`/`strcmpi`/`strnicmp`/`stricmp` route via `OLDNAMES` (T&L's 10 alias records prove it never calls `_itoa`..`_stricmp`; the servers' 6 prove `vfs.c` calls `_strupr`).

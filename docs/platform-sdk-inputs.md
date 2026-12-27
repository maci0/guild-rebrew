# Platform SDK libraries

The German server, both T&L clients and Gold linked their Windows and DirectX
libraries from the Platform SDK subset of Visual Studio .NET 2003, not from VC6's
`VC98\Lib`. The English server links VC6's.
[Evidence](general-knowledge.md#import-libraries) · [T&L library order](directx-inputs.md#library-order) · [Original toolchains](general-knowledge.md#original-toolchains-and-sdks)

These are Microsoft files. Supply them locally under `references/vs2003-psdk/lib/`
(ignored by git); they are not release assets. The T&L clients need all of them. The
German server link (`server_de_dll`, in `cmake/server.cmake`) selects the import
libraries when `references/vs2003-psdk/lib/kernel32.lib` exists (a `BEFORE`
link-directory override); without the local copies it keeps VC6's. Gold and German
Gold (`rebrew_gold_libraries`, in `cmake/clients.cmake`) likewise prefer any matching
archive present under `references/vs2003-psdk/lib/` (and define
`REBREW_GOLD_PSDK_DXGUID` when `dxguid.lib` exists), falling back to VC6 libs such as
`DINPUT.lib` and `LIBC.lib` when absent. `cmake/verify-sdk-inputs.cmake` checks every
present archive at configure (hash and size).

## Local files

| Path | Bytes | SHA-256 | Rich stamp |
| --- | ---: | --- | --- |
| `lib/kernel32.lib` | 191,866 | `4c6f8667c02e990c496b1054429e01f3d7d1160323ac46b7771013ceaa4cb389` | Implib 7.10.2179 |
| `lib/user32.lib` | 141,666 | `8096fb794ee3a86d690f400d9ac7a043a3a047421e46b45bc069efc325473593` | Implib 7.10.2067 |
| `lib/winmm.lib` | 46,562 | `fcee69d2bdcb20e77a88ad30fb73eeda4c08982ca8b3ba857313ec77a1000044` | Implib 7.10.2179 |
| `lib/ws2_32.lib` | 40,366 | `cc8b3c9a60650011c037a38fdafed1d42e52d87e6bf7b53e7ffb78ac6bb77650` | Implib 7.10.2179, one C object 13.10.2179 |
| `lib/advapi32.lib` | 150,732 | `faf95352b1d6070d22334384f7b3be9c5499d8095e00fa9dd9c956f6e019ae6d` | Implib 7.10.2179 |
| `lib/gdi32.lib` | 80,910 | `52afc34ebfb1ee7b699cf3f36da11b963db1a754a725437c48c4c1f082b5041b` | Implib 7.10.2179 |
| `lib/ole32.lib` | 73,416 | `83795e2baf174b00420286efeed81cc775f0305dabbf51f591c43ebcdd420301` | Implib 7.10.2179 |
| `lib/winspool.lib` | 46,702 | `fbcda33ae99535827373ea8d384e541233a0b1a3e2d982b133be7544d244490e` | Implib 7.10.2179 |
| `lib/comdlg32.lib` | 7,220 | `e3011fee53038cf3eed973c9fa86c0ed87e85a58694d982c87266b7c7062a0ce` | Implib 7.10.2179 |
| `lib/shell32.lib` | 116,044 | `79c02c68b7315f5ece8bebcdde88155b448f940f396e3dd9fd031078d8eb78cc` | Implib 7.00.9210, one C object 13.00.9178 |
| `lib/oleaut32.lib` | 84,486 | `3dde229ef75816c1b83a8e664dc50afbec091d766374c754c59db4f023231e8c` | Implib 7.10.2179 |
| `lib/uuid.lib` | 1,371,486 | `91e2caa3832f1574ee317ca53fe3db8b389856d2da5e138a20805ac1399b4bab` | 154 C objects and one C++ object 13.10.2179 |
| `lib/d3d8.lib` | 2,466 | `5f410143bdc4fd43a2de62f03837aae135009952c08a1dfef19dcf2d898e75f7` | Implib 7.00.9210 |
| `lib/dxguid.lib` | 104,752 | `73a147b9ff6e4527e543e9a436cb244adcdae4ad89b89df51a0634f9a8c13682` | one C++ object 13.00.9178 |
| `lib/ddraw.lib` | 4,540 | `6e9e94271645a16f5dee111cf380eaea1dd03bafcfab676d4198cfd7900de036` | Implib 7.00.9210 |
| `lib/strmiids.lib` | 262,536 | `7026a267078cf2a4b98f6b0abaff33cb9a0f2a65a65f98dcbc829dcd2dc74e55` | two C objects 13.00.9178 |
| `lib/dinput8.lib` | 19,978 | `1aefd62d9df8a26aa312817bd98b2fc3340477b238c918fc9edc04f7498a5b34` | Implib 7.00.9210, five C objects 13.00.9178 |

## Extraction

The Windows libraries are in the merge module `_1162_zWin32_b.common.msm`, the DirectX
libraries in `_2759_SDK_DirectX_BLD.common.msm`, both embedded in `vs_setup.msi` on Visual Studio .NET 2003 disc 1 (the installer's
`Vc7\PlatformSDK\Lib`). archive.org serves the installer as a single file from
its disc image (item `vs.-net-2003`, `VS.NET2003_Disc1.iso`, MD5
`4b98090f2e45ac001c8e165298259a04`). Work in an empty directory outside the
checkout and run nothing from it:

```sh
(
  set -eu
  export LC_ALL=C TZ=UTC
  curl -fL --proto '=https' -o vs_setup.msi \
    "https://archive.org/download/vs.-net-2003/VS.NET2003_Disc1.iso/vs_setup.msi"
  sha256sum -c <<'SUMS'
5858121198bc08fc7603c25edc84b2a96d34bc98027dec6f0fcd8330cbd9b7ba  vs_setup.msi
SUMS
  7z x -omsi vs_setup.msi _1162_zWin32_b.common.msm _2759_SDK_DirectX_BLD.common.msm
  sha256sum -c <<'SUMS'
cfba5fa9bfc74796a6f10cc91114d3ab7560af57570acc89c6acf116a806ecc0  msi/_1162_zWin32_b.common.msm
c9dee25722e44d46b8a629e6517021d8d7637d0efaabc4fda3d1376fb10710dc  msi/_2759_SDK_DirectX_BLD.common.msm
SUMS
  7z x -omsm msi/_1162_zWin32_b.common.msm
  7z x -omsm-dx msi/_2759_SDK_DirectX_BLD.common.msm
)
```

The member names carry a component GUID suffix. Copy them to their library names:

| Member | Library |
| --- | --- |
| `Kernel32_Lib.1D186BB7_0E01_4EF7_A17F_6F37CEEEE822` | `kernel32.lib` |
| `User32_Lib.95CE7DF8_A68D_11D2_A852_00C04FC2A854` | `user32.lib` |
| `WinMM_Lib.95CE7E01_A68D_11D2_A852_00C04FC2A854` | `winmm.lib` |
| `WS2_32_Lib.95CE7E07_A68D_11D2_A852_00C04FC2A854` | `ws2_32.lib` |
| `AdvAPI32_Lib.5671A8BE_0CD8_42AB_9777_E3AEA0E078CD` | `advapi32.lib` |
| `Gdi32_Lib.EE6D822F_F27C_44A2_8A2F_707E2C2210B7` | `gdi32.lib` |
| `Ole32_Lib.E720EA89_D136_4D53_90D8_CBD30115B841` | `ole32.lib` |
| `WinSpool_Lib.95CE7E02_A68D_11D2_A852_00C04FC2A854` | `winspool.lib` |
| `ComDlg32_Lib.1F9B3F65_9514_416A_A068_BE7F5852B391` | `comdlg32.lib` |
| `Shell32_Lib.D543F2F1_42B7_4047_83F7_333348DC5255` | `shell32.lib` |
| `OleAut32_Lib.440EE26E_EDA5_46CC_9CA1_2C86652D5A53` | `oleaut32.lib` |
| `Uuid_Lib.95CE7DFA_A68D_11D2_A852_00C04FC2A854` | `uuid.lib` |

In `msm-dx/`, `d3d8_lib`, `dxguid_lib`, `ddraw_lib`, `strmiids_lib` and `dinput8_lib` all
carry the suffix `.B852612B_74FB_4B5A_958E_0094CF155511`.

The Visual Studio .NET 2003 Professional disc 1 (item `X09-46364`) carries a
different `vs_setup.msi` whose merge module holds byte-identical libraries;
its `Vc7\lib\kernel32.lib` is the same file too.

Keep these files unchanged. Matching hints and Rich stamps establish which library
contents the original linker read, not which installation.

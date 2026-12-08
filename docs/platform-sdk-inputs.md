# Platform SDK import libraries

Evidence indicates the German server, both T&L clients and Gold linked their
Windows import libraries from the Platform SDK subset of Visual Studio .NET
2003, not from VC6's `VC98\Lib`. The English server is the exception: it links
VC6's.
[Evidence](general-knowledge.md#import-libraries) · [Original toolchains](general-knowledge.md#original-toolchains-and-sdks)

These are Microsoft files. Supply them locally under `references/vs2003-psdk/lib/`
(ignored by git); they are not release assets. Only the German server link (`server_de_dll`, in
`cmake/server.cmake`) selects them, when `references/vs2003-psdk/lib/kernel32.lib` exists (a
`BEFORE` link-directory override); without the local copies it keeps VC6's. No other target selects
them yet, even though the hints match both T&L clients and Gold -- those links still resolve the
import libraries through the toolchain image. `cmake/verify-sdk-inputs.cmake`
checks every present archive at configure (hash and size) and passes when absent.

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

## Extraction

The libraries are in the merge module `_1162_zWin32_b.common.msm`, embedded in
`vs_setup.msi` on Visual Studio .NET 2003 disc 1 (the installer's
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
  7z x -omsi vs_setup.msi _1162_zWin32_b.common.msm
  sha256sum -c <<'SUMS'
cfba5fa9bfc74796a6f10cc91114d3ab7560af57570acc89c6acf116a806ecc0  msi/_1162_zWin32_b.common.msm
SUMS
  7z x -omsm msi/_1162_zWin32_b.common.msm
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

The Visual Studio .NET 2003 Professional disc 1 (item `X09-46364`) carries a
different `vs_setup.msi` whose merge module holds byte-identical libraries;
its `Vc7\lib\kernel32.lib` is the same file too.

Keep these files unchanged. Matching hints and Rich stamps do not establish
which installation the original linker read; they establish which library
contents it read.

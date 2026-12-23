# GOLD hicolor palette pool

Generated from [`data/engine3d/d3-gold-hicolor-palette-pool.json`](../../data/engine3d/d3-gold-hicolor-palette-pool.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md) / [Texture bank reload and shutdown](d3-texture-bank-reload.md)

GOLD only. Software mode 8-bit textures share 256-color palettes. Each pool entry (0x308 bytes in d3_HiColorTextureBank) holds a 0x8200-byte shade table, the RGB list and a free color count starting at 256. d3_AllocateTexturePalette puts a texture's colors into the first entry with room for the colors it does not already have, opens a new entry when none fits, and fails when the pool is full. d3_InitTextureStorage sets the capacity; d3_ReleaseAllRenderTextures frees all entries.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-hicolor-palette-pool)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 13 | `d3_HiColorTextureCount (0xfb91b0) against d3_HiColorTextureCapacity (0xfb9078)` |

Reviewed: a second reader compared every transition with the code.

![GOLD hicolor palette pool](../../svg/engine3d/d3-gold-hicolor-palette-pool.svg)

```mermaid
stateDiagram-v2
    state "No palettes" as s0
    state "Palettes in use" as s1
    state "Pool full" as s2
    state "Entry opened" as s3
    [*] --> s0
    s0 --> s0: init
    s1 --> s0: init
    s2 --> s0: init
    s0 --> s3: allocate
    s1 --> s1: allocate [fits_existing]
    s1 --> s3: allocate
    s2 --> s2: allocate [too_many]
    s2 --> s2: allocate [fits_existing]
    s2 --> s2: allocate
    s3 --> s2: [count == capacity]
    s3 --> s1
    s1 --> s0: release-all
    s2 --> s0: release-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No palettes |  | initial | No palette entry is in use. |  |
| Palettes in use |  | normal | Some entries hold colors and new entries can still be opened. |  |
| Pool full |  | normal | count equals capacity. A texture whose color count exceeds the free count read at entry[count] gets 0; one that passes that check but fits no open entry opens an entry past the end of the bank. |  |
| Entry opened |  | choice | A new entry was added and the pool state is recomputed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No palettes | init |  | No palettes | The bank is allocated with 0x308 bytes per entry and the count is cleared. | `count = 0` |  | `d3_InitTextureStorage.c:31` |
| 1 | Palettes in use | init |  | No palettes | Storage is set up again and the count is cleared. | `count = 0` |  | `d3_InitTextureStorage.c:31` |
| 2 | Pool full | init |  | No palettes | Storage is set up again and the count is cleared. | `count = 0` |  | `d3_InitTextureStorage.c:31` |
| 3 | No palettes | allocate |  | Entry opened | The first texture opens entry 0 with a new shade table; with fewer than 256 colors black is added first. | `count++` | `m_alloc` `d3_AddPaletteColor` | `0x0045ff60` |
| 4 | Palettes in use | allocate | `fits_existing` | Palettes in use | The texture's missing colors are appended to the first entry with room; colors already present are reused. |  | `d3_AddPaletteColor` | `0x0045ff60` |
| 5 | Palettes in use | allocate |  | Entry opened | No entry has room, so a new entry is opened for the texture. | `count++` | `m_alloc` `d3_AddPaletteColor` | `0x0045ff60` |
| 6 | Pool full | allocate | `too_many` | Pool full | The pool is full and the early check fails, so the texture gets no palette. | returns `0` |  | `d3_LerpRangeInt.c:85` |
| 7 | Pool full | allocate | `fits_existing` | Pool full | The colors fit an existing entry and are added there. |  | `d3_AddPaletteColor` | `0x0045ff60` |
| 8 | Pool full | allocate |  | Pool full | The early check passed but no open entry has room: a new entry is opened at index capacity, one past the bank, and the count grows beyond the capacity. | `count++` | `m_alloc` `d3_AddPaletteColor` | `0x0045ff60` |
| 9 | Entry opened | automatic | `count == capacity` | Pool full | The last entry of the bank was opened. |  |  | `d3_LerpRangeInt.c:138` |
| 10 | Entry opened | automatic |  | Palettes in use | Entries remain for later textures. |  |  | `d3_LerpRangeInt.c:138` |
| 11 | Palettes in use | release-all |  | No palettes | Each entry's shade table is freed, then the bank, and the count is reset. | `count = 0` |  | `d3_ReleaseAllRenderTextures.c:30` |
| 12 | Pool full | release-all |  | No palettes | Each entry's shade table is freed, then the bank, and the count is reset. | `count = 0` |  | `d3_ReleaseAllRenderTextures.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_InitTextureStorage(hicol) | Texture storage is set up; the palette bank is allocated with capacity entries and the count reset. |
| `allocate` | d3_AllocateTexturePalette(colors, n, remap) | d3_AddRefTexture loads a software texture and needs palette indexes for its compacted colors. |
| `release-all` | d3_ReleaseAllRenderTextures | All textures are released; each entry's shade table and then the bank are freed and the count reset. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0.. | Palette entries in use (d3_HiColorTextureCount). |
| `capacity` | input | int | 4 | 0.. | Palette entries the bank can hold, the hicol argument of d3_InitTextureStorage. |
| `fits_existing` | input | bool | 0 |  | Some entry has at least as many free colors as the texture has colors that entry lacks. |
| `too_many` | input | bool | 0 |  | The texture's color count exceeds the free count read at entry[count] (the first unused entry). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_AllocateTexturePalette` | native disassembly | SIZE_MISMATCH | GOLD `0x0045ff60` | [`d3_LerpRangeInt.c`](../../../../src/Develop/Units/d3/d3_LerpRangeInt.c) |
| `d3_AddPaletteColor` | native disassembly | NEAR_MATCHING | GOLD `0x0045fe00` | [`d3_LerpRangeInt.c`](../../../../src/Develop/Units/d3/d3_LerpRangeInt.c) |
| `d3_InitTextureStorage` | C source | RELOC | GOLD `0x0045fa70` | [`d3_InitTextureStorage.c`](../../../../src/Develop/Units/d3/d3_InitTextureStorage.c) |
| `d3_ReleaseAllRenderTextures` | C source | RELOC | GOLD `0x0045fcf0` | [`d3_ReleaseAllRenderTextures.c`](../../../../src/Develop/Units/d3/d3_ReleaseAllRenderTextures.c) |

## Notes

- The full check (d3_LerpRangeInt.c:83) reads the free count of entry[count], the first entry not yet opened, not of an open entry. When it passes on a full pool and no open entry fits, the code opens entry[capacity], one past the bank. The native code (0x0045ff60) does the same.
- The search counts matches over every pair of texture color and entry color, so duplicate colors in the entry raise the match count.
- d3_AddPaletteColor stores the packed color and 63 shade levels (lerp from black) for each new color and decrements the free count at entry+0x304.
- d3_AllocateTexturePalette and d3_AddPaletteColor were read from native code (0x0045ff60, 0x0045fe00); both follow the C bodies.

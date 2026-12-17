# GOLD floor tile texture cache

Generated from [`data/engine3d/d3-gold-floor-tile-cache.json`](../../data/engine3d/d3-gold-floor-tile-cache.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Floor tile texture build (GOLD)](d3-gold-floor-tile-texture-build.md)

GOLD only. Blended floor tile textures (*fltx1, *fltx2, *fltx4) are kept in a fixed array of 68-byte entries keyed by the CRC32 of the 5x5 texture layer patch plus the scene context index. A request first looks for an entry with the same extent and key and refreshes its use tick; on a miss it takes the first entry without a texture, or else the least recently used one, and builds the tile into it. Changing texture resolution, quality, hardware mode or the floor resets every entry.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-floor-tile-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 10 | `entries with texture != 0 in *0x63374c against capacity 0x633744` |

Reviewed: a second reader compared every transition with the code.

![GOLD floor tile texture cache](../../svg/engine3d/d3-gold-floor-tile-cache.svg)

```mermaid
stateDiagram-v2
    state "Not allocated" as s0
    state "Empty entries left" as s1
    state "All entries hold textures" as s2
    state "Entry filled" as s3
    [*] --> s0
    s0 --> s1: init [capacity ＞ 0]
    s1 --> s1: request [hit]
    s2 --> s2: request [hit]
    s1 --> s3: request
    s2 --> s2: request [older]
    s2 --> s2: request
    s3 --> s2: [filled ≥ capacity]
    s3 --> s1
    s1 --> s1: reset
    s2 --> s1: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not allocated |  | initial | The floor tile renderer has not been set up. |  |
| Empty entries left |  | normal | At least one entry has no texture, so a miss fills it without evicting anything. |  |
| All entries hold textures |  | normal | A miss must reuse the least recently used entry. |  |
| Entry filled |  | choice | A new texture was placed in an empty entry and the cache state is recomputed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not allocated | init | `capacity > 0` | Empty entries left | 68 bytes per entry are allocated; texture, tick, extent and patch are cleared. | `filled = 0` | `m_alloc` `d3_BuildFloorBlendWeights` | `0x0043f1a3` |
| 1 | Empty entries left | request | `hit` | Empty entries left | The same patch was built before; its entry gets the current tick and its texture is returned. |  |  | `0x0043fbf2` |
| 2 | All entries hold textures | request | `hit` | All entries hold textures | The same patch was built before; its entry gets the current tick and its texture is returned. |  |  | `0x0043fbf2` |
| 3 | Empty entries left | request |  | Entry filled | Miss: the first entry without a texture is stamped, gets the patch, key and position, and a new texture named after the extent. | `filled++` | `d3_AcquireFloorTextureCacheSlot` `d3_CreateHardwareTexture` | `d3_AcquireFloorTextureCacheSlot.c:18` |
| 4 | All entries hold textures | request | `older` | All entries hold textures | Miss on a full cache: the entry with the oldest tick is taken, its texture's +0x58 is cleared and the texture is renamed and refilled for the new patch. |  | `d3_AcquireFloorTextureCacheSlot` | `d3_AcquireFloorTextureCacheSlot.c:27` |
| 5 | All entries hold textures | request |  | All entries hold textures | Every entry was used in this tick, so no texture is returned for the tile. | returns `0` |  | `d3_AcquireFloorTileTexture.c:95` |
| 6 | Entry filled | automatic | `filled >= capacity` | All entries hold textures | The last empty entry was filled. |  |  | `d3_AcquireFloorTextureCacheSlot.c:18` |
| 7 | Entry filled | automatic |  | Empty entries left | Empty entries remain. |  |  | `d3_AcquireFloorTextureCacheSlot.c:18` |
| 8 | Empty entries left | reset |  | Empty entries left | Every * texture is released until unreferenced, every entry is cleared, and all floors are marked dirty so tiles are requested again. | `filled = 0` | `d3_ReleaseSceneResourceRef` `d3_InvalidateFloorChunks` | `d3_ResetFloorTileCache.c:16` |
| 9 | All entries hold textures | reset |  | Empty entries left | Every * texture is released until unreferenced, every entry is cleared, and all floors are marked dirty so tiles are requested again. | `filled = 0` | `d3_ReleaseSceneResourceRef` `d3_InvalidateFloorChunks` | `d3_ResetFloorTileCache.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_InitFloorTileCache(count) | The floor tile renderer is set up; the entry array is allocated with every entry empty and the blend weight tables built. |
| `request` | d3_AcquireFloorTileTexture | Floor drawing needs the blended texture for one tile patch. |
| `reset` | d3_ResetFloorTileCache | Texture resolution, quality or hardware mode changed, a floor texture layer was rebuilt, or the floor was destroyed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `filled` | internal | int | 0 | 0.. | Entries that hold a texture. The game keeps no counter; it scans for texture == 0. |
| `capacity` | input | int | 4 | 0.. | Number of entries, the count passed to d3_InitFloorTileCache by d3_InitFloorTileRenderer. |
| `hit` | input | bool | 0 |  | An entry with a texture has the requested extent (+8) and key (+0xc). |
| `older` | input | bool | 1 |  | Some entry was last used before the current tick (0x63343c). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_InitFloorTileCache` | native disassembly | SIZE_MISMATCH | GOLD `0x0043f180` | [`d3_InitFloorTileCache.c`](../../../../src/Develop/Units/d3/d3_InitFloorTileCache.c) |
| `d3_FindFloorTileCacheEntry` | native disassembly | SIZE_MISMATCH | GOLD `0x0043fb00` | [`d3_FindFloorTileCacheEntry.c`](../../../../src/Develop/Units/d3/d3_FindFloorTileCacheEntry.c) |
| `d3_AcquireFloorTextureCacheSlot` | C source | EXACT | GOLD `0x0043faa0` | [`d3_AcquireFloorTextureCacheSlot.c`](../../../../src/Develop/Units/d3/d3_AcquireFloorTextureCacheSlot.c) |
| `d3_AcquireFloorTileTexture` | C source | RELOC | GOLD `0x0043fc10` | [`d3_AcquireFloorTileTexture.c`](../../../../src/Develop/Units/d3/d3_AcquireFloorTileTexture.c) |
| `d3_ResetFloorTileCache` | C source | RELOC | GOLD `0x0043f990` | [`d3_ResetFloorTileCache.c`](../../../../src/Develop/Units/d3/d3_ResetFloorTileCache.c) |

## Notes

- Entry layout: +0 texture, +4 last use tick, +8 extent, +0xc key, +0x10 arg6, +0x14 x, +0x18 y, +0x1c texture size, +0x20 extent, +0x24 5x5 patch, +0x40 built flag (cleared on fill).
- The key is vfs_CalcCrc32 of the patch plus d3_CurrentContextIndex (0x633444), so the same patch in another scene context gets its own entry.
- An entry's texture records its entry at texture+0x4c (d3_AcquireFloorTileTexture.c:91).
- d3_InitFloorTileCache and d3_FindFloorTileCacheEntry were read from native code (0x0043f180, 0x0043fb00); both follow the C bodies. Native init stores the 16-bit row blitter 0x43ed70 and replaces it with 0x43eab0 when byte 0x631220 is 0.

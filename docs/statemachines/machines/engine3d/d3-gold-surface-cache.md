# GOLD render surface cache

Generated from [`data/engine3d/d3-gold-surface-cache.json`](../../data/engine3d/d3-gold-surface-cache.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md) / [Texture bank reload and shutdown](d3-texture-bank-reload.md)

GOLD only. A pool of 20-byte slots keeps the Direct3D surfaces of released * render textures (floor tiles) so a new texture of the same width and format can take them instead of creating new ones. Released surfaces are stored in the first free slot, or in place of the oldest slot when the pool is full; a request takes a matching slot or creates a new surface. The pool is created by d3_InitTextureStorage and emptied by d3_ReleaseAllRenderTextures.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-surface-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 14 | `g_fb907c (slots in use) against g_fb9080 (capacity)` |

Reviewed: a second reader compared every transition with the code.

![GOLD render surface cache](../../svg/engine3d/d3-gold-surface-cache.svg)

```mermaid
stateDiagram-v2
    state "No cache" as s0
    state "Free slots left" as s1
    state "All slots used" as s2
    state "Count changed" as s3
    [*] --> s0
    s0 --> s1: init [capacity ＞ 0]
    s0 --> s0: init
    s0 --> s0: store
    s1 --> s3: store
    s2 --> s2: store [older_slot]
    s2 --> s2: store
    s1 --> s3: acquire [used ＞ 0 && match]
    s2 --> s3: acquire [match]
    s1 --> s1: acquire
    s2 --> s2: acquire
    s3 --> s2: [used == capacity]
    s3 --> s1
    s1 --> s0: shutdown
    s2 --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No cache |  | initial | No slot array exists; released surfaces are destroyed at once. |  |
| Free slots left |  | normal | At least one slot is empty, so a released surface can be kept. |  |
| All slots used |  | normal | Every slot holds a surface; a new released surface replaces the oldest one. |  |
| Count changed |  | choice | The number of used slots changed and the pool state is recomputed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No cache | init | `capacity > 0` | Free slots left | The slot array is allocated with 20 bytes per slot and all slots empty. | `used = 0` |  | `d3_InitSurfaceCache.c:26` |
| 1 | No cache | init |  | No cache | A capacity of 0 leaves the slot pointer at 0, so nothing is cached. | `used = 0` |  | `d3_InitSurfaceCache.c:29` |
| 2 | No cache | store |  | No cache | Without a slot array the capacity is 0, which equals the used count, so the full-pool path finds no slot and the released texture's two interfaces are released at once. |  |  | `0x0045f7df` |
| 3 | Free slots left | store |  | Count changed | The released surface goes into the first slot with width 0, stamped with the current tick. | `used++` | `d3_StoreSurfaceCacheSlot` | `0x0045f82c` |
| 4 | All slots used | store | `older_slot` | All slots used | The pool is full: the slot with the oldest tick below the current one releases its surfaces and takes the new one. |  | `d3_StoreSurfaceCacheSlot` | `0x0045f7c7` |
| 5 | All slots used | store |  | All slots used | Every slot was filled in the current tick, so the released texture's two interfaces are released instead of cached. |  |  | `0x0045f7df` |
| 6 | Free slots left | acquire | `used > 0 && match` | Count changed | A matching cached surface is handed to the texture, its slot width is cleared and the palette set. | `used--` | `d3d_SetTexturePaletteAndColorKey` | `0x0045f931` |
| 7 | All slots used | acquire | `match` | Count changed | A matching cached surface is reused, which frees one slot. | `used--` | `d3d_SetTexturePaletteAndColorKey` | `0x0045f931` |
| 8 | Free slots left | acquire |  | Free slots left | No cached surface fits, so a new square texture is created. |  | `d3_AllocTextureSurface` | `0x0045f924` |
| 9 | All slots used | acquire |  | All slots used | No cached surface fits, so a new square texture is created. |  | `d3_AllocTextureSurface` | `0x0045f924` |
| 10 | Count changed | automatic | `used == capacity` | All slots used | The last empty slot was filled. |  |  | `d3_InitSurfaceCache.c:125` |
| 11 | Count changed | automatic |  | Free slots left | Empty slots remain. |  |  | `d3_InitSurfaceCache.c:125` |
| 12 | Free slots left | shutdown |  | No cache | Every filled slot releases its two interfaces, the slot array is freed and capacity and count are reset. | `used = 0` |  | `d3_InitSurfaceCache.c:48` |
| 13 | All slots used | shutdown |  | No cache | Every filled slot releases its two interfaces, the slot array is freed and capacity and count are reset. | `used = 0` |  | `d3_InitSurfaceCache.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_InitSurfaceCache(capacity) | Texture storage is set up for a new device or quality setting. |
| `store` | d3_EvictOrCacheSurface(texture) | A * render texture with both surface interfaces loses its last reference while surfaces are enabled (byte 0x633450). |
| `acquire` | d3_AcquireCachedSurface(texture) | A floor tile texture needs a surface (d3_EnsureTextureSurface in hardware mode with bit 4 of texture+0x68). |
| `shutdown` | d3_ShutdownSurfaceCache | All render textures are released; every cached surface is released and the slot array freed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `used` | internal | int | 0 | 0.. | Slots holding a cached surface (g_fb907c). |
| `capacity` | input | int | 4 | 0.. | Number of slots, the mode argument passed by d3_InitTextureStorage (g_fb9080). |
| `older_slot` | input | bool | 1 |  | A filled slot was stored before the current tick, so it can be replaced. |
| `match` | input | bool | 0 |  | A filled slot has the requested width and the same format bits (bit 2 of texture+0x68, or byte 0xfe7a0d says formats are compatible) and the same bit 3. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_InitSurfaceCache` | C source | RELOC | GOLD `0x0045f600` | [`d3_InitSurfaceCache.c`](../../../../src/Develop/Units/d3/d3_InitSurfaceCache.c) |
| `d3_ShutdownSurfaceCache` | C source | RELOC | GOLD `0x0045f640` | [`d3_InitSurfaceCache.c`](../../../../src/Develop/Units/d3/d3_InitSurfaceCache.c) |
| `d3_StoreSurfaceCacheSlot` | C source | RELOC | GOLD `0x0045f6c0` | [`d3_InitSurfaceCache.c`](../../../../src/Develop/Units/d3/d3_InitSurfaceCache.c) |
| `d3_EvictOrCacheSurface` | native disassembly | NEAR_MATCHING | GOLD `0x0045f780` | [`d3_InitSurfaceCache.c`](../../../../src/Develop/Units/d3/d3_InitSurfaceCache.c) |
| `d3_AcquireCachedSurface` | native disassembly | SIZE_MISMATCH | GOLD `0x0045f8c0` | [`d3_InitSurfaceCache.c`](../../../../src/Develop/Units/d3/d3_InitSurfaceCache.c) |
| `d3_ReleaseSceneResourceData` | C source | RELOC | GOLD `0x0045fb40` | [`d3_ReleaseSceneResourceData.c`](../../../../src/Develop/Units/d3/d3_ReleaseSceneResourceData.c) |
| `d3_EnsureTextureSurface` | C source | RELOC |  | [`d3_EnsureTextureSurface.c`](../../../../src/Develop/Units/d3/d3_EnsureTextureSurface.c) |

## Notes

- Slot layout: +0 surface interface, +4 second interface, +8 width (0 = empty), +0xc store tick (0x63343c), +0x10 format bit (texture+0x68 bit 2), +0x11 bit 3 of texture+0x68. Slot array 0x633f08.
- d3_ReleaseSceneResourceData (d3_ReleaseSceneResourceData.c:10) only stores a texture whose name starts with '*' and that has both interfaces, and only while surfaces are enabled.
- When the pool is not full but no slot has width 0 (lines 147 to 160), the released surfaces are neither cached nor released; with consistent bookkeeping this branch is not reached.
- d3_EvictOrCacheSurface and d3_AcquireCachedSurface were read from native code (0x0045f780, 0x0045f8c0); both follow the C bodies.

# Floor tile texture build (GOLD)

Generated from [`data/engine3d/d3-gold-floor-tile-texture-build.json`](../../data/engine3d/d3-gold-floor-tile-texture-build.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

GOLD d3_BuildFloorTileTextures prepares the ground textures of the terrain tiles. A texture is drawn into its surface once (built flag at description +0x40) and handed to the texture cache once (bit 0x80 of resource +0x68).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-floor-tile-texture-build)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 7 | `description +0x40 (built), resource +0x68 bit 0x80 (cached)` |

Reviewed: a second reader compared every transition with the code.

![Floor tile texture build (GOLD)](../../svg/engine3d/d3-gold-floor-tile-texture-build.svg)

```mermaid
stateDiagram-v2
    state "Surface not drawn" as s0
    state "Surface drawn" as s1
    state "Drawn and cached" as s2
    [*] --> s0
    s0 --> s0: build-pass [!gate]
    s0 --> s0: build-pass [!lock_ok]
    s0 --> s1: build-pass [lock_ok && mipmaps]
    s0 --> s1: build-pass [lock_ok && !mipmaps]
    s1 --> s2: [!cached_bit]
    s1 --> s2
    s2 --> s2: build-pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Surface not drawn | `0` | initial | The tile texture has no pixels yet; the ground would show an empty texture. |  |
| Surface drawn |  | choice | The tile picture is in the surface; the cache bit decides whether the texture still has to be handed to the cache. |  |
| Drawn and cached |  | normal | The texture can be used for drawing the ground. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Surface not drawn | build-pass | `!gate` | Surface not drawn | Without floor textures or without a camera the pass does nothing. |  |  | `0x00446190` |
| 1 | Surface not drawn | build-pass | `!lock_ok` | Surface not drawn | The surface cannot be locked: nothing is drawn and the built flag stays clear, so the next pass tries again, but the texture is still handed to the cache once if bit 0x80 is not yet set. | `cached_bit = 1` | `d3_AcquireFloorTileTexture` `d3_EnsureTextureSurface` `d3_LockSurface` `d3_PrecacheTexture` | `0x004462e3` |
| 2 | Surface not drawn | build-pass | `lock_ok && mipmaps` | Surface drawn | A surface is created if missing, locked (0x004462d9), the tile picture is blitted in at the detail step of the tile, the surface is unlocked (0x004462f3) and, because floor mipmapping is on, the mip chain is built (0x0044630a). |  | `d3_AcquireFloorTileTexture` `d3_EnsureTextureSurface` `d3_LockSurface` `d3_BlitFloorTileCells` `d3_UnlockSurface` `d3_BuildTextureMipMaps` | `0x00446316` |
| 3 | Surface not drawn | build-pass | `lock_ok && !mipmaps` | Surface drawn | A surface is created if missing, locked (0x004462d9), the tile picture is blitted in at the detail step of the tile and the surface is unlocked (0x004462f3); with floor mipmapping off no mip chain is built. |  | `d3_AcquireFloorTileTexture` `d3_EnsureTextureSurface` `d3_LockSurface` `d3_BlitFloorTileCells` `d3_UnlockSurface` | `0x00446316` |
| 4 | Surface drawn | automatic | `!cached_bit` | Drawn and cached | First use: the texture is precached and bit 0x80 marks it so this happens once. | `cached_bit = 1` | `d3_PrecacheTexture` | `0x0044632a` |
| 5 | Surface drawn | automatic |  | Drawn and cached | The texture was precached earlier. |  |  | `0x00446337` |
| 6 | Drawn and cached | build-pass |  | Drawn and cached | Later passes skip a texture that is drawn and cached. |  |  | `0x00446180` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `build-pass` | d3_BuildFloorTileTextures(floor) | The floor code walks the tile textures of a floor to make them drawable. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `gate` | input | bool | 1 |  | The floor texture global at 0x00633450 and an active camera both exist. |
| `mipmaps` | input | bool | 0 |  | Floor texture mode byte at 0x0063373c (see d3-floor-texture-mode). |
| `lock_ok` | input | bool | 1 |  | d3_LockSurface returned the surface bits (0x004462e1). |
| `cached_bit` | internal | bool | 0 |  | Bit 0x80 of resource +0x68. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_BuildFloorTileTextures` | native disassembly | SIZE_MISMATCH | GOLD `0x00446180` | [`d3_BuildFloorTileTextures.c`](../../../../src/Develop/Units/d3/d3_BuildFloorTileTextures.c) |

## Sub-machines

- [GOLD floor tile texture cache](d3-gold-floor-tile-cache.md): GOLD only. Blended floor tile textures (*fltx1, *fltx2, *fltx4) are kept in a fixed array of 68-byte entries keyed by the CRC32 of the 5x5 texture layer patch plus the scene context index. A request first looks for an entry with the same extent and key and refreshes its use tick; on a miss it takes the first entry without a texture, or else the least recently used one, and builds the tile into it. Changing texture resolution, quality, hardware mode or the floor resets every entry.

## Notes

- Read from Europa1400Gold.exe 0x00446180; the C body is a STUB. The detail step comes from tile +0x5e, or when that is 0 from bits 0x1c of the floor render flags (shifted right by 2), else 1.
- What clears the built flag again (for example a floor texture reload) is outside this function.
- The pass first calls d3_UpdateFloorChunkLods (0x004461c2, STUB in C) and then walks 8 x 8 floor chunks; in each it asks d3_AcquireFloorTileTexture (0x00446297) for the texture of every tile at the detail step and skips a result that is null or whose name does not start with '*' (0x004462a9). The surface is created by d3_EnsureTextureSurface(texture) when texture +0x60 is null (0x004462cb), locked with flags 0x20, and the picture is copied by one call to d3_BlitFloorTileCells(locked bits, description +0x10) (0x004462ea, RELOC); the copy loop lives in that function. The return value is the number of textures drawn in this pass.
- The built flag sits in the texture description (+0x4c, then +0x40) and the cache bit in the texture resource; a texture whose description is already built skips the drawing and only goes through the cache check (0x004462ba to 0x0044631f).

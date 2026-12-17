# Texture bank reload and shutdown

Generated from [`data/engine3d/d3-texture-bank-reload.json`](../../data/engine3d/d3-texture-bank-reload.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

The texture bank is an array of texture slots. Scene loading and graphics option changes reload the surface of every referenced slot and report progress; d3_ShutdownTextures releases every reference and clears the bank.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-texture-bank-reload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Texture bank reload and shutdown](../../svg/engine3d/d3-texture-bank-reload.svg)

```mermaid
stateDiagram-v2
    state "Bank in use" as s0
    state "Reloading surfaces" as s1
    state "Bank cleared" as s2
    [*] --> s0
    s0 --> s1: reload [slots ＞ 0]
    s0 --> s0: reload
    s2 --> s1: reload [slots ＞ 0]
    s2 --> s2: reload
    s1 --> s1: next [done + 1 ＜ slots]
    s1 --> s0: next
    s0 --> s2: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bank in use |  | initial | Textures are registered and their surfaces are in video memory. This is the normal state while a scene is shown. |  |
| Reloading surfaces |  | normal | Each eligible slot goes through d3_LoadTextureSurface, then the callback gets (1, done, total). |  |
| Bank cleared |  | normal | All references released, bank memory zeroed, d3_TextureCount and d3_NextTextureId 0, scroll offsets 0, scroll tick = gm_GameTicks. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bank in use | reload | `slots > 0` | Reloading surfaces | There are textures in use: start reloading them one by one, with the total reported so the loading bar can be scaled. | `done = 0`<br>`total = has_callback ? slots : 0` |  | `d3_ReloadSceneTextureSurfaces.c:39` |
| 1 | Bank in use | reload |  | Bank in use | No texture qualifies for a reload: the call ends at once. | `reset_state = 0` |  | `d3_ReloadSceneTextureSurfaces.c:50` |
| 2 | Bank cleared | reload | `slots > 0` | Reloading surfaces | Textures were registered again after the wipe (by scene loading, outside this machine), so their surfaces are reloaded one by one. | `done = 0`<br>`total = has_callback ? slots : 0` |  | `d3_ReloadSceneTextureSurfaces.c:39` |
| 3 | Bank cleared | reload |  | Bank cleared | No slot qualifies in a cleared bank. | `reset_state = 0` |  | `d3_ReloadSceneTextureSurfaces.c:50` |
| 4 | Reloading surfaces | next | `done + 1 < slots` | Reloading surfaces | More slots remain: reload the next one and advance the loading bar. | `done++` | `d3_LoadTextureSurfaceTl` | `d3_ReloadSceneTextureSurfaces.c:43` |
| 5 | Reloading surfaces | next |  | Bank in use | The last slot is reloaded: the bank is usable again. | `done++`<br>`reset_state = 0` | `d3_LoadTextureSurfaceTl` | `d3_ReloadSceneTextureSurfaces.c:50` |
| 6 | Bank in use | shutdown |  | Bank cleared | Every texture reference is released and the bank is wiped, as done when the 3D engine shuts down. | `reset_state = 0` | `d3_ReleaseTexture` | `0x0045c1c8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reload` | d3_ReloadSceneTextureSurfaces(cb) / d3_ReloadAllTextures(selector, cb) | A scene load or a changed graphics option requires all texture surfaces to be created again. |
| `next` | Next slot | One slot has been reloaded; the loading screen progress callback is told. |
| `shutdown` | d3_ShutdownTextures() | The engine shuts down or the scene is torn down, and all textures are released. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slots` | input | int | 3 | 0..8 | Slots with level > 0 and without flag bit 1. |
| `has_callback` | input | bool | 1 |  | A progress callback was passed. |
| `done` | internal | int | 0 |  | Slots reloaded so far in this pass. |
| `total` | output | int | 0 |  | Total reported to the callback. |
| `reset_state` | output | int | 0 |  | d3_TextureReloadResetState. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ReloadSceneTextureSurfaces` | C source | RELOC | GOLDTL `0x0045cfa0` | [`d3_ReloadSceneTextureSurfaces.c`](../../../../src/Develop/Units/d3/d3_ReloadSceneTextureSurfaces.c) |
| `d3_ReloadAllTextures` | C source | RELOC | GOLD `0x00461080` | [`d3_ReloadAllTextures.c`](../../../../src/Develop/Units/d3/d3_ReloadAllTextures.c) |
| `d3_ShutdownTextures` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0045c110` | [`d3_ShutdownTextures.c`](../../../../src/Develop/Units/d3/d3_ShutdownTextures.c) |

## Sub-machines

- [GOLD hicolor palette pool](d3-gold-hicolor-palette-pool.md): GOLD only. Software mode 8-bit textures share 256-color palettes. Each pool entry (0x308 bytes in d3_HiColorTextureBank) holds a 0x8200-byte shade table, the RGB list and a free color count starting at 256. d3_AllocateTexturePalette puts a texture's colors into the first entry with room for the colors it does not already have, opens a new entry when none fits, and fails when the pool is full. d3_InitTextureStorage sets the capacity; d3_ReleaseAllRenderTextures frees all entries.
- [GOLD render surface cache](d3-gold-surface-cache.md): GOLD only. A pool of 20-byte slots keeps the Direct3D surfaces of released * render textures (floor tiles) so a new texture of the same width and format can take them instead of creating new ones. Released surfaces are stored in the first free slot, or in place of the oldest slot when the pool is full; a request takes a matching slot or creates a new surface. The pool is created by d3_InitTextureStorage and emptied by d3_ReleaseAllRenderTextures.

## Notes

- d3_TextureReloadResetState is only ever written 0 in the reconstructed sources (these three functions); no writer of a nonzero value was found, so its meaning is open.
- GOLD d3_ReloadAllTextures (0x00461080) is the same loop with an extra selector argument passed to d3_LoadTextureSurface. Slot size is 0x80 in GOLD and 0x70 in GOLDTL.
- d3_ShutdownTextures is SIZE_MISMATCH in C; the release loop (while reference count at +0x40 > 0) and the eight global resets were read from GOLDTL bytes 0x0045c127 to 0x0045c1c8.
- The shutdown zeroes every slot, so a reload of a cleared bank finds no eligible slot unless textures were registered again; with slots = 0 the bank stays empty.

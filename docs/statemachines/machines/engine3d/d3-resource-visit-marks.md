# Resource visit marks for memory count and precache

Generated from [`data/engine3d/d3-resource-visit-marks.json`](../../data/engine3d/d3-resource-visit-marks.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

Models, animations and texture slots carry a one-bit visit mark so that a walk over the scene counts or precaches each shared resource once. A pass starts by clearing the marks (d3_ResetMemoryCountFlags for memory counts, a bank loop for precache); each visit then acts only on an unmarked resource and marks it. The marks are model+0x2a1 bit 0, animation byte +0x16a, and texture flag bit 0x40 at +0x54 (GOLD precache: bit 0x80 at +0x68).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-resource-visit-marks)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 5 | `model[0x2a1] & 1, anim[0x16a], texture flags & 0x40 (GOLD & 0x80)` |

Reviewed: a second reader compared every transition with the code.

![Resource visit marks for memory count and precache](../../svg/engine3d/d3-resource-visit-marks.svg)

```mermaid
stateDiagram-v2
    state "Not yet visited" as s0
    state "Visited" as s1
    [*] --> s0
    s0 --> s1: visit
    s1 --> s1: visit
    s1 --> s0: start-pass [!keep]
    s1 --> s1: start-pass [keep]
    s0 --> s0: start-pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not yet visited |  | initial | The resource has not been counted or precached in the current pass. |  |
| Visited |  | normal | The resource was counted or precached already; further visits in this pass add nothing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not yet visited | visit |  | Visited | The first object using the resource adds its size or precaches it, and the mark is set. | `counted++` |  | `d3_GetMeshMemorySize.c:25` |
| 1 | Visited | visit |  | Visited | Another object shares the resource; it returns size 0 or skips the precache. |  |  | `d3_GetMeshMemorySize.c:19` |
| 2 | Visited | start-pass | `!keep` | Not yet visited | A new pass clears the mark of every model, animation or texture slot whose kind is not kept. | `counted = 0` |  | `d3_ResetMemoryCountFlags.c:22` |
| 3 | Visited | start-pass | `keep` | Visited | The caller keeps this kind's marks, so resources counted by an earlier step of the same query are not counted again. |  |  | `d3_ResetMemoryCountFlags.c:20` |
| 4 | Not yet visited | start-pass |  | Not yet visited | A new pass begins; the resource has no mark to clear. | `counted = 0` |  | `d3_ResetMemoryCountFlags.c:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start-pass` | d3_ResetMemoryCountFlags(mask) or precache start | A memory statistics query (d3_GetSceneMemorySize and the d3_GetAll*MemorySize helpers) or a texture precache begins. |
| `visit` | d3_Get*MemorySize or d3_PrecacheObjectTextures | The scene walk reaches a resource used by an object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `keep` | input | bool | 0 |  | The reset mask has this resource kind's bit set (4 models, 0x10 animations, 0x100 textures), so its marks survive the reset. |
| `counted` | output | int | 0 | 0.. | How often the resource was counted or precached in the current pass; 1 at most when the marks work. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ResetMemoryCountFlags` | C source | RELOC | GOLDTL `0x00459be0` | [`d3_ResetMemoryCountFlags.c`](../../../../src/Develop/Units/d3/d3_ResetMemoryCountFlags.c) |
| `d3_GetTextureMemorySize` | C source | RELOC | GOLDTL `0x00459d00` | [`d3_GetTextureMemorySize.c`](../../../../src/Develop/Units/d3/d3_GetTextureMemorySize.c) |
| `d3_GetMeshMemorySize` | C source | EXACT | GOLDTL `0x00459c70` | [`d3_GetMeshMemorySize.c`](../../../../src/Develop/Units/d3/d3_GetMeshMemorySize.c) |
| `d3_GetAnimMemorySize` | C source | RELOC | GOLDTL `0x00459cd0` | [`d3_GetAnimMemorySize.c`](../../../../src/Develop/Units/d3/d3_GetAnimMemorySize.c) |
| `d3_PrecacheObjectTextures` | C source | EXACT | GOLDTL `0x00443270` | [`d3_PrecacheObjectTextures.c`](../../../../src/Develop/Units/d3/d3_PrecacheObjectTextures.c) |
| `d3_PrecacheAllSceneTextures` | C source | RELOC | GOLDTL `0x00443230` | [`d3_PrecacheAllSceneTextures.c`](../../../../src/Develop/Units/d3/d3_PrecacheAllSceneTextures.c) |
| `d3_PrecacheAllSceneTextures` | C source | RELOC | GOLD `0x00447860` | [`d3_PrecacheAllSceneTextures.c`](../../../../src/Develop/Units/d3/d3_PrecacheAllSceneTextures.c) |

## Notes

- TL shares one texture bit (0x40 at +0x54) between memory counting and precache: d3_ResetMemoryCountFlags and d3_PrecacheAllSceneTextures (line 25) both clear it, so the two passes must not interleave. GOLD precache uses bit 0x80 at +0x68 (d3_PrecacheAllSceneTextures.c:19, d3_PrecacheObjectTextures.c:12).
- d3_GetTextureMemorySize also marks the alias target of an alias slot (lines 26 to 33) and returns the record size sizeof(D3_TEXTURE_TL), not the pixel data size.
- d3_GetSceneMemorySize clears all marks unless keep is passed (line 20) and walks objects with mask flags | 0x114.

# Shadow map slot per object and light

Generated from [`data/engine3d/d3-shadow-map-slot.json`](../../data/engine3d/d3-shadow-map-slot.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene frame render pass order](d3-render-scene-frame.md)

Each shadow casting node owns four shadow slots in its model data. d3_UpdateNodeShadowMap binds a slot to a light, gives it a blob texture or a cached render texture, and re-renders the projected shadow when the light direction moved or the covered floor cells changed LOD.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-shadow-map-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Shadow map slot per object and light](../../svg/engine3d/d3-shadow-map-slot.svg)

```mermaid
stateDiagram-v2
    state "No slot for this light" as s0
    state "Slot bound" as s1
    [*] --> s0
    s0 --> s1: update [eligible && free_slot && blob]
    s0 --> s1: update [eligible && free_slot]
    s0 --> s0: update
    s1 --> s1: update [eligible && tex_ready && moved]
    s1 --> s1: update [eligible && tex_ready && has_floor && placed &&…]
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No slot for this light |  | initial | The object casts no shadow from this light yet: none of its four shadow slots is tied to the light. |  |
| Slot bound |  | normal | Slot fields reset, cell rectangle -1, texture chosen. Each use stamps the cache entry with d3_CurrentTick. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No slot for this light | update | `eligible && free_slot && blob` | Slot bound | A simple object (character or small prop) gets the shared round blob shadow texture named Schatten instead of its own rendered shadow. The stored light direction starts at zero, so when the texture is ready the shadow is rendered and submitted in the same update. |  | `d3_LoadOrReuseTexture` `d3_LoadTextureSurfaceTl` | `d3_UpdateNodeShadowMap.c:546` |
| 1 | No slot for this light | update | `eligible && free_slot` | Slot bound | Texture size starts at d3_ShadowTextureSize and doubles for each of two d3_ShadowSizeThresholds the model size passes, capped at d3_ShadowMaxTextureSize. The stored light direction starts at zero, so when the texture is ready the shadow is rendered and submitted in the same update. |  | `d3_AcquireCachedShadowTexture` | `d3_UpdateNodeShadowMap.c:576` |
| 2 | No slot for this light | update |  | No slot for this light | Not eligible or all four slots taken: return 0. |  |  | `d3_UpdateNodeShadowMap.c:520` |
| 3 | Slot bound | update | `eligible && tex_ready && moved` | Slot bound | The sun or lamp moved relative to the object, or the object is animated, so its shadow outline is drawn again and laid on the ground. | `submits++` | `d3_RenderProjectedShadow` `d3_SubmitShadowPatch` | `d3_UpdateNodeShadowMap.c:664` |
| 4 | Slot bound | update | `eligible && tex_ready && has_floor && placed && !blob && cell_lod_changed` | Slot bound | The ground under the shadow switched to another terrain detail level, so the shadow patch is rebuilt to fit the new ground mesh. | `submits++` | `d3_RenderProjectedShadow` `d3_SubmitShadowPatch` | `d3_UpdateNodeShadowMap.c:646` |
| 5 | Slot bound | update |  | Slot bound | Nothing changed or texture not ready: keep the existing shadow. |  |  | `d3_UpdateNodeShadowMap.c:652` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateNodeShadowMap(node, light, floor) | From d3_ProjectNodeShadows, or in GOLD from d3_UpdateObjectShadowMaps for every active light. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eligible` | input | bool | 1 |  | d3_ShadowTextureSize is nonzero, node kind below 5, node and light have mask 1 of +0x215, node has model data and the light radius at +0x94 is not 0. |
| `free_slot` | input | bool | 1 |  | One of the four slots has no texture. |
| `blob` | input | bool | 0 |  | Mask 2 of the node byte +0x215: use the shared blob texture Schatten. |
| `tex_ready` | input | bool | 1 |  | The slot texture exists and its surface at +0x50 is loaded. |
| `moved` | input | bool | 1 |  | Light direction differs from the stored one beyond the tolerance, or the mesh is animated (+0x4a0). |
| `has_floor` | input | bool | 1 |  | A floor pointer was passed. |
| `placed` | input | bool | 1 |  | The slot has a floor cell rectangle (+0x70 is not -1). |
| `cell_lod_changed` | input | bool | 0 |  | Largest LOD byte of the covered cells is nonzero and differs from the stored one (+0x18). |
| `submits` | output | int | 0 |  | Shadow renders submitted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateNodeShadowMap` | C source | RELOC | GOLDTL `0x00457290` | [`d3_UpdateNodeShadowMap.c`](../../../../src/Develop/Units/d3/d3_UpdateNodeShadowMap.c) |
| `d3_UpdateObjectShadowMaps` | C source | RELOC | GOLD `0x0045ca10` | [`d3_UpdateObjectShadowMaps.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectShadowMaps.c) |

## Sub-machines

- [Shadow texture cache slot](d3-shadow-texture-cache-slot.md): Shadow textures are kept in a fixed pool (d3s_ShadowCacheEntries). A shadow that needs a render texture of a given size asks d3_AcquireCachedShadowTexture. The pool gives out an empty slot first, then an old slot of the same size, then any old slot, and takes the slot away from its previous owner. A slot used in the current frame is never taken.

## Notes

- A slot is free when its texture pointer is 0. The release of slots is not in this file; the cached texture entry carries a last used tick (+8) for the cache owner.
- Direction tolerance is 0.01 for directional lights (mask 4 of the light byte +0x215) and 1.0 for point lights.
- The function always returns 0. GOLDDETL twin at 0x0044ca50. GOLD 0x0045c610 (SIZE_MISMATCH) was compared natively with GOLDTL: same slot search, texture binding (d3_LoadOrReuseTexture and d3_LoadTextureSurface for blobs, d3_AcquireCachedShadowTexture otherwise), the same transform and tolerance calls, then d3_RenderObjectShadowMap and d3_SubmitShadowDecal; it also returns 0 (0x0045c9a9). Differences: GOLD tests bit 2 of +0x211 instead of bit 0 of +0x215, keeps the four slots at model data +0x754 with stride 0x80 (GOLDTL +0x1384, stride 0x9c), skips the node when the face count at (0x00633448)->+0x1ec->+0x100 has reached 2 * cells - 2 (cells at 0x00633dc4, test at 0x0045c679), and after a successful decal submit sets bit 2 of (0x00633448)+0x210 (0x0045c99f). The listed GOLD size of 976 bytes includes a separate 48 byte routine at 0x0045c9b0 that adds a flagged object to the light list at 0x00fb91e0.
- GOLD d3_UpdateObjectShadowMaps calls it for each of the lights listed at 0x00fb91e0 when bit 2 of the object byte +0x211 is set.
- GOLD submits the decal (d3_SubmitShadowDecal) on every update that reaches the change test, also when the shadow map is not re-rendered: the unchanged branches jump to the submit at 0x0045c986 (0x0045c8e3, 0x0045c8ee, 0x0045c956, 0x0045c960). GOLDTL submits only after a re-render. A zero largest cell LOD skips the submit in both.

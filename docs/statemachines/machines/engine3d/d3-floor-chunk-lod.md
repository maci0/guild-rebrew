# Floor chunk LOD step with hysteresis

Generated from [`data/engine3d/d3-floor-chunk-lod.json`](../../data/engine3d/d3-floor-chunk-lod.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

Each of the 64 floor chunks draws at LOD step 1, 2 or 4. d3_SelectFloorChunkLod derives the wanted step from the chunk's view distance, but a chunk that already has a step keeps it until the new step was wanted for more than eight calls.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-floor-chunk-lod)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 2 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Floor chunk LOD step with hysteresis](../../svg/engine3d/d3-floor-chunk-lod.svg)

```mermaid
stateDiagram-v2
    state "Stable" as s0
    state "Change pending" as s1
    [*] --> s0
    s0 --> s0: select [forced != 0]
    s1 --> s1: select [forced != 0]
    s0 --> s0: select [!has_data]
    s1 --> s1: select [!has_data]
    s0 --> s1: select [prev ＞ 0 && (band == 2 ? 4 ∶ (band == 1 ? 2 ∶ 1…]
    s0 --> s0: select
    s1 --> s1: select [prev ＞ 0 && (band == 2 ? 4 ∶ (band == 1 ? 2 ∶ 1…]
    s1 --> s0: select
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Stable |  | initial | The chunk draws at the detail step its distance asks for and no change is pending (counter 0). | [GOLD floor chunk visibility and LOD pass](d3-floor-chunk-lod-smoothing.md) |
| Change pending |  | normal | Counter 1 to 8. The old step is still returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Stable | select | `forced != 0` | Stable | A debug or option override forces one detail step for all terrain; distance is ignored. | `ret = forced` |  | `d3_SelectFloorChunkLod.c:61` |
| 1 | Change pending | select | `forced != 0` | Change pending | The override also wins while a change was pending. | `ret = forced` |  | `d3_SelectFloorChunkLod.c:61` |
| 2 | Stable | select | `!has_data` | Stable | The floor has no height data loaded: the chunk is not drawn. | `ret = 0` |  | `d3_SelectFloorChunkLod.c:64` |
| 3 | Change pending | select | `!has_data` | Change pending | No height data: the chunk is not drawn, pending change or not. | `ret = 0` |  | `d3_SelectFloorChunkLod.c:64` |
| 4 | Stable | select | `prev > 0 && (band == 2 ? 4 : (band == 1 ? 2 : 1)) != prev` | Change pending | The camera moved so the chunk now wants another detail step. The old step is kept for now to avoid visible popping while the camera hovers at a boundary. | `want = band == 2 ? 4 : (band == 1 ? 2 : 1)`<br>`pending = want`<br>`frames = 1`<br>`ret = prev` |  | `d3_SelectFloorChunkLod.c:80` |
| 5 | Stable | select |  | Stable | The wanted step equals the current one, or the chunk had no step yet: it is used at once. | `want = band == 2 ? 4 : (band == 1 ? 2 : 1)`<br>`frames = 0`<br>`ret = want` |  | `d3_SelectFloorChunkLod.c:84` |
| 6 | Change pending | select | `prev > 0 && (band == 2 ? 4 : (band == 1 ? 2 : 1)) != prev && frames < 8` | Change pending | The other step is still wanted; the chunk keeps counting calls and still draws the old step. | `want = band == 2 ? 4 : (band == 1 ? 2 : 1)`<br>`pending = want`<br>`frames++`<br>`ret = prev` |  | `d3_SelectFloorChunkLod.c:80` |
| 7 | Change pending | select |  | Stable | Ninth consecutive call with a different step, or the wanted step equals the old one again. | `want = band == 2 ? 4 : (band == 1 ? 2 : 1)`<br>`frames = 0`<br>`ret = want` |  | `d3_SelectFloorChunkLod.c:84` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `select` | d3_SelectFloorChunkLod(floor, chunk, unused, n) | The floor pass asks which mesh detail step one terrain chunk should draw with this frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `forced` | input | int | 0 | 0..7 | Bits 2-4 of the floor render flags. Nonzero forces this step for every chunk. |
| `has_data` | input | bool | 1 |  | Floor pointer at +0x24 is set. |
| `band` | input | int | 0 | 0 = near, 1 = beyond medium distance, 2 = beyond coarse distance | Distance band of the chunk. |
| `prev` | input | int | 1 | 0 = none, 1 = 1, 2 = 2, 4 = 4, -1 = none | Step the chunk used last (GOLDTL byte +0x1ef). 0 and -1 mean none. |
| `want` | internal | int | 1 |  | Step wanted by distance. |
| `frames` | internal | int | 0 | 0..9 | Change counter (GOLDTL +0x1e8). |
| `pending` | output | int | 0 |  | Pending step byte (GOLDTL +0x1f0). |
| `ret` | output | int | 1 |  | Returned step. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SelectFloorChunkLod` | C source | RELOC | GOLDTL `0x0043bc30` | [`d3_SelectFloorChunkLod.c`](../../../../src/Develop/Units/d3/d3_SelectFloorChunkLod.c) |
| `d3_SelectFloorChunkLod` | C source | RELOC | GOLD `0x0043fee0` | [`d3_SelectFloorChunkLod.c`](../../../../src/Develop/Units/d3/d3_SelectFloorChunkLod.c) |

## Sub-machines

- [Floor geometry dirty bit](d3-floor-geometry-dirty.md): Bit 0 of the floor's renderFlags says that the floor's chunk geometry must be rebuilt before it is drawn. Building or resizing the floor, changing its texture layers, preparing water, marking uniform blocks or invalidating the scene render cache sets it; d3_InvalidateFloorChunks also sets every chunk's previous LOD step to 0xff so the next LOD choice is taken at once. In GOLD, d3_RenderFloor rebuilds the chunk LODs while the bit is set and clears it at the end of the pass.
- [GOLD floor chunk visibility and LOD pass](d3-floor-chunk-lod-smoothing.md): GOLD d3_UpdateFloorChunkLods runs two passes over the 8 by 8 chunks. Pass one tests each chunk against the frustum. Pass two selects the LOD step of visible chunks, replaces a 4 next to a 1 (or the reverse) by 2, applies the minimum step of the floor render mode and reports whether any chunk changed.
- [GOLD floor render mode switch](d3-floor-render-mode.md): The low nibble of the floor's chunkRenderModeFlags is the render mode. d3_SetFloorRenderMode rebuilds the floor geometry buffers only when the requested mode differs.
- [GOLD floor texture mode switch](d3-floor-texture-mode.md): A global byte (GOLD 0x0063373c) holds the floor texture mode, set from the floor mipmapping option. A change reloads the floor texture slot and refreshes the textures of the current floor and of every other scene context floor.

## Notes

- Distance bands: t = chunk distance / floor cell size; far when t > coarseLodDistance + chunk radius + s, medium when t > mediumLodDistance + chunk radius + s, with s = (40 - n) * 0.4 and n the fourth argument.
- GOLD keeps the same fields in D3_FLOOR_CHUNK_GOLD (previousLodStep, pendingLodStep, lodChangeFrames).
- The caller stores the returned step; in GOLD that is d3_UpdateFloorChunkLods (see d3-floor-chunk-lod-smoothing).

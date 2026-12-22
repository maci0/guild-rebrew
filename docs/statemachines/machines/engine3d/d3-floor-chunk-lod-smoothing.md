# GOLD floor chunk visibility and LOD pass

Generated from [`data/engine3d/d3-floor-chunk-lod-smoothing.json`](../../data/engine3d/d3-floor-chunk-lod-smoothing.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Floor chunk LOD step with hysteresis](d3-floor-chunk-lod.md)

GOLD d3_UpdateFloorChunkLods runs two passes over the 8 by 8 chunks. Pass one tests each chunk against the frustum. Pass two selects the LOD step of visible chunks, replaces a 4 next to a 1 (or the reverse) by 2, applies the minimum step of the floor render mode and reports whether any chunk changed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-floor-chunk-lod-smoothing)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD floor chunk visibility and LOD pass](../../svg/engine3d/d3-floor-chunk-lod-smoothing.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not drawn" as s0
    state "Drawn" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: chunk [outside || sel == 0]
    any_state --> s1: chunk [(sel == 4 && left == 1) || (sel == 1 && left ==…]
    any_state --> s1: chunk [(sel == 4 && up == 1) || (sel == 1 && up == 4)]
    any_state --> s1: chunk
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not drawn | `0` | initial | Visible byte 0. |  |
| Drawn | `1,2,4` | normal | Visible byte reused as the LOD step. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | chunk | `outside \|\| sel == 0` | Not drawn | The chunk lies outside the camera view or has no data: it is not drawn this frame. | `lod = 0`<br>`changed = changed \|\| old != 0` | `d3_BuildFloorChunkBounds` `d3_TestBoxAgainstFrustum` | `0x00443847` |
| 1 | any state | chunk | `(sel == 4 && left == 1) \|\| (sel == 1 && left == 4)` | Drawn | The chunk would be two detail steps away from its left neighbour. It is set to the middle step so no cracks open in the terrain between them. | `lod = max(2, 1 << mode)`<br>`changed = changed \|\| old != lod` | `d3_SelectFloorChunkLod` | `0x00443960` |
| 2 | any state | chunk | `(sel == 4 && up == 1) \|\| (sel == 1 && up == 4)` | Drawn | The same rule against the neighbour in the row above: a 4 next to a 1 becomes a 2. | `lod = max(2, 1 << mode)`<br>`changed = changed \|\| old != lod` | `d3_SelectFloorChunkLod` | `0x00443987` |
| 3 | any state | chunk |  | Drawn | The chunk draws at the selected step, but never finer than the graphics detail setting allows. | `lod = max(sel, 1 << mode)`<br>`changed = changed \|\| old != lod` | `d3_SelectFloorChunkLod` | `0x004439a4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `chunk` | Process one chunk | The second pass reaches the next of the 64 terrain chunks, row by row. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `outside` | input | bool | 0 |  | Bit 0x40 of the frustum mask from d3_TestBoxAgainstFrustum. |
| `sel` | input | int | 1 | 0 = 0, 1 = 1, 2 = 2, 4 = 4 | Step returned by d3_SelectFloorChunkLod. |
| `left` | input | int | 1 | 0..4 | Step of the previous chunk in the row (0 for the first column). |
| `up` | input | int | 1 | 0..4 | Step of the chunk in the previous row (0 for the first row). |
| `mode` | input | int | 0 | 0..2 | Low nibble of chunkRenderModeFlags. |
| `old` | input | int | 1 | 0..4 | Step byte stored before this frame (+0xf of the chunk LOD pair). |
| `lod` | output | int | 0 |  | Step byte written for the chunk. |
| `changed` | output | bool | 0 |  | Return value: some chunk differs from its stored step. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateFloorChunkLods` | native disassembly | SIZE_MISMATCH | GOLD `0x004437f0` | [`d3_UpdateFloorChunkLods.c`](../../../../src/Develop/Units/d3/d3_UpdateFloorChunkLods.c) |

## Notes

- GOLD only; the C body is a STUB, so everything here was read from Europa1400Gold.exe 0x004437f0 to 0x004439dd.
- Pass one also stores the frustum mask at +0x12, the averaged chunk centre and its squared distance, and counts visible chunks; the sum of squared distances and the count are passed to d3_SelectFloorChunkLod as its third and fourth arguments.
- GOLDTL splits this work between d3_UpdateFloorVisibility (visible byte, centre, distance) and code not covered by this machine.

# Object LOD and bounds refresh

Generated from [`data/engine3d/d3-object-lod-bounds-refresh.json`](../../data/engine3d/d3-object-lod-bounds-refresh.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Per object bookkeeping done by d3_UpdateSceneObjectLodAndBounds when an object is visited for drawing. It selects the LOD draw part, moves the transform dirty bit (0x04 of object+0x214) into bit 0x08, and recomputes the camera transform, the frustum result and the bounds centre only when the object was dirty or has bit 0x10 set. An object stamped with the current tick by d3_UpdateFrustumCellVisibility (its scene cell lies wholly outside the view) only gets mask 0x40, outside the view, added to its visibility byte.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-lod-bounds-refresh)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 2 | 7 | `object+0x214 bits 0x04, 0x08` |

Reviewed: a second reader compared every transition with the code.

![Object LOD and bounds refresh](../../svg/engine3d/d3-object-lod-bounds-refresh.svg)

```mermaid
stateDiagram-v2
    state "Clean" as s0
    state "Dirty" as s1
    [*] --> s0
    s0 --> s1: invalidate
    s1 --> s1: visit [!has_lod]
    s1 --> s0: visit [same_tick]
    s1 --> s0: visit
    s0 --> s0: visit [has_lod && same_tick]
    s0 --> s0: visit [has_lod && always]
    s0 --> s0: visit
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Clean |  | initial | The object has not moved since it was last prepared for drawing. Bit 0x04 of object+0x214 clear. |  |
| Dirty | `0x04` | normal | The object moved or turned since it was last prepared for drawing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Clean | invalidate |  | Dirty | Something moved the object, so its screen placement must be worked out again. |  |  | `0x004384ad` |
| 1 | Dirty | visit | `!has_lod` | Dirty | The object has no model to draw at this distance, so it is skipped. Returns object byte 0 ORed with 0x40. Only d3_FrameUpdatedObjectCount is raised. | `recomputed = 0`<br>`vis40 = 0` |  | `0x00438478` |
| 2 | Dirty | visit | `same_tick` | Clean | The object's scene cell was found wholly outside the view this frame, so the object is marked as outside (mask 0x40) without its own frustum test. The transform dirty mask still moves from 0x04 to 0x08. | `recomputed = 0`<br>`vis40 = 1` |  | `0x004384e5` |
| 3 | Dirty | visit |  | Clean | The moved object is placed in front of the camera again and tested against the view. Averages the eight transformed box corners into the draw part centre at +0x300. | `recomputed = 1`<br>`vis40 = 0` | `d3_SelectObjectLod` `d3_UpdateObjectCameraTransform` `d3_TestObjectFrustum` | `0x0043850e` |
| 4 | Clean | visit | `has_lod && same_tick` | Clean | An unmoved object whose scene cell lies wholly outside the view this frame is marked as outside without its own test. | `recomputed = 0`<br>`vis40 = 1` |  | `0x004384e5` |
| 5 | Clean | visit | `has_lod && always` | Clean | This object is flagged to be re-placed on every visit even when it did not move. | `recomputed = 1`<br>`vis40 = 0` | `d3_SelectObjectLod` `d3_UpdateObjectCameraTransform` `d3_TestObjectFrustum` | `0x004384fc` |
| 6 | Clean | visit |  | Clean | Nothing changed, so the last visibility result is reused. Returns the stored visibility byte. | `recomputed = 0`<br>`vis40 = 0` |  | `0x004385c6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `invalidate` | transform changed | Sets bit 0x04 of object+0x214. The writers are not covered by this machine. |
| `visit` | d3_UpdateSceneObjectLodAndBounds(object) | The renderer reaches this object while collecting what to draw. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_lod` | input | bool | 1 |  | d3_SelectObjectLod returned a draw part. |
| `same_tick` | input | bool | 0 |  | Draw data field +0xb0 equals d3_CurrentTick: d3_UpdateFrustumCellVisibility stamped the object this frame because its scene cell lies wholly outside the camera view. |
| `always` | input | bool | 0 |  | Bit 0x10 of object+0x214. |
| `recomputed` | output | bool | 0 |  | Camera transform and frustum test were redone. |
| `vis40` | output | bool | 0 |  | Mask 0x40 (outside the view) was ORed into the visibility byte at draw data +0x163d. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSceneObjectLodAndBounds` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00438450` | [`d3_UpdateSceneObjectLodAndBounds.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c) |

## Notes

- Read from GoldTL 0x00438450 (C status SIZE_MISMATCH). The branch structure matches the C text.
- Every visit increments d3_FrameUpdatedObjectCount (0x00438466); a visit with a draw part also adds its face and vertex counts to d3_FrameFaceCount and d3_FrameVertexCount.

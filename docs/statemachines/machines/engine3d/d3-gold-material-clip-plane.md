# Per-frame clip plane object (GOLD)

Generated from [`data/engine3d/d3-gold-material-clip-plane.json`](../../data/engine3d/d3-gold-material-clip-plane.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

GOLD keeps one object per frame whose material carries flag 0x20 at +0x68 (a mirror) as the clip plane object (global 0x0063344c). d3_PrepareObjectMaterialClipPlane is offered each drawn object; the first one that qualifies claims the slot until d3_RenderScene resets it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-material-clip-plane)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 2 | 6 | `0x0063344c` |

Reviewed: a second reader compared every transition with the code.

![Per-frame clip plane object (GOLD)](../../svg/engine3d/d3-gold-material-clip-plane.svg)

```mermaid
stateDiagram-v2
    state "No clip plane object this frame" as s0
    state "Clip plane object chosen" as s1
    [*] --> s0
    s1 --> s1: prepare
    s0 --> s0: prepare [!has_material]
    s0 --> s1: prepare [refresh ? has_face && clip_ok ∶ buffer]
    s0 --> s0: prepare
    s1 --> s0: frame-start
    s0 --> s0: frame-start
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No clip plane object this frame | `0` | initial | No object has claimed the slot; the pass that needs the plane (d3_RenderScene.c:112) is skipped if this stays so. |  |
| Clip plane object chosen |  | normal | One object owns the plane for this frame; all later objects are ignored. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Clip plane object chosen | prepare |  | Clip plane object chosen | The slot is taken, so the object is not examined. |  |  | `d3_PrepareObjectMaterialClipPlane.c:77` |
| 1 | No clip plane object this frame | prepare | `!has_material` | No clip plane object this frame | The object has no mesh, no model or no flagged material. |  |  | `d3_PrepareObjectMaterialClipPlane.c:90` |
| 2 | No clip plane object this frame | prepare | `refresh ? has_face && clip_ok : buffer` | Clip plane object chosen | The object qualifies. When it is flagged for refresh the old buffer is freed, the plane normal is taken from the first matching face and turned into view space, the plane distance is computed from the face's first vertex and a new clipping buffer is built for the visible mirror faces. Otherwise the buffer from an earlier frame is reused. | `active = refresh ? 1 : active`<br>`buffer = 1` | `d3_TransformDirectionToView` `d3_AllocMaterialClipBuffer` | `d3_PrepareObjectMaterialClipPlane.c:140` |
| 3 | No clip plane object this frame | prepare |  | No clip plane object this frame | The material is present but no plane buffer results: no face is marked 0x80 after a refresh, the clipping buffer could not be built (the plane flag stays set), or there never was a buffer. | `active = refresh ? has_face : active`<br>`buffer = refresh ? 0 : buffer` |  | `d3_PrepareObjectMaterialClipPlane.c:119` |
| 4 | Clip plane object chosen | frame-start |  | No clip plane object this frame | A new frame starts and the slot is cleared. |  |  | `d3_RenderScene.c:89` |
| 5 | No clip plane object this frame | frame-start |  | No clip plane object this frame | A new frame starts with the slot already empty. |  |  | `d3_RenderScene.c:89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `prepare` | d3_PrepareObjectMaterialClipPlane(object, context) | During scene traversal an object is offered as the frame's clip plane object. |
| `frame-start` | d3_RenderScene resets the slot | A new frame begins rendering. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_material` | input | bool | 1 |  | The object has a mesh with a model and one of its materials has bit 0x20 at +0x68. |
| `refresh` | input | bool | 1 |  | Mask 8 of the object flag byte at +0x210 (copied to the context's update bit). |
| `has_face` | input | bool | 1 |  | A face with bit 0x80 at +0x24 uses that material. |
| `clip_ok` | input | bool | 1 |  | d3_AllocMaterialClipBuffer (GOLD 0x00454bd0, no C body) returned a buffer. It returns 0 when no face of the material carries bit 0x80, when every such face has all three vertices outside one frustum plane (vertex outcode byte +0x4c), when fewer than 3 distinct points remain (0x00454d49), when its helper 0x00454880 fails or when fewer than 6 values result (0x00454d94); in practice when the mirror is not in view. |
| `buffer` | internal | bool | 0 |  | The context holds a clip buffer. |
| `active` | output | bool | 0 |  | Context flag bit 0: a plane was computed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_PrepareObjectMaterialClipPlane` | C source | RELOC | GOLD `0x004554a0` | [`d3_PrepareObjectMaterialClipPlane.c`](../../../../src/Develop/Units/d3/d3_PrepareObjectMaterialClipPlane.c) |
| `d3_RenderScene` | C source | SIZE_MISMATCH | GOLD `0x0043e200` | [`d3_RenderScene.c`](../../../../src/Develop/Units/d3/d3_RenderScene.c) |

## Notes

- Material flag 0x20 marks a mirror: d3_AllocMaterialClipBuffer, which builds the clip data for that material, names its allocations "d3_mir:CrClippingPolys", "d3_mir:CrClippingPoints" and "d3_mir:CrClippingPlanesFinal" (strings at 0x005fcd3c, 0x005fcd24, 0x005fcd04), and the pass at d3_RenderScene.c:112 that needs the plane visits the scene with d3_RenderMirroredObject.
- The function is declared to return an object but falls off its end on the non-claiming paths; callers must not use the result there.
- d3_AllocMaterialClipBuffer (GOLD 0x00454bd0, 721 bytes, no C body) was read natively; its return-0 paths are modelled by clip_ok.

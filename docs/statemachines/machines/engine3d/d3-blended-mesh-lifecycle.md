# Blended mesh of an animated model

Generated from [`data/engine3d/d3-blended-mesh-lifecycle.json`](../../data/engine3d/d3-blended-mesh-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

A model with vertex animation (flag 2 in its flags, original mesh present) gets a second Direct3D mesh at model+0x268 into which the animated vertex positions are blended each time an animated object is drawn. The mesh is created lazily when an animation is attached or the object is first drawn animated, released when a device reset drops device objects, and released for good when the model is freed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-blended-mesh-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 10 | `((D3_MESH*) model)->blendedMesh (+0x268)` |

Reviewed: a second reader compared every transition with the code.

![Blended mesh of an animated model](../../svg/engine3d/d3-blended-mesh-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No blended mesh" as s0
    state "Blended mesh exists" as s1
    state "Model freed" as s2
    [*] --> s0
    s0 --> s1: attach [animated_model]
    s0 --> s1: draw [object_animated && animated_model]
    s0 --> s0: draw
    s1 --> s1: draw [object_animated && lock_ok]
    s1 --> s1: draw [object_animated]
    s1 --> s1: draw
    s1 --> s1: attach
    s1 --> s0: device-reset
    s1 --> s2: free-model
    s0 --> s2: free-model
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No blended mesh |  | initial | The model draws its original mesh; no blend target exists. |  |
| Blended mesh exists |  | normal | Animated objects of the model draw the blended mesh, refilled from the animation pose on each request. |  |
| Model freed |  | final | The model and its blended mesh are gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No blended mesh | attach | `animated_model` | Blended mesh exists | Attaching an animation creates the blend target in advance. |  | `d3_CreateObjectMesh` | `d3_anim_frames.c:223` |
| 1 | No blended mesh | draw | `object_animated && animated_model` | Blended mesh exists | The first draw of an animated object creates the mesh (also after a device reset dropped it) and fills it. |  | `d3_CreateObjectMesh` `d3_BlendMeshVertices` | `0x00436995` |
| 2 | No blended mesh | draw |  | No blended mesh | A static object or a model without blending draws the original mesh. | returns `original mesh` |  | `0x004369ee` |
| 3 | Blended mesh exists | draw | `object_animated && lock_ok` | Blended mesh exists | The vertex buffer is locked, filled with the blended pose and unlocked; the blended mesh is drawn. | returns `blended mesh` | `d3_BlendMeshVertices` | `0x004369d9` |
| 4 | Blended mesh exists | draw | `object_animated` | Blended mesh exists | The lock failed, so the blended mesh is drawn with its previous contents. | returns `blended mesh` |  | `0x004369e7` |
| 5 | Blended mesh exists | draw |  | Blended mesh exists | A non-animated object of the same model still draws the original mesh. | returns `original mesh` |  | `0x004369ee` |
| 6 | Blended mesh exists | attach |  | Blended mesh exists | The blend target already exists. |  |  | `d3_anim_frames.c:222` |
| 7 | Blended mesh exists | device-reset |  | No blended mesh | Device loss releases the blended mesh of every model; it is created again on the next animated draw. |  | `Release` | `d3_ResetDeviceObjects.c:35` |
| 8 | Blended mesh exists | free-model |  | Model freed | Unloading a model with flag 2 at +0x2a1 releases the blended mesh and frees the blend data. |  | `Release` `m_FreeTracked` | `d3_ReleaseAGFMesh.c:60` |
| 9 | No blended mesh | free-model |  | Model freed | A model without a blended mesh is freed. |  | `m_FreeTracked` | `d3_ReleaseAGFMesh.c:56` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attach` | d3_AttachAnimationToContext | An animation starts on an object that uses the model. |
| `draw` | d3_GetObjectMesh(object) | The renderer, shadow or picking code asks which mesh to draw for an object of the model. |
| `device-reset` | d3_ResetDeviceObjects | The Direct3D device was lost and device objects are released before the reset. |
| `free-model` | d3_ReleaseAGFMesh | The last reference to the model is released (d3_ReleaseAGFMesh returns early while the count at +0x1e0 stays above 0) and the model is unloaded. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `animated_model` | input | bool | 1 |  | The model has an original mesh (+0x264) and flag 2 set, so it supports vertex blending. |
| `object_animated` | input | bool | 1 |  | The drawn object plays an animation (object byte +0x4a0). |
| `lock_ok` | input | bool | 1 |  | Locking the blended mesh vertex buffer succeeded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_GetObjectMesh` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00436930` | [`d3_GetObjectMesh.c`](../../../../src/Develop/Units/d3/d3_GetObjectMesh.c) |
| `d3_AttachAnimationToContext` | C source | RELOC | GOLDTL `0x00434970` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |
| `d3_ResetDeviceObjects` | C source | RELOC | GOLDTL `0x0043b360` | [`d3_ResetDeviceObjects.c`](../../../../src/Develop/Units/d3/d3_ResetDeviceObjects.c) |
| `d3_ReleaseAGFMesh` | C source | RELOC | GOLDTL `0x0044a120` | [`d3_ReleaseAGFMesh.c`](../../../../src/Develop/Units/m_alloc/d3_ReleaseAGFMesh.c) |

## Notes

- d3_GetObjectMesh (SIZE_MISMATCH) was read from GOLDTL native 0x00436930; it follows the C body.
- d3_ReleaseAGFMesh tests bit 2 of +0x2a1 directly and d3_GetObjectMesh tests D3_MESH.flags, which is the same byte (+0x2a1).
- GOLD (d3_anim_frames.c GOLD branch at 0x00435550) uses the same lazy creation.
- When d3_CreateObjectMesh returns 0 on an animated draw, the call falls through to the original mesh (0x004369b3); with a null object or no model at +0x318 it returns 0 (0x00436947, 0x00436955).

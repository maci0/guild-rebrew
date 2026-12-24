# Object world and camera matrix cache

Generated from [`data/engine3d/d3-object-view-matrix-cache.json`](../../data/engine3d/d3-object-view-matrix-cache.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md) / [Scene object spawn and node kind](d3-object-spawn.md)

Two flag masks of +0x216 remember that an object's world matrix (0x20) and its camera relative matrix (0x40) are up to date. d3_UpdateObjectCameraTransform rebuilds only what is missing unless forced or asked for a different camera.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-view-matrix-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Object world and camera matrix cache](../../svg/engine3d/d3-object-view-matrix-cache.svg)

```mermaid
stateDiagram-v2
    state "Not cached" as s0
    state "Cached" as s1
    [*] --> s0
    s0 --> s1: update
    s1 --> s1: update [!force && same_camera]
    s1 --> s1: update
    s1 --> s0: invalidate
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not cached |  | initial | Mask 0x20 or mask 0x40 of +0x216 is clear. |  |
| Cached |  | normal | Masks 0x20 (world matrix at +8) and 0x40 (camera matrix at +0x48) of +0x216 are set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not cached | update |  | Cached | The object moved or was never transformed: the missing matrices are computed and marked valid. The world matrix is rebuilt only when mask 0x20 is clear; the camera matrix is always rebuilt on this path. | `builds++` | `d3_ComposeObserverMatrix` `D3DXMatrixMultiply` | `d3_UpdateObjectCameraTransform.c:233` |
| 1 | Cached | update | `!force && same_camera` | Cached | The object's place relative to this camera is already known, so nothing is calculated. |  |  | `d3_UpdateObjectCameraTransform.c:137` |
| 2 | Cached | update |  | Cached | Forced, or asked for another camera: when forced the world matrix is rebuilt too (d3_ComposeObserverMatrix), and the camera matrix is recomputed for the new camera. Without a camera, or for objects with mask 0x20 of +0x214, the world matrix is copied unchanged. | `builds++` | `d3_ComposeObserverMatrix` `D3DXMatrixMultiply` | `d3_UpdateObjectCameraTransform.c:187` |
| 3 | Cached | invalidate |  | Not cached | Mask 0x40 (camera matrix) is always cleared and mask 4 of +0x214 set. Mask 0x20 (world matrix) is cleared only when the second argument is nonzero, as d3_InvalidateSubTreeFlags passes it for a moved or rotated object. |  |  | `d3_InvalidateNodeRenderCacheCallback.c:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateObjectCameraTransform(obj, cam, force) | A draw, pick or selection step needs the object's position relative to the camera. |
| `invalidate` | d3_InvalidateNodeRenderCacheCallback(obj, clear_world) | Visited for every object of a subtree by d3_InvalidateSubTreeFlags (0x00438ac0, from d3_SetNodePosition, d3_SetObjectRotation and others) or of the whole scene by d3_InvalidateSceneRenderCache (0x00438af0, for example from d3_SetProjectionDistance). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `force` | input | bool | 0 |  | Third argument. |
| `same_camera` | input | bool | 1 |  | The camera pointer equals the one stored at +4 of the model data. |
| `builds` | output | int | 0 |  | Camera matrices computed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateObjectCameraTransform` | C source | RELOC | GOLDTL `0x00438100` | [`d3_UpdateObjectCameraTransform.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectCameraTransform.c) |
| `d3_InvalidateNodeRenderCacheCallback` | C source | EXACT | GOLDTL `0x00438a80` | [`d3_InvalidateNodeRenderCacheCallback.c`](../../../../src/Develop/Units/d3/d3_InvalidateNodeRenderCacheCallback.c) |

## Notes

- d3_InvalidateNodeRenderCacheCallback (GOLDTL 0x00438a80, EXACT) clears the masks: 0x40 always, 0x20 only when asked. It runs through d3_VisitSceneObjects from d3_InvalidateSubTreeFlags and d3_InvalidateSceneRenderCache. d3_InitSceneObject masks +0x216 with 0xf0, which leaves masks 0x20 and 0x40 untouched.
- GOLD (0x00439870) keeps the bits at 0x80 of +0x212 and 1 of +0x213 and uses d3_BuildViewMatrix and d3_MultiplyAffineMatrices. GOLDDETL twin at 0x00431350.
- d3_UpdateCharacterBoxSelection calls it for every candidate character before projecting its bounds.

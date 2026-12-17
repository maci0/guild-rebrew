# Object world and camera matrix cache

Generated from [`data/engine3d/d3-object-view-matrix-cache.json`](../../data/engine3d/d3-object-view-matrix-cache.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md) / [Scene object spawn and node kind](d3-object-spawn.md)

Two flag bits remember that an object's world matrix and its camera relative matrix are up to date. d3_UpdateObjectCameraTransform rebuilds only what is missing unless forced or asked for a different camera.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-view-matrix-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 3 |  |

![Object world and camera matrix cache](../../svg/engine3d/d3-object-view-matrix-cache.svg)

```mermaid
stateDiagram-v2
    state "Not cached" as s0
    state "Cached" as s1
    [*] --> s0
    s0 --> s1: update
    s1 --> s1: update [!force && same_camera]
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not cached |  | initial | Bit 5 or bit 6 of +0x216 is clear. |  |
| Cached |  | normal | Bits 5 (world matrix at +8) and 6 (camera matrix at +0x48) of +0x216 are set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not cached | update |  | Cached | The object moved or was never transformed: its world matrix and camera relative matrix are computed and marked valid. | `builds++` | `d3_ComposeObserverMatrix` `D3DXMatrixMultiply` | `d3_UpdateObjectCameraTransform.c:148` |
| 1 | Cached | update | `!force && same_camera` | Cached | The object's place relative to this camera is already known, so nothing is calculated. |  |  | `d3_UpdateObjectCameraTransform.c:94` |
| 2 | Cached | update |  | Cached | The world matrix is rebuilt only when forced. Without a camera, or for objects with bit 5 of +0x214, the world matrix is copied unchanged. | `builds++` | `D3DXMatrixMultiply` | `d3_UpdateObjectCameraTransform.c:123` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateObjectCameraTransform(obj, cam, force) | A draw, pick or selection step needs the object's position relative to the camera. |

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

## Notes

- The bits are cleared by scene graph code not covered by this machine (not read here), which returns an object to the not cached state.
- GOLD (0x00439870) keeps the bits at 0x80 of +0x212 and 1 of +0x213 and uses d3_BuildViewMatrix and d3_MultiplyAffineMatrices. GOLDDETL twin at 0x00431350.
- d3_UpdateCharacterBoxSelection calls it for every candidate character before projecting its bounds.

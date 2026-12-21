# d3_SelectSceneContext call phases

Generated from [`data/engine3d/d3-select-scene-context-steps.json`](../../data/engine3d/d3-select-scene-context-steps.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Scene context (universe) slot lifecycle](d3-scene-context.md)

Phases of one d3_SelectSceneContext call that really switches context. The call event enters the first phase, each step event is the next phase inside the same call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-select-scene-context-steps)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![d3_SelectSceneContext call phases](../../svg/engine3d/d3-select-scene-context-steps.svg)

```mermaid
stateDiagram-v2
    state "Not in a call" as s0
    state "Save outgoing context" as s1
    state "Initialize empty target" as s2
    state "Load target into globals" as s3
    state "Reapply MegaCam" as s4
    state "Interior supermap" as s5
    state "Fog and switched flag" as s6
    [*] --> s0
    s0 --> s0: call [!index_valid]
    s0 --> s0: call [same_index]
    s0 --> s1: call
    s1 --> s2: step [target_empty]
    s1 --> s3: step
    s2 --> s3: step
    s3 --> s4: step [has_megacam]
    s3 --> s0: step [quiet]
    s3 --> s5: step
    s4 --> s0: step [quiet]
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in a call |  | initial | No context switch is running; the engine renders whichever scene is current. |  |
| Save outgoing context |  | normal | List heads, floor, sky, flags, lighting, fog and MegaCam transform of d3_CurrentContextIndex are stored in its slot. |  |
| Initialize empty target |  | normal | d3_InitSceneLevel spawns the MegaCam, sets default ambient 200 and links the sentinels. |  |
| Load target into globals |  | normal | Also sets d3_ActiveCamera to 0, d3_CurrentContextIndex and d3_ActiveScene. d3_DebugSelectedNode follows the MegaCam if it pointed at the old one. |  |
| Reapply MegaCam |  | normal | The target scene's main camera (MegaCam) is put back where it stood when the scene was last left and becomes the active camera. |  |
| Interior supermap |  | normal | Indoor scenes without terrain get a shadow height map of their own; scenes with terrain drop it. | [Interior supermap presence](d3-interior-supermap.md) |
| Fog and switched flag |  | normal | The target scene's fog range is applied and the rest of the game is told that the visible scene changed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not in a call | call | `!index_valid` | Not in a call | An index of 64 or more is rejected and the call returns 0 without touching any scene. | `ret = 0` |  | `GOLDTL.d3_SelectSceneContext.c:77` |
| 1 | Not in a call | call | `same_index` | Not in a call | The requested scene is already current, so only the scene-changed flag is raised (unless the caller asked for a quiet switch). | `ret = 1`<br>`switched = quiet ? switched : 1` |  | `GOLDTL.d3_SelectSceneContext.c:336` |
| 2 | Not in a call | call |  | Save outgoing context | A real switch starts: the scene being left is written back to its slot so it can be resumed later. |  |  | `GOLDTL.d3_SelectSceneContext.c:81` |
| 3 | Save outgoing context | step | `target_empty` | Initialize empty target | The target slot was never used, so it first gets a camera and default lighting. |  | `d3_InitSceneLevel` | `GOLDTL.d3_SelectSceneContext.c:202` |
| 4 | Save outgoing context | step |  | Load target into globals | The target slot already holds a scene; its saved state is loaded into the engine globals. |  |  | `GOLDTL.d3_SelectSceneContext.c:205` |
| 5 | Initialize empty target | step |  | Load target into globals | The freshly initialized scene is loaded into the engine globals like any other. |  |  | `GOLDTL.d3_SelectSceneContext.c:205` |
| 6 | Load target into globals | step | `has_megacam` | Reapply MegaCam | The target scene has a main camera, so its saved position and rotation are reapplied and it becomes the active camera. |  | `d3_SetNodePosition` `d3_SetObjectRotation` `d3_SetActiveCamera` | `GOLDTL.d3_SelectSceneContext.c:311` |
| 7 | Load target into globals | step | `quiet` | Not in a call | Quiet switches (used for background work on another scene) stop here: no shadow map, fog or changed flag. | `ret = 1` |  | `GOLDTL.d3_SelectSceneContext.c:334` |
| 8 | Load target into globals | step |  | Interior supermap | A visible switch without a main camera goes straight to the shadow map handling. |  |  | `GOLDTL.d3_SelectSceneContext.c:316` |
| 9 | Reapply MegaCam | step | `quiet` | Not in a call | Quiet switches stop after the camera is restored. | `ret = 1` |  | `GOLDTL.d3_SelectSceneContext.c:334` |
| 10 | Reapply MegaCam | step |  | Interior supermap | A visible switch continues with the shadow map handling. |  |  | `GOLDTL.d3_SelectSceneContext.c:316` |
| 11 | Interior supermap | step |  | Fog and switched flag | d3_RenderedFaceCount is reset to 0. |  |  | `GOLDTL.d3_SelectSceneContext.c:330` |
| 12 | Fog and switched flag | step |  | Not in a call | d3_SetFog takes fog start, fog end and the saved flag word from the target slot (+0xd8, +0xdc, +0xd4). | `switched = 1`<br>`ret = 1` | `d3_SetFog` | `GOLDTL.d3_SelectSceneContext.c:331` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | d3_SelectSceneContext(index, quiet) | Game code switches the 3D engine to another scene context, for example from the town map to a building interior. |
| `step` | next phase | Continue inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `index_valid` | input | bool | 1 |  | contextIndex < 0x40. |
| `same_index` | input | bool | 0 |  | contextIndex == d3_CurrentContextIndex. |
| `target_empty` | input | bool | 0 |  | Target slot object list head (+0x80) is 0. |
| `has_megacam` | input | bool | 1 |  | Target slot MegaCam pointer (+0x88) is nonzero. |
| `quiet` | input | bool | 0 |  | Argument a1 is nonzero. |
| `switched` | output | bool | 0 |  | d3_SceneContextSwitched. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SelectSceneContext` | C source | RELOC | GOLDTL `0x004432d0` | [`GOLDTL.d3_SelectSceneContext.c`](../../../../src/Develop/Units/d3/GOLDTL.d3_SelectSceneContext.c) |
| `d3_InitSceneLevel` | C source | RELOC | GOLDTL `0x00443030` | [`d3_InitSceneLevel.c`](../../../../src/Develop/Units/d3/d3_InitSceneLevel.c) |

## Sub-machines

- [Interior supermap presence](d3-interior-supermap.md): The interior supermap (shadow height map used when the selected context has no floor) is created, rebuilt or freed on every non-quiet context switch and after every scene load, depending on whether the scene has a floor. Engine shutdown frees it.

## Notes

- Line numbers refer to the GOLDTL and GOLDDETL body. GOLD d3_SelectSceneContext (0x004478e0, STUB in C) was read natively. It has the same steps in the same order as GOLDTL: index check against 0x40 (0x004478e9), save of the outgoing slot (stride 0x3e0), d3_InitializeSceneLevel for an empty target (0x00447b6e), MegaCam restore through d3_SetNodePosition, d3_SetObjectRotation and d3_SetActiveCamera, supermap rebuild (d3sm_Build, d3sm_Create, d3_VisitSceneNodes, d3sm_Destroy) and d3_SetFogParameters (0x00447dde). GOLD adds two things: when the second argument is 0 and the buffer at 0x00fb9908 is in use it is freed with m_FreeTracked and its three globals zeroed (0x0044791e), and on every 16th switch with hardware rendering, a device and a free render lock it calls EvictManagedTextures (vtable +0x2c, 0x00447e27). Selecting the current index sets the switched flag only when the second argument is 0, as in GOLDTL.
- d3_InitSceneLevel does nothing and returns 0 when the slot still has a render list (+0xa4 nonzero); d3_SelectSceneContext ignores the result and loads the slot with an object list head of 0 and no MegaCam (d3_InitSceneLevel.c, first test).

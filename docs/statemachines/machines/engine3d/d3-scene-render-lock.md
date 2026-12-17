# Scene render lock counter

Generated from [`data/engine3d/d3-scene-render-lock.json`](../../data/engine3d/d3-scene-render-lock.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene frame render pass order](d3-render-scene-frame.md)

d3_SceneRenderLock is a re-entrancy counter around scene drawing. d3_RenderScene takes it only at 0 and gives it back at the end. Sky drawing and object relighting nest inside it by one level.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-render-lock)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Scene render lock counter](../../svg/engine3d/d3-scene-render-lock.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Held" as s1
    state "Lock value?" as s2
    [*] --> s0
    s0 --> s1: scene-begin
    s1 --> s1: scene-begin
    s1 --> s2: scene-end
    s1 --> s1: sky [lock ≤ 1]
    s1 --> s1: sky
    s0 --> s0: sky
    s0 --> s1: relight-begin
    s1 --> s1: relight-begin
    s1 --> s2: relight-end
    s2 --> s0: [lock ≤ 0]
    s2 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0` | initial | lock <= 0. d3_RenderSceneCameras also requires this state. |  |
| Held | `>0` | normal | A scene pass or relight is running. A second d3_RenderScene call returns at once. |  |
| Lock value? |  | choice | After a release the counter is inspected: at 0 the scene may be drawn again, above 0 an outer pass still owns it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | scene-begin |  | Held | A negative value is clamped to 0 first (0x0043ad2f). | `lock = 1` |  | `0x0043ad71` |
| 1 | Held | scene-begin |  | Held | Rejected: the call returns without drawing. |  |  | `0x0043ad44` |
| 2 | Held | scene-end |  | Lock value? | The frame is finished, so the pass gives back its one level of the lock. | `lock = lock - 1` |  | `0x0043b159` |
| 3 | Held | sky | `lock <= 1` | Held | GOLD d3_RenderSky additionally increments the lock around its layers and decrements it after (d3_RenderSky.c:80, :87). | `sky_drawn = 1` |  | `d3_UpdateAndRenderSky.c:104` |
| 4 | Held | sky |  | Held | Nested deeper than one level: layers are advanced but not drawn. | `sky_drawn = 0` |  | `d3_UpdateAndRenderSky.c:104` |
| 5 | Free | sky |  | Free | GOLD can draw the sky outside a scene pass; it takes and releases the lock around its layers itself. | `sky_drawn = 1` |  | `d3_RenderSky.c:79` |
| 6 | Free | relight-begin |  | Held | GOLD relighting outside a frame: the object holds the lock so no scene pass reads half written vertex colours. | `lock = lock + 1` |  | `0x004532bf` |
| 7 | Held | relight-begin |  | Held | GOLD relighting nested inside another holder: the counter goes one level deeper. | `lock = lock + 1` |  | `0x004532bf` |
| 8 | Held | relight-end |  | Lock value? | Relighting of one object is finished and its level is released. | `lock = lock - 1` |  | `0x00453552` |
| 9 | Lock value? | automatic | `lock <= 0` | Free | Nobody holds the lock any more, so the next d3_RenderScene call will draw. |  |  | `0x0043b159` |
| 10 | Lock value? | automatic |  | Held | An outer holder remains, so scene drawing stays blocked. |  |  | `0x0043b159` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `scene-begin` | d3_RenderScene entry | A frame driver asks to draw the 3D scene. |
| `scene-end` | d3_RenderScene exit | The scene pass reached its end and releases its hold. |
| `sky` | Sky pass request | d3_UpdateAndRenderSky or GOLD d3_RenderSky. |
| `relight-begin` | GOLD d3_UpdateObjectLighting entry | GOLD only: an object starts recomputing its vertex colours and blocks scene drawing while its buffers change. |
| `relight-end` | GOLD d3_UpdateObjectLighting exit | GOLD only: the object finished relighting and releases its hold. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lock` | internal | int | 0 |  | d3_SceneRenderLock (GOLDTL 0x006b86d4, GOLD 0x00633b04). |
| `sky_drawn` | output | bool | 0 |  | Last sky request was allowed to draw. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_RenderScene` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0043ad20` | [`d3_RenderScene.c`](../../../../src/Develop/Units/d3/d3_RenderScene.c) |
| `d3_RenderSceneCameras` | native disassembly | NEAR_MATCHING | GOLDTL `0x004441c0` | [`d3_RenderSceneCameras.c`](../../../../src/Develop/Units/d3/d3_RenderSceneCameras.c) |
| `d3_RenderSky` | C source | RELOC | GOLD `0x0045d4f0` | [`d3_RenderSky.c`](../../../../src/Develop/Units/d3/d3_RenderSky.c) |
| `d3_UpdateAndRenderSky` | C source | RELOC | GOLDTL `0x00459530` | [`d3_UpdateAndRenderSky.c`](../../../../src/Develop/Units/d3/d3_UpdateAndRenderSky.c) |
| `d3_UpdateObjectLighting` | native disassembly | STUB | GOLD `0x00453270` | [`d3_UpdateObjectLighting.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectLighting.c) |

## Notes

- Other files not covered by this machine also change the counter (d3_AttachAnimationToContext in d3_anim_frames.c, d3_UpdateScene, d3_LoadScene, d3_LoadSceneStream, d3_SelectSceneContext, d3_RenderDefaultFrame, d3_CreateSceneResource, d3_SaveSceneFile, UpdateSceneLighting, d3_InitLightBuffers, d3_ResetLightBuffers). They are not modelled here.
- scene-begin takes the lock only when d3_Initialized is set and a camera is active; otherwise d3_RenderScene returns before touching it (0x0043ad3c, 0x0043ad50). Those guards are modelled in d3-render-scene-frame.
- The relight transitions exist only in GOLD (Europa1400Gold.exe 0x00453270, C status STUB, read from bytes).

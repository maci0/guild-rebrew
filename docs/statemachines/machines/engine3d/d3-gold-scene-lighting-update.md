# Scene relight request (GOLD)

Generated from [`data/engine3d/d3-gold-scene-lighting-update.json`](../../data/engine3d/d3-gold-scene-lighting-update.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

GOLD d3_UpdateSceneLighting is called when lights change. Depending on its mode it relights every object at once, or drops the per-object light lists and sets d3_LightingUpdatePending so each object is relit when it is next drawn. The floor light mask is rebuilt in every mode when a floor is loaded.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-scene-lighting-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 6 | `d3_LightingUpdatePending` |

Reviewed: a second reader compared every transition with the code.

![Scene relight request (GOLD)](../../svg/engine3d/d3-gold-scene-lighting-update.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No deferred relight pending" as s0
    state "Deferred relight pending" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [mode == 1 || (mode == 0 && editor)]
    s0 --> s0: update [mode ＞ 1]
    s1 --> s1: update [mode ＞ 1]
    s0 --> s0: update
    s1 --> s1: update
    any_state --> s0: scene-update-end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No deferred relight pending | `0` | initial | Objects keep the vertex colours computed for their current detail page. |  |
| Deferred relight pending | `1` | normal | d3_SelectObjectLod treats every object as needing new lighting even if its detail page did not change (d3_SelectObjectLod.c:67). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `mode == 1 \|\| (mode == 0 && editor)` | Deferred relight pending | A light was added, moved or removed: the cached light node lists of all objects (visit mask 2) are freed and the pending flag is set, spreading the relight over the next drawn frames. | `updates += 1` | `d3_VisitSceneObjectsUntilStopped` `d3_RebuildFloorLightMask` | `GOLD.d3_UpdateSceneLighting.c:49` |
| 1 | No deferred relight pending | update | `mode > 1` | No deferred relight pending | Immediate mode: every model node (mask 0x40) is relit inside this call, used when the result must be visible at once. | `updates += 1` | `d3_VisitSceneNodes` `d3_UpdateObjectLighting` `d3_RebuildFloorLightMask` | `GOLD.d3_UpdateSceneLighting.c:44` |
| 2 | Deferred relight pending | update | `mode > 1` | Deferred relight pending | Immediate relight of all model nodes; the pending flag is not touched. | `updates += 1` | `d3_VisitSceneNodes` `d3_UpdateObjectLighting` `d3_RebuildFloorLightMask` | `GOLD.d3_UpdateSceneLighting.c:44` |
| 3 | No deferred relight pending | update |  | No deferred relight pending | The objects keep their light; only the light on the ground is worked out again. This is mode 0 outside the editor, which rebuilds the floor light mask. | `updates += 1` | `d3_RebuildFloorLightMask` | `GOLD.d3_UpdateSceneLighting.c:40` |
| 4 | Deferred relight pending | update |  | Deferred relight pending | The objects wait for their new light until they are drawn; only the light on the ground is worked out again. This is mode 0 outside the editor, which rebuilds the floor light mask. | `updates += 1` | `d3_RebuildFloorLightMask` | `GOLD.d3_UpdateSceneLighting.c:40` |
| 5 | any state | scene-update-end |  | No deferred relight pending | The scene update has run; the per-frame state is reset, which ends the deferred relight. |  |  | `d3_ResetSceneState.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateSceneLighting(mode) | Game code reports that scene lights changed, for example at a change of daytime or when a light is created. |
| `scene-update-end` | d3_UpdateScene end: d3_ResetSceneState | GOLD d3_UpdateScene (0x0043e4d0) calls d3_ResetSceneState as its last step (0x0043e662), once per scene update. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 0 = only in editor mode, 1 = deferred relight, 2 = immediate relight (any value above 1) | The caller's choice of how urgently objects must be relit. |
| `editor` | input | bool | 0 |  | d3_EditorModeEnabled. |
| `has_floor` | input | bool | 1 |  | d3_CurrentFloor is set. Every update calls d3_RebuildFloorLightMask only when it is; with no floor that call listed in calls is skipped (GOLD.d3_UpdateSceneLighting.c:52). |
| `updates` | output | int | 0 |  | LightingUpdateCount, incremented on every call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSceneLighting` | C source | RELOC | GOLD `0x00453890` | [`GOLD.d3_UpdateSceneLighting.c`](../../../../src/Develop/Unassigned/GOLD.d3_UpdateSceneLighting.c) |
| `d3_RebuildFloorLightMask` | C source | SIZE_MISMATCH | GOLD `0x00441860` | [`d3_RebuildFloorLightMask.c`](../../../../src/Develop/Units/d3/d3_RebuildFloorLightMask.c) |
| `d3_ResetSceneState` | C source | RELOC | GOLD `0x0043e1b0` | [`d3_ResetSceneState.c`](../../../../src/Develop/Units/d3/d3_ResetSceneState.c) |

## Notes

- d3_LightingUpdatePending (GOLD 0x00633b14, named g_633b14 in d3_ResetSceneState.c) is cleared only by GOLD d3_ResetSceneState (store at 0x0043e1c6), whose single caller is the end of d3_UpdateScene (0x0043e662). It is read by d3_SelectObjectLod (0x0043a130) and by d3_RenderSceneObject (0x0043a291), which calls d3_UpdateObjectLighting for each drawn object while it is set.
- The whole call runs with d3_SceneRenderLock raised by one (see d3-scene-render-lock).
- d3_RebuildFloorLightMask (GOLD 0x00441860, SIZE_MISMATCH): its early return when the floor render flags +0x1c70 have mask 2 set or the floor has no light mask (+0x1c null) is checked in native code (0x0044186a-0x0044187c). The rest was read in C only: it invalidates the floor chunks, clears the mask and rebuilds it from the first light found by d3_CollectFloorLightCallback. Its arithmetic is not natively verified.
- The Direct3D 8 editions have a separate UpdateSceneLighting (DieGildeAddOn/game/UpdateSceneLighting.c) not covered by this machine.

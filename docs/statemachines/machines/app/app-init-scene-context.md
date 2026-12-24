# Interior scene loading per building and Objekt type

Generated from [`data/app/app-init-scene-context.json`](../../data/app/app-init-scene-context.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

Interior scenes are loaded on demand into scene contexts (universes). A table entry per Gebaeude category (d3_BuildingCategorySceneIndices) and per Objekt type (init_SceneContextIndices) remembers the context. The first request loads scenes/*gb_<name>.ed3 into a free context; a context marked dirty is reloaded in place and the characters living in it are put back on their positions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-init-scene-context)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Interior scene loading per building and Objekt type](../../svg/app/app-init-scene-context.svg)

```mermaid
stateDiagram-v2
    state "No context" as s0
    state "Scene in a context" as s1
    state "Context marked for reload" as s2
    [*] --> s0
    s0 --> s1: request [load_ok]
    s0 --> s0: request
    s1 --> s1: request
    s1 --> s2: mark-dirty
    s2 --> s1: request [load_ok]
    s2 --> s2: request
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No context | `0xff` | initial | The interior of this building category or Objekt type has never been shown in this session. |  |
| Scene in a context |  | normal | The interior is in memory. Entering the building needs no loading. |  |
| Context marked for reload |  | normal | The scene is in memory but out of date, for example after the building changed. The next request loads it again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No context | request | `load_ok` | Scene in a context | The screen fades to black if the player would see the load, a free context is taken and the scene file is loaded, with progress callback 0x526bf0 when the screen was faded. The scene objects are then passed through the callbacks at 0x5105a0 and 0x510bd0, whose work is outside this slice. | `loads++`<br>`faded = visible` | `d2_StartScreenFade` `main_RunFrameLoop` `d3_FindFreeSceneContext` `d3_SelectSceneContext` `init_GetGebaeudeSceneName` `d3_LoadScene` `d3_UpdateSceneDetailLevel` `d3_TraverseSceneObjects` | `init_LoadGebaeudeScene.c:292` |
| 1 | No context | request |  | No context | The scene file could not be loaded and the table entry stays empty. init_LoadGebaeudeScene selects the previous context again; init_LoadObjektScene leaves the new context selected. | `faded = visible` | `d2_StartScreenFade` `main_RunFrameLoop` `d3_FindFreeSceneContext` `d3_SelectSceneContext` `init_GetGebaeudeSceneName` `d3_LoadScene` | `init_LoadGebaeudeScene.c:278` |
| 2 | Scene in a context | request |  | Scene in a context | Already loaded and the reload byte (universe + 0x3d5) is 0: nothing to do. |  |  | `init_LoadGebaeudeScene.c:299` |
| 3 | Scene in a context | mark-dirty |  | Context marked for reload | Something asked for a rebuild of this interior. The writer of the reload byte is outside this slice; the cited line is where the byte is read. |  |  | `init_LoadGebaeudeScene.c:299` |
| 4 | Context marked for reload | request | `load_ok` | Scene in a context | The scene is loaded again into the same context and its walk map is rebuilt. Characters in that context keep their position; those still at the origin are placed at dummy_TRANSPORTER, a random dummy, dummy_EINGANG (entrance) or dummy_TRANSPORTER_ENTRY. | `loads++`<br>`faded = visible` | `d2_StartScreenFade` `main_RunFrameLoop` `d3_SelectSceneContext` `d3_LoadScene` `d3sm_Destroy` `d3sm_GetSceneSuperMap` `d3sm_Rebuild` `d3_TraverseSceneObjects` `CompareVector3WithinTolerance` `ch_SelectRandomDummy` `d3_FindSceneObject` `d3_TransformPoint` `ch_SetPosition` | `init_LoadGebaeudeScene.c:356` |
| 5 | Context marked for reload | request |  | Context marked for reload | The reload failed; the context stays marked. init_LoadGebaeudeScene selects the previous context again; init_LoadObjektScene leaves the reloaded context selected. |  | `d2_StartScreenFade` `main_RunFrameLoop` `d3_SelectSceneContext` `init_GetGebaeudeSceneName` `d3_LoadScene` | `init_LoadGebaeudeScene.c:319` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | init_LoadGebaeudeScene / init_LoadObjektScene | The game needs the interior of a building category or Objekt type, for example because the player enters it. |
| `mark-dirty` | Reload byte set | Some code sets the reload byte of the scene context so that the interior is rebuilt at the next request. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `load_ok` | input | bool | 1 |  | d3_LoadScene() succeeded. |
| `visible` | input | bool | 1 |  | gm_InWorldHud is set and no modal overlay is counted, so the player would see the load. |
| `faded` | output | bool | 0 |  | The screen was faded to black before loading. |
| `loads` | output | int | 0 |  | Scene files loaded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `init_LoadGebaeudeScene` | C source | RELOC | GOLDTL `0x005110d0` | [`init_LoadGebaeudeScene.c`](../../../../src/Develop/DieGildeAddOn/game/init_LoadGebaeudeScene.c) |
| `init_LoadObjektScene` | C source | RELOC | GOLDTL `0x00510c90` | [`init_LoadObjektScene.c`](../../../../src/Develop/DieGildeAddOn/game/init_LoadObjektScene.c) |

## Notes

- init_LoadGebaeudeScene is read from C. The branch structure of init_LoadObjektScene was read from the GoldTL bytes at 0x510c90; it agrees with the C source. init_LoadGebaeudeScene: GOLD 0x0050dc30, GOLDDE 0x0050dc30, GOLDTL 0x005110d0 and GOLDDETL 0x004fbda0. init_LoadObjektScene: GOLD 0x0050d7f0, GOLDDE 0x0050d7f0, GOLDTL 0x00510c90 and GOLDDETL 0x004fb960.
- Both functions pause the game clock callback (gm_AdvanceGameClock) around the load when mode bit 0x08 is set and it was not already paused, and resume it on every exit path.
- Differences of init_LoadObjektScene: it fades before the cache check with loop flags | 0x100080 (the Gebaeude version uses | 0x80 and, for a first load, also fades when d2_InsideBuildingActive is set), traverses with mask 0x1e0 instead of 0x160, calls ch_PlaceOnGround for characters that keep their position, and on a failed d3_LoadScene jumps straight to the clock resume (0x00510db7 and 0x00510e6b to 0x00511011) without selecting the saved context again.
- When no free context exists the code reports "init_LoadGebaeudeScene:Could not find a free universe..." and still continues with index -1.
- No transition back to unloaded exists in these two functions. d3_ResetSceneContextIndices, called from main_OpenEngine, is outside this slice.

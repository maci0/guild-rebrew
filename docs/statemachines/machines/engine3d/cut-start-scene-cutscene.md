# Scene cutscene start sequence

Generated from [`data/engine3d/cut-start-scene-cutscene.json`](../../data/engine3d/cut-start-scene-cutscene.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Scene context (universe) slot lifecycle](d3-scene-context.md)

cut_StartSceneCutscene loads a cutscene scene into a free context, sets floor detail from the terrain detail option, raises the cutscene depth counter and starts the black fade. Each step event is the next phase of the one call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-start-scene-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Scene cutscene start sequence](../../svg/engine3d/cut-start-scene-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Not starting" as s0
    state "Scene loaded in a free context" as s1
    state "Floor detail applied" as s2
    state "Cutscene scene armed" as s3
    [*] --> s0
    s0 --> s0: start [skip_mode]
    s0 --> s1: start
    s1 --> s2: step [has_floor]
    s1 --> s3: step
    s2 --> s3: step
    s3 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not starting |  | initial | No scene cutscene is being started. |  |
| Scene loaded in a free context |  | normal | The cutscene's own 3D scene sits in a spare context and is the current scene; the town scene is parked. |  |
| Floor detail applied |  | normal | The cutscene terrain uses the detail level the player chose in the options. |  |
| Cutscene scene armed |  | normal | The cutscene counts as running: the depth counter is raised and the event system is pointed away from the town context. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not starting | start | `skip_mode` | Not starting | The player is skipping cutscenes, so no scene is loaded and nothing is shown. |  |  | `cut_StartSceneCutscene.c:57` |
| 1 | Not starting | start |  | Scene loaded in a free context | The free context s is selected, 'scenes/*<name>' is loaded, then context 0 is selected quietly and s again. |  | `d3_FindFreeSceneContext` `d3_SelectSceneContext` `d3_LoadScene` | `cut_StartSceneCutscene.c:63` |
| 2 | Scene loaded in a free context | step | `has_floor` | Floor detail applied | Low terrain detail (option 0) gives the cutscene terrain the coarse mesh, any other setting the fine mesh. | `render_flags = terrain_detail == 0 ? ((render_flags & 0xeb) \| 8) : ((render_flags & 0xe7) \| 4)`<br>`detail_level = terrain_detail == 0 ? 1 : 0` | `d3_SetFloorDetailLevel` | `cut_StartSceneCutscene.c:71` |
| 3 | Scene loaded in a free context | step |  | Cutscene scene armed | A cutscene scene without terrain skips the detail step and is armed directly; as on the other path, the screen surface is cleared only when cutscene flag 0x20 at +0x26 is set and the winter lighting preset is applied only when gm_GetSeason returns 3. | `ctx_id = -2`<br>`depth++` | `d2_ClearSurface` `d3_ApplySceneLightingPreset` | `cut_StartSceneCutscene.c:102` |
| 4 | Floor detail applied | step |  | Cutscene scene armed | The screen surface is cleared when cutscene flag 0x20 at +0x26 is set and the winter lighting preset is applied when gm_GetSeason returns 3. | `ctx_id = -2`<br>`depth++` | `d2_ClearSurface` `d3_ApplySceneLightingPreset` | `cut_StartSceneCutscene.c:102` |
| 5 | Cutscene scene armed | step |  | Not starting | The scene UI callback at +0x210 of the +0x3c8 block is called with code 4 when the scene and callback exist, cut_SceneScriptId takes evt_LastGfxScriptId, textures are precached, the black overlay sprite is released if one is held, and a fade from 'BLACK' over 0x5a ticks with flags 0xa starts. |  | `d3_PrecacheAllSceneTextures` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` | `cut_StartSceneCutscene.c:104` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | cut_StartSceneCutscene(sceneName) | A scripted cutscene asks to play in the named scene. |
| `step` | next phase | The same call continues with its next block; no outside stimulus is involved. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `skip_mode` | input | bool | 0 |  | cut_SkipMode != 0. |
| `has_floor` | input | bool | 1 |  | The loaded scene has a floor (d3_CurrentFloor != 0). |
| `terrain_detail` | input | int | 0 | 0..2 | d3_TerrainDetailSetting. |
| `render_flags` | internal | int | 0 |  | Floor renderFlags byte. |
| `detail_level` | output | int | 0 |  | Level passed to d3_SetFloorDetailLevel. |
| `depth` | output | int | 0 |  | cut_SceneCutsceneDepth. |
| `ctx_id` | output | int | 0 |  | evt_ActiveContextId. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_StartSceneCutscene` | C source | RELOC | GOLDTL `0x004e4730` | [`cut_StartSceneCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_StartSceneCutscene.c) |

## Notes

- cut_SceneCutsceneDepth is decremented in cut_CleanupCutscene.c:68, outside this slice part.

# Scene context (universe) slot lifecycle

Generated from [`data/engine3d/d3-scene-context.json`](../../data/engine3d/d3-scene-context.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md)

Tracks one of the 64 scene context slots in d3_Universes. A slot is created on first selection, becomes the current context, is parked when another slot is selected and is emptied again by d3_DisposeSceneContext. Every transition is one call of the listed function.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-context)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 14 | `d3_CurrentContextIndex, d3_Universes[i]` |

Reviewed: a second reader compared every transition with the code.

![Scene context (universe) slot lifecycle](../../svg/engine3d/d3-scene-context.svg)

```mermaid
stateDiagram-v2
    state "Free slot" as s0
    state "Current context" as s1
    state "Initialized, parked" as s2
    [*] --> s0
    s0 --> s0: select [!index_valid]
    s2 --> s2: select [!index_valid]
    s1 --> s1: select [!index_valid]
    s0 --> s1: select
    s2 --> s1: select
    s1 --> s1: select
    s1 --> s2: select-other
    s2 --> s0: dispose [index_valid && used]
    s2 --> s2: dispose [index_valid]
    s0 --> s0: dispose [index_valid]
    s1 --> s1: dispose [index_valid]
    s0 --> s0: dispose
    s2 --> s2: dispose
    s1 --> s1: dispose
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free slot |  | initial | Object list head (+0x80) and render list head (+0xa4) are 0. d3_FindFreeSceneContext reports a slot as free when the bytes at +0x3d4 and +0x3d5 are both 0. |  |
| Current context |  | normal | d3_CurrentContextIndex names this slot and d3_ActiveScene points at it. The scene globals hold its lists, floor, sky, lighting and fog. | [d3_SelectSceneContext call phases](d3-select-scene-context-steps.md) |
| Initialized, parked |  | normal | The slot holds the saved lists, floor, sky, flags, lighting preset, fog palette and MegaCam transform. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free slot | select | `!index_valid` | Free slot | An index of 64 or more is rejected; nothing changes and the caller gets 0. | `ret = 0` |  | `GOLDTL.d3_SelectSceneContext.c:77` |
| 1 | Initialized, parked | select | `!index_valid` | Initialized, parked | An index of 64 or more is rejected; nothing changes and the caller gets 0. | `ret = 0` |  | `GOLDTL.d3_SelectSceneContext.c:77` |
| 2 | Current context | select | `!index_valid` | Current context | An index of 64 or more is rejected; nothing changes and the caller gets 0. | `ret = 0` |  | `GOLDTL.d3_SelectSceneContext.c:77` |
| 3 | Free slot | select |  | Current context | The target has no object list, so d3_InitSceneLevel spawns its MegaCam and default lighting before the globals are loaded from the slot. | `ret = 1`<br>`switched = quiet ? switched : 1` | `d3_InitSceneLevel` | `GOLDTL.d3_SelectSceneContext.c:202` |
| 4 | Initialized, parked | select |  | Current context | Globals are loaded from the slot and d3_CurrentContextIndex and d3_ActiveScene are updated. | `ret = 1`<br>`switched = quiet ? switched : 1` |  | `GOLDTL.d3_SelectSceneContext.c:205` |
| 5 | Current context | select |  | Current context | Selecting the current index does no work apart from the switched flag. | `ret = 1`<br>`switched = quiet ? switched : 1` |  | `GOLDTL.d3_SelectSceneContext.c:336` |
| 6 | Current context | select-other |  | Initialized, parked | The outgoing context saves list heads, floor, sky, universe state flags, ambient and light vectors, lighting preset (0x2a0 bytes), fog palette (0x48 bytes) and the MegaCam position and rotation. Empty lists are stored as 0. |  |  | `GOLDTL.d3_SelectSceneContext.c:81` |
| 7 | Initialized, parked | dispose | `index_valid && used` | Free slot | The slot is selected quietly, every object and mesh object is disposed, floor, sky and the +0x348 resource are freed, d3_UniverseStateFlags and d3_MegaCamera are zeroed and the previous context is selected again. The emptied lists are then saved as 0. The byte at +0 and the bytes +0x3d4 and +0x3d5 stay set, so d3_FindFreeSceneContext still reports the slot as taken. | `ret = 1` | `d3_SelectSceneContext` `d3_DisposeObject` `d3_FreeMeshObject` `d3_ReleaseRenderDeviceContext` `d3_FreeSkyDome` `m_FreeTracked` | `d3_DisposeSceneContext.c:54` |
| 8 | Initialized, parked | dispose | `index_valid` | Initialized, parked | The slot saved an empty object list (+0x80 is 0), nothing is torn down. | `ret = 1` |  | `d3_DisposeSceneContext.c:54` |
| 9 | Free slot | dispose | `index_valid` | Free slot | Disposing a slot that was never used does nothing and still reports success. | `ret = 1` |  | `d3_DisposeSceneContext.c:54` |
| 10 | Current context | dispose | `index_valid` | Current context | Disposing the current index clears the scene in place: all objects, floor and sky are freed, lighting, fog and universe flags are reset, the four scene cameras are recreated and the slot bytes +0, +0x3d4 and +0x3d5 are zeroed. The slot stays current. | `ret = 1` | `d3_ClearSceneState` | `d3_DisposeSceneContext.c:83` |
| 11 | Free slot | dispose |  | Free slot | An index outside 0..63 is rejected with result 0. | `ret = 0` |  | `d3_DisposeSceneContext.c:52` |
| 12 | Initialized, parked | dispose |  | Initialized, parked | An index outside 0..63 is rejected with result 0. | `ret = 0` |  | `d3_DisposeSceneContext.c:52` |
| 13 | Current context | dispose |  | Current context | An index outside 0..63 is rejected with result 0. | `ret = 0` |  | `d3_DisposeSceneContext.c:52` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `select` | d3_SelectSceneContext(this, quiet) | Select this slot. |
| `select-other` | d3_SelectSceneContext(other, quiet) | Another valid slot is selected while this one is current. |
| `dispose` | d3_DisposeSceneContext(this) | Dispose this slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `index_valid` | input | bool | 1 |  | contextIndex is below 0x40 (select) or within 0..0x3f (dispose). |
| `quiet` | input | bool | 0 |  | Second argument of d3_SelectSceneContext. Nonzero skips the supermap, fog and switched flag work. |
| `used` | input | bool | 1 |  | The saved object list head of the slot (+0x80, read through d3_SceneContextSlots, which starts 0x80 bytes into d3_Universes) is nonzero. d3_DisposeSceneContext only tears down a parked slot when it is set. |
| `switched` | output | bool | 0 |  | d3_SceneContextSwitched. Set by every select call with quiet == 0. |
| `ret` | output | int | 0 |  | Return value of the last call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SelectSceneContext` | C source | RELOC | GOLDTL `0x004432d0` | [`GOLDTL.d3_SelectSceneContext.c`](../../../../src/Develop/Units/d3/GOLDTL.d3_SelectSceneContext.c) |
| `d3_DisposeSceneContext` | C source | RELOC | GOLDTL `0x004437a0` | [`d3_DisposeSceneContext.c`](../../../../src/Develop/Units/d3/d3_DisposeSceneContext.c) |
| `d3_ClearSceneState` | C source | RELOC | GOLDTL `0x00442e30` | [`d3_ClearSceneState.c`](../../../../src/Develop/Units/d3/d3_ClearSceneState.c) |
| `d3_InitSceneLevel` | C source | RELOC | GOLDTL `0x00443030` | [`d3_InitSceneLevel.c`](../../../../src/Develop/Units/d3/d3_InitSceneLevel.c) |
| `d3_FindFreeSceneContext` | C source | EXACT | GOLDTL `0x00413160` | [`d3_FindFreeSceneContext.c`](../../../../src/Develop/Units/d3/d3_FindFreeSceneContext.c) |

## Sub-machines

- [d3_SelectSceneContext call phases](d3-select-scene-context-steps.md): Phases of one d3_SelectSceneContext call that really switches context. The call event enters the first phase, each step event is the next phase inside the same call.
- [Scene cutscene start sequence](cut-start-scene-cutscene.md): cut_StartSceneCutscene loads a cutscene scene into a free context, sets floor detail from the terrain detail option, raises the cutscene depth counter and starts the black fade. Each step event is the next phase of the one call.
- [Universe state flags (released scene buffers)](d3-universe-state-flags.md): d3_UniverseStateFlags records which runtime buffers of the current context are marked released: bit 1 for inflated object banks, bit 2 for floor geometry. The deinit call stores its argument, the init call clears the bits it was given. Only GOLD acts on bit 1; GOLDTL and GOLDDETL store it without touching objects.
- [World scene and terrain load sequence](d3-load-scene-and-terrain.md): d3_LoadSceneAndTerrain replaces the world scene in context 0. It parks on context 1 so context 0 can be disposed, loads the stream, builds the path grid supermap and binds building objects. Each step event is the next statement group of the one call.

## Notes

- GOLD uses a 0x3e0 byte slot, GOLDTL and GOLDDETL 0x3dc. GOLD d3_DisposeSceneContext is the same code with d3_ClearSceneState, d3_FreeMeshObject, d3_DestroyFloor and d3_FreeSkyDome as callees. GOLD d3_SelectSceneContext (0x004478e0, STUB in C) was read natively. It has the same steps in the same order as GOLDTL: index check against 0x40 (0x004478e9), save of the outgoing slot (stride 0x3e0), d3_InitializeSceneLevel for an empty target (0x00447b6e), MegaCam restore through d3_SetNodePosition, d3_SetObjectRotation and d3_SetActiveCamera, supermap rebuild (d3sm_Rebuild, d3sm_CreateMap, d3_TraverseSceneObjects, d3sm_Destroy) and d3_SetFog (0x00447dde). GOLD adds two things: when the second argument is 0 and the buffer at 0x00fb9908 is in use it is freed with m_FreeTracked and its three globals zeroed (0x0044791e), and on every 16th switch with hardware rendering, a device and a free render lock it calls EvictManagedTextures (vtable +0x2c, 0x00447e27). Selecting the current index sets the switched flag only when the second argument is 0, as in GOLDTL.
- The bytes at +0x3d4 and +0x3d5 that d3_FindFreeSceneContext tests are written by callers outside this slice part (for example the init_ scene loaders). Only their reset in d3_ClearSceneState is covered here.
- d3_Shutdown walks all 64 slots and disposes their objects as well; it is listed with d3-engine-init.

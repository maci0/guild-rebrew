# Scene frame render pass order

Generated from [`data/engine3d/d3-render-scene-frame.json`](../../data/engine3d/d3-render-scene-frame.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

Orders the stages of one d3_RenderScene call in the Direct3D 8 editions: clear, floor visibility, lights, shadows, fog, sky, terrain, objects, reflections, alpha list, shadow patches, water and the scene list. A call runs only when the engine is initialised, a camera is active and the scene render lock is free.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-render-scene-frame)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 23 | 34 |  |

Reviewed: a second reader compared every transition with the code.

![Scene frame render pass order](../../svg/engine3d/d3-render-scene-frame.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Clear viewport" as s1
    state "Floor present?" as s2
    state "Floor cell visibility" as s3
    state "Collect lights" as s4
    state "Shadows enabled?" as s5
    state "Build shadows" as s6
    state "Floor fog?" as s7
    state "Floor fog range" as s8
    state "Begin scene pass" as s9
    state "Sky present?" as s10
    state "Sky" as s11
    state "Floor present?" as s12
    state "Floor terrain" as s13
    state "Root objects" as s14
    state "Reflection target?" as s15
    state "Planar reflections" as s16
    state "Alpha render list" as s17
    state "Shadows enabled?" as s18
    state "Shadow patches" as s19
    state "Floor present?" as s20
    state "Water cells" as s21
    state "Scene list and end pass" as s22
    [*] --> s0
    s0 --> s1: render [initialized && has_camera && lock ≤ 0]
    s0 --> s0: render
    s1 --> s2: step
    s2 --> s3: [has_floor]
    s2 --> s4
    s3 --> s4: step
    s4 --> s5: step [flickers]
    s4 --> s5: step
    s5 --> s6: [shadows]
    s5 --> s7
    s6 --> s7: step
    s7 --> s8: [has_floor && fog_clamp]
    s7 --> s8: [has_floor]
    s7 --> s9
    s8 --> s9: step
    s9 --> s10: step
    s10 --> s11: [has_sky]
    s10 --> s12
    s11 --> s12: step
    s12 --> s13: [has_floor]
    s12 --> s14
    s13 --> s14: step
    s14 --> s15: step
    s15 --> s16: [has_reflection]
    s15 --> s17
    s16 --> s17: step
    s17 --> s18: step
    s18 --> s19: [shadows]
    s18 --> s20
    s19 --> s20: step
    s20 --> s21: [has_floor]
    s20 --> s22
    s21 --> s22: step
    s22 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No frame in progress. A negative lock is reset to 0 on entry to the call. |  |
| Clear viewport |  | normal | lock = 1, IDirect3DDevice8::Clear on d3_ViewportRect, frame depth range reset. |  |
| Floor present? |  | choice | Checks whether the scene has terrain. Interiors and menu scenes have no floor, so the cell visibility test is skipped for them. |  |
| Floor cell visibility |  | normal | d3_UpdateFloorVisibility tests the 8x8 floor cells against the frustum and stores the visible flag and view distance per cell. |  |
| Collect lights |  | normal | Planar reflection target cleared, d3_CollectSceneLights. Light flickers are updated when the first argument is set. |  |
| Shadows enabled? |  | choice | Checks the shadow bits of the graphics quality setting. With shadows switched off in the options no shadow textures are built this frame. |  |
| Build shadows |  | normal | d3_BuildSceneShadows. |  |
| Floor fog? |  | choice | Decides how the fog range is set for this frame. Only outdoor scenes with terrain get distance fog tied to the visible floor. |  |
| Floor fog range |  | normal | With fog and the floor clamp on, the fog range follows d3_CalcFloorFogDistance. The fog start and end render states 0x24 and 0x25 are written for any floor. |  |
| Begin scene pass |  | normal | Render state 0x8b = -1, d3_BeginScenePass. |  |
| Sky present? |  | choice | Checks whether a sky dome is attached. Interiors have none, so the sky stage is skipped. |  |
| Sky |  | normal | The sky dome and its cloud layers are drawn first so that everything else covers them. Details are in the sky dome machine. | [Sky dome update and draw](d3-sky-dome-update.md) |
| Floor present? |  | choice | Checks for terrain again before drawing the ground of the town map. |  |
| Floor terrain |  | normal | d3_RenderFloorTerrain. |  |
| Root objects |  | normal | Render state 0x89 = 1, d3_RenderRootSceneObjects for every node of d3_VisibleObjectListHead. |  |
| Reflection target? |  | choice | Checks whether an object drawn in this frame registered a mirror surface, such as a polished floor. |  |
| Planar reflections |  | normal | d3_RenderPlanarReflections. |  |
| Alpha render list |  | normal | Walks d3_AlphaRenderListHead, selects lights per group, sets texture, material state and cull mode per draw node and draws the subset. | [Render material state cache](d3-render-material-state.md) |
| Shadows enabled? |  | choice | Checks the shadow quality bits a second time before the shadow textures built earlier are laid over the ground. |  |
| Shadow patches |  | normal | d3_RenderShadowPatches. |  |
| Floor present? |  | choice | Checks for terrain before drawing the water cells, which must come after solid geometry because they are transparent. |  |
| Water cells |  | normal | d3_RenderWaterFloorCells. The second argument selects whether d3_UpdateAnimatedFloorMaterials advances texture frames, scroll and wave phases. |  |
| Scene list and end pass |  | normal | Render node pool cleared, alpha list emptied, d3_RenderSceneList, d3_EndScenePass, frame statistics copied. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | render | `initialized && has_camera && lock <= 0` | Clear viewport | A negative lock is first set to 0 at 0x0043ad2f. | `lock = 1` |  | `0x0043ad71` |
| 1 | Idle | render |  | Idle | Engine not initialised, lock held or no camera: return without drawing. |  |  | `0x0043ad44` |
| 2 | Clear viewport | step |  | Floor present? | The cleared viewport is ready, so the frame goes on to work out which parts of the map the camera can see. |  |  | `0x0043ad85` |
| 3 | Floor present? | automatic | `has_floor` | Floor cell visibility | An outdoor scene: mark which 8x8 floor chunks lie inside the camera view so later stages skip the rest. |  | `d3_UpdateFloorVisibility` | `0x0043ada9` |
| 4 | Floor present? | automatic |  | Collect lights | No terrain in this scene: go straight to gathering the lights. |  | `d3_CollectSceneLights` | `0x0043adc9` |
| 5 | Floor cell visibility | step |  | Collect lights | Floor chunks are marked; next gather the lights that shine on the visible scene. |  | `d3_CollectSceneLights` | `0x0043adc9` |
| 6 | Collect lights | step | `flickers` | Shadows enabled? | The caller asked for animated lights, so torches and fires change brightness before shadows are built. |  | `d3_UpdateSceneLightFlickers` | `0x0043add9` |
| 7 | Collect lights | step |  | Shadows enabled? | The caller did not ask for flicker, for example in a paused or secondary view, so lights keep their brightness. |  |  | `0x0043add7` |
| 8 | Shadows enabled? | automatic | `shadows` | Build shadows | Shadows are enabled in the options: build the shadow textures for the visible objects. |  | `d3_BuildSceneShadows` | `0x0043ade7` |
| 9 | Shadows enabled? | automatic |  | Floor fog? | Shadows are disabled in the options: skip shadow building. |  |  | `0x0043ade5` |
| 10 | Build shadows | step |  | Floor fog? | Shadow textures are ready; next set the fog distance. |  |  | `0x0043adec` |
| 11 | Floor fog? | automatic | `has_floor && fog_clamp` | Floor fog range | Outdoor scene with fog and the floor clamp on: the fog end is pulled in to the distance of the farthest visible floor so the map edge fades out. |  | `d3_CalcFloorFogDistance` `d3_SetFogRange` | `0x0043ae1d` |
| 12 | Floor fog? | automatic | `has_floor` | Floor fog range | Only the fog start and end render states are written. |  |  | `0x0043ae84` |
| 13 | Floor fog? | automatic |  | Begin scene pass | No terrain: the fog settings stay as the scene set them and drawing starts. |  | `d3_BeginScenePass` | `0x0043aec5` |
| 14 | Floor fog range | step |  | Begin scene pass | Fog range is set; open the Direct3D scene pass. |  | `d3_BeginScenePass` | `0x0043aec5` |
| 15 | Begin scene pass | step |  | Sky present? | The device is ready to draw; the first thing to consider is the sky. |  |  | `0x0043aeca` |
| 16 | Sky present? | automatic | `has_sky` | Sky | A sky dome exists: update and draw it behind everything else. |  | `d3_UpdateAndRenderSky` | `0x0043aed7` |
| 17 | Sky present? | automatic |  | Floor present? | No sky in this scene (interior): continue with the ground. |  |  | `0x0043aed4` |
| 18 | Sky | step |  | Floor present? | Sky is drawn; continue with the ground. |  |  | `0x0043aedf` |
| 19 | Floor present? | automatic | `has_floor` | Floor terrain | Draw the terrain mesh of the town map. |  | `d3_RenderFloorTerrain` | `0x0043aee9` |
| 20 | Floor present? | automatic |  | Root objects | No terrain: draw the scene objects directly (interior rooms are objects). |  | `d3_RenderRootSceneObjects` | `0x0043af1e` |
| 21 | Floor terrain | step |  | Root objects | Terrain is drawn; next come buildings, characters and props. |  | `d3_RenderRootSceneObjects` | `0x0043af1e` |
| 22 | Root objects | step |  | Reflection target? | All opaque root objects are queued or drawn; check whether one of them asked for a mirror image. |  |  | `0x0043af35` |
| 23 | Reflection target? | automatic | `has_reflection` | Planar reflections | A mirror surface was registered: draw the scene again mirrored into it. |  | `d3_RenderPlanarReflections` | `0x0043af3a` |
| 24 | Reflection target? | automatic |  | Alpha render list | No mirror surface: go on to the transparent geometry collected while drawing objects. |  | `d3_SelectActiveObjectLights` `d3_SetRenderMaterialState` | `0x0043af50` |
| 25 | Planar reflections | step |  | Alpha render list | Reflections are done; draw the transparent geometry collected while drawing objects. |  | `d3_SelectActiveObjectLights` `d3_SetRenderMaterialState` | `0x0043af50` |
| 26 | Alpha render list | step |  | Shadows enabled? | All transparent objects are drawn and the drawing settings go back to normal. The cull mode is restored from d3_CullDisabled and render state 0x89 is set to 0. |  |  | `0x0043b084` |
| 27 | Shadows enabled? | automatic | `shadows` | Shadow patches | Lay the projected shadow textures over the ground and objects. |  | `d3_RenderShadowPatches` | `0x0043b0b0` |
| 28 | Shadows enabled? | automatic |  | Floor present? | Shadows are off: nothing to overlay. |  |  | `0x0043b0a8` |
| 29 | Shadow patches | step |  | Floor present? | Shadow patches are drawn; water is next. |  |  | `0x0043b0b8` |
| 30 | Floor present? | automatic | `has_floor` | Water cells | Draw rivers and the sea. The second call argument decides whether waves and scrolling textures advance this frame. |  | `d3_RenderWaterFloorCells` `d3_UpdateAnimatedFloorMaterials` | `0x0043b0c7` |
| 31 | Floor present? | automatic |  | Scene list and end pass | No terrain, so no water: finish the frame. |  | `m_pool_clear` `d3_RenderSceneList` `d3_EndScenePass` | `0x0043b0e2` |
| 32 | Water cells | step |  | Scene list and end pass | Water is drawn: flush the remaining queued geometry and close the pass. |  | `m_pool_clear` `d3_RenderSceneList` `d3_EndScenePass` | `0x0043b0e2` |
| 33 | Scene list and end pass | step |  | Idle | The frame is complete. The render lock is given back so the next frame, or a nested viewport, may draw. | `lock = lock - 1`<br>`frames++` |  | `0x0043b159` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `render` | d3_RenderScene() | One call from d3_RenderSceneCameras or another frame driver. |
| `step` | Next stage | Advance to the next stage inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `initialized` | input | bool | 1 |  | d3_Initialized. |
| `has_camera` | input | bool | 1 |  | d3_ActiveCamera is not null. |
| `lock` | internal | int | 0 |  | d3_SceneRenderLock. Detailed in d3-scene-render-lock. |
| `has_floor` | input | bool | 1 |  | d3_CurrentFloor is not null. |
| `flickers` | input | bool | 1 |  | First argument update_light_flickers. |
| `shadows` | input | bool | 1 |  | d3_RenderQualityFlags & 0x1c is nonzero. |
| `fog_clamp` | input | bool | 1 |  | d3_FogEnabled and d3_FloorFogClampEnabled are both set. |
| `has_sky` | input | bool | 1 |  | d3_ActiveSky is not null. |
| `has_reflection` | input | bool | 0 |  | d3_PlanarReflectionTarget was set while the root objects were drawn. |
| `frames` | output | int | 0 |  | Completed frames. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_RenderScene` | native disassembly | NEAR_MATCHING | GOLDTL `0x0043ad20` | [`d3_RenderScene.c`](../../../../src/Develop/Units/d3/d3_RenderScene.c) |
| `d3_RenderScene` | C source | NEAR_MATCHING | GOLD `0x0043e200` | [`d3_RenderScene.c`](../../../../src/Develop/Units/d3/d3_RenderScene.c) |
| `d3_RenderFloor` | native disassembly | STUB | GOLD `0x004439e0` | [`d3_RenderFloor.c`](../../../../src/Develop/Units/d3/d3_RenderFloor.c) |
| `d3_UpdateFloorVisibility` | native disassembly | NEAR_MATCHING | GOLDTL `0x00441050` | [`d3_UpdateFloorVisibility.c`](../../../../src/Develop/Units/d3/d3_UpdateFloorVisibility.c) |
| `d3_UpdateAnimatedFloorMaterials` | C source | RELOC | GOLDTL `0x00440670` | [`d3_UpdateAnimatedFloorMaterials.c`](../../../../src/Develop/Units/d3/d3_UpdateAnimatedFloorMaterials.c) |

## Sub-machines

- [GOLD per object vertex relighting](d3-object-lighting-update.md): GOLD d3_UpdateObjectLighting recomputes the vertex colours of one object: select the LOD page, refresh the view transform, fill ambient light, collect and accumulate the lights that reach the object, convert to vertex colours and update child lights.
- [Render material state cache](d3-render-material-state.md): Caches the Direct3D blend, alpha test, cull and sphere map state so d3_SetRenderMaterialState only issues device calls when a draw node needs a different state. The blend mode is opaque, alpha blended or additive.
- [Scene cell tree frustum walk](d3-frustum-cell-visibility.md): Walks the scene quad tree once per frame. The frustum test byte of each cell selects one of three actions: stamp every object of the cell, descend into the four children, or stop.
- [Scene render lock counter](d3-scene-render-lock.md): d3_SceneRenderLock is a re-entrancy counter around scene drawing. d3_RenderScene takes it only at 0 and gives it back at the end. Sky drawing and object relighting nest inside it by one level.
- [Shadow map slot per object and light](d3-shadow-map-slot.md): Each shadow casting node owns four shadow slots in its model data. d3_UpdateNodeShadowMap binds a slot to a light, gives it a blob texture or a cached render texture, and re-renders the projected shadow when the light direction moved or the covered floor cells changed LOD.
- [Viewport and debug camera dispatch](d3-render-scene-cameras.md): d3_RenderSceneCameras draws either one full viewport or the four editor viewports (top, front, side, main camera), then formats a status line for the selected debug node by its node kind.

## Notes

- GOLDTL and GOLDDETL share this order (GOLDDETL 0x00433ae0). The C body is SIZE_MISMATCH, so the order was read from the GOLDTL bytes; the call sequence matches the C.
- GOLD (software and Direct3D 7 path, 0x0043e200, RELOC) uses a different order read from its C body: clear, floor fog and d3_RenderFloor, d3_CollectFlaggedObjects, scene objects through d3_VisitSceneObjectsUntilStopped, the effect list through d3_UpdateAndRenderEffect, d3_RenderSky, overlay objects, mirrored objects when bit 0x40 of the quality flags and a mirror target are set, then d3_FlushRenderQueues. Its lock is the same counter (0x633b04).
- GOLD d3_RenderFloor (0x004439e0, 10143 bytes) is a STUB in C. Read natively: it returns at once when the byte at 0x00633450 or the camera at 0x00fc2dec is 0 (0x004439f0, 0x004439fd), and bit 1 of floor+0x1c70 picks full bright light (zero ambient, white diffuse) over the scene ambient and floor colours (0x00443a3b). Its calls in order are d3_UpdateFloorChunkLods, d3_AcquireFloorTileTexture, d3_ClassifyMeshClipFlags, d3_UpdateAnimatedFloorMaterials, then d3_EnsureTextureSurface, d3_LockSurface, d3_BlitFloorTileCells, d3_UnlockSurface and d3_BuildTextureMipMaps for the tile texture, and d3_PrepareFloorWaterBatch. The per vertex and per cell arithmetic between these calls was not reversed; it sets no state this machine uses.
- d3_UpdateFloorVisibility (NEAR_MATCHING) matches its C in the GOLDTL bytes: per cell it stores the frustum test result at +0x11 (0x00441277) and the visible byte at +0xe (0 when bit 0x40 is set, otherwise 1). For a visible cell it averages the 8 projected corner points (factor 0.125 at 0x00662a34), stores the centre and its distance from the camera (fsqrt at 0x004412f5) and counts the cell; the return value is the number of visible cells.

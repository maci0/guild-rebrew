# Frame and scene rendering

Generated from [`data/engine3d/map-engine3d-frame.json`](../../data/engine3d/map-engine3d-frame.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Frame and scene rendering: the 15 machines of this part of the game and what activates them. The frame loop draws the scene, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-frame)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 16 | 30 |  |

![Frame and scene rendering](../../svg/engine3d/map-engine3d-frame.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Direct3D scene pass bracket" as s1
    state "Drag selection box" as s2
    state "Drawing buffer lock" as s3
    state "Frame clear and present cycle" as s4
    state "Frame start render switches" as s5
    state "Per-frame clip plane object" as s6
    state "Scene fog and far plane cutoff" as s7
    state "Scene frame render pass order" as s8
    state "Scene relight request" as s9
    state "Scene scan for an active light slot" as s10
    state "Scene update cycle" as s11
    state "Selection box character flag" as s12
    state "Shadow system start and stop" as s13
    state "Software height viewport∶ mesh and" as s14
    state "Textured face batches" as s15
    [*] --> s0
    s0 --> s1: to-d3-scene-pass
    s1 --> s0: done
    s0 --> s2: to-d3-selection-box
    s2 --> s0: done
    s0 --> s3: to-dd-gold-drawing-buffer
    s3 --> s0: done
    s0 --> s4: to-dd-gold-frame-present
    s4 --> s0: done
    s0 --> s5: to-d3d-begin-scene-flags
    s5 --> s0: done
    s0 --> s6: to-d3-gold-material-clip-plane
    s6 --> s0: done
    s0 --> s7: to-d3-fog-enable
    s7 --> s0: done
    s0 --> s8: to-d3-render-scene-frame
    s8 --> s0: done
    s0 --> s9: to-d3-gold-scene-lighting-update
    s9 --> s0: done
    s0 --> s10: to-d3-scene-slot-scan
    s10 --> s0: done
    s0 --> s11: to-d3-scene-update-cycle
    s11 --> s0: done
    s0 --> s12: to-d3-selection-box-character-flag
    s12 --> s0: done
    s0 --> s13: to-d3-shadow-system-lifecycle
    s13 --> s0: done
    s0 --> s14: to-d3sm-mesh-draw-gate
    s14 --> s0: done
    s0 --> s15: to-d3-gold-face-batch-render
    s15 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Direct3D scene pass bracket |  | normal | d3_BeginScenePass opens a Direct3D scene and sets the fog and depth render states for it; d3_EndScenePass switches fog off, unbinds texture and streams and ends the scene. | [Direct3D scene pass bracket](d3-scene-pass.md) |
| Drag selection box |  | normal | The rubber band rectangle the player drags in the 3D view to select characters. d3_BeginSelectionBox anchors it at the cursor, the per-frame update moves the free corner, and clearing the flag ends the drag. | [Drag selection box](d3-selection-box.md) |
| Drawing buffer lock |  | normal | The GOLD drawing buffer is a DirectDraw surface, a memory buffer or a GDI DIB, chosen by the display mode at 0x014635ac. dd_LockDrawingBuffer and dd_LockDrawingBufferWithWait publish the pixel pointer, pitch and row step for the 2D and 3D drawing code; dd_UnlockDrawingBuffer releases a locked surface. | [Drawing buffer lock (GOLD)](dd-gold-drawing-buffer.md) |
| Frame clear and present cycle |  | normal | A per-frame flag at 0x00631222 makes d3_ClearSoftwareViewport clear the 3D viewport at most once per frame. dd_PresentDrawingBuffer shows the finished frame and resets the flag. | [Frame clear and present cycle (GOLD)](dd-gold-frame-present.md) |
| Frame start render switches |  | normal | Gold only: d3d_BeginScene opens a Direct3D frame and sets the per frame switches from its arguments: fog on or off with its colour, and the depth buffer on or off. The two choices are remembered in d3d_AlternateBlend (fog) and d3d_BlendDisablesZWrite (depth) for d3d_SetBlendAndAlphaState. | [Frame start render switches (Gold)](d3d-begin-scene-flags.md) |
| Per-frame clip plane object |  | normal | GOLD keeps one object per frame whose material carries flag 0x20 at +0x68 (a mirror) as the clip plane object (global 0x0063344c). d3_PrepareObjectMaterialClipPlane is offered each drawn object; the first one that qualifies claims the slot until d3_RenderScene resets it. | [Per-frame clip plane object (GOLD)](d3-gold-material-clip-plane.md) |
| Scene fog and far plane cutoff |  | normal | d3_FogEnabled says whether distance fog is on. A fog range with start below end turns it on: when fog was off the current far plane is saved in d3_FogCutoffZ, and a fog end nearer than the cutoff pulls the far plane in to the fog end. | [Scene fog and far plane cutoff](d3-fog-enable.md) |
| Scene frame render pass order |  | normal | Orders the stages of one d3_RenderScene call in the Direct3D 8 editions: clear, floor visibility, lights, shadows, fog, sky, terrain, objects, reflections, alpha list, shadow patches, water and the scene list. | [Scene frame render pass order](d3-render-scene-frame.md) |
| Scene relight request |  | normal | GOLD UpdateSceneLighting is called when lights change. Depending on its mode it relights every object at once, or drops the per-object light lists and sets d3_LightingUpdatePending so each object is relit when it is next drawn. | [Scene relight request (GOLD)](d3-gold-scene-lighting-update.md) |
| Scene scan for an active light slot |  | normal | d3_HasAnySceneObjectSlot(n) answers whether any object of kind 5 to 7 in the active scene has a live entry in slot n of its seven slot table. It clears a global found flag, walks the scene with a callback and stops at the first hit. | [Scene scan for an active light slot](d3-scene-slot-scan.md) |
| Scene update cycle |  | normal | One call of d3_UpdateScene. | [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md) |
| Selection box character flag |  | normal | While the player drags a selection rectangle in the 3D view, each of up to 32 characters in the current context gets a flag at +0x188 that says whether it lies inside the rectangle. | [Selection box character flag](d3-selection-box-character-flag.md) |
| Shadow system start and stop |  | normal | Gold only: d3_InitShadowSystem allocates the shadow working buffers and the texture cache, d3_ShutdownShadowSystem frees them. The texture size range is clamped to what the device supports. | [Shadow system start and stop (Gold)](d3-shadow-system-lifecycle.md) |
| Software height viewport: mesh and |  | normal | d3sm_DrawMeshTriangles draws one mesh into a small software depth image (the d3sm viewport, used for shadow and height maps). A mesh is skipped when the viewport's pass flags hit the object's exclusion bits. | [Software height viewport: mesh and triangle gates](d3sm-mesh-draw-gate.md) |
| Textured face batches |  | normal | GOLD draws the sorted faces of a frame in batches. Faces with the same texture are collected in one vertex buffer. A new texture or a full buffer sends the batch to Direct3D. | [Textured face batches (GOLD)](d3-gold-face-batch-render.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-scene-pass |  | Direct3D scene pass bracket | The frame loop draws the scene. |  |  |  |
| 1 | Direct3D scene pass bracket | done |  | Between frames | Direct3D scene pass bracket has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-selection-box |  | Drag selection box | The frame loop draws the scene. |  |  |  |
| 3 | Drag selection box | done |  | Between frames | Drag selection box has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-dd-gold-drawing-buffer |  | Drawing buffer lock | The frame loop draws the scene. |  |  |  |
| 5 | Drawing buffer lock | done |  | Between frames | Drawing buffer lock has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-dd-gold-frame-present |  | Frame clear and present cycle | The frame loop draws the scene. |  |  |  |
| 7 | Frame clear and present cycle | done |  | Between frames | Frame clear and present cycle has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3d-begin-scene-flags |  | Frame start render switches | The frame loop draws the scene. |  |  |  |
| 9 | Frame start render switches | done |  | Between frames | Frame start render switches has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-d3-gold-material-clip-plane |  | Per-frame clip plane object | The frame loop draws the scene. |  |  |  |
| 11 | Per-frame clip plane object | done |  | Between frames | Per-frame clip plane object has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-d3-fog-enable |  | Scene fog and far plane cutoff | The frame loop draws the scene. |  |  |  |
| 13 | Scene fog and far plane cutoff | done |  | Between frames | Scene fog and far plane cutoff has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-d3-render-scene-frame |  | Scene frame render pass order | The frame loop draws the scene. |  |  |  |
| 15 | Scene frame render pass order | done |  | Between frames | Scene frame render pass order has finished its step and control returns to the caller. |  |  |  |
| 16 | Between frames | to-d3-gold-scene-lighting-update |  | Scene relight request | The frame loop draws the scene. |  |  |  |
| 17 | Scene relight request | done |  | Between frames | Scene relight request has finished its step and control returns to the caller. |  |  |  |
| 18 | Between frames | to-d3-scene-slot-scan |  | Scene scan for an active light slot | The frame loop draws the scene. |  |  |  |
| 19 | Scene scan for an active light slot | done |  | Between frames | Scene scan for an active light slot has finished its step and control returns to the caller. |  |  |  |
| 20 | Between frames | to-d3-scene-update-cycle |  | Scene update cycle | The frame loop draws the scene. |  |  |  |
| 21 | Scene update cycle | done |  | Between frames | Scene update cycle has finished its step and control returns to the caller. |  |  |  |
| 22 | Between frames | to-d3-selection-box-character-flag |  | Selection box character flag | The frame loop draws the scene. |  |  |  |
| 23 | Selection box character flag | done |  | Between frames | Selection box character flag has finished its step and control returns to the caller. |  |  |  |
| 24 | Between frames | to-d3-shadow-system-lifecycle |  | Shadow system start and stop | The frame loop draws the scene. |  |  |  |
| 25 | Shadow system start and stop | done |  | Between frames | Shadow system start and stop has finished its step and control returns to the caller. |  |  |  |
| 26 | Between frames | to-d3sm-mesh-draw-gate |  | Software height viewport: mesh and | The frame loop draws the scene. |  |  |  |
| 27 | Software height viewport: mesh and | done |  | Between frames | Software height viewport: mesh and has finished its step and control returns to the caller. |  |  |  |
| 28 | Between frames | to-d3-gold-face-batch-render |  | Textured face batches | The frame loop draws the scene. |  |  |  |
| 29 | Textured face batches | done |  | Between frames | Textured face batches has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-scene-pass` | Direct3D scene pass bracket | The frame loop draws the scene: Direct3D scene pass bracket. |
| `to-d3-selection-box` | Drag selection box | The frame loop draws the scene: Drag selection box. |
| `to-dd-gold-drawing-buffer` | Drawing buffer lock | The frame loop draws the scene: Drawing buffer lock (GOLD). |
| `to-dd-gold-frame-present` | Frame clear and present cycle | The frame loop draws the scene: Frame clear and present cycle (GOLD). |
| `to-d3d-begin-scene-flags` | Frame start render switches | The frame loop draws the scene: Frame start render switches (Gold). |
| `to-d3-gold-material-clip-plane` | Per-frame clip plane object | The frame loop draws the scene: Per-frame clip plane object (GOLD). |
| `to-d3-fog-enable` | Scene fog and far plane cutoff | The frame loop draws the scene: Scene fog and far plane cutoff. |
| `to-d3-render-scene-frame` | Scene frame render pass order | The frame loop draws the scene: Scene frame render pass order. |
| `to-d3-gold-scene-lighting-update` | Scene relight request | The frame loop draws the scene: Scene relight request (GOLD). |
| `to-d3-scene-slot-scan` | Scene scan for an active light slot | The frame loop draws the scene: Scene scan for an active light slot. |
| `to-d3-scene-update-cycle` | Scene update cycle | The frame loop draws the scene: Scene update cycle (d3_UpdateScene). |
| `to-d3-selection-box-character-flag` | Selection box character flag | The frame loop draws the scene: Selection box character flag. |
| `to-d3-shadow-system-lifecycle` | Shadow system start and stop | The frame loop draws the scene: Shadow system start and stop (Gold). |
| `to-d3sm-mesh-draw-gate` | Software height viewport: mesh and | The frame loop draws the scene: Software height viewport: mesh and triangle gates. |
| `to-d3-gold-face-batch-render` | Textured face batches | The frame loop draws the scene: Textured face batches (GOLD). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_BeginScenePass` | C source | RELOC | GOLDTL `0x00437160` | [`d3_BeginScenePass.c`](../../../../src/Develop/Units/d3/d3_BeginScenePass.c) |
| `d3_BeginSelectionBox` | C source | RELOC | GOLDTL `0x00534520` | [`d3_BeginSelectionBox.c`](../../../../src/Develop/Units/d3/d3_BeginSelectionBox.c) |
| `dd_LockDrawingBuffer` | C source | RELOC | GOLD `0x0041dec0` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |
| `d3_ClearSoftwareViewport` | native disassembly | RELOC | GOLD `0x0041e100` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |
| `d3d_BeginScene` | C source | RELOC | GOLD `0x004385a0` | [`d3_d3d.c`](../../../../src/Develop/Units/d3/d3_d3d.c) |
| `d3_PrepareObjectMaterialClipPlane` | C source | RELOC | GOLD `0x004554a0` | [`d3_PrepareObjectMaterialClipPlane.c`](../../../../src/Develop/Units/d3/d3_PrepareObjectMaterialClipPlane.c) |
| `d3_SetFog` | C source | RELOC | GOLDTL `0x00438920` | [`d3_fog.c`](../../../../src/Develop/Units/d3/d3_fog.c) |
| `d3_RenderScene` | native disassembly | RELOC | GOLDTL `0x0043ad20` | [`d3_RenderScene.c`](../../../../src/Develop/Units/d3/d3_RenderScene.c) |
| `UpdateSceneLighting` | C source | RELOC | GOLD `0x00453890` | [`UpdateSceneLighting.c`](../../../../src/Develop/Units/d3/UpdateSceneLighting.c) |
| `d3_HasAnySceneObjectSlot` | C source | RELOC | GOLDTL `0x004463b0` | [`d3_scene_slot_scan.c`](../../../../src/Develop/Units/d3/d3_scene_slot_scan.c) |
| `d3_UpdateScene` | C source | RELOC | GOLDTL `0x0043b170` | [`d3_UpdateScene.c`](../../../../src/Develop/Units/d3/d3_UpdateScene.c) |
| `d3_UpdateSelectionBoxCharacters` | C source | RELOC | GOLDTL `0x005348a0` | [`d3_UpdateSelectionBoxCharacters.c`](../../../../src/Develop/Units/d3/d3_UpdateSelectionBoxCharacters.c) |
| `d3_InitShadowSystem` | native disassembly | RELOC | GOLD `0x0045ad70` | [`d3_shadow_textures.c`](../../../../src/Develop/Units/d3/d3_shadow_textures.c) |
| `d3sm_DrawMeshTriangles` | native disassembly | RELOC | GOLDTL `0x0045a9d0` | [`d3sm_DrawMeshTriangles.c`](../../../../src/Develop/Units/d3/d3sm_DrawMeshTriangles.c) |
| `d3_RenderSortedTrianglesHW` | native disassembly | RELOC | GOLD `0x0043a7d0` | [`d3_RenderSortedTrianglesHW.c`](../../../../src/Develop/Units/d3/d3_RenderSortedTrianglesHW.c) |

## Sub-machines

- [Direct3D scene pass bracket](d3-scene-pass.md): d3_BeginScenePass opens a Direct3D scene and sets the fog and depth render states for it; d3_EndScenePass switches fog off, unbinds texture and streams and ends the scene. The two globals d3_ScenePassFogActive and d3_LightingEnabled tell draw code which states are live.
- [Drag selection box](d3-selection-box.md): The rubber band rectangle the player drags in the 3D view to select characters. d3_BeginSelectionBox anchors it at the cursor, the per-frame update moves the free corner, and clearing the flag ends the drag.
- [Drawing buffer lock (GOLD)](dd-gold-drawing-buffer.md): The GOLD drawing buffer is a DirectDraw surface, a memory buffer or a GDI DIB, chosen by the display mode at 0x014635ac. dd_LockDrawingBuffer and dd_LockDrawingBufferWithWait publish the pixel pointer, pitch and row step for the 2D and 3D drawing code; dd_UnlockDrawingBuffer releases a locked surface.
- [Frame clear and present cycle (GOLD)](dd-gold-frame-present.md): A per-frame flag at 0x00631222 makes d3_ClearSoftwareViewport clear the 3D viewport at most once per frame. dd_PresentDrawingBuffer shows the finished frame and resets the flag.
- [Frame start render switches (Gold)](d3d-begin-scene-flags.md): Gold only: d3d_BeginScene opens a Direct3D frame and sets the per frame switches from its arguments: fog on or off with its colour, and the depth buffer on or off. The two choices are remembered in d3d_AlternateBlend (fog) and d3d_BlendDisablesZWrite (depth) for d3d_SetBlendAndAlphaState.
- [Per-frame clip plane object (GOLD)](d3-gold-material-clip-plane.md): GOLD keeps one object per frame whose material carries flag 0x20 at +0x68 (a mirror) as the clip plane object (global 0x0063344c). d3_PrepareObjectMaterialClipPlane is offered each drawn object; the first one that qualifies claims the slot until d3_RenderScene resets it.
- [Scene fog and far plane cutoff](d3-fog-enable.md): d3_FogEnabled says whether distance fog is on. A fog range with start below end turns it on: when fog was off the current far plane is saved in d3_FogCutoffZ, and a fog end nearer than the cutoff pulls the far plane in to the fog end. An empty range turns fog off and puts the far plane back to the saved cutoff. Each call also stores the fog colour.
- [Scene frame render pass order](d3-render-scene-frame.md): Orders the stages of one d3_RenderScene call in the Direct3D 8 editions: clear, floor visibility, lights, shadows, fog, sky, terrain, objects, reflections, alpha list, shadow patches, water and the scene list. A call runs only when the engine is initialised, a camera is active and the scene render lock is free.
- [Scene relight request (GOLD)](d3-gold-scene-lighting-update.md): GOLD UpdateSceneLighting is called when lights change. Depending on its mode it relights every object at once, or drops the per-object light lists and sets d3_LightingUpdatePending so each object is relit when it is next drawn. The floor light mask is rebuilt in every mode when a floor is loaded.
- [Scene scan for an active light slot](d3-scene-slot-scan.md): d3_HasAnySceneObjectSlot(n) answers whether any object of kind 5 to 7 in the active scene has a live entry in slot n of its seven slot table. It clears a global found flag, walks the scene with a callback and stops at the first hit. The slot counts as live when it has a size or direction and a positive strength.
- [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md): One call of d3_UpdateScene. It takes the scene render lock, and when the force argument is set it advances the texture scroll offsets, walks the active scene with the animation callback, optionally walks the object lists of every other scene context, and refreshes both frame rate counters. It always ends with d3_IncrementScenePass and releases the lock.
- [Selection box character flag](d3-selection-box-character-flag.md): While the player drags a selection rectangle in the 3D view, each of up to 32 characters in the current context gets a flag at +0x188 that says whether it lies inside the rectangle. A character counts when the local player may control it, its object is in the active scene, and the reference point of its bounds (meant as the box centre, in fact the first corner, see notes) projects into the rectangle in front of the camera.
- [Shadow system start and stop (Gold)](d3-shadow-system-lifecycle.md): Gold only: d3_InitShadowSystem allocates the shadow working buffers and the texture cache, d3_ShutdownShadowSystem frees them. The texture size range is clamped to what the device supports.
- [Software height viewport: mesh and triangle gates](d3sm-mesh-draw-gate.md): d3sm_DrawMeshTriangles draws one mesh into a small software depth image (the d3sm viewport, used for shadow and height maps). A mesh is skipped when the viewport's pass flags hit the object's exclusion bits. Each triangle is then drawn normally, drawn widened when it is nearly vertical, or skipped when it faces away or has a corner outside the image.
- [Textured face batches (GOLD)](d3-gold-face-batch-render.md): GOLD draws the sorted faces of a frame in batches. Faces with the same texture are collected in one vertex buffer. A new texture or a full buffer sends the batch to Direct3D.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

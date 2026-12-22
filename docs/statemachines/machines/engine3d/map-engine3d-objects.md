# Scene objects

Generated from [`data/engine3d/map-engine3d-objects.json`](../../data/engine3d/map-engine3d-objects.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Scene objects: the 16 machines of this part of the game and what activates them. Game code creates, changes or removes a 3D object, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-objects)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 17 | 32 |  |

![Scene objects](../../svg/engine3d/map-engine3d-objects.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Animation cache" as s1
    state "Animation stream preload and attach" as s2
    state "Battle flag point marker" as s3
    state "Blended mesh of an animated model" as s4
    state "Construction site stage meshes" as s5
    state "Debug object mouse drag" as s6
    state "Object LOD and bounds refresh" as s7
    state "Object transparency mode" as s8
    state "Queued animal models" as s9
    state "Scene and object script event table" as s10
    state "Scene object binding to a game entity" as s11
    state "Scene object dispose sequence" as s12
    state "Scene object hide and light kind toggle" as s13
    state "Scene object spawn and node kind" as s14
    state "Scene object supermap flags" as s15
    state "Scene object unlink and teardown" as s16
    [*] --> s0
    s0 --> s1: to-d3-anim-cache
    s1 --> s0: done
    s0 --> s2: to-d3-anim-stream-preload
    s2 --> s0: done
    s0 --> s3: to-d3-conquer-flag
    s3 --> s0: done
    s0 --> s4: to-d3-blended-mesh-lifecycle
    s4 --> s0: done
    s0 --> s5: to-d3-build-stage-meshes
    s5 --> s0: done
    s0 --> s6: to-d3-debug-object-drag
    s6 --> s0: done
    s0 --> s7: to-d3-object-lod-bounds-refresh
    s7 --> s0: done
    s0 --> s8: to-d3-object-transparency-mode
    s8 --> s0: done
    s0 --> s9: to-anm-queued-animal-models
    s9 --> s0: done
    s0 --> s10: to-d3-scene-event-table
    s10 --> s0: done
    s0 --> s11: to-d3-bind-entity-scene-object
    s11 --> s0: done
    s0 --> s12: to-d3-object-dispose
    s12 --> s0: done
    s0 --> s13: to-d3-object-kind-toggle
    s13 --> s0: done
    s0 --> s14: to-d3-object-spawn
    s14 --> s0: done
    s0 --> s15: to-d3-object-supermap-flags
    s15 --> s0: done
    s0 --> s16: to-d3-object-teardown
    s16 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Animation cache |  | normal | Life of one loaded .baf animation in the global animation list. Attaching it to an object slot adds a reference and stamps the use tick. | [Animation cache](d3-anim-cache.md) |
| Animation stream preload and attach |  | normal | Helpers that make sure a .baf animation stream is in the animation cache and attach it to a model. | [Animation stream preload and attach](d3-anim-stream-preload.md) |
| Battle flag point marker |  | normal | In battles a flag point is a scene object named in an order record. d3_UpdateConquerFlag keeps a flag model on it in step with the unit that holds the point: a new holder gets a fresh ub_FLUCHTFLAGGE (Fluchtflagge, escape flag) model with a waving animation and the colours of the holder's home building, and a point without holder loses its flag. | [Battle flag point marker](d3-conquer-flag.md) |
| Blended mesh of an animated model |  | normal | A model with vertex animation (flag 2 in its flags, original mesh present) gets a second Direct3D mesh at model+0x268 into which the animated vertex positions are blended each time an animated object is drawn. | [Blended mesh of an animated model](d3-blended-mesh-lifecycle.md) |
| Construction site stage meshes |  | normal | A building under construction is a scene object named he_<id> on the town map whose child meshes carry stage numbers in their names. d3_UpdateBuildStageMeshes shows the children that belong to the current build stage of the construction action, hides the site before work starts, and destroys it and reveals the finished building once the stage counter passes the total. | [Construction site stage meshes](d3-build-stage-meshes.md) |
| Debug object mouse drag |  | normal | Developer tool: with a debug node selected (d3_DebugSelectedNode), holding the left mouse button rotates it and holding the right button moves it, relative to the debug camera chosen by d3_DebugLightAxisMode. Each button has a drag flag. | [Debug object mouse drag](d3-debug-object-drag.md) |
| Object LOD and bounds refresh |  | normal | Per object bookkeeping done by d3_UpdateSceneObjectLodAndBounds when an object is visited for drawing. | [Object LOD and bounds refresh](d3-object-lod-bounds-refresh.md) |
| Object transparency mode |  | normal | Whether a scene object draws with its original textures or with per-object color keyed copies. d3_ChangeObjectTransparency switches a mesh to the transparent mode the first time it is given an alpha below 0xff or a color key, cloning each texture, and back to opaque when it is given full alpha without a color key, releasing the copies. | [Object transparency mode](d3-object-transparency-mode.md) |
| Queued animal models |  | normal | Animal models (dog, cat, cow, horse, sheep, pig) are acquired into a queue, which keeps them in the model cache, and later released again through gv_SpawnIfPending, which calls d3_ReleaseAGFMesh. The queue count only grows. | [Queued animal models](anm-queued-animal-models.md) |
| Scene and object script event table |  | normal | A scene (+0x3c8) or a 3D object (+0x1d4) can carry a table of 7 script event slots of 0x84 bytes: a handler function and a script name of up to 0x7f characters. The table is allocated when the first slot is set and freed when the last slot is cleared. | [Scene and object script event table](d3-scene-event-table.md) |
| Scene object binding to a game entity |  | normal | d3_BindEntitySceneObject names a scene object after its game entity and sets its scene kind. The kind argument selects the Gebaeude (building) or Objekt (object) path; other kinds only link the entity. | [Scene object binding to a game entity](d3-bind-entity-scene-object.md) |
| Scene object dispose sequence |  | normal | d3_DisposeObject releases one scene object: it switches to the object's universe if needed, runs the object's own dispose callback, drops attached effects and animation, unlinks it, recurses into children and unflagged siblings and frees the memory. | [Scene object dispose sequence](d3-object-dispose.md) |
| Scene object hide and light kind toggle |  | normal | A scene object is hidden by replacing its kind word at +0x218 with d3_OBJECT_HIDDEN (1) after saving the real kind at +0x21c; showing it copies the saved kind back. Showing a hidden light (kind 5 or 6) relights the scene. | [Scene object hide and light kind toggle](d3-object-kind-toggle.md) |
| Scene object spawn and node kind |  | normal | d3_SpawnObject allocates a 0x228 byte scene node and decides its node kind (art, +0x218). Requested kinds below 5 are kept. For 5 and above a 0x1ac byte extension block is added and the first letter of the name picks kind 5, 6, 7 or 8. | [Scene object spawn and node kind](d3-object-spawn.md) |
| Scene object supermap flags |  | normal | In GOLD, byte +0x212 of a scene object carries a two-bit transient layer (bits 2 and 3) and a blocked bit (0x10). d3_ProjectObjectToSupermap leaves an object out of the supermap when its layer shares a bit with the supermap's layer mask (+0x30) and it is not blocked; d3_ExpandObjectBounds likewise counts only objects with layer 0 or the blocked bit. | [Scene object supermap flags (GOLD)](d3-object-supermap-flags.md) |
| Scene object unlink and teardown |  | normal | How a 3D scene object leaves the scene tree. Mask 2 of flags0 marks an object that is linked. d3_UnlinkObject takes it out of its parent's child list, d3_DestroyObject unlinks and then disposes it. | [Scene object unlink and teardown](d3-object-teardown.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-anim-cache |  | Animation cache | Game code creates, changes or removes a 3D object. |  |  |  |
| 1 | Animation cache | done |  | Between frames | Animation cache has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-anim-stream-preload |  | Animation stream preload and attach | Game code creates, changes or removes a 3D object. |  |  |  |
| 3 | Animation stream preload and attach | done |  | Between frames | Animation stream preload and attach has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3-conquer-flag |  | Battle flag point marker | Game code creates, changes or removes a 3D object. |  |  |  |
| 5 | Battle flag point marker | done |  | Between frames | Battle flag point marker has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-d3-blended-mesh-lifecycle |  | Blended mesh of an animated model | Game code creates, changes or removes a 3D object. |  |  |  |
| 7 | Blended mesh of an animated model | done |  | Between frames | Blended mesh of an animated model has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3-build-stage-meshes |  | Construction site stage meshes | Game code creates, changes or removes a 3D object. |  |  |  |
| 9 | Construction site stage meshes | done |  | Between frames | Construction site stage meshes has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-d3-debug-object-drag |  | Debug object mouse drag | Game code creates, changes or removes a 3D object. |  |  |  |
| 11 | Debug object mouse drag | done |  | Between frames | Debug object mouse drag has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-d3-object-lod-bounds-refresh |  | Object LOD and bounds refresh | Game code creates, changes or removes a 3D object. |  |  |  |
| 13 | Object LOD and bounds refresh | done |  | Between frames | Object LOD and bounds refresh has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-d3-object-transparency-mode |  | Object transparency mode | Game code creates, changes or removes a 3D object. |  |  |  |
| 15 | Object transparency mode | done |  | Between frames | Object transparency mode has finished its step and control returns to the caller. |  |  |  |
| 16 | Between frames | to-anm-queued-animal-models |  | Queued animal models | Game code creates, changes or removes a 3D object. |  |  |  |
| 17 | Queued animal models | done |  | Between frames | Queued animal models has finished its step and control returns to the caller. |  |  |  |
| 18 | Between frames | to-d3-scene-event-table |  | Scene and object script event table | Game code creates, changes or removes a 3D object. |  |  |  |
| 19 | Scene and object script event table | done |  | Between frames | Scene and object script event table has finished its step and control returns to the caller. |  |  |  |
| 20 | Between frames | to-d3-bind-entity-scene-object |  | Scene object binding to a game entity | Game code creates, changes or removes a 3D object. |  |  |  |
| 21 | Scene object binding to a game entity | done |  | Between frames | Scene object binding to a game entity has finished its step and control returns to the caller. |  |  |  |
| 22 | Between frames | to-d3-object-dispose |  | Scene object dispose sequence | Game code creates, changes or removes a 3D object. |  |  |  |
| 23 | Scene object dispose sequence | done |  | Between frames | Scene object dispose sequence has finished its step and control returns to the caller. |  |  |  |
| 24 | Between frames | to-d3-object-kind-toggle |  | Scene object hide and light kind toggle | Game code creates, changes or removes a 3D object. |  |  |  |
| 25 | Scene object hide and light kind toggle | done |  | Between frames | Scene object hide and light kind toggle has finished its step and control returns to the caller. |  |  |  |
| 26 | Between frames | to-d3-object-spawn |  | Scene object spawn and node kind | Game code creates, changes or removes a 3D object. |  |  |  |
| 27 | Scene object spawn and node kind | done |  | Between frames | Scene object spawn and node kind has finished its step and control returns to the caller. |  |  |  |
| 28 | Between frames | to-d3-object-supermap-flags |  | Scene object supermap flags | Game code creates, changes or removes a 3D object. |  |  |  |
| 29 | Scene object supermap flags | done |  | Between frames | Scene object supermap flags has finished its step and control returns to the caller. |  |  |  |
| 30 | Between frames | to-d3-object-teardown |  | Scene object unlink and teardown | Game code creates, changes or removes a 3D object. |  |  |  |
| 31 | Scene object unlink and teardown | done |  | Between frames | Scene object unlink and teardown has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-anim-cache` | Animation cache | Game code creates, changes or removes a 3D object: Animation cache. |
| `to-d3-anim-stream-preload` | Animation stream preload and attach | Game code creates, changes or removes a 3D object: Animation stream preload and attach. |
| `to-d3-conquer-flag` | Battle flag point marker | Game code creates, changes or removes a 3D object: Battle flag point marker. |
| `to-d3-blended-mesh-lifecycle` | Blended mesh of an animated model | Game code creates, changes or removes a 3D object: Blended mesh of an animated model. |
| `to-d3-build-stage-meshes` | Construction site stage meshes | Game code creates, changes or removes a 3D object: Construction site stage meshes. |
| `to-d3-debug-object-drag` | Debug object mouse drag | Game code creates, changes or removes a 3D object: Debug object mouse drag. |
| `to-d3-object-lod-bounds-refresh` | Object LOD and bounds refresh | Game code creates, changes or removes a 3D object: Object LOD and bounds refresh. |
| `to-d3-object-transparency-mode` | Object transparency mode | Game code creates, changes or removes a 3D object: Object transparency mode. |
| `to-anm-queued-animal-models` | Queued animal models | Game code creates, changes or removes a 3D object: Queued animal models. |
| `to-d3-scene-event-table` | Scene and object script event table | Game code creates, changes or removes a 3D object: Scene and object script event table. |
| `to-d3-bind-entity-scene-object` | Scene object binding to a game entity | Game code creates, changes or removes a 3D object: Scene object binding to a game entity. |
| `to-d3-object-dispose` | Scene object dispose sequence | Game code creates, changes or removes a 3D object: Scene object dispose sequence. |
| `to-d3-object-kind-toggle` | Scene object hide and light kind toggle | Game code creates, changes or removes a 3D object: Scene object hide and light kind toggle. |
| `to-d3-object-spawn` | Scene object spawn and node kind | Game code creates, changes or removes a 3D object: Scene object spawn and node kind. |
| `to-d3-object-supermap-flags` | Scene object supermap flags | Game code creates, changes or removes a 3D object: Scene object supermap flags (GOLD). |
| `to-d3-object-teardown` | Scene object unlink and teardown | Game code creates, changes or removes a 3D object: Scene object unlink and teardown. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ReleaseAnim` | C source | RELOC | GOLDTL `0x00434760` | [`d3_ReleaseAnim.c`](../../../../src/Develop/Units/d3/d3_ReleaseAnim.c) |
| `PreloadAnim` | C source | RELOC | GOLDTL `0x0040eed0` | [`PreloadAnim.c`](../../../../src/Develop/Units/d3/PreloadAnim.c) |
| `d3_UpdateConquerFlag` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d87f0` | [`d3_UpdateConquerFlag.c`](../../../../src/Develop/Units/d3/d3_UpdateConquerFlag.c) |
| `d3_GetObjectMesh` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00436930` | [`d3_GetObjectMesh.c`](../../../../src/Develop/Units/d3/d3_GetObjectMesh.c) |
| `d3_UpdateBuildStageMeshes` | C source | RELOC | GOLDTL `0x00573e10` | [`d3_UpdateBuildStageMeshes.c`](../../../../src/Develop/Units/d3/d3_UpdateBuildStageMeshes.c) |
| `d3_HandleDebugObjectInput` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00449630` | [`d3_debug_object_input.c`](../../../../src/Develop/Units/d3/d3_debug_object_input.c) |
| `d3_UpdateSceneObjectLodAndBounds` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00438450` | [`d3_UpdateSceneObjectLodAndBounds.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c) |
| `d3_ChangeObjectTransparency` | C source | RELOC | GOLDTL `0x0043a3f0` | [`d3_ChangeObjectTransparency.c`](../../../../src/Develop/Units/d3/d3_ChangeObjectTransparency.c) |
| `anm_QueueAnimalModel` | C source | RELOC | GOLDTL `0x004bcab0` | [`anm_animal_queue.c`](../../../../src/Develop/Units/d3/anm_animal_queue.c) |
| `d3e_RegisterSceneEvent` | C source | RELOC | GOLDTL `0x0043b660` | [`d3e_RegisterSceneEvent.c`](../../../../src/Develop/Units/d3/d3e_RegisterSceneEvent.c) |
| `d3_BindEntitySceneObject` | C source | RELOC | GOLDTL `0x00510820` | [`d3_BindEntitySceneObject.c`](../../../../src/Develop/Units/d3/d3_BindEntitySceneObject.c) |
| `d3_DisposeObject` | C source | RELOC | GOLDTL `0x004398d0` | [`d3_DisposeObject.c`](../../../../src/Develop/Units/d3/d3_DisposeObject.c) |
| `d3_SetObjectVisible` | C source | RELOC | GOLDDETL `0x0043b050` | [`d3_SetObjectVisible.c`](../../../../src/Develop/Units/d3/d3_SetObjectVisible.c) |
| `d3_SpawnObject` | C source | RELOC | GOLDTL `0x00439750` | [`d3_SpawnObject.c`](../../../../src/Develop/Units/d3/d3_SpawnObject.c) |
| `ecmd_SetTransient` | C source | RELOC | GOLD `0x0040ef40` | [`ecmd_SetTransient.c`](../../../../src/Develop/DieGildeAddOn/game/ecmd_SetTransient.c) |
| `d3_UnlinkObject` | C source | EXACT | GOLDTL `0x0043a0a0` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |

## Sub-machines

- [Animation cache](d3-anim-cache.md): Life of one loaded .baf animation in the global animation list. Attaching it to an object slot adds a reference and stamps the use tick. When the last reference goes, d3_ReleaseAnim keeps the animation cached as long as all unreferenced animations fit d3_AnimCacheBudget; otherwise d3_ReleaseUnusedAnimations frees the least recently used ones, and if that cannot make room the animation itself is unlinked and freed. Scene reset and shutdown free every animation.
- [Animation stream preload and attach](d3-anim-stream-preload.md): Helpers that make sure a .baf animation stream is in the animation cache and attach it to a model. PreloadAnim and d3_PreloadLowPolyAnims attach and immediately remove it again, which leaves the stream cached for later use; d3_AttachMatchingAnimation leaves it playing.
- [Battle flag point marker](d3-conquer-flag.md): In battles a flag point is a scene object named in an order record. d3_UpdateConquerFlag keeps a flag model on it in step with the unit that holds the point: a new holder gets a fresh ub_FLUCHTFLAGGE (Fluchtflagge, escape flag) model with a waving animation and the colours of the holder's home building, and a point without holder loses its flag.
- [Blended mesh of an animated model](d3-blended-mesh-lifecycle.md): A model with vertex animation (flag 2 in its flags, original mesh present) gets a second Direct3D mesh at model+0x268 into which the animated vertex positions are blended each time an animated object is drawn. The mesh is created lazily when an animation is attached or the object is first drawn animated, released when a device reset drops device objects, and released for good when the model is freed.
- [Construction site stage meshes](d3-build-stage-meshes.md): A building under construction is a scene object named he_<id> on the town map whose child meshes carry stage numbers in their names. d3_UpdateBuildStageMeshes shows the children that belong to the current build stage of the construction action, hides the site before work starts, and destroys it and reveals the finished building once the stage counter passes the total.
- [Debug object mouse drag](d3-debug-object-drag.md): Developer tool: with a debug node selected (d3_DebugSelectedNode), holding the left mouse button rotates it and holding the right button moves it, relative to the debug camera chosen by d3_DebugLightAxisMode. Each button has a drag flag. The first held frame only records the cursor, later frames apply the cursor delta. Releasing a button ends the drag and recomputes the scene lighting.
- [Object LOD and bounds refresh](d3-object-lod-bounds-refresh.md): Per object bookkeeping done by d3_UpdateSceneObjectLodAndBounds when an object is visited for drawing. It selects the LOD draw part, moves the transform dirty bit (0x04 of object+0x214) into bit 0x08, and recomputes the camera transform, the frustum result and the bounds centre only when the object was dirty or has bit 0x10 set. An object stamped with the current tick by d3_UpdateFrustumCellVisibility (its scene cell lies wholly outside the view) only gets mask 0x40, outside the view, added to its visibility byte.
- [Object transparency mode](d3-object-transparency-mode.md): Whether a scene object draws with its original textures or with per-object color keyed copies. d3_ChangeObjectTransparency switches a mesh to the transparent mode the first time it is given an alpha below 0xff or a color key, cloning each texture, and back to opaque when it is given full alpha without a color key, releasing the copies. Used for character fades, cloaked combat units, building placement previews, entity markers and the sun rays.
- [Queued animal models](anm-queued-animal-models.md): Animal models (dog, cat, cow, horse, sheep, pig) are acquired into a queue, which keeps them in the model cache, and later released again through gv_SpawnIfPending, which calls d3_ReleaseAGFMesh. The queue count only grows. In GOLDTL none of the three functions is reached from outside this file.
- [Scene and object script event table](d3-scene-event-table.md): A scene (+0x3c8) or a 3D object (+0x1d4) can carry a table of 7 script event slots of 0x84 bytes: a handler function and a script name of up to 0x7f characters. The table is allocated when the first slot is set and freed when the last slot is cleared. Scene files store the slots by event name; the game fires slot 4 and 5 on building visits and cutscene cleanup and slot 6 every 500 ticks.
- [Scene object binding to a game entity](d3-bind-entity-scene-object.md): d3_BindEntitySceneObject names a scene object after its game entity and sets its scene kind. The kind argument selects the Gebaeude (building) or Objekt (object) path; other kinds only link the entity.
- [Scene object dispose sequence](d3-object-dispose.md): d3_DisposeObject releases one scene object: it switches to the object's universe if needed, runs the object's own dispose callback, drops attached effects and animation, unlinks it, recurses into children and unflagged siblings and frees the memory. Each step event is the next phase of the one call.
- [Scene object hide and light kind toggle](d3-object-kind-toggle.md): A scene object is hidden by replacing its kind word at +0x218 with d3_OBJECT_HIDDEN (1) after saving the real kind at +0x21c; showing it copies the saved kind back. Showing a hidden light (kind 5 or 6) relights the scene. In Gold, d3_ToggleObjectHighlightCallback also switches a visible light object whose name starts with 'r' between kind 5 and kind 6.
- [Scene object spawn and node kind](d3-object-spawn.md): d3_SpawnObject allocates a 0x228 byte scene node and decides its node kind (art, +0x218). Requested kinds below 5 are kept. For 5 and above a 0x1ac byte extension block is added and the first letter of the name picks kind 5, 6, 7 or 8.
- [Scene object supermap flags (GOLD)](d3-object-supermap-flags.md): In GOLD, byte +0x212 of a scene object carries a two-bit transient layer (bits 2 and 3) and a blocked bit (0x10). d3_ProjectObjectToSupermap leaves an object out of the supermap when its layer shares a bit with the supermap's layer mask (+0x30) and it is not blocked; d3_ExpandObjectBounds likewise counts only objects with layer 0 or the blocked bit. Scripts set both through the SetTransient and SetBlocked commands.
- [Scene object unlink and teardown](d3-object-teardown.md): How a 3D scene object leaves the scene tree. Mask 2 of flags0 marks an object that is linked. d3_UnlinkObject takes it out of its parent's child list, d3_DestroyObject unlinks and then disposes it. The helpers in the same file release what the object owns: the draw data with its model parts, textures and animations, and the four auxiliary slots.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

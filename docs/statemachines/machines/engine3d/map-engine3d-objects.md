# Scene objects

Generated from [`data/engine3d/map-engine3d-objects.json`](../../data/engine3d/map-engine3d-objects.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Scene objects: the 10 machines of this part of the game and what activates them. Game code creates, changes or removes a 3D object, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-objects)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 11 | 20 |  |

![Scene objects](../../svg/engine3d/map-engine3d-objects.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Animation stream preload and attach" as s1
    state "Battle flag point marker" as s2
    state "Construction site stage meshes" as s3
    state "Debug object mouse drag" as s4
    state "Object LOD and bounds refresh" as s5
    state "Queued animal models" as s6
    state "Scene object binding to a game entity" as s7
    state "Scene object dispose sequence" as s8
    state "Scene object spawn and node kind" as s9
    state "Scene object unlink and teardown" as s10
    [*] --> s0
    s0 --> s1: to-d3-anim-stream-preload
    s1 --> s0: done
    s0 --> s2: to-d3-conquer-flag
    s2 --> s0: done
    s0 --> s3: to-d3-build-stage-meshes
    s3 --> s0: done
    s0 --> s4: to-d3-debug-object-drag
    s4 --> s0: done
    s0 --> s5: to-d3-object-lod-bounds-refresh
    s5 --> s0: done
    s0 --> s6: to-anm-queued-animal-models
    s6 --> s0: done
    s0 --> s7: to-d3-bind-entity-scene-object
    s7 --> s0: done
    s0 --> s8: to-d3-object-dispose
    s8 --> s0: done
    s0 --> s9: to-d3-object-spawn
    s9 --> s0: done
    s0 --> s10: to-d3-object-teardown
    s10 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Animation stream preload and attach |  | normal | Helpers that make sure a .baf animation stream is in the animation cache and attach it to a model. | [Animation stream preload and attach](d3-anim-stream-preload.md) |
| Battle flag point marker |  | normal | In battles a flag point is a scene object named in an order record. d3_UpdateConquerFlag keeps a flag model on it in step with the unit that holds the point: a new holder gets a fresh ub_FLUCHTFLAGGE (Fluchtflagge, escape flag) model with a waving animation and the colours of the holder's home building, and a point without holder loses its flag. | [Battle flag point marker](d3-conquer-flag.md) |
| Construction site stage meshes |  | normal | A building under construction is a scene object named he_<id> on the town map whose child meshes carry stage numbers in their names. d3_UpdateBuildStageMeshes shows the children that belong to the current build stage of the construction action, hides the site before work starts, and destroys it and reveals the finished building once the stage counter passes the total. | [Construction site stage meshes](d3-build-stage-meshes.md) |
| Debug object mouse drag |  | normal | Developer tool: with a debug node selected (d3_DebugSelectedNode), holding the left mouse button rotates it and holding the right button moves it, relative to the debug camera chosen by d3_DebugLightAxisMode. Each button has a drag flag. | [Debug object mouse drag](d3-debug-object-drag.md) |
| Object LOD and bounds refresh |  | normal | Per object bookkeeping done by d3_UpdateSceneObjectLodAndBounds when an object is visited for drawing. | [Object LOD and bounds refresh](d3-object-lod-bounds-refresh.md) |
| Queued animal models |  | normal | Animal models (dog, cat, cow, horse, sheep, pig) are acquired into a queue when a scene is prepared and handed to gv_SpawnIfPending later. The queue count only grows. | [Queued animal models](anm-queued-animal-models.md) |
| Scene object binding to a game entity |  | normal | d3_BindEntitySceneObject names a scene object after its game entity and sets its scene kind. The kind argument selects the Gebaeude (building) or Objekt (object) path; other kinds only link the entity. | [Scene object binding to a game entity](d3-bind-entity-scene-object.md) |
| Scene object dispose sequence |  | normal | d3_DisposeObject releases one scene object: it switches to the object's universe if needed, runs the object's own dispose callback, drops attached effects and animation, unlinks it, recurses into children and unflagged siblings and frees the memory. | [Scene object dispose sequence](d3-object-dispose.md) |
| Scene object spawn and node kind |  | normal | d3_SpawnObject allocates a 0x228 byte scene node and decides its node kind (art, +0x218). Requested kinds below 5 are kept. For 5 and above a 0x1ac byte extension block is added and the first letter of the name picks kind 5, 6, 7 or 8. | [Scene object spawn and node kind](d3-object-spawn.md) |
| Scene object unlink and teardown |  | normal | How a 3D scene object leaves the scene tree. Bit 1 of flags0 marks an object that is linked. d3_UnlinkObject takes it out of its parent's child list, d3_DestroyObject unlinks and then disposes it. | [Scene object unlink and teardown](d3-object-teardown.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-anim-stream-preload |  | Animation stream preload and attach | Game code creates, changes or removes a 3D object. |  |  |  |
| 1 | Animation stream preload and attach | done |  | Between frames | Animation stream preload and attach has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-conquer-flag |  | Battle flag point marker | Game code creates, changes or removes a 3D object. |  |  |  |
| 3 | Battle flag point marker | done |  | Between frames | Battle flag point marker has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3-build-stage-meshes |  | Construction site stage meshes | Game code creates, changes or removes a 3D object. |  |  |  |
| 5 | Construction site stage meshes | done |  | Between frames | Construction site stage meshes has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-d3-debug-object-drag |  | Debug object mouse drag | Game code creates, changes or removes a 3D object. |  |  |  |
| 7 | Debug object mouse drag | done |  | Between frames | Debug object mouse drag has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3-object-lod-bounds-refresh |  | Object LOD and bounds refresh | Game code creates, changes or removes a 3D object. |  |  |  |
| 9 | Object LOD and bounds refresh | done |  | Between frames | Object LOD and bounds refresh has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-anm-queued-animal-models |  | Queued animal models | Game code creates, changes or removes a 3D object. |  |  |  |
| 11 | Queued animal models | done |  | Between frames | Queued animal models has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-d3-bind-entity-scene-object |  | Scene object binding to a game entity | Game code creates, changes or removes a 3D object. |  |  |  |
| 13 | Scene object binding to a game entity | done |  | Between frames | Scene object binding to a game entity has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-d3-object-dispose |  | Scene object dispose sequence | Game code creates, changes or removes a 3D object. |  |  |  |
| 15 | Scene object dispose sequence | done |  | Between frames | Scene object dispose sequence has finished its step and control returns to the caller. |  |  |  |
| 16 | Between frames | to-d3-object-spawn |  | Scene object spawn and node kind | Game code creates, changes or removes a 3D object. |  |  |  |
| 17 | Scene object spawn and node kind | done |  | Between frames | Scene object spawn and node kind has finished its step and control returns to the caller. |  |  |  |
| 18 | Between frames | to-d3-object-teardown |  | Scene object unlink and teardown | Game code creates, changes or removes a 3D object. |  |  |  |
| 19 | Scene object unlink and teardown | done |  | Between frames | Scene object unlink and teardown has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-anim-stream-preload` | Animation stream preload and attach | Game code creates, changes or removes a 3D object: Animation stream preload and attach. |
| `to-d3-conquer-flag` | Battle flag point marker | Game code creates, changes or removes a 3D object: Battle flag point marker. |
| `to-d3-build-stage-meshes` | Construction site stage meshes | Game code creates, changes or removes a 3D object: Construction site stage meshes. |
| `to-d3-debug-object-drag` | Debug object mouse drag | Game code creates, changes or removes a 3D object: Debug object mouse drag. |
| `to-d3-object-lod-bounds-refresh` | Object LOD and bounds refresh | Game code creates, changes or removes a 3D object: Object LOD and bounds refresh. |
| `to-anm-queued-animal-models` | Queued animal models | Game code creates, changes or removes a 3D object: Queued animal models. |
| `to-d3-bind-entity-scene-object` | Scene object binding to a game entity | Game code creates, changes or removes a 3D object: Scene object binding to a game entity. |
| `to-d3-object-dispose` | Scene object dispose sequence | Game code creates, changes or removes a 3D object: Scene object dispose sequence. |
| `to-d3-object-spawn` | Scene object spawn and node kind | Game code creates, changes or removes a 3D object: Scene object spawn and node kind. |
| `to-d3-object-teardown` | Scene object unlink and teardown | Game code creates, changes or removes a 3D object: Scene object unlink and teardown. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `PreloadAnim` | C source | RELOC | GOLDTL `0x0040eed0` | [`PreloadAnim.c`](../../../../src/Develop/Units/d3/PreloadAnim.c) |
| `d3_UpdateConquerFlag` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d87f0` | [`d3_UpdateConquerFlag.c`](../../../../src/Develop/Units/d3/d3_UpdateConquerFlag.c) |
| `d3_UpdateBuildStageMeshes` | C source | RELOC | GOLDTL `0x00573e10` | [`d3_UpdateBuildStageMeshes.c`](../../../../src/Develop/Units/d3/d3_UpdateBuildStageMeshes.c) |
| `d3_HandleDebugObjectInput` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00449630` | [`d3_debug_object_input.c`](../../../../src/Develop/Units/d3/d3_debug_object_input.c) |
| `d3_UpdateSceneObjectLodAndBounds` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00438450` | [`d3_UpdateSceneObjectLodAndBounds.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c) |
| `anm_QueueAnimalModel` | C source | RELOC | GOLDTL `0x004bcab0` | [`anm_animal_queue.c`](../../../../src/Develop/Units/d3/anm_animal_queue.c) |
| `d3_BindEntitySceneObject` | C source | RELOC | GOLDTL `0x00510820` | [`d3_BindEntitySceneObject.c`](../../../../src/Develop/Units/d3/d3_BindEntitySceneObject.c) |
| `d3_DisposeObject` | C source | RELOC | GOLDTL `0x004398d0` | [`d3_DisposeObject.c`](../../../../src/Develop/Units/d3/d3_DisposeObject.c) |
| `d3_SpawnObject` | C source | RELOC | GOLDTL `0x00439750` | [`d3_SpawnObject.c`](../../../../src/Develop/Units/d3/d3_SpawnObject.c) |
| `d3_UnlinkObject` | C source | EXACT | GOLDTL `0x0043a0a0` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |

## Sub-machines

- [Animation stream preload and attach](d3-anim-stream-preload.md): Helpers that make sure a .baf animation stream is in the animation cache and attach it to a model. PreloadAnim and d3_PreloadLowPolyAnims attach and immediately remove it again, which leaves the stream cached for later use; d3_AttachMatchingAnimation leaves it playing.
- [Battle flag point marker](d3-conquer-flag.md): In battles a flag point is a scene object named in an order record. d3_UpdateConquerFlag keeps a flag model on it in step with the unit that holds the point: a new holder gets a fresh ub_FLUCHTFLAGGE (Fluchtflagge, escape flag) model with a waving animation and the colours of the holder's home building, and a point without holder loses its flag.
- [Construction site stage meshes](d3-build-stage-meshes.md): A building under construction is a scene object named he_<id> on the town map whose child meshes carry stage numbers in their names. d3_UpdateBuildStageMeshes shows the children that belong to the current build stage of the construction action, hides the site before work starts, and destroys it and reveals the finished building once the stage counter passes the total.
- [Debug object mouse drag](d3-debug-object-drag.md): Developer tool: with a debug node selected (d3_DebugSelectedNode), holding the left mouse button rotates it and holding the right button moves it, relative to the debug camera chosen by d3_DebugLightAxisMode. Each button has a drag flag. The first held frame only records the cursor, later frames apply the cursor delta. Releasing a button ends the drag and recomputes the scene lighting.
- [Object LOD and bounds refresh](d3-object-lod-bounds-refresh.md): Per object bookkeeping done by d3_UpdateSceneObjectLodAndBounds when an object is visited for drawing. It selects the LOD draw part, moves the transform dirty bit (0x04 of object+0x214) into bit 0x08, and recomputes the camera transform, the frustum result and the bounds centre only when the object was dirty or has bit 0x10 set. An object already handled in the current tick only gets bit 0x40 added to its visibility byte.
- [Queued animal models](anm-queued-animal-models.md): Animal models (dog, cat, cow, horse, sheep, pig) are acquired into a queue when a scene is prepared and handed to gv_SpawnIfPending later. The queue count only grows.
- [Scene object binding to a game entity](d3-bind-entity-scene-object.md): d3_BindEntitySceneObject names a scene object after its game entity and sets its scene kind. The kind argument selects the Gebaeude (building) or Objekt (object) path; other kinds only link the entity.
- [Scene object dispose sequence](d3-object-dispose.md): d3_DisposeObject releases one scene object: it switches to the object's universe if needed, runs the object's own dispose callback, drops attached effects and animation, unlinks it, recurses into children and unflagged siblings and frees the memory. Each step event is the next phase of the one call.
- [Scene object spawn and node kind](d3-object-spawn.md): d3_SpawnObject allocates a 0x228 byte scene node and decides its node kind (art, +0x218). Requested kinds below 5 are kept. For 5 and above a 0x1ac byte extension block is added and the first letter of the name picks kind 5, 6, 7 or 8.
- [Scene object unlink and teardown](d3-object-teardown.md): How a 3D scene object leaves the scene tree. Bit 1 of flags0 marks an object that is linked. d3_UnlinkObject takes it out of its parent's child list, d3_DestroyObject unlinks and then disposes it. The helpers in the same file release what the object owns: the draw data with its model parts, textures and animations, and the four auxiliary slots.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

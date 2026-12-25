# GOLD model object creation

Generated from [`data/engine3d/d3-spawn-model-object.json`](../../data/engine3d/d3-spawn-model-object.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md) / [Scene object spawn and node kind](d3-object-spawn.md)

GOLD d3_CreateSceneModelObject creates a kind 4 node, loads the model of the same name on demand, assigns the mesh, loads all LOD textures and places the object. A model without a first LOD mesh disposes the node again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-spawn-model-object)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD model object creation](../../svg/engine3d/d3-spawn-model-object.svg)

```mermaid
stateDiagram-v2
    state "No object" as s0
    state "Node created" as s1
    state "Mesh assigned" as s2
    state "Textured and placed" as s3
    [*] --> s0
    s0 --> s0: spawn [!alloc_ok]
    s0 --> s1: spawn
    s1 --> s2: step [model_cached]
    s1 --> s2: step
    s2 --> s0: step [!mesh_ok]
    s2 --> s3: step
    s3 --> s1: spawn [alloc_ok]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No object |  | initial | No model object exists yet, or the last attempt failed and its node was disposed. |  |
| Node created |  | normal | Attached to the parent when one was passed. |  |
| Mesh assigned |  | normal | Model loaded with d3_LoadModel when it was not cached, then d3_AttachCachedModelParts. |  |
| Textured and placed |  | normal | Every texture of every LOD mesh loaded, position and rotation set. Without a parent the node is registered as a root scene object. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No object | spawn | `!alloc_ok` | No object | Out of memory for the node: the caller gets a null pointer. | `ret = 0` | `d3_SpawnObject` | `d3_CreateSceneModelObject.c:70` |
| 1 | No object | spawn |  | Node created | The scene node exists and hangs under its parent when one was given. |  | `d3_SpawnObject` `d3_AttachSceneNode` | `d3_CreateSceneModelObject.c:73` |
| 2 | Node created | step | `model_cached` | Mesh assigned | The model file is already in memory from an earlier object, so only the mesh is attached. |  | `d3_AttachCachedModelParts` | `d3_CreateSceneModelObject.c:78` |
| 3 | Node created | step |  | Mesh assigned | First object of this model: the model file is loaded from disk before the mesh is attached. |  | `d3_LoadModel` `d3_AttachCachedModelParts` | `d3_CreateSceneModelObject.c:76` |
| 4 | Mesh assigned | step | `!mesh_ok` | No object | The model has no usable mesh (missing or broken file): the node is thrown away and the caller gets null. | `ret = 0` | `d3_DisposeObject` | `d3_CreateSceneModelObject.c:101` |
| 5 | Mesh assigned | step |  | Textured and placed | The object receives its textures for all detail levels and appears at the requested place. | `ret = 1` | `d3_LoadTextureSurface` `d3_SetNodePosition` `d3_SetObjectRotation` `d3_RegisterSceneObject` | `d3_CreateSceneModelObject.c:97` |
| 6 | Textured and placed | spawn | `alloc_ok` | Node created | A further call creates another object. |  | `d3_SpawnObject` `d3_AttachSceneNode` | `d3_CreateSceneModelObject.c:73` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `spawn` | d3_CreateSceneModelObject(parent, pos, rot, name) | Game code asks for a visible model, for example a building part or prop, at a position and rotation. |
| `step` | Next stage | Advance to the next stage inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `alloc_ok` | input | bool | 1 |  | d3_SpawnObject returned a node. |
| `has_parent` | input | bool | 0 |  | A parent node was passed. |
| `model_cached` | input | bool | 0 |  | d3_FindCachedModel found the model. |
| `mesh_ok` | input | bool | 1 |  | Model data and its first LOD mesh (+0x104) exist after d3_AttachCachedModelParts. |
| `ret` | output | bool | 0 |  | A node pointer was returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_CreateSceneModelObject` | C source | RELOC | GOLD `0x00446e10` | [`d3_CreateSceneModelObject.c`](../../../../src/Develop/Units/d3/d3_CreateSceneModelObject.c) |

## Notes

- Only a GOLD address is listed. GOLDTL uses d3_CreateSceneModelObject (not covered by this machine) for the same job.
- The LOD count is the byte at +0x96c of the model data; each LOD record is 0x198 bytes.

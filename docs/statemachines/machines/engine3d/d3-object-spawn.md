# Scene object spawn and node kind

Generated from [`data/engine3d/d3-object-spawn.json`](../../data/engine3d/d3-object-spawn.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

d3_SpawnObject allocates a 0x228 byte scene node and decides its node kind (art, +0x218). Requested kinds below 5 are kept. For 5 and above a 0x1ac byte extension block is added and the first letter of the name picks kind 5, 6, 7 or 8.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-spawn)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Scene object spawn and node kind](../../svg/engine3d/d3-object-spawn.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No object" as s0
    state "Requested kind?" as s1
    state "Kind as requested" as s2
    state "Kind 5" as s3
    state "Kind 6 (name r...)" as s4
    state "Kind 7 (name p...)" as s5
    state "Kind 8 (name s...)" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: spawn
    s1 --> s2: [kind ＜ 5]
    s1 --> s5: [letter == 1]
    s1 --> s4: [letter == 2 && !editor]
    s1 --> s3: [letter == 2]
    s1 --> s6: [letter == 3]
    s1 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No object |  | initial | Before the call: no scene node exists for the requested name. |  |
| Requested kind? |  | choice | The fresh node is sorted into a node kind. Callers ask for a generic kind 5 and the first letter of the object name refines it. |  |
| Kind as requested | `0..4` | normal | No extension block. Kind 3 is a camera (d3_SetActiveCamera is applied to nodes of kind 3) and GOLD d3_CreateSceneModelObject requests kind 4 for models. | [GOLD model object creation](d3-spawn-model-object.md) |
| Kind 5 | `5` | normal | Default for requested kinds 5 and above. Also used for r objects while the editor is on. | [Node kind 5 and 6 switch](d3-object-highlight-mode.md) |
| Kind 6 (name r...) | `6` | normal | The int at +0x194 of the extension block is cleared. | [Node kind 5 and 6 switch](d3-object-highlight-mode.md) |
| Kind 7 (name p...) | `7` | normal | Node kind 7, chosen for names starting with p. The editor status line shows angles and intensity for it; what it draws is not established in this part. |  |
| Kind 8 (name s...) | `8` | normal | A light source that matters for shadows, chosen for names starting with s. Sets bit 0 of the byte at +0x215 (GOLD: bit 2 of +0x211), which the shadow code tests. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | spawn |  | Requested kind? | A node is allocated and initialised. Kinds 5 and above also get the extension block that holds their extra parameters. | `has_ext = kind >= 5` | `m_alloc` `d3_InitSceneObject` | `d3_SpawnObject.c:73` |
| 1 | Requested kind? | automatic | `kind < 5` | Kind as requested | Plain nodes, cameras and models keep the kind the caller asked for. | `node_kind = kind` |  | `d3_SpawnObject.c:99` |
| 2 | Requested kind? | automatic | `letter == 1` | Kind 7 (name p...) | The name starts with p: the node becomes kind 7. | `node_kind = 7` |  | `d3_SpawnObject.c:82` |
| 3 | Requested kind? | automatic | `letter == 2 && !editor` | Kind 6 (name r...) | The name starts with r and the game is not in editor mode: the node becomes kind 6, the variant that d3_SetHighlightMode can switch. | `node_kind = 6` |  | `d3_SpawnObject.c:85` |
| 4 | Requested kind? | automatic | `letter == 2` | Kind 5 | Editor mode turns kind 6 back into 5. | `node_kind = 5` |  | `d3_SpawnObject.c:95` |
| 5 | Requested kind? | automatic | `letter == 3` | Kind 8 (name s...) | The name starts with s: the node becomes kind 8 and is marked as a shadow relevant light source (bit 0 of +0x215 is the bit the shadow code tests). | `node_kind = 8` |  | `d3_SpawnObject.c:88` |
| 6 | Requested kind? | automatic |  | Kind 5 | Any other name: the node stays the generic kind 5. | `node_kind = 5` |  | `d3_SpawnObject.c:91` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `spawn` | d3_SpawnObject(kind, name) | Scene loading or game code creates a new scene node with a requested kind and a name. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 5 | 0..8 | Requested kind. |
| `letter` | input | int | 0 | 0 = other, 1 = p, 2 = r, 3 = s | First character of the name. |
| `editor` | input | bool | 0 |  | d3_EditorModeEnabled. |
| `node_kind` | output | int | 0 | 0..8 | Value stored at +0x218 and copied to +0x21c. |
| `has_ext` | output | bool | 0 |  | Extension block at +0x1e8 allocated. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SpawnObject` | C source | RELOC | GOLDTL `0x00439750` | [`d3_SpawnObject.c`](../../../../src/Develop/Units/d3/d3_SpawnObject.c) |
| `d3_CreateSceneModelObject` | C source | RELOC | GOLD `0x00446e10` | [`d3_CreateSceneModelObject.c`](../../../../src/Develop/Units/d3/d3_CreateSceneModelObject.c) |

## Sub-machines

- [Animation weight blend start](d3-anim-weight-blend-start.md): d3_StartAnimWeightBlend stores a weight ramp (from, to, start tick, end tick) on an animation record and sets the current weight for the present tick: the start weight before the ramp, a linear mix inside it, the end weight after it.
- [Attach point binding and child pose](d3-child-anim-pose.md): A child object can follow a named attach point of its parent model (for example d3_LeftHand, d3_RightHand, d3_Head). d3_StartChildAnimByName binds the name, and d3_UpdateObjectAnimPose places every bound child from the blended animation tracks or from the rest pose.
- [GOLD model object creation](d3-spawn-model-object.md): GOLD d3_CreateSceneModelObject creates a kind 4 node, loads the model of the same name on demand, assigns the mesh, loads all LOD textures and places the object. A model without a first LOD mesh disposes the node again.
- [Node kind 5 and 6 switch](d3-object-highlight-mode.md): d3_SetHighlightMode visits every scene node with mask 6 and switches r named nodes between kind 5 and kind 6, then relights the scene. The graphics options call it with 0 or 1.
- [Object LOD page selection](d3-object-lod-select.md): d3_SelectObjectLod picks one LOD page of a model: a forced index from two flag bits, otherwise the camera distance scaled to the LOD count. When the pick differs from the page stored on the object it raises a changed flag, and the mesh update stores the new page.
- [Object world and camera matrix cache](d3-object-view-matrix-cache.md): Two flag masks of +0x216 remember that an object's world matrix (0x20) and its camera relative matrix (0x40) are up to date. d3_UpdateObjectCameraTransform rebuilds only what is missing unless forced or asked for a different camera.

## Notes

- After the kind is set the name is copied (0x40 bytes) and the node records d3_ActiveScene at +0x20c (GOLD +0x208).
- GOLDTL and GOLDDETL (0x00432660) additionally store 1.0 at +0x1a0 of the extension block. GOLD (0x0043c570) does not.
- The debug status line in d3-render-scene-cameras prints Radius, Intensity and FallOff for kinds 5 and 6 and angles plus intensity for 7 and 8; what each kind draws is decided not covered by this machine.

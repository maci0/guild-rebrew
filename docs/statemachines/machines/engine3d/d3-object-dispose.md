# Scene object dispose sequence

Generated from [`data/engine3d/d3-object-dispose.json`](../../data/engine3d/d3-object-dispose.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

d3_DisposeObject releases one scene object: it switches to the object's universe if needed, runs the object's own dispose callback, drops attached effects and animation, unlinks it, recurses into children and unflagged siblings and frees the memory. Each step event is the next phase of the one call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-dispose)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Scene object dispose sequence](../../svg/engine3d/d3-object-dispose.svg)

```mermaid
stateDiagram-v2
    state "Object alive" as s0
    state "Owning universe selected" as s1
    state "Own dispose callback run" as s2
    state "Effects and animation dropped" as s3
    state "Removed from lists and aux slots" as s4
    state "Children and siblings disposed" as s5
    state "Memory freed" as s6
    [*] --> s0
    s0 --> s0: dispose [is_null]
    s0 --> s1: dispose
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Object alive |  | initial | The object exists in a scene and can be drawn, animated and picked. |  |
| Owning universe selected |  | normal | The scene that owns the object is the current one, so list and resource helpers act on the right scene. |  |
| Own dispose callback run |  | normal | The first pointer of the +0x1ec block is called if set, the +0x1d4 block is freed and a scene kind of 1 is replaced by the stored art value unless that value is d3_OBJECT_HIDDEN. |  |
| Effects and animation dropped |  | normal | Particle or mesh effects attached to the object and its movement animation no longer exist. |  |
| Removed from lists and aux slots |  | normal | No scene list, shadow slot or other object refers to the object any more. |  |
| Children and siblings disposed |  | normal | The object's children and following siblings were disposed the same way. |  |
| Memory freed |  | final | The object's memory is returned; any pointer to it is now invalid. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Object alive | dispose | `is_null` | Object alive | A null pointer is ignored, which lets callers dispose optional objects without checking. |  |  | `d3_DisposeObject.c:129` |
| 1 | Object alive | dispose |  | Owning universe selected | A foreign universe formats 'd3_DisposeObject(): invalid universe by object %s', computes the slot index from the pointer and selects it quietly. | `switched = foreign_universe` | `d3_SelectSceneContext` | `d3_DisposeObject.c:135` |
| 2 | Owning universe selected | step |  | Own dispose callback run | The object's owner (for example a building binding) is told the object is going away, and its extension block is freed. |  | `m_FreeTracked` | `d3_DisposeObject.c:140` |
| 3 | Own dispose callback run | step |  | Effects and animation dropped | Every mesh object in the universe render list whose owner (+0x2e4) is this object is freed. The track animation is freed when has_track is set. |  | `d3_FreeMeshObject` `d3_FreeObjectAnimation` | `d3_DisposeObject.c:150` |
| 4 | Effects and animation dropped | step |  | Removed from lists and aux slots | List removal needs in_list. Scene kind 8 clears matching aux slots on all objects matching visit mask 0xc0. Mask 0x1 of zusatz_flag cleans the object's own aux slots. The +0x1e8 block is freed. |  | `d3_RemoveObjectFromList` `d3_VisitSceneObjects` `d3_CleanupObjectAuxSlots` `m_FreeTracked` | `d3_DisposeObject.c:159` |
| 5 | Removed from lists and aux slots | step |  | Children and siblings disposed | Recursive calls for the child (has_child) and for the next sibling (has_free_sibling). |  | `d3_DisposeObject` | `d3_DisposeObject.c:172` |
| 6 | Children and siblings disposed | step |  | Memory freed | The sound voice at +0x210 is stopped, draw data is released, the object is freed and the saved context is selected again after a foreign universe. | `switched = 0` | `d3snd_StopSourceVoiceSafe` `d3_CleanupObjectDrawData` `m_FreeTracked` `d3_SelectSceneContext` | `d3_DisposeObject.c:178` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispose` | d3_DisposeObject(obj) | Game or engine code removes a scene object such as a character model, building part or effect. |
| `step` | next phase | The same call continues with its next block; no outside stimulus is involved. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_null` | input | bool | 0 |  | The object pointer is 0. |
| `foreign_universe` | input | bool | 0 |  | The object's universe pointer (+0x20c, GOLD +0x208) differs from d3_ActiveScene. |
| `switched` | internal | bool | 0 |  | A context switch was done and must be undone. |
| `has_track` | input | bool | 0 |  | Track animation pointer at +0x1d0 is nonzero. |
| `in_list` | input | bool | 1 |  | Mask 0x2 of the flag byte at +0x214 (GOLD +0x210): the object is linked into a scene list. |
| `has_child` | input | bool | 0 |  | kinder pointer at +0x200 (GOLD +0x1fc) is nonzero. |
| `has_free_sibling` | input | bool | 0 |  | naechstes pointer is nonzero and mask 0x1 of the sibling's flag byte (+0x214, GOLD +0x210) is clear. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_DisposeObject` | C source | RELOC | GOLDTL `0x004398d0` | [`d3_DisposeObject.c`](../../../../src/Develop/Units/d3/d3_DisposeObject.c) |
| `d3_CleanupObjectDrawData` | C source | RELOC | GOLDTL `0x00439d80` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |
| `d3_ReleaseObjectResources` | C source | RELOC | GOLD `0x0043cc90` | [`d3_ClearObjectDrawRecord.c`](../../../../src/Develop/Units/d3/d3_ClearObjectDrawRecord.c) |

## Notes

- GOLD (0x0043c7a0) differs: slot stride 0x3e0, effects are freed with d3_FreeMeshObject by owner at +0x2e0, the global slot at 0xfb9900 is cleared when it names the object, the +0x960 and +0x964 blocks of the +0x1ec extension are freed, and light nodes are freed (scene kind 6, or kind 5 whose name starts with 'r', plus a visit of mask 0x87) before the kind 8 visit.
- d3_CleanupObjectDrawData releases every draw part and part 3: GOLD calls d3_ReleaseObjectResources, the other editions d3_ReleaseObjectResources (d3_object.c:215-225).
- GOLD d3_ReleaseObjectResources resets transparency when alpha (+0x190) is below 0xff or bit 1 of +0x192 is set, frees the two tracked buffers, releases each material reference and the list, calls the model's release callback at +0x1e8 and releases up to three animations at +0x84 with stride 0x7c.

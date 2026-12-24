# Scene object unlink and teardown

Generated from [`data/engine3d/d3-object-teardown.json`](../../data/engine3d/d3-object-teardown.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

How a 3D scene object leaves the scene tree. Mask 2 of flags0 marks an object that is linked. d3_UnlinkObject takes it out of its parent's child list, d3_DestroyObject unlinks and then disposes it. The helpers in the same file release what the object owns: the draw data with its model parts, textures and animations, and the four auxiliary slots.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-teardown)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 6 | `object->flags0 & 2` |

Reviewed: a second reader compared every transition with the code.

![Scene object unlink and teardown](../../svg/engine3d/d3-object-teardown.svg)

```mermaid
stateDiagram-v2
    state "Linked in scene" as s0
    state "Detached" as s1
    state "Disposed" as s2
    [*] --> s0
    s0 --> s1: unlink
    s0 --> s1: remove-from-list
    s0 --> s0: cleanup-draw
    s1 --> s1: cleanup-draw
    s0 --> s2: destroy
    s1 --> s2: destroy
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Linked in scene | `flags0 & 2` | initial | The object is part of a scene tree and is visited by updates and rendering. |  |
| Detached | `!(flags0 & 2)` | normal | The object exists but belongs to no tree. d3_UnlinkObject clears the parent and sibling pointers; d3_RemoveObjectFromList only clears mask 2 and leaves them set. |  |
| Disposed |  | final | The object was handed to d3_DisposeObject and must not be used again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Linked in scene | unlink |  | Detached | The siblings are joined around the object. If it was the first child, the parent's child pointer moves to the next sibling. |  |  | `d3_UnlinkObject:1` |
| 1 | Linked in scene | remove-from-list |  | Detached | For object kinds 1 to 8 the neighbours are joined; other kinds only lose mask 2. If the removed object is the active camera, the engine is left without a camera. The object's own sibling pointers are not cleared. | `camera_cleared = is_camera` |  | `d3_RemoveObjectFromList:1` |
| 2 | Linked in scene | cleanup-draw |  | Linked in scene | The model parts are released: transparency reset, textures and animations given back, model released. The object stays in the tree without anything to draw. | `has_draw = 0` | `d3_ReleaseObjectResources` `m_FreeTracked` | `d3_CleanupObjectDrawData:1` |
| 3 | Detached | cleanup-draw |  | Detached | The draw data of an already detached object is released. | `has_draw = 0` | `d3_ReleaseObjectResources` `m_FreeTracked` | `d3_CleanupObjectDrawData:1` |
| 4 | Linked in scene | destroy |  | Disposed | The object is unlinked and disposed in one call, which returns 1. |  | `d3_UnlinkObject` `d3_DisposeObject` | `d3_DestroyObject:4` |
| 5 | Detached | destroy |  | Disposed | A detached object is disposed. The unlink step runs again: harmless on pointers cleared by d3_UnlinkObject, but after d3_RemoveObjectFromList the old sibling pointers are still set and are written through again. |  | `d3_UnlinkObject` `d3_DisposeObject` | `d3_DestroyObject:4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `unlink` | d3_UnlinkObject() | The object is taken out of its parent's child list. |
| `remove-from-list` | d3_RemoveObjectFromList() | The object is taken out of a doubly linked list without touching the parent. |
| `cleanup-draw` | d3_CleanupObjectDrawData() | The object's draw data is released. |
| `destroy` | d3_DestroyObject() | The object is removed for good. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_camera` | input | bool | 0 |  | object->art is 3 and the object is d3_ActiveCamera. |
| `has_draw` | internal | bool | 1 |  | object->zeichendaten (draw data) is allocated. |
| `camera_cleared` | output | bool | 0 |  | d3_ActiveCamera was reset to 0 by the removal. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UnlinkObject` | C source | EXACT | GOLDTL `0x0043a0a0` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |
| `d3_DestroyObject` | C source | RELOC | GOLDTL `0x00442be0` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |
| `d3_RemoveObjectFromList` | C source | RELOC | GOLDTL `0x00439b30` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |
| `d3_CleanupObjectDrawData` | C source | RELOC | GOLDTL `0x00439d80` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |
| `d3_ReleaseObjectResources` | C source | RELOC | GOLDTL `0x00439c90` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |
| `d3_CleanupObjectAuxSlots` | C source | RELOC | GOLDTL `0x00456b80` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |

## Notes

- d3_DestroyObject on a null pointer returns 0 and does nothing (d3_DestroyObject:12).
- d3_UnlinkObject reads object->eltern (parent) only when the object has no previous sibling. A root object always has one: d3_RegisterSceneObject (GOLDTL 0x00439aa0, RELOC) links every object of nonzero kind between the scene sentinels, so the parent is read only for children attached by d3_AttachSceneNode, which have one. d3_UnlinkObject has three callers (0x00442bea d3_DestroyObject, 0x004459fd d3_ReparentObject, 0x00448aae SaveGroup); the last two attach the object again at once. A null parent is therefore dereferenced only when an object is destroyed twice, or for a kind 0 object created without a parent, which d3_RegisterSceneObject does not link; whether any caller creates and destroys such an object was not checked.
- d3_ReleaseObjectResources (TL builds) per model part: if the part's alpha byte +0x49c is below 0xff or bit 0 of +0x49e is set, transparency is reset to opaque first. Then the per-material texture array, the model (through its function pointer at +0x1ec) and three animation slots at +0x390 are released.
- d3_CleanupObjectDrawData releases teile_anzahl parts and then always the part at index 3. Gold calls d3_ReleaseObjectResources instead.
- d3_CleanupObjectAuxSlots releases the four zusatz (extra) slots when zusatz_flag is set. It does not change the link state.
- d3_DisposeObject (GoldTL 0x004398d0) is not covered by this machine.
- The Gold only function d3_ClipVertexList in this file (GOLD 0x00439c90, 871 bytes) was scanned natively. Its only global accesses are the vertex counts 0x00633458 (input) and 0x00633454 (output); both callers, at 0x0043ad6e and 0x0043b1c7, store 3 into the input count before each call and read the output count afterwards. The clipped vertices go to one of two 0x200 byte buffers from 0x00fc4c60. No value persists between calls, so it is not modelled; its clipping arithmetic was not compared with the C.
- d3_DestroyObject: GOLD 0x00447190, GOLDDE 0x00447190, GOLDTL 0x00442be0 and GOLDDETL 0x0043b030. d3_ReleaseObjectResources: GOLD 0x0043cc90, GOLDDE 0x0043cc90, GOLDTL 0x00439c90 and GOLDDETL 0x00432ba0.

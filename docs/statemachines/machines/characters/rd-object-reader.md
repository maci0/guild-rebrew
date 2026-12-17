# Scene object record reader (rd_object)

Generated from [`data/characters/rd-object-reader.json`](../../data/characters/rd-object-reader.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

rd_object reads one object record from a scene stream and recurses into its child and sibling records. The object kind selects which field block follows the header. The stream version gates most optional fields.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/rd-object-reader)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 11 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![Scene object record reader (rd_object)](../../svg/characters/rd-object-reader.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not reading" as s0
    state "Header read, object spawned" as s1
    state "Hidden or model block" as s2
    state "Position and rotation block" as s3
    state "Kind 0 block" as s4
    state "Light block" as s5
    state "Unknown kind" as s6
    state "Placeholder for an absent record" as s7
    state "Child subtree" as s8
    state "Sibling chain" as s9
    state "Events and pick mask" as s10
    [*] --> s0
    s0 --> s0: read [!version_ok]
    s0 --> s1: read [present]
    s0 --> s7: read
    s1 --> s2: next [kind == 1 || kind == 4]
    s1 --> s3: next [kind == 2 || kind == 3]
    s1 --> s4: next [kind == 0]
    s1 --> s5: next [kind ≥ 5 && kind ≤ 8]
    s1 --> s6: next
    s2 --> s3: next
    s3 --> s8: next
    s4 --> s8: next
    s5 --> s8: next
    s6 --> s8: next
    s7 --> s8: next
    s8 --> s9: next [has_child]
    s8 --> s9: next
    s9 --> s10: next [placeholder && !has_child && !has_sibling]
    s9 --> s10: next [has_sibling]
    s9 --> s10: next
    s10 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not reading |  | initial | No object record is being read. |  |
| Header read, object spawned |  | normal | Name, two aux dwords by version, type and hidden marker. |  |
| Hidden or model block | `1, 4` | normal | Flag bytes and model or LOD names. |  |
| Position and rotation block | `2, 3` | normal | Shared tail of kinds 1 to 4. |  |
| Kind 0 block | `0` | normal | The record holds a visibility flag byte, one dword, the position and two more vectors stored at +0x5c and +0x90. No rotation is read; the rotation set later is the one the spawned object already has. |  |
| Light block | `5..8` | normal | Light slots, 7 per object. |  |
| Unknown kind |  | normal | Reports "Unkown Object-Type in rd_object()!". |  |
| Placeholder for an absent record |  | normal | The file marks the record as absent, so an empty node stands in for it. |  |
| Child subtree |  | normal | The objects that hang below this object are read. |  |
| Sibling chain |  | normal | The objects that follow this object on the same level are read. |  |
| Events and pick mask |  | normal | The object's events and its mouse pick mask are read and the object is complete. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not reading | read | `!version_ok` | Not reading | The file version is not supported, so no object is created. | `returned_object = 0` |  | `rd_object.c:75` |
| 1 | Not reading | read | `present` | Header read, object spawned | Versions before 0x3a6c00a6 map the stored type 0..8 to a kind; later versions store the kind. | `placeholder = 0` | `vfs_ReadByte` `vfs_ReadCString` `vfs_ReadDwordTL` `d3_SpawnObject` | `rd_object.c:129` |
| 2 | Not reading | read |  | Placeholder for an absent record | The record is marked absent and an empty node is created in its place. | `placeholder = 1` | `d3_SpawnObject` | `rd_object.c:358` |
| 3 | Header read, object spawned | next | `kind == 1 \|\| kind == 4` | Hidden or model block | The object is a mesh, so the mesh data follows. |  |  | `rd_object.c:138` |
| 4 | Header read, object spawned | next | `kind == 2 \|\| kind == 3` | Position and rotation block | The object is a transform node, so position and rotation follow. |  |  | `rd_object.c:206` |
| 5 | Header read, object spawned | next | `kind == 0` | Kind 0 block | The object has kind 0. Its flag byte, one dword, its position and two vectors follow, but no rotation. |  |  | `rd_object.c:224` |
| 6 | Header read, object spawned | next | `kind >= 5 && kind <= 8` | Light block | The object is a light, so the light settings follow. |  |  | `rd_object.c:235` |
| 7 | Header read, object spawned | next |  | Unknown kind | The object kind is unknown. The game reports it and reads no kind data. |  | `ReportClientMessage` | `rd_object.c:342` |
| 8 | Hidden or model block | next |  | Position and rotation block | Falls through to the transform block. When a LOD model from version 0x3a6c00a4 fails to load, the global d3_MissingLodFlag is set; the "Missing LOD" text is formatted but never reported. |  | `d3_LoadModel` `d3_AttachCachedModelParts` `d3_AddObjectDrawData` | `rd_object.c:208` |
| 9 | Position and rotation block | next |  | Child subtree | The transform is applied and the reader goes on to the children. |  | `vfs_ReadVec3` `d3_SetObjectRotation` `d3_SetNodePosition` `d3_SetObjectVisible` | `rd_object.c:345` |
| 10 | Kind 0 block | next |  | Child subtree | The plain node's data is applied and the reader goes on to the children. |  | `vfs_ReadDword` `vfs_ReadVec3` `d3_SetObjectRotation` `d3_SetNodePosition` `d3_SetObjectVisible` | `rd_object.c:345` |
| 11 | Light block | next |  | Child subtree | Missing light slots up to 7 are filled from the last one read. |  | `d3_GetSceneVersionSlotCount` `vfs_ReadDword` `vfs_ReadVec3` `d3_SetObjectRotation` `d3_SetNodePosition` `d3_SetObjectVisible` | `rd_object.c:345` |
| 12 | Unknown kind | next |  | Child subtree | Nothing was read for the unknown kind. Rotation and position are still applied from the spawned object's fields and the reader goes on to the children. |  | `d3_SetObjectRotation` `d3_SetNodePosition` `d3_SetObjectVisible` | `rd_object.c:345` |
| 13 | Placeholder for an absent record | next |  | Child subtree | The empty node has no data of its own and the reader goes on to the children. |  |  | `rd_object.c:366` |
| 14 | Child subtree | next | `has_child` | Sibling chain | The object has children, which are read and attached below it. A root object that is not a placeholder is then registered with the scene. |  | `rd_object` `d3_AttachSceneNode` `d3_RegisterSceneObjectTl` | `rd_object.c:368` |
| 15 | Child subtree | next |  | Sibling chain | The object has no children. A root object that is not a placeholder is registered with the scene. |  | `d3_RegisterSceneObjectTl` | `rd_object.c:370` |
| 16 | Sibling chain | next | `placeholder && !has_child && !has_sibling` | Events and pick mask | An empty placeholder is freed and the call returns null. | `returned_object = 0` | `m_FreeTracked` | `rd_object.c:378` |
| 17 | Sibling chain | next | `has_sibling` | Events and pick mask | More objects follow on the same level, which are read and chained to this one. A placeholder is registered with the scene. | `returned_object = 1` | `rd_object` `d3_AppendObjectSibling` `d3_RegisterSceneObjectTl` | `rd_object.c:375` |
| 18 | Sibling chain | next |  | Events and pick mask | No further object follows on this level. A placeholder that has children is registered with the scene. | `returned_object = 1` | `d3_RegisterSceneObjectTl` | `rd_object.c:381` |
| 19 | Events and pick mask | next |  | Not reading | Events are read from version 0x3a6c00a7. The pick mask is 0 for typed objects whose scene kind is not 2, 3 or 4 and -1 otherwise. With the resources argument set, the textures of up to three LODs are loaded. |  | `d3_ReadObjectEvents` `d3_LoadTextureSurfaceTl` | `rd_object.c:413` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `read` | rd_object() | The scene loader reads the next object record from a scene file. |
| `next` | next step | The reader moves on to the next part of the record. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `version_ok` | input | bool | 1 |  | Stream version is 0x3a6c000b or newer. |
| `present` | input | bool | 1 |  | Presence byte of the record. |
| `kind` | input | int | 4 | 0 = kind 0, 1 = hidden, 2 = node, 3 = camera, 4 = model, 5 = light 5, 6 = light 6, 7 = light 7, 8 = light 8, 9 = unknown | Object kind after spawning. |
| `has_child` | input | bool | 0 |  | Child byte after the record. |
| `has_sibling` | input | bool | 0 |  | Sibling byte after the child subtree. |
| `placeholder` | internal | bool | 0 |  | A STRANGEFUCK placeholder object stands in for an absent record. |
| `returned_object` | output | bool | 0 |  | The call returns an object pointer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `rd_object` | C source | RELOC | GOLDTL `0x00447110` | [`rd_object.c`](../../../../src/Develop/DieGildeAddOn/game/rd_object.c) |

## Notes

- GOLD rd_object (0x0044abb0, 3432 bytes) is a STUB in C; this machine describes GOLDTL 0x00447110 and GOLDDETL 0x0043e890, both RELOC. The GOLD native was disassembled and compared with GOLDTL: both make the same 89 calls in the same order (GOLD uses d3_AssignObjectMesh, d3_GetScenePresetCount, d3_RegisterSceneObject and d3_LoadTextureSurface where GOLDTL has the TL variants) and test the same constants, so the version gates and kind blocks of this machine hold for GOLD. Differences found: the object flag bits are packed at other positions, the three texture records have a stride of 0x198 instead of 0x4a4 (0x0044b8b4), and after positioning GOLD clears bit 0x20 of +0x210 when the scene kind at +0x220 is 1 (0x0044b682..0x0044b687), a step GOLDTL does not have. Matched branch by branch, every kind block reads the same fields in the same order; the remaining differences are layout and two stored values. GOLD keeps the object fields 4 bytes lower (+0x200, +0x1f8 and flag bytes +0x210..+0x212 for GOLDTL +0x204, +0x1fc and +0x214..+0x216; +0x218 and +0x220 are unchanged), with the bits moved: GOLDTL +0x214 bit 0x20 is GOLD +0x210 bit 0x80, 0x214/0x40 is 0x211/0x01, 0x214/0x80 is 0x211/0x02, 0x215/0x01 is 0x211/0x04, 0x215/0x04 is 0x211/0x10, and 0x216 bits 0x03, 0x04, 0x08, 0x10 are 0x212 bits 0x0c, 0x10, 0x20, 0x40. GOLD stores two values GOLDTL reads and drops (rd_object.c:142 and :239): the second model byte and the first light byte both go to +0x210 bit 0x20 (0x0044ad8b, 0x0044b185), the bit later cleared for scene kind 1. GOLD also stores the first model dword at +0x214 (0x0044aea6; GOLDTL drops it, rd_object.c:164). In the draw records the model pointer and texture entries are at +0x104 and +0x108 (GOLDTL +0x40c and +0x410), the model's texture count at +0x1e0 (GOLDTL +0x1e4), and the GOLD texture load passes an extra argument 0 (0x0044b89f).
- A hidden marker makes the object invisible and prefixes its name with '!'.
- Kind numbers: d3_OBJECT_HIDDEN 1, d3_OBJECT_CAMERA 3, d3_OBJECT_MODEL 4 (object_kinds.h).
- The model block has two formats: from version 0x3a6c00a4 one optional LOD name, before that a list of model names plus a shadow model.
- The marker step at rd_object.c:348 (d3_SetObjectVisible and the '!' name prefix) runs after every typed kind block, so it is listed on each transition into the child subtree except the placeholder one.

# Scene object supermap flags (GOLD)

Generated from [`data/engine3d/d3-object-supermap-flags.json`](../../data/engine3d/d3-object-supermap-flags.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

In GOLD, byte +0x212 of a scene object carries a two-bit transient layer (bits 2 and 3) and a blocked bit (0x10). d3_ProjectObjectToSupermap leaves an object out of the supermap when its layer shares a bit with the supermap's layer mask (+0x30) and it is not blocked; d3_ExpandObjectBounds likewise counts only objects with layer 0 or the blocked bit. Scripts set both through the SetTransient and SetBlocked commands.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-supermap-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 3 | 17 | `obj[0x212] & 0x1c` |

Reviewed: a second reader compared every transition with the code.

![Scene object supermap flags (GOLD)](../../svg/engine3d/d3-object-supermap-flags.svg)

```mermaid
stateDiagram-v2
    state "Layer 0" as s0
    state "Transient layer" as s1
    state "Blocked" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: init
    s0 --> s1: set-transient [(tag & 3) != 0]
    s1 --> s1: set-transient [(tag & 3) != 0]
    s1 --> s0: set-transient [(tag & 3) == 0]
    s2 --> s2: set-transient
    s0 --> s2: set-blocked [(tag & 1) != 0]
    s1 --> s2: set-blocked [(tag & 1) != 0]
    s2 --> s1: set-blocked [(tag & 1) == 0 && layer != 0]
    s2 --> s0: set-blocked [(tag & 1) == 0 && layer == 0]
    s0 --> s1: mark-building [is_wall_proto]
    s0 --> s1: mark-building [!is_wall_proto && !tor_unmapped]
    s1 --> s1: mark-building [!tor_unmapped]
    s2 --> s2: mark-building [!tor_unmapped]
    s1 --> s1: project [(layer & map_mask) != 0]
    s1 --> s1: project [(layer & map_mask) == 0]
    s0 --> s0: project
    s2 --> s2: project
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Layer 0 | `0x00` | initial | The object is always drawn into the supermap. |  |
| Transient layer | `0x04..0x0c` | normal | The object is left out of supermaps whose layer mask matches its layer, such as passable gates and props. |  |
| Blocked | `0x10` | normal | The object always counts as an obstacle in the supermap, even with a matching transient layer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | init |  | Layer 0 | Object set-up keeps only bits 0x01, 0x40 and 0x80 of the byte, clearing layer and blocked bit. | `layer = 0`<br>`blocked = 0` |  | `d3_InitSceneObject.c:64` |
| 1 | Layer 0 | set-transient | `(tag & 3) != 0` | Transient layer | A script puts the object on a transient layer. | `layer = tag & 3` |  | `ecmd_SetTransient.c:21` |
| 2 | Transient layer | set-transient | `(tag & 3) != 0` | Transient layer | A script moves the object to another transient layer. | `layer = tag & 3` |  | `ecmd_SetTransient.c:21` |
| 3 | Transient layer | set-transient | `(tag & 3) == 0` | Layer 0 | A script makes the object part of every supermap again. | `layer = 0` |  | `ecmd_SetTransient.c:21` |
| 4 | Blocked | set-transient |  | Blocked | The layer changes, but the blocked bit still keeps the object in the supermap. | `layer = tag & 3` |  | `ecmd_SetTransient.c:21` |
| 5 | Layer 0 | set-blocked | `(tag & 1) != 0` | Blocked | A script marks the object as an obstacle. | `blocked = 1` |  | `ecmd_SetBlocked.c:21` |
| 6 | Transient layer | set-blocked | `(tag & 1) != 0` | Blocked | A script marks a transient object as an obstacle. | `blocked = 1` |  | `ecmd_SetBlocked.c:21` |
| 7 | Blocked | set-blocked | `(tag & 1) == 0 && layer != 0` | Transient layer | The obstacle mark is removed and the transient layer applies again. | `blocked = 0` |  | `ecmd_SetBlocked.c:21` |
| 8 | Blocked | set-blocked | `(tag & 1) == 0 && layer == 0` | Layer 0 | The obstacle mark is removed from an object on layer 0. | `blocked = 0` |  | `ecmd_SetBlocked.c:21` |
| 9 | Layer 0 | mark-building | `is_wall_proto` | Transient layer | Parts of a type 0x1f building go on both transient layers. | `layer = 3` |  | `d3_ClassifyBuildingSceneObject.c:44` |
| 10 | Layer 0 | mark-building | `!is_wall_proto && !tor_unmapped` | Transient layer | Building parts of other prototypes, and gb_ parts without a prototype whose name has no _TOR_, go on layer 1 (mask 0x8 cleared, mask 0x4 set). | `layer = 1` |  | `d3_ClassifyBuildingSceneObject.c:13` |
| 11 | Transient layer | mark-building | `!tor_unmapped` | Transient layer | The callback overwrites an existing layer the same way: layer 3 for type 0x1f building parts, layer 1 for the rest. | `layer = is_wall_proto ? 3 : 1` |  | `d3_ClassifyBuildingSceneObject.c:13` |
| 12 | Blocked | mark-building | `!tor_unmapped` | Blocked | The layer is set as for any building part; the blocked bit is kept, so the object stays in the supermap. | `layer = is_wall_proto ? 3 : 1` |  | `d3_ClassifyBuildingSceneObject.c:13` |
| 13 | Transient layer | project | `(layer & map_mask) != 0` | Transient layer | The object is skipped: this supermap ignores its layer. | returns `1` |  | `0x0045e22b` |
| 14 | Transient layer | project | `(layer & map_mask) == 0` | Transient layer | This supermap does not mask the object's layer, so its faces are projected. |  |  | `0x0045e238` |
| 15 | Layer 0 | project |  | Layer 0 | Layer 0 objects are always projected. |  |  | `0x0045e238` |
| 16 | Blocked | project |  | Blocked | Blocked objects are always projected and their vertices carry the blocked bit. |  |  | `0x0045e230` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_InitSceneObject(obj) | A scene object is set up after loading. |
| `set-transient` | SetTransient(obj, tag) | Script command registered by evt_RegisterSceneCommands. |
| `set-blocked` | SetBlocked(obj, tag) | Script command registered by evt_RegisterSceneCommands. |
| `mark-building` | d3_ClassifyBuildingSceneObject(obj) | Scene walk callback over objects whose name starts with gb_ (building parts). |
| `project` | d3_ProjectObjectToSupermap(obj, smap) | The supermap (height and walk map) is rebuilt from the scene objects. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `layer` | internal | int | 0 | 0..3 | Transient layer, bits 2 and 3 of +0x212. 0 means the object is always part of the supermap. |
| `blocked` | internal | bool | 0 |  | Bit 0x10 of +0x212: the object stays in the supermap whatever its layer, and its projected vertices carry the blocked bit (bit 0 of vertex byte +0x41). |
| `tag` | input | int | 0 | 0..255 | Byte argument of the script command; SetTransient keeps its low two bits, SetBlocked its low bit. |
| `map_mask` | input | int | 0 | 0..3 | Layer mask byte +0x30 of the supermap being built. |
| `is_wall_proto` | input | bool | 0 |  | The gb_ scene object belongs to a building prototype of type 0x1f. |
| `tor_unmapped` | input | bool | 0 |  | The gb_ object has no building prototype (byte +0x4b is not 2) and its name contains _TOR_ (gate); the callback leaves such gate parts unchanged. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ecmd_SetTransient` | C source | RELOC | GOLD `0x0040ef40` | [`ecmd_SetTransient.c`](../../../../src/Develop/DieGildeAddOn/game/ecmd_SetTransient.c) |
| `ecmd_SetBlocked` | C source | RELOC | GOLD `0x0040eef0` | [`ecmd_SetBlocked.c`](../../../../src/Develop/DieGildeAddOn/game/ecmd_SetBlocked.c) |
| `d3_InitSceneObject` | C source | RELOC | GOLD `0x0043ce60` | [`d3_InitSceneObject.c`](../../../../src/Develop/Units/d3/d3_InitSceneObject.c) |
| `d3_ClassifyBuildingSceneObject` | C source | RELOC | GOLD `0x00511730` | [`d3_ClassifyBuildingSceneObject.c`](../../../../src/Develop/Units/d3/d3_ClassifyBuildingSceneObject.c) |
| `d3_ExpandObjectBounds` | C source | EXACT | GOLD `0x0045e170` | [`d3_GetTerrainSurfaceType.c`](../../../../src/Develop/Units/d3/d3_GetTerrainSurfaceType.c) |
| `d3_ProjectObjectToSupermap` | native disassembly | RELOC | GOLD `0x0045e200` | [`d3_GetTerrainSurfaceType.c`](../../../../src/Develop/Units/d3/d3_GetTerrainSurfaceType.c) |

## Notes

- GOLD only. The comment in d3_ClassifyBuildingSceneObject.c says the GOLDTL twin (0x514e80) uses bits 0 and 1 of another layout; ecmd_SetBlocked and ecmd_SetTransient have only GOLD addresses.
- Both script commands log a script error (string 0x5f2968 or 0x5f2988) and return 0 when the object handle is null.
- Other C writers of the same byte: ch_SetBodyAttachment, he_CreateAnimatedEntityMarker, sonnenstrahlen.c and d3_UpdateCannonProjectiles set layer 3 (|= 0xc); cm_ExReplaceCharacterModel, d2_RunKanoneUI and d2_RunChooseCityDialog set layer 1. Their target editions were not checked here.
- d3_ExpandObjectBounds (d3_GetTerrainSurfaceType.c:215) grows the scene bounds only from objects with layer 0 or the blocked bit.
- d3_ProjectObjectToSupermap returns 1 at once for an object without a mesh (+0x1cc null, 0x0045e213), whatever its flags; d3_ExpandObjectBounds skips it as well.

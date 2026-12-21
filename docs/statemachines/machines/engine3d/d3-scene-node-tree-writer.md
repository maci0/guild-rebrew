# Scene tree writer record types

Generated from [`data/engine3d/d3-scene-node-tree-writer.json`](../../data/engine3d/d3-scene-node-tree-writer.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

Writes a scene tree to a stream, one record per node, recursing first into the first saved child and then into the next saved sibling. Only nodes with flag bit 0x80 are saved. The record body depends on the object kind: models, plain transform nodes, cameras, the root kind 0 and the light kinds 5 to 8 each have their own field list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-node-tree-writer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 13 | `kind (local)` |

Reviewed: a second reader compared every transition with the code.

![Scene tree writer record types](../../svg/engine3d/d3-scene-node-tree-writer.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Presence byte" as s0
    state "Record type" as s1
    state "Model fields" as s2
    state "Transform fields" as s3
    state "Kind 0 fields" as s4
    state "Kind 5 to 8 fields" as s5
    state "Unknown kind" as s6
    state "Child and sibling" as s7
    state "Event table written" as s8
    [*] --> s0
    s0 --> s1: write [saved]
    s0 --> s7: write
    s1 --> s2: [kind == 1 || kind == 4]
    s1 --> s3: [kind == 2 || kind == 3]
    s1 --> s4: [kind == 0]
    s1 --> s5: [kind ≥ 5 && kind ≤ 8]
    s1 --> s6
    s2 --> s3
    s3 --> s7
    s4 --> s7
    s5 --> s7
    s6 --> s7
    s7 --> s8
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Presence byte |  | initial | One byte tells the reader whether a record for this node follows. |  |
| Record type |  | choice | The common header was written: name, two ints, the kind and a byte that says the node is hidden. |  |
| Model fields |  | normal | Render flag bytes and the model name, with a trailing _digit variant suffix removed. |  |
| Transform fields |  | normal | Position, rotation, an optional second pair of vectors and ten vector pairs. |  |
| Kind 0 fields |  | normal | A short record: one flag byte, one int and three vectors. |  |
| Kind 5 to 8 fields |  | normal | Light style record: colours as ints, three vectors, and seven sub records with timing and vector values. |  |
| Unknown kind |  | normal | The kind is not known to the writer. Nothing is written for the body and a message is reported. |  |
| Child and sibling |  | normal | Two bytes say whether a child record and a sibling record follow. Each one is written by a recursive call. |  |
| Event table written |  | final | The node's event table closes the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Presence byte | write | `saved` | Record type | The node is saved. A leading ! in the name of a hidden node is dropped. |  | `vfs_WriteByte` `vfs_WriteCString` `vfs_WriteInt` | `d3_WriteSceneNodeTree.c:100` |
| 1 | Presence byte | write |  | Child and sibling | The node is not saved. Only a zero byte is written, but its children and siblings are still searched. |  | `vfs_WriteByte` | `d3_WriteSceneNodeTree.c:102` |
| 2 | Record type | automatic | `kind == 1 \|\| kind == 4` | Model fields | The node shows a 3D model, visible or hidden, so its model data is written. |  | `vfs_WriteByte` `vfs_WriteInt` `vfs_WriteCString` | `d3_WriteSceneNodeTree.c:122` |
| 3 | Record type | automatic | `kind == 2 \|\| kind == 3` | Transform fields | Kind 2 nodes and cameras have only a transform. |  | `vfs_WriteVec3` `vfs_WriteByte` | `d3_WriteSceneNodeTree.c:147` |
| 4 | Record type | automatic | `kind == 0` | Kind 0 fields | Kind 0 has its own short record. |  | `vfs_WriteByte` `vfs_WriteInt32` `vfs_WriteVec3` | `d3_WriteSceneNodeTree.c:161` |
| 5 | Record type | automatic | `kind >= 5 && kind <= 8` | Kind 5 to 8 fields | Kinds 5 to 8 share the long record with seven sub records. |  | `vfs_WriteByte` `vfs_WriteInt32` `vfs_WriteVec3` `vfs_WriteInt` | `d3_WriteSceneNodeTree.c:168` |
| 6 | Record type | automatic |  | Unknown kind | Any other kind reports unknown object type. |  | `ReportClientMessage` | `d3_WriteSceneNodeTree.c:193` |
| 7 | Model fields | automatic |  | Transform fields | The model case has no break, so the transform fields follow the model fields. |  | `vfs_WriteVec3` `vfs_WriteByte` | `d3_WriteSceneNodeTree.c:146` |
| 8 | Transform fields | automatic |  | Child and sibling | Position and rotation of the node are written. Next come its children and siblings. |  | `vfs_WriteByte` | `d3_WriteSceneNodeTree.c:198` |
| 9 | Kind 0 fields | automatic |  | Child and sibling | The short record of the kind 0 node is written. Next come its children and siblings. |  | `vfs_WriteByte` | `d3_WriteSceneNodeTree.c:198` |
| 10 | Kind 5 to 8 fields | automatic |  | Child and sibling | The light record is written. Next come its children and siblings. |  | `vfs_WriteByte` | `d3_WriteSceneNodeTree.c:198` |
| 11 | Unknown kind | automatic |  | Child and sibling | The record continues without a body. |  | `vfs_WriteByte` | `d3_WriteSceneNodeTree.c:198` |
| 12 | Child and sibling | automatic |  | Event table written | The child subtree and then the remaining siblings are written by recursion (lines 202 and 214), then the event table. |  | `d3_WriteSceneNodeTree` `d3_WriteEventTable` | `d3_WriteSceneNodeTree.c:216` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `write` | d3_WriteSceneNodeTree(stream, node) | One call for one node, including the recursive calls. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `saved` | input | bool | 1 |  | Node flag bit 0x80: the node is written to the file. |
| `kind` | input | int | 4 | 0 = kind 0, 1 = hidden, 2 = kind 2, 3 = camera, 4 = model, 5 = kind 5, 6 = kind 6, 7 = kind 7, 8 = kind 8 | Object kind. A hidden node (type 1) is written with the kind it had before hiding (n->kind). |
| `has_child` | input | bool | 0 |  | A child with flag 0x80 exists. |
| `has_next` | input | bool | 0 |  | A later sibling with flag 0x80 exists (siblings with flag bit 0 are skipped). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_WriteSceneNodeTree` | C source | RELOC | GOLDTL `0x00446540` | [`d3_WriteSceneNodeTree.c`](../../../../src/Develop/Units/d3/d3_WriteSceneNodeTree.c) |
| `wr_object` | C source | RELOC | GOLD `0x0044a2c0` | [`wr_object.c`](../../../../src/Develop/Unassigned/wr_object.c) |

## Notes

- Kinds 5 to 8 are treated as lights elsewhere in the engine (d3_scene_slot_scan.c reads the same seven slot table). The exact names of kinds 0, 2, 5, 6, 7 and 8 are not defined in d3_object.h.
- wr_object (GOLD 0x0044a2c0, RELOC) was compared field by field with the TL writer (both RELOC). Same kinds, same record lengths, same order of vectors, the seven sub records and the child, sibling and event table tail. The differences are bit positions and two constants: GOLD keys the save flag on bit 1 of +0x211 instead of bit 7 of the flags, and the extra vector pair on bit 0 of +0x211 instead of bit 6. In the model record TL writes the bytes (flags bit 5, 1, ...) and an int 0 where GOLD writes (flags bit 7, flags bit 5, ...) and the int at +0x214. In the light record TL writes a constant 1 where GOLD writes flags bit 5, and reads the two ints from data+0x198 and +0x19c where GOLD reads +0x19c and +0x1a0.
- has_child and has_next are shown as variables for the reader. They only decide the two link bytes and the recursion, not the state path.
- GOLDDETL 0x0043dfa0 shares the C text.

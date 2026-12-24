# Building furniture slot visibility

Generated from [`data/engine3d/d3-building-slot-visibility.json`](../../data/engine3d/d3-building-slot-visibility.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [World and building view setup](d3-scene-view-context.md)

Callback run for every node of a building scene. Nodes tagged with an Objekt (item) prototype id are furniture or equipment slots: they are shown when the building owns the matching item or room, hidden otherwise, and made clickable when the player may enter them. Nodes named no_... are placeholders shown only while the item is missing, and pfl_ / vg_ nodes (plants, vegetation) get the texture set of the season.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-building-slot-visibility)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Building furniture slot visibility](../../svg/engine3d/d3-building-slot-visibility.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between nodes" as s0
    state "What is this node?" as s1
    [*] --> s0
    s0 --> s1: visit
    s1 --> s0: [tagged && proto_kind == 2]
    s1 --> s0: [tagged && proto_kind == 1 && owned && may_enter]
    s1 --> s0: [tagged && proto_kind == 1 && owned]
    s1 --> s0: [tagged && proto_kind == 0 && owned]
    s1 --> s0: [tagged]
    s1 --> s0: [name_rule == 1]
    s1 --> s0: [name_rule == 2]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between nodes |  | initial | No node is being judged. The last outcome is in result. |  |
| What is this node? |  | choice | The node tag, the kind of its item prototype and the building's inventory decide whether the player sees the furniture. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between nodes | visit |  | What is this node? | The traversal hands over the next scene node of the building. | `result = 0` |  | `d3_UpdateBuildingSlotVisibility:17` |
| 1 | What is this node? | automatic | `tagged && proto_kind == 2` | Between nodes | Kind 0x1d slots are left exactly as they are. What kind 0x1d stands for is not established here. |  |  | `d3_UpdateBuildingSlotVisibility:30` |
| 2 | What is this node? | automatic | `tagged && proto_kind == 1 && owned && may_enter` | Between nodes | The building has this room or enterable object and the player is allowed in: it is shown and can be clicked to go inside. | `result = 2` | `gm_QueryEntities` `gm_GetEntityUiFlags` `d3_SetSubtreeVisible` | `d3_UpdateBuildingSlotVisibility:150` |
| 3 | What is this node? | automatic | `tagged && proto_kind == 1 && owned` | Between nodes | The room or object exists but cannot be entered from here: it is shown. Its pick mask +0x224 is set to 0 (no click target) unless it is a kind 2 or 6 object inside a building interior, where the mask is left unchanged. | `result = 1` | `gm_QueryEntities` `d3_SetSubtreeVisible` | `d3_UpdateBuildingSlotVisibility:144` |
| 4 | What is this node? | automatic | `tagged && proto_kind == 0 && owned` | Between nodes | The building owns the item, so its model appears in its slot. For raw goods stacked on a parent slot the code picks which stack to show (d3_UpdateBuildingSlotVisibility:42-119). | `result = 1` | `gm_QueryEntities` `d3_SetSubtreeVisible` | `d3_UpdateBuildingSlotVisibility:123` |
| 5 | What is this node? | automatic | `tagged` | Between nodes | The building does not have the item: the slot stays empty. Its slot link +0x204 is cleared. Kind 0x21 slots are left alone, and nodes whose dword +0x218 equals 1 keep their visibility. | `result = 3` | `d3_SetSubtreeVisible` | `d3_UpdateBuildingSlotVisibility:167` |
| 6 | What is this node? | automatic | `name_rule == 1` | Between nodes | A no_ node is the stand-in for a missing item, for example bare floor where a machine could stand. It is shown only while the building lacks that item. | `result = 4` | `gm_FindObjektPrototypeByName` `gm_QueryEntities` `d3_SetSubtreeVisible` | `d3_UpdateBuildingSlotVisibility:202` |
| 7 | What is this node? | automatic | `name_rule == 2` | Between nodes | Plants and vegetation inside the scene take the texture variant of the current season. | `result = 5` | `SelectTextureSet` | `d3_UpdateBuildingSlotVisibility:223` |
| 8 | What is this node? | automatic |  | Between nodes | Any other node is plain scenery and is not touched. |  |  | `d3_UpdateBuildingSlotVisibility:230` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | d3_UpdateBuildingSlotVisibility(node) | d3_UpdateBuildingView traverses the scene with mask 0x1e0. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tagged` | input | bool | 1 |  | Byte +0x4b of the node is 1: the low 24 bits of +0x48 are an Objekt prototype id. |
| `proto_kind` | input | int | 0 | 0 = ordinary item, 1 = room or enterable object (kinds 2, 6, 0x21), 2 = kind 0x1d, 3 = ordinary item, not owned | Kind of that prototype. |
| `owned` | input | bool | 1 |  | gm_QueryEntities found the item or room in the viewed building. An ordinary item missing from the item list is also looked up as a room (filter 6) in the building record +0x5d before it is hidden. |
| `may_enter` | input | bool | 0 |  | The object is of kind 2 or 6, the player is inside a building and gm_GetEntityUiFlags reports mask 0x4000. |
| `name_rule` | input | int | 0 | 0 = none, 1 = no_, 2 = pfl_ or vg_ | Prefix of the node name. |
| `result` | output | int | 0 | 0 = untouched, 1 = shown, 2 = shown and clickable, 3 = hidden, 4 = placeholder shown, 5 = season texture set | Outcome for the node. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateBuildingSlotVisibility` | C source | RELOC | GOLDTL `0x005156a0` | [`d3_UpdateBuildingSlotVisibility.c`](../../../../src/Develop/Units/d3/d3_UpdateBuildingSlotVisibility.c) |

## Notes

- After the slot decision, an item whose flag byte f_13 has bit 0x80 or 0x20 plays the effect script Effekte/upgrade2.esc around its bounding sphere once and the bits are cleared (d3_UpdateBuildingSlotVisibility:171-200). This is the sparkle the player sees on newly bought or upgraded equipment.
- The name rules run for tagged nodes as well, after the slot rules; the simulator shows them only for untagged nodes.
- The no_ rule hides or shows by the inverse of ownership: d3_UpdateBuildingSlotVisibility:205-220 hide the placeholder when the item is found.
- Not modelled: the parent and child stacking rules for raw items in d3_UpdateBuildingSlotVisibility:42-119 (which of several goods stacks is visible, compared through recipe components).
- GOLDDETL twin at 0x00500110. No GOLD address is listed.

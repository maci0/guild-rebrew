# Scene scan for an active light slot

Generated from [`data/engine3d/d3-scene-slot-scan.json`](../../data/engine3d/d3-scene-slot-scan.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

d3_HasAnySceneObjectSlot(n) answers whether any object of kind 5 to 7 in the active scene has a live entry in slot n of its seven slot table. It clears a global found flag, walks the scene with a callback and stops at the first hit. The slot counts as live when it has a size or direction and a positive strength.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-slot-scan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 7 | `d3_ObjectHasActiveSlotFound` |

Reviewed: a second reader compared every transition with the code.

![Scene scan for an active light slot](../../svg/engine3d/d3-scene-slot-scan.svg)

```mermaid
stateDiagram-v2
    state "No scan" as s0
    state "Scanning" as s1
    state "Found" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: scan [n ＜ 7]
    any_state --> s0: scan
    s1 --> s2: visit [(kind == 5 || kind == 6) && shaped && (d_pos ||…]
    s1 --> s2: visit [kind == 7 && shaped && d_pos]
    s1 --> s1: visit
    s1 --> s0: end
    s2 --> s0: end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No scan |  | initial | No scan is running. found holds the last answer. |  |
| Scanning |  | normal | Objects are being visited and none had a live slot so far. |  |
| Found |  | normal | One object has a live slot n. The callback returned 0, which stops the walk. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | scan | `n < 7` | Scanning | The answer is reset and the scene walk starts. | `found = 0` | `d3_VisitSceneObjects` | `d3_HasAnySceneObjectSlot:5` |
| 1 | any state | scan |  | No scan | There are only seven slots, so a higher index is answered with no at once. | `found = 0` |  | `d3_HasAnySceneObjectSlot:8` |
| 2 | Scanning | visit | `(kind == 5 \|\| kind == 6) && shaped && (d_pos \|\| e_pos)` | Found | For kinds 5 and 6 either of the two strength fields makes the slot live. | `found = 1` |  | `d3_CheckObjectHasActiveSlot:11` |
| 3 | Scanning | visit | `kind == 7 && shaped && d_pos` | Found | For kind 7 only the first strength field counts. | `found = 1` |  | `d3_CheckObjectHasActiveSlot:20` |
| 4 | Scanning | visit |  | Scanning | This object has no live slot n, or is of kind 8 or another kind. The walk goes on. |  |  | `d3_CheckObjectHasActiveSlot:28` |
| 5 | Scanning | end |  | No scan | No object had a live slot. The answer is no. |  |  | `d3_HasAnySceneObjectSlot:6` |
| 6 | Found | end |  | No scan | An object has a live slot n, so the answer is yes. |  |  | `d3_HasAnySceneObjectSlot:6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `scan` | d3_HasAnySceneObjectSlot(n) | A caller asks about slot n. |
| `visit` | callback for one object | d3_VisitSceneObjects calls d3_CheckObjectHasActiveSlot for one object (mask 0x1e). |
| `end` | walk finished | The walk has no more objects. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | input | int | 0 | 0..7 | Slot index asked for. |
| `kind` | input | int | 5 | 0..8 | Kind of the visited object. |
| `shaped` | input | bool | 0 |  | Slot field a is above 0, or b or c is not 0. |
| `d_pos` | input | bool | 0 |  | Slot field d is above 0. |
| `e_pos` | input | bool | 0 |  | Slot field e is above 0. |
| `found` | output | bool | 0 |  | d3_ObjectHasActiveSlotFound, the return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_HasAnySceneObjectSlot` | C source | RELOC | GOLDTL `0x004463b0` | [`d3_scene_slot_scan.c`](../../../../src/Develop/Units/d3/d3_scene_slot_scan.c) |
| `d3_CheckObjectHasActiveSlot` | C source | RELOC | GOLDTL `0x004462b0` | [`d3_scene_slot_scan.c`](../../../../src/Develop/Units/d3/d3_scene_slot_scan.c) |

## Notes

- Slot record: 0x38 bytes with floats a to e at +0x18 to +0x28. The table pointer is at object +0x1e8 and the kind at +0x218.
- The slot table at object +0x1e8 is the same data pointer whose seven 0x38 byte sub records d3_WriteSceneNodeTree writes for kinds 5 to 8, so fields a to e are the writer's vector c and the words at +0x24 and +0x28. Their meaning is not named anywhere in the sources read, so shaped and strength still only describe the tests. d3_HasAnySceneObjectSlot (0x004463b0) has no call reference and its address is not stored anywhere in the GOLDTL image, so nothing in GOLDTL asks this question.
- Only GOLDTL has rows for d3_HasAnySceneObjectSlot (0x004463b0) and d3_CheckObjectHasActiveSlot (0x004462b0).

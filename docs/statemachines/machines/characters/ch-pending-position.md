# Pending separation offset

Generated from [`data/characters/ch-pending-position.json`](../../data/characters/ch-pending-position.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character flag word (+0x8c)](ch-character-flags.md)

Flag 0x1 of the character flag word marks a small offset (+0x54, +0x58, +0x5c) that pushes a standing character away from its neighbors. ch_ApplyCharacterSeparation stores it, ch_UpdatePendingPositions applies it to the position and clears the flag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-pending-position)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Pending separation offset](../../svg/characters/ch-pending-position.svg)

```mermaid
stateDiagram-v2
    state "No offset pending" as s0
    state "Offset pending" as s1
    [*] --> s0
    s0 --> s1: separate [neighbors && cell_walkable]
    s1 --> s1: separate [neighbors && cell_walkable]
    s1 --> s0: separate [neighbors]
    s0 --> s0: separate
    s1 --> s1: separate
    s1 --> s0: apply [in_active_scene && !walking]
    s1 --> s0: apply [in_active_scene]
    s1 --> s1: apply
    s0 --> s0: apply
    s1 --> s1: sync [in_active_scene]
    s1 --> s1: sync
    s0 --> s0: sync
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No offset pending | `flag 0x1 clear` | initial | No push is waiting for this character. |  |
| Offset pending | `flag 0x1 set` | normal | A small push away from a neighbor is stored and waits to be applied. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No offset pending | separate | `neighbors && cell_walkable` | Offset pending | A neighbor stands too close and the cell in the push direction is free, so a push is stored. | `applied = 0` | `CompareVector3WithinTolerance` `d3_NormalizeVector` `d3sm_3D2SuperMap` | `0x00402f62` |
| 1 | Offset pending | separate | `neighbors && cell_walkable` | Offset pending | The character is still too close to a neighbor, so the stored push is replaced by a new one. |  |  | `0x00402f62` |
| 2 | Offset pending | separate | `neighbors` | No offset pending | The flag is set and cleared again because the target cell is not walkable. |  |  | `0x00402fcd` |
| 3 | No offset pending | separate |  | No offset pending | Nobody is too close, or the push would lead into a blocked cell, so nothing is stored. |  |  | `0x00402d17` |
| 4 | Offset pending | separate |  | Offset pending | Nobody is too close, or the push would lead into a blocked cell. The older push stays stored. |  |  | `0x00402d17` |
| 5 | Offset pending | apply | `in_active_scene && !walking` | No offset pending | The standing character is moved by the stored push. | `applied = 1` | `ch_SetPosition` | `character_c/ch_UpdatePendingPositions.c:102` |
| 6 | Offset pending | apply | `in_active_scene` | No offset pending | A walking character drops the offset. | `applied = 0` |  | `character_c/ch_UpdatePendingPositions.c:104` |
| 7 | Offset pending | apply |  | Offset pending | The character is not in the visible scene, so the push keeps waiting. |  |  | `character_c/ch_UpdatePendingPositions.c:88` |
| 8 | No offset pending | apply |  | No offset pending | No push is stored, so the character stays where it is. |  |  | `character_c/ch_UpdatePendingPositions.c:88` |
| 9 | Offset pending | sync | `in_active_scene` | Offset pending | The character is drawn a little aside while the push still waits. The offset is written as the node's local offset and is not cleared. |  | `d3_SetObjectPosition` | `ch_UpdateCharacterObjectPositions.c:19` |
| 10 | Offset pending | sync |  | Offset pending | The position copy does not touch the stored push. |  |  | `ch_UpdateCharacterObjectPositions.c:18` |
| 11 | No offset pending | sync |  | No offset pending | The position copy runs with no push stored. |  |  | `ch_UpdateCharacterObjectPositions.c:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `separate` | ch_ApplyCharacterSeparation() | The crowd check looks for characters that stand too close to this one. |
| `apply` | ch_UpdatePendingPositions() | The per frame pass applies stored pushes to the characters of the visible scene. |
| `sync` | ch_UpdateCharacterObjectPositions() | The pass that copies character positions to their game objects runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `neighbors` | input | bool | 1 |  | The character is free to be pushed (flags 0x18 clear, no attached model, head action is not a walk) and at least one visible character stands within the limit. |
| `cell_walkable` | input | bool | 1 |  | The pushed position maps to a grid cell whose type is neither 0 nor 0xd, or the scene has no supermap. |
| `in_active_scene` | input | bool | 1 |  | Character scene equals d3_ActiveScene. |
| `walking` | input | bool | 0 |  | Head action kind is 0x2d. |
| `applied` | output | bool | 0 |  | ch_SetPosition was called with position plus offset. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_ApplyCharacterSeparation` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00402d00` | [`ch_ApplyCharacterSeparation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ApplyCharacterSeparation.c) |
| `ch_UpdatePendingPositions` | C source | RELOC | GOLDTL `0x00403040` | [`ch_UpdatePendingPositions.c`](../../../../src/Develop/DieGildeAddOn/game/character_c/ch_UpdatePendingPositions.c) |
| `ch_UpdateCharacterObjectPositions` | C source | RELOC | GOLDTL `0x00402ff0` | [`ch_UpdateCharacterObjectPositions.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateCharacterObjectPositions.c) |

## Notes

- ch_ApplyCharacterSeparation (GOLDTL 0x00402d00, 744 bytes) is SIZE_MISMATCH. Only its flag writes and the three early exits were checked against the disassembly: flag test 0x18 at 0x00402d17 and 0x00402d8c, set at 0x00402f62, clear at 0x00402fcd. The offset computation was later compared with the disassembly (0x00402e06 to 0x00402f79) and matches the C body.
- Offset per neighbor: direction away from it, length 3 * (limit - 2 * distance) / limit, y = 0. The last neighbor in the list wins.
- ch_UpdatePendingPositions and ch_UpdateCharacterObjectPositions visit all 768 character slots. ch_ApplyCharacterSeparation stops collecting neighbors after 15.
- ch_ApplyCharacterSeparation raises the limit to 100 only when the head task byte +9 is '-', but the same test returns early just before (C lines 38 and 41, native 0x00402d45 and 0x00402d51), so the limit is always 50.
- ch_ApplyCharacterSeparation (0x00402d00) has no call, jump or data reference in GoldTL (byte scan; a computed pointer is not ruled out), so it is probably unused in the shipped game. Without it nothing sets flag 0x1, so ch_UpdatePendingPositions finds no pending offset.

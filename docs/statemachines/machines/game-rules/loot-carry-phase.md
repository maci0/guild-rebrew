# Loot carry phases

Generated from [`data/game-rules/loot-carry-phase.json`](../../data/game-rules/loot-carry-phase.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Fights and movement](map-game-rules-combat.md) / [Tactical combat unit task](combat-unit-task.md)

Sub phases of the carry loot task (state 6) in a tactical battle: walk to the goods item on the ground, pick it up, carry it to the WARENSAVE (goods store) marker of the own side and put it down.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/loot-carry-phase)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 9 | `task + 0x22` |

Reviewed: a second reader compared every transition with the code.

![Loot carry phases](../../svg/game-rules/loot-carry-phase.svg)

```mermaid
stateDiagram-v2
    state "0 Go to the item" as s0
    state "1 Picking up" as s1
    state "2 Carrying to the store" as s2
    state "Delivered" as s3
    [*] --> s0
    s0 --> s0: tick [!cmd_done]
    s0 --> s0: tick [!busy && tile_found]
    s0 --> s1: tick [busy && at_item]
    s0 --> s0: tick
    s1 --> s1: tick [!cmd_done || busy]
    s1 --> s2: tick [tile_found]
    s1 --> s1: tick
    s2 --> s2: tick [!cmd_done || !at_store]
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Go to the item | `0` | initial | The unit walks to the item on the ground. |  |
| 1 Picking up | `1` | normal | The collect action plays; when it ends the unit looks for the goods store of its side. |  |
| 2 Carrying to the store | `2` | normal | The unit carries the item to the store marker. |  |
| Delivered |  | final | The item was put down at the store and the task was reported as finished. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Go to the item | tick | `!cmd_done` | 0 Go to the item | The previous command is still running; wait. |  |  | `0x004d9885` |
| 1 | 0 Go to the item | tick | `!busy && tile_found` | 0 Go to the item | The unit stands idle, so a walk to the item is requested (again, if it was interrupted). |  | `cm_SendCutCommand55` `gm_FindNearestWalkableTile` `cm_RequestChTalkAction` | `0x004d9953` |
| 2 | 0 Go to the item | tick | `busy && at_item` | 1 Picking up | The unit reached the item: the collect action starts (cut command 4) and the phase byte is sent as 1. | `carrying = 1` | `cm_SendCutCommand55` `cm_SendCutCommand51` `gm_StartGroundCollectAction` | `0x004d99bd` |
| 3 | 0 Go to the item | tick |  | 0 Go to the item | The fighter is still walking to the goods on the ground. |  |  | `0x004d9992` |
| 4 | 1 Picking up | tick | `!cmd_done \|\| busy` | 1 Picking up | The pick up animation is still playing. |  |  | `0x004d99ca` |
| 5 | 1 Picking up | tick | `tile_found` | 2 Carrying to the store | The store marker of the unit's own side is looked up (dummy_sp_OFF_WARENSAVE for units of the OFF side, whose +0x16c is cut_CombatDefenderEntity, else dummy_sp_DEF_WARENSAVE), its tile is stored in the task and the walk there starts. |  | `d3_FindSceneObject` `d3sm_3D2SuperMap` `gm_FindNearestWalkableTile` `cm_SendCutCommand51` `cm_RequestChTalkAction` | `0x004d9a7e` |
| 6 | 1 Picking up | tick |  | 1 Picking up | No walkable tile at the store yet; try again next frame. |  |  | `0x004d9a50` |
| 7 | 2 Carrying to the store | tick | `!cmd_done \|\| !at_store` | 2 Carrying to the store | The fighter is still carrying the goods to the store of its side. |  |  | `0x004d9ae0` |
| 8 | 2 Carrying to the store | tick |  | Delivered | At the store the put down animation starts (cut command 5), the carried object is placed in the world and the task is reported as done. | `carrying = 0` | `cm_SendCutCommand55` `gm_StartGroundPickupAnimation` `cm_SendUpdateCutsceneEntitySlot` | `0x004d9b11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | gm_UpdateTaskProgress, case 6 | One battle frame for a unit with a carry task. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_done` | input | bool | 1 |  | The previous command of the unit has finished. |
| `busy` | input | bool | 0 |  | The character has a current action (character +0x128 is not null), for example it is still walking. |
| `at_item` | input | bool | 0 |  | The unit is within 50 units of the item tile stored at task +0x20 and +0x21. |
| `at_store` | input | bool | 0 |  | The unit is within 50 units of the store tile. |
| `tile_found` | input | bool | 1 |  | A walkable tile near the goal was found. |
| `is_defender` | input | bool | 0 |  | The unit's field +0x16c equals cut_CombatDefenderEntity (GoldTL 0x00772e9c). cut_SetupBattleArena gives that value to the units it spawns at dummy_OFFENSE_ENTRY, so these are the units of the OFF side. |
| `carrying` | output | bool | 0 |  | The unit carries the item. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateTaskProgress` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d8d00` | [`gm_UpdateTaskProgress.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateTaskProgress.c) |
| `gm_StartGroundCollectAction` | C source | RELOC | GOLDTL `0x004d8660` | [`gm_StartGroundCollectAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StartGroundCollectAction.c) |
| `gm_StartGroundPickupAnimation` | C source | RELOC | GOLDTL `0x004d8700` | [`gm_StartGroundPickupAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StartGroundPickupAnimation.c) |

## Notes

- Phase changes are sent with cm_SendCutCommand51 (the whole task record with the new phase byte), not written locally.
- gm_StartGroundCollectAction (EXACT or RELOC) queues the character action cut_CollectGroundItem with the pickup animation and writes the home building id of the unit into the item. gm_StartGroundPickupAnimation makes the carried object (unit field +0x1ac) visible at the position of the unit and clears the field. Both are reached through the cut command dispatcher cm_ExDispatchCutsceneAction, codes 4 and 5.
- The marker choice is consistent with the spawn: cut_SetupBattleArena (GoldTL 0x004d1ff0) spawns the units of list +0xc0 at dummy_OFFENSE_ENTRY and sets their +0x16c to 0x00772e9c (cut_CombatDefenderEntity) (0x004d2621..0x004d2635), and the units of list +0x80 at dummy_DEFENSE_ENTRY with 0x00772e98 (cut_CombatAttackerEntity) (0x004d267b..0x004d268f). A unit whose +0x16c is cut_CombatDefenderEntity entered at the OFF side and carries loot to the OFF store. The repository names of the two entity globals read the other way round from the entry markers.
- The native call order of this case and the tolerance of 50.0 were verified in GoldTL (0x004d987c to 0x004d9b11).

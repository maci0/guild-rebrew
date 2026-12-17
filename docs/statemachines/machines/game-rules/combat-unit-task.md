# Tactical combat unit task

Generated from [`data/game-rules/combat-unit-task.json`](../../data/game-rules/combat-unit-task.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Fights and movement](map-game-rules-combat.md)

In a tactical battle (building raid, duel of bands) each side has up to 16 unit task records. gm_UpdateTaskProgress steps every record once per battle frame: it waits for the last command of the unit, then walks, attacks, hides, captures the flag or carries loot according to the task state, and reports the task as finished by sending the record back with state 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/combat-unit-task)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 10 | 48 | `task + 4 (16 records at side context + 0x94, stride 0x2c)` |

Reviewed: a second reader compared every transition with the code.

![Tactical combat unit task](../../svg/game-rules/combat-unit-task.svg)

```mermaid
stateDiagram-v2
    state "0 No task" as s0
    state "Which order?" as s1
    state "1 Move to tile" as s2
    state "2 Attack target" as s3
    state "3 Move and hide" as s4
    state "4 Capture flag" as s5
    state "5 Cancel" as s6
    state "6 Carry loot" as s7
    state "7 Move to tile, second kind" as s8
    state "8 Halt" as s9
    [*] --> s0
    s0 --> s1: order
    s1 --> s2: [order == 1]
    s1 --> s3: [order == 2]
    s1 --> s4: [order == 3]
    s1 --> s5: [order == 4]
    s1 --> s6: [order == 5]
    s1 --> s7: [order == 6]
    s1 --> s8: [order == 7]
    s1 --> s9
    s2 --> s0: tick [unit_lost]
    s2 --> s2: tick [!cmd_done]
    s2 --> s2: tick [!walking && tile_found]
    s2 --> s0: tick [walking && arrived]
    s2 --> s2: tick
    s3 --> s0: tick [unit_lost]
    s3 --> s3: tick [!cmd_done]
    s3 --> s0: tick [target_out]
    s3 --> s0: tick [no_ammo]
    s3 --> s3: tick
    s4 --> s0: tick [unit_lost]
    s4 --> s4: tick [!cmd_done]
    s4 --> s0: tick [arrived]
    s4 --> s4: tick [!walking && tile_found]
    s4 --> s4: tick
    s5 --> s0: tick [unit_lost]
    s5 --> s5: tick [!cmd_done]
    s5 --> s5: tick [(flag_holder == 0 || flag_holder == 2) && !walk…]
    s5 --> s5: tick [(flag_holder == 0 || flag_holder == 2) && walki…]
    s5 --> s0: tick [(flag_holder == 0 || flag_holder == 2) && arriv…]
    s5 --> s5: tick [flag_holder == 1]
    s5 --> s0: tick [flag_holder == 4]
    s5 --> s5: tick
    s6 --> s0: tick [unit_lost]
    s6 --> s0: tick [cmd_done]
    s6 --> s6: tick
    s7 --> s0: tick [unit_lost]
    s7 --> s0: tick [cmd_done && loot_gone]
    s7 --> s0: tick [cmd_done && arrived && walking]
    s7 --> s7: tick
    s8 --> s0: tick [unit_lost]
    s8 --> s8: tick [!cmd_done]
    s8 --> s8: tick [!walking && tile_found]
    s8 --> s0: tick [walking && arrived]
    s8 --> s8: tick
    s9 --> s0: tick [unit_lost]
    s9 --> s9: tick [cmd_done && !walking]
    s9 --> s9: tick
    s9 --> s1: order
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No task | `0` | initial | The record is free or its task is finished. The updater skips it. |  |
| Which order? |  | choice | The order kind becomes the task state. |  |
| 1 Move to tile | `1` | normal | The unit walks to a grid tile and reports when it is within 30 units of it. |  |
| 2 Attack target | `2` | normal | The unit closes in on its target or shooting position and strikes or shoots when in range. A strike rolls a hit chance (weapons with gear field +0x58 = 2 always hit) and a damage value. |  |
| 3 Move and hide | `3` | normal | The unit walks to a tile and is hidden there (cut command 1, QUEUE_HIDE_CHARACTER), for example when it retreats into a building. |  |
| 4 Capture flag | `4` | normal | The unit goes to a conquer flag. A living enemy holder standing at the flag is attacked; a free or abandoned flag is taken (cut command 3, UPDATE_CONQUER_FLAG); a flag held by the own side is left alone. |  |
| 5 Cancel | `5` | normal | All queued actor actions of the unit are cancelled (cut command 7) and the task ends. |  |
| 6 Carry loot | `6` | normal | The unit picks up a goods item from the ground and carries it to the goods store of its side. The child machine has the three phases. | [Loot carry phases](loot-carry-phase.md) |
| 7 Move to tile, second kind | `7` | normal | Same steps as state 1. Why a second move state exists is not established; the order code that picks it was not read. |  |
| 8 Halt | `8` | normal | The action queue of the unit is cancelled once (cut command 6). The task stays in this state until another order replaces it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 No task | order |  | Which order? | A new order arrives for the unit. | `walking = 0` |  | `0x004d8db4` |
| 1 | Which order? | automatic | `order == 1` | 1 Move to tile | The fighter is to walk to a place on the battlefield (order 1). |  |  | `0x004d8e10` |
| 2 | Which order? | automatic | `order == 2` | 2 Attack target | Attack order with a target unit or a target tile. |  |  | `0x004d8ef8` |
| 3 | Which order? | automatic | `order == 3` | 3 Move and hide | The fighter is to retreat out of sight, for example into a building (order 3). |  |  | `0x004d9771` |
| 4 | Which order? | automatic | `order == 4` | 4 Capture flag | The fighter is to take a flag (order 4). |  |  | `0x004d9b1e` |
| 5 | Which order? | automatic | `order == 5` | 5 Cancel | The fighter is to drop everything it was told to do (order 5). |  |  | `0x004d8dbb` |
| 6 | Which order? | automatic | `order == 6` | 6 Carry loot | The fighter is to fetch goods from the ground for its side (order 6). |  |  | `0x004d987c` |
| 7 | Which order? | automatic | `order == 7` | 7 Move to tile, second kind | The fighter is to walk to a place on the battlefield (order 7). How this order differs from order 1 is unknown. |  |  | `0x004d9d85` |
| 8 | Which order? | automatic |  | 8 Halt | The fighter is to stop and stay where it is (order 8). |  |  | `0x004d9e7e` |
| 9 | 1 Move to tile | tick | `unit_lost` | 0 No task | The unit died: the record is released (type -1, state 0) and the update of this side stops for this frame. |  |  | `0x004d8da1` |
| 10 | 1 Move to tile | tick | `!cmd_done` | 1 Move to tile | The last command of the unit is still running; wait. |  |  | `0x004d8e19` |
| 11 | 1 Move to tile | tick | `!walking && tile_found` | 1 Move to tile | First step: the old action queue is cancelled and a walk to the nearest free tile is requested. | `walking = 1` | `gm_FindNearestWalkableTile` `cm_SendCutCommand55` `cm_RequestChTalkAction` | `0x004d8e93` |
| 12 | 1 Move to tile | tick | `walking && arrived` | 0 No task | The unit reached the tile. Its queue is cleared and the task is reported as done. | `reports++` | `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d8eee` |
| 13 | 1 Move to tile | tick |  | 1 Move to tile | Still on the way, or no free tile was found yet. |  |  | `0x004d8ecb` |
| 14 | 2 Attack target | tick | `unit_lost` | 0 No task | The attacker died; the record is released. |  |  | `0x004d8da1` |
| 15 | 2 Attack target | tick | `!cmd_done` | 2 Attack target | The last strike or walk is still running; wait. |  |  | `0x004d8f01` |
| 16 | 2 Attack target | tick | `target_out` | 0 No task | The target is down or out of the fight, so the attack ends. | `reports++` | `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d8fa9` |
| 17 | 2 Attack target | tick | `no_ammo` | 0 No task | A ranged unit has run out of charges and gives up the attack. | `reports++` | `gm_FindEntityActiveItem` `cm_SendUpdateCutsceneEntitySlot` | `0x004d8f77` |
| 18 | 2 Attack target | tick |  | 2 Attack target | The unit moves into range or strikes (cut command 2, START_COMBAT_ATTACK). Once a melee attacker is in range, hit or miss, a target whose own task record is free and whose active item still has charges gets a counter attack order (only when cut_ActivePlayerEntity +4 equals the value at 0x0068b79c, cut_CombatActive in the C). |  | `gm_CalcEntityFlatDistance` `gm_RandomMod` `cut_RandMod` `cm_RequestChTalkAction` `cm_SendCutCommand55` `cut_AssignTargetOrder` `gm_FindOrCreateEntitySlot` `gm_FindEntityActiveItem` `cm_RequestChangeBits` `gm_HasActiveSpecialObject` | `0x004d969f` |
| 19 | 3 Move and hide | tick | `unit_lost` | 0 No task | The unit died; the record is released. |  |  | `0x004d8da1` |
| 20 | 3 Move and hide | tick | `!cmd_done` | 3 Move and hide | The last command is still running; wait. |  |  | `0x004d977a` |
| 21 | 3 Move and hide | tick | `arrived` | 0 No task | The unit is at the hiding place: it is hidden and the task is done. | `reports++` | `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d986b` |
| 22 | 3 Move and hide | tick | `!walking && tile_found` | 3 Move and hide | The walk to the hiding place is requested. | `walking = 1` | `gm_FindNearestWalkableTile` `cm_RequestChTalkAction` | `0x004d981a` |
| 23 | 3 Move and hide | tick |  | 3 Move and hide | The fighter is still on the way to its hiding place and is not hidden yet. |  |  | `0x004d9853` |
| 24 | 4 Capture flag | tick | `unit_lost` | 0 No task | The unit died; the record is released. |  |  | `0x004d8da1` |
| 25 | 4 Capture flag | tick | `!cmd_done` | 4 Capture flag | The last command is still running; wait. |  |  | `0x004d9b27` |
| 26 | 4 Capture flag | tick | `(flag_holder == 0 \|\| flag_holder == 2) && !walking && !arrived && tile_found` | 4 Capture flag | The flag can be taken but is out of reach, so a walk to it is requested. | `walking = 1` | `gm_FindNearestWalkableTile` `cm_SendCutCommand55` `cm_RequestChTalkAction` | `0x004d9c3b` |
| 27 | 4 Capture flag | tick | `(flag_holder == 0 \|\| flag_holder == 2) && walking && standing && !arrived` | 4 Capture flag | The unit stopped short of the flag; the walk will be requested again on the next frame. | `walking = 0` |  | `0x004d9c7b` |
| 28 | 4 Capture flag | tick | `(flag_holder == 0 \|\| flag_holder == 2) && arrived` | 0 No task | No living enemy guards the flag and the unit is next to it: it raises its own flag and the task is done. | `reports++` | `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d9cb2` |
| 29 | 4 Capture flag | tick | `flag_holder == 1` | 4 Capture flag | A living enemy stands at the flag he holds, so the unit fights him, from wherever it is. |  | `gm_EntitiesDifferByOwnerPtr` `cut_ExecuteCombatAttack` | `0x004d9d44` |
| 30 | 4 Capture flag | tick | `flag_holder == 4` | 0 No task | The flag already belongs to the own side although its holder has died: nothing is left to do here. | `reports++` | `cm_SendUpdateCutsceneEntitySlot` | `0x004d9d78` |
| 31 | 4 Capture flag | tick |  | 4 Capture flag | Still on the way, or a living comrade already holds the flag; the unit waits. |  |  | `0x004d9d53` |
| 32 | 5 Cancel | tick | `unit_lost` | 0 No task | The unit died; the record is released. |  |  | `0x004d8da1` |
| 33 | 5 Cancel | tick | `cmd_done` | 0 No task | The actor actions are cancelled and the task is reported as done. | `reports++` | `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d8dee` |
| 34 | 5 Cancel | tick |  | 5 Cancel | The last command is still running; wait. |  |  | `0x004d8dc4` |
| 35 | 6 Carry loot | tick | `unit_lost` | 0 No task | The carrier died; the record is released. |  |  | `0x004d8da1` |
| 36 | 6 Carry loot | tick | `cmd_done && loot_gone` | 0 No task | The loot item is no longer on the ground (someone else took it), so the task is reported as done. | `reports++` | `d3_FindSceneObject` `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d98d8` |
| 37 | 6 Carry loot | tick | `cmd_done && arrived && walking` | 0 No task | The last phase of the child machine finished: the loot is delivered. | `reports++` | `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d9b11` |
| 38 | 6 Carry loot | tick |  | 6 Carry loot | One of the carry phases is in progress. |  |  | `0x004d98ec` |
| 39 | 7 Move to tile, second kind | tick | `unit_lost` | 0 No task | The unit died; the record is released. |  |  | `0x004d8da1` |
| 40 | 7 Move to tile, second kind | tick | `!cmd_done` | 7 Move to tile, second kind | The last command is still running; wait. |  |  | `0x004d9d8e` |
| 41 | 7 Move to tile, second kind | tick | `!walking && tile_found` | 7 Move to tile, second kind | The fighter sets out for its goal. A free tile near the goal was found and the walk is requested. | `walking = 1` | `gm_FindNearestWalkableTile` `cm_SendCutCommand55` `cm_RequestChTalkAction` | `0x004d9e08` |
| 42 | 7 Move to tile, second kind | tick | `walking && arrived` | 0 No task | The unit arrived and the task is done. | `reports++` | `cm_SendCutCommand55` `cm_SendUpdateCutsceneEntitySlot` | `0x004d9e74` |
| 43 | 7 Move to tile, second kind | tick |  | 7 Move to tile, second kind | The fighter is still on the way to its goal. |  |  | `0x004d9e40` |
| 44 | 8 Halt | tick | `unit_lost` | 0 No task | The unit died; the record is released. |  |  | `0x004d8da1` |
| 45 | 8 Halt | tick | `cmd_done && !walking` | 8 Halt | The unit stops what it is doing. The flag at +0xc makes sure this happens only once. | `walking = 1` | `cm_SendCutCommand55` | `0x004d9ead` |
| 46 | 8 Halt | tick |  | 8 Halt | Already halted; nothing more happens. |  |  | `0x004d9e87` |
| 47 | 8 Halt | order |  | Which order? | A new order replaces the halt. | `walking = 0` |  | `0x004d8db4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `order` | Order written | The battle AI or the player gives the unit a task (state 1 to 8 with its parameters). |
| `tick` | gm_UpdateTaskProgress(side) | Called for each side from the tactical combat loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `order` | input | int | 1 | 1 = move, 2 = attack, 3 = move and hide, 4 = capture flag, 5 = cancel, 6 = carry loot, 7 = move (second kind), 8 = halt | Task state written by the order code. |
| `cmd_done` | input | bool | 1 |  | The command id in the timer field (+8) is the idle value or cm_GetCommandStatus reports it finished. Until then the task waits. |
| `unit_lost` | input | bool | 0 |  | The unit record is missing or its alive byte +8 is 0, while combat gear was still found for it. |
| `walking` | internal | bool | 0 |  | Task byte +0xc: a walk order was issued for this task. |
| `tile_found` | input | bool | 1 |  | gm_FindNearestWalkableTile found a free tile near the goal. |
| `arrived` | input | bool | 0 |  | The unit stands within the tolerance of the goal (30 world units for moves, 50 for hide and loot, 49.5 for the flag). |
| `target_out` | input | bool | 0 |  | Attack target is dead, flagged as out of the fight (character +0x218 == 1), or the attacker itself is dead. |
| `no_ammo` | input | bool | 0 |  | Ranged gear (gear field +0x58 is 1 or 2) and the active item of the unit has no charges left. |
| `flag_holder` | input | int | 0 | 0 = nobody, 1 = living enemy within 49.5 units, 2 = enemy dead or farther away, 3 = living unit of the own side, 4 = dead unit of the own side | Who holds the conquer flag (flag object +0x204), with his distance to it. |
| `standing` | input | bool | 0 |  | The character of the unit has no current action (character +0x128 is null), so it is not walking. |
| `loot_gone` | input | bool | 0 |  | The named loot object no longer exists in the scene. |
| `reports` | output | int | 0 |  | Number of "task finished" updates sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateTaskProgress` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d8d00` | [`gm_UpdateTaskProgress.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateTaskProgress.c) |
| `gm_StartGroundCollectAction` | C source | RELOC | GOLDTL `0x004d8660` | [`gm_StartGroundCollectAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StartGroundCollectAction.c) |
| `gm_StartGroundPickupAnimation` | C source | RELOC | GOLDTL `0x004d8700` | [`gm_StartGroundPickupAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StartGroundPickupAnimation.c) |

## Sub-machines

- [Combat hit resolution](duel-hit-resolution.md): gm_ResolveDuelHit runs when an attack animation reaches its hit frame. It decides whether the blow lands (weapon range and the damage value rolled by the task), plays hit or miss sounds by weapon type, applies the damage timer and lets the target flinch, parry, dodge or go down.
- [Loot carry phases](loot-carry-phase.md): Sub phases of the carry loot task (state 6) in a tactical battle: walk to the goods item on the ground, pick it up, carry it to the WARENSAVE (goods store) marker of the own side and put it down.

## Notes

- gm_UpdateTaskProgress is SIZE_MISMATCH in GoldTL (0x004d8d00, 4600 bytes) and GOLDDETL. Verified against the GoldTL native code: the record loop, the dead unit release, the jump table at 0x004d9ef8 (case 1 0x4d8e10, 2 0x4d8ef8, 3 0x4d9771, 4 0x4d9b1e, 5 0x4d8dbb, 6 0x4d987c, 7 0x4d9d85, 8 0x4d9e7e), the command wait at the head of every case, and the bodies of all eight cases with their tolerances, hit roll, damage roll and the 1.25 bonus for special object 0x2b9.
- Completion is not a local write: the unit id and state 0 are sent with cm_SendUpdateCutsceneEntitySlot and the record changes when that command is applied. The command id is kept in the timer field so the next tick waits for it.
- The record of state 5 holds an entity id and is resolved with gm_LookupEntityRecordById; all other states use the 32 slot battle table.
- cm_SendCutCommand55 codes are named in cutscene_action_ids.h: 1 QUEUE_HIDE_CHARACTER, 2 START_COMBAT_ATTACK, 3 UPDATE_CONQUER_FLAG, 4 START_GROUND_COLLECT_ACTION, 5 START_GROUND_PICKUP_ANIMATION, 6 CANCEL_ENTITY_ACTION_QUEUE, 7 CANCEL_ACTOR_ACTIONS.
- A flag object that is missing from the scene is not handled in state 4: native and C both go on to read it. The machine has no transition for that case.
- Quirk in native and C: the first distance test of state 3 reads the goal vector before d3_GridPointToWorld has filled it (0x004d97b3).
- In state 6 a missing loot object makes the code send the finish command and still run the phase code of that frame.
- If cut_CombatCancelledEntity is set the whole update returns before touching any record.
- The order event is modelled from the idle and halt states. Orders can overwrite any state; the writers are outside this file set.

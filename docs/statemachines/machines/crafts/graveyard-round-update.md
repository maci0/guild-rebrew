# Graveyard (Friedhof) plot upkeep pass

Generated from [`data/crafts/graveyard-round-update.json`](../../data/crafts/graveyard-round-update.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md)

gv_UpdateGraveyardPlots runs for a graveyard building from gm_UpdateOwnerBuildings. It visits every valid grave plot, lets its condition decay, settles rent that is due, then tops up the graveyard's occupants and tells a human owner about renewed and neglected plots.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/graveyard-round-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Graveyard (Friedhof) plot upkeep pass](../../svg/crafts/graveyard-round-update.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Visiting plots" as s1
    state "Check occupants" as s2
    state "Tell the owner" as s3
    state "Pass finished" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [plots ＞ 0]
    any_state --> s2: update
    s1 --> s1: next-plot [plots ＞ 1]
    s1 --> s2: next-plot
    s2 --> s3: [occupied ＜ 4]
    s2 --> s3
    s3 --> s4: [owner_human && renewed ＞ 0 && neglect_hits != 0]
    s3 --> s4: [owner_human && renewed ＞ 0]
    s3 --> s4: [owner_human && neglect_hits != 0]
    s3 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The graveyard is not being updated. |  |
| Visiting plots |  | normal | Each valid grave plot is handled once. Commands are sent in batches of 0x40 (see graveyard-command-batch). | [Grave plot upkeep decision](graveyard-plot-round-update.md) |
| Check occupants |  | choice | After the plots the graveyard's occupant count is compared with 4. |  |
| Tell the owner |  | choice | A human graveyard owner gets a summary of this pass. |  |
| Pass finished |  | normal | All plots were handled for this update. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `plots > 0` | Visiting plots | The graveyard has at least one valid plot, so the plot loop starts. | `spawned = 0`<br>`told_renewals = 0`<br>`told_neglect = 0` | `FindSlotEntryFiltered` | `0x004f3f59` |
| 1 | any state | update |  | Check occupants | The graveyard has no valid plot. The pass goes straight to the occupant check. | `spawned = 0`<br>`told_renewals = 0`<br>`told_neglect = 0` |  | `0x004f3f65` |
| 2 | Visiting plots | next-plot | `plots > 1` | Visiting plots | The next plot is fetched and handled. | `plots--` | `FindSlotEntryFiltered` | `0x004f432c` |
| 3 | Visiting plots | next-plot |  | Check occupants | All graves have been looked after. Now the graveyard checks whether enough graves are occupied. | `plots = 0` |  | `0x004f4338` |
| 4 | Check occupants | automatic | `occupied < 4` | Tell the owner | Fewer than 4 occupied places: a command asks for 1 or 2 new entities for the graveyard. The SERVER build executes it with gv_SpawnEntities, the clients with gm_AssignBuildingResidents; what kind of entity appears was not established. | `spawned = 1` | `gm_RandomMod` `gv_SendSpawnEntities` | `0x004f4360` |
| 5 | Check occupants | automatic |  | Tell the owner | The graveyard has enough occupants. Nothing is spawned. |  |  | `0x004f434f` |
| 6 | Tell the owner | automatic | `owner_human && renewed > 0 && neglect_hits != 0` | Pass finished | The human owner is told how many plot rents were renewed and the total paid, and gets the neglect message (text id 0x4154) because badly kept plots cost standing. | `told_renewals = 1`<br>`told_neglect = 1` | `he_NotifyContractBatch` `he_NotifyContractDefault` | `0x004f4399` |
| 7 | Tell the owner | automatic | `owner_human && renewed > 0` | Pass finished | The human owner is told how many plot rents were renewed and the total paid. | `told_renewals = 1` | `he_NotifyContractBatch` | `0x004f4387` |
| 8 | Tell the owner | automatic | `owner_human && neglect_hits != 0` | Pass finished | The human owner gets the neglect message (text id 0x4154). | `told_neglect = 1` | `he_NotifyContractDefault` | `0x004f4399` |
| 9 | Tell the owner | automatic |  | Pass finished | The graveyard belongs to the city or to a computer player, or nothing happened. No message is posted. |  |  | `0x004f43a1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | gv_UpdateGraveyardPlots(graveyard) | The owner building update reaches a graveyard. |
| `next-plot` | FindSlotEntryFiltered(...) | The plot loop moves to the next valid plot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `plots` | input | int | 3 | 0..200 | Number of valid plot entries still to visit. |
| `occupied` | input | int | 4 | 0..16 | cm_CountOccupiedBuildingStats(graveyard). |
| `owner_human` | input | bool | 1 |  | The graveyard has an owner other than the city and that owner's kind byte +0x02 is 6 or 7 (the local or another human player). |
| `renewed` | input | int | 0 | 0.. | Plots whose rent was paid by their holder in this pass (count). |
| `neglect_hits` | input | int | 0 | 0.. | Plots in poor condition that cost the owner standing in this pass (hits). |
| `spawned` | output | bool | 0 |  | A new occupant was ordered for the graveyard in this round. |
| `told_renewals` | output | bool | 0 |  | The human owner got a message about plots whose tenancy was renewed. |
| `told_neglect` | output | bool | 0 |  | The human owner got a message about neglected plots. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gv_UpdateGraveyardPlots` | native disassembly | NEAR_MATCHING | GOLDTL `0x004f3ef0` | [`gv_UpdateGraveyardPlots.c`](../../../../src/Develop/DieGildeAddOn/game/gv_UpdateGraveyardPlots.c) |
| `gv_SendSpawnEntities` | C source | RELOC | GOLDTL `0x004f2e80` | [`gv_SendSpawnEntities.c`](../../../../src/Develop/DieGildeAddOn/game/gv_SendSpawnEntities.c) |
| `he_NotifyContractDefault` | C source | RELOC | GOLDTL `0x005b2c60` | [`he_NotifyContractDefault.c`](../../../../src/Develop/DieGildeAddOn/game/he_NotifyContractDefault.c) |

## Sub-machines

- [Grave plot tenancy and condition](graveyard-plot-lifecycle.md): A grave plot entry of a graveyard (Friedhof, building category 0x1d) has a holder id (+4, -1 for none), a paid-until time (+0xa) and a condition byte (+0xc, 0 to 255). The three slot command handlers in friedhof_logic.c change them: set holder, extend time and update condition.
- [Grave plot upkeep decision](graveyard-plot-round-update.md): The per plot part of gv_UpdateGraveyardPlots. A plot without a living holder is released unless bodies lie in it. A held plot decays, may cost the graveyard owner standing when it is in poor condition, and when its rent runs out today the holder renews it, is asked to renew it, or loses it.
- [Graveyard upkeep command throttle](graveyard-command-batch.md): The upkeep pass counts the commands it sends. Before handling a plot with 0x40 or more commands outstanding it waits until the last sent command has been executed, pumping the command queue itself, and then starts counting again.

## Notes

- gv_UpdateGraveyardPlots is NEAR_MATCHING, so the flow was read from GOLDTL 0x004f3ef0. Every branch and call of the native code has a counterpart in the C body. GOLD 0x004f1de0 and GOLDDETL 0x004dffb0 were disassembled and compared with it: all three are 390 instructions with the same opcodes and operands apart from addresses. GOLDDETL calls the same functions; GOLD calls its own copies under other names (gv_FindSlotEntryFiltered for FindSlotEntryFiltered, gv_GetEntryIndexByKind for gm_GetEntitySlotIndex) at the same places.
- Entity state is the person kind byte +0x02: 6 is the local human player and 7 another human player (see entity-kind-lifecycle).

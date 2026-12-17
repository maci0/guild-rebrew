# Tavern visit simulation (HE_SIM_WIRTSHAUS)

Generated from [`data/actions/action-sim-wirtshaus.json`](../../data/actions/action-sim-wirtshaus.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Standing action kind 0x68 (HE_SIM_WIRTSHAUS) lets the town's people visit the taverns (Wirtshaus, building kind 0x16). Each run handles the next 0x180 of the 768 entity slots: a person matched to a tavern who can afford it buys food (object 0x179) or drink (0x17a) there, money moves to the owner and the action raises the tavern's income (+0x65), sales (+0x6b) and visit (+0x69) counters. Between batches the action waits 15 minutes; after the last slot it starts again from slot 0 on the next day.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-sim-wirtshaus)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 | `((HE_ACTION_RECORD*) action)->f_ac (next entity slot)` |

Reviewed: a second reader compared every transition with the code.

![Tavern visit simulation (HE_SIM_WIRTSHAUS)](../../svg/actions/action-sim-wirtshaus.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "Waiting for next batch" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s1: init
    s1 --> s2: step [action_state == -2]
    s1 --> s1: step [action_state != 0]
    s1 --> s1: step [cursor + 0x180 ＜ 0x300]
    s1 --> s1: step
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The record exists but has not been initialized. |  |
| Waiting for next batch |  | normal | The action is due again at its stored time and will continue at the cursor. |  |
| Freed |  | final | The record was released because the entity's actions were cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | init |  | Waiting for next batch | The action is stamped with the current game time, its due fields +0x56 and +0x58 are set to 0x16 and 0x1e, and the cursor and +0xb0 start at 0. | `cursor = 0` |  | `he_InitSimulateWirtshaus.c:9` |
| 1 | Waiting for next batch | step | `action_state == -2` | Freed | The action was cancelled by clearing the entity's actions; the record is released. |  | `he_FreeAction` | `0x0055551f` |
| 2 | Waiting for next batch | step | `action_state != 0` | Waiting for next batch | The action is in some other state; it only collects the taverns and returns without visits or rescheduling. |  | `gm_StartFilteredEntitySearch` `gm_QueryEntities` | `0x005555ec` |
| 3 | Waiting for next batch | step | `cursor + 0x180 < 0x300` | Waiting for next batch | The next 0x180 people may visit their tavern, and the action is due again in 15 minutes. | `cursor = cursor + 0x180`<br>`day_wrap = 0` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gm_FindMatchingSimEntry` `gm_GetSeasonPrice` `gm_AccumulateTyped2` `cm_SendSellObjekt` `cm_RequestTransferCurrencyNoKill` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_AddTime` | `0x005559e5` |
| 4 | Waiting for next batch | step |  | Waiting for next batch | The last batch reached slot 0x300. The cursor and +0xb0 are cleared, the date word at +0x52 is advanced by one and +0x56 and +0x58 are set to 0x16 and 0x1e again, so the town visits the taverns once per day. | `cursor = 0`<br>`day_wrap = 1` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gm_FindMatchingSimEntry` `gm_GetSeasonPrice` `gm_AccumulateTyped2` `cm_SendSellObjekt` `cm_RequestTransferCurrencyNoKill` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` | `0x005559f3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | he_InitSimulateWirtshaus() | The standing action is created at the start of a player turn (player-turn-begin) when none exists. |
| `step` | gm_SimulateWirtshaus() | The action queue runs the action because its due time has come. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action_state` | input | int | 0 | 0 = running, -2 = entity actions cleared, free the record | Action record +0x70. -2 frees the record; any other nonzero value makes the run return without work. |
| `cursor` | internal | int | 0 | 0..768 | Action +0xac: first entity slot of the next batch. |
| `day_wrap` | output | bool | 0 |  | The last batch finished the slot table and the action was rescheduled for the next day. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_InitSimulateWirtshaus` | C source | RELOC | GOLDTL `0x00555440` | [`he_InitSimulateWirtshaus.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitSimulateWirtshaus.c) |
| `gm_SimulateWirtshaus` | native disassembly | NEAR_MATCHING | GOLDTL `0x00555510` | [`gm_SimulateWirtshaus.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SimulateWirtshaus.c) |

## Notes

- Per person (native 0x0055562f..0x005559c7): prices are the season prices of 0x179 and 0x17a times 1.5, wealth w comes from gm_AccumulateTyped2, and a number q of 3 to 6 is rolled. If w is above 0.65 times the dearer price and the tavern stocks both goods, a coin flip picks food or drink. Otherwise food is bought if w is above the food price and food is stocked, else drink if w is above the drink price and drink is stocked, else, when w is above the drink price but drink is not stocked, only the counter +0x69 rises by q if w is also above the food price. A purchase sells one unit (cm_SendSellObjekt amount 1); the tavern's +0x65 rises by the unit price and +0x6b and +0x69 rise by q.
- Each sale makes two cm_RequestTransferCurrencyNoKill(destination, source, town, amount) calls: the person pays 0.65 times the price to destination -1, and the tavern owner receives the full price from source -1, so the owner's income does not come out of the person's money. The counters +0x65, +0x6b and +0x69 are cleared daily by gm_RolloverBuilding0x16Stats.
- The meaning of the due fields +0x52, +0x56 and +0x58 as date, hour 22 and minute 30 follows the pos14 game time layout and is not verified.

# Produktion (workshop production) action

Generated from [`data/actions/action-produktion.json`](../../data/actions/action-produktion.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 4, Produktion: one record per production order of a Betrieb (workshop). State 1 does the work: every game minute it lowers the progress value at +0xb4 by the workforce output and sends a ProdObjekt command for each finished unit. When the worker counts at +0x14 and +0x18 both drop to 0 the action moves to state 2 and, if still without workers on the next call, releases the workers' slots and frees itself. Kind 0x04 is HE_PRODUKTION (production) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-produktion)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 20 | `((HE_ACTION_RECORD*) e)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Produktion (workshop production) action](../../svg/actions/action-produktion.svg)

```mermaid
stateDiagram-v2
    state "0 Start" as s0
    state "1 Producing" as s1
    state "2 No workers" as s2
    state "-1 Abort" as s3
    state "-2 Cancelled" as s4
    state "Freed" as s5
    [*] --> s0
    s0 --> s5: tick [!house_valid]
    s1 --> s5: tick [!house_valid]
    s2 --> s5: tick [!house_valid]
    s3 --> s5: tick [!house_valid]
    s4 --> s5: tick [!house_valid]
    s0 --> s1: tick
    s1 --> s2: tick [!has_workers]
    s1 --> s1: tick [has_workers && cmd_pending]
    s1 --> s3: tick [has_workers && !cmd_pending && !building_found]
    s1 --> s5: tick [has_workers && !cmd_pending && building_found &…]
    s1 --> s1: tick [has_workers && !cmd_pending && building_found &…]
    s2 --> s1: tick [has_workers]
    s2 --> s3: tick [!has_workers && !building_found]
    s2 --> s5: tick [!has_workers && building_found]
    s3 --> s5: tick
    s4 --> s5: tick
    s0 --> s4: cancel
    s1 --> s4: cancel
    s2 --> s4: cancel
    s3 --> s4: cancel
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Start | `0` | initial | A workshop has received a production order and has not begun work. he_AllocProduktion set progress (+0xb4, +0xb8) to the recipe's work value, +0xc4 = -1, +0xc8 = 0, efficiency +0xd4 = 1.0 and the due time to start + 1 second. |  |
| 1 Producing | `1` | normal | The work cycle and its stall handling are in the child machine. | [Produktion work cycle and stall flag](action-produktion-work-cycle.md) |
| 2 No workers | `2` | normal | The workshop has no workers on this order. The action waits one call to see whether workers return before it ends. |  |
| -1 Abort | `-1` | normal | The workshop building no longer exists. The next call releases the workers and ends the order. |  |
| -2 Cancelled | `-2` | normal | The order was cancelled from outside because its owner is no longer valid. The next call releases the workers and ends the order. |  |
| Freed |  | final | The production order is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Start | tick | `!house_valid` | Freed | House index 0xffff: formats the debug text "he_RunProduktion(): geb:%G" if the building exists and frees the record. |  | `gm_SearchTable67` `he_FreeAction` | `0x005718c0` |
| 1 | 1 Producing | tick | `!house_valid` | Freed | House index 0xffff: formats the debug text "he_RunProduktion(): geb:%G" if the building exists and frees the record. |  | `gm_SearchTable67` `he_FreeAction` | `0x005718c0` |
| 2 | 2 No workers | tick | `!house_valid` | Freed | House index 0xffff: formats the debug text "he_RunProduktion(): geb:%G" if the building exists and frees the record. |  | `gm_SearchTable67` `he_FreeAction` | `0x005718c0` |
| 3 | -1 Abort | tick | `!house_valid` | Freed | House index 0xffff: formats the debug text "he_RunProduktion(): geb:%G" if the building exists and frees the record. |  | `gm_SearchTable67` `he_FreeAction` | `0x005718c0` |
| 4 | -2 Cancelled | tick | `!house_valid` | Freed | House index 0xffff: formats the debug text "he_RunProduktion(): geb:%G" if the building exists and frees the record. |  | `gm_SearchTable67` `he_FreeAction` | `0x005718c0` |
| 5 | 0 Start | tick |  | 1 Producing | The first call only starts the order; production begins on the next call. |  |  | `0x005718f9` |
| 6 | 1 Producing | tick | `!has_workers` | 2 No workers | Both worker counts are 0 or less. |  |  | `0x005718f9` |
| 7 | 1 Producing | tick | `has_workers && cmd_pending` | 1 Producing | A ProdObjekt or SellObjekt command is still in flight. |  | `cm_GetCommandStatus` | `0x00571922` |
| 8 | 1 Producing | tick | `has_workers && !cmd_pending && !building_found` | -1 Abort | Building gone (also written at 0x571948 on the command result path). |  | `gm_ResolveEntityById` | `0x00571d56` |
| 9 | 1 Producing | tick | `has_workers && !cmd_pending && building_found && !store_valid` | Freed | The workshop has no usable store for its goods, so the order ends at once. The store object is missing or of the wrong type; the record is freed directly. |  | `gm_ResolveEntityById` `he_FreeAction` | `0x0057207a` |
| 10 | 1 Producing | tick | `has_workers && !cmd_pending && building_found && store_valid` | 1 Producing | One pass of the work cycle (child machine). |  | `gm_CalcElapsedWorkMinutes` `cm_SendProdObjekt` `cm_SendSellObjekt` `gm_AddTime` | `0x0057260d` |
| 11 | 2 No workers | tick | `has_workers` | 1 Producing | Workers have returned to the order, so production continues. |  |  | `0x005726c1` |
| 12 | 2 No workers | tick | `!has_workers && !building_found` | -1 Abort | The workshop building vanished while the order was idle, so the order is aborted. |  |  | `0x00572655` |
| 13 | 2 No workers | tick | `!has_workers && building_found` | Freed | Rebinds every entity whose assigned action (+0x17c) is this record to the building with no action, updates the building smoke and frees the record. |  | `he_AssignActionSlot` `cm_RequestUpdateBuildingSmoke` `he_FreeAction` | `0x005726ad` |
| 14 | -1 Abort | tick |  | Freed | Updates the building smoke if the building exists, unbinds every entity assigned to this record, frees it. |  | `gm_ResolveEntityById` `cm_RequestUpdateBuildingSmoke` `he_AssignActionSlot` `he_FreeAction` | `0x0057272e` |
| 15 | -2 Cancelled | tick |  | Freed | Same cleanup as -1 (shared jump table target 0x5726d2). |  | `cm_RequestUpdateBuildingSmoke` `he_AssignActionSlot` `he_FreeAction` | `0x0057272e` |
| 16 | 0 Start | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 17 | 1 Producing | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 18 | 2 No workers | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 19 | -1 Abort | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunProduktion(e) | One call from the action dispatcher. |
| `cancel` | action_state = -2 (owner invalid) | he_CancelInvalidBuildingAction writes -2 when the action's house entity no longer matches its owner id or has type 0xf. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `house_valid` | input | bool | 1 |  | The house index at +0x08 is not 0xffff. Checked before the switch on every call. |
| `has_workers` | input | bool | 1 |  | f_14 (+0x14) > 0 or f_18 (+0x18) > 0. The output formula weighs them as f_14 * 1.3 + f_18; gm_CountBuildingWorkers refreshes them. |
| `cmd_pending` | input | bool | 0 |  | State 1: +0xc4 is not -1 and cm_GetCommandStatus(+0xc4) == 0. |
| `building_found` | input | bool | 1 |  | gm_ResolveEntityById finds the workshop building +0xbc. |
| `store_valid` | input | bool | 1 |  | State 1: gm_ResolveEntityById finds the store object +0xc0 and its type is 0x2a or 0x116. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunProduktion` | native disassembly | RELOC | GOLDTL `0x00571870` | [`he_RunProduktion.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunProduktion.c) |
| `he_AllocProduktion` | C source | RELOC | GOLDTL `0x00571720` | [`he_AllocProduktion.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocProduktion.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Produktion hourly efficiency refresh counter](action-produktion-efficiency-refresh.md): A byte counter at +0xd0 of the Produktion record adds up worked minutes. When it has reached 60 at the start of a state 1 pass, the action recomputes the average worker efficiency (+0xd4) and the favor bonus (+0xcc), recounts the workers and resets the counter. Kind 0x04 is HE_PRODUKTION (production) in he_ActionNames.
- [Produktion work cycle and stall flag](action-produktion-work-cycle.md): Details state 1 of the Produktion action. The stall flag at +0xc8 says whether production is blocked by the store (no room for the product or missing ingredients); +0xc4 holds the id of the last ProdObjekt or SellObjekt command. While working, each due call advances the progress per game minute and may send a command. While stalled, the action retries every 5 minutes and tells a human owner once. Kind 0x04 is HE_PRODUKTION (production) in he_ActionNames.

## Notes

- he_RunProduktion was NEAR_MATCHING at the time in all three client editions (3816 bytes), so states, state writes and guards were confirmed in the GOLDTL native code: dispatch at 0x5718d3 (action_state + 2, jump table at 0x572744 with 5 entries for -2..2). The C body in he_RunProduktion.c agrees with the control flow that was checked.
- The floating point output formula was read instruction by instruction (0x571d9f-0x571e44, 0x572024-0x57206c, 0x5722e6-0x57234e) and agrees with he_RunProduktion.c:235-244, 304-309 and 393-402: factor = tech effect 1 * 0.01 + 1.0, + house +0x81 * (1/1008) for a player house, * 0.5 with special object 0x178 while building flag 0x20 is set, + 0.1f with building flag +0x5b bit 0x10, then (factor + +0xcc + (work intensity - 2) * 0.1) * +0xd4; progress -= minutes * (+0x14 * 1.3f + +0x18) * factor, and each crossing of 0 adds the recipe value at +0x22 (read as unsigned).
- he_AllocProduktion is the creation handler for kind 4 (he_RegisterCoreActionHandlers.c:61).
- Kind 4 is not on he_CancelInvalidBuildingAction's health list, so only an owner mismatch or house type 0xf cancels it.
- The header comment in he_RunProduktion.c says the original event type and its allocation remain unresolved.

# Produktion work cycle and stall flag

Generated from [`data/actions/action-produktion-work-cycle.json`](../../data/actions/action-produktion-work-cycle.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Produktion (workshop production) action](action-produktion.md)

Details state 1 of the Produktion action. The stall flag at +0xc8 says whether production is blocked by the store (no room for the product or missing ingredients); +0xc4 holds the id of the last ProdObjekt or SellObjekt command. While working, each due call advances the progress per game minute and may send a command. While stalled, the action retries every 5 minutes and tells a human owner once. Kind 0x04 is HE_PRODUKTION (production) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-produktion-work-cycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 12 | `((HE_ACTION_RECORD*) e)->f_c8.s32 (stall flag), with f_c4.s32 (command id)` |

Reviewed: a second reader compared every transition with the code.

![Produktion work cycle and stall flag](../../svg/actions/action-produktion-work-cycle.svg)

```mermaid
stateDiagram-v2
    state "Working (+0xc8 = 0)" as s0
    state "Stalled (+0xc8 = 1)" as s1
    [*] --> s0
    s0 --> s0: tick [cmd_id_set && cmd_status == 0]
    s0 --> s0: tick [cmd_id_set && cmd_status == 2 && (!household_fo…]
    s0 --> s1: tick [cmd_id_set && cmd_status == 2 && (store_problem…]
    s0 --> s0: tick [cmd_id_set && cmd_status == 2 && !fail_reason_8]
    s0 --> s1: tick [cmd_id_set && cmd_status == 2 && fail_reason_8]
    s0 --> s1: tick [store_problem != 0]
    s0 --> s0: tick [!due]
    s0 --> s0: tick [due && unit_done]
    s0 --> s0: tick [due && !unit_done && !cmd_id_set && !product_en…]
    s0 --> s0: tick [due && !unit_done && (cmd_id_set || product_ent…]
    s1 --> s1: tick [store_problem != 0]
    s1 --> s0: tick [store_problem == 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Working (+0xc8 = 0) | `0` | initial | The workshop is producing: work minutes reduce the remaining effort and finished goods are booked into the store. |  |
| Stalled (+0xc8 = 1) | `1` | normal | Entered with +0xc4 = -1 and the due time moved 5 minutes ahead. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Working (+0xc8 = 0) | tick | `cmd_id_set && cmd_status == 0` | Working (+0xc8 = 0) | Command still pending: nothing else happens. |  |  | `0x00571922` |
| 1 | Working (+0xc8 = 0) | tick | `cmd_id_set && cmd_status == 2 && (!household_found \|\| owner_flag)` | Working (+0xc8 = 0) | The goods could not be booked and there is no one to tell, so the workshop tries again shortly. The command failed: +0xc4 = -1, due time + 5 minutes. | `cmd_id_set = 0` | `gm_FindBuildingOwner` `gm_AddTime` | `0x00571d0f` |
| 2 | Working (+0xc8 = 0) | tick | `cmd_id_set && cmd_status == 2 && (store_problem == 1 \|\| store_problem == 2)` | Stalled (+0xc8 = 1) | The store has no room for the goods, so production stops and a human owner is told. The command failed: message box 0x5f1 for a player house (0x60d is unreachable here because an owner with the flag already took the retry branch), building smoke update when the building has a smoke script, +0xc8 = 1, +0xc4 = -1, due time + 5 minutes. | `cmd_id_set = 0`<br>`message_id = owner_is_player ? (store_problem == 1 ? 0x1bb3 : 0x1bb4) : message_id` | `gm_eval_SlotVoll` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestUpdateBuildingSmoke` `gm_AddTime` | `0x00571d05` |
| 3 | Working (+0xc8 = 0) | tick | `cmd_id_set && cmd_status == 2 && !fail_reason_8` | Working (+0xc8 = 0) | The goods could not be booked, but neither a full store nor missing raw material is the reason, so the workshop tries again without a message. +0xc4 = -1, due time + 5 minutes. | `cmd_id_set = 0` |  | `0x00571b49` |
| 4 | Working (+0xc8 = 0) | tick | `cmd_id_set && cmd_status == 2 && fail_reason_8` | Stalled (+0xc8 = 1) | Command failed with reason 8: raw material shortage message 0x1bb2, then as above. | `cmd_id_set = 0`<br>`message_id = owner_is_player ? 0x1bb2 : message_id` | `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestUpdateBuildingSmoke` `gm_AddTime` | `0x00571b6c` |
| 5 | Working (+0xc8 = 0) | tick | `store_problem != 0` | Stalled (+0xc8 = 1) | The workshop cannot work because the store is full or raw material is missing, so production stops. A human owner gets a message box. The smoke is updated if the building has a smoke script, +0xc8 = 1, +0xc4 = -1, due time + 5 minutes, last work time (+0x60) = due time. | `cmd_id_set = 0`<br>`message_id = owner_is_player ? (store_problem == 1 ? 0x1bb3 : store_problem == 2 ? 0x1bb4 : 0x1bb2) : message_id` | `gm_QueryEntities` `gm_eval_SlotVoll` `gm_GetMsgField` `gm_FindBuildingPrimarySlot` `he_MessageBoxQuickjump` `cm_RequestUpdateBuildingSmoke` `gm_AddTime` | `0x0057253e` |
| 6 | Working (+0xc8 = 0) | tick | `!due` | Working (+0xc8 = 0) | The next minute of work has not come yet, so nothing is produced. The due time is not reached. |  |  | `0x005722b3` |
| 7 | Working (+0xc8 = 0) | tick | `due && unit_done` | Working (+0xc8 = 0) | Per elapsed work minute: progress -= minutes * (f_14 * 1.3 + f_18) * output factor. Finished units are sent with cm_SendProdObjekt(store, product, count); the command id goes to +0xc4. Last work time = due time, due time + 1 minute, repeated until the due time is ahead of the game time. | `cmd_id_set = 1`<br>`units_sent++` | `gm_CalcElapsedWorkMinutes` `cm_SendProdObjekt` `gm_AddTime` `gm_CompareGameTime` | `0x0057236a` |
| 8 | Working (+0xc8 = 0) | tick | `due && !unit_done && !cmd_id_set && !product_entry_exists` | Working (+0xc8 = 0) | No unit finished and the store has no product entry yet: cm_SendSellObjekt(store, -1, product, 0, town, 0) and the command id goes to +0xc4. | `cmd_id_set = 1` | `gm_QueryEntities` `cm_SendSellObjekt` `gm_AddTime` | `0x005725c7` |
| 9 | Working (+0xc8 = 0) | tick | `due && !unit_done && (cmd_id_set \|\| product_entry_exists)` | Working (+0xc8 = 0) | Minute step without a command. |  | `gm_AddTime` | `0x00572588` |
| 10 | Stalled (+0xc8 = 1) | tick | `store_problem != 0` | Stalled (+0xc8 = 1) | The store is still full or raw material is still missing, so the workshop stays idle and the owner is not told again. The +0xc8 test at 0x57244f skips the message. +0xc4 = -1, due time + 5 minutes, last work time = due time. |  | `gm_AddTime` | `0x0057253e` |
| 11 | Stalled (+0xc8 = 1) | tick | `store_problem == 0` | Working (+0xc8 = 0) | The store can be used again, so work resumes and the warning disappears. The pending message action is freed (he_StartHandlungSearch(2, 0, 0x11, 3, serial)), +0xc8 cleared, the event gfx slot freed and last work time = due time. The same call continues with the due test of the working state. | `message_id = 0` | `he_StartHandlungSearch` `he_FreeAction` `d3_FreeEventGfxSlot` | `0x00572267` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunProduktion(e) in state 1 | One call with action_state 1, workers present, building and store valid. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_status` | input | int | 1 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus(+0xc4) when +0xc4 is not -1. |
| `household_found` | input | bool | 1 |  | Failed-command path: some entity slot has this record as assigned action (+0x17c). |
| `owner_flag` | input | bool | 0 |  | Failed-command path: the building owner exists and bit 0 of its +0x1b4 byte is set (see character-script-flag). |
| `fail_reason_8` | input | bool | 1 |  | Failed-command path: byte f1 of cm_CommandStatusQueue[+0xc4] equals 8. |
| `store_problem` | input | int | 0 | 0 = none, 1 = 0x1bb3 slot check failed, entry exists, 2 = 0x1bb4 slot check failed, no entry, 3 = 0x1bb2 ingredient shortage | Store check for the product +0xac. 1: a product entry exists and gm_eval_SlotVoll(store, product, 1) returns 0 (text 0x1bb3, picture _NACHRICHTEN_HS_04). 2: no product entry and gm_eval_SlotVoll returns 0 (text 0x1bb4, _NACHRICHTEN_HS_05). 3: one of the up to 4 recipe ingredients is missing or below the needed amount (text 0x1bb2, a ROHSTOFFMANGEL picture chosen by building type). |
| `owner_is_player` | input | bool | 1 |  | The building's house entity has type 6 or 7; only then is the message box shown. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(+0x52, gm_GameTime) < 0. |
| `unit_done` | input | bool | 0 |  | The progress value +0xb4 dropped to 0 or below in this minute step. Each crossing adds the recipe work value back and counts one unit. |
| `product_entry_exists` | input | bool | 1 |  | The store already has an entry for the product. |
| `cmd_id_set` | internal | bool | 0 |  | +0xc4 is not -1. |
| `message_id` | output | int | 0 | 0 = none, 7090 = 0x1bb2, 7091 = 0x1bb3, 7092 = 0x1bb4 | Text id of the last stall message. |
| `units_sent` | output | int | 0 |  | Number of cm_SendProdObjekt commands sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunProduktion` | native disassembly | RELOC | GOLDTL `0x00571870` | [`he_RunProduktion.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunProduktion.c) |

## Notes

- he_RunProduktion was NEAR_MATCHING at the time in all three client editions (3816 bytes), so states, state writes and guards were confirmed in the GOLDTL native code: dispatch at 0x5718d3 (action_state + 2, jump table at 0x572744 with 5 entries for -2..2). The C body in he_RunProduktion.c agrees with the control flow that was checked.
- A finished command (status 1) leaves its id in +0xc4. The id is replaced by the next ProdObjekt command; until then it suppresses the SellObjekt call at 0x572581.
- gm_eval_SlotVoll(store, item, requested) (RELOC, GOLDTL 0x0050e000, spiel.c) returns how many of the requested units fit: with an existing entry min(requested, slot capacity - held), without one 0 when the store already holds as many stacks as its slot limit (+0x1c, or +0x1d for the other goods class of store type 0x2a), else min(capacity, requested); 0 also when the store is in no building. With requested 1, 0 therefore means a full entry (text 0x1bb3, English: "Your storeroom is full! ... the storage slot for the following goods is exhausted") or no free slot (0x1bb4: "Your storeroom is full! ... there is no room for storing the following goods"). 0x1bb2 reads "Raw materials lacking! There are not enough raw materials ... for the production of the following goods".
- The failed-command path checks only the two slot conditions, not the ingredients; a failure with store_problem 3 reaches the reason-8 branch.

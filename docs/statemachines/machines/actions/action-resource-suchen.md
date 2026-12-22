# Neue Vorkommen suchen (search for new deposits) action

Generated from [`data/actions/action-resource-suchen.json`](../../data/actions/action-resource-suchen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 9 (registered with the name string str_Suchen). The start handler sets the due time 7 hours and 30 to 59 minutes after the request time. When it is due, the run handler looks in the storage object for an item of kind 0x17 with quantity 1, moves it and every recipe that can now be made out of the storage, credits a random amount of that item to the object at +0xb4, tells the building owner and frees the record. Kind 0x09 is HE_NEUE_VORKOMMEN_SUCHEN (search for new deposits) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-resource-suchen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 10 | `((HE_ACTION_RECORD*) obj)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Neue Vorkommen suchen (search for new deposits) action](../../svg/actions/action-resource-suchen.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Start" as s1
    state "1 Searching" as s2
    state "-1 / -2 Aborted" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: tick
    s2 --> s4: tick [!has_workers]
    s2 --> s2: tick [has_workers && !due]
    s2 --> s3: tick [has_workers && due && !building_found]
    s2 --> s4: tick [has_workers && due && building_found && item_fo…]
    s2 --> s4: tick [has_workers && due && building_found && !item_f…]
    s3 --> s4: tick
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not yet run. |  |
| 0 Start | `0` | normal | First run call only advances the state. |  |
| 1 Searching | `1` | normal | Waits for the due time at +0x52. |  |
| -1 / -2 Aborted | `-1` | normal | The search has been broken off and nothing is found. State 1 sets this when the building is gone, or it comes from outside. The next call releases the worker slots and frees the record. |  |
| Freed |  | final | The search is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start |  | 0 Start | The workers are sent to search and will be back in 7 and a half to 8 hours. The request time (+0x44) is copied to +0x52 and +0x60, then 7 hours and 30 + gm_RandomMod(0x1e) minutes are added to +0x52. |  | `gm_RandomMod` `gm_AddTime` | `he_StartResourceSuchen.c:21` |
| 1 | 0 Start | tick |  | 1 Searching | The first scheduler call does no work; the search only starts counting from the second call. |  |  | `he_RunResourceSuchen.c:42` |
| 2 | 1 Searching | tick | `!has_workers` | Freed | Both worker counts are 0: frees the record at once without releasing slots. |  | `he_FreeAction` | `he_RunResourceSuchen.c:125` |
| 3 | 1 Searching | tick | `has_workers && !due` | 1 Searching | The workers are still searching. The due time is not reached. |  | `gm_CompareGameTime` | `he_RunResourceSuchen.c:46` |
| 4 | 1 Searching | tick | `has_workers && due && !building_found` | -1 / -2 Aborted | Building id at +0xac no longer resolves. |  | `gm_ResolveEntityById` | `he_RunResourceSuchen.c:51` |
| 5 | 1 Searching | tick | `has_workers && due && building_found && item_found` | Freed | Sells one unit of the found item out of the storage, sells 3 of every collected trade item whose ingredients are all present with at least 2 units, then credits (rand(v*30) + v*30) * (f_14 + f_18) units of the found item (v = prototype value_036) to the object at +0xb4 and shows text 0x1bb8. | `found_message = 1`<br>`slots_released = 1` | `gm_QueryEntities` `gm_NextEntityQueryMatch` `cm_SendSellObjekt` `gm_CollectTradeItemsByKind` `gm_RandomMod` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeAction` | `he_RunResourceSuchen.c:63` |
| 6 | 1 Searching | tick | `has_workers && due && building_found && !item_found` | Freed | Nothing to find: releases the slots and frees the record without a message. | `slots_released = 1` | `he_AssignActionSlot` `he_FreeAction` | `he_RunResourceSuchen.c:116` |
| 7 | -1 / -2 Aborted | tick |  | Freed | The search was broken off and the workers are free for other work. The action slot of every entity that points at this record is cleared, then the record is freed. | `slots_released = 1` | `he_AssignActionSlot` `he_FreeAction` | `he_RunResourceSuchen.c:128` |
| 8 | 0 Start | cancel |  | -1 / -2 Aborted | External write of -1 or -2 to action_state (not in this file). |  |  | `he_RunResourceSuchen.c:126` |
| 9 | 1 Searching | cancel |  | -1 / -2 Aborted | External write of -1 or -2 to action_state (not in this file). |  |  | `he_RunResourceSuchen.c:126` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartResourceSuchen(action) | Start handler registered for action kind 9. |
| `tick` | he_RunResourceSuchen(action) | One call from the action scheduler. |
| `cancel` | action_state = -2 | Code outside this function writes -2 (or -1) into action_state. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_workers` | input | bool | 1 |  | f_14 (+0x14) or f_18 (+0x18) is nonzero. Their sum multiplies the amount. |
| `due` | input | bool | 0 |  | gm_CompareGameTime(obj+0x52, gm_GameTime) < 0: the due time has passed. |
| `building_found` | input | bool | 1 |  | gm_ResolveEntityById resolved the building id at +0xac. |
| `item_found` | input | bool | 1 |  | The storage object at +0xb0 holds a child item of kind 0x17 with quantity 1. |
| `found_message` | output | bool | 0 |  | Text 0x1bb8 was shown to the building owner (he_MessageBoxQuickjump, icon 0x5f1, voice _NACHRICHTEN_HS_08). |
| `slots_released` | output | bool | 0 |  | he_AssignActionSlot was called for every entity slot whose +0x17c points at this record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunResourceSuchen` | C source | RELOC | GOLDTL `0x00572a50` | [`he_RunResourceSuchen.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunResourceSuchen.c) |
| `he_StartResourceSuchen` | C source | RELOC | GOLDTL `0x005729e0` | [`he_StartResourceSuchen.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartResourceSuchen.c) |

## Notes

- The comment above he_RunResourceSuchen in the C file describes a message action; the body is the search action described here.
- The storage object id at +0xb0 is resolved without a null check (he_RunResourceSuchen.c:54).
- The code that writes -2 into action_state is outside this function; the cancel event stands for it.
- The slot release loop walks gm_GameTime+0xa0 to gm_GameTime+0x654a0 in 0x21c byte steps, which is the entity slot table.
- he_StartResourceSuchen exists in GOLD (0x0056a600), GOLDTL and GOLDDETL (0x00558970). he_RunResourceSuchen has ADDRESS annotations for GOLDTL and GOLDDETL (0x005589e0); functions.tsv also lists GOLD 0x0056a670, status RELOC in all three.

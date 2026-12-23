# InitBetrieb (staff a business) action

Generated from [`data/actions/action-init-betrieb.json`](../../data/actions/action-init-betrieb.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x6e, InitBetrieb (give a Betrieb, a business building, its first master). he_StartInitBetrieb requests a worker or a new character and stores the command id at +0xac. State 0 waits for that command, then makes the new character the building's owner or manager, moves credits and frees the record. Kind 0x6e is HE_INIT_BETRIEB (set up a business) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-init-betrieb)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![InitBetrieb (staff a business) action](../../svg/actions/action-init-betrieb.svg)

```mermaid
stateDiagram-v2
    state "0 Waiting for character" as s0
    state "-1 / -2 Cancelled" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s0: tick [!cmd_done]
    s0 --> s2: tick [cmd_done && !result_ok]
    s0 --> s2: tick [cmd_done && result_ok && price == 0]
    s0 --> s2: tick [cmd_done && result_ok && price != 0]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Waiting for character | `0` | initial | The business waits until the game has created its new master. he_StartInitBetrieb sent cm_RequestAssignWorker (building prototype type not 2) or cm_RequestAllocSpieler (type 2) and stored the command id at +0xac. |  |
| -1 / -2 Cancelled | `-1` | normal | Staffing the business was called off. The value -1 or -2 is set from outside this function; the next call frees the record. |  |
| Freed |  | final | The business has its new master, or staffing it failed or was cancelled. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Waiting for character | tick | `!cmd_done` | 0 Waiting for character | The request for the new master has not completed yet; keep waiting. |  | `cm_GetCommandStatus` | `he_RunInitBetrieb.c:31` |
| 1 | 0 Waiting for character | tick | `cmd_done && !result_ok` | Freed | No character was created or the building is gone, so the business stays unstaffed and the record is freed. |  | `cm_GetCommandResult` `gm_SearchTable67` `he_FreeAction` | `he_RunInitBetrieb.c:37` |
| 2 | 0 Waiting for character | tick | `cmd_done && result_ok && price == 0` | Freed | The business gets its new master and the master gets starting money. An existing owner stays owner with the new character as second id, otherwise the new character takes both places. gm_ConvertUnitsToAmount(0xbb8, town) credits go to the new character. | `ownership_sets = 1` | `cm_SendSetGebBesitzer` `cm_RequestMoveCredits` `gm_ConvertUnitsToAmount` `he_FreeAction` | `he_RunInitBetrieb.c:56` |
| 3 | 0 Waiting for character | tick | `cmd_done && result_ok && price != 0` | Freed | As above, then credit +0xbc to the owner slot entity, set the new character as owner in both ids and send it to its return target (movement tag from str_InitBetrieb). Falls through into the free. | `ownership_sets = 2`<br>`message_shown = owner_is_player`<br>`walks_home = has_return_target` | `cm_SendSetGebBesitzer` `cm_RequestMoveCredits` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_GetEntityReturnTarget` `ch_StartMovement` `he_FreeAction` | `he_RunInitBetrieb.c:73` |
| 4 | -1 / -2 Cancelled | tick |  | Freed | The action was cancelled from outside; the record is freed without changing ownership. |  | `he_FreeAction` | `he_RunInitBetrieb.c:73` |
| 5 | 0 Waiting for character | cancel |  | -1 / -2 Cancelled | Staffing the business is called off while the new master is still being created. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunInitBetrieb.c:70` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunInitBetrieb(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_done` | input | bool | 0 |  | cm_GetCommandStatus(+0xac) != 0. |
| `result_ok` | input | bool | 1 |  | cm_GetCommandResult(+0xac) returned a record and gm_SearchTable67(+0xb4) found the building. |
| `has_owner` | input | bool | 0 |  | building->owner_slot_index is not 0xffff. |
| `price` | input | int | 0 | 0.. | f_bc (+0xbc): amount credited to the previous owner slot. 0 ends the action right after the first ownership change. |
| `owner_is_player` | input | bool | 1 |  | The owner slot has entity_state 6 or 7. Gates message 0x5ec with text 0x17e6. |
| `has_return_target` | input | bool | 1 |  | he_GetEntityReturnTarget(character, &site, &target) != 0. |
| `ownership_sets` | output | int | 0 |  | Number of cm_SendSetGebBesitzer calls. |
| `message_shown` | output | bool | 0 |  | Quickjump message 0x5ec was shown to the owner slot. |
| `walks_home` | output | bool | 0 |  | ch_StartMovement was issued for the new character. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunInitBetrieb` | C source | RELOC | GOLDTL `0x0056df50` | [`he_RunInitBetrieb.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunInitBetrieb.c) |
| `he_StartInitBetrieb` | C source | RELOC | GOLDTL `0x0056de60` | [`he_StartInitBetrieb.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartInitBetrieb.c) |

## Notes

- he_StartInitBetrieb frees the record at once when gm_SearchTable67(+0xb4) finds no building.
- The owner slot pointer at he_RunInitBetrieb.c:58 is computed from owner_slot_index even when it is 0xffff; the null test on line 60 cannot fail. The machine does not model that out-of-range read.
- he_RunInitBetrieb.c carries only the GOLDDETL annotation; functions.tsv lists GOLD 0x00565be0, GOLDDETL 0x00553f50, GOLDTL 0x0056df50, all RELOC.

# Barde (bard) event (kind 0x6b)

Generated from [`data/actions/action-barde-event.json`](../../data/actions/action-barde-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs the Barde (bard) town event, kind 0x6b. It picks a Gedicht (poem), waits some days, announces the performance to every player entity, keeps the bard scene script alive until hour 20, then cleans up and starts the next cycle. The cycle repeats until the record is cancelled. Kind 0x6b is HE_BARDE (bard) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-barde-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 19 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Barde (bard) event (kind 0x6b)](../../svg/actions/action-barde-event.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Pick poem and date" as s1
    state "1 Announce" as s2
    state "2 Performance" as s3
    state "3 Clean up" as s4
    state "-1 Cancelled" as s5
    state "-2 Owner invalid" as s6
    state "Record freed" as s7
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!replica]
    s0 --> s1: create
    any_state --> s6: cancel
    any_state --> s5: abort
    s5 --> s7: tick
    s6 --> s7: tick
    s1 --> s1: tick [!cmd_done]
    s1 --> s1: tick [replica]
    s1 --> s2: tick
    s2 --> s2: tick [!cmd_done]
    s2 --> s2: tick [replica]
    s2 --> s3: tick
    s3 --> s3: tick [!cmd_done]
    s3 --> s4: tick [hour_ge_20]
    s3 --> s3: tick [!script_alive]
    s3 --> s3: tick
    s4 --> s4: tick [!cmd_done]
    s4 --> s1: tick [host]
    s4 --> s4: tick
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Pick poem and date | `0` | normal | No performance is scheduled. The driving peer picks the next poem and a date a few days ahead. |  |
| 1 Announce | `1` | normal | The performance day has come. All players are about to be told that the bard is in town. |  |
| 2 Performance | `2` | normal | The bard performs in the town scene. This lasts until hour 20. |  |
| 3 Clean up | `3` | normal | The performance is over. Listener flags are cleared and the next cycle is prepared. |  |
| -1 Cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!replica` | 0 Pick poem and date | The town gets a travelling bard who will perform again and again. +0xac = gm_GetGedichtCount() (number of poems), +0xb4 = -1, due time = now, pending_command_id = cm_SendSetHE(0). |  | `gm_GetGedichtCount` `cm_SendSetHE` | `he_InitAction0x6bGedicht:7` |
| 1 | Record allocated | create |  | 0 Pick poem and date | Replica: the create handler does nothing. |  |  | `he_InitAction0x6bGedicht:3` |
| 2 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x6b is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | any state | abort |  | -1 Cancelled | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 4 | -1 Cancelled | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunBardeEvent:13` |
| 5 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunBardeEvent:13` |
| 6 | 0 Pick poem and date | tick | `!cmd_done` | 0 Pick poem and date | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBardeEvent:18` |
| 7 | 0 Pick poem and date | tick | `replica` | 0 Pick poem and date | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunBardeEvent:24` |
| 8 | 0 Pick poem and date | tick |  | 1 Announce | The bard chooses a poem and will perform in 3 to 6 days at 10:00. Stores poem id (+0xac) and variant (+0xae). Due time = now with the day field + gm_RandomMod(4) + 3, hour field +0x56 = 10, +0x58 = 0. cm_SendSetHE(1); pending_command_id is reset to -1. | `announced = 0` | `gm_PickRandomGedicht` `gm_PickRandomGedichtVariant` `gm_RandomMod` `cm_SendSetHE` | `he_RunBardeEvent:34` |
| 9 | 1 Announce | tick | `!cmd_done` | 1 Announce | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBardeEvent:18` |
| 10 | 1 Announce | tick | `replica` | 1 Announce | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunBardeEvent:39` |
| 11 | 1 Announce | tick |  | 2 Performance | Every player is told that the bard is in town today. Posts text 0x1e29 to every slot of type 6 or 7, due time += 5 minutes, pending_command_id = cm_SendSetHE(2). | `announced = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` `cm_SendSetHE` | `he_RunBardeEvent:52` |
| 12 | 2 Performance | tick | `!cmd_done` | 2 Performance | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBardeEvent:18` |
| 13 | 2 Performance | tick | `hour_ge_20` | 3 Clean up | It is 20:00 and the bard stops performing. Asks the bard script to exit, due time = now + 10 minutes, action_state = 3 written directly. | `performing = 0` | `evt_FindScriptById` `evt_RequestScriptExit` `gm_AddTime` | `he_RunBardeEvent:81` |
| 14 | 2 Performance | tick | `!script_alive` | 2 Performance | Loads barde_create.esc in scene context 0, tags it 0x68427244, stores its id in +0xb4 and calls script function 1 with the bard entry's f_8. Due time = now + 5 minutes. | `performing = 1` | `gm_GetBardEventEntry` `d3_SelectSceneContext` `evt_LoadGfxScript` `evt_CallScriptFunction` `d3_FreeEventGfxSlot` | `he_RunBardeEvent:84` |
| 15 | 2 Performance | tick |  | 2 Performance | Script still alive: recheck in 5 minutes. Frees the event gfx slot when the local player slot has bit 0x20000 set at +0x1c8. |  | `d3_FreeEventGfxSlot` | `he_RunBardeEvent:84` |
| 16 | 3 Clean up | tick | `!cmd_done` | 3 Clean up | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBardeEvent:18` |
| 17 | 3 Clean up | tick | `host` | 0 Pick poem and date | The audience is released and the bard starts to plan the next performance tomorrow at 6:00. Clears bit 0x20000 at +0x1c8 of every slot that has it, due time = now with the day field + 1 and hour field 6, frees the event gfx slot, cm_SendSetHE(0). |  | `cm_RequestChangeBits` `d3_FreeEventGfxSlot` `cm_SendSetHE` | `he_RunBardeEvent:113` |
| 18 | 3 Clean up | tick |  | 3 Clean up | Without flags & 2 the handler only resets the due time and frees the gfx slot. The state returns to 0 when the cm_ExSetHE packet of the driving peer arrives. |  | `d3_FreeEventGfxSlot` | `he_RunBardeEvent:115` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest | The create handler runs once when the record is allocated, with action_state = 0. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler. he_RunDueActions calls it when the record's due time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | Before a dispatch the framework sets action_state = -2 and due time = now when the owner entity slot no longer matches, is type 0xf, or (for listed kinds) has health <= 0. |
| `abort` | cm_SendSetHE(-1) from another function | Another function sets action_state = -1 through cm_SendSetHE(-1, rec) or a direct write (he_AssignActionSlot). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (action+0x78): this peer holds a copy of the record and does not drive it. |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `host` | input | bool | 1 |  | flags & 2 (action+0x78) is set on this peer. |
| `hour_ge_20` | input | bool | 0 |  | Hour field of the due time (+0x56) is >= 0x14 after the handler set the due time to now + 5 minutes, so the performance ends at the first dispatch from 19:55 on. |
| `script_alive` | input | bool | 0 |  | evt_FindScriptById(+0xb4) returns a script tagged 0x68427244. |
| `announced` | output | bool | 0 |  | Text 0x1e29 was posted to every entity of type 6 or 7 in this cycle. |
| `performing` | output | bool | 0 |  | The script SpecialEvents\barde\barde_create.esc is loaded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunBardeEvent` | C source | RELOC | GOLDTL `0x00555d30` | [`he_RunBardeEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBardeEvent.c) |
| `he_InitAction0x6bGedicht` | C source | RELOC | GOLDTL `0x00555cd0` | [`he_InitAction0x6bGedicht.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x6bGedicht.c) |
| `he_RunBardeEvent` | C source | RELOC | GOLD `0x0054dcd0` | [`he_RunBardeEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBardeEvent.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- On a replica (flags & 4) states 0 and 1 do nothing; the state advances when the cm_ExSetHE packet of the driving peer arrives (cm_ExSetHE:19). The simulator shows that as no change.
- State 3 is entered by a direct write (he_RunBardeEvent:81), not by cm_SendSetHE, so each peer reaches it from its own clock.
- he_RunBardeEvent (GOLD 0x0054dcd0) now shares the GoldTL body.
- The first field of the 14-byte time (+0x52) is treated as a day count and +0x56 as the hour because of the values written (10, 6, 0x14). The field names are not in the headers.

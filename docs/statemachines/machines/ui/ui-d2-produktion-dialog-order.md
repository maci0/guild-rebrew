# Produktion dialog order checks

Generated from [`data/ui/ui-d2-produktion-dialog-order.json`](../../data/ui/ui-d2-produktion-dialog-order.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Produktion dialog](ui-d2-produktion-dialog.md)

Decision chain run when a ware row button is pressed while workers are selected in the Produktion dialog. It checks storage room and the four ingredients, looks for a running type 4 action for the ware, otherwise asks the tutorial and sends a new production request and waits for its result, then assigns the selected workers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-produktion-dialog-order)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 9 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Produktion dialog order checks](../../svg/ui/ui-d2-produktion-dialog-order.svg)

```mermaid
stateDiagram-v2
    state "Waiting for a press" as s0
    state "Storage room check" as s1
    state "Ingredient check" as s2
    state "Search running action" as s3
    state "Tutorial event 0x20" as s4
    state "Send request" as s5
    state "Waiting for the request result" as s6
    state "Workers assigned" as s7
    state "Refused" as s8
    [*] --> s0
    s0 --> s1: press-ware
    s1 --> s8: [!slot_free && !ware_kind_special]
    s1 --> s8: [!slot_free]
    s1 --> s2
    s2 --> s8: [!materials_ok]
    s2 --> s3
    s3 --> s7: [action_exists]
    s3 --> s4
    s4 --> s7: [!tutorial_ok]
    s4 --> s5
    s5 --> s6: [send_ok]
    s5 --> s7
    s6 --> s7: command-done
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a press |  | initial | No order is being checked. |  |
| Storage room check |  | choice | Is there room in the store for one more batch of this ware? |  |
| Ingredient check |  | choice | Does the store hold every ingredient one batch needs? |  |
| Search running action |  | choice | Does the workshop already run a production job for this ware that the workers can join? |  |
| Tutorial event 0x20 |  | choice | During the tutorial the game may forbid starting this production. |  |
| Send request |  | choice | The request to start a new production job goes to the game. |  |
| Waiting for the request result |  | normal | The game has been asked to create the job. The dialog idles until the answer arrives. Inner loop main_RunFrameLoop(0, 0x20007) until cm_GetCommandStatus is nonzero. |  |
| Workers assigned |  | final | The picked workers have their new job. d3snd_PlayWorkerOrderVoice, then he_AssignActionSlot for each selected worker, which is then deselected. Field +0x70 of a non null action record is set to 1 if it was 0. |  |
| Refused |  | final | The order was turned down and the player was told why. A message box was shown. The selection is kept. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a press | press-ware |  | Storage room check | A production order starts its checks. | `msgbox = 0`<br>`request_sent = 0`<br>`assigned = 0` | `gm_eval_SlotVoll` | `0x005947c0` |
| 1 | Storage room check | automatic | `!slot_free && !ware_kind_special` | Refused | The store is full. The player sees the general no room message. | `msgbox = 1` | `d2_ShowModalMessageBox` | `0x005947de` |
| 2 | Storage room check | automatic | `!slot_free` | Refused | The store cannot take this ware and the ware is of kind 0x25 or 0x17, which has its own message. What those two kinds are is not established here. | `msgbox = 2` | `d2_ShowModalMessageBox` | `0x005947f4` |
| 3 | Storage room check | automatic |  | Ingredient check | There is room for the product, so the ingredients are checked next. |  |  | `0x005947ca` |
| 4 | Ingredient check | automatic | `!materials_ok` | Refused | An ingredient is missing or too scarce. The player sees the missing materials message. | `msgbox = 3` | `gm_QueryEntities` `d2_ShowModalMessageBox` | `0x00594856` |
| 5 | Ingredient check | automatic |  | Search running action | All ingredients are in stock. |  | `he_StartHandlungSearch` `he_fn_Handlung` | `0x00594870` |
| 6 | Search running action | automatic | `action_exists` | Workers assigned | A job for this ware already runs, so the picked workers simply join it. | `assigned = 1` | `d3snd_PlayWorkerOrderVoice` `he_AssignActionSlot` | `0x00594893` |
| 7 | Search running action | automatic |  | Tutorial event 0x20 | No job for this ware runs yet. The tutorial is asked whether a new one may start. |  | `d2_DispatchTutorialEvent` | `0x005948af` |
| 8 | Tutorial event 0x20 | automatic | `!tutorial_ok` | Workers assigned | The tutorial does not allow a new job. The assign step still runs, with no job to assign. No request is sent. The workers are passed a null action record. | `assigned = 1` | `d3snd_PlayWorkerOrderVoice` `he_AssignActionSlot` | `0x005948ba` |
| 9 | Tutorial event 0x20 | automatic |  | Send request | A new production job for this ware is requested from the game. Request: type byte 4, owner entity id (building owner, or the local player when building+0x27 is 0xffff), building id, game time, byte +0x36 = 1, ware id at +0x58, -1 at +0x5c, building id at +0x68, store object id at +0x6c. | `request_sent = 1` | `cm_SendCopyEntityData` | `0x00594985` |
| 10 | Send request | automatic | `send_ok` | Waiting for the request result | The request is on its way. The dialog keeps drawing frames until the answer arrives. |  | `cm_GetCommandStatus` `main_RunFrameLoop` | `0x00594995` |
| 11 | Send request | automatic |  | Workers assigned | The request could not be queued, so there is nothing to wait for. A handle of -1 skips the wait and goes straight to cm_GetCommandResult. | `assigned = 1` | `cm_GetCommandResult` `d2_DispatchTutorialInput` `d3snd_PlayWorkerOrderVoice` `he_AssignActionSlot` | `0x00594992` |
| 12 | Waiting for the request result | command-done |  | Workers assigned | The new job exists. The picked workers join it and the tutorial is told the order was given. | `assigned = 1` | `cm_GetCommandResult` `d2_DispatchTutorialInput` `d3snd_PlayWorkerOrderVoice` `he_AssignActionSlot` | `0x005949b2` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `press-ware` | Ware row button pressed with workers selected | The player clicks a ware row while workers are picked, which is a production order. |
| `command-done` | cm_GetCommandStatus returns nonzero | The game answers the request that was sent, so its result can be read. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_free` | input | bool | 1 |  | gm_eval_SlotVoll(store, ware, batch size) is nonzero. |
| `ware_kind_special` | input | bool | 0 |  | First byte of the ware prototype is 0x25 or 0x17. Selects the second refusal text. |
| `materials_ok` | input | bool | 1 |  | For each of up to four ingredient ids (prototype +0x2e, stops at 0, skips 0xffff) the store holds at least the needed amount (prototype +0x26). |
| `action_exists` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 4, 3, building id) finds a type 4 action whose ware (+0xac) is this row's ware. |
| `tutorial_ok` | input | bool | 1 |  | d2_DispatchTutorialEvent(0x20, building, 0, ware) == 1. |
| `send_ok` | input | bool | 1 |  | cm_SendCopyEntityData did not return -1. |
| `msgbox` | output | int | 0 | 0 = none, 1 = text at 0x14a561c, 2 = text at 0x14a5618, 3 = text at 0x14a5620 | Refusal message box. |
| `request_sent` | output | bool | 0 |  | A type 4 request was sent. |
| `assigned` | output | bool | 0 |  | he_AssignActionSlot ran for the selected workers. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunProduktionDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005944d0` | [`d2_RunProduktionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunProduktionDialog.c) |

## Notes

- Read from the GOLDTL listing 0x00594792 to 0x00594a1e. The message text globals are named PROD_MESSAGE_FULL, PROD_MESSAGE_TYPE and PROD_MESSAGE_MATERIALS in the C source.
- The parent machine reports this chain through its order-assigned and order-refused events.

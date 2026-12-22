# Friedhof Gehilfe (graveyard helper) hire dialog

Generated from [`data/ui/ui-d2-friedhof-gehilfen-dialog.json`](../../data/ui/ui-d2-friedhof-gehilfen-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Asks whether to hire a graveyard helper. Yes sends the allocation command, pumps frames until it has a status and then runs a gfx script with the new entity id.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-gehilfen-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Friedhof Gehilfe (graveyard helper) hire dialog](../../svg/ui/ui-d2-friedhof-gehilfen-dialog.svg)

```mermaid
stateDiagram-v2
    state "Hire check" as s0
    state "Message 0x4135∶ cannot hire" as s1
    state "Returned 0 without a form" as s2
    state "Form open" as s3
    state "Waiting for allocation command" as s4
    state "Form destroyed" as s5
    [*] --> s0
    s0 --> s1: call [canHire == 0]
    s1 --> s2: ok
    s0 --> s2: call [canHire != 1]
    s0 --> s3: call
    s3 --> s5: rmb
    s3 --> s5: pick-yes [!reqValid]
    s3 --> s4: pick-yes
    s4 --> s4: wait-frame [!acked]
    s4 --> s5: wait-frame [acked && haveResult]
    s4 --> s5: wait-frame [acked]
    s3 --> s5: pick-no
    s2 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Hire check |  | initial | The player asks for a helper at the graveyard and the game checks whether one can be hired. |  |
| Message 0x4135: cannot hire |  | normal | The player is told why no helper can be hired right now. |  |
| Returned 0 without a form |  | final | No helper can be hired, so no offer is shown. |  |
| Form open |  | normal | Texts 0x4132 and 0x4133. Loop flags 0x677c7. |  |
| Waiting for allocation command |  | normal | The hire request is on its way to the server; the game keeps drawing frames until it is answered. |  |
| Form destroyed |  | final | The question whether to hire a Gehilfe (graveyard helper) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Hire check | call | `canHire == 0` | Message 0x4135: cannot hire | Hiring is refused for a reason that can be explained, so a message with the detail value is shown. |  | `gv_CanHireGraveyardWorker` `d2_ShowModalMessageBox` | `d2_ShowFriedhofGehilfenDialog.c:58` |
| 1 | Message 0x4135: cannot hire | ok |  | Returned 0 without a form | The player closes the refusal message. |  |  | `d2_ShowFriedhofGehilfenDialog.c:62` |
| 2 | Hire check | call | `canHire != 1` | Returned 0 without a form | Hiring is refused without an explanation. |  | `gv_CanHireGraveyardWorker` | `d2_ShowFriedhofGehilfenDialog.c:57` |
| 3 | Hire check | call |  | Form open | A helper can be hired and the offer scroll opens. |  | `d2_LoadForm` | `d2_ShowFriedhofGehilfenDialog.c:64` |
| 4 | Form open | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` | `d2_ShowFriedhofGehilfenDialog.c:77` |
| 5 | Form open | pick-yes | `!reqValid` | Form destroyed | The request has no valid target, so agreeing just closes the dialog. |  | `d2_DestroyForm` | `d2_ShowFriedhofGehilfenDialog.c:82` |
| 6 | Form open | pick-yes |  | Waiting for allocation command | The player agrees to hire the helper and the request is sent. |  | `gv_SendAllocGraveyardWorker` | `d2_ShowFriedhofGehilfenDialog.c:86` |
| 7 | Waiting for allocation command | wait-frame | `!acked` | Waiting for allocation command | The server has not confirmed the command yet, so the dialog keeps waiting. |  | `main_RunFrameLoop` | `d2_ShowFriedhofGehilfenDialog.c:87` |
| 8 | Waiting for allocation command | wait-frame | `acked && haveResult` | Form destroyed | The helper was created. A graphics script is started with the new person id, presumably to make the helper appear. | `scriptRan = 1`<br>`result = 1` | `cm_GetCommandResult` `evt_LoadGfxScript` `evt_CallScriptFunction` `d2_DestroyForm` | `d2_ShowFriedhofGehilfenDialog.c:90` |
| 9 | Waiting for allocation command | wait-frame | `acked` | Form destroyed | The server answered but returned no new person, so the dialog just closes and still reports success. | `result = 1` | `cm_GetCommandResult` `d2_DestroyForm` | `d2_ShowFriedhofGehilfenDialog.c:96` |
| 10 | Form open | pick-no |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` | `d2_ShowFriedhofGehilfenDialog.c:100` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `pick-yes` | First list entry clicked | The player clicks the first answer in the text list, the one that agrees. |
| `pick-no` | Second list entry clicked | The player clicks the second answer in the text list, the one that declines. |
| `wait-frame` | Frame while waiting (loop flags 0x20007) | One frame drawn while the dialog waits for the server to answer the command. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `canHire` | input | int | 1 | 0 = refused with message, 1 = allowed, 2 = refused silently | gv_CanHireGraveyardWorker(building, info). |
| `reqValid` | input | bool | 1 |  | *request->xc is not -1. |
| `acked` | input | bool | 1 |  | cm_GetCommandStatus(handle) != 0 (or the handle is -1). |
| `haveResult` | input | bool | 1 |  | cm_GetCommandResult(handle) is not null. |
| `scriptRan` | output | bool | 0 |  | evt_CallScriptFunction ran. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowFriedhofGehilfenDialog` | C source | RELOC | GOLDTL `0x0058d3f0` | [`d2_ShowFriedhofGehilfenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowFriedhofGehilfenDialog.c) |

## Notes

- The script is LOCATIONS\FRIEDHOF\Gehilfen_erschaffen_FRIEDHOF.esc (string 0x6a9714) and its argument is formatted with "sp_%u" (0x6a9748), the new helper's entity id, as read from Europa1400Gold_TL.exe.

# Theaterstueck (theatre performance) booking dialog, action 0xa0

Generated from [`data/ui/ui-d2-show-blutrache-dialog.json`](../../data/ui/ui-d2-show-blutrache-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

The player books a Theaterstueck (stage play) in the circus tent of the Zigeuner (travelling people). A slider picks one of the building's plays, which costs 2 to 4 action points and starts action 0xa0. While a performance is already booked or running for the building, a progress gauge replaces the slider and both buttons are disabled. The view refreshes every 0x8c game ticks or when the slider moves. The function name d2_ShowBlutracheDialog (blood feud) does not fit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-show-blutrache-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 12 | `he_HasActiveAction0xa0(building), field +0x70` |

Reviewed: a second reader compared every transition with the code.

![Theaterstueck (theatre performance) booking dialog, action 0xa0](../../svg/ui/ui-d2-show-blutrache-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form loaded, first refresh pending" as s0
    state "Choosing an option" as s1
    state "Action scheduled, not started" as s2
    state "Action running" as s3
    state "Form destroyed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s3: refresh [active && started]
    s0 --> s2: refresh [active]
    s0 --> s1: refresh
    s1 --> s3: refresh [active && started]
    s1 --> s2: refresh [active]
    s1 --> s1: refresh
    s2 --> s3: refresh [active && started]
    s2 --> s1: refresh [!active]
    s3 --> s1: refresh [!active]
    s1 --> s4: btn-ok [blockerOk]
    s1 --> s4: btn-cancel
    any_state --> s4: rmb
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form loaded, first refresh pending |  | initial | last = 0, so the first frame always refreshes. |  |
| Choosing an option |  | normal | Text 0x41f5 ("You must procure %a to supervise the rehearsals for the play. Do you want to have the play >%s< performed in %D?") with the cost and the play title 0x41fb + idx. Slider visible, gauge hidden, buttons enabled. |  |
| Action scheduled, not started |  | normal | Text 0x41f8 ("The rehearsals for the next play >%s< in %D have already begun..."). Gauge shows elapsed minutes over the time to the planned end plus 2 hours. Buttons disabled. |  |
| Action running |  | normal | Text 0x41f9 ("There is a play being performed right now..."). Gauge visible, buttons disabled. |  |
| Form destroyed |  | final | d2_DestroyForm and d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form loaded, first refresh pending | refresh | `active && started` | Action running | On opening, the action is already under way, so the player only sees its progress. | `textId = 0x41f9` | `he_HasActiveAction0xa0` `gm_GetElapsedMinutes` `d2_SetElementValue` | `d2_ShowBlutracheDialog.c:164` |
| 1 | Form loaded, first refresh pending | refresh | `active` | Action scheduled, not started | On opening, the action is booked but has not begun; the player sees the planned time. | `textId = 0x41f8` | `he_HasActiveAction0xa0` `gm_GetElapsedMinutes` `d2_SetElementValue` | `d2_ShowBlutracheDialog.c:161` |
| 2 | Form loaded, first refresh pending | refresh |  | Choosing an option | On opening, nothing is booked, so the player can pick an option with the slider. | `idx = slider`<br>`cost = slider < 4 ? 2 : slider >= 7 ? 4 : 3`<br>`textId = 0x41f5` | `d2_GetControlValue` `io_AppendText` | `d2_ShowBlutracheDialog.c:168` |
| 3 | Choosing an option | refresh | `active && started` | Action running | The booked action has begun since the last refresh. | `textId = 0x41f9` | `he_HasActiveAction0xa0` | `d2_ShowBlutracheDialog.c:164` |
| 4 | Choosing an option | refresh | `active` | Action scheduled, not started | An action was booked since the last refresh, so the choice is locked. | `textId = 0x41f8` | `he_HasActiveAction0xa0` | `d2_ShowBlutracheDialog.c:161` |
| 5 | Choosing an option | refresh |  | Choosing an option | The player moved the slider; the text shows the newly selected option and its action point cost. | `idx = slider`<br>`cost = slider < 4 ? 2 : slider >= 7 ? 4 : 3` | `d2_GetControlValue` `io_AppendText` | `d2_ShowBlutracheDialog.c:168` |
| 6 | Action scheduled, not started | refresh | `active && started` | Action running | The booked action has now begun. | `textId = 0x41f9` |  | `d2_ShowBlutracheDialog.c:164` |
| 7 | Action scheduled, not started | refresh | `!active` | Choosing an option | The booked action is gone, so a new choice is possible. | `idx = slider`<br>`cost = slider < 4 ? 2 : slider >= 7 ? 4 : 3`<br>`textId = 0x41f5` |  | `d2_ShowBlutracheDialog.c:168` |
| 8 | Action running | refresh | `!active` | Choosing an option | The action has finished, so a new choice is possible. | `idx = slider`<br>`cost = slider < 4 ? 2 : slider >= 7 ? 4 : 3`<br>`textId = 0x41f5` |  | `d2_ShowBlutracheDialog.c:168` |
| 9 | Choosing an option | btn-ok | `blockerOk` | Form destroyed | The player books the play. Charges cost action points and sends command 0xa0 with flag 2, the building id and the option index. | `sent = 1` | `d2_CheckActionBlocker` `gm_ModifyHealth` `cm_SendCopyEntityData` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_ShowBlutracheDialog.c:188` |
| 10 | Choosing an option | btn-cancel |  | Form destroyed | The player cancels with the second button. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_ShowBlutracheDialog.c:201` |
| 11 | any state | rmb |  | Form destroyed | The player right clicks to leave the dialog. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_ShowBlutracheDialog.c:183` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | Refresh | More than 0x8c game ticks since the last refresh, or the slider value differs from idx. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-ok` | First button | The player presses the first button to book the selected option. |
| `btn-cancel` | Second button | The player presses the second button. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `active` | input | bool | 0 |  | he_HasActiveAction0xa0(building) returned a record. |
| `started` | input | bool | 0 |  | Field +0x70 of the active record is nonzero. |
| `slider` | input | int | 0 | 0..9 | Slider value, 0 to gm_GetBuildingOptionCount(building) - 1. |
| `blockerOk` | input | bool | 1 |  | d2_CheckActionBlocker(player, cost) == 1. |
| `idx` | internal | int | 0 |  | Option shown at the last refresh. |
| `cost` | internal | int | 2 |  | Action point cost: 2 for options 0 to 3, 3 for 4 to 6, 4 for 7 and above. |
| `textId` | output | int | 0 |  | Body text id. |
| `sent` | output | bool | 0 |  | Command 0xa0 was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowBlutracheDialog` | C source | RELOC | GOLDTL `0x005e5ea0` | [`d2_ShowBlutracheDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowBlutracheDialog.c) |

## Notes

- The theatre HUD opens this dialog from contact_THEATERSTUECK, and the run handler of action 0xa0 announces and plays a performance at the Zirkuszelt (circus tent), see actions/he-update-event0a0. Texts from the English text bank Text_Zigeuner.res: 0x41f4 title "Prepare play", 0x41f6 "Yes, so shall it be!", 0x41f7 "No, I've changed my mind", 0x41fb to 0x4204 the ten play titles (_MN_THEATERSTUECK_HEAD+0 to +9, from "I Know of Six Terrible Execrations" to "We're Showpeople").
- In the pending and running states the buttons are disabled through d2_SetElementEnabled, which the model expresses by having no button transitions there.
- GOLD reads the window width as a short at +8, the other editions as an int at +0xc.

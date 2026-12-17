# Werbung (courtship) dialog

Generated from [`data/ui/ui-d2-courtship-dialog.json`](../../data/ui/ui-d2-courtship-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Entry point for courting a person. The running courtship Handlung (type 0x41) of the suitor selects the mode: start a new courtship, show progress, show the waiting text, or offer three gifts.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-courtship-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 11 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Werbung (courtship) dialog](../../svg/ui/ui-d2-courtship-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not called" as s0
    state "Player character?" as s1
    state "Non player request" as s2
    state "Mode?" as s3
    state "d2_RunWerbungSelectDialog" as s4
    state "Progress or waiting text" as s5
    state "Gift choice" as s6
    state "Returned 0x20" as s7
    state "Returned 0x10" as s8
    state "Returned select result" as s9
    state "Returned 2" as s10
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [!is_player]
    s1 --> s3
    s2 --> s7: [mode != 1 || !target_ok]
    s2 --> s8
    s3 --> s4: [mode == 1]
    s3 --> s6: [mode == 4]
    s3 --> s5
    s4 --> s9: select-closed
    s5 --> s10: right-click
    s6 --> s10: click-gift [can_pay]
    s6 --> s10: click-decline
    s6 --> s10: right-click
    s7 --> [*]
    s8 --> [*]
    s9 --> [*]
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Player character? |  | choice | Player characters get dialogs, others only send the request. |  |
| Non player request |  | choice | A computer controlled suitor asks without any dialog. |  |
| Mode? |  | choice | Picks the view that fits the state of the courtship. |  |
| d2_RunWerbungSelectDialog |  | normal | Mode 1: its result is returned unchanged. |  |
| Progress or waiting text |  | normal | Modes 2 and 3. Form privillegien\werbung2 with text 0x1ce7 (progress) or 0x1ce3 and 0x1d31. |  |
| Gift choice |  | normal | Mode 4. Text 0x1cf4 and items 0x1cf5 to 0x1cf8 with the three gift names and prices. |  |
| Returned 0x20 |  | final | The courtship cannot start. |  |
| Returned 0x10 |  | final | The courtship request is on its way. |  |
| Returned select result |  | final | The player went through the choice of whom to court. |  |
| Returned 2 |  | final | The courtship view was shown and closed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Player character? | A character wants to court someone. |  | `he_StartHandlungSearch` `he_fn_Handlung` | `0x005d3147` |
| 1 | Player character? | automatic | `!is_player` | Non player request | The suitor is not a player character. |  |  | `0x005d31bb` |
| 2 | Player character? | automatic |  | Mode? | The suitor is a player character. |  |  | `0x005d3285` |
| 3 | Non player request | automatic | `mode != 1 \|\| !target_ok` | Returned 0x20 | The suitor already courts someone or the chosen person is gone. | `ret = 0x20` |  | `0x005d31cc` |
| 4 | Non player request | automatic |  | Returned 0x10 | Sends message type 0x41 with the suitor and target ids. | `ret = 0x10` | `cm_SendCopyEntityData` | `0x005d326d` |
| 5 | Mode? | automatic | `mode == 1` | d2_RunWerbungSelectDialog | No courtship is running, so the player chooses whom to court. |  | `d2_RunWerbungSelectDialog` | `0x005d3293` |
| 6 | Mode? | automatic | `mode == 4` | Gift choice | The courted person expects a gift. |  | `d2_LoadForm` `d2_GetWindowListItem` | `0x005d3357` |
| 7 | Mode? | automatic |  | Progress or waiting text | A courtship is running; its progress or a waiting text is shown. |  | `d2_LoadForm` | `0x005d32a6` |
| 8 | d2_RunWerbungSelectDialog | select-closed |  | Returned select result | The choice dialog has ended. |  |  | `0x005d32a5` |
| 9 | Progress or waiting text | right-click |  | Returned 2 | The player right clicks, which dismisses the dialog. | `ret = 2` | `d2_DestroyForm` | `0x005d3475` |
| 10 | Gift choice | click-gift | `can_pay` | Returned 2 | Progress byte +0xb8 rises by 0 to 3 depending on how far the gift level exceeds the target's value. When it reaches byte +0xb9 the Handlung time is set to one minute from now (gm_AddTime(time, 0, 1, 0)). Byte +0xba is cleared, the gift price is paid by the suitor and the reaction text 0x1cf9 is shown. | `ret = 2` | `gm_CheckEntityStock` `gm_RandomMod` `io_FormatTextBuffer` `gm_AddTime` `cm_SendSetHE` `cm_RequestMoveCredits` `d2_ShowModalMessageBox` | `0x005d34da` |
| 11 | Gift choice | click-decline |  | Returned 2 | The player gives no gift, so the courtship makes no progress this time. Clears byte +0xba and shows text 0x1cfa. | `ret = 2` | `cm_SendSetHE` `d2_ShowModalMessageBox` | `0x005d365b` |
| 12 | Gift choice | right-click |  | Returned 2 | The player right clicks, which dismisses the dialog. | `ret = 2` | `d2_DestroyForm` | `0x005d3475` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCourtshipDialog(entity, request) | The game calls this function. |
| `click-gift` | One of the three gift items | The player clicks this control of the dialog. |
| `click-decline` | Fourth item (text 0x1cf8) | The player clicks this control of the dialog. |
| `select-closed` | d2_RunWerbungSelectDialog returns | The nested dialog ends with this result and control comes back to this dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity type byte +2 is 6. |
| `mode` | input | int | 1 | 1..4 | 1 no Handlung for this suitor, 2 running, 3 byte +0xbb set, 4 byte +0xba set (gift requested). |
| `target_ok` | input | bool | 1 |  | Non player path: the requested target resolves and is alive. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local player, gift price, town). |
| `ret` | output | int | 0 |  | Return value: 0x20 refused, 0x10 request sent, 2 dialog shown, or the d2_RunWerbungSelectDialog result. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCourtshipDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005d3120` | [`d2_RunCourtshipDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCourtshipDialog.c) |

## Notes

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x005d3120; it agrees with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Buttons are handled only in mode 4 (0x005d348c). A gift click that the player cannot pay leaves the dialog open.
- Gift reaction text: 0x1d02 plus a random index; the range depends on the progress step (0x005d353b to 0x005d3594).
- Loop flags 0x657c7.

# Amtsbewerbung (office application) dialog

Generated from [`data/ui/ui-d2-amtsbewerbung-dialog.json`](../../data/ui/ui-d2-amtsbewerbung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Office, title and council screens](map-ui-office.md)

Shows the applicants for one office as up to four person cards and polls them every frame. The form is created on the first frame with an office record and redrawn when the number of applicants changes. Three buttons: apply, show the office list, show office info.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-amtsbewerbung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Amtsbewerbung (office application) dialog](../../svg/ui/ui-d2-amtsbewerbung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Polling loop" as s1
    state "Returned" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: poll [!office_exists]
    s1 --> s1: poll [prev != applicants]
    s1 --> s1: apply [form_loaded]
    s1 --> s1: list [form_loaded]
    s1 --> s1: info [form_loaded]
    s1 --> s1: right-click
    s1 --> s2: [close_requested]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Polling loop |  | normal | The player sees the current applicants for one office as up to four cards, with buttons to apply, list the office holders or read about the office. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Polling loop | The player asks to apply for an Amt (office). The dialog starts polling the office before it draws anything. |  |  | `d2_RunAmtsbewerbungDialog.c:99` |
| 1 | Polling loop | poll | `!office_exists` | Polling loop | The office no longer exists, for example the election already happened. The dialog closes on its own. | `close_requested = 1` |  | `d2_RunAmtsbewerbungDialog.c:107` |
| 2 | Polling loop | poll | `prev != applicants` | Polling loop | The number of applicants changed. The form and its three buttons are created on the first such frame. The cards are redrawn (text 0x1a0c when nobody applied), and the apply button is greyed out when four have applied or the player already has. | `prev = applicants`<br>`form_loaded = 1`<br>`apply_enabled = applicants < 4 && !already_applied` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` `d2_SetForm` `io_AppendText` `d2_CreateButtonRow` `d2_ClearWindowChildren` `d2_BuildPersonStatusDesc` `d2_DrawPersonCard` `d2_SetElementEnabled` | `d2_RunAmtsbewerbungDialog.c:121` |
| 3 | Polling loop | apply | `form_loaded` | Polling loop | The player presses apply. The application is sent, the game waits for the server and the tutorial is told. | `res = cmd_status == 1 ? 1 : res` | `amt_ApplyForOffice` `cm_StepCommandQueue` `d2_DispatchTutorialInput` | `d2_RunAmtsbewerbungDialog.c:166` |
| 4 | Polling loop | list | `form_loaded` | Polling loop | The player presses the list button. The list of office holders of that office group opens on top. |  | `amt_GetOfficeGroup` `d2_RunOfficeListDialog` | `d2_RunAmtsbewerbungDialog.c:181` |
| 5 | Polling loop | info | `form_loaded` | Polling loop | The player presses the info button. The description of the office opens on top. |  | `d2_ShowAmtInfo` | `d2_RunAmtsbewerbungDialog.c:185` |
| 6 | Polling loop | right-click |  | Polling loop | The player right-clicks to dismiss the application dialog. | `close_requested = 1` |  | `d2_RunAmtsbewerbungDialog.c:162` |
| 7 | Polling loop | automatic | `close_requested` | Returned | The dialog is removed if its form was created. Only after a successful application is the tutorial told again (d2_DispatchTutorialInput(0x2f, 0, 1, id)) and the caller's own dialog asked to close as well. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_RunAmtsbewerbungDialog.c:189` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAmtsbewerbungDialog(who, id) | Another part of the game calls this function, which starts the dialog or menu. |
| `poll` | Frame poll | One pass of the frame loop while the dialog or menu is on screen. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `apply` | Apply button pressed | Player input: apply button pressed. |
| `list` | Office list button pressed | Player input: office list button pressed. |
| `info` | Office info button pressed | Player input: office info button pressed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office_exists` | input | bool | 1 |  | amt_FindOfficeSlotByType(id, info) returned nonzero. |
| `applicants` | input | int | 0 | 0..4 | Entities whose role byte equals the office id, capped at 4. |
| `already_applied` | input | bool | 0 |  | Field +0x168 of the applying person is nonzero. |
| `cmd_status` | input | int | 1 | 0..2 | cm_GetCommandStatus of the application command. |
| `prev` | internal | int | -1 |  | Applicant count of the last redraw. |
| `form_loaded` | internal | bool | 0 |  | The dialog form exists (handle not -1). It is created on the first frame with an office record. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `apply_enabled` | output | bool | 0 |  | d2_SetElementEnabled state of the apply button. |
| `res` | output | bool | 0 |  | Return value: 1 when the player's application was accepted by the server. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAmtsbewerbungDialog` | C source | RELOC | GOLDTL `0x005a96a0` | [`d2_RunAmtsbewerbungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAmtsbewerbungDialog.c) |

## Notes

- Applying does not close the dialog. The card list changes on a later poll once the application took effect.
- The apply button is not guarded by apply_enabled here. A disabled element produces no button action in d2_ProcessMouseInput.

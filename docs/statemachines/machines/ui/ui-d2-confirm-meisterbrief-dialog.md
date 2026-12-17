# Meisterbrief request dialog

Generated from [`data/ui/ui-d2-confirm-meisterbrief-dialog.json`](../../data/ui/ui-d2-confirm-meisterbrief-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Meisterbrief dialog dispatch](ui-d2-open-meisterbrief-dialog.md)

Asks the player to request the master craftsman certificate for a workshop. Mode 0x20 shows text 0x1938 with a confirm and a decline entry, mode 0x10 shows texts 0x1949 and 0x194b with one confirm entry. Confirming sends a type 7 action packet unless one is already queued, then shows a notice.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-confirm-meisterbrief-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Meisterbrief request dialog](../../svg/ui/ui-d2-confirm-meisterbrief-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Build entries by mode" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Unknown mode" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [mode == 0x20]
    s1 --> s2: [mode == 0x10]
    s1 --> s4
    s2 --> s2: right-click
    s2 --> s2: confirm [!action_queued]
    s2 --> s2: confirm [action_queued]
    s2 --> s2: decline [mode == 0x20]
    s2 --> s3: frame [close_requested]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Build entries by mode |  | choice | The dialog text and its entries depend on the mode the dispatcher chose. |  |
| Dialog loop |  | normal | Frame mask 0x677c7. The body runs once before the first main_RunFrameLoop call. |  |
| Closed |  | final | d2_DestroyForm. |  |
| Unknown mode |  | final | Form destroyed at once. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Build entries by mode | The request window appears centered over the workshop view. | `request_sent = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_SetForm` `d2_InitWindowBounds` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` | `d2_ConfirmMeisterbrief.c:84` |
| 1 | Build entries by mode | automatic | `mode == 0x20` | Dialog loop | The player does not yet meet the listed level: the text explains this and offers to request anyway or to leave. |  | `io_AppendText` `d2_GetWindowListItem` | `d2_ConfirmMeisterbrief.c:91` |
| 2 | Build entries by mode | automatic | `mode == 0x10` | Dialog loop | The player meets the level: two text lines and a single confirm entry are shown. |  | `io_AppendText` `d2_GetWindowListItem` | `d2_ConfirmMeisterbrief.c:96` |
| 3 | Build entries by mode | automatic |  | Unknown mode | Any other mode has no layout here, so the window is removed again without a loop. |  | `d2_DestroyForm` | `d2_ConfirmMeisterbrief.c:101` |
| 4 | Dialog loop | right-click |  | Dialog loop | A right click leaves the dialog without a request. | `close_requested = 1` |  | `d2_ConfirmMeisterbrief.c:106` |
| 5 | Dialog loop | confirm | `!action_queued` | Dialog loop | No request for this building is pending, so the request is sent. Packet: type 7, actor is the local player, target is the building, field +0x5c is 1, field +0x60 is -1 for an entity type record or the selected room id. Then notice text 0x1939 is shown. | `request_sent = 1`<br>`close_requested = 1` | `he_StartHandlungSearch` `gm_CheckEntityType` `cm_SendCopyEntityData` `io_FormatTextBuffer` `d2_ResetSelectionAndInput` `d2_ShowModalMessageBox` | `d2_ConfirmMeisterbrief.c:116` |
| 6 | Dialog loop | confirm | `action_queued` | Dialog loop | A request for this building is already pending, so the dialog closes without a second packet and without the notice. | `close_requested = 1` | `he_StartHandlungSearch` | `d2_ConfirmMeisterbrief.c:140` |
| 7 | Dialog loop | decline | `mode == 0x20` | Dialog loop | The player chooses the decline entry, which exists only in the two entry layout. | `close_requested = 1` |  | `d2_ConfirmMeisterbrief.c:142` |
| 8 | Dialog loop | frame | `close_requested` | Closed | The request window is removed. |  | `d2_DestroyForm` | `d2_ConfirmMeisterbrief.c:147` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_ConfirmMeisterbrief(building, mode) | The player asked for a Meisterbrief (master craftsman certificate) action in a workshop and must confirm it. |
| `right-click` | Right button released | The player backs out with a right click. |
| `confirm` | First entry clicked | The player clicks the first answer, which agrees to the action and its price. |
| `decline` | Second entry clicked | The player clicks the second answer, which refuses. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop has drawn the screen and read the mouse and keyboard. The dialog now looks at the result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 32 | 16 = 0x10 one entry, 32 = 0x20 two entries | Mode argument. |
| `action_queued` | input | bool | 0 |  | A type 7 action for this building with byte +0xac equal to 0 exists. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested as seen by this loop. |
| `request_sent` | output | bool | 0 |  | cm_SendCopyEntityData was called with the type 7 packet. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ConfirmMeisterbrief` | C source | RELOC | GOLDTL `0x005ceb20` | [`d2_ConfirmMeisterbrief.c`](../../../../src/Develop/Units/d2.v1/d2_ConfirmMeisterbrief.c) |

## Notes

- Same code in GOLD 0x005c2900 and GOLDDETL 0x005b0540 (all RELOC, 593 bytes).

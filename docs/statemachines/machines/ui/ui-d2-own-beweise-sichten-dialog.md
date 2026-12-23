# Own Beweise sichten dialog

Generated from [`data/ui/ui-d2-own-beweise-sichten-dialog.json`](../../data/ui/ui-d2-own-beweise-sichten-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal list of the Beweise (evidence) the local player holds, grouped by accused person. Each person is drawn as a card. Pressing a card opens the evidence details for that person. A right click closes the dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-own-beweise-sichten-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Own Beweise sichten dialog](../../svg/ui/ui-d2-own-beweise-sichten-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Build list" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [count != 0]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: press [card ＞ -1 && card ＜ count]
    s2 --> s2: press
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen and the function has not been called. |  |
| Build list |  | choice | The game gathers the evidence (Beweise) the player holds and groups it by accused person. gm_CollectEntityCrimesByGroup fills ids and two counters per group. Each found record gets a card at y = 10 + i * 0x69 and a right aligned text "%i (%i) %s". |  |
| Dialog loop |  | normal | The player sees one card per accused person with the amount of evidence, and can open the details of any of them. Form privillegien\Beweise_Sichten with scroll buttons, frame mask 0x657c7. |  |
| Closed |  | final | The evidence list is gone and the camera and interface return to normal play. d2_DestroyForm and d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Build list | The player opens the list of evidence they have collected against others. | `close_requested = 0`<br>`empty_text = 0`<br>`details_for = -1` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d2_AddWindowScrollButtons` `gm_CollectEntityCrimesByGroup` `gm_LookupEntityRecordById` `d2_BuildPersonStatusDesc` | `d2_RunOwnBeweiseSichtenDialog.c:189` |
| 1 | Build list | automatic | `count != 0` | Dialog loop | At least one accused person exists. Each gets a card with two counters and a singular or plural word (text 0x1748 or 0x1749). |  | `d2_DrawPersonCard` `d2_CreateRightAlignedText` `d2_SetOverlayAnimation` | `d2_RunOwnBeweiseSichtenDialog.c:212` |
| 2 | Build list | automatic |  | Dialog loop | The player holds no evidence, so the dialog only shows a text saying so. | `empty_text = 1` | `io_AppendText` `d2_SetOverlayAnimation` | `d2_RunOwnBeweiseSichtenDialog.c:231` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player closes the list with the right mouse button. | `close_requested = 1` |  | `d2_RunOwnBeweiseSichtenDialog.c:236` |
| 4 | Dialog loop | press | `card > -1 && card < count` | Dialog loop | The player presses a person card and the detailed evidence against that person opens. | `details_for = card` | `d2_ShowBeweiseDetails` | `d2_RunOwnBeweiseSichtenDialog.c:248` |
| 5 | Dialog loop | press |  | Dialog loop | The player pressed something other than a person card, for example a scroll button; no details open. The pressed element is not a card. |  |  | `d2_RunOwnBeweiseSichtenDialog.c:241` |
| 6 | Dialog loop | frame | `close_requested` | Closed | The player asked to close, so the list window is removed. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunOwnBeweiseSichtenDialog.c:254` |
| 7 | Dialog loop | frame |  | Dialog loop | Nothing closed the list this frame; it stays on screen. |  |  | `d2_RunOwnBeweiseSichtenDialog.c:254` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunOwnBeweiseSichtenDialog(unused) | The game calls the function and the screen or dialog opens. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `press` | Element pressed | The player presses a control in the list. d2_DialogButtonAction is not -1 and no right click happened in this frame. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop has finished: input was read and the screen drawn. The loop reports whether the dialog should stay open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 2 | 0..32 | Number of crime groups whose entity record was found (at most 32). |
| `card` | input | int | 0 | -1..31 | Index of the card whose element id equals d2_CurrentElementId, or -1 when the pressed element is no card. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `empty_text` | output | bool | 0 |  | Text 0x1741 was shown because no group was found. |
| `details_for` | output | int | -1 |  | Card index last passed to d2_ShowBeweiseDetails. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunOwnBeweiseSichtenDialog` | C source | RELOC | GOLDTL `0x005c0020` | [`d2_RunOwnBeweiseSichtenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunOwnBeweiseSichtenDialog.c) |

## Notes

- d2_DialogButtonAction is not reset inside the loop by this function. Whether main_RunFrameLoop resets it each frame is not shown in this file.

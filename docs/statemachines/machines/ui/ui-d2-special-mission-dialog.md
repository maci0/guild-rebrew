# Special mission dialog

Generated from [`data/ui/ui-d2-special-mission-dialog.json`](../../data/ui/ui-d2-special-mission-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal text dialog for a special mission. It shows text 0x1b99 'Continue without assignment' and one button, text 0x7d 'Continue' (both read from the game's text data) and closes on a right click or when d2_DialogButtonAction is 2.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-special-mission-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Special mission dialog](../../svg/ui/ui-d2-special-mission-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s1: button-2
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Dialog loop |  | normal | The player reads text 0x1b99, 'Continue without assignment', the same text as the second button of ui-d2-mission-dialog, and can only dismiss it. Form special_mission. The frame mask is the caller's flags with bit 0x80 added. |  |
| Closed |  | final | The notice is gone and the form is freed. d2_DestroyForm. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The notice form is loaded and filled with the mission text and its button. | `close_requested = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` | `d2_RunSpecialMissionDialog.c:26` |
| 1 | Dialog loop | right-click |  | Dialog loop | The player dismisses the notice with the right mouse button. | `close_requested = 1` |  | `d2_RunSpecialMissionDialog.c:36` |
| 2 | Dialog loop | button-2 |  | Dialog loop | The player dismisses the notice with its button. | `close_requested = 1` |  | `d2_RunSpecialMissionDialog.c:39` |
| 3 | Dialog loop | frame | `close_requested` | Closed | The notice closes after the player dismissed it. |  | `d2_DestroyForm` | `d2_RunSpecialMissionDialog.c:43` |
| 4 | Dialog loop | frame |  | Dialog loop | Nothing was decided this frame; the dialog stays on screen. |  |  | `d2_RunSpecialMissionDialog.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSpecialMissionDialog(flags) | The game shows the special mission notice. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `button-2` | d2_DialogButtonAction == 2 | The player presses the single button of the notice (text 0x7d, 'Continue'). |
| `frame` | main_RunFrameLoop returns | Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSpecialMissionDialog` | C source | RELOC | GOLDTL `0x004b5a80` | [`d2_RunSpecialMissionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSpecialMissionDialog.c) |

## Notes

- The loop tests main_RunFrameLoop before the first input check, so a 0 return on the first frame closes the dialog without reading input.
- Addresses: GOLD 0x004b58b0, GOLDDE 0x004b58b0, GOLDTL 0x004b5a80 and GOLDDETL 0x004a3d10.

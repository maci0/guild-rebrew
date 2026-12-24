# Mission assignment dialog

Generated from [`data/ui/ui-d2-mission-assignment-dialog.json`](../../data/ui/ui-d2-mission-assignment-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows one mission order (Auftrag, form special\mission) with its text and plays the matching voice sample _AUFTRAEGE_VERGABE_HS_nn. The first button accepts, the second button or a right click declines.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-mission-assignment-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Mission assignment dialog](../../svg/ui/ui-d2-mission-assignment-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: accept
    s1 --> s1: decline
    s1 --> s2: frame [close_requested]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Dialog loop |  | normal | Frame mask is the context argument. |  |
| Closed |  | final | The order sheet is gone. The caller learns whether the player took the mission. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | Text id is spec +8 plus 1. Buttons are texts 0x7d and 0x7e. | `result = 0`<br>`close_requested = 0`<br>`voice_stopped = 0` | `gm_LookupMissionSpec` `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d3snd_PlaySoundEffect` | `d2_ShowMissionBriefingDialog.c:37` |
| 1 | Dialog loop | accept |  | Dialog loop | The player accepts the mission order. | `result = 1`<br>`close_requested = 1` |  | `d2_ShowMissionBriefingDialog.c:52` |
| 2 | Dialog loop | decline |  | Dialog loop | The player refuses the mission order. | `close_requested = 1` |  | `d2_ShowMissionBriefingDialog.c:49` |
| 3 | Dialog loop | frame | `close_requested` | Closed | The sheet is removed. If the spoken briefing is still playing it is faded out. | `voice_stopped = voice_playing` | `d2_DestroyForm` `sb_CheckVoicePlaying` `sb_StopVoice` | `d2_ShowMissionBriefingDialog.c:57` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_ShowMissionBriefingDialog(key, context) | A mission is offered to the player and must be accepted or refused. |
| `accept` | Button action 0 | The player presses the accept button and takes the mission. |
| `decline` | Right button released or button action 1 | The player refuses with a right click or the decline button. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop has drawn the screen and read the mouse and keyboard. The dialog now looks at the result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `voice_playing` | input | bool | 1 |  | sb_CheckVoicePlaying(sound) after the loop. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested as seen by this loop. |
| `result` | output | int | 0 |  | Return value: 1 accepted, 0 declined. |
| `voice_stopped` | output | bool | 0 |  | sb_StopVoice(sound, 0x19) was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowMissionBriefingDialog` | C source | RELOC | GOLD `0x004b3d50` | [`d2_ShowMissionBriefingDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowMissionBriefingDialog.c) |

## Notes

- Addresses: GOLD 0x004b3d50, GOLDDE 0x004b3d50, GOLDTL 0x004b3ec0 and GOLDDETL 0x004a21b0.

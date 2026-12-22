# Tutorial main dialog: open and wait for continue

Generated from [`data/ui/ui-d2-tutorial-main-dialog.json`](../../data/ui/ui-d2-tutorial-main-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

The tutorial explains each step in a popup with spoken text and a continue button. d2_OpenTutorialMainDialog creates the popup once, d2_PollTutorialVoiceDone is polled every frame and reports when the player pressed continue or Enter, stopping the voice.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-main-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Tutorial main dialog: open and wait for continue](../../svg/ui/ui-d2-tutorial-main-dialog.svg)

```mermaid
stateDiagram-v2
    state "No tutorial popup" as s0
    state "Create the popup" as s1
    state "Popup shown, waiting" as s2
    state "Player continued" as s3
    [*] --> s0
    s0 --> s0: open [!has_tutor]
    s0 --> s1: open
    s1 --> s0: [!popup_created]
    s1 --> s2
    s2 --> s2: open
    s0 --> s0: poll
    s2 --> s2: poll
    s2 --> s3: continue-button [tutorial_hud]
    s2 --> s2: continue-button
    s2 --> s3: enter-key [tutorial_hud]
    s2 --> s2: enter-key
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No tutorial popup |  | initial | The tutorial shows no explanation. The popup field of the owner object is 0. |  |
| Create the popup |  | choice | The popup is created from form tutorial\main with element id 0x5ec. |  |
| Popup shown, waiting |  | normal | The player reads or hears the explanation. A continue button (text 0x7d) sits at the bottom. |  |
| Player continued |  | final | The poll returned 1. d2_StepTutorialStateMachine (states 2 and 3) moves to the next tutorial step. Neither function removes the popup: owner field +0x74 stays set and later steps poll the same popup again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No tutorial popup | open | `!has_tutor` | No tutorial popup | The tutorial is not running, so there is nothing to attach a popup to. | `ret = -4` |  | `d2_OpenTutorialMainDialog.c:25` |
| 1 | No tutorial popup | open |  | Create the popup | The tutorial asks for its explanation popup. |  | `d2_CreateActionPopupSlot` | `d2_OpenTutorialMainDialog.c:30` |
| 2 | Create the popup | automatic | `!popup_created` | No tutorial popup | The popup could not be created. The script gets -1. | `ret = -1` |  | `d2_OpenTutorialMainDialog.c:33` |
| 3 | Create the popup | automatic |  | Popup shown, waiting | The popup is centered on screen and the continue button is added and remembered. | `ret = 0` | `d2_CenterForm` `d2_CenterDialogWindows` `d2_InitWindowBounds` `d2_GetWindowListItem` | `d2_OpenTutorialMainDialog.c:42` |
| 4 | Popup shown, waiting | open |  | Popup shown, waiting | A popup is already shown. A second one is refused. | `ret = -4` |  | `d2_OpenTutorialMainDialog.c:28` |
| 5 | No tutorial popup | poll |  | No tutorial popup | There is no popup to wait for. | `ret = -4` |  | `d2_PollTutorialVoiceDone.c:22` |
| 6 | Popup shown, waiting | poll |  | Popup shown, waiting | Nothing was pressed, or another HUD than the tutorial HUD is active. The script keeps waiting. | `ret = 0` |  | `d2_PollTutorialVoiceDone.c:47` |
| 7 | Popup shown, waiting | continue-button | `tutorial_hud` | Player continued | The player clicked continue. A voice line that is still playing is cut off. | `ret = 1` | `sb_CheckVoicePlaying` `sb_StopVoice` | `d2_PollTutorialVoiceDone.c:34` |
| 8 | Popup shown, waiting | continue-button |  | Popup shown, waiting | The click came while another HUD is active and is ignored. | `ret = 0` |  | `d2_PollTutorialVoiceDone.c:47` |
| 9 | Popup shown, waiting | enter-key | `tutorial_hud` | Player continued | The player pressed Enter instead of clicking. A voice line that is still playing is cut off. | `ret = 1` | `sb_CheckVoicePlaying` `sb_StopVoice` | `d2_PollTutorialVoiceDone.c:44` |
| 10 | Popup shown, waiting | enter-key |  | Popup shown, waiting | Enter was pressed while another HUD is active and is ignored. | `ret = 0` |  | `d2_PollTutorialVoiceDone.c:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_OpenTutorialMainDialog() | The tutorial script wants to show the next explanation. |
| `poll` | d2_PollTutorialVoiceDone() without input | Frame poll while nothing was pressed. |
| `continue-button` | Continue button pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the stored continue button (d2_TutorialState[8]). |
| `enter-key` | Enter key | No button action this frame and io_LastKeyScancode is 0x1c. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_tutor` | input | bool | 1 |  | d2_TutorialState[7], the tutorial's popup owner object, is not null. |
| `popup_created` | input | bool | 1 |  | d2_CreateActionPopupSlot filled the owner's popup field +0x74. |
| `tutorial_hud` | input | bool | 1 |  | The active HUD slot exists and its first byte is 0x87, the tutorial HUD id. |
| `voice_active` | input | bool | 0 |  | d2_TutorialState[5] holds a voice handle. |
| `ret` | output | int | 0 | 0 = opened, or still waiting, 1 = player continued, -4 = wrong state for this call, -1 = popup could not be created | Return value of the last call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenTutorialMainDialog` | C source | RELOC | GOLDTL `0x0057ffd0` | [`d2_OpenTutorialMainDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenTutorialMainDialog.c) |
| `d2_PollTutorialVoiceDone` | C source | RELOC | GOLDTL `0x00580290` | [`d2_PollTutorialVoiceDone.c`](../../../../src/Develop/Units/d2.v1/d2_PollTutorialVoiceDone.c) |

## Notes

- A button action on another element than the continue button returns 0, also when Enter is down in the same frame (the key is only read when there is no button action, line 36).

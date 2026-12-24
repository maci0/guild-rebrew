# Character actions HUD

Generated from [`data/ui/ui-d2-character-actions-hud.json`](../../data/ui/ui-d2-character-actions-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Residence rooms](map-ui-residence.md)

Menu loop for the own character's action contacts. The tutorial state decides which contacts are registered each frame; a click opens the matching dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-character-actions-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 10 | 16 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Character actions HUD](../../svg/ui/ui-d2-character-actions-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunTalenteDialog(e, mode, 0)" as s2
    state "d2_RunTalenteDialog(e, mode, 1)" as s3
    state "d2_RunOwnBeweiseSichtenDialog" as s4
    state "d2_RunMeisterpruefungDialog" as s5
    state "d2_OpenSpionageTargetPicker" as s6
    state "d2_ShowWeinkellerDialog" as s7
    state "d2_ShowGeliebteDialog" as s8
    state "Loop ended" as s9
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-verhandeln [tutorial_action8]
    s1 --> s3: click-handwerk [tutorial_action8]
    s1 --> s4: click-beweisbuch [tutorial_inactive]
    s1 --> s5: click-spionage [tutorial_inactive]
    s1 --> s6: click-meisterpruefung [tutorial_inactive]
    s1 --> s7: click-selbstmord [tutorial_inactive]
    s1 --> s8: key-x [debug_keys]
    s2 --> s1: sub-closed
    s3 --> s1: sub-closed
    s4 --> s1: sub-closed
    s5 --> s1: sub-closed
    s6 --> s1: sub-closed
    s7 --> s1: sub-closed
    s8 --> s1: sub-closed
    s1 --> s9: leave
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_RunTalenteDialog(e, mode, 0) |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunTalenteDialog(e, mode, 1) |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunOwnBeweiseSichtenDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunMeisterpruefungDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenSpionageTargetPicker |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowWeinkellerDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowGeliebteDialog |  | normal | Debug hotkey path. |  |
| Loop ended |  | final | The player has left the menu of actions for the own character. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunCharacterActionsHud:11` |
| 1 | Menu loop | click-verhandeln | `tutorial_action8` | d2_RunTalenteDialog(e, mode, 0) | The player clicks this contact in the room and its dialog opens. |  | `d2_RunTalenteDialog(e, mode, 0)` | `d2_RunCharacterActionsHud:33` |
| 2 | Menu loop | click-handwerk | `tutorial_action8` | d2_RunTalenteDialog(e, mode, 1) | The player clicks this contact in the room and its dialog opens. |  | `d2_RunTalenteDialog(e, mode, 1)` | `d2_RunCharacterActionsHud:36` |
| 3 | Menu loop | click-beweisbuch | `tutorial_inactive` | d2_RunOwnBeweiseSichtenDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunOwnBeweiseSichtenDialog` | `d2_RunCharacterActionsHud:39` |
| 4 | Menu loop | click-spionage | `tutorial_inactive` | d2_RunMeisterpruefungDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunMeisterpruefungDialog` | `d2_RunCharacterActionsHud:42` |
| 5 | Menu loop | click-meisterpruefung | `tutorial_inactive` | d2_OpenSpionageTargetPicker | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenSpionageTargetPicker` | `d2_RunCharacterActionsHud:45` |
| 6 | Menu loop | click-selbstmord | `tutorial_inactive` | d2_ShowWeinkellerDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowWeinkellerDialog` | `d2_RunCharacterActionsHud:48` |
| 7 | Menu loop | key-x | `debug_keys` | d2_ShowGeliebteDialog | Only tested in a frame without a clicked object. |  | `d2_ShowGeliebteDialog` | `d2_RunCharacterActionsHud:51` |
| 8 | d2_RunTalenteDialog(e, mode, 0) | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCharacterActionsHud:11` |
| 9 | d2_RunTalenteDialog(e, mode, 1) | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCharacterActionsHud:11` |
| 10 | d2_RunOwnBeweiseSichtenDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCharacterActionsHud:11` |
| 11 | d2_RunMeisterpruefungDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCharacterActionsHud:11` |
| 12 | d2_OpenSpionageTargetPicker | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCharacterActionsHud:11` |
| 13 | d2_ShowWeinkellerDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCharacterActionsHud:11` |
| 14 | d2_ShowGeliebteDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCharacterActionsHud:11` |
| 15 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunCharacterActionsHud:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCharacterActionsHud(e, mode) | The menu function is called. |
| `click-verhandeln` | Click contact_VERHANDELN | The player clicks the room object registered under this contact name. |
| `click-handwerk` | Click contact_HANDWERKSKUNST | The player clicks the room object registered under this contact name. |
| `click-beweisbuch` | Click contact_BEWEISBUCH | The player clicks the room object registered under this contact name. |
| `click-spionage` | Click contact_SPIONAGE | The player clicks the room object registered under this contact name. |
| `click-meisterpruefung` | Click contact_MEISTERPRUEFUNG | The player clicks the room object registered under this contact name. |
| `click-selbstmord` | Click contact_SELBSTMORD | The player clicks the room object registered under this contact name. |
| `key-x` | Key scancode 0x2d | A debug key is pressed. Scancode 0x2d is the X key on a PC keyboard. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutorial_action8` | input | bool | 1 |  | d2_IsTutorialActionAllowed(8) == 1. |
| `tutorial_inactive` | input | bool | 1 |  | d2_IsTutorialInactive() == 1. |
| `debug_keys` | input | bool | 0 |  | main_DebugHotkeysEnabled. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCharacterActionsHud` | C source | RELOC | GOLDTL `0x005a07c0` | [`d2_RunCharacterActionsHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunCharacterActionsHud.c) |

## Notes

- The callee names follow the current C names. The SPIONAGE handle routes to d2_RunMeisterpruefungDialog and the MEISTERPRUEFUNG handle to d2_OpenSpionageTargetPicker (d2_RunCharacterActionsHud:44-46); either the handle variables or the callee names are swapped in the reconstruction.
- The SELBSTMORD handle is not reset when the tutorial is active (d2_RunCharacterActionsHud:26-30), so it keeps its last value, and it is uninitialised if the tutorial is active from the first frame. A click on a SELBSTMORD object registered in an earlier frame therefore still opens its dialog; the guard models only the current tutorial state.

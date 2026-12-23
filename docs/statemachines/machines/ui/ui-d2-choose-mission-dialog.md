# New game: mission list

Generated from [`data/ui/ui-d2-choose-mission-dialog.json`](../../data/ui/ui-d2-choose-mission-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [New game: choose city](ui-d2-choose-city-dialog.md) / [New game: history wizard](ui-d2-choose-history-dialog.md)

Radio list of the free game and the missions. Accept on a mission calls d2_ChooseMission; the dialog closes once a result other than 0xff exists.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-mission-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![New game: mission list](../../svg/ui/ui-d2-choose-mission-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "List shown" as s1
    state "Which item?" as s2
    state "Returned a mission result" as s3
    state "Returned 0xff" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-accept
    s2 --> s3: [option == 0]
    s2 --> s3: [mission_ret != 0xff]
    s2 --> s1
    s1 --> s4: click-cancel
    s1 --> s4: key-esc
    s1 --> s4: right-click
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| List shown |  | normal | Form Menu\CHOOSEHISTORY with texts 0x1ac5 and 0x1ac7 to 0x1acc. |  |
| Which item? |  | choice | Looks at which list entry was confirmed. |  |
| Returned a mission result |  | final | A free game or a mission is selected. |  |
| Returned 0xff |  | final | The player went back without choosing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | List shown | The game calls the function, which starts this dialog. | `ret = 0` | `d2_LoadForm` `d2_CreateRadioGroup` `d2_AddToRadioGroup` | `d2_RunChooseMissionDialog.c:39` |
| 1 | List shown | click-accept |  | Which item? | The player confirms the highlighted entry. |  |  | `d2_RunChooseMissionDialog.c:61` |
| 2 | Which item? | automatic | `option == 0` | Returned a mission result | The player chose the free game without a mission. | `mission_index = -1`<br>`ret = 0` |  | `d2_RunChooseMissionDialog.c:63` |
| 3 | Which item? | automatic | `mission_ret != 0xff` | Returned a mission result | The player chose a mission and confirmed its description. | `mission_index = option - 1`<br>`ret = mission_ret` | `d2_SelectRadioGroup` `d2_ChooseMission` | `d2_RunChooseMissionDialog.c:87` |
| 4 | Which item? | automatic |  | List shown | The mission dialog was left without a choice; the list stays open with the free game item selected, because d2_SelectRadioGroup(lst, 0) runs before d2_ChooseMission. | `mission_index = option - 1`<br>`ret = 0xff` | `d2_SelectRadioGroup` `d2_ChooseMission` | `d2_RunChooseMissionDialog.c:89` |
| 5 | List shown | click-cancel |  | Returned 0xff | The player presses the cancel button. | `ret = 0xff` |  | `d2_RunChooseMissionDialog.c:57` |
| 6 | List shown | key-esc |  | Returned 0xff | The player presses Esc to leave the dialog. | `ret = 0xff` |  | `d2_RunChooseMissionDialog.c:57` |
| 7 | List shown | right-click |  | Returned 0xff | The player right clicks, which dismisses the dialog. | `ret = 0xff` |  | `d2_RunChooseMissionDialog.c:57` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseMissionDialog() | The game calls this function. |
| `click-accept` | Accept (action 2) | The player presses the accept button. d2_DialogButtonAction is 2 (0 in the GOLD build). |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `option` | input | int | 0 | 0..6 | List item under d2_CurrentElementId: 0 free game, 1 to 5 missions, 6 the extra item shown with more than one player. |
| `mission_ret` | input | int | 1 |  | d2_ChooseMission result. 0xff means the player backed out. |
| `mission_index` | output | int | -1 |  | gm_SelectedMissionIndex. |
| `ret` | output | int | 0 |  | Return value. 0xff means cancelled. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseMissionDialog` | C source | RELOC | GOLDTL `0x004b41b0` | [`d2_RunChooseMissionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseMissionDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The loop passes main_LoopFlags unchanged to main_RunFrameLoop.
- The file also holds 63138 bytes of layout padding data after the function; it is not code.
- d2_RunChooseHistoryLevelDialog registers this function's address as its frame loop key.

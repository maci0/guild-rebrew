# Next mission level dialog

Generated from [`data/ui/ui-d2-choose-history-level-dialog.json`](../../data/ui/ui-d2-choose-history-level-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shown by d2_FinishHistoryMissionDialog after a mission. Lists the free game, five mission levels and a back item; levels up to the reached one are disabled. Picking a level runs d2_ChooseMission.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-history-level-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Next mission level dialog](../../svg/ui/ui-d2-choose-history-level-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Levels shown" as s1
    state "Which item?" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-accept
    s2 --> s3: [option == 6]
    s2 --> s3: [option == 0]
    s2 --> s3: [mission_ret != 0 && mission_ret != 0xff]
    s2 --> s1
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Levels shown |  | normal | Text 0x1b9f. The radio group preselects the first enabled level, or the free game when n > 4. |  |
| Which item? |  | choice | Looks at which list entry was confirmed. |  |
| Returned |  | final | The caller learns which game follows the finished mission. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Levels shown | The game calls the function, which starts this dialog. | `ret = 0` | `d2_LoadForm` `d2_CreateRadioGroup` `d2_SetElementEnabled` `d2_SelectRadioGroup` | `d2_RunChooseHistoryLevelDialog.c:153` |
| 1 | Levels shown | click-accept |  | Which item? | The player confirms the highlighted entry. |  |  | `d2_RunChooseHistoryLevelDialog.c:190` |
| 2 | Which item? | automatic | `option == 6` | Returned | The player chose to go back. | `mission_index = -1`<br>`ret = 0xff` |  | `d2_RunChooseHistoryLevelDialog.c:191` |
| 3 | Which item? | automatic | `option == 0` | Returned | The player continues as a free game. | `mission_index = -1`<br>`ret = 0` |  | `d2_RunChooseHistoryLevelDialog.c:196` |
| 4 | Which item? | automatic | `mission_ret != 0 && mission_ret != 0xff` | Returned | The player chose a mission level and confirmed it. | `mission_index = option - 1`<br>`ret = mission_ret` | `d2_SelectRadioGroup` `d2_ChooseMission` | `d2_RunChooseHistoryLevelDialog.c:218` |
| 5 | Which item? | automatic |  | Levels shown | The mission was not confirmed, so the list stays, now with the free game item selected (d2_SelectRadioGroup(list, 0) runs before d2_ChooseMission). | `mission_index = option - 1`<br>`ret = mission_ret` | `d2_SelectRadioGroup` `d2_ChooseMission` | `d2_RunChooseHistoryLevelDialog.c:219` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseHistoryLevelDialog(n) | The game calls this function. |
| `click-accept` | Accept (action 2) | The player presses the accept button. d2_DialogButtonAction is 2 (0 in the GOLD build). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | input | int | 0 | 0..5 | Argument: levels 1 to n are disabled (n > 4 disables all five). |
| `option` | input | int | 1 | 0..6 | List item under d2_CurrentElementId: 0 free game, 1 to 5 levels, 6 back. |
| `mission_ret` | input | int | 1 |  | d2_ChooseMission result. |
| `mission_index` | output | int | -1 |  | gm_SelectedMissionIndex. |
| `ret` | output | int | 0 |  | Return value: 0xff for back. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseHistoryLevelDialog` | C source | RELOC | GOLDTL `0x004b43f0` | [`d2_RunChooseHistoryLevelDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseHistoryLevelDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- No right click, Esc or cancel handling exists in this loop.
- The frame loop key is the address of d2_RunChooseMissionDialog, not of this function (lines 70 and 107).
- The simulator does not block disabled items; the game disables their controls with d2_SetElementEnabled.
- GOLD body GOLD.d2_RunChooseHistoryLevelDialog.c (GOLD 0x004b4280, no match status) was compared with GOLD native code: the same flow, with accept action 0 (test eax, eax at 0x004b43f4), d2_SetElementEnabledVisibility instead of d2_SetElementEnabled, d2_FreeWindowSlot instead of d2_DestroyForm and the loop key 0x4b4040 (d2_RunChooseMissionDialogGold).

# Mission pick with multiplayer warning

Generated from [`data/ui/ui-d2-choose-mission-warning.json`](../../data/ui/ui-d2-choose-mission-warning.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Seeds the random generator, picks a random mission entry for the selected mission index and, with more than one player, asks for confirmation. An accepted pick opens the mission description.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-mission-warning)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 6 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Mission pick with multiplayer warning](../../svg/ui/ui-d2-choose-mission-warning.svg)

```mermaid
stateDiagram-v2
    state "Not called" as s0
    state "More than one player?" as s1
    state "Warning shown" as s2
    state "Mission picked?" as s3
    state "Mission description shown, returned entry" as s4
    state "Returned 0" as s5
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [players ＞ 1]
    s1 --> s3
    s2 --> s3: click-accept
    s2 --> s3: click-cancel
    s2 --> s3: right-click
    s3 --> s4: [ret != 0]
    s3 --> s5
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| More than one player? |  | choice | A multiplayer game needs a confirmation first. |  |
| Warning shown |  | normal | Form Menu\GET_MISSION_WARNING with texts 0x1adc and 0x1add. |  |
| Mission picked? |  | choice | Checks whether a mission is still selected. |  |
| Mission description shown, returned entry |  | final | The mission description was shown to the player. |  |
| Returned 0 |  | final | No mission is active. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | More than one player? | The game calls the function, which starts this dialog. | `ret = picked` | `timeGetTime` `gm_PickRandomMissionEntry` | `d2_RunChooseMissionWarning.c:23` |
| 1 | More than one player? | automatic | `players > 1` | Warning shown | Several players take part, so the warning appears. |  | `d2_LoadForm` `d2_CenterDialogWindows` | `d2_RunChooseMissionWarning.c:25` |
| 2 | More than one player? | automatic |  | Mission picked? | A single player needs no warning. |  |  | `d2_RunChooseMissionWarning.c:48` |
| 3 | Warning shown | click-accept |  | Mission picked? | The player accepts the mission for all players. |  | `d2_DestroyForm` | `d2_RunChooseMissionWarning.c:32` |
| 4 | Warning shown | click-cancel |  | Mission picked? | The player presses the cancel button. | `ret = 0` | `d2_DestroyForm` | `d2_RunChooseMissionWarning.c:35` |
| 5 | Warning shown | right-click |  | Mission picked? | The player right clicks, which dismisses the dialog. | `ret = 0` | `d2_DestroyForm` | `d2_RunChooseMissionWarning.c:39` |
| 6 | Mission picked? | automatic | `ret != 0` | Mission description shown, returned entry | A mission was drawn, so its description is shown. |  | `d2_ShowMissionSpecDialog` | `d2_RunChooseMissionWarning.c:49` |
| 7 | Mission picked? | automatic |  | Returned 0 | No mission was drawn or the player declined. |  |  | `d2_RunChooseMissionWarning.c:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseMissionWarning() | The game calls this function. |
| `click-accept` | Accept (action 2) | The player presses the accept button. d2_DialogButtonAction is 2 (0 in the GOLD build). |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `players` | input | int | 2 | 1..8 | gm_PlayerCount. |
| `picked` | input | int | 1 |  | gm_PickRandomMissionEntry(gm_SelectedMissionIndex) result. |
| `ret` | output | int | 0 |  | Return value, also stored in g_7e242c. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseMissionWarning` | C source | RELOC | GOLDTL `0x0053cf30` | [`d2_RunChooseMissionWarning.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseMissionWarning.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Only GoldTL has this function (0x0053cf30).
- Loop flags 0xc6.

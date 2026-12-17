# History mission end dialog

Generated from [`data/ui/ui-d2-active-history-mission-dialog.json`](../../data/ui/ui-d2-active-history-mission-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

Shown after a history mission briefing. Three list entries: take a random follow up mission, continue without one, or end the game (main_ExitToGameLoop sets main_ExitGameLoopFlag and returns to the frame handler of main_RunGameLoop). Each choice sends system message 10 and waits for the command.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-active-history-mission-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![History mission end dialog](../../svg/ui/ui-d2-active-history-mission-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Mission briefing dialog" as s1
    state "Choice dialog open" as s2
    state "Tear down and continue" as s3
    state "Returned" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2
    s2 --> s2: choice-1
    s2 --> s2: choice-2
    s2 --> s2: choice-3
    s2 --> s3: [close_requested]
    s3 --> s4: [changed]
    s3 --> s4: [arena_done]
    s3 --> s4
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Mission briefing dialog |  | choice | d2_RunMissionBriefingDialog(spec, (mode & ~9) \| 0x100) runs first. |  |
| Choice dialog open |  | normal | The player sees three choices after a finished history mission: take a new random mission, play on without one, or leave the game. |  |
| Tear down and continue |  | choice | The choice dialog is gone. What happens next depends on the choice the player made. |  |
| Returned |  | final | The voice bank d2_HistoryMissionVoiceBank is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Mission briefing dialog | A history mission ended. All pending mission jobs are cleared and the mission's closing briefing is shown first. |  | `gm_LookupMissionSpec` `d2_RunMissionBriefingDialog` | `d2_RunActiveHistoryMissionDialog.c:64` |
| 1 | Mission briefing dialog | automatic |  | Choice dialog open | The briefing text was read and closed. The three choice dialog appears. |  | `d2_LoadForm` `d2_GetWindowListItem` | `d2_RunActiveHistoryMissionDialog.c:70` |
| 2 | Choice dialog open | choice-1 |  | Choice dialog open | The player takes a follow up mission. A random mission job is created, the server is told and the game waits for the reply. | `changed = 1`<br>`close_requested = 1` | `gm_AllocRandomMissionJob` `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_RunActiveHistoryMissionDialog.c:81` |
| 3 | Choice dialog open | choice-2 |  | Choice dialog open | The player continues without a mission. The selected mission is cleared, the server is told and the game waits for the reply. | `close_requested = 1` | `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_RunActiveHistoryMissionDialog.c:93` |
| 4 | Choice dialog open | choice-3 |  | Choice dialog open | The player ends the session. The selected mission is cleared, the server is told with the end flag set and the game waits for the reply. | `arena_done = 1`<br>`close_requested = 1` | `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_RunActiveHistoryMissionDialog.c:104` |
| 5 | Choice dialog open | automatic | `close_requested` | Tear down and continue | A choice was made, so the choice dialog is removed from the screen. |  | `d2_DestroyForm` | `d2_RunActiveHistoryMissionDialog.c:117` |
| 6 | Tear down and continue | automatic | `changed` | Returned | A follow up mission was taken. Its mission description dialog is shown next, then the mission voice samples are freed. | `outcome = 1` | `d2_ShowMissionSpecDialog` `sb_ReleaseSampleBank` | `d2_RunActiveHistoryMissionDialog.c:119` |
| 7 | Tear down and continue | automatic | `arena_done` | Returned | The player chose to leave. main_ExitToGameLoop sets main_ExitGameLoopFlag so the game loop ends, and the mission voice samples are freed. | `outcome = 2` | `main_ExitToGameLoop` `sb_ReleaseSampleBank` | `d2_RunActiveHistoryMissionDialog.c:122` |
| 8 | Tear down and continue | automatic |  | Returned | The player plays on without a mission. Only the mission voice samples are freed. |  | `sb_ReleaseSampleBank` | `d2_RunActiveHistoryMissionDialog.c:125` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunActiveHistoryMissionDialog(mode) | Another part of the game calls this function, which starts the dialog or menu. |
| `choice-1` | First entry pressed | Text 0x1b98. |
| `choice-2` | Second entry pressed | Text 0x1b99. |
| `choice-3` | Third entry pressed | Text 0x1b9a. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `changed` | internal | bool | 0 |  | A follow up mission job was allocated. |
| `arena_done` | internal | bool | 0 |  | The player took the third choice, which ends the game loop. |
| `outcome` | output | int | 0 | 0 = nothing, 1 = d2_ShowMissionSpecDialog, 2 = main_ExitToGameLoop | What the game does after the choice dialog is gone. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunActiveHistoryMissionDialog` | C source | RELOC | GOLDTL `0x004b5b40` | [`d2_RunActiveHistoryMissionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunActiveHistoryMissionDialog.c) |

## Notes

- The dialog has no right click exit. The frame loop runs with flags | 0x80.

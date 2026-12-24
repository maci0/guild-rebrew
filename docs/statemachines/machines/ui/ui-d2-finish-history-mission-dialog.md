# History mission wrap up

Generated from [`data/ui/ui-d2-finish-history-mission-dialog.json`](../../data/ui/ui-d2-finish-history-mission-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Runs when the local player's history mission job ends. It shows the mission debriefing and the outro movie, then lets the player choose how to go on: play on without a mission, quit to the main loop, or take the next mission level. The choice is reported to the game with system message 10.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-finish-history-mission-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![History mission wrap up](../../svg/ui/ui-d2-finish-history-mission-dialog.svg)

```mermaid
stateDiagram-v2
    state "Mission running" as s0
    state "Debriefing and outro" as s1
    state "Choose how to continue" as s2
    state "Act on the choice" as s3
    state "Game continues" as s4
    state "Game left" as s5
    [*] --> s0
    s0 --> s1: finish
    s1 --> s2: next
    s2 --> s3: next
    s3 --> s4: [choice == 0]
    s3 --> s5: [choice == 0xff]
    s3 --> s4
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Mission running |  | initial | The player's mission job is still active. |  |
| Debriefing and outro |  | normal | The finished job is removed from the job table, the debriefing dialog for its mission is shown and the outro movie plays. |  |
| Choose how to continue |  | normal | The level choice dialog offers the next mission level, free play or quitting. | [Next mission level dialog](ui-d2-choose-history-level-dialog.md) |
| Act on the choice |  | choice | The dialog result is 0, 0xff or a level number. |  |
| Game continues |  | final | The game goes on, with or without a new mission job. |  |
| Game left |  | final | Control jumps out to the outer game loop. The session ends for this player. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mission running | finish |  | Debriefing and outro | The mission ended. The frame mask for the following dialogs gets mask 9 cleared and mask 0x100 set. If no job of the local player is found in the job table (0x004b6326), nothing is removed, the debriefing gets a null mission spec and the level dialog is offered level -1 instead of the finished level plus one. | `quit = 0`<br>`new_job = 0` | `gm_LookupMissionSpec` `d2_RunMissionBriefingDialog` `main_PlayOutroMovie` | `0x004b633a` |
| 1 | Debriefing and outro | next |  | Choose how to continue | After the movie the player is asked what to do next. The offered level is the finished level plus one. |  | `d2_RunChooseHistoryLevelDialog` | `0x004b636e` |
| 2 | Choose how to continue | next |  | Act on the choice | The player chose how to go on after the mission: next level, free play or quit. |  |  | `0x004b6378` |
| 3 | Act on the choice | automatic | `choice == 0` | Game continues | Play on without a mission. System message 10 with flag 0 is sent and awaited. | `selected_mission = -1` | `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `0x004b6395` |
| 4 | Act on the choice | automatic | `choice == 0xff` | Game left | Quit. System message 10 with flag 1 is sent and awaited, then the game loop is left. | `selected_mission = -1`<br>`quit = 1` | `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` `main_ExitToGameLoop` | `0x004b63e7` |
| 5 | Act on the choice | automatic |  | Game continues | Take the chosen mission level. A new mission job is created and system message 10 with flag 0 is sent. | `new_job = 1` | `gm_AllocMissionJob` `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `0x004b6425` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `finish` | d2_FinishHistoryMissionDialog(flags) | The game logic found that the local player's history mission is over, won or lost. |
| `next` | Blocking step returns | The dialog or movie that was on screen has ended. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `choice` | input | int | 1 | 0 = 0 play on, 1 = level 1, 2 = level 2, 3 = level 3, 255 = 0xff quit | Return value of d2_RunChooseHistoryLevelDialog. |
| `selected_mission` | output | int | 0 |  | gm_SelectedMissionIndex after the call (0 stands for unchanged). |
| `quit` | output | bool | 0 |  | main_ExitToGameLoop was called. |
| `new_job` | output | bool | 0 |  | gm_AllocMissionJob created the next mission job. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_FinishHistoryMissionDialog` | native disassembly | RELOC | GOLDTL `0x004b62e0` | [`d2_FinishHistoryMissionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_FinishHistoryMissionDialog.c) |

## Notes

- The body has 394 bytes in every client: GOLD 0x004b6110, GOLDDE 0x004b6110, GOLDTL 0x004b62e0 and GOLDDETL 0x004a4570. The three result branches and all calls were read from the GOLDTL listing and match the C body.
- d2_RunMissionDialog (GOLD 0x004b5c20, GOLDDE 0x004b5c20, GOLDTL 0x004b5df0 and GOLDDETL 0x004a4080) shows the three choices as buttons of form special\mission; see ui-d2-mission-dialog.
- Receiver: case 10 of cm_ExSysMessage (GOLDTL native 0x004c975c) acts only if the sender id equals gm_ActiveMissionEntityId (otherwise status 2). It sets gm_ActiveMissionEntityId to -1, and a flag of 1 sets main_ExitGameLoopFlag, so every machine leaves the game loop. When gm_SelectedMissionIndex is 5 it also calls gm_SetFirstMissionJob for the local player with the message dword at +0x20.

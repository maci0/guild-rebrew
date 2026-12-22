# Mission end dialog

Generated from [`data/ui/ui-d2-mission-dialog.json`](../../data/ui/ui-d2-mission-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog shown when the local player's mission job is found in gm_MissionJobs. It clears the job, replays the briefing, then offers up to three buttons: next mission (only for level 0 to 3), back to the game, and quit. After the loop it either allocates the next mission and shows its spec, exits to the game loop, or just returns.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-mission-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Mission end dialog](../../svg/ui/ui-d2-mission-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Scan gm_MissionJobs" as s1
    state "Briefing replay" as s2
    state "Dialog loop" as s3
    state "After loop" as s4
    state "Next mission started" as s5
    state "Exit to game loop" as s6
    state "Closed" as s7
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [job_found]
    s1 --> s2
    s2 --> s3
    s3 --> s3: press-next [level ＞ -1 && level ＜ 4]
    s3 --> s3: press-back
    s3 --> s3: press-quit
    s3 --> s4: frame [close_requested]
    s3 --> s3: frame
    s4 --> s5: [done]
    s4 --> s6: [cancel]
    s4 --> s7
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen and the function has not been called. |  |
| Scan gm_MissionJobs |  | choice | The game looks for the mission job that belongs to the local player, to learn which mission just ended. A found job is zeroed with memset (0x24 bytes). |  |
| Briefing replay |  | choice | The briefing of the finished mission is shown once more before the player decides how to go on. d2_RunMissionBriefingDialog(spec, (flags & ~9) \| 0x100) runs to completion before the form is loaded. |  |
| Dialog loop |  | normal | The player sees the mission result dialog and must choose: take a follow-up mission, keep playing, or leave the game. Form special\mission, frame mask flags \| 0x80. d2_DialogButtonAction is reset to -1 before the loop. |  |
| After loop |  | choice | The dialog window is gone and the game acts on the player's choice. d2_DestroyForm has run. |  |
| Next mission started |  | final | A follow-up mission one level higher has been assigned and its description is shown to the player. gm_AllocRandomMissionJob(entity_id, level, 1), sys message 10 with x10 = 0, wait for the command, d2_ShowMissionSpecDialog. |  |
| Exit to game loop |  | final | The player quit, so the running game is left. main_ExitToGameLoop(flags). |  |
| Closed |  | final | The player chose to keep playing; the dialog is gone and the current game goes on without a new mission. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Scan gm_MissionJobs | The game opens the mission result dialog for the local player. | `level = -1`<br>`done = 0`<br>`cancel = 0`<br>`close_requested = 0`<br>`sysmsg_x10 = -1`<br>`outcome = 0` |  | `d2_RunMissionDialog.c:215` |
| 1 | Scan gm_MissionJobs | automatic | `job_found` | Briefing replay | The player's mission job is found. Its level decides whether a follow-up mission can be offered, and the job entry is erased so it is not reported twice. | `level = spec_level + 1` | `gm_LookupMissionSpec` `memset` | `d2_RunMissionDialog.c:223` |
| 2 | Scan gm_MissionJobs | automatic |  | Briefing replay | The player has no mission job on record, so no follow-up mission can be offered. No job: the spec pointer stays 0 and level stays -1. |  |  | `d2_RunMissionDialog.c:221` |
| 3 | Briefing replay | automatic |  | Dialog loop | The briefing is replayed, then the choice dialog appears. Text 0x1b94 is the heading 'Your assignment' with the player's name and the line that the assignment is completed. Texts 0x1b98 'Accept new assignment', 0x1b99 'Continue without assignment' and 0x1b9a 'End Game' label the three buttons (read from the game's text data, keys _M5_MASTER and _M5_SPIEL_ENDE). |  | `d2_RunMissionBriefingDialog` `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `d2_RunMissionDialog.c:230` |
| 4 | Dialog loop | press-next | `level > -1 && level < 4` | Dialog loop | The player accepts a follow-up mission. The dialog closes and the new mission is set up after the loop. | `done = 1`<br>`close_requested = 1` |  | `d2_RunMissionDialog.c:244` |
| 5 | Dialog loop | press-back |  | Dialog loop | The player keeps playing without a new mission. The server is told through system message 10 with x10 = 0; the field's exact meaning is unknown beyond 0 for go on and 1 for quit. Sets gm_SelectedMissionIndex to -1 and blocks on the command queue until the request has a status. | `sysmsg_x10 = 0`<br>`close_requested = 1` | `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_RunMissionDialog.c:248` |
| 6 | Dialog loop | press-quit |  | Dialog loop | The player leaves the game. The server is told through system message 10 with x10 = 1 and the game exits after the dialog closes. | `sysmsg_x10 = 1`<br>`cancel = 1`<br>`close_requested = 1` | `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_RunMissionDialog.c:258` |
| 7 | Dialog loop | frame | `close_requested` | After loop | A choice was made, so the dialog window is removed. |  | `d2_DestroyForm` | `d2_RunMissionDialog.c:270` |
| 8 | Dialog loop | frame |  | Dialog loop | No button was pressed this frame; the dialog stays on screen. |  |  | `d2_RunMissionDialog.c:270` |
| 9 | After loop | automatic | `done` | Next mission started | A random follow-up mission of the next level is allocated for the player, announced to the server and its description is shown. | `sysmsg_x10 = 0`<br>`outcome = 2` | `gm_AllocRandomMissionJob` `cm_RequestSysMessage` `cm_StepCommandQueue` `d2_ShowMissionSpecDialog` | `d2_RunMissionDialog.c:272` |
| 10 | After loop | automatic | `cancel` | Exit to game loop | The player chose to quit, so control returns to the outer game loop. | `outcome = 3` | `main_ExitToGameLoop` | `d2_RunMissionDialog.c:283` |
| 11 | After loop | automatic |  | Closed | The player chose to keep playing; the function returns to the running game. | `outcome = 1` |  | `d2_RunMissionDialog.c:286` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunMissionDialog(flags) | The game calls the function and the screen or dialog opens. |
| `press-next` | 0x1b98 'Accept new assignment' pressed | The player presses the follow-up mission button. It only exists while the finished mission's level allows another one. d2_CurrentElementId equals b_ok. |
| `press-back` | 0x1b99 'Continue without assignment' pressed | The player presses the button that returns to the running game. d2_CurrentElementId equals b_back. |
| `press-quit` | 0x1b9a 'End Game' pressed | The player presses the button that ends the game. d2_CurrentElementId equals b_quit. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop has finished: input was read and the screen drawn. The loop reports whether the dialog should stay open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `job_found` | input | bool | 1 |  | One of the 128 gm_MissionJobs entries has op != 0 and the local player's entity id. |
| `spec_level` | input | int | 0 | 0..5 | Field level of the mission spec returned by gm_LookupMissionSpec. |
| `level` | internal | int | -1 |  | spec_level + 1, or -1 when no job was found. The next mission button exists only for 0 to 3. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `done` | internal | bool | 0 |  | Next mission was chosen. |
| `cancel` | internal | bool | 0 |  | Quit was chosen. |
| `sysmsg_x10` | output | int | -1 | 0 = 0, 1 = 1, -1 = none sent | Field x10 of the last cm_RequestSysMessage(10) request. |
| `outcome` | output | int | 0 | 0 = none, 1 = plain return, 2 = gm_AllocRandomMissionJob and d2_ShowMissionSpecDialog, 3 = main_ExitToGameLoop | What ran after the loop. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMissionDialog` | C source | RELOC | GOLDTL `0x004b5df0` | [`d2_RunMissionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunMissionDialog.c) |

## Notes

- When no job is found the code still calls d2_RunMissionBriefingDialog with a null spec.
- b_ok starts at -1 and is only assigned when level is 0 to 3, so the next mission button cannot match otherwise.
- GOLD.d2_RunMissionDialog.c (GOLD 0x004b5c20) has the same body. Only include order and the cast in the main_ExitToGameLoop call differ.
- The exit condition of main_RunFrameLoop is modeled as d2_DialogCloseRequested being set. The loop can also end for reasons inside main_RunFrameLoop that this file does not show.

# Mission turn end dialog routing

Generated from [`data/ui/ui-d2-mission-turn-end-dialogs.json`](../../data/ui/ui-d2-mission-turn-end-dialogs.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

Picks the dialog shown when a mission ends its turn. main_RunFrameLoop calls d2_HandleMissionTurnEnd once per frame while gm_ActiveMissionEntityId is set in the world HUD. Single player goes to d2_FinishHistoryMissionDialog. In a network game the player who holds the mission gets the mission dialog, every other player gets a briefing; for the history mission (index 5) the other players wait in the special_mission form until the holder has decided, then move on to the follow up dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-mission-turn-end-dialogs)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Mission turn end dialog routing](../../svg/ui/ui-d2-mission-turn-end-dialogs.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Route" as s1
    state "Waiting for holder" as s2
    state "Closing" as s3
    state "Done" as s4
    [*] --> s0
    s0 --> s1: turn-end
    s1 --> s4: [!online]
    s1 --> s4: [holder && mission == 5]
    s1 --> s4: [holder]
    s1 --> s2: [mission == 5]
    s1 --> s4
    s2 --> s3: frame [!missionActive && exitGame]
    s2 --> s3: frame [!missionActive]
    s2 --> s2: frame
    s2 --> s4: close
    s3 --> s4: close [r == 1]
    s3 --> s4: close [r == 2]
    s3 --> s4: close
    s3 --> s3: frame
    s4 --> s1: turn-end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No mission turn end is being handled. |  |
| Route |  | choice | Decides by network mode, mission holder and mission index which dialog to open. |  |
| Waiting for holder |  | normal | The special_mission form shows the briefing and a message naming the local player while the holder decides. Each frame checks whether the mission has ended. |  |
| Closing |  | normal | The mission ended; the wait form was asked to close and the follow up is stored in r. |  |
| Done |  | normal | The chosen dialog has run and control returns to the frame loop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | turn-end |  | Route | A mission turn ended while the world HUD is shown. |  |  | `d2_HandleMissionTurnEnd:1` |
| 1 | Route | automatic | `!online` | Done | In single player the history mission dialog is finished directly. |  | `d2_FinishHistoryMissionDialog` | `d2_HandleMissionTurnEnd:9` |
| 2 | Route | automatic | `holder && mission == 5` | Done | The holder of the history mission chooses a follow up mission, continues, or leaves. |  | `d2_RunActiveHistoryMissionDialog` | `d2_DispatchMissionDialog:4` |
| 3 | Route | automatic | `holder` | Done | The holder of an ordinary mission gets the mission dialog. |  | `d2_RunMissionDialog` | `d2_DispatchMissionDialog:6` |
| 4 | Route | automatic | `mission == 5` | Waiting for holder | Other players of the history mission see the briefing in the special_mission form and wait (d2_WaitHistoryMissionDialog:9-19). | `r = 0` | `d2_WaitHistoryMissionDialog` `gm_LookupMissionSpec` `d2_LoadForm` `d2_RunMissionBriefingDialog` `io_AppendText` | `d2_DispatchMissionBriefing:4` |
| 5 | Route | automatic |  | Done | Other players of an ordinary mission only see the mission briefing. |  | `d2_ShowMissionDialog` | `d2_DispatchMissionBriefing:6` |
| 6 | Waiting for holder | frame | `!missionActive && exitGame` | Closing | The holder finished and the game is being left, so the follow up is the exit to the game loop. | `r = 3` |  | `d2_WaitHistoryMissionDialog:23` |
| 7 | Waiting for holder | frame | `!missionActive` | Closing | The holder finished. If the history mission is still selected the follow up is the mission spec dialog, otherwise the holder picked another mission and the special mission dialog follows. The close request is set at d2_WaitHistoryMissionDialog:28. | `r = (mission != 5) + 1` |  | `d2_WaitHistoryMissionDialog:26` |
| 8 | Waiting for holder | frame |  | Waiting for holder | The holder is still deciding; the frame loop keeps running the form. |  |  | `d2_WaitHistoryMissionDialog:30` |
| 9 | Waiting for holder | close |  | Done | The form was closed before the mission ended, so r is 0 and no follow up dialog opens. |  | `d2_DestroyForm` | `d2_WaitHistoryMissionDialog:34` |
| 10 | Closing | close | `r == 1` | Done | Shows the spec of the mission in gm_MissionJobs. |  | `d2_DestroyForm` `d2_ShowMissionSpecDialog` | `d2_WaitHistoryMissionDialog:36` |
| 11 | Closing | close | `r == 2` | Done | Opens the special mission dialog. |  | `d2_DestroyForm` `d2_RunSpecialMissionDialog` | `d2_WaitHistoryMissionDialog:40` |
| 12 | Closing | close |  | Done | Leaves to the game loop. |  | `d2_DestroyForm` `main_ExitToGameLoop` | `d2_WaitHistoryMissionDialog:44` |
| 13 | Closing | frame |  | Closing | The close request is processed by the next frame. |  |  | `d2_WaitHistoryMissionDialog:30` |
| 14 | Done | turn-end |  | Route | The frame loop calls again on a later frame while gm_ActiveMissionEntityId is still set. |  |  | `d2_HandleMissionTurnEnd:1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `turn-end` | d2_HandleMissionTurnEnd() | Frame loop check while a mission is pending in the world HUD. |
| `frame` | main_RunFrameLoop tick | One frame of the wait dialog's loop. |
| `close` | Dialog closed | The frame loop returns 0 because the form was closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `online` | input | bool | 1 |  | nt_ClientSocket != -1: the game runs over the network. |
| `holder` | input | bool | 0 |  | The local player's entity is gm_ActiveMissionEntityId, so this player decides the mission. |
| `mission` | input | int | 5 |  | gm_SelectedMissionIndex. 5 is the history mission. |
| `missionActive` | input | bool | 1 |  | gm_ActiveMissionEntityId != -1: the holder has not finished deciding. |
| `exitGame` | input | bool | 0 |  | main_ExitGameLoopFlag. |
| `r` | internal | int | 0 | 0 = none, 1 = mission spec, 2 = special mission, 3 = exit | Follow up picked by the wait dialog when the mission ends. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_HandleMissionTurnEnd` | C source | RELOC | GOLDTL `0x004b6470` | [`d2_mission_dialogs.c`](../../../../src/Develop/Units/d2.v1/d2_mission_dialogs.c) |
| `d2_DispatchMissionDialog` | C source | RELOC | GOLDTL `0x004b60c0` | [`d2_mission_dialogs.c`](../../../../src/Develop/Units/d2.v1/d2_mission_dialogs.c) |
| `d2_DispatchMissionBriefing` | C source | RELOC | GOLDTL `0x004b62c0` | [`d2_mission_dialogs.c`](../../../../src/Develop/Units/d2.v1/d2_mission_dialogs.c) |
| `d2_WaitHistoryMissionDialog` | C source | RELOC | GOLDTL `0x004b60e0` | [`d2_WaitHistoryMissionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_WaitHistoryMissionDialog.c) |

## Notes

- The frame loop condition is main_RunFrameLoop:508: gm_ActiveMissionEntityId != -1, gm_InWorldHud set and main_HudOverlayTriggered clear; it passes 0x65fff as flags.
- d2_WaitHistoryMissionDialog clears masks 1 and 8 of the flags and sets 0x100 for the briefing and follow up dialogs (d2_WaitHistoryMissionDialog:15), and adds 0x80 for its own frame loop (d2_WaitHistoryMissionDialog:30).
- For mission index 5 d2_DispatchMissionBriefing calls d2_WaitHistoryMissionDialog in every client (GOLD 0x004b5f10, GOLDDE 0x004b5f10, GOLDTL 0x004b60e0 and GOLDDETL 0x004a4370).

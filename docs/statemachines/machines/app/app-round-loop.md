# Round loop of a session

Generated from [`data/app/app-round-loop.json`](../../data/app/app-round-loop.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Client program flow (WinMain)](app-winmain-program-flow.md) / [Game session lifecycle (main_RunGameLoop)](app-game-session.md)

The loop at the heart of main_RunGameLoop. Each pass begins a round, finds the local player dynasty, synchronises the command queue, autosaves, runs the world HUD until the round end is requested, shows the round summary, and then runs the round end (clock to midnight, office elections, gm_RunRoundUpdate). It leaves when main_ExitGameLoopFlag is set, the frame loop refuses the handler, or 0x320 rounds have been counted.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-round-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 13 | 23 |  |

![Round loop of a session](../../svg/app/app-round-loop.svg)

```mermaid
stateDiagram-v2
    state "Loop condition" as s0
    state "Round begin" as s1
    state "Find local player slot" as s2
    state "Time sync message" as s3
    state "Begin player turn" as s4
    state "Command queue sync" as s5
    state "Autosave" as s6
    state "World HUD loop" as s7
    state "Advance clock to 23∶00" as s8
    state "Round summary dialog" as s9
    state "Round end" as s10
    state "Count round" as s11
    state "Loop left" as s12
    [*] --> s0
    s0 --> s12: [exit_loop]
    s0 --> s12: [!frame_ok]
    s0 --> s12: [round ≥ 0x320]
    s0 --> s1
    s1 --> s2: step [!(mode & 0x42)]
    s1 --> s2: step
    s2 --> s10: [!player_found && !exit_loop]
    s2 --> s11: [!player_found]
    s2 --> s3
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step [!(mode & 0x42) && autosave_on && !exit_loop && …]
    s5 --> s7: step
    s6 --> s7: step
    s7 --> s11: hud-returns [exit_loop]
    s7 --> s8: hud-returns
    s8 --> s9: step
    s9 --> s11: summary-returns [exit_loop]
    s9 --> s10: summary-returns [quit_app]
    s9 --> s10: summary-returns
    s10 --> s11: step
    s11 --> s12: [exit_loop]
    s11 --> s0
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Loop condition |  | initial, choice | Checked before every round: keep playing or leave the session. |  |
| Round begin |  | normal | Without mode bits 0x42: gm_LocalPlayerSlot = 0, turn index 0, main_RundenBeginn registers the per-round AP (action point) events and the action point changes for every local entity. With them: the turn index is the number of kind 6 slots before the local slot. |  |
| Find local player slot |  | choice | The game looks for the character slot of the local player. gm_LocalPlayerSlot advances to the next slot of kind 6 below 0x300. |  |
| Time sync message |  | normal | Without mode bits 0x46: sim_SetSyncParams(time, 6, 0, 0), cm_RequestSysMessage(3) and wait for the command. |  |
| Begin player turn |  | normal | The new day is set up for the player. A fresh local round calls gm_BeginPlayerTurn. A loaded or network-loaded game instead resets the world scene and HUD and, in a network game, sends system message 1 and waits for sync 0x67fff. |  |
| Command queue sync |  | normal | Skipped for mode bit 0x02. Restarts personal simulation, the Markt (market) supervisor and action 0xa6 when bit 0x08 is set or the network sync flag 8 is set, clears the active player actions and drains the queue. |  |
| Autosave |  | normal | Local game: copies autosave.sav to autosave.bak, loads the preview from standard.scr and saves Gamedata\Saves\Autosave.SAV. Network host (bit 0x10): system message 15 with the name AUTOSAVE. |  |
| World HUD loop |  | normal | d2_ToggleActionPopupBar, ai_SysMessageRoundFlag = 0, main_RoundEndRequested = 0, then d2_RunWorldHudLoop runs the playable part of the round. |  |
| Advance clock to 23:00 |  | normal | The rest of the day until 23:00 passes before the round is evaluated. gm_AdvanceGameClock is paused. Without mode bit 0x08 the game time is advanced in 0x1e steps until the hour field reaches 0x17, one cm_RequestUpdateGameTime per step. |  |
| Round summary dialog |  | normal | The end-of-round summary is shown to the player and waits for confirmation. |  |
| Round end |  | normal | Offline: clock paused, time advanced to hour 0x17, gm_AddTime(t, 0x18, 0, 0), sync parameters 6 and a final time update, clock resumed. Offline or with network sync flag 8: office elections. A nonzero election result sends staged packet 0x61 listing the dynasty ids (kinds 6 and 7); otherwise amt_SyncAllOfficeSlots. Network games wait for sync 0x24087. Then gm_RunRoundUpdate. |  |
| Count round |  | choice | One loop pass is finished and the round counter goes up. Entry: `round++`. |  |
| Loop left |  | final | The round loop is over; the session moves to its teardown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Loop condition | automatic | `exit_loop` | Loop left | Something asked to leave the game (quit, game over, connection lost), so no further round starts. |  |  | `0x0054404a` |
| 1 | Loop condition | automatic | `!frame_ok` | Loop left | The frame loop refused to register the game loop, which happens while loops are being unwound. |  | `main_RunFrameLoop` | `0x00544064` |
| 2 | Loop condition | automatic | `round >= 0x320` | Loop left | Hard limit of 0x320 (800) rounds per session. |  |  | `0x00544074` |
| 3 | Loop condition | automatic |  | Round begin | A new round starts. |  | `main_RunFrameLoop` | `0x0054407a` |
| 4 | Round begin | step | `!(mode & 0x42)` | Find local player slot | Fresh local round: every entity gets its round-start action points: 4, a personal bonus and the sum of its events. | `turn_index = 0` | `main_RundenBeginn` | `0x00544098` |
| 5 | Round begin | step |  | Find local player slot | The game was just loaded or is a network load: round-start bookkeeping is skipped and only the turn index is rebuilt. |  |  | `0x0054409f` |
| 6 | Find local player slot | automatic | `!player_found && !exit_loop` | Round end | No kind 6 slot: the turn is skipped and the round end runs. |  |  | `0x00544126` |
| 7 | Find local player slot | automatic | `!player_found` | Count round | No player dynasty exists and the game is ending anyway; the pass is only counted. |  |  | `0x005444eb` |
| 8 | Find local player slot | automatic |  | Time sync message | The local player dynasty was found; its turn is prepared. |  |  | `0x0054412c` |
| 9 | Time sync message | step |  | Begin player turn | The round start time is sent through the command queue so the simulation agrees on it. |  | `sim_SetSyncParams` `cm_RequestSysMessage` `cm_GetCommandStatus` `cm_StepCommandQueue` | `0x00544169` |
| 10 | Begin player turn | step |  | Command queue sync | The player's turn is set up: fresh turn state locally, or the restored scene for a loaded game. |  | `gm_BeginPlayerTurn` `d3_ResetWorldSceneState` `d2_RestoreHudPanels` `cm_RequestSysMessage` `sv_WaitForNetworkSync` | `0x005441a4` |
| 11 | Command queue sync | step | `!(mode & 0x42) && autosave_on && !exit_loop && !(mode & 0x80)` | Autosave | Commands are synchronised and the conditions for an autosave hold: local fresh round, autosave on, not the tutorial. |  | `cm_BeginCommandSync` `he_PostSimPersonal` `he_RestartMarktSupervisor` `he_RestartAction0xa6` `he_ClearActivePlayerActions` `cm_EndCommandSync` `cm_AreQueuedCommandsDone` `cm_StepCommandQueue` | `0x00544246` |
| 12 | Command queue sync | step |  | World HUD loop | Commands are synchronised and no autosave is due; the player gets control of the world. |  | `cm_BeginCommandSync` `he_ClearActivePlayerActions` `cm_EndCommandSync` `d2_ToggleActionPopupBar` `d2_RunWorldHudLoop` | `0x005443e8` |
| 13 | Autosave | step |  | World HUD loop | The autosave is written; the player gets control of the world. |  | `ls_LoadSavePreview` `ls_SaveGame` `cm_RequestSysMessage` `d2_ToggleActionPopupBar` `d2_RunWorldHudLoop` | `0x0054436d` |
| 14 | World HUD loop | hud-returns | `exit_loop` | Count round | The player left the game during the round; no summary is shown. | `turn_index++` |  | `0x005444dc` |
| 15 | World HUD loop | hud-returns |  | Advance clock to 23:00 | The playable part of the round ended normally; the clock is stopped for the evening. |  | `tb_SetCallbackPaused` | `0x0054441c` |
| 16 | Advance clock to 23:00 | step |  | Round summary dialog | The clock is run forward to 23:00 and the round summary opens. |  | `gm_AddTime` `cm_RequestUpdateGameTime` `cm_StepCommandQueue` `d2_RunRoundSummaryDialog` | `0x005444a7` |
| 17 | Round summary dialog | summary-returns | `exit_loop` | Count round | The player left the game from the summary. | `turn_index++` |  | `0x005444dc` |
| 18 | Round summary dialog | summary-returns | `quit_app` | Round end | main_QuitAppFlag is set when the summary returns, which means WinMain is to run another session after this one. The round end still runs, but mode bits 0x02 and 0x40 stay set. The load menu sets main_ExitGameLoopFlag together with this flag, and that flag is tested first, so a loaded game leaves through the exit flag branch instead. | `turn_index++` |  | `0x005444dc` |
| 19 | Round summary dialog | summary-returns |  | Round end | The player closed the summary and the night begins. Mode bits 0x02 and 0x40 are cleared: after its first round a loaded game continues like a new one. | `mode = mode & 0xbd`<br>`turn_index++` |  | `0x005444be` |
| 20 | Round end | step |  | Count round | Night processing is done: the clock was moved to the end of the day, office elections were processed and the round update ran. |  | `tb_SetCallbackPaused` `gm_AddTime` `sim_SetSyncParams` `cm_RequestUpdateGameTime` `amt_ProcessOfficeElections` `cm_EnqueueStagedPacket` `amt_SyncAllOfficeSlots` `sv_WaitForNetworkSync` `gm_RunRoundUpdate` | `0x005444f1` |
| 21 | Count round | automatic | `exit_loop` | Loop left | The exit flag was set during this pass, so the loop ends here. |  |  | `0x005446e3` |
| 22 | Count round | automatic |  | Loop condition | The next round begins. |  |  | `0x005446e3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Phase done | The current phase of the round finished and the next one begins. |
| `hud-returns` | d2_RunWorldHudLoop returns | The world HUD loop returned: the playing part of the round is over. |
| `summary-returns` | d2_RunRoundSummaryDialog returns | The player closed the round summary dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 |  | gm_ClientModeFlags (0x7747b0). Bits read here: 0x01 new game from a city file, 0x02 load a savegame, 0x04 network game, 0x08 tested with the game clock and the Markt supervisor restart (meaning not named in the code), 0x10 this client also hosts (loads the server DLL), 0x40 load a network savegame, 0x80 tutorial. |
| `exit_loop` | input | bool | 0 |  | main_ExitGameLoopFlag (0x774954), set by main_ExitToGameLoop, the pause menu, bankruptcy and death cutscenes and others. |
| `frame_ok` | input | bool | 1 |  | main_RunFrameLoop(main_RunGameLoop, 0x20007) returned nonzero. |
| `player_found` | input | bool | 1 |  | A slot of kind 6 (player dynasty) was found at or after gm_LocalPlayerSlot. |
| `autosave_on` | input | bool | 1 |  | main_MultiplayerSyncGateFlag (0x6a342c). |
| `socket_ok` | input | bool | 0 |  | nt_ClientSocket != -1. |
| `net_sync8` | input | bool | 0 |  | nt_NetSyncFlags (0x77494c) bit 8. |
| `quit_app` | input | bool | 0 |  | main_QuitAppFlag (0x774958). Despite its name it does not quit: nonzero makes WinMain run another session after this one. The pause menu sets it when a savegame was loaded. |
| `elections` | input | bool | 0 |  | amt_ProcessOfficeElections() returned nonzero. |
| `round` | internal | int | 0 | 0..800 | gm_TurnTickCounter (0x774950). |
| `turn_index` | internal | int | 0 |  | main_PlayerTurnIndex (0x774948). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunGameLoop` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005438c0` | [`main_RunGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c) |
| `main_RundenBeginn` | C source | RELOC | GOLDTL `0x0053fc80` | [`main_RundenBeginn.c`](../../../../src/Develop/DieGildeAddOn/game/main_RundenBeginn.c) |

## Findings

Native code differs from the recovered C source here.

- The C source has the round end condition inverted. Native code at 0x5444e9 skips the round end when main_ExitGameLoopFlag is set and runs it when the flag is clear.
- Native code calls sv_WaitForNetworkSync(0x24087) before gm_RunRoundUpdate when mode bit 0x04 is set (0x5446b1). The C source tests the opposite.

## Notes

- Read from the GoldTL bytes of main_RunGameLoop (SIZE_MISMATCH) between 0x544048 and 0x5446e9.
- The wait after cm_EnqueueStagedPacket is a full loop on cm_GetCommandStatus in native code (0x54468c). The C source leaves it after one step.
- The loop that advances the clock to hour 0x17 has no bound in the code other than the hour field of the local time copy.
- The units of gm_AddTime arguments are not named in this file. The values 0x1e and 0x18 are copied from the code.
- main_RundenBeginn skips entities that are not locally simulated in a network game, and kind 7 slots in any network game.

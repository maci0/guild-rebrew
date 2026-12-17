# The game from start to exit

Generated from [`data/app/game-client.json`](../../data/app/game-client.json). Do not edit.

[Atlas](../../README.md) / [app](README.md)

What a player goes through: the program starts, the main menu offers a game, a network game meets in the lobby, a world is set up, rounds are played until the session ends, and the program returns to the menu or closes. Each state opens the detailed machine behind it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/game-client)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 0 (Process) | 9 | 13 |  |

![The game from start to exit](../../svg/app/game-client.svg)

```mermaid
stateDiagram-v2
    state "Program start" as s0
    state "Main menu" as s1
    state "Network lobby" as s2
    state "World setup" as s3
    state "Playing a round" as s4
    state "Round end" as s5
    state "Session teardown" as s6
    state "Program closed" as s7
    state "Start failed" as s8
    [*] --> s0
    s0 --> s1: ready [startup_ok]
    s0 --> s8: ready [!startup_ok]
    s1 --> s2: choose-game [network_game]
    s1 --> s3: choose-game [!network_game]
    s1 --> s7: quit
    s2 --> s3: ready
    s2 --> s1: cancel
    s3 --> s4: ready [world_ok]
    s3 --> s8: ready [!world_ok]
    s4 --> s5: end-round
    s5 --> s4: ready [!leave_game && rounds ＜ 800]
    s5 --> s6: ready [leave_game || rounds ≥ 800]
    s6 --> s1: ready
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Program start |  | initial | Windows started the game. Settings are read, then window, sound, texts and 3D engine come up. | [Client program flow (WinMain)](app-winmain-program-flow.md) |
| Main menu |  | normal | The player chooses between a new game, a savegame, a network game, options and leaving. | [New game, mission and network screens](../ui/map-ui-session.md) |
| Network lobby |  | normal | The players of a network game meet, pick their dynasty data and report that they are ready. | [Multiplayer lobby overview](../lobby/lobby-overview.md) |
| World setup |  | normal | The town, its people, buildings and goods are loaded or created behind the loading screen. | [Game session lifecycle (main_RunGameLoop)](app-game-session.md) |
| Playing a round |  | normal | One round of the game. The player walks through the town, trades, builds and plots while the clock runs. | [Round loop of a session](app-round-loop.md) |
| Round end |  | normal | The round summary is shown. Elections, upkeep, ageing and all other effects of a finished round are applied. | [Round change update](../game-rules/round-update.md) |
| Session teardown |  | normal | The world is removed from memory and the player returns to the menu. | [Game world tables lifecycle](../game-core/gm-world-tables-lifecycle.md) |
| Program closed |  | final | The program has ended normally. |  |
| Start failed |  | final | The program ended because a part of it could not be started. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Program start | ready | `startup_ok` | Main menu | Everything is running, so the main menu appears. |  | `main_Menue` |  |
| 1 | Program start | ready | `!startup_ok` | Start failed | A part of the program could not start. The game shuts down again. | `exit_code = 0` | `main_ShutdownEngine` |  |
| 2 | Main menu | choose-game | `network_game` | Network lobby | A network game first gathers its players. |  |  |  |
| 3 | Main menu | choose-game | `!network_game` | World setup | A local game goes straight to the loading screen. |  | `main_RunGameLoop` |  |
| 4 | Main menu | quit |  | Program closed | The player leaves the game and the program shuts down. | `exit_code = 1` | `main_ShutdownEngine` |  |
| 5 | Network lobby | ready |  | World setup | All players are ready and the server starts the game. |  |  |  |
| 6 | Network lobby | cancel |  | Main menu | The player gives up waiting or loses the connection and is back in the menu. |  |  |  |
| 7 | World setup | ready | `world_ok` | Playing a round | The world is complete and the first round begins. | `rounds = 0` | `gm_BeginPlayerTurn` `d2_RunWorldHudLoop` |  |
| 8 | World setup | ready | `!world_ok` | Start failed | The world could not be loaded. The game shuts its engine down. | `exit_code = 0` | `main_ShutdownEngine` |  |
| 9 | Playing a round | end-round |  | Round end | The day is over. The world stops and the round is settled. | `rounds = rounds + 1` | `gm_RunRoundUpdate` |  |
| 10 | Round end | ready | `!leave_game && rounds < 800` | Playing a round | The next round begins for the player. |  | `gm_BeginPlayerTurn` |  |
| 11 | Round end | ready | `leave_game \|\| rounds >= 800` | Session teardown | The player left the game, or the last possible round is over. |  | `gm_ShutdownGameRuntime` |  |
| 12 | Session teardown | ready |  | Main menu | The session is gone and the main menu is shown again. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ready` | step done | The work of the current state is finished and its function returned. |
| `choose-game` | player picks a game | The player starts a new game, loads one or joins a network game in the main menu. |
| `quit` | player quits | The player chooses to leave the program in the main menu. |
| `cancel` | lobby left | The player leaves the lobby before the game starts, or the connection is lost. |
| `end-round` | round end requested | The day is over and the round end is requested, by the clock or by the player. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `startup_ok` | input | bool | 1 |  | Window, runtime, display device and engine could all be started. |
| `network_game` | input | bool | 0 |  | The player chose a game over the network in the main menu (mode bit 0x04 or 0x40). |
| `world_ok` | input | bool | 1 |  | The city file, savegame or network data could be loaded. |
| `leave_game` | input | bool | 0 |  | The player asked to leave the session, or the session was stopped (main_ExitGameLoopFlag). |
| `rounds` | internal | int | 0 | 0..800 | Number of rounds played in this session. The session ends at 800 (0x320). |
| `exit_code` | output | int | -1 |  | Value the program returns to Windows: 1 after a normal end, 0 after a failed start, -1 while it runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `WinMain` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00544c50` | [`WinMain.c`](../../../../src/Develop/DieGildeAddOn/game/WinMain.c) |
| `main_RunGameLoop` | native disassembly | NEAR_MATCHING | GOLDTL `0x005438c0` | [`main_RunGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c) |

## Notes

- This machine joins the main steps of WinMain, main_RunGameLoop and the round loop and leaves out the error paths between them. The linked machines contain every branch.

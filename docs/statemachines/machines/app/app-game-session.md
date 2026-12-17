# Game session lifecycle (main_RunGameLoop)

Generated from [`data/app/app-game-session.json`](../../data/app/app-game-session.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Client program flow (WinMain)](app-winmain-program-flow.md)

One game session from the mode chosen in the menu to the return to the menu: optional host DLL start and network connect, disc check, network lobby, loading screen, world setup by mode (new city, savegame, network), the round loop and the teardown. The mode bits of gm_ClientModeFlags select the path.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-game-session)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 19 | 28 |  |

![Game session lifecycle (main_RunGameLoop)](../../svg/app/app-game-session.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Mode check" as s0
    state "Host∶ disc check" as s1
    state "Host∶ start server DLL" as s2
    state "nt_ConnectTcp(host, port)" as s3
    state "nt_ConnectTcp(0, 0) and disc check" as s4
    state "Insert disc prompt" as s5
    state "Network lobby" as s6
    state "Loading screen" as s7
    state "World source" as s8
    state "New game from city file" as s9
    state "Network game data" as s10
    state "Load savegame" as s11
    state "World and HUD setup" as s12
    state "Round loop" as s13
    state "Teardown" as s14
    state "Returned" as s15
    state "Returned before loading" as s16
    state "Returned after runtime shutdown" as s17
    state "main_ShutdownEngine" as s18
    [*] --> s0
    s0 --> s1: [(mode & 4) && (mode & 0x10)]
    s0 --> s3: [mode & 4]
    s0 --> s4
    s1 --> s2: [disc_ok]
    s1 --> s5
    s4 --> s6: [disc_ok]
    s4 --> s5
    s5 --> s5: answer [retry]
    s5 --> s16: answer
    s2 --> s16: next [!dll_ok]
    s2 --> s3: next
    s3 --> s6: next
    s6 --> s16: next [(mode & 0x44) && lobby_cancel]
    s6 --> s7: next
    s7 --> s8: next
    s8 --> s9: [(mode & 0x41) && !(mode & 4)]
    s8 --> s17: [(mode & 0x41) && !socket_ok]
    s8 --> s10: [mode & 0x41]
    s8 --> s11: [mode & 2]
    s8 --> s12
    s9 --> s18: next [!load_ok]
    s9 --> s12: next
    s10 --> s12: next
    s11 --> s17: next [!load_ok]
    s11 --> s12: next
    s12 --> s13: next
    s13 --> s14: round-loop-ends
    s14 --> s15: next
    s15 --> [*]
    s16 --> [*]
    s17 --> [*]
    s18 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Mode check |  | initial, choice | The game looks at what the player chose in the menu: new city, savegame or network game. For mode bit 0x01 with argument 0, srv_InitBuildingTypeTable first resets the table of public offices. nt_ServerDllHandle is zeroed. |  |
| Host: disc check |  | choice | A hosting player must have the game disc in the drive before the server is started. |  |
| Host: start server DLL |  | normal | The host starts the game server inside its own process by loading the server DLL. | [Host server DLL handle](app-server-dll.md) |
| nt_ConnectTcp(host, port) |  | normal | The client opens the TCP connection to the server named in game.INI or on the command line. A host connects to its own server. |  |
| nt_ConnectTcp(0, 0) and disc check |  | choice | A single player game uses a local loopback instead of a socket, then checks for the game disc. |  |
| Insert disc prompt |  | normal | Text 0x79 in a modal message box with main_LoopFlags 0x24087. |  |
| Network lobby |  | normal | The players of a network game meet in the lobby before the start. cm_ResetCommandQueue runs first in every mode. The lobby runs only for mode bits 0x44. |  |
| Loading screen |  | normal | d2_SuppressOverlay = 1, d2_ShowLoadingScreen, progress 5 and 10, gm_InitGameSession, gm_CreateSetupFamily when bit 0x01 and main_NetworkModeGateFlag. |  |
| World source |  | choice | Chooses where the world comes from: a fresh city file, a savegame, or data sent by the network server. |  |
| New game from city file |  | normal | Loads gamedata/cities/<town>.cty with ls_LoadSavegame(name, 2), creates the setup family, city and trade state, local data, market stock and optionally the bonus start buildings. |  |
| Network game data |  | normal | The world of the network game is loaded: a saved one with ls_LoadNetworkGame (bit 0x40), a new one with ls_StartNetworkGame. The difficulty is fixed, gm_DifficultyLevel becomes 2. |  |
| Load savegame |  | normal | A single player savegame is loaded with the difficulty from the options. gm_DifficultyLevel = io_OptDifficultyLevel, ls_LoadSavegame(ls_NetworkSavePath, 1), then the daylight schedule and the season are set from the loaded date. |  |
| World and HUD setup |  | normal | Scene slot, starting credits for dynasties of kind 6 and 7 in a new local game (750000 with MO_MONEY, else (5 - difficulty) * 250 units), history text, city map, fade, HUD panels, world scene rebuild for new non-network-load games, viewport. A loaded game re-enters the building it was saved in. The tutorial start (bit 0x80) sends entity copy command 0x87. |  |
| Round loop |  | normal | The game is being played, one round after another. | [Round loop of a session](app-round-loop.md) |
| Teardown |  | normal | In a network game a message box reports a left player or a network error. d2_ShutdownTutorial for bit 0x80, then gm_ShutdownGameRuntime. |  |
| Returned |  | final | The session is over and control returns to WinMain, which shows the menu again or quits. |  |
| Returned before loading |  | final | The player is back in the menu before any world was loaded. main_QuitAppFlag = 0, so no new session starts, and main_ExitGameLoopFlag = 1. |  |
| Returned after runtime shutdown |  | final | The session broke off while the world was loading. The loaded data is released with gm_ShutdownGameRuntime, main_FadeOutToBlack darkens the screen, and the player returns to the menu. |  |
| main_ShutdownEngine |  | final | The city file could not be loaded. The function tail-jumps into main_ShutdownEngine. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mode check | automatic | `(mode & 4) && (mode & 0x10)` | Host: disc check | The player hosts a network game, so the disc check and the server start come first. |  | `hst_SetHistoryScrollModeFlag` | `0x00543914` |
| 1 | Mode check | automatic | `mode & 4` | nt_ConnectTcp(host, port) | The player joins a network game hosted elsewhere. |  | `hst_SetHistoryScrollModeFlag` | `0x00543a85` |
| 2 | Mode check | automatic |  | nt_ConnectTcp(0, 0) and disc check | Single player game: no network server is involved. |  | `nt_ConnectTcp` | `0x00543af0` |
| 3 | Host: disc check | automatic | `disc_ok` | Host: start server DLL | The disc is present; the server DLL can be loaded. |  |  | `0x0054396a` |
| 4 | Host: disc check | automatic |  | Insert disc prompt | No disc found; the player is asked to insert it. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x00543923` |
| 5 | nt_ConnectTcp(0, 0) and disc check | automatic | `disc_ok` | Network lobby | The disc is present; the session continues. |  | `CheckGameDisc` `cm_ResetCommandQueue` | `0x00543aff` |
| 6 | nt_ConnectTcp(0, 0) and disc check | automatic |  | Insert disc prompt | No disc found; the player is asked to insert it. |  | `CheckGameDisc` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x00543b01` |
| 7 | Insert disc prompt | answer | `retry` | Insert disc prompt | Sleep(1000) then the prompt is shown again. The disc is not checked again inside this loop. |  | `d2_RenderAndPresentFrame` `Sleep` | `0x0054395c` |
| 8 | Insert disc prompt | answer |  | Returned before loading | The player gave up on the disc prompt; the session is cancelled and the menu returns. | `quit_app = 0`<br>`exit_loop = 1` |  | `0x00543a16` |
| 9 | Host: start server DLL | next | `!dll_ok` | Returned before loading | The server DLL could not be loaded or started; the player sees an error box and returns to the menu. | `quit_app = 0`<br>`exit_loop = 1` | `d2_ShowModalMessageBox` | `0x0054397e` |
| 10 | Host: start server DLL | next |  | nt_ConnectTcp(host, port) | The host's server is running, so the host announces the game on the network and connects to it. It waits 2.5 seconds first (Sleep(0x9c4)), opens the broadcast socket on port 0x3039 and sets gm_GameSessionRunning = 1. |  | `nt_InitBroadcastSocket` | `0x00543a6b` |
| 11 | nt_ConnectTcp(host, port) | next |  | Network lobby | The connection attempt is made and the small wait box is removed. |  | `nt_ConnectTcp` `d2_DestroyForm` `cm_ResetCommandQueue` | `0x00543a91` |
| 12 | Network lobby | next | `(mode & 0x44) && lobby_cancel` | Returned before loading | A loaded server DLL is freed after Sleep(1000). | `quit_app = 0`<br>`exit_loop = 1` | `d2_RunNetLobbySetup` `FreeLibrary` | `0x00543ac4` |
| 13 | Network lobby | next |  | Loading screen | No lobby is needed or the lobby finished; the loading screen appears and the session data is reset. |  | `d2_ShowLoadingScreen` `d2_SetForm` `d2_SetProgressPercent` `main_PumpWindowMessages` `gm_InitGameSession` `gm_CreateSetupFamily` | `0x00543b54` |
| 14 | Loading screen | next |  | World source | Session data is initialised; next the world is loaded according to the mode. |  |  | `0x00543bc9` |
| 15 | World source | automatic | `(mode & 0x41) && !(mode & 4)` | New game from city file | New single player game: the chosen town is loaded from its city file. |  |  | `0x00543be1` |
| 16 | World source | automatic | `(mode & 0x41) && !socket_ok` | Returned after runtime shutdown | Message g_14ac5d0: no connection. |  | `d2_ShowModalMessageBox` `gm_ShutdownGameRuntime` `main_FadeOutToBlack` | `0x00543cb6` |
| 17 | World source | automatic | `mode & 0x41` | Network game data | Network game with a live connection: the world comes from the server. | `difficulty = 2` |  | `0x00543c7a` |
| 18 | World source | automatic | `mode & 2` | Load savegame | The player chose a savegame in the menu. |  |  | `0x00543d0f` |
| 19 | World source | automatic |  | World and HUD setup | No mode bit asks for world data, so setup continues with whatever is already in memory. |  |  | `0x00543d81` |
| 20 | New game from city file | next | `!load_ok` | main_ShutdownEngine | The city file is missing or broken; the whole engine is shut down. |  | `ls_LoadSavegame` `main_ShutdownEngine` | `0x00543c1d` |
| 21 | New game from city file | next |  | World and HUD setup | The town is loaded and the player's family, market and starting buildings are created. |  | `ls_LoadSavegame` `gm_CreateSetupFamily` `gm_InitCityAndTradeState` `init_LocalData` `gm_RestockTownMarket` `gm_InitStartingBuildingsAndWorkers` | `0x00543c22` |
| 22 | Network game data | next |  | World and HUD setup | The network world data arrived; setup continues like a local game. |  | `ls_LoadNetworkGame` `ls_StartNetworkGame` | `0x00543c83` |
| 23 | Load savegame | next | `!load_ok` | Returned after runtime shutdown | The savegame could not be loaded. The player sees message g_14ac630 and returns to the menu. main_LoopFlags = 0x46086. | `exit_loop = 1` | `ls_LoadSavegame` `d2_ShowModalMessageBox` `gm_ShutdownGameRuntime` `main_FadeOutToBlack` | `0x00543d31` |
| 24 | Load savegame | next |  | World and HUD setup | The savegame loaded; time of day and season are restored from it. |  | `ls_LoadSavegame` `gm_UpdateDaylightSchedule` `gm_QuerySeason` | `0x00543d65` |
| 25 | World and HUD setup | next |  | Round loop | The world is ready, the loading screen fades out and the first round starts. |  | `init_AllocateKind0bSceneSlot` `cm_RequestSysMessage` `cm_RequestMoveCredits` `hst_LoadHistoryText` `d2_LoadCityMapImage` `main_FadeOutToBlack` `d2_InitHudPanels` `d3_RebuildWorldScene` `d3_RebuildSceneQuadtree` `d2_InitDefaultBookmarks` `gm_ApplyGameSettings` `d3_SetViewport` `gm_UpdateWeatherAndSky` `init_LoadObjektScene` `init_LoadGebaeudeScene` `d2_EnterBuildingObjekt` `d2_StartTutorial` `cm_SendCopyEntityData` | `0x00543d81` |
| 26 | Round loop | round-loop-ends |  | Teardown | The round loop ended: the player quit, lost, was disconnected or the round limit was reached. |  |  | `0x005446e9` |
| 27 | Teardown | next |  | Returned | Tutorial and game runtime are shut down and the function returns. |  | `d2_ShowModalMessageBox` `d2_ShutdownTutorial` `gm_ShutdownGameRuntime` | `0x00544747` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `next` | Phase done | The current phase of starting or ending the game session finished. |
| `answer` | Disc prompt answered | The player answered the prompt that asks for the game disc. |
| `round-loop-ends` | Round loop left | The round loop returned because the game was quit, lost or left for the menu. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 |  | gm_ClientModeFlags (0x7747b0). Bits read here: 0x01 new game from a city file, 0x02 load a savegame, 0x04 network game, 0x08 tested with the game clock and the Markt supervisor restart (meaning not named in the code), 0x10 this client also hosts (loads the server DLL), 0x40 load a network savegame, 0x80 tutorial. |
| `disc_ok` | input | bool | 1 |  | CheckGameDisc() == 1. |
| `retry` | input | bool | 0 |  | d2_ShowModalMessageBox result of the disc prompt. Nonzero shows the prompt again after one second. |
| `dll_ok` | input | bool | 1 |  | LoadLibraryA(nt_ServerDllPath), GetProcAddress("Init") and Init(nt_LocalSessionInfo) all succeeded. |
| `lobby_cancel` | input | bool | 0 |  | d2_RunNetLobbySetup() returned nonzero. |
| `load_ok` | input | bool | 1 |  | ls_LoadSavegame() result for the city file or the savegame. |
| `socket_ok` | input | bool | 1 |  | nt_ClientSocket (0x14cbca0) != -1. |
| `quit_app` | output | bool | 1 |  | main_QuitAppFlag (0x774958). Nonzero makes WinMain run another session when this one returns. WinMain sets it to 1 before the call. |
| `exit_loop` | output | bool | 0 |  | main_ExitGameLoopFlag (0x774954). |
| `difficulty` | output | int | 0 |  | gm_DifficultyLevel (0x7747b4). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunGameLoop` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005438c0` | [`main_RunGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c) |

## Sub-machines

- [Host server DLL handle](app-server-dll.md): Lifetime of nt_ServerDllHandle (0x7e2500) inside main_RunGameLoop. A hosting client loads Server\Server.dll (path from game.INI [Network] Server), calls its exported Init with the local session info, and frees it on any failure or when the network lobby is cancelled.
- [Round loop of a session](app-round-loop.md): The loop at the heart of main_RunGameLoop. Each pass begins a round, finds the local player dynasty, synchronises the command queue, autosaves, runs the world HUD until the round end is requested, shows the round summary, and then runs the round end (clock to midnight, office elections, gm_RunRoundUpdate). It leaves when main_ExitGameLoopFlag is set, the frame loop refuses the handler, or 0x320 rounds have been counted.

## Findings

Native code differs from the recovered C source here.

- Native differs from the C source at the session end: the two termination message boxes ("A player has left the game" and "A network error has occured") are shown when mode bit 0x04 is set (test at 0x5446e9), not when it is clear.

## Notes

- main_RunGameLoop is SIZE_MISMATCH in GoldTL and GoldDETL. All transitions were read from the GoldTL bytes at 0x5438c0.
- The disc prompt loop only repeats the message box. CheckGameDisc is called once before the loop, so answering with retry never continues the session.
- The test at 0x543bd1 uses mask 0x41, which already contains bit 0x40, so the separate bit 0x40 branch at 0x543cc0 cannot be reached.
- Which menu choice sets mode bit 0x08 is outside this slice. WinMain sets it in the auto start mode (value 9).
- gm_InitGameSession clears main_ExitGameLoopFlag and main_QuitAppFlag (gm_InitGameSession.c:43), which is why an ended session returns to the menu unless the pause menu sets main_QuitAppFlag again.

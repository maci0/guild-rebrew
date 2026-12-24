# Client program flow (WinMain)

Generated from [`data/app/app-winmain-program-flow.json`](../../data/app/app-winmain-program-flow.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

Top-level flow of the game client from process start to exit: read game.INI and the command line, create the window, start the runtime, play the intro, create the 3D device, open the engine, then alternate between the main menu and a game session until quit is requested. Each call that returns advances the flow.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-winmain-program-flow)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 17 | 27 |  |

Reviewed: a second reader compared every transition with the code.

![Client program flow (WinMain)](../../svg/app/app-winmain-program-flow.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read game.INI and command line" as s0
    state "Single instance check" as s1
    state "main_CreateWindow" as s2
    state "main_InitRuntime" as s3
    state "Intro movies" as s4
    state "main_CreateGameWindowAndDevice" as s5
    state "main_OpenEngine" as s6
    state "Session loop top" as s7
    state "Main menu (main_Menue)" as s8
    state "Recreate device after graphics change" as s9
    state "Start session?" as s10
    state "Game session (main_RunGameLoop)" as s11
    state "After session" as s12
    state "main_ShutdownEngine" as s13
    state "Return 1" as s14
    state "Return 0 after main_ShutdownEngine" as s15
    state "exit(1), second instance" as s16
    [*] --> s0
    s0 --> s1: next
    s1 --> s16: [already_running]
    s1 --> s2
    s2 --> s15: next [!window_ok]
    s2 --> s3: next
    s3 --> s15: next [!runtime_ok]
    s3 --> s4: next [show_intro]
    s3 --> s5: next
    s4 --> s5: next
    s5 --> s15: next [!device_ok]
    s5 --> s6: next
    s6 --> s15: next [!engine_ok]
    s6 --> s7: next
    s7 --> s10: [auto_start]
    s7 --> s10: [ip_arg]
    s7 --> s8
    s8 --> s9: next [gfx_apply]
    s8 --> s10: next
    s9 --> s15: next [!device_ok]
    s9 --> s10: next
    s10 --> s11: [mode != 0 && !quit_requested]
    s10 --> s12
    s11 --> s11: next [quit_app]
    s11 --> s12: next
    s12 --> s13: [auto_start || ip_arg || quit_requested]
    s12 --> s7
    s13 --> s14: next
    s14 --> [*]
    s15 --> [*]
    s16 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read game.INI and command line |  | initial | Stores the instance handle, detects Windows NT, builds the game.INI path, reads [Network] Server, [Gfx] TextureDivider and cur_res, [Sound] msx, ambient, sfx and weather, [General] Bildmodus (display mode), GfxPath, GamePath, MoviePath, Language, show_intro and Stadt (town), [Network] Host and Port. Command line tokens DIRECTWINDOW, FULLSCREEN, MO_MONEY, STADT=", BERUF=" (profession), IP=" and PORT=" override them. |  |
| Single instance check |  | choice | The game refuses to run twice. A named mutex tells whether another copy is already running. |  |
| main_CreateWindow |  | normal | Creates the main window, windowed or fullscreen as chosen by Bildmodus or the command line. Nothing is drawn yet. |  |
| main_InitRuntime |  | normal | Starts the low-level runtime the rest of the client needs before any graphics exist. |  |
| Intro movies |  | normal | The intro movies play before the menu. main_PlayIntroMovies runs only when show_intro is set. It calls main_InitComMovieState, which runs CoInitialize and resets the movie state word to 0x29a. |  |
| main_CreateGameWindowAndDevice |  | normal | Creates the Direct3D device in the configured resolution. From here on the game can draw. |  |
| main_OpenEngine |  | normal | Loads texts, game tables, sound and scripts behind the first loading picture. | [Engine open sequence (main_OpenEngine)](app-engine-open.md) |
| Session loop top |  | choice | Start of one menu and game cycle. Decides whether the player sees the main menu or a session starts directly. |  |
| Main menu (main_Menue) |  | normal | The menu sets gm_ClientModeFlags for the chosen game or sets main_QuitRequested. |  |
| Recreate device after graphics change |  | normal | The player changed the graphics settings, so the window and the 3D device are built anew. Calls main_ShutdownSubsystems, main_PumpWindowMessages and main_CreateGameWindowAndDevice, then clears main_PendingGfxApply. |  |
| Start session? |  | choice | The menu is done. A game starts only if a mode was chosen and quitting was not requested. Entry: `quit_app = 1`. |  |
| Game session (main_RunGameLoop) |  | normal | The player is in a game. The state lasts until main_RunGameLoop returns to WinMain. | [Game session lifecycle (main_RunGameLoop)](app-game-session.md) |
| After session |  | choice | A session ended or none was started. Decides between going back to the menu and leaving the program. |  |
| main_ShutdownEngine |  | normal | After shutdown the screensaver is switched back on if main_ScreensaverWasActive (0x774974) is set. |  |
| Return 1 |  | final | Normal end of the program after the player chose to quit. |  |
| Return 0 after main_ShutdownEngine |  | final | The program ends early because the window, runtime, device or engine could not be set up. |  |
| exit(1), second instance |  | final | A second copy of the game ends at once and leaves the first one running. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read game.INI and command line | next |  | Single instance check | Configuration is complete; the client now checks whether it is the only running copy. |  | `main_LoadMessageFilterMask` `main_SetLanguageByName` `main_CheckExistingInstance` | `0x005450d2` |
| 1 | Single instance check | automatic | `already_running` | exit(1), second instance | Another copy already runs, so this process ends with exit code 1. | `exit_code = 1` |  | `0x005450de` |
| 2 | Single instance check | automatic |  | main_CreateWindow | This is the only copy, so the window can be created. |  |  | `0x005450fa` |
| 3 | main_CreateWindow | next | `!window_ok` | Return 0 after main_ShutdownEngine | The window could not be created; the engine is shut down and the program ends. | `exit_code = 0` | `main_ShutdownEngine` | `0x00545106` |
| 4 | main_CreateWindow | next |  | main_InitRuntime | The window exists; the runtime is started next. |  |  | `0x0054511a` |
| 5 | main_InitRuntime | next | `!runtime_ok` | Return 0 after main_ShutdownEngine | The runtime did not start; the program ends. | `exit_code = 0` | `main_ShutdownEngine` | `0x00545123` |
| 6 | main_InitRuntime | next | `show_intro` | Intro movies | The intro movies are enabled in game.INI, so they play before the 3D device is created. |  | `main_PlayIntroMovies` `main_InitComMovieState` | `0x00545140` |
| 7 | main_InitRuntime | next |  | main_CreateGameWindowAndDevice | Intro movies are switched off; the client goes straight to creating the 3D device. |  |  | `0x00545146` |
| 8 | Intro movies | next |  | main_CreateGameWindowAndDevice | The intro movies finished or were skipped by the player. |  |  | `0x00545146` |
| 9 | main_CreateGameWindowAndDevice | next | `!device_ok` | Return 0 after main_ShutdownEngine | No usable 3D device; the program ends. | `exit_code = 0` | `main_ShutdownEngine` | `0x00545152` |
| 10 | main_CreateGameWindowAndDevice | next |  | main_OpenEngine | The device is ready; the engine subsystems are opened. |  |  | `0x00545166` |
| 11 | main_OpenEngine | next | `!engine_ok` | Return 0 after main_ShutdownEngine | Engine open reported failure; the program ends. The current body of main_OpenEngine never returns 0. | `exit_code = 0` | `main_ShutdownEngine` | `0x0054516f` |
| 12 | main_OpenEngine | next |  | Session loop top | Everything is loaded; the menu and session cycle begins. |  |  | `0x00545183` |
| 13 | Session loop top | automatic | `auto_start` | Start session? | Fills the setup record at 0x7e23e0 with a dynasty named Tobias Severin, 0x59a starting money and the profession from BERUF= (default index 0x38). | `mode = 9` | `gm_RandomMod` `gm_FindHeadIconIndex` `gm_GetStatRecord` `hst_SetHistoryScrollModeFlag` | `0x005451d7` |
| 14 | Session loop top | automatic | `ip_arg` | Start session? | IP= on the command line joins that host directly: new game plus network. | `mode = 5` |  | `0x005452f0` |
| 15 | Session loop top | automatic |  | Main menu (main_Menue) | Normal start: the player gets the main menu. |  |  | `0x0054519e` |
| 16 | Main menu (main_Menue) | next | `gfx_apply` | Recreate device after graphics change | The player changed graphics options in the menu, so the device must be rebuilt before anything else. | `mode = menu_mode`<br>`quit_requested = menu_quit` | `main_ShutdownSubsystems` `main_PumpWindowMessages` `main_CreateGameWindowAndDevice` | `0x005451b0` |
| 17 | Main menu (main_Menue) | next |  | Start session? | The menu returned with the player's choice: a game mode or quit. | `mode = menu_mode`<br>`quit_requested = menu_quit` |  | `0x005451aa` |
| 18 | Recreate device after graphics change | next | `!device_ok` | Return 0 after main_ShutdownEngine | The device could not be recreated with the new graphics settings; the program ends. | `exit_code = 0` | `main_ShutdownEngine` | `0x005451c5` |
| 19 | Recreate device after graphics change | next |  | Start session? | The device was recreated with the new settings and the pending flag is cleared. |  | `main_PumpWindowMessages` | `0x005451c7` |
| 20 | Start session? | automatic | `mode != 0 && !quit_requested` | Game session (main_RunGameLoop) | A game mode was chosen, so the session starts. |  | `main_RunGameLoop` | `0x00545316` |
| 21 | Start session? | automatic |  | After session | No game was chosen or quit was requested; the session is skipped. |  |  | `0x0054530b` |
| 22 | Game session (main_RunGameLoop) | next | `quit_app` | Game session (main_RunGameLoop) | The player loaded another game from the pause menu, so the next session starts without a stop in the main menu. main_RunGameLoop(0) is called again while main_QuitAppFlag is nonzero. |  | `main_RunGameLoop` | `0x00545327` |
| 23 | Game session (main_RunGameLoop) | next |  | After session | The session ended and no other game was loaded (main_QuitAppFlag is 0), so the player returns to the menu cycle. |  |  | `0x00545329` |
| 24 | After session | automatic | `auto_start \|\| ip_arg \|\| quit_requested` | main_ShutdownEngine | Auto start and IP= sessions end the program after one session. d2_DialogCloseRequested (0x774654) and main_FrameLoopDepth (0x774650) are zeroed. | `quit_requested = 1` |  | `0x00545339` |
| 25 | After session | automatic |  | Session loop top | d2_DialogCloseRequested and main_FrameLoopDepth are zeroed, then back to the menu. |  |  | `0x00545355` |
| 26 | main_ShutdownEngine | next |  | Return 1 | All subsystems are shut down and the screensaver setting is restored before the process returns 1. | `exit_code = 1` | `main_ShutdownEngine` `main_SetScreensaverActive` | `0x0054535b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `next` | Current call returns | The call that the current state stands for has returned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `already_running` | input | bool | 0 |  | main_CheckExistingInstance() returned nonzero. |
| `window_ok` | input | bool | 1 |  | main_CreateWindow() result. |
| `runtime_ok` | input | bool | 1 |  | main_InitRuntime() result. |
| `show_intro` | input | bool | 0 |  | main_ShowIntroFlag (0x77492c), from game.INI [General] show_intro. |
| `device_ok` | input | bool | 1 |  | main_CreateGameWindowAndDevice() result. |
| `engine_ok` | input | bool | 1 |  | main_OpenEngine() result. |
| `auto_start` | input | bool | 0 |  | Global 0x7747ec, a quick start switch. When set the menu is skipped and a fixed test dynasty is filled in. WinMain reads it twice (0x0054518d, 0x0054532a) and nothing writes it, so it is 0 in the shipped game. |
| `ip_arg` | input | bool | 0 |  | Command line contained IP="..." (local variable server). |
| `gfx_apply` | input | bool | 0 |  | main_PendingGfxApply (0x77495c), set by the graphics options during the menu. |
| `menu_mode` | input | int | 1 |  | Mode flags the menu leaves in gm_ClientModeFlags. 0 means no game was started. |
| `menu_quit` | input | bool | 0 |  | main_QuitRequested (0x77496c) set while the menu ran. |
| `quit_app` | input | bool | 0 |  | main_QuitAppFlag (0x774958) when main_RunGameLoop returns. Despite its name it does not quit: nonzero runs another session, for a game loaded from the pause menu. |
| `mode` | internal | int | 0 |  | gm_ClientModeFlags (0x7747b0). Bits read here: 0x01 new game from a city file, 0x02 load a savegame, 0x04 network game, 0x08 tested with the game clock and the Markt supervisor restart (meaning not named in the code), 0x10 this client also hosts (loads the server DLL), 0x40 load a network savegame, 0x80 tutorial. |
| `quit_requested` | internal | bool | 0 |  | main_QuitRequested (0x77496c). |
| `exit_code` | output | int | -1 |  | WinMain return value, or 1 passed to exit() for a second instance. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `WinMain` | native disassembly | RELOC | GOLDTL `0x00544c50` | [`WinMain.c`](../../../../src/Develop/DieGildeAddOn/game/WinMain.c) |
| `main_InitComMovieState` | C source | RELOC | GOLDTL `0x0041e620` | [`main_InitComMovieState.c`](../../../../src/Develop/DieGildeAddOn/game/main_InitComMovieState.c) |

## Sub-machines

- [Engine open sequence (main_OpenEngine)](app-engine-open.md): One pass that brings up the game subsystems behind the first loading form: text engine, static game tables, sound and music, frame timer, scene contexts, script engine. It ends with a fade to black driven by the frame loop.
- [Game session lifecycle (main_RunGameLoop)](app-game-session.md): One game session from the mode chosen in the menu to the return to the menu: optional host DLL start and network connect, disc check, network lobby, loading screen, world setup by mode (new city, savegame, network), the round loop and the teardown. The mode bits of gm_ClientModeFlags select the path.

## Notes

- Every transition was read from the GOLDTL code at 0x00544c50. Addresses: GOLD 0x0053cf50, GOLDDE 0x0053ccf0, GOLDTL 0x00544c50 and GOLDDETL 0x0052b320.
- The C source sets main_QuitAppFlag to 1 only inside the session condition. The native code stores 1 at 0x5452ff before testing gm_ClientModeFlags, which is what the session-gate entry models.
- GoldDETL (0x52b320) uses different addresses for two setup record bytes (0x64e85c and 0x78a76e), as recorded in WinMain.c.
- Global 0x7747ec is a quick start switch: skipping the menu with a fixed dynasty and mode 9 is verified, and a byte scan of GoldTL finds only its two reads in WinMain and no write.
- main_InitComMovieState is reached through main_PlayIntroMovies and main_PlayOutroMovie. No reader of the 0x29a movie state word was found in the reconstructed sources.

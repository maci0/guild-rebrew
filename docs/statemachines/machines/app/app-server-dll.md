# Host server DLL handle

Generated from [`data/app/app-server-dll.json`](../../data/app/app-server-dll.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Client program flow (WinMain)](app-winmain-program-flow.md) / [Game session lifecycle (main_RunGameLoop)](app-game-session.md)

Lifetime of nt_ServerDllHandle (0x7e2500) inside main_RunGameLoop. A hosting client loads Server\Server.dll (path from game.INI [Network] Server), calls its exported Init with the local session info, and frees it on any failure or when the network lobby is cancelled.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-server-dll)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 6 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Host server DLL handle](../../svg/app/app-server-dll.svg)

```mermaid
stateDiagram-v2
    state "Not loaded" as s0
    state "Loaded" as s1
    state "Init found" as s2
    state "Server running" as s3
    state "Failed" as s4
    state "Freed after lobby cancel" as s5
    [*] --> s0
    s0 --> s1: load [load_ok]
    s0 --> s4: load
    s1 --> s2: resolve [proc_ok]
    s1 --> s4: resolve
    s2 --> s3: init [init_ok]
    s2 --> s4: init
    s3 --> s5: lobby-cancel
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not loaded | `0` | initial | No game server runs inside this program. main_RunGameLoop zeroes the handle on entry. |  |
| Loaded |  | normal | Form misc\Messagebox_NONE_PERGA with text 0x3ff6 is shown and one frame is run. |  |
| Init found |  | normal | The DLL exports the Init function the client needs to start the server. |  |
| Server running |  | normal | Sleep(0x9c4), nt_InitBroadcastSocket(0x3039). |  |
| Failed |  | final | The host's game server could not be started. The player sees message g_14ac5cc (flags 0x100) and the session ends. main_LoopFlags = 0x66087. |  |
| Freed after lobby cancel |  | final | The host cancelled the lobby, so the server DLL was unloaded again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not loaded | load | `load_ok` | Loaded | The server DLL was found and loaded; a small wait box is shown. | `handle_set = 1` | `LoadLibraryA` `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` `main_RunFrameLoop` | `0x0054396f` |
| 1 | Not loaded | load |  | Failed | The server DLL is missing or cannot be loaded; the player sees an error and hosting is cancelled. |  | `d2_ShowModalMessageBox` | `0x0054397e` |
| 2 | Loaded | resolve | `proc_ok` | Init found | The start function of the server was found. |  |  | `0x005439d5` |
| 3 | Loaded | resolve |  | Failed | The DLL has no Init export; it is unloaded and the player sees an error. | `handle_set = 0` | `FreeLibrary` `d2_DestroyForm` `d2_ShowModalMessageBox` | `0x005439df` |
| 4 | Init found | init | `init_ok` | Server running | The server started. After a pause of 2.5 seconds the host opens the broadcast socket on port 0x3039. | `session_running = 1` | `Sleep` `nt_InitBroadcastSocket` | `0x00543a6b` |
| 5 | Init found | init |  | Failed | The server refused to start; the DLL is unloaded and the player sees an error. | `handle_set = 0` | `FreeLibrary` `d2_DestroyForm` `d2_ShowModalMessageBox` | `0x00543a3b` |
| 6 | Server running | lobby-cancel |  | Freed after lobby cancel | The host left the lobby; after one second the server DLL is unloaded. | `handle_set = 0` | `Sleep` `FreeLibrary` | `0x00543ad0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | LoadLibraryA | A hosted game starts and the client loads the server library. |
| `resolve` | GetProcAddress("Init") | The client looks up the Init entry of the server library. |
| `init` | Call Init | The client calls Init so the server starts inside the host process. |
| `lobby-cancel` | Lobby cancelled | The host leaves the multiplayer lobby before the game starts. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `load_ok` | input | bool | 1 |  | LoadLibraryA returned a handle. |
| `proc_ok` | input | bool | 1 |  | GetProcAddress(handle, "Init") returned an address. |
| `init_ok` | input | bool | 1 |  | Init(nt_LocalSessionInfo) returned nonzero. |
| `handle_set` | output | bool | 0 |  | nt_ServerDllHandle != 0. |
| `session_running` | output | bool | 0 |  | gm_GameSessionRunning (0x77497c). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunGameLoop` | native disassembly | NEAR_MATCHING | GOLDTL `0x005438c0` | [`main_RunGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c) |

## Notes

- Read from the GoldTL bytes of main_RunGameLoop (SIZE_MISMATCH).
- No FreeLibrary call for a running server exists in main_RunGameLoop after the lobby. Where the handle is released at session end is outside this function.

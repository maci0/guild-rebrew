# Server thread lifecycle (Init, Exit)

Generated from [`data/server/server-thread-lifecycle.json`](../../data/server/server-thread-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md)

Creation and shutdown of the server thread in server.dll. Init starts ServerMainThread and keeps the handle. Exit raises srv_ShutdownRequested, waits until the thread clears it, then terminates the thread and closes the handle.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-thread-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 6 | 8 | `srv_ThreadHandle, srv_ShutdownRequested` |

Reviewed: a second reader compared every transition with the code.

![Server thread lifecycle (Init, Exit)](../../svg/server/server-thread-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No thread" as s0
    state "Thread running" as s1
    state "Exit waits" as s2
    state "Thread ended on its own" as s3
    state "Exit waits without a thread" as s4
    state "Thread terminated" as s5
    [*] --> s0
    s0 --> s1: init [create_ok]
    s0 --> s0: init
    s0 --> s0: exit
    s1 --> s2: exit
    s1 --> s3: thread-aborts
    s2 --> s5: thread-sees-flag
    s2 --> s4: thread-aborts
    s3 --> s4: exit
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No thread | `0` | initial | No server is running. srv_ThreadHandle is 0. |  |
| Thread running |  | normal | ServerMainThread runs. Its phases are in server-main-thread-phases. |  |
| Exit waits |  | normal | The host ends the game and waits until the server has stopped. srv_ShutdownRequested is 1. Exit sleeps 10 ms per poll until the thread writes 0. |  |
| Thread ended on its own |  | normal | The thread returned after srv_CleanupSockets. The handle is still stored and the flag was not touched. |  |
| Exit waits without a thread |  | normal | Exit set the flag after the thread had already returned, or the thread returned before it read the flag. Nothing in the reviewed code writes 0 again. |  |
| Thread terminated |  | final | TerminateThread and CloseHandle ran. The handle variable keeps its old value. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No thread | init | `create_ok` | Thread running | The host game starts the server and the thread begins to run. | `ret = 1` | `CreateThread` `ServerMainThread` | `Init:8` |
| 1 | No thread | init |  | No thread | CreateThread failed. The handle stays 0. | `ret = 0` |  | `Init:9` |
| 2 | No thread | exit |  | No thread | Exit returns at once when the handle is 0. |  |  | `Exit:3` |
| 3 | Thread running | exit |  | Exit waits | The host game asks the server to stop and waits for it. | `shutdown_requested = 1` |  | `Exit:6` |
| 4 | Thread running | thread-aborts |  | Thread ended on its own | The server stopped by itself after an error or because the host left the lobby. |  | `srv_CleanupSockets` | `ServerMainThread:585` |
| 5 | Exit waits | thread-sees-flag |  | Thread terminated | The thread clears the flag and returns (ServerMainThread:424). Exit leaves its wait loop (Exit:9) and terminates the thread handle (Exit:11). | `shutdown_requested = 0` | `TerminateThread` `CloseHandle` | `ServerMainThread:423` |
| 6 | Exit waits | thread-aborts |  | Exit waits without a thread | The server thread ends because of an error while the host waits for it to stop. cleanup_and_exit does not clear the flag, so the wait never ends. |  |  | `ServerMainThread:585` |
| 7 | Thread ended on its own | exit |  | Exit waits without a thread | The host game asks an already ended server to stop and waits for an answer that cannot come. | `shutdown_requested = 1` |  | `Exit:6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | Init(param) | The host game calls the DLL export with the 0x6a byte session record. |
| `exit` | Exit() | The host game calls the DLL export. |
| `thread-sees-flag` | Game loop pass reads the flag | ServerMainThread reaches the top of its game loop with srv_ShutdownRequested set. |
| `thread-aborts` | Thread leaves through cleanup_and_exit | A transfer error, a full command buffer or the host leaving the lobby ends the thread. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `create_ok` | input | bool | 1 |  | CreateThread returned a handle. |
| `shutdown_requested` | output | bool | 0 |  | srv_ShutdownRequested. |
| `ret` | output | int | 0 |  | Return value of Init. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `Init` | C source | EXACT | SERVER `0x10009320` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `Exit` | C source | EXACT | SERVER `0x10009350` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The flag is cleared only at ServerMainThread:424, inside the game loop. The lobby loop and the receive loop leave their loop when the flag is set (ServerMainThread:73, ServerMainThread:206) and continue with the next phase, so the flag is cleared only once the thread reaches the game loop.
- The send loop (ServerMainThread:259) and the player allocation loop (ServerMainThread:368) do not test the flag.
- exit-blocked follows from the code paths above. It was not observed at run time.
- SERVERDE: Init uses _beginthread and treats -1 as failure. Exit does not call TerminateThread or CloseHandle (Exit:10).

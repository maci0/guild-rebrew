# srv_Init and listen socket setup

Generated from [`data/server/server-startup-init.json`](../../data/server/server-startup-init.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md)

Server start up: thread priority, log and allocator, game files, world reset, then the non blocking TCP listen socket. Each step either continues or jumps to a failure exit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-startup-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 16 | 22 | `position in srv_Init and srv_CreateListenSocket; result in srv_ListenSocket` |

Reviewed: a second reader compared every transition with the code.

![srv_Init and listen socket setup](../../svg/server/server-startup-init.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Thread and runtime" as s0
    state "Open game files" as s1
    state "Reset world" as s2
    state "Reset 8 slots" as s3
    state "WSAStartup(0x101)" as s4
    state "SO_REUSEADDR" as s5
    state "Option 0xFFFFFF7F" as s6
    state "Option 0x1002 = 0x20000" as s7
    state "Option 0x1001 = 0x20000" as s8
    state "FIONBIO" as s9
    state "bind" as s10
    state "listen backlog 5" as s11
    state "shutdown and closesocket" as s12
    state "Listening" as s13
    state "Game files missing" as s14
    state "Socket setup failed" as s15
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step [gm_open_ok]
    s1 --> s14: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step [socket_ok]
    s4 --> s15: step
    s5 --> s6: step [reuse_ok]
    s5 --> s12: step
    s6 --> s7: step [linger_ok]
    s6 --> s12: step
    s7 --> s8: step [opt1002_ok]
    s7 --> s12: step
    s8 --> s9: step [opt1001_ok]
    s8 --> s12: step
    s9 --> s10: step [nonblock_ok]
    s9 --> s12: step
    s10 --> s11: step [bind_ok]
    s10 --> s12: step
    s11 --> s13: step [listen_ok]
    s11 --> s12: step
    s12 --> s15: step
    s13 --> [*]
    s14 --> [*]
    s15 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Thread and runtime |  | initial | The server gets its priority, its log and its memory. SetThreadPriority(current, 2), InitializeLogAndErrorHandler(srv_CleanupSockets, 0, 0, 3), m_init(0x7fa6). |  |
| Open game files |  | normal | The server loads the same building and object data as the clients. gm_Open on srv_GameDataPath + "data\\". |  |
| Reset world |  | normal | The world is emptied: all characters are removed and the table of public offices is reset. Calls gm_KillAllSpieler and srv_InitBuildingTypeTable. |  |
| Reset 8 slots |  | normal | For the 8 player slots: flags = 0, socket = -1. The ninth (overflow) slot is not touched. |  |
| WSAStartup(0x101) |  | normal | Winsock is started and the TCP socket is created. |  |
| SO_REUSEADDR |  | normal | The port may be reused right after a restart. |  |
| Option 0xFFFFFF7F |  | normal | Closing the socket shall not wait for unsent data. |  |
| Option 0x1002 = 0x20000 |  | normal | A 128 KB socket buffer is requested. |  |
| Option 0x1001 = 0x20000 |  | normal | The second 128 KB socket buffer is requested. |  |
| FIONBIO |  | normal | The socket is switched to non blocking so that the lobby loop can poll it. |  |
| bind |  | normal | The socket is bound to the configured port on all addresses. |  |
| listen backlog 5 |  | normal | The socket starts to queue up to five waiting clients. |  |
| shutdown and closesocket |  | normal | Label close_sock. |  |
| Listening |  | final | Players can connect to the server. srv_ListenSocket holds the handle and srv_AllPlayersSynced is 0. |  |
| Game files missing |  | final | Log "Could not open gamefiles path:%s". No socket is created. |  |
| Socket setup failed |  | final | WSACleanup ran, srv_ListenSocket is -1, log "***ERROR: Initialization of Socket failed!". |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Thread and runtime | step |  | Open game files | The server thread raises its priority and starts logging and memory management. |  | `SetThreadPriority` `InitializeLogAndErrorHandler` `m_init` | `srv_Init:7` |
| 1 | Open game files | step | `gm_open_ok` | Reset world | The game data directory was found. |  | `gm_Open` | `srv_Init:13` |
| 2 | Open game files | step |  | Game files missing | The game data directory is missing, so the server has no world rules and opens no socket. |  |  | `srv_Init:14` |
| 3 | Reset world | step |  | Reset 8 slots | Old players are removed and the table of public offices (amt_OfficeSlots) is rebuilt. Despite its name, srv_InitBuildingTypeTable fills the office table. |  | `gm_KillAllSpieler` `srv_InitBuildingTypeTable` | `srv_Init:18` |
| 4 | Reset 8 slots | step |  | WSAStartup(0x101) | All player seats are marked free. |  |  | `srv_CreateListenSocket:9` |
| 5 | WSAStartup(0x101) | step | `socket_ok` | SO_REUSEADDR | The network library is up and a TCP socket exists. |  | `WSAStartup` `socket` | `srv_CreateListenSocket:18` |
| 6 | WSAStartup(0x101) | step |  | Socket setup failed | Windows gave no socket, so the server cannot accept players. | `listen_socket = -1` | `WSACleanup` | `srv_CreateListenSocket:21` |
| 7 | SO_REUSEADDR | step | `reuse_ok` | Option 0xFFFFFF7F | The port can be used again right after a restart; that option was accepted. |  |  | `srv_CreateListenSocket:27` |
| 8 | SO_REUSEADDR | step |  | shutdown and closesocket | The option was refused, so the socket is abandoned. |  |  | `srv_CreateListenSocket:28` |
| 9 | Option 0xFFFFFF7F | step | `linger_ok` | Option 0x1002 = 0x20000 | Closing will not wait for unsent data; that option was accepted. |  |  | `srv_CreateListenSocket:33` |
| 10 | Option 0xFFFFFF7F | step |  | shutdown and closesocket | The option was refused, so the socket is abandoned. |  |  | `srv_CreateListenSocket:34` |
| 11 | Option 0x1002 = 0x20000 | step | `opt1002_ok` | Option 0x1001 = 0x20000 | The 128 KB receive buffer was accepted. |  |  | `srv_CreateListenSocket:39` |
| 12 | Option 0x1002 = 0x20000 | step |  | shutdown and closesocket | The 128 KB receive buffer was refused, so the server gives up this socket. Logs s_Cant_set_SO_RCVBUF. |  |  | `srv_CreateListenSocket:41` |
| 13 | Option 0x1001 = 0x20000 | step | `opt1001_ok` | FIONBIO | The 128 KB send buffer was accepted. |  |  | `srv_CreateListenSocket:47` |
| 14 | Option 0x1001 = 0x20000 | step |  | shutdown and closesocket | The 128 KB send buffer was refused, so the server gives up this socket. Logs s_Cant_set_SO_SNDBUF. |  |  | `srv_CreateListenSocket:49` |
| 15 | FIONBIO | step | `nonblock_ok` | bind | The socket no longer blocks. |  |  | `srv_CreateListenSocket:55` |
| 16 | FIONBIO | step |  | shutdown and closesocket | Non blocking mode was refused, so the socket is abandoned. |  |  | `srv_CreateListenSocket:56` |
| 17 | bind | step | `bind_ok` | listen backlog 5 | The port is reserved for the server. |  |  | `srv_CreateListenSocket:63` |
| 18 | bind | step |  | shutdown and closesocket | The port could not be reserved, for example because another program uses it. |  |  | `srv_CreateListenSocket:64` |
| 19 | listen backlog 5 | step | `listen_ok` | Listening | The server is open and players can connect. | `listen_socket = 1` |  | `srv_CreateListenSocket:68` |
| 20 | listen backlog 5 | step |  | shutdown and closesocket | Listening failed, so the socket is abandoned. |  |  | `srv_CreateListenSocket:69` |
| 21 | shutdown and closesocket | step |  | Socket setup failed | The half built socket is closed and the server stays without a listen socket. | `listen_socket = -1` | `shutdown` `closesocket` `WSACleanup` | `srv_CreateListenSocket:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Next call | The next statement group runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `gm_open_ok` | input | bool | 1 |  | gm_Open(GamePath + "data\\") returned 0 or more. |
| `socket_ok` | input | bool | 1 |  | socket(2, 1, 6) did not return -1. |
| `reuse_ok` | input | bool | 1 |  | setsockopt option 4 (SO_REUSEADDR) succeeded. |
| `linger_ok` | input | bool | 1 |  | setsockopt option 0xFFFFFF7F (SO_DONTLINGER) succeeded. |
| `opt1002_ok` | input | bool | 1 |  | setsockopt option 0x1002 with 0x20000 succeeded. |
| `opt1001_ok` | input | bool | 1 |  | setsockopt option 0x1001 with 0x20000 succeeded. |
| `nonblock_ok` | input | bool | 1 |  | ioctlsocket 0x8004667E (FIONBIO) succeeded. |
| `bind_ok` | input | bool | 1 |  | bind to INADDR_ANY and srv_ListenPort succeeded. |
| `listen_ok` | input | bool | 1 |  | listen(sock, 5) succeeded. |
| `listen_socket` | output | int | 0 | 0 = not set, 1 = valid handle, -1 = failed | srv_ListenSocket: 1 stands for a valid handle, -1 for failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_Init` | C source | EXACT | SERVER `0x10009d30` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_CreateListenSocket` | C source | EXACT | SERVER `0x10009e60` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- srv_Init is declared int but has no return statement. ServerMainThread does not read a result.
- The source comments at srv_CreateListenSocket:37 and srv_CreateListenSocket:45 call option 0x1002 SO_SNDBUF and 0x1001 SO_RCVBUF. The log strings on the two failure paths say RCVBUF for 0x1002 and SNDBUF for 0x1001.

# ServerMainThread phases

Generated from [`data/server/server-main-thread-phases.json`](../../data/server/server-main-thread-phases.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md)

The phases of the dedicated server thread: read configuration, open the listen socket, run the lobby, pick the host, receive the host's savegame, relay it to every connected client, the host included, wait for player allocation, then run the game loop. Each phase is a polling loop that ends when its slot flag condition holds.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-main-thread-phases)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 16 | 27 | `position in ServerMainThread (local phase_complete ends each loop)` |

Reviewed: a second reader compared every transition with the code.

![ServerMainThread phases](../../svg/server/server-main-thread-phases.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read configuration" as s0
    state "srv_Init" as s1
    state "Lobby loop" as s2
    state "Mark slots in game" as s3
    state "Host found?" as s4
    state "Send start commands" as s5
    state "Receive savegame from host" as s6
    state "srv_RecvGame" as s7
    state "Saved network game?" as s8
    state "Relay savegame to clients" as s9
    state "Free download buffer" as s10
    state "Wait for player allocation" as s11
    state "Send go command" as s12
    state "Game loop" as s13
    state "Thread returned" as s14
    state "cleanup_and_exit" as s15
    [*] --> s0
    s0 --> s1: advance
    s1 --> s2: advance
    s2 --> s3: advance
    s2 --> s3: shutdown
    s2 --> s15: io-fail
    s2 --> s15: host-leaves
    s3 --> s4: advance
    s4 --> s5: [host_found]
    s4 --> s5
    s5 --> s6: advance
    s5 --> s15: io-fail
    s6 --> s7: advance
    s6 --> s7: shutdown
    s6 --> s15: io-fail
    s7 --> s8: advance
    s8 --> s9: [!save_flag4]
    s8 --> s10
    s9 --> s10: advance
    s9 --> s15: io-fail
    s10 --> s11: advance [!save_flag4]
    s10 --> s12: advance
    s11 --> s12: advance
    s11 --> s15: io-fail
    s12 --> s13: advance
    s12 --> s15: io-fail
    s13 --> s14: shutdown
    s13 --> s15: io-fail
    s14 --> [*]
    s15 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read configuration |  | initial | Reads Port (default 0x1d6b) and GamePath from game.ini next to the module. srv_MaxPlayers is 2 unless the session record has type 1 or 4, then it is the byte at +0x26. |  |
| srv_Init |  | normal | Logging, allocator, game files, listen socket. The result is not checked. Logs "Waiting for %li Connection(s)" and seeds rand with timeGetTime. | [srv_Init and listen socket setup](server-startup-init.md) |
| Lobby loop |  | normal | Accepts connections and broadcasts the session until srv_MaxPlayers slots are connected and all have flag 0x800. | [Server lobby loop pass](server-lobby-loop.md) |
| Mark slots in game |  | normal | Every slot with flag 1 gets flag 0x200 cleared and 0x4004 set. Then the first slot with 0x400 is searched. | [Host selection](server-host-selection.md) |
| Host found? |  | choice | The server checks whether a host seat exists. |  |
| Send start commands |  | normal | Sleep(2000). Each connected slot gets command 4 with payload 9 (slot has flag 8) or 2, then command 0x20 sub 7 with a running index. |  |
| Receive savegame from host |  | normal | Log "Receiving Data". Loops until no slot has flag 8. | [Savegame upload from the host](server-save-upload.md) |
| srv_RecvGame |  | normal | Parses the uploaded savegame into the server world (machine ls-server-recv-game in the loadsave slice). The return value is ignored. Log "Initializing Client(s)". |  |
| Saved network game? |  | choice | The server checks whether the uploaded save is a saved network game that the clients already have. |  |
| Relay savegame to clients |  | normal | Log "Sending data...". Loops until no slot has flag 4. The host slot also got flag 4 at mark-ingame, so it receives its own savegame back. | [Savegame relay to one client](server-save-relay.md) |
| Free download buffer |  | normal | Every client has the world, so the server's copy of the savegame is thrown away. m_FreeTracked(srv_DownloadState.buffer), then buffer and total_size are set to 0. |  |
| Wait for player allocation |  | normal | Log "Waiting for allocation of Player(s)". Every connected slot gets flag 0x10. Loops until no slot has 0x10. srv_LoadBuf clears it when the slot's next command is queued. |  |
| Send go command |  | normal | Each connected slot gets command 4 with payload 4. Log "Let's go!". |  |
| Game loop |  | normal | Clock advance, sync handling and network I/O every 30 ms. | [Server game loop pass (sync and clock)](server-game-loop-tick.md) |
| Thread returned |  | final | Normal end after a shutdown request. The sockets stay open. |  |
| cleanup_and_exit |  | final | The server shuts down and all players are disconnected. srv_CleanupSockets closes every used slot socket and the listen socket, calls WSACleanup, clears the game world and shuts the allocator and the log down. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read configuration | advance |  | srv_Init | Configuration is read and the server starts its subsystems. |  |  | `ServerMainThread:34` |
| 1 | srv_Init | advance |  | Lobby loop | The server is set up and opens the lobby. |  | `srv_Init` `srand` | `ServerMainThread:63` |
| 2 | Lobby loop | advance |  | Mark slots in game | All expected players are in the lobby and ready, so the game starts. phase_complete is 1. |  |  | `ServerMainThread:88` |
| 3 | Lobby loop | shutdown |  | Mark slots in game | The break leaves the loop. The thread continues with the next phase. |  |  | `ServerMainThread:73` |
| 4 | Lobby loop | io-fail |  | cleanup_and_exit | Log "Datatransfer failed => terminating". | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:113` |
| 5 | Lobby loop | host-leaves |  | cleanup_and_exit | Log "Terminating, serving host requested <<END OF SESSION>>". | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:136` |
| 6 | Mark slots in game | advance |  | Host found? | All lobby players are marked as in game and the host is looked up. |  |  | `ServerMainThread:153` |
| 7 | Host found? | automatic | `host_found` | Send start commands | The host slot gets flag 8 (uploader). |  |  | `ServerMainThread:221` |
| 8 | Host found? | automatic |  | Send start commands | No slot has 0x400. srv_CleanupSockets runs and the code falls into send_start_commands. | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:171` |
| 9 | Send start commands | advance |  | Receive savegame from host | Every client was told whether to upload or to wait for the world data, and its player index. |  | `srv_PutConnSCommand` | `ServerMainThread:203` |
| 10 | Send start commands | io-fail |  | cleanup_and_exit | A start command could not be queued to a client. | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:185` |
| 11 | Receive savegame from host | advance |  | srv_RecvGame | The host finished uploading the savegame. |  |  | `ServerMainThread:210` |
| 12 | Receive savegame from host | shutdown |  | srv_RecvGame | The break leaves the loop. srv_RecvGame still runs. |  |  | `ServerMainThread:206` |
| 13 | Receive savegame from host | io-fail |  | cleanup_and_exit | A connection failed during the upload. | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:228` |
| 14 | srv_RecvGame | advance |  | Saved network game? | The uploaded savegame was read into the server's world. |  | `srv_RecvGame` | `ServerMainThread:251` |
| 15 | Saved network game? | automatic | `!save_flag4` | Relay savegame to clients | A new game: the clients need the world data from the server. |  |  | `ServerMainThread:256` |
| 16 | Saved network game? | automatic |  | Free download buffer | Flag 4 is cleared on every slot without sending data. |  |  | `ServerMainThread:336` |
| 17 | Relay savegame to clients | advance |  | Free download buffer | Every client received the full savegame. |  |  | `ServerMainThread:259` |
| 18 | Relay savegame to clients | io-fail |  | cleanup_and_exit | A connection failed during the relay. | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:312` |
| 19 | Free download buffer | advance | `!save_flag4` | Wait for player allocation | A new game: the clients now create their player characters. |  | `m_FreeTracked` | `ServerMainThread:352` |
| 20 | Free download buffer | advance |  | Send go command | A saved network game already holds the players, so allocation is skipped. |  | `m_FreeTracked` | `ServerMainThread:345` |
| 21 | Wait for player allocation | advance |  | Send go command | Every client created its player character. |  |  | `ServerMainThread:369` |
| 22 | Wait for player allocation | io-fail |  | cleanup_and_exit | A connection failed while waiting for player creation. | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:381` |
| 23 | Send go command | advance |  | Game loop | All clients were told to start and play begins. |  | `srv_PutConnSCommand` | `ServerMainThread:420` |
| 24 | Send go command | io-fail |  | cleanup_and_exit | The go command could not be queued to a client. | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:413` |
| 25 | Game loop | shutdown |  | Thread returned | The host game asked the server to stop during play. | `flag_cleared = 1` |  | `ServerMainThread:423` |
| 26 | Game loop | io-fail |  | cleanup_and_exit | A connection or a command buffer failed during play. | `sockets_cleaned = 1` | `srv_CleanupSockets` | `ServerMainThread:560` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `advance` | Phase condition holds | The straight line code of the phase finished or its wait loop ended. |
| `shutdown` | srv_ShutdownRequested is set | Exit raised the flag. |
| `io-fail` | Transfer or queue error | srv_LoadBuf, ProcessSendData, cm_ProcessCommandQueue or srv_PutConnSCommand returned -1. |
| `host-leaves` | Host slot has flag 0x1000 | The lobby loop finds a slot with 0x1000 and 0x400. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `host_found` | input | bool | 1 |  | A slot carries flag 0x400 when the lobby ends. |
| `save_flag4` | input | bool | 0 |  | g_host_flags & 4. g_host_flags is the flag byte at offset 4 of the uploaded save header (g_save_info). |
| `sockets_cleaned` | output | bool | 0 |  | srv_CleanupSockets ran. |
| `flag_cleared` | output | bool | 0 |  | The thread wrote 0 to srv_ShutdownRequested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_CleanupSockets` | C source | EXACT | SERVER `0x1000a010` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Host selection](server-host-selection.md): Which connection is the host. Flag 0x400 is given to the connection accepted into slot index 0. If the host asks to leave during the lobby the server ends. After the lobby the first slot with 0x400 gets flag 8 and uploads the savegame.
- [Savegame relay to one client](server-save-relay.md): For each slot with flag 4 the server sends the uploaded savegame: one command 8 with the total size, then one command 9 with 0x80 bytes per loop pass. The slot's offset in srv_DownloadState.slots tracks the progress. Flag 4 is cleared when the offset reaches the total size.
- [Savegame upload from the host](server-save-upload.md): The host slot (flag 8) sends the savegame to the server. Command 8 announces the size, each command 9 carries 0x80 bytes. When the received count reaches the size, flag 8 is cleared and the receive loop of ServerMainThread ends.
- [Server game loop pass (sync and clock)](server-game-loop-tick.md): One pass of the server game loop. It forwards held sync commands once every connected slot has one, starts the clock when every slot reported ready, advances the game clock by one minute per tick interval, sends the clock to all clients, ends the round at hour 23 and then moves network data and executes queued commands.
- [Server lobby loop pass](server-lobby-loop.md): One pass of the lobby loop in ServerMainThread. It counts connected slots, accepts a new connection, tests whether all players are ready, broadcasts the session record, moves network data and closes slots that asked to leave. The loop ends when the slot count equals srv_MaxPlayers and every connected slot has flag 0x800.
- [srv_Init and listen socket setup](server-startup-init.md): Server start up: thread priority, log and allocator, game files, world reset, then the non blocking TCP listen socket. Each step either continues or jumps to a failure exit.

## Notes

- A receive timeout or socket error on one client makes srv_LoadBuf or ProcessSendData return -1, which ends the whole thread through cleanup_and_exit in every phase.
- In the no host path (ServerMainThread:171) srv_CleanupSockets runs and execution continues into send_start_commands. The code does not return there.
- srv_Init has no checked result. If the listen socket could not be opened, srv_AcceptConnections returns -1 on every lobby pass.
- SERVERDE: every loop pass sleeps 15 ms instead of 30 ms, and the receive, send and allocation loops sleep only on every 16th pass (server-transfer-sleep-throttle). The thread function returns void.

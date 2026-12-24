# Server connection slot flag word

Generated from [`data/server/server-connection-slot.json`](../../data/server/server-connection-slot.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md)

Life of one client connection slot on the server, expressed by the flag dword at the start of the slot. The server thread and the lobby and system message handlers set and clear the bits. Each phase of ServerMainThread waits on one of them.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-connection-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 11 | 23 | `*(unsigned int*)(srv_ConnectionSlots + n * 0x264264)` |

Reviewed: a second reader compared every transition with the code.

![Server connection slot flag word](../../svg/server/server-connection-slot.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Hello expected" as s1
    state "Lobby" as s2
    state "Leave requested" as s3
    state "In game, needs savegame" as s4
    state "Uploads savegame" as s5
    state "Savegame present" as s6
    state "Awaits player allocation" as s7
    state "Player allocated" as s8
    state "Playing" as s9
    state "Server terminates" as s10
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: accept
    s1 --> s2: first-packet
    s2 --> s0: lobby-join [(flags & 0x6000) == 0x2000 && game_full]
    s2 --> s2: lobby-join [(flags & 0x6000) == 0x2000]
    s2 --> s2: lobby-ready [(flags & 0x6000) == 0 && ready_value]
    s2 --> s2: lobby-ready [(flags & 0x6000) == 0]
    s2 --> s3: lobby-leave [(flags & 0x6000) == 0]
    s3 --> s10: reap [flags & 0x400]
    s3 --> s0: reap
    s2 --> s4: lobby-end
    s1 --> s4: lobby-end
    s4 --> s5: host-selected [flags & 0x400]
    s5 --> s4: upload-done
    s4 --> s6: data-done
    s6 --> s7: alloc-phase [!save_flag4]
    s6 --> s9: go [save_flag4]
    s7 --> s8: alloc-command
    s8 --> s9: go
    s9 --> s9: sysmsg-ready
    s9 --> s9: sysmsg-sync
    s9 --> s9: sync-forwarded [flags & 0x40]
    s9 --> s9: tick-start [flags & 0x20]
    any_state --> s0: drop
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0` | initial | Flag word 0, socket -1. |  |
| Hello expected | `0x2103` | normal | Used, hello expected, send idle, not yet joined. |  |
| Lobby | `0x200` | normal | Flag 0x200 set, 0x2 clear. 0x2000 is cleared by the join command, 0x800 follows the ready command. |  |
| Leave requested | `0x3000` | normal | Flags 0x1000 and 0x2000 set. |  |
| In game, needs savegame | `0x4004` | normal | 0x200 cleared, 0x4000 and 0x4 set. |  |
| Uploads savegame | `0x8` | normal | Host only. Packets are treated as upload commands 8 and 9. |  |
| Savegame present |  | normal | The client holds the world data and waits for the next start step (flag 4 clear). |  |
| Awaits player allocation | `0x10` | normal | The client must create its player character before the game starts. |  |
| Player allocated |  | normal | The client created its player character and waits for the go command (flag 0x10 clear). |  |
| Playing |  | normal | Flags 0x20 (ready for the next tick) and 0x40 (sync command held) toggle here. | [srv_LoadBuf packet routing](server-packet-dispatch.md) |
| Server terminates |  | final | The host asked to leave during the lobby. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | accept |  | Hello expected | A new client takes the seat. The first seat makes its client the host. | `flags = slot_index == 0 ? 0x2503 : 0x2103` |  | `srv_AcceptConnections:59` |
| 1 | Hello expected | first-packet |  | Lobby | A packet of type 3 is answered with type 3, the connection id and the host marker. Other types get no answer. Flags 0x80 and 0x2 are cleared in both cases. | `flags = (flags & 0xffffff7d) \| 0x200` | `srv_PutConnSCommand` | `srv_LoadBuf:67` |
| 2 | Lobby | lobby-join | `(flags & 0x6000) == 0x2000 && game_full` | Free | The game is full: the client gets a type 2 reply, "Game is full" is logged and its connection is closed, which frees the seat. The server thread keeps running. | `flags = 0` | `srv_PutConnSCommand` `cm_ClosePlayerConnection` | `lb_ExPlayerHasJoined:37` |
| 3 | Lobby | lobby-join | `(flags & 0x6000) == 0x2000` | Lobby | The client reports that it entered the lobby and sent its player record. | `flags &= ~0x2000` |  | `lb_ExPlayerHasJoined:132` |
| 4 | Lobby | lobby-ready | `(flags & 0x6000) == 0 && ready_value` | Lobby | The player ticks ready in the lobby. | `flags \|= 0x800` |  | `lb_ExPlayerReadyStatus:27` |
| 5 | Lobby | lobby-ready | `(flags & 0x6000) == 0` | Lobby | The player takes back the ready mark. | `flags &= ~0x800` |  | `lb_ExPlayerReadyStatus:30` |
| 6 | Lobby | lobby-leave | `(flags & 0x6000) == 0` | Leave requested | The player leaves the lobby and all others are told. | `flags \|= 0x3000` |  | `lb_BroadcastStateChange:13` |
| 7 | Leave requested | reap | `flags & 0x400` | Server terminates | The leaving player is the host, so the whole session ends. |  |  | `ServerMainThread:136` |
| 8 | Leave requested | reap |  | Free | The leaving player's seat is released for another client. | `flags = 0` | `cm_ClosePlayerConnection` | `ServerMainThread:145` |
| 9 | Lobby | lobby-end |  | In game, needs savegame | The lobby is over and the client now waits for the world data. | `flags = (flags & 0xfffffdff) \| 0x4004` |  | `ServerMainThread:156` |
| 10 | Hello expected | lobby-end |  | In game, needs savegame | The loop at ServerMainThread:153 tests only mask 1 (used), so a client that never sent its hello is moved on as well. | `flags = (flags & 0xfffffdff) \| 0x4004` |  | `ServerMainThread:156` |
| 11 | In game, needs savegame | host-selected | `flags & 0x400` | Uploads savegame | The host is told to upload its savegame to the server. | `flags \|= 8` |  | `ServerMainThread:221` |
| 12 | Uploads savegame | upload-done |  | In game, needs savegame | The host has sent the whole savegame. | `flags &= ~8` |  | `srv_LoadBuf:114` |
| 13 | In game, needs savegame | data-done |  | Savegame present | The player's client has the world and needs no more data. Flag 4 is cleared when the relay offset reaches total_size, or at ServerMainThread:339 without a transfer when g_host_flags & 4 is set. | `flags &= ~4` |  | `ServerMainThread:301` |
| 14 | Savegame present | alloc-phase | `!save_flag4` | Awaits player allocation | A new game needs every client to create its player character. | `flags \|= 0x10` |  | `ServerMainThread:362` |
| 15 | Savegame present | go | `save_flag4` | Playing | A saved network game already contains the players, so the client can start at once. |  | `srv_PutConnSCommand` | `ServerMainThread:412` |
| 16 | Awaits player allocation | alloc-command |  | Player allocated | The client's player creation command arrived and was queued for execution. | `flags &= 0xffffff6f` | `srv_QueueCommandForProcessing` | `srv_LoadBuf:138` |
| 17 | Player allocated | go |  | Playing | The server tells the client that the game begins. |  | `srv_PutConnSCommand` | `ServerMainThread:412` |
| 18 | Playing | sysmsg-ready |  | Playing | The client reports that it finished its round start work and is ready for the clock. | `flags \|= 0x20` |  | `SERVER.cm_ExSysMessage:5` |
| 19 | Playing | sysmsg-sync |  | Playing | The client waits for the other players at a sync point, and the server keeps its sync command back. cm_ProcessCommandQueue copies the command to slot + 0x264154 instead of broadcasting it (cm_ProcessCommandQueue:77). | `flags \|= 0x40` |  | `SERVER.cm_ExSysMessage:9` |
| 20 | Playing | sync-forwarded | `flags & 0x40` | Playing | The server returns the held sync command once every client has sent one, so all clients continue together. | `flags &= ~0x40` | `srv_PutConnSCommand` | `ServerMainThread:460` |
| 21 | Playing | tick-start | `flags & 0x20` | Playing | All clients are ready, so the ready marks are used up and the clock starts. | `flags &= ~0x20` |  | `ServerMainThread:490` |
| 22 | any state | drop |  | Free | Flag word 0, socket -1, id 0, 0x57 bytes at +0x26420c cleared. Log "Connection dropped.". | `flags = 0` | `shutdown` `closesocket` | `cm_ClosePlayerConnection:5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | Connection accepted | srv_AcceptConnections picked this slot. |
| `first-packet` | First packet | A complete packet arrives while flag 0x2 is set. |
| `lobby-join` | Lobby command 2 | lb_ExPlayerHasJoined. |
| `lobby-ready` | Lobby command 1 | lb_ExPlayerReadyStatus with ready_value. |
| `lobby-leave` | Lobby command 3 | lb_BroadcastStateChange. |
| `reap` | Lobby loop sees 0x1000 | The lobby loop finds the leave mark on this seat. |
| `lobby-end` | Lobby complete | ServerMainThread leaves the lobby loop. |
| `host-selected` | Host search | ServerMainThread searches the first slot with 0x400. |
| `upload-done` | Upload complete | srv_DownloadReceivedBytes reached total_size. |
| `data-done` | Savegame relayed or skipped | The client has the world data, either relayed by the server or already on its disk. |
| `alloc-phase` | Allocation phase starts | The server starts waiting for the players to create their characters. |
| `alloc-command` | Next command queued | First complete packet while flag 0x10 is set. |
| `go` | Go command sent | Command 4 with payload 4. |
| `sysmsg-ready` | System message 1 | cm_ExSysMessage with sub command 1. |
| `sysmsg-sync` | System message 0xe | cm_ExSysMessage with sub command 0xe. |
| `sync-forwarded` | Held sync sent back | Every client reached the sync point and the server releases them together. |
| `tick-start` | All slots ready | Every connected slot has flag 0x20. |
| `drop` | Connection closed | cm_ClosePlayerConnection after a timeout, a socket error or a leave request. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_index` | input | int | 0 | 0..7 | Index of the slot. |
| `ready_value` | input | bool | 1 |  | Dword at +0x18 of the ready command. |
| `save_flag4` | input | bool | 0 |  | g_host_flags & 4 (saved network game). |
| `game_full` | input | bool | 0 |  | The count of used lobby slots that already joined (mask 1 and 0x200 set, 0x2000 clear) has reached srv_MaxPlayers. |
| `flags` | output | int | 0 | 0 = free | The flag word. Bits 0x80 (packet complete) and 0x100 (send idle) toggle in server-recv-framing and server-send-framing and are not tracked here. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_AcceptConnections` | C source | EXACT | SERVER `0x1000a080` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `cm_ClosePlayerConnection` | C source | EXACT | SERVER `0x1000a2e0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `lb_ExPlayerReadyStatus` | C source | EXACT | SERVER `0x100146c0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_ExPlayerHasJoined` | C source | EXACT | SERVER `0x100147b0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_BroadcastStateChange` | C source | EXACT | SERVER `0x10014a50` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `cm_ExSysMessage` | C source | RELOC | SERVER `0x1000efb0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Server connection idle deadline](server-connection-timeout.md): Each slot holds a tick deadline 300000 ms (0x493e0) in the future. Received body data and sent data move it forward. When a recv or send returns 0 after the deadline, the connection is closed. The sockets are non blocking, so a client that is merely idle gets WSAEWOULDBLOCK and is never closed here; recv returns 0 only after the client closed its side.
- [Server incoming command queue of a slot](server-incoming-queue.md): Each slot owns 0x2000 incoming command nodes. srv_QueueCommandForProcessing appends a received command. cm_ProcessCommandQueue unlinks a node before it calls the handler and puts it back on the free list.
- [Server outgoing command queue of a slot](server-outgoing-queue.md): Each slot owns 0x2000 outgoing command nodes of 0x99 bytes. srv_PutConnSCommand takes a node from the free list and appends it to the queue. ProcessSendData copies the head into the send buffer when the buffer is idle and returns the node to the free list.
- [Server overflow connection slot](server-overflow-slot.md): The ninth slot takes a connection when all 8 player slots are used. Its first complete packet is answered with a type 2 command and the connection is closed.
- [Server packet receive framing](server-recv-framing.md): Reassembles one command packet per connection from a non blocking socket. The first 3 bytes (type byte and 16 bit total length) are read first, then the rest. A complete packet sets flag 0x80 and stops further reads until srv_LoadBuf has handled it.
- [Server packet send framing](server-send-framing.md): Sends one outgoing command at a time from the slot's send buffer. ProcessSendData first continues a partly sent packet, then moves queued commands into the buffer while the buffer is idle (flag 0x100).
- [srv_LoadBuf packet routing](server-packet-dispatch.md): Routes each complete packet of a slot by the slot's flag bits. The bits are tested in a fixed order: hello expected, lobby mode, upload, needs savegame, awaits allocation, then the default arm that queues the command for the game.

## Notes

- Bit meanings read from the code: 0x1 used, 0x2 hello expected, 0x4 needs the savegame, 0x8 uploads the savegame, 0x10 awaits player allocation, 0x20 ready for the next clock tick, 0x40 sync command held, 0x80 complete packet waiting, 0x100 send buffer idle, 0x200 lobby mode, 0x400 host, 0x800 ready, 0x1000 leave requested, 0x2000 not yet joined, 0x4000 in game.
- Lobby commands are refused with a type 2 reply when 0x2000 or 0x4000 does not match (lb_ExPlayerReadyStatus:6, lb_ExPlayerHasJoined:14, lb_BroadcastStateChange:7). The lobby handlers belong to the lobby slice and were read only for their flag writes.
- During the phases awaiting-data and data-complete a packet from a slot with flag 4 is answered with type 2, log "Unexpected Request from connection nr %i" (srv_LoadBuf:119).
- A drop caused by a timeout or a socket error inside srv_LoadBuf or ProcessSendData makes them return -1 and the server thread ends ("Datatransfer failed => terminating", see server-main-thread-phases). A drop of a leaving lobby player (ServerMainThread:145) or of a client refused because the game is full (lb_ExPlayerHasJoined:43) does not end the thread.
- The ready command is also refused with a type 2 reply when its id at +0x14 differs from the slot id or its value at +0x18 is above 1 (lb_ExPlayerReadyStatus:13, lb_ExPlayerReadyStatus:18); the flag word stays unchanged.

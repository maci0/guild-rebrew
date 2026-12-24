# Server lobby loop pass

Generated from [`data/server/server-lobby-loop.json`](../../data/server/server-lobby-loop.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md)

One pass of the lobby loop in ServerMainThread. It counts connected slots, accepts a new connection, tests whether all players are ready, broadcasts the session record, moves network data and closes slots that asked to leave. The loop ends when the slot count equals srv_MaxPlayers and every connected slot has flag 0x800.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-lobby-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 13 | `phase_complete (local), slot flags 0x800, 0x1000, 0x400` |

Reviewed: a second reader compared every transition with the code.

![Server lobby loop pass](../../svg/server/server-lobby-loop.svg)

```mermaid
stateDiagram-v2
    state "Loop top" as s0
    state "Count and accept" as s1
    state "Announce due?" as s2
    state "srv_LoadBuf, ProcessSendData" as s3
    state "Slots with 0x1000" as s4
    state "Sleep" as s5
    state "All players ready" as s6
    state "Left by shutdown flag" as s7
    state "Datatransfer failed" as s8
    state "Host ended session" as s9
    [*] --> s0
    s0 --> s7: pass [shutdown]
    s0 --> s1: pass
    s1 --> s2: [connected == max_players && all_ready]
    s1 --> s2
    s2 --> s3: [elapsed_ms ＞ 3000 || phase_complete]
    s2 --> s3
    s3 --> s8: [io_fail]
    s3 --> s4
    s4 --> s9: [leave_flag && leaver_is_host]
    s4 --> s5: [leave_flag]
    s4 --> s5
    s5 --> s6: [phase_complete]
    s5 --> s0
    s6 --> [*]
    s7 --> [*]
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Loop top |  | initial | The server is between two lobby polls. |  |
| Count and accept |  | choice | Counts slots, then calls srv_AcceptConnections. A connection accepted now is counted on the next pass. | [srv_AcceptConnections](server-accept-connection.md) |
| Announce due? |  | choice | The server decides whether to advertise the session now. | [Lobby announce timer](server-lobby-announce-timer.md) |
| srv_LoadBuf, ProcessSendData |  | choice | Lobby messages are received and answers are sent. |  |
| Slots with 0x1000 |  | choice | The server looks for players who asked to leave. |  |
| Sleep |  | choice | Sleep(0x1e), 0xf in SERVERDE. |  |
| All players ready |  | final | Log "SERVER>>>> ALL PLAYER ARE READY" was written in the pass that set phase_complete. |  |
| Left by shutdown flag |  | final | The host game asked the server to stop while the lobby was open. |  |
| Datatransfer failed |  | final | goto cleanup_and_exit. |  |
| Host ended session |  | final | goto cleanup_and_exit. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Loop top | pass | `shutdown` | Left by shutdown flag | The host game asked for a stop, so the lobby wait is cut short. |  |  | `ServerMainThread:73` |
| 1 | Loop top | pass |  | Count and accept | The server counts the players present and lets one more client in. |  | `srv_AcceptConnections` | `ServerMainThread:76` |
| 2 | Count and accept | automatic | `connected == max_players && all_ready` | Announce due? | The table is full and everyone ticked ready, so the lobby can close. | `phase_complete = 1` |  | `ServerMainThread:87` |
| 3 | Count and accept | automatic |  | Announce due? | Players are still missing or not ready. | `phase_complete = 0` |  | `ServerMainThread:92` |
| 4 | Announce due? | automatic | `elapsed_ms > 3000 \|\| phase_complete` | srv_LoadBuf, ProcessSendData | The session record is broadcast so that searching clients see the game and its player count. | `announces++`<br>`elapsed_ms = 0` | `SendBroadcastPacket` | `ServerMainThread:107` |
| 5 | Announce due? | automatic |  | srv_LoadBuf, ProcessSendData | No broadcast is due in this pass. |  |  | `ServerMainThread:107` |
| 6 | srv_LoadBuf, ProcessSendData | automatic | `io_fail` | Datatransfer failed | A client connection failed, which ends the server. |  | `srv_LoadBuf` `ProcessSendData` | `ServerMainThread:113` |
| 7 | srv_LoadBuf, ProcessSendData | automatic |  | Slots with 0x1000 | Lobby traffic was handled without errors. |  | `srv_LoadBuf` `ProcessSendData` | `ServerMainThread:133` |
| 8 | Slots with 0x1000 | automatic | `leave_flag && leaver_is_host` | Host ended session | The host left, so the session ends for everybody. |  |  | `ServerMainThread:136` |
| 9 | Slots with 0x1000 | automatic | `leave_flag` | Sleep | A normal player left and its seat is freed. | `closed_slots++`<br>`leave_flag = 0` | `cm_ClosePlayerConnection` | `ServerMainThread:145` |
| 10 | Slots with 0x1000 | automatic |  | Sleep | Nobody wants to leave the lobby. |  |  | `ServerMainThread:148` |
| 11 | Sleep | automatic | `phase_complete` | All players ready | The lobby is complete and the server moves on to starting the game. |  |  | `ServerMainThread:72` |
| 12 | Sleep | automatic |  | Loop top | The server rests briefly before the next poll. |  |  | `ServerMainThread:150` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | Loop pass | One iteration of while (phase_complete == 0). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `shutdown` | input | bool | 0 |  | srv_ShutdownRequested. |
| `connected` | input | int | 0 | 0..8 | Slots with a non zero flag word, counted before the accept call. |
| `max_players` | input | int | 2 | 1..8 | srv_MaxPlayers. |
| `all_ready` | input | bool | 0 |  | Every non zero slot has flag 0x800. |
| `elapsed_ms` | input | int | 0 |  | timeGetTime() minus last_announce_tick. |
| `io_fail` | input | bool | 0 |  | srv_LoadBuf or ProcessSendData returned -1. |
| `leave_flag` | input | bool | 0 |  | A slot has flag 0x1000. |
| `leaver_is_host` | input | bool | 0 |  | That slot also has flag 0x400. |
| `phase_complete` | output | bool | 0 |  | Local phase_complete. |
| `announces` | output | int | 0 |  | Broadcasts sent. |
| `closed_slots` | output | int | 0 |  | Slots closed by cm_ClosePlayerConnection. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Lobby announce timer](server-lobby-announce-timer.md): Decides when the lobby loop broadcasts the session record. A broadcast goes out when more than 3000 ms passed since the last one, and once more in the pass that completes the lobby.
- [srv_AcceptConnections](server-accept-connection.md): Accepts at most one pending TCP connection per call and prepares a connection slot. The first slot with a zero flag word is used. When all 8 are taken the ninth (overflow) slot is used if it is free.

## Notes

- The comparison at ServerMainThread:87 is equality. With more connected slots than srv_MaxPlayers the loop cannot end.
- The leave check and the sleep still run in the pass that sets phase_complete.
- The leave check walks all 8 slots in one pass and closes every slot with flag 0x1000 that lacks 0x400, so several players can be dropped in the same pass; closed_slots counts one. Only slot 0 gets 0x400 (srv_AcceptConnections, srv_AcceptConnections:63), so the host test comes first and nobody else is closed when the host leaves.

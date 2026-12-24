# srv_AcceptConnections

Generated from [`data/server/server-accept-connection.json`](../../data/server/server-accept-connection.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md) / [Server lobby loop pass](server-lobby-loop.md)

Accepts at most one pending TCP connection per call and prepares a connection slot. The first slot with a zero flag word is used. When all 8 are taken the ninth (overflow) slot is used if it is free.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-accept-connection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 10 | `slot flag word (0 = free), srv_OverflowConnectionFlags` |

Reviewed: a second reader compared every transition with the code.

![srv_AcceptConnections](../../svg/server/server-accept-connection.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Find free slot" as s1
    state "No more slots" as s2
    state "accept()" as s3
    state "Initialize slot" as s4
    state "Connection accepted" as s5
    state "Nothing accepted" as s6
    [*] --> s0
    s0 --> s6: call [!listen_valid]
    s0 --> s1: call
    s1 --> s3: [free_index ＜ 8]
    s1 --> s2
    s2 --> s6: [overflow_busy]
    s2 --> s3
    s3 --> s6: [!accept_ok]
    s3 --> s4
    s4 --> s5: [slot == 0]
    s4 --> s5
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The lobby loop has not asked for a new connection in this pass. |  |
| Find free slot |  | choice | The server looks for a player seat that nobody occupies. |  |
| No more slots |  | choice | Log "No more Slots for new Connections!". |  |
| accept() |  | choice | The server asks the listen socket for one waiting client. |  |
| Initialize slot |  | choice | Option 0x1002 and 0x1001 = 0x10000. id = ++srv_ConnectionIdCounter at +4. 0x57 bytes at +0x26420c cleared, id copied there. Socket at +0x14, receive offset +0x14a = 0, send offset +0x14c = 0, word +0x14e = 0x19, deadline +0x150 = GetTickCount() + 0x493e0. Two free lists of 0x2000 nodes of 0x99 bytes are linked (+0x154 incoming, +0x132154 outgoing), list heads at +0x2641f8 and +0x2641fc, queue heads +0x2641f0 and +0x2641f4 = 0. |  |
| Connection accepted |  | final | Log "New Connection from a.b.c.d". |  |
| Nothing accepted |  | final | No player was added in this pass, either because nobody was waiting or because the server cannot take more. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `!listen_valid` | Nothing accepted | Without a listen socket the server cannot take players, so the call gives up at once. | `ret = -1` |  | `srv_AcceptConnections:12` |
| 1 | Idle | call |  | Find free slot | The search for a free player seat starts. |  |  | `srv_AcceptConnections:16` |
| 2 | Find free slot | automatic | `free_index < 8` | accept() | A free seat exists and the new player will get it. | `slot = free_index` |  | `srv_AcceptConnections:28` |
| 3 | Find free slot | automatic |  | No more slots | All eight seats are taken, so the server falls back to the spare slot used to turn clients away. |  | `LogMessageInternal` | `srv_AcceptConnections:34` |
| 4 | No more slots | automatic | `overflow_busy` | Nothing accepted | The spare slot is still busy with an earlier refused client, so this client must wait. | `ret = -1` |  | `srv_AcceptConnections:35` |
| 5 | No more slots | automatic |  | accept() | The spare slot is free and takes the client so that it can be answered and dropped. | `slot = 8` |  | `srv_AcceptConnections:38` |
| 6 | accept() | automatic | `!accept_ok` | Nothing accepted | No client was waiting to connect. | `ret = -1`<br>`slot = -1` |  | `srv_AcceptConnections:43` |
| 7 | accept() | automatic |  | Initialize slot | A client connected and its socket buffers are sized. |  | `accept` `setsockopt` | `srv_AcceptConnections:47` |
| 8 | Initialize slot | automatic | `slot == 0` | Connection accepted | Slot index 0 becomes the host. | `flags = 0x2103 \| 0x400`<br>`ret = 1` | `GetTickCount` `sprintf` `LogMessageInternal` | `srv_AcceptConnections:64` |
| 9 | Initialize slot | automatic |  | Connection accepted | A normal player seat is prepared and waits for the client's hello. | `flags = 0x2103`<br>`ret = 1` | `GetTickCount` `sprintf` `LogMessageInternal` | `srv_AcceptConnections:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | srv_AcceptConnections() | Called once per lobby loop pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `listen_valid` | input | bool | 1 |  | srv_ListenSocket is not -1. |
| `free_index` | input | int | 0 | 0..8 | Index of the first slot whose flag word is 0. 8 means none. |
| `overflow_busy` | input | bool | 0 |  | srv_OverflowConnectionFlags is not 0. |
| `accept_ok` | input | bool | 1 |  | accept() returned a socket. The listen socket is non blocking, so -1 is the normal result when nothing is pending. |
| `slot` | output | int | -1 | -1..8 | Slot index that was set up. 8 is the overflow slot. |
| `flags` | output | int | 0 |  | Flag word written to the slot. |
| `ret` | output | int | 0 | 1 = accepted socket, -1 = nothing accepted | Return value: 1 stands for the accepted socket. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_AcceptConnections` | C source | EXACT | SERVER `0x1000a080` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- 0x2103 = used (0x1), hello expected (0x2), send idle (0x100), not yet joined (0x2000).
- The host flag depends on the slot index only. If slot 0 is free again later, the next connection becomes host.
- The log line "No more Slots" is written on every call while all 8 slots are used, also when no connection is pending.

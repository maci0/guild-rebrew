# Lobby announce timer

Generated from [`data/server/server-lobby-announce-timer.json`](../../data/server/server-lobby-announce-timer.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md) / [Server lobby loop pass](server-lobby-loop.md)

Decides when the lobby loop broadcasts the session record. A broadcast goes out when more than 3000 ms passed since the last one, and once more in the pass that completes the lobby.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-lobby-announce-timer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `last_announce_tick (local of ServerMainThread)` |

Reviewed: a second reader compared every transition with the code.

![Lobby announce timer](../../svg/server/server-lobby-announce-timer.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "Broadcast sent" as s1
    [*] --> s0
    s0 --> s1: pass [now - last ＞ 3000 || phase_complete]
    s0 --> s0: pass
    s1 --> s1: pass [now - last ＞ 3000 || phase_complete]
    s1 --> s0: pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | Less than 3000 ms since the last broadcast. |  |
| Broadcast sent |  | normal | SendBroadcastPacket(0x3039, record) sent 0x6a bytes to 255.255.255.255 port 0x3039 and last_announce_tick was refreshed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | pass | `now - last > 3000 \|\| phase_complete` | Broadcast sent | The server shouts its session record on the local network so that searching clients can list the game. | `record_players = connected`<br>`sent++`<br>`last = now` | `SendBroadcastPacket` | `ServerMainThread:107` |
| 1 | Waiting | pass |  | Waiting | The last broadcast is recent enough. |  |  | `ServerMainThread:107` |
| 2 | Broadcast sent | pass | `now - last > 3000 \|\| phase_complete` | Broadcast sent | Another broadcast is due right away. | `record_players = connected`<br>`sent++`<br>`last = now` | `SendBroadcastPacket` | `ServerMainThread:107` |
| 3 | Broadcast sent | pass |  | Waiting | The server waits for the next three second mark. |  |  | `ServerMainThread:107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | Lobby loop pass | One poll of the lobby loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `now` | input | int | 0 |  | timeGetTime() in ms. |
| `phase_complete` | input | bool | 0 |  | The lobby is complete in this pass. |
| `connected` | input | int | 0 | 0..8 | Connected slot count written to byte 0x27 of the record. |
| `last` | internal | int | 0 |  | last_announce_tick. |
| `sent` | output | int | 0 |  | Broadcasts sent. |
| `record_players` | output | int | 0 |  | Byte 0x27 of the last record sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `SendBroadcastPacket` | C source | EXACT | SERVER `0x10001130` | [`broadcast.c`](../../../../src/Develop/Units/net/broadcast.c) |

## Notes

- last_announce_tick starts at 0, so the first pass broadcasts when timeGetTime() is above 3000.
- The subtraction is unsigned in the code. The simulator uses signed 32 bit arithmetic.
- SendBroadcastPacket opens a UDP socket, sends and closes it on every call (SendBroadcastPacket:1).

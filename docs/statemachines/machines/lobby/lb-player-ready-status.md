# Ready request handling

Generated from [`data/lobby/lb-player-ready-status.json`](../../data/lobby/lb-player-ready-status.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md) / [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md)

Server handler of lobby request 1. It accepts a ready value of 0 or 1 from a joined player for its own id, stores it in the player's lobby record and the slot's flag 0x800, and tells every lobby member.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-player-ready-status)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Ready request handling](../../svg/lobby/lb-player-ready-status.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate" as s1
    state "Refused" as s2
    state "Stored and broadcast" as s3
    [*] --> s0
    s0 --> s1: request
    s1 --> s2: [in_game_or_leaving]
    s1 --> s2: [!own_id]
    s1 --> s2: [value ＞ 1]
    s1 --> s3
    s2 --> s0: return
    s3 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No ready request is being handled. |  |
| Validate |  | choice | The server checks who is asking and what for. |  |
| Refused | `2` | normal | The request is answered with a refusal to the sender only. The player's box does not change for anybody else. |  |
| Stored and broadcast | `1` | normal | The ready mark is recorded and every lobby member receives the update, so the box changes on all screens. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Validate | A player says that he is ready, or no longer ready. |  |  | `lb_ExPlayerReadyStatus:7` |
| 1 | Validate | automatic | `in_game_or_leaving` | Refused | The sender is in no state to make lobby requests: it has not joined yet or the game already runs. The server logs 'invalid client state' and answers with a refusal (packet type 2). | `reply = 2` |  | `lb_ExPlayerReadyStatus:9` |
| 2 | Validate | automatic | `!own_id` | Refused | A player tried to set somebody else's ready mark. Players may only change their own. | `reply = 2` |  | `lb_ExPlayerReadyStatus:14` |
| 3 | Validate | automatic | `value > 1` | Refused | The value is neither 'ready' nor 'not ready'. The server logs 'invalid client data'. | `reply = 2` |  | `lb_ExPlayerReadyStatus:20` |
| 4 | Validate | automatic |  | Stored and broadcast | A valid request. The mark is stored and sent to every connection that is active and in the lobby. | `ready = value`<br>`reply = 1` | `srv_PutConnSCommand` | `lb_ExPlayerReadyStatus:24` |
| 5 | Refused | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExPlayerReadyStatus:11` |
| 6 | Stored and broadcast | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExPlayerReadyStatus:45` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | lobby request 1 | A player toggled its ready box. |
| `return` | handler returns | Back to the dispatcher. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_game_or_leaving` | input | bool | 0 |  | The sender's connection has flag 0x4000 (game running) or 0x2000 (not yet joined) set. Lobby requests are only valid from a joined player before the game starts. |
| `own_id` | input | bool | 1 |  | The id in the request equals the sender's connection id. |
| `value` | input | int | 1 | 0..255 | Requested ready value at +0x18. |
| `ready` | internal | bool | 0 |  | The player's ready mark: record field +0x264210 and flag 0x800. |
| `reply` | output | int | 0 | 0 = nothing sent, 1 = update sent to the lobby, 2 = refusal sent to the sender | What the server sent in answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_ExPlayerReadyStatus` | C source | EXACT | SERVER `0x100146c0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |

## Notes

- The broadcast loop covers every slot with flags 0x1 and 0x200, the sender included (lb_ExPlayerReadyStatus:32-44).
- The source comment above the function describes it as sending the lobby configuration. The body does not do that.

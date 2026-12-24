# Lobby entry query

Generated from [`data/lobby/lb-entity-sync.json`](../../data/lobby/lb-entity-sync.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md) / [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md)

Server handler of lobby request 5. The sender names a player id and gets that player's stored lobby record back. Only the sender receives the answer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-entity-sync)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Lobby entry query](../../svg/lobby/lb-entity-sync.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Look up the player" as s1
    state "Record sent" as s2
    state "Refused" as s3
    [*] --> s0
    s0 --> s1: request
    s1 --> s3: [in_game_or_leaving]
    s1 --> s2: [found]
    s1 --> s3
    s2 --> s0: return
    s3 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No query is being handled. |  |
| Look up the player |  | choice | The server searches its connections for the id. |  |
| Record sent | `1` | normal | The sender receives the 0x57 byte record of that player. |  |
| Refused | `2` | normal | The sender is told that the query failed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Look up the player | A client wants to know the lobby entry of a player. |  |  | `lb_HandleEntitySync:9` |
| 1 | Look up the player | automatic | `in_game_or_leaving` | Refused | The sender is in no state to make lobby requests: it has not joined yet or the game already runs. The server logs 'invalid client state' and answers with a refusal (packet type 2). | `reply = 2` | `srv_PutConnSCommand` | `lb_HandleEntitySync:11` |
| 2 | Look up the player | automatic | `found` | Record sent | The player exists. Its record is copied into the answer, which goes back to the sender only. | `reply = 1` | `srv_PutConnSCommand` | `lb_HandleEntitySync:30` |
| 3 | Look up the player | automatic |  | Refused | No player has this id, for example because it just left. | `reply = 2` | `srv_PutConnSCommand` | `lb_HandleEntitySync:36` |
| 4 | Record sent | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_HandleEntitySync:31` |
| 5 | Refused | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_HandleEntitySync:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | lobby request 5 | A client wants the current entry of one player, for example to fill its list after joining. |
| `return` | handler returns | Back to the dispatcher. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_game_or_leaving` | input | bool | 0 |  | The sender's connection has flag 0x4000 (game running) or 0x2000 (not yet joined) set. Lobby requests are only valid from a joined player before the game starts. |
| `found` | input | bool | 1 |  | A connection with the asked id exists. |
| `reply` | output | int | 0 | 0 = nothing sent, 1 = record sent to the sender, 2 = refusal sent to the sender | What the server sent in answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_HandleEntitySync` | C source | EXACT | SERVER `0x10014bf0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |

## Notes

- The name lb_HandleEntitySync is inherited. The function deals with lobby player records, not game entities.

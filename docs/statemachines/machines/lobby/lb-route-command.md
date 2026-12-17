# Lobby chat routing

Generated from [`data/lobby/lb-route-command.json`](../../data/lobby/lb-route-command.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md) / [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md)

Server handler of lobby request 6 (cm_RouteCommand). A message with a target id is delivered to that player and echoed to the sender. A message without target goes to every lobby member. Clients append it to the chat log.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-route-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Lobby chat routing](../../svg/lobby/lb-route-command.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Choose recipients" as s1
    state "Delivered to one player" as s2
    state "Delivered to the lobby" as s3
    state "Refused" as s4
    [*] --> s0
    s0 --> s1: request
    s1 --> s4: [in_game_or_leaving]
    s1 --> s2: [target != 0 && target_found]
    s1 --> s4: [target != 0]
    s1 --> s3
    s2 --> s0: return
    s3 --> s0: return
    s4 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No chat line is being routed. |  |
| Choose recipients |  | choice | The server looks at the sender's state and the target. |  |
| Delivered to one player |  | normal | A private message. Only the target and the sender see it. |  |
| Delivered to the lobby |  | normal | A public chat line. Every lobby member sees it. |  |
| Refused | `2` | normal | The message is not delivered and the sender is told. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Choose recipients | A player has written a chat line. |  |  | `lobbycommands.c:474` |
| 1 | Choose recipients | automatic | `in_game_or_leaving` | Refused | The sender is in no state to make lobby requests: it has not joined yet or the game already runs. The server logs 'invalid client state' and answers with a refusal (packet type 2). | `reply = 2`<br>`recipients = 0` |  | `lobbycommands.c:476` |
| 2 | Choose recipients | automatic | `target != 0 && target_found` | Delivered to one player | The message names a player id that a connection slot holds. It goes to that slot, and a copy returns to the sender so the sender sees its own line, unless the sender named itself (lobbycommands.c:481-496). The slot's state flags are not checked. | `recipients = 1`<br>`reply = 1` | `srv_PutConnSCommand` | `lobbycommands.c:486` |
| 3 | Choose recipients | automatic | `target != 0` | Refused | No connection slot holds the named id. | `reply = 2`<br>`recipients = 0` |  | `lobbycommands.c:497` |
| 4 | Choose recipients | automatic |  | Delivered to the lobby | No target: the line is sent to everybody in the lobby. | `recipients = 2`<br>`reply = 1` | `srv_PutConnSCommand` | `lobbycommands.c:500` |
| 5 | Delivered to one player | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lobbycommands.c:496` |
| 6 | Delivered to the lobby | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lobbycommands.c:513` |
| 7 | Refused | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lobbycommands.c:498` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | lobby request 6 | A player typed a chat line in the lobby. |
| `return` | handler returns | Back to the dispatcher. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_game_or_leaving` | input | bool | 0 |  | The sender's connection has flag 0x4000 (game running) or 0x2000 (not yet joined) set. Lobby requests are only valid from a joined player before the game starts. |
| `target` | input | int | 0 | 0..65535 | Target player id at +0x18. 0 means everybody. |
| `target_found` | input | bool | 1 |  | Some connection slot holds the target id at +4. The search does not test the slot's flags, so it is not limited to lobby members. |
| `recipients` | output | int | 0 | 0 = none, 1 = target and sender, 2 = whole lobby | Who received the message. |
| `reply` | output | int | 0 | 0 = nothing sent, 1 = update sent to the lobby, 2 = refusal sent to the sender | What the server sent in answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_RouteCommand` | C source | EXACT | SERVER `0x10014ca0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_AppendChatLog` | C source | RELOC | GOLDTL `0x004cdf40` | [`lb_AppendChatLog.c`](../../../../src/Develop/DieGildeAddOn/command/lb_AppendChatLog.c) |

## Notes

- The function is named cm_RouteCommand but lives in lobbycommands.c and only serves lobby request 6. It is not the game command dispatcher; that is documented in the commands slice (cm-command-dispatch).
- That the payload is chat text follows from the client side: d3_ApplyLobbySceneUpdate case 6 passes it to lb_AppendChatLog (d3_ApplyLobbySceneUpdate.c:84-86). The server does not look at the text.
- A player who whispers to itself receives the line once (lobbycommands.c:489-491).

# Player record change handling

Generated from [`data/lobby/lb-player-record-broadcast.json`](../../data/lobby/lb-player-record-broadcast.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md) / [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md)

Server handler of lobby request 4. A joined player sends a new version of its own lobby record. If the new colour slot belongs to another player, the sender keeps its old slot. The ready mark is kept, and every lobby member receives the result.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-player-record-broadcast)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Player record change handling](../../svg/lobby/lb-player-record-broadcast.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate" as s1
    state "Refused" as s2
    state "Slot change dropped" as s3
    state "Stored and broadcast" as s4
    [*] --> s0
    s0 --> s1: request
    s1 --> s2: [in_game_or_leaving]
    s1 --> s2: [!own_id]
    s1 --> s3: [slot_taken]
    s1 --> s4
    s3 --> s4: return
    s4 --> s0: return
    s2 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No record change is being handled. |  |
| Validate |  | choice | The server checks who is asking. |  |
| Refused | `2` | normal | Only the sender is told. No entry changes. |  |
| Slot change dropped |  | normal | The player picked a colour slot somebody else has. The server does not refuse the whole change. It puts the sender's current slot back into the record, so the rest (for example the name) still changes. |  |
| Stored and broadcast | `1` | normal | The sender's record is replaced, except that its ready mark stays as it was, and all lobby members receive the new entry. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Validate | A player has changed his own lobby entry, for example the colour. |  |  | `lb_ExPlayerRecordBroadcast:7` |
| 1 | Validate | automatic | `in_game_or_leaving` | Refused | The sender is in no state to make lobby requests: it has not joined yet or the game already runs. The server logs 'invalid client state' and answers with a refusal (packet type 2). | `reply = 2` |  | `lb_ExPlayerRecordBroadcast:9` |
| 2 | Validate | automatic | `!own_id` | Refused | A player tried to change somebody else's entry. | `reply = 2` |  | `lb_ExPlayerRecordBroadcast:17` |
| 3 | Validate | automatic | `slot_taken` | Slot change dropped | The wanted slot is in use by another lobby player (search at lb_ExPlayerRecordBroadcast:33-48). | `slot_kept = 1` |  | `lb_ExPlayerRecordBroadcast:45` |
| 4 | Validate | automatic |  | Stored and broadcast | The wanted slot is free or unchanged. | `slot_kept = 0`<br>`reply = 1` | `srv_PutConnSCommand` | `lb_ExPlayerRecordBroadcast:51` |
| 5 | Slot change dropped | return |  | Stored and broadcast | The record with the old slot is stored and announced. The sender sees its colour jump back. | `reply = 1` | `srv_PutConnSCommand` | `lb_ExPlayerRecordBroadcast:51` |
| 6 | Stored and broadcast | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExPlayerRecordBroadcast:70` |
| 7 | Refused | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExPlayerRecordBroadcast:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | lobby request 4 | The player changed something in its lobby entry. |
| `return` | handler returns | Back to the dispatcher. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_game_or_leaving` | input | bool | 0 |  | The sender's connection has flag 0x4000 (game running) or 0x2000 (not yet joined) set. Lobby requests are only valid from a joined player before the game starts. |
| `own_id` | input | bool | 1 |  | The id in the record equals the sender's connection id. |
| `slot_taken` | input | bool | 0 |  | Another lobby connection (flags 1 and 0x200, joined or not) currently has the requested slot index. |
| `slot_kept` | output | bool | 0 |  | The requested slot change was dropped. |
| `reply` | output | int | 0 | 0 = nothing sent, 1 = update sent to the lobby, 2 = refusal sent to the sender | What the server sent in answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_ExPlayerRecordBroadcast` | C source | EXACT | SERVER `0x10014af0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |

## Notes

- The ready value of the stored record is copied back from the old record before the memcpy (lb_ExPlayerRecordBroadcast:50-51), so a record change cannot set or clear ready.
- The 'keep-slot' step is modelled with the return event only to give the simulator a visible stop. In the code it falls through.
- In the clients the handler of the incite hatred privilege carried the same name until 2026-12-25, see lb-client-hatred-reply-check.

# Join request handling

Generated from [`data/lobby/lb-player-has-joined.json`](../../data/lobby/lb-player-has-joined.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md) / [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md)

Server handler of lobby request 2. A connection that is in lobby mode but not yet joined sends its player record. The server refuses it when the lobby is full, moves it to a free colour slot when the wanted one is taken, stores the record and announces the new player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-player-has-joined)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Not yet reviewed by a second reader.

![Join request handling](../../svg/lobby/lb-player-has-joined.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate" as s1
    state "Refused" as s2
    state "Game is full" as s3
    state "Pick colour slot" as s4
    state "Moved to first free slot" as s5
    state "Joined and announced" as s6
    [*] --> s0
    s0 --> s1: request
    s1 --> s2: [in_game]
    s1 --> s2: [already_joined]
    s1 --> s3: [joined_count ≥ max_players]
    s1 --> s4
    s4 --> s5: [slot_taken]
    s4 --> s6
    s5 --> s6: return
    s6 --> s0: return
    s2 --> s0: return
    s3 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No join request is being handled. |  |
| Validate |  | choice | The server checks whether this connection may join now. |  |
| Refused | `2` | normal | The join is refused and only the sender is told. |  |
| Game is full |  | normal | All seats are taken. The newcomer is refused and its connection is closed. |  |
| Pick colour slot |  | choice | Each player has a slot index from 0 to 7 that selects its colour and position in the list. Two players cannot share one. |  |
| Moved to first free slot |  | normal | The wanted slot was taken, so the server gives the newcomer the lowest free one. |  |
| Joined and announced | `1` | normal | The record is stored, the 'not yet joined' flag is cleared and every lobby member receives the new player's entry. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Validate | A newly connected player wants to join the lobby. |  |  | `lobbycommands.c:124` |
| 1 | Validate | automatic | `in_game` | Refused | The game is already running. Nobody can join a running game through the lobby. | `reply = 2` |  | `lobbycommands.c:126` |
| 2 | Validate | automatic | `already_joined` | Refused | This connection has joined before. A second join is refused. | `reply = 2` |  | `lobbycommands.c:131` |
| 3 | Validate | automatic | `joined_count >= max_players` | Game is full | The lobby has no free seat. The server logs 'Game is full' and drops the connection. | `reply = 2` | `cm_ClosePlayerConnection` | `lobbycommands.c:147` |
| 4 | Validate | automatic |  | Pick colour slot | The newcomer may join. Its slot index is checked next. |  |  | `lobbycommands.c:157` |
| 5 | Pick colour slot | automatic | `slot_taken` | Moved to first free slot | Somebody already has this colour slot. The server searches slots 0 to 7 for a free one (lobbycommands.c:157-235). |  |  | `lobbycommands.c:165` |
| 6 | Pick colour slot | automatic |  | Joined and announced | The wanted slot is free. The record is stored as sent. | `reply = 1` | `srv_PutConnSCommand` | `lobbycommands.c:239` |
| 7 | Moved to first free slot | return |  | Joined and announced | The record is stored with the new slot index and announced. | `reply = 1` | `srv_PutConnSCommand` | `lobbycommands.c:239` |
| 8 | Joined and announced | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lobbycommands.c:255` |
| 9 | Refused | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lobbycommands.c:128` |
| 10 | Game is full | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lobbycommands.c:154` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | lobby request 2 | A new player sends its record. |
| `return` | handler returns | Back to the dispatcher. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_game` | input | bool | 0 |  | Sender flag 0x4000: the game already runs. |
| `already_joined` | input | bool | 0 |  | Sender flag 0x2000 is clear: this player joined before. |
| `joined_count` | input | int | 1 | 0..8 | Players already joined in the lobby. |
| `max_players` | input | int | 4 | 1..8 | srv_MaxPlayers, the number of seats of this session. |
| `slot_taken` | input | bool | 0 |  | Another joined player already uses the colour slot index the newcomer asks for. |
| `reply` | output | int | 0 | 0 = nothing sent, 1 = update sent to the lobby, 2 = refusal sent to the sender | What the server sent in answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_ExPlayerHasJoined` | C source | EXACT | SERVER `0x100147b0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |

## Notes

- The record is 0x57 bytes at connection offset 0x26420c. The ready field inside it is at +0x264210 and the slot index at +0x264218.
- The ready field of the incoming record is cleared before it is stored (lobbycommands.c:160 in SERVERDE, :201 in SERVER), so a new player always starts as not ready.
- The free slot search is written out as eight separate loops over all connections (lobbycommands.c:157-235). The case that no slot is free cannot occur while joined_count < 8.
- The 'reassigned' step is modelled with the return event only to give the simulator a visible stop. In the code it falls through.

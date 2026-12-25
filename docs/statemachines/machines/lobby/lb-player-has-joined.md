# Join request handling

Generated from [`data/lobby/lb-player-has-joined.json`](../../data/lobby/lb-player-has-joined.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md) / [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md)

Server handler of lobby request 2. A connection that is in lobby mode but not yet joined sends its player record. The server refuses it when the lobby is full, moves it to a free colour slot when the wanted one is taken, stores the record and announces the new player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-player-has-joined)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Join request handling](../../svg/lobby/lb-player-has-joined.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate" as s1
    state "Refused" as s2
    state "Game is full" as s3
    state "Pick colour slot" as s4
    state "Moved to another slot" as s5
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
| Moved to another slot |  | normal | The wanted slot was taken. The server marks, by connection position 0 to 7, every other lobby connection that holds a slot index from 0 to 7, and gives the newcomer the first unmarked position as its slot index. That equals the lowest free slot index only while slot indices match connection positions; otherwise the newcomer can get an index another player still uses. |  |
| Joined and announced | `1` | normal | The record is stored, the 'not yet joined' flag is cleared and every lobby member receives the new player's entry. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Validate | A newly connected player wants to join the lobby. |  |  | `lb_ExPlayerHasJoined:14` |
| 1 | Validate | automatic | `in_game` | Refused | The game is already running. Nobody can join a running game through the lobby. | `reply = 2` |  | `lb_ExPlayerHasJoined:16` |
| 2 | Validate | automatic | `already_joined` | Refused | This connection has joined before. A second join is refused. | `reply = 2` |  | `lb_ExPlayerHasJoined:21` |
| 3 | Validate | automatic | `joined_count >= max_players` | Game is full | The lobby has no free seat. The server logs 'Game is full' and drops the connection. | `reply = 2` | `cm_ClosePlayerConnection` | `lb_ExPlayerHasJoined:37` |
| 4 | Validate | automatic |  | Pick colour slot | The newcomer may join. Its slot index is checked next. |  |  | `lb_ExPlayerHasJoined:47` |
| 5 | Pick colour slot | automatic | `slot_taken` | Moved to another slot | Somebody already has this colour slot. The server picks a new index from the connection positions of the other lobby members (lb_ExPlayerHasJoined:90-124). |  |  | `lb_ExPlayerHasJoined:94` |
| 6 | Pick colour slot | automatic |  | Joined and announced | The wanted slot is free. The record is stored as sent. | `reply = 1` | `srv_PutConnSCommand` | `lb_ExPlayerHasJoined:129` |
| 7 | Moved to another slot | return |  | Joined and announced | The record is stored with the new slot index and announced. | `reply = 1` | `srv_PutConnSCommand` | `lb_ExPlayerHasJoined:129` |
| 8 | Joined and announced | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExPlayerHasJoined:148` |
| 9 | Refused | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExPlayerHasJoined:18` |
| 10 | Game is full | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExPlayerHasJoined:44` |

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
| `slot_taken` | input | bool | 0 |  | Another lobby connection (flags 1 and 0x200, joined or not) already uses the colour slot index the newcomer asks for. |
| `reply` | output | int | 0 | 0 = nothing sent, 1 = update sent to the lobby, 2 = refusal sent to the sender | What the server sent in answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_ExPlayerHasJoined` | C source | EXACT | SERVER `0x100147b0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |

## Notes

- The record is 0x57 bytes at connection offset 0x26420c. The ready field inside it is at +0x264210 and the slot index at +0x264218.
- The ready field of the incoming record is cleared before it is stored (lb_ExPlayerHasJoined:50 in SERVERDE, :199 in SERVER), so a new player always starts as not ready.
- The replacement search (lb_ExPlayerHasJoined:51-88 in SERVERDE, :198-232 in SERVER) fills arr[k] for connection position k, not for slot index k: arr[k] is 1 when connection k is another lobby member whose slot index is 0 to 7. The newcomer gets the first k with arr[k] == 0. Its own position is never marked, so a value is always found, but it need not be an unused slot index. SERVER is EXACT, so this is the shipped behaviour.
- The 'reassigned' step is modelled with the return event only to give the simulator a visible stop. In the code it falls through.

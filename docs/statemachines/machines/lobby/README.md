# lobby: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

12 machines, 74 states, 123 transitions. 6 of 6 source files ruled on.

## Hierarchy

- [Multiplayer lobby overview](lobby-overview.md) (dispatcher, level 1, 6 states)
  - [Client lobby update dispatch (command 0x5f)](lb-client-lobby-update-dispatch.md) (dispatcher, level 2, 10 states)
  - [Connection slot: from connect to game start](lb-connection-lobby-state.md) (lifecycle, level 2, 8 states)
  - [Ready and game start protocol](lb-ready-protocol.md) (protocol, level 2, 5 states)
  - [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md) (dispatcher, level 2, 9 states)
    - [Join request handling](lb-player-has-joined.md) (sequence, level 3, 7 states)
    - [Leave request handling](lb-leave-lobby.md) (sequence, level 3, 6 states)
    - [Lobby chat routing](lb-route-command.md) (sequence, level 3, 5 states)
    - [Player record change handling](lb-player-record-broadcast.md) (sequence, level 3, 5 states)
    - [Ready request handling](lb-player-ready-status.md) (sequence, level 3, 4 states)
    - [Lobby entry query](lb-entity-sync.md) (sequence, level 4, 4 states)
  - [Client function at the lb_ExPlayerRecordBroadcast address](lb-client-hatred-reply-check.md) (dispatcher, level 4, 5 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Client function at the lb_ExPlayerRecordBroadcast address](lb-client-hatred-reply-check.md) | dispatcher | 4 | 5 | 9 | source | The client builds contain a function that the source lists under the name lb_ExPlayerRecordBroadcast but that has nothing to do with the lobby. It looks at a mode from 1 to 4 and at two characters, may open the 'inciting hatred' dialog, and returns a result code. Its game role is not established. |
| [Client lobby update dispatch (command 0x5f)](lb-client-lobby-update-dispatch.md) | dispatcher | 2 | 10 | 18 | source | Client handler of command 0x5f. Every answer or broadcast of the server's lobby handlers arrives here. The request number at +0x10 selects how the local player list or chat log is updated, and the lobby screen is marked for redraw. |
| [Connection slot: from connect to game start](lb-connection-lobby-state.md) | lifecycle | 2 | 8 | 17 | source | Each of the server's 8 connection slots carries a flag word that records how far a player has come: connected, introduced, in the lobby, joined, ready, in the game, or leaving. The lobby loop starts the game when the configured number of players is connected and all of them are ready. |
| [Join request handling](lb-player-has-joined.md) | sequence | 3 | 7 | 11 | source | Server handler of lobby request 2. A connection that is in lobby mode but not yet joined sends its player record. The server refuses it when the lobby is full, moves it to a free colour slot when the wanted one is taken, stores the record and announces the new player. |
| [Leave request handling](lb-leave-lobby.md) | sequence | 3 | 6 | 6 | source | Server handler of lobby request 3 (lb_BroadcastStateChange). It marks the sender's slot for closing, tells every lobby member who left and whether it was the host, and leaves the actual disconnect to the lobby loop. |
| [Lobby chat routing](lb-route-command.md) | sequence | 3 | 5 | 8 | source | Server handler of lobby request 6 (cm_RouteCommand). A message with a target id is delivered to that player and echoed to the sender. A message without target goes to every lobby member. Clients append it to the chat log. |
| [Lobby entry query](lb-entity-sync.md) | sequence | 4 | 4 | 6 | source | Server handler of lobby request 5. The sender names a player id and gets that player's stored lobby record back. Only the sender receives the answer. |
| [Multiplayer lobby overview](lobby-overview.md) | dispatcher | 1 | 6 | 10 | source | The time between joining a network session and the start of the game: lobby requests, player states, chat and the ready protocol. |
| [Player record change handling](lb-player-record-broadcast.md) | sequence | 3 | 5 | 8 | source | Server handler of lobby request 4. A joined player sends a new version of its own lobby record. If the new colour slot belongs to another player, the sender keeps its old slot. The ready mark is kept, and every lobby member receives the result. |
| [Ready and game start protocol](lb-ready-protocol.md) | protocol | 2 | 5 | 7 | source | How a click on 'ready' travels: the client sends lobby request 1 with its id, the server validates and stores it and broadcasts the change, every client updates the player's row, and the server's lobby loop starts the game once all seats are taken and all players are ready. |
| [Ready request handling](lb-player-ready-status.md) | sequence | 3 | 4 | 7 | source | Server handler of lobby request 1. It accepts a ready value of 0 or 1 from a joined player for its own id, stores it in the player's lobby record and the slot's flag 0x800, and tells every lobby member. |
| [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md) | dispatcher | 2 | 9 | 16 | source | While a connection is in the lobby, the server passes every packet of type 0x5f to lb_ExLobbyServerCommand. The dword at +0x10 selects one of seven lobby requests: player list, ready status, join, leave, record change, entry query and chat. |

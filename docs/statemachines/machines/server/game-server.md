# The game server from start to exit

Generated from [`data/server/game-server.json`](../../data/server/game-server.json). Do not edit.

[Atlas](../../README.md) / [server](README.md)

What the server does in a network game: it opens its port, collects players in the lobby, takes the savegame from the host, hands it to the other players and then runs the shared world until it is stopped.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/game-server)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 0 (Process) | 7 | 8 |  |

![The game server from start to exit](../../svg/server/game-server.svg)

```mermaid
stateDiagram-v2
    state "Server start" as s0
    state "Lobby" as s1
    state "Receive world from host" as s2
    state "Send world to players" as s3
    state "Wait for players" as s4
    state "Game running" as s5
    state "Server stopped" as s6
    [*] --> s0
    s0 --> s1: ready
    s1 --> s1: player-joins [players ＜ max_players]
    s1 --> s2: all-ready [players ≥ max_players]
    s2 --> s3: ready [!saved_game]
    s2 --> s5: ready [saved_game]
    s3 --> s4: ready
    s4 --> s5: ready
    s5 --> s6: shutdown
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Server start |  | initial | The thread reads its settings, sets up its memory and opens the listen port. | [srv_Init and listen socket setup](server-startup-init.md) |
| Lobby |  | normal | The server announces the session on the network and accepts players. | [Server lobby loop pass](server-lobby-loop.md) |
| Receive world from host |  | normal | The host uploads the savegame that holds the start of the world. | [Savegame upload from the host](server-save-upload.md) |
| Send world to players |  | normal | The server passes the savegame on to the other players. | [Savegame relay to one client](server-save-relay.md) |
| Wait for players |  | normal | Each client loads the world and creates its player character. | [Server connection slot flag word](server-connection-slot.md) |
| Game running |  | normal | The server advances the clock and checks, applies and distributes the commands of all players. | [Server game loop pass (sync and clock)](server-game-loop-tick.md) |
| Server stopped |  | final | The thread has ended and the sockets are gone with the process or the cleanup. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Server start | ready |  | Lobby | The port is open and players can connect. |  |  |  |
| 1 | Lobby | player-joins | `players < max_players` | Lobby | One more player sits in the lobby. | `players = players + 1` |  |  |
| 2 | Lobby | all-ready | `players >= max_players` | Receive world from host | Everybody is there and ready. The host now sends the world. |  |  |  |
| 3 | Receive world from host | ready | `!saved_game` | Send world to players | A new game: the other players need the world from the server. |  |  |  |
| 4 | Receive world from host | ready | `saved_game` | Game running | A saved game: the players and their own copies of the file already exist, so the server gives the start signal at once. | `clients_run = 1` |  |  |
| 5 | Send world to players | ready |  | Wait for players | All players have received the world. |  |  |  |
| 6 | Wait for players | ready |  | Game running | Every client has created its player character and the server gives the start signal. | `clients_run = 1` |  |  |
| 7 | Game running | shutdown |  | Server stopped | The host ends the game. | `clients_run = 0` |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ready` | step done | The work of the current phase is finished. |
| `player-joins` | player joins | A client connects to the server and introduces itself. |
| `all-ready` | all players ready | Every connected player has reported ready. |
| `shutdown` | server stopped | The hosting client asks the server thread to end. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `saved_game` | input | bool | 0 |  | The host continues a saved network game, so the other players already have the file. |
| `players` | internal | int | 0 | 0..8 | Number of players connected to the server. |
| `max_players` | input | int | 2 | 1..8 | Number of players the host asked for. The lobby ends when all of them are there and ready. |
| `clients_run` | output | bool | 0 |  | The server has told all clients to start playing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Game server overview](server-overview.md): The game server as it runs in its own thread: the start and stop of the thread, its phases and the state of each client connection.

## Notes

- This machine joins the main phases of ServerMainThread. The linked machines contain every branch, including the error paths.

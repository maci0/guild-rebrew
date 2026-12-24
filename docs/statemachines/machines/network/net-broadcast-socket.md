# Client UDP broadcast socket

Generated from [`data/network/net-broadcast-socket.json`](../../data/network/net-broadcast-socket.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md)

A UDP socket the client opens once when it hosts a network session. The game uses it to broadcast leaderboard records on port 0x3039 (12345). It is closed at game shutdown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-broadcast-socket)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 7 | `nt_BroadcastSocket` |

Reviewed: a second reader compared every transition with the code.

![Client UDP broadcast socket](../../svg/network/net-broadcast-socket.svg)

```mermaid
stateDiagram-v2
    state "No socket" as s0
    state "Socket open" as s1
    [*] --> s0
    s0 --> s1: init [socket_ok]
    s0 --> s0: init
    s1 --> s1: init
    s1 --> s1: send
    s0 --> s0: send
    s1 --> s0: close
    s0 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No socket | `-1` | initial | The client cannot broadcast. Broadcast calls do nothing. |  |
| Socket open |  | normal | The socket is bound to any address and port 0, has broadcast permission (option 0x20) and the destination 255.255.255.255 with the given port is stored in nt_BroadcastAddr. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No socket | init | `socket_ok` | Socket open | The hosting client prepares to announce game data on the local network. |  | `WSAStartup` `socket` `setsockopt` `bind` | `nt_InitBroadcastSocket.c:43` |
| 1 | No socket | init |  | No socket | No socket could be created. The system error text is fetched and dropped. |  | `GetLastError` `FormatMessageA` | `nt_InitBroadcastSocket.c:44` |
| 2 | Socket open | init |  | Socket open | The socket already exists, so a second call changes nothing. |  |  | `nt_InitBroadcastSocket.c:39` |
| 3 | Socket open | send |  | Socket open | One record goes out to every machine on the local network. | `datagrams++` |  | `nt_SendBroadcast.c:28` |
| 4 | No socket | send |  | No socket | Without a socket the record is silently dropped. |  |  | `nt_SendBroadcast.c:17` |
| 5 | Socket open | close |  | No socket | The game shuts down and releases the socket. |  |  | `nt_CloseBroadcastSocket.c:13` |
| 6 | No socket | close |  | No socket | Nothing is open, so nothing is closed. |  |  | `nt_CloseBroadcastSocket.c:12` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | nt_InitBroadcastSocket(0x3039) | Called when the client started the local server (main_RunGameLoop.c:271). |
| `send` | nt_SendBroadcast(buf, len) | he_BroadcastLeaderboard sends a header record and one record per ranked dynasty (he_BroadcastLeaderboard.c:64). |
| `close` | nt_CloseBroadcastSocket() | Called at game shutdown (gm_ShutdownGameRuntime.c:146). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `socket_ok` | input | bool | 1 |  | socket(2, 2, 0) did not return -1. |
| `datagrams` | output | int | 0 |  | sendto calls made. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_InitBroadcastSocket` | C source | RELOC | GOLDTL `0x00402220` | [`nt_InitBroadcastSocket.c`](../../../../src/Develop/Units/net/nt_InitBroadcastSocket.c) |
| `nt_SendBroadcast` | C source | RELOC | GOLDTL `0x00402340` | [`nt_SendBroadcast.c`](../../../../src/Develop/Units/net/nt_SendBroadcast.c) |
| `nt_CloseBroadcastSocket` | C source | RELOC | GOLDTL `0x00402320` | [`nt_CloseBroadcastSocket.c`](../../../../src/Develop/Units/net/nt_CloseBroadcastSocket.c) |
| `SendBroadcastPacket` | C source | EXACT | SERVER `0x10001130` | [`broadcast.c`](../../../../src/Develop/Units/net/broadcast.c) |

## Notes

- The server does not keep a socket. SendBroadcastPacket (broadcast.c:13) creates a UDP socket, sends 0x6a bytes to 255.255.255.255 and closes it on every call. broadcast.c also defines CloseBroadcastSocket for the same global, which is the server build's copy of nt_CloseBroadcastSocket.
- nt_InitBroadcastSocket does not check setsockopt or bind.
- he_BroadcastLeaderboard (0x00559200) sends by UDP first a header record with column titles (one is "Gewinnpunkte", victory points), then eight ranking rows. Not every field has been worked out.

# Network overview

Generated from [`data/network/network-overview.json`](../../data/network/network-overview.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md)

Connections between client and server, the search for servers on the local network and the buffer that moves the savegame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/network-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 5 | 8 |  |

![Network overview](../../svg/network/network-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No traffic" as s0
    state "Client TCP connection to the server" as s1
    state "Client UDP broadcast socket" as s2
    state "LAN server discovery" as s3
    state "Server download state" as s4
    [*] --> s0
    s0 --> s1: to-net-client-connection
    s1 --> s0: done
    s0 --> s2: to-net-broadcast-socket
    s2 --> s0: done
    s0 --> s3: to-net-server-discovery
    s3 --> s0: done
    s0 --> s4: to-net-download-state
    s4 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No traffic |  | initial | No socket changes its state. |  |
| Client TCP connection to the server |  | normal | The game client's single TCP connection to the game server. nt_ConnectTcp opens it at game start, nt_Recv and nt_FlushSend close it on a socket error or when the server closes, and nt_CloseClientConnection closes it at shutdown. | [Client TCP connection to the server](net-client-connection.md) |
| Client UDP broadcast socket |  | normal | A UDP socket the client opens once when it hosts a network session. The game uses it to broadcast leaderboard records on port 0x3039 (12345). It is closed at game shutdown. | [Client UDP broadcast socket](net-broadcast-socket.md) |
| LAN server discovery |  | normal | How a client finds servers on the local network. A server in its lobby broadcasts a 0x6a byte session record to UDP port 0x3039 every 3 seconds. | [LAN server discovery](net-server-discovery.md) |
| Server download state |  | normal | The server's buffer for the savegame that travels from the host through the server to the other clients. srv_LoadBuf fills it from the host's upload, srv_RecvGame parses it, the send loop of ServerMainThread reads it for each client and then frees it. | [Server download state (DOWNLOAD_STATE)](net-download-state.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No traffic | to-net-client-connection |  | Client TCP connection to the server | The client connects to a server or loses it. |  |  |  |
| 1 | Client TCP connection to the server | done |  | No traffic | Client TCP connection to the server has finished its step and control returns to the caller. |  |  |  |
| 2 | No traffic | to-net-broadcast-socket |  | Client UDP broadcast socket | A hosting client opens its broadcast socket. |  |  |  |
| 3 | Client UDP broadcast socket | done |  | No traffic | Client UDP broadcast socket has finished its step and control returns to the caller. |  |  |  |
| 4 | No traffic | to-net-server-discovery |  | LAN server discovery | A player looks for games on the local network. |  |  |  |
| 5 | LAN server discovery | done |  | No traffic | LAN server discovery has finished its step and control returns to the caller. |  |  |  |
| 6 | No traffic | to-net-download-state |  | Server download state | A savegame is moved through the server. |  |  |  |
| 7 | Server download state | done |  | No traffic | Server download state has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-net-client-connection` | Client TCP connection to the server | The client connects to a server or loses it: Client TCP connection to the server. |
| `to-net-broadcast-socket` | Client UDP broadcast socket | A hosting client opens its broadcast socket: Client UDP broadcast socket. |
| `to-net-server-discovery` | LAN server discovery | A player looks for games on the local network: LAN server discovery. |
| `to-net-download-state` | Server download state | A savegame is moved through the server: Server download state (DOWNLOAD_STATE). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_ConnectTcp` | C source | RELOC | GOLDTL `0x00420db0` | [`nt_ConnectTcp.c`](../../../../src/Develop/Units/net/nt_ConnectTcp.c) |
| `nt_InitBroadcastSocket` | C source | RELOC | GOLDTL `0x00402220` | [`nt_InitBroadcastSocket.c`](../../../../src/Develop/Units/net/nt_InitBroadcastSocket.c) |
| `nt_ListenForServerAnnouncements` | C source | RELOC | GOLDTL `0x00402370` | [`nt_ListenForServerAnnouncements.c`](../../../../src/Develop/Units/net/nt_ListenForServerAnnouncements.c) |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Client TCP connection to the server](net-client-connection.md): The game client's single TCP connection to the game server. nt_ConnectTcp opens it at game start, nt_Recv and nt_FlushSend close it on a socket error or when the server closes, and nt_CloseClientConnection closes it at shutdown. The command layer tests nt_ClientSocket and nt_ConnectionClosed to tell single player, connected and lost.
- [Client UDP broadcast socket](net-broadcast-socket.md): A UDP socket the client opens once when it hosts a network session. The game uses it to broadcast leaderboard records on port 0x3039 (12345). It is closed at game shutdown.
- [LAN server discovery](net-server-discovery.md): How a client finds servers on the local network. A server in its lobby broadcasts a 0x6a byte session record to UDP port 0x3039 every 3 seconds. The server browser listens on that port for 3000 ms, keeps one entry per sender address and stops early when its list of 8 is full.
- [Server download state (DOWNLOAD_STATE)](net-download-state.md): The server's buffer for the savegame that travels from the host through the server to the other clients. srv_LoadBuf fills it from the host's upload, srv_RecvGame parses it, the send loop of ServerMainThread reads it for each client and then frees it.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

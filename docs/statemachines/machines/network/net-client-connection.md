# Client TCP connection to the server

Generated from [`data/network/net-client-connection.json`](../../data/network/net-client-connection.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md)

The game client's single TCP connection to the game server. nt_ConnectTcp opens it at game start, nt_Recv and nt_FlushSend close it on a socket error or when the server closes, and nt_CloseClientConnection closes it at shutdown. The command layer tests nt_ClientSocket and nt_ConnectionClosed to tell single player, connected and lost.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-client-connection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 11 | `nt_ClientSocket, nt_ConnectionClosed, nt_WsaInitialized` |

Reviewed: a second reader compared every transition with the code.

![Client TCP connection to the server](../../svg/network/net-client-connection.svg)

```mermaid
stateDiagram-v2
    state "No connection" as s0
    state "Connected" as s1
    state "Connection closed" as s2
    [*] --> s0
    s0 --> s0: connect-none
    s0 --> s1: connect-host [connect_ok]
    s0 --> s0: connect-host
    s2 --> s2: connect-none
    s2 --> s1: connect-host [connect_ok]
    s2 --> s2: connect-host
    s1 --> s2: peer-closed
    s1 --> s2: socket-error
    s1 --> s2: close
    s0 --> s0: close
    s2 --> s2: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No connection | `-1` | initial | The game runs without a server link. Commands are executed locally. |  |
| Connected |  | normal | The client exchanges commands with the server through nt_Recv and nt_FlushSend. | [Client command receive (nt_Recv)](net-client-recv.md) |
| Connection closed | `-1` | normal | The link to the server is gone and nt_ConnectionClosed tells the command layer and waiting dialogs to give up. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No connection | connect-none |  | No connection | Single player start: the connection state is reset and no socket is opened. | `closed_flag = 0` |  | `nt_ConnectTcp.c:83` |
| 1 | No connection | connect-host | `connect_ok` | Connected | The server answered and the client is now part of the network session. | `socket_valid = 1`<br>`closed_flag = 0`<br>`wsa = 1` | `nt_ResetPacketStats` | `nt_ConnectTcp.c:154` |
| 2 | No connection | connect-host |  | No connection | The server could not be reached. The game continues without a socket and the caller gets -1. | `closed_flag = 0`<br>`wsa = 0` |  | `nt_ConnectTcp.c:158` |
| 3 | Connection closed | connect-none |  | Connection closed | A new single player start clears the lost mark. | `closed_flag = 0` |  | `nt_ConnectTcp.c:83` |
| 4 | Connection closed | connect-host | `connect_ok` | Connected | A new session connects after an earlier one was lost. | `socket_valid = 1`<br>`closed_flag = 0`<br>`wsa = 1` | `nt_ResetPacketStats` | `nt_ConnectTcp.c:154` |
| 5 | Connection closed | connect-host |  | Connection closed | The new connection attempt failed. The lost mark is cleared all the same. | `closed_flag = 0`<br>`wsa = 0` |  | `nt_ConnectTcp.c:158` |
| 6 | Connected | peer-closed |  | Connection closed | The server went away, so the client shuts its socket. | `socket_valid = 0`<br>`closed_flag = 1`<br>`wsa = 0` | `nt_CloseClientConnection` | `0x00421150` |
| 7 | Connected | socket-error |  | Connection closed | The network failed. The error text is logged and the socket is shut. nt_FlushSend does the same at nt_FlushSend.c:33. | `socket_valid = 0`<br>`closed_flag = 1`<br>`wsa = 0` | `nt_LogWinsockError` `nt_CloseClientConnection` | `0x0042117a` |
| 8 | Connected | close |  | Connection closed | The game leaves the session on purpose: shutdown(2), closesocket, WSACleanup. | `socket_valid = 0`<br>`closed_flag = 1`<br>`wsa = 0` |  | `nt_CloseClientConnection.c:13` |
| 9 | No connection | close |  | No connection | Without a socket only WSACleanup runs. | `wsa = 0` |  | `nt_CloseClientConnection.c:19` |
| 10 | Connection closed | close |  | Connection closed | A second close only calls WSACleanup again. | `wsa = 0` |  | `nt_CloseClientConnection.c:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `connect-none` | nt_ConnectTcp(0, 0) | The game starts without a server (main_RunGameLoop.c:277). |
| `connect-host` | nt_ConnectTcp(host, port) | The game starts a network session and connects to nt_IniHostName and nt_ServerPort (main_RunGameLoop.c:273). |
| `peer-closed` | recv returned 0 | The server closed the connection. |
| `socket-error` | recv or send failed | A winsock error other than WSAEWOULDBLOCK. |
| `close` | nt_CloseClientConnection() | Called at game shutdown (gm_ShutdownGameRuntime.c:140) and by the command layer. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `connect_ok` | input | bool | 1 |  | nt_ConnectTcp reached the server within its 16 select rounds. |
| `socket_valid` | output | bool | 0 |  | nt_ClientSocket is not -1. |
| `closed_flag` | output | bool | 0 |  | nt_ConnectionClosed. |
| `wsa` | output | bool | 0 |  | nt_WsaInitialized. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_ConnectTcp` | C source | RELOC | GOLDTL `0x00420db0` | [`nt_ConnectTcp.c`](../../../../src/Develop/Units/net/nt_ConnectTcp.c) |
| `nt_CloseClientConnection` | C source | RELOC | GOLDTL `0x00421050` | [`nt_CloseClientConnection.c`](../../../../src/Develop/Units/net/nt_CloseClientConnection.c) |
| `nt_Recv` | native disassembly | NEAR_MATCHING | GOLDTL `0x004210a0` | [`nt_Recv.c`](../../../../src/Develop/Units/net/nt_Recv.c) |
| `nt_FlushSend` | C source | RELOC | GOLDTL `0x00421290` | [`nt_FlushSend.c`](../../../../src/Develop/Units/net/nt_FlushSend.c) |

## Sub-machines

- [Client command receive (nt_Recv)](net-client-recv.md): Reads one command from the server into the buffer the command layer provides. The first 3 bytes give type and total length, then the rest is read. A complete command is checked against the expected sequence number, counted in the statistics and handed over by clearing nt_RecvBuffer.
- [Client command send (nt_FlushSend)](net-client-send.md): Sends the command that nt_SendBuffer points to. A partial send keeps the buffer and the offset, a complete send counts the command and clears nt_SendBuffer so that the command layer can hand over the next one.
- [Client packet statistics counters](net-packet-stats.md): Per command type counters of received and sent packets and bytes. They are cleared when a connection attempt starts and again at every round start, and updated for each complete command. main_RundenBeginn formats them with nt_FormatPacketStats just before clearing them, so each set covers one round.
- [nt_ConnectTcp connect sequence](net-connect-tcp.md): Opens the non blocking TCP socket to the server: reset state, start winsock, create the socket, set five options, resolve the host, start the connect and wait for it with up to 16 select calls of 500 ms.

## Notes

- nt_ConnectTcp overwrites nt_ClientSocket with -1 at its start without closing an open socket (nt_ConnectTcp.c:77).
- Readers of nt_ConnectionClosed outside this unit: cm_IsQueuedCommandComplete.c:88, cm_EnqueueClientPacket.c:33, cm_FlushPendingDataPackets.c:34, hst_ShowDueHistoryScroll.c:20.
- GOLD builds the connect function as nt_ConnectToHost (nt_ConnectToHost.c, 0x00424990, RELOC) and the receive function as nt_ReceivePacketFragments. GOLDDETL nt_ConnectTcp (0x0041dc80, NEAR_MATCHING) and GOLD nt_ConnectToHost (0x00424990) are instruction for instruction equal to GOLDTL nt_ConnectTcp (0x00420db0, RELOC) once addresses are masked; the calls go to the same functions under edition names (nt_LogWinsockError in GOLDTL and GOLDDETL, nt_ReportWinsockError in GOLD) and only the trailing padding differs.
- net.c holds the server build's copies (nt_Connect, nt_Disconnect, nt_Recv, nt_Send). The linker discards them from server.dll because nothing calls them (net.c:1).

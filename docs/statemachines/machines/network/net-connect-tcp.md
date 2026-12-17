# nt_ConnectTcp connect sequence

Generated from [`data/network/net-connect-tcp.json`](../../data/network/net-connect-tcp.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md) / [Client TCP connection to the server](net-client-connection.md)

Opens the non blocking TCP socket to the server: reset state, start winsock, create the socket, set five options, resolve the host, start the connect and wait for it with up to 16 select calls of 500 ms.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-connect-tcp)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 14 | `position in nt_ConnectTcp; select_poll_count (local)` |

Reviewed: a second reader compared every transition with the code.

![nt_ConnectTcp connect sequence](../../svg/network/net-connect-tcp.svg)

```mermaid
stateDiagram-v2
    state "Reset state" as s0
    state "Start winsock, create socket" as s1
    state "Socket options" as s2
    state "Resolve host" as s3
    state "connect()" as s4
    state "Wait for connect" as s5
    state "Connected" as s6
    state "No host" as s7
    state "Failed" as s8
    [*] --> s0
    s0 --> s7: step [!host_given]
    s0 --> s1: step
    s1 --> s2: step [socket_ok]
    s1 --> s8: step
    s2 --> s3: step [options_ok]
    s2 --> s8: step
    s3 --> s4: step [dotted || resolve_ok]
    s3 --> s8: step
    s4 --> s8: step [connect_error]
    s4 --> s5: step
    s5 --> s6: select [select_result ＞ 0]
    s5 --> s8: select [select_result == -1]
    s5 --> s5: select [polls + 1 ＜ 16]
    s5 --> s8: select
    s6 --> [*]
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Reset state |  | initial | Packet statistics, socket, both transfer buffers and offsets and nt_ConnectionClosed are cleared for a new session. |  |
| Start winsock, create socket |  | normal | WSAStartup(2) runs, nt_WsaInitialized becomes 1 and a TCP socket is created. |  |
| Socket options |  | normal | The socket is tuned for the game: address reuse, no linger, 256 KB and 128 KB buffers, non blocking mode. |  |
| Resolve host |  | normal | The host text from game.ini is read as a dotted address or looked up by name. |  |
| connect() |  | normal | The connect is started. On a non blocking socket it normally reports WSAEWOULDBLOCK and completes later. |  |
| Wait for connect |  | normal | The client waits until the socket becomes writable, at most 16 rounds of 500 ms (8 seconds). |  |
| Connected |  | final | The client is connected to the server and can exchange commands. nt_ClientSocket holds the socket. The effective buffer sizes are read back with getsockopt and formatted into a local text that is not logged in the client. |  |
| No host |  | final | A single player game needs no connection. Called with host 0: only the reset ran. |  |
| Failed |  | final | The socket is shut down and closed, nt_WsaInitialized is 0, WSACleanup ran and -1 is returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Reset state | step | `!host_given` | No host | No server is wanted, so nothing is opened. | `ret = -1` | `nt_ResetPacketStats` | `nt_ConnectTcp.c:83` |
| 1 | Reset state | step |  | Start winsock, create socket | A server name was given and the network start up begins. |  | `nt_ResetPacketStats` | `nt_ConnectTcp.c:86` |
| 2 | Start winsock, create socket | step | `socket_ok` | Socket options | A TCP socket exists and gets its options next. |  | `WSAStartup` `socket` | `nt_ConnectTcp.c:88` |
| 3 | Start winsock, create socket | step |  | Failed | No socket could be created. Only WSACleanup runs on this path. | `ret = -1` | `WSACleanup` | `nt_ConnectTcp.c:90` |
| 4 | Socket options | step | `options_ok` | Resolve host | All five settings were accepted. |  | `setsockopt` `ioctlsocket` | `nt_ConnectTcp.c:93` |
| 5 | Socket options | step |  | Failed | One setting was refused, so the attempt is abandoned without a log line. | `ret = -1` | `shutdown` `closesocket` `WSACleanup` | `nt_ConnectTcp.c:94` |
| 6 | Resolve host | step | `dotted \|\| resolve_ok` | connect() | The server address is known. |  | `inet_addr` `gethostbyname` `htons` | `nt_ConnectTcp.c:113` |
| 7 | Resolve host | step |  | Failed | The server's name leads to no address, so the player cannot connect. | `ret = -1` | `shutdown` `closesocket` `WSACleanup` | `nt_ConnectTcp.c:117` |
| 8 | connect() | step | `connect_error` | Failed | The connect was refused outright and the winsock error text is logged. | `ret = -1` | `nt_LogWinsockError` `shutdown` `closesocket` `WSACleanup` | `nt_ConnectTcp.c:125` |
| 9 | connect() | step |  | Wait for connect | The connect is under way and the client starts waiting for it. | `polls = 0` | `connect` | `nt_ConnectTcp.c:129` |
| 10 | Wait for connect | select | `select_result > 0` | Connected | The socket became writable, which means the server accepted the connection. | `ret = 1` | `getsockopt` | `nt_ConnectTcp.c:146` |
| 11 | Wait for connect | select | `select_result == -1` | Failed | The wait itself failed and the winsock error text is logged. | `ret = -1` | `nt_LogWinsockError` `shutdown` `closesocket` `WSACleanup` | `nt_ConnectTcp.c:137` |
| 12 | Wait for connect | select | `polls + 1 < 16` | Wait for connect | Half a second passed without an answer and the client waits again. | `polls++` |  | `nt_ConnectTcp.c:140` |
| 13 | Wait for connect | select |  | Failed | The server did not answer within 16 rounds, so the client gives up. | `polls++`<br>`ret = -1` | `nt_LogWinsockError` `shutdown` `closesocket` `WSACleanup` | `nt_ConnectTcp.c:144` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Next call | The next statement group runs. |
| `select` | select() returns | One 500 ms wait on the socket's write set ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `host_given` | input | bool | 1 |  | The host argument is not 0. |
| `socket_ok` | input | bool | 1 |  | socket(2, 1, 6) did not return -1. |
| `options_ok` | input | bool | 1 |  | All of: option 4 (SO_REUSEADDR), option ~0x80 (SO_DONTLINGER), option 0x1002 = 0x40000, option 0x1001 = 0x20000, ioctlsocket 0x8004667e (FIONBIO). |
| `dotted` | input | bool | 1 |  | inet_addr(host) did not return 0xffffffff. |
| `resolve_ok` | input | bool | 1 |  | gethostbyname(host) returned an entry. |
| `connect_error` | input | bool | 0 |  | connect() failed with an error other than 0x2733 (WSAEWOULDBLOCK). |
| `select_result` | input | int | 1 | 0 = timeout, 1 = writable, -1 = error | Result of select() on the write set. |
| `polls` | internal | int | 0 |  | select_poll_count. |
| `ret` | output | int | 0 | 1 = socket, -1 = failed or no host | Return value: 1 stands for the socket handle. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_ConnectTcp` | C source | RELOC | GOLDTL `0x00420db0` | [`nt_ConnectTcp.c`](../../../../src/Develop/Units/net/nt_ConnectTcp.c) |
| `nt_ConnectToHost` | C source | RELOC | GOLD `0x00424990` | [`nt_ConnectToHost.c`](../../../../src/Develop/Units/net/nt_ConnectToHost.c) |

## Notes

- The write set is rebuilt before every select call and the same 500000 microsecond timeout structure is reused (nt_ConnectTcp.c:130).
- GOLD: nt_ConnectToHost.c has the same steps and calls nt_ReportWinsockError. It was read as source only.
- The server build's nt_Connect (net.c:310) writes the wait as a for loop with the same 16 rounds and logs each failed step through NT_LAYOUT_LOG. That code is discarded at link time.

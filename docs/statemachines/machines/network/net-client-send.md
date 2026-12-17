# Client command send (nt_FlushSend)

Generated from [`data/network/net-client-send.json`](../../data/network/net-client-send.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md) / [Client TCP connection to the server](net-client-connection.md)

Sends the command that nt_SendBuffer points to. A partial send keeps the buffer and the offset, a complete send counts the command and clears nt_SendBuffer so that the command layer can hand over the next one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-client-send)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 | `nt_SendBuffer, nt_SendOffset` |

Reviewed: a second reader compared every transition with the code.

![Client command send (nt_FlushSend)](../../svg/network/net-client-send.svg)

```mermaid
stateDiagram-v2
    state "Nothing to send" as s0
    state "Sending" as s1
    state "Connection gone" as s2
    [*] --> s0
    s0 --> s0: call
    s0 --> s1: arm
    s1 --> s1: call [n == -1 && would_block]
    s1 --> s2: call [n == -1]
    s1 --> s0: call [tx + n == len]
    s1 --> s1: call
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing to send | `0` | initial | No command is on its way to the server. |  |
| Sending |  | normal | A command is being written to the socket and may need several calls. |  |
| Connection gone |  | final | The player has lost the connection to the server and no command goes out any more. nt_CloseClientConnection ran. Later calls return 1 because nt_ClientSocket is -1 (nt_FlushSend.c:15). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nothing to send | call |  | Nothing to send | Nothing is queued for the server. | `ret = 0` |  | `nt_FlushSend.c:18` |
| 1 | Nothing to send | arm |  | Sending | The next request of the player's client is handed to the network unit. | `tx = 0` |  | `cm_client_request_packets.c:62` |
| 2 | Sending | call | `n == -1 && would_block` | Sending | The socket is full right now. The same bytes are tried again later. | `ret = 0` |  | `nt_FlushSend.c:29` |
| 3 | Sending | call | `n == -1` | Connection gone | A network error is logged and the connection is shut. | `ret = 1` | `nt_LogWinsockError` `nt_CloseClientConnection` | `nt_FlushSend.c:32` |
| 4 | Sending | call | `tx + n == len` | Nothing to send | The whole command went out and is counted in the statistics. | `tx = 0`<br>`sent++`<br>`ret = 0` | `nt_RecordPacketStats` | `nt_FlushSend.c:38` |
| 5 | Sending | call |  | Sending | Only part of the command went out. | `tx += n`<br>`ret = 0` |  | `nt_FlushSend.c:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `arm` | Command provided | cm_FlushCommandQueue points nt_SendBuffer at the head of its client packet queue (cm_client_request_packets.c:62). |
| `call` | nt_FlushSend() | Called from cm_FlushCommandQueue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | input | int | 24 | -1..153 | Result of send(). |
| `len` | input | int | 24 | 3..153 | Total length, the word at offset 1 of the command. |
| `would_block` | input | bool | 1 |  | WSAGetLastError() is 10035 (WSAEWOULDBLOCK). |
| `tx` | internal | int | 0 |  | nt_SendOffset. |
| `sent` | output | int | 0 |  | Commands sent completely. |
| `ret` | output | int | 0 | 0 = connection alive, 1 = connection gone | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_FlushSend` | C source | RELOC | GOLDTL `0x00421290` | [`nt_FlushSend.c`](../../../../src/Develop/Units/net/nt_FlushSend.c) |
| `cm_FlushCommandQueue` | C source | RELOC | GOLDTL `0x004c3ff0` | [`cm_client_request_packets.c`](../../../../src/Develop/DieGildeAddOn/command/cm_client_request_packets.c) |

## Notes

- cm_FlushCommandQueue (cm_client_request_packets.c:37) first finishes a partly sent command, then hands over queued commands one by one until the queue is empty or a send stays incomplete.
- nt_SentBytes grows by every send result (nt_FlushSend.c:37).
- The server build's nt_Send (net.c:548) has the same flow and is discarded at link time.

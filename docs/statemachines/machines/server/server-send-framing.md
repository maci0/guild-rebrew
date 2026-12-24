# Server packet send framing

Generated from [`data/server/server-send-framing.json`](../../data/server/server-send-framing.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [Server connection slot flag word](server-connection-slot.md)

Sends one outgoing command at a time from the slot's send buffer. ProcessSendData first continues a partly sent packet, then moves queued commands into the buffer while the buffer is idle (flag 0x100).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-send-framing)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 12 | `flag 0x100, *(unsigned short*)(conn + 0x14c) (bytes sent)` |

Reviewed: a second reader compared every transition with the code.

![Server packet send framing](../../svg/server/server-send-framing.svg)

```mermaid
stateDiagram-v2
    state "Send buffer idle" as s0
    state "Load next command" as s1
    state "Sending" as s2
    state "send()" as s3
    state "Packet sent" as s4
    state "Connection closed" as s5
    [*] --> s0
    s0 --> s1: pump [queued ＞ 0]
    s0 --> s0: pump
    s2 --> s3: pump
    s1 --> s3
    s3 --> s5: [n == 0 && deadline_passed]
    s3 --> s2: [n == 0]
    s3 --> s2: [n == -1 && would_block]
    s3 --> s5: [n == -1]
    s3 --> s4: [tx + n == len]
    s3 --> s2
    s4 --> s1: [queued ＞ 0]
    s4 --> s0
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Send buffer idle | `0x100` | initial | Nothing is being sent to this client. |  |
| Load next command |  | choice | memcpy of 0x99 bytes from the queue head to conn + 0xb1, list_unlink_relink returns the node to the free list, flag 0x100 is cleared. |  |
| Sending |  | normal | A command is partly on the wire and the rest waits for the socket (flag 0x100 clear). |  |
| send() |  | choice | The server hands the remaining bytes to the socket. |  |
| Packet sent |  | choice | Offset reset to 0, flag 0x100 set. |  |
| Connection closed |  | final | The client was dropped because sending failed or timed out. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Send buffer idle | pump | `queued > 0` | Load next command | A queued command is ready and the buffer is free. |  |  | `ProcessSendData:24` |
| 1 | Send buffer idle | pump |  | Send buffer idle | There is nothing to tell this player at the moment. | `ret = 0` |  | `srv_SendPlayerData:6` |
| 2 | Sending | pump |  | send() | The rest of a partly sent command is tried again. |  |  | `ProcessSendData:19` |
| 3 | Load next command | automatic |  | send() | The next command is copied into the send buffer. | `queued--`<br>`tx = 0` | `list_unlink_relink` `srv_SendPlayerData` | `ProcessSendData:32` |
| 4 | send() | automatic | `n == 0 && deadline_passed` | Connection closed | Log "Connection timed out.". | `ret = -1` | `cm_ClosePlayerConnection` | `srv_SendPlayerData:19` |
| 5 | send() | automatic | `n == 0` | Sending | The socket took nothing and the client still has time. | `ret = 0` |  | `srv_SendPlayerData:17` |
| 6 | send() | automatic | `n == -1 && would_block` | Sending | The socket is full right now. | `ret = 0` |  | `srv_SendPlayerData:26` |
| 7 | send() | automatic | `n == -1` | Connection closed | No winsock error text is logged on this path. | `ret = -1` | `cm_ClosePlayerConnection` | `srv_SendPlayerData:29` |
| 8 | send() | automatic | `tx + n == len` | Packet sent | The whole command is on its way to the player. | `tx = 0`<br>`sent_packets++` |  | `srv_SendPlayerData:36` |
| 9 | send() | automatic |  | Sending | Only part of the command went out. | `tx += n`<br>`ret = 0` |  | `srv_SendPlayerData:33` |
| 10 | Packet sent | automatic | `queued > 0` | Load next command | More commands wait, so the next one follows at once. |  |  | `ProcessSendData:24` |
| 11 | Packet sent | automatic |  | Send buffer idle | The player has been sent everything that was waiting. | `ret = 0` |  | `ProcessSendData:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pump` | ProcessSendData visits the slot | Once per loop pass of every phase. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | input | int | 24 | -1..153 | Result of send(). |
| `len` | input | int | 24 | 3..153 | Total length of the buffered command, word at conn + 0xb2. |
| `would_block` | input | bool | 1 |  | WSAGetLastError() is 0x2733. |
| `deadline_passed` | input | bool | 0 |  | conn + 0x150 is below GetTickCount(). |
| `queued` | input | int | 1 | 0..8 | Commands in the outgoing queue (head at conn + 0x2641f4). |
| `tx` | internal | int | 0 |  | Offset word at conn + 0x14c. |
| `sent_packets` | output | int | 0 |  | Commands sent completely. |
| `ret` | output | int | 0 | 0 = ok, -1 = connection closed | Result of ProcessSendData for this slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_SendPlayerData` | C source | EXACT | SERVER `0x1000a490` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ProcessSendData` | C source | EXACT | SERVER `0x1000a860` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The send buffer is at conn + 0xb1. The length is the word at offset 1 of the command, written by srv_PutConnSCommand from ahm_GetCommandPayloadSize.
- A partial send leaves flag 0x100 clear. Queued commands then wait for the next pump.
- A return of -1 ends the server thread in every phase.
- SERVERDE iterates the slots by index and passes the saved node pointer to list_unlink_relink (ProcessSendData:29).

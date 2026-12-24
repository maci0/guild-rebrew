# Server packet receive framing

Generated from [`data/server/server-recv-framing.json`](../../data/server/server-recv-framing.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [Server connection slot flag word](server-connection-slot.md)

Reassembles one command packet per connection from a non blocking socket. The first 3 bytes (type byte and 16 bit total length) are read first, then the rest. A complete packet sets flag 0x80 and stops further reads until srv_LoadBuf has handled it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-recv-framing)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 15 | `*(unsigned short*)(conn + 0x14a) (bytes received), flag 0x80` |

Reviewed: a second reader compared every transition with the code.

![Server packet receive framing](../../svg/server/server-recv-framing.svg)

```mermaid
stateDiagram-v2
    state "Reading header" as s0
    state "Reading body" as s1
    state "Body recv" as s2
    state "Packet complete" as s3
    state "Connection closed" as s4
    [*] --> s0
    s0 --> s0: call [n1 == 0 && !deadline_passed]
    s0 --> s4: call [n1 == 0]
    s0 --> s0: call [n1 == -1 && would_block]
    s0 --> s4: call [n1 == -1]
    s0 --> s0: call [rx + n1 ＜ 3]
    s0 --> s2: call
    s1 --> s2: call
    s2 --> s1: [n2 == 0 && !deadline_passed]
    s2 --> s4: [n2 == 0]
    s2 --> s1: [n2 == -1 && would_block]
    s2 --> s4: [n2 == -1]
    s2 --> s3: [rx + n2 == len]
    s2 --> s1
    s3 --> s3: call
    s3 --> s0: consume
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Reading header |  | initial | The server waits for the first 3 bytes of the next command, which carry its type and length. |  |
| Reading body |  | normal | The length is known and the rest of the command is still on its way. |  |
| Body recv |  | choice | The server tries to read the rest of the packet. |  |
| Packet complete | `0x80` | normal | Offset reset to 0, flag 0x80 set. |  |
| Connection closed |  | final | The player is no longer connected. cm_ClosePlayerConnection ran and -1 was returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Reading header | call | `n1 == 0 && !deadline_passed` | Reading header | Nothing arrived and the client still has time. | `ret = 0` |  | `srv_ReceivePacketHeader:22` |
| 1 | Reading header | call | `n1 == 0` | Connection closed | Log "Connection timed out.". | `ret = -1` | `cm_ClosePlayerConnection` | `srv_ReceivePacketHeader:25` |
| 2 | Reading header | call | `n1 == -1 && would_block` | Reading header | No data is available right now. | `ret = 0` |  | `srv_ReceivePacketHeader:31` |
| 3 | Reading header | call | `n1 == -1` | Connection closed | The socket reported a real error and the client is dropped. | `ret = -1` | `srv_LogWinsockError` `cm_ClosePlayerConnection` | `srv_ReceivePacketHeader:34` |
| 4 | Reading header | call | `rx + n1 < 3` | Reading header | Only part of the three byte header arrived. | `rx += n1`<br>`ret = 0` |  | `srv_ReceivePacketHeader:44` |
| 5 | Reading header | call |  | Body recv | The header is complete, so the packet length is known and the body is read in the same call. | `rx += n1` |  | `srv_ReceivePacketHeader:43` |
| 6 | Reading body | call |  | Body recv | When the offset is already 3 or more on entry, the native code loads the conn argument and adds its low word to the offset. | `rx = (rx + conn_low) & 0xffff` |  | `0x1000a3be` |
| 7 | Body recv | automatic | `n2 == 0 && !deadline_passed` | Reading body | No body data arrived and the client still has time. | `ret = 0` |  | `srv_ReceivePacketHeader:55` |
| 8 | Body recv | automatic | `n2 == 0` | Connection closed | Log "Connection timed out.". | `ret = -1` | `cm_ClosePlayerConnection` | `srv_ReceivePacketHeader:58` |
| 9 | Body recv | automatic | `n2 == -1 && would_block` | Reading body | No body data is available right now. | `ret = 0` |  | `srv_ReceivePacketHeader:64` |
| 10 | Body recv | automatic | `n2 == -1` | Connection closed | The socket reported a real error and the client is dropped. | `ret = -1` | `srv_LogWinsockError` `cm_ClosePlayerConnection` | `srv_ReceivePacketHeader:67` |
| 11 | Body recv | automatic | `rx + n2 == len` | Packet complete | The deadline is refreshed to GetTickCount() + 0x493e0 first (srv_ReceivePacketHeader:73). | `rx = 0`<br>`pending = 1`<br>`ret = 0` |  | `srv_ReceivePacketHeader:74` |
| 12 | Body recv | automatic |  | Reading body | Part of the body arrived and the rest is awaited. | `rx += n2`<br>`ret = 0` |  | `srv_ReceivePacketHeader:72` |
| 13 | Packet complete | call |  | Packet complete | The packet waits to be handled, so nothing more is read. | `ret = 0` |  | `srv_ReceivePacketHeader:8` |
| 14 | Packet complete | consume |  | Reading header | The packet was handled and the next one can be read. | `pending = 0` |  | `srv_LoadBuf:67` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | srv_ReceivePacketHeader(conn) | srv_LoadBuf calls it in a loop for every used slot. |
| `consume` | srv_LoadBuf handled the packet | The handler arm cleared flag 0x80. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n1` | input | int | 3 | -1..3 | Result of the header recv (3 - offset bytes requested). |
| `n2` | input | int | 21 | -1..150 | Result of the body recv (length - offset bytes requested). |
| `len` | input | int | 24 | 3..153 | Total packet length, the word at packet offset 1. |
| `would_block` | input | bool | 1 |  | WSAGetLastError() is 0x2733 (WSAEWOULDBLOCK). |
| `deadline_passed` | input | bool | 0 |  | The deadline at conn + 0x150 is below GetTickCount(). |
| `conn_low` | input | int | 60160 |  | Low 16 bits of the conn pointer argument. 0xeb00 for slot 0 at 0x101deb00. |
| `rx` | internal | int | 0 |  | Offset word at conn + 0x14a. |
| `pending` | output | bool | 0 |  | Slot flag 0x80: a complete command waits to be handled. |
| `ret` | output | int | 0 | 0 = continue, -1 = connection closed | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_ReceivePacketHeader` | C source | EXACT | SERVER `0x1000a340` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The receive buffer is at conn + 0x18. The length word is read at conn + 0x19 before any bound check, so the function trusts the peer's length.
- The body path on re-entry (0x1000a3be, C line srv_ReceivePacketHeader:40) was checked in the disassembly of server.dll: mov eax,[esp+0xc] loads the conn pointer and add word [esi+0x14a],ax adds it to the offset. A packet whose body does not arrive in the same call as its header therefore continues with a changed offset: the low 16 bits of the slot address are added (the slots start at 0x101deb00 with stride 0x264264, so 0xeb00, 0x2d64, 0x6fc8, 0xb22c, 0xf490, 0x36f4, 0x7958 and 0xbbbc for slots 0 to 7; a relocated DLL keeps these bits because images load on 64 KB boundaries), wrapping at 0x10000. The next recv asks for the length word minus the new offset as a 32 bit difference (srv_ReceivePacketHeader:47-52, sub ecx,eax at 0x1000a3e7). When that is negative the call gets a negative length; when it is positive the rest of the body lands at the shifted position, and the packet is marked complete only if the offset later equals the length word exactly. What Winsock returns for a negative length is outside the program.
- recv returning 0 is treated as no data until the 300000 ms deadline passes.
- The header recv does not refresh the deadline. Only a body recv that returned data does.

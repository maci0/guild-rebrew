# Client command receive (nt_Recv)

Generated from [`data/network/net-client-recv.json`](../../data/network/net-client-recv.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md) / [Client TCP connection to the server](net-client-connection.md)

Reads one command from the server into the buffer the command layer provides. The first 3 bytes give type and total length, then the rest is read. A complete command is checked against the expected sequence number, counted in the statistics and handed over by clearing nt_RecvBuffer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-client-recv)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 18 | `nt_RecvBuffer, nt_RecvOffset, nt_LastRecvSequence` |

Reviewed: a second reader compared every transition with the code.

![Client command receive (nt_Recv)](../../svg/network/net-client-recv.svg)

```mermaid
stateDiagram-v2
    state "No buffer" as s0
    state "Reading header" as s1
    state "Reading body" as s2
    state "Body recv" as s3
    state "Sequence check" as s4
    state "Connection gone" as s5
    [*] --> s0
    s0 --> s0: call
    s0 --> s1: arm
    s1 --> s5: call [n1 == 0]
    s1 --> s1: call [n1 == -1 && would_block]
    s1 --> s5: call [n1 == -1]
    s1 --> s1: call [rx + n1 ＜ 3]
    s1 --> s3: call
    s2 --> s3: call
    s3 --> s5: [n2 == 0]
    s3 --> s2: [n2 == -1 && would_block]
    s3 --> s5: [n2 == -1]
    s3 --> s2: [rx + n2 != len]
    s3 --> s4
    s4 --> s0: [target == -1]
    s4 --> s0: [seq == last_seq + 1]
    s4 --> s0: [seq == sync_count]
    s4 --> s0: [is_sync]
    s4 --> s0
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No buffer | `0` | initial | Nothing is being received. For the caller a cleared nt_RecvBuffer means its last command is complete. |  |
| Reading header |  | normal | The client waits for the 3 byte head of the next server command. |  |
| Reading body |  | normal | The length is known and the rest of the command is still arriving. |  |
| Body recv |  | choice | The client tries to read the remaining bytes of the command. |  |
| Sequence check |  | choice | The command is complete and its count is compared with the last one seen. |  |
| Connection gone |  | final | The player has lost the connection to the server and no more commands arrive. nt_CloseClientConnection ran. Later calls return 1 because nt_ClientSocket is -1 (0x004210b1). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No buffer | call |  | No buffer | Nobody asked for a command, so nothing is read. | `ret = 0` |  | `0x004210bf` |
| 1 | No buffer | arm |  | Reading header | The command layer wants the next server command. | `rx = 0` |  | `cm_PollCommandQueue.c:28` |
| 2 | Reading header | call | `n1 == 0` | Connection gone | The server closed the connection. | `ret = 1` | `nt_CloseClientConnection` | `0x004210f1` |
| 3 | Reading header | call | `n1 == -1 && would_block` | Reading header | No data is waiting. The game loop tries again later. | `ret = 0` |  | `0x00421173` |
| 4 | Reading header | call | `n1 == -1` | Connection gone | A network error is logged and the connection is shut. | `ret = 1` | `nt_LogWinsockError` `nt_CloseClientConnection` | `0x0042117a` |
| 5 | Reading header | call | `rx + n1 < 3` | Reading header | Only part of the head arrived. | `rx += n1`<br>`ret = 0` |  | `0x0042111f` |
| 6 | Reading header | call |  | Body recv | The head is complete and the body is read in the same call. | `rx += n1` |  | `0x00421118` |
| 7 | Reading body | call |  | Body recv | A later call continues with the body. |  |  | `0x004210d3` |
| 8 | Body recv | automatic | `n2 == 0` | Connection gone | The server closed the connection in the middle of a command. | `ret = 1` | `nt_CloseClientConnection` | `0x00421150` |
| 9 | Body recv | automatic | `n2 == -1 && would_block` | Reading body | The rest has not arrived yet. | `ret = 0` |  | `0x00421173` |
| 10 | Body recv | automatic | `n2 == -1` | Connection gone | A network error is logged and the connection is shut. | `ret = 1` | `nt_LogWinsockError` `nt_CloseClientConnection` | `0x0042117a` |
| 11 | Body recv | automatic | `rx + n2 != len` | Reading body | A piece of the command has arrived; the rest is read on a later call. | `rx += n2`<br>`ret = 0` |  | `0x004211bd` |
| 12 | Body recv | automatic |  | Sequence check | The whole command is in the buffer. | `rx += n2` |  | `0x004211b2` |
| 13 | Sequence check | automatic | `target == -1` | No buffer | Server originated commands and broadcasts carry -1 and are accepted without a count check. | `verdict = 5`<br>`rx = 0`<br>`ret = 0` | `nt_RecordPacketStats` | `0x004211c7` |
| 14 | Sequence check | automatic | `seq == last_seq + 1` | No buffer | The answer to the client's next request arrived in order. | `verdict = 1`<br>`last_seq = seq`<br>`rx = 0`<br>`ret = 0` | `nt_RecordPacketStats` | `0x004211db` |
| 15 | Sequence check | automatic | `seq == sync_count` | No buffer | The command is the returned sync request. A message is formatted and the expected count stays unchanged. | `verdict = 2`<br>`rx = 0`<br>`ret = 0` | `nt_RecordPacketStats` | `0x004211e5` |
| 16 | Sequence check | automatic | `is_sync` | No buffer | A sync message with an unexpected count. A message is formatted and the expected count stays unchanged. | `verdict = 3`<br>`rx = 0`<br>`ret = 0` | `nt_RecordPacketStats` | `0x00421204` |
| 17 | Sequence check | automatic |  | No buffer | A command was skipped. The text "Lost a Command" is formatted and the client continues from the new count. | `verdict = 4`<br>`last_seq = seq`<br>`rx = 0`<br>`ret = 0` | `nt_RecordPacketStats` | `0x0042122d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `arm` | Buffer provided | cm_PollCommandQueue sets nt_RecvBuffer to its command slot (cm_PollCommandQueue.c:28). |
| `call` | nt_Recv() | Called from cm_PollCommandQueue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n1` | input | int | 3 | -1..3 | Result of the header recv. |
| `n2` | input | int | 21 | -1..150 | Result of the body recv. |
| `len` | input | int | 24 | 3..153 | Total length, the word at offset 1 of the command. |
| `would_block` | input | bool | 1 |  | WSAGetLastError() is 0x2733 (WSAEWOULDBLOCK). |
| `target` | input | int | 0 |  | Dword at offset 4 of the command. -1 marks a command without a sequence check (the server writes -1 into broadcasts and its own commands). |
| `seq` | input | int | 1 |  | Dword at offset 8 of the command, its count. |
| `sync_count` | input | int | 0 |  | cm_LastSyncCount. |
| `is_sync` | input | bool | 0 |  | Type byte is 0x20 and byte 0x10 is 0x0e (a sync system message). |
| `rx` | internal | int | 0 |  | nt_RecvOffset. |
| `last_seq` | internal | int | 0 |  | nt_LastRecvSequence. |
| `verdict` | output | int | 0 | 0 = none, 1 = in order, 2 = count equals cm_LastSyncCount, 3 = sync message out of order, 4 = lost a command, 5 = no sequence check | Sequence check of the last complete command. |
| `ret` | output | int | 0 | 0 = connection alive, 1 = connection gone | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_Recv` | native disassembly | NEAR_MATCHING | GOLDTL `0x004210a0` | [`nt_Recv.c`](../../../../src/Develop/Units/net/nt_Recv.c) |
| `cm_PollCommandQueue` | C source | RELOC | GOLDTL `0x004c4940` | [`cm_PollCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_PollCommandQueue.c) |

## Notes

- Read from the disassembly of Europa1400Gold_TL.exe at 0x004210a0 (488 bytes). The C body in nt_Recv.c is NEAR_MATCHING and shows the same control flow.
- The three sequence messages are built with sprintf into a stack buffer and not passed to a logger in the client (0x004211f5, 0x0042121e, 0x0042123c).
- Unlike the server, the client has no idle deadline. recv returning 0 closes the connection at once.
- nt_ReceivedBytes grows by every recv result (0x00421112, 0x004211ac).
- GOLDDETL nt_Recv (0x0041df70, NEAR_MATCHING) and GOLD nt_ReceivePacketFragments (0x00424c80, SIZE_MISMATCH) are instruction for instruction equal to GOLDTL nt_Recv (0x004210a0) once addresses are masked, with nt_ReportWinsockError as the logger in GOLD; only the trailing padding differs.

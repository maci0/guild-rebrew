# Client packet statistics counters

Generated from [`data/network/net-packet-stats.json`](../../data/network/net-packet-stats.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md) / [Client TCP connection to the server](net-client-connection.md)

Per command type counters of received and sent packets and bytes. They are cleared when a connection attempt starts and again at every round start, and updated for each complete command. main_RundenBeginn formats them with nt_FormatPacketStats just before clearing them, so each set covers one round.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-packet-stats)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `nt_PacketStats[0x6a][4], nt_ReceivedBytes, nt_SentBytes, nt_ReceivedPacketCount, nt_SentPacketCount` |

Reviewed: a second reader compared every transition with the code.

![Client packet statistics counters](../../svg/network/net-packet-stats.svg)

```mermaid
stateDiagram-v2
    state "Cleared" as s0
    state "Counting" as s1
    [*] --> s0
    s0 --> s1: record-recv [length ＞ type && type ＜ 0x6a]
    s0 --> s1: record-send [length ＞ type && type ＜ 0x6a]
    s1 --> s1: record-recv [length ＞ type && type ＜ 0x6a]
    s1 --> s1: record-send [length ＞ type && type ＜ 0x6a]
    s1 --> s0: reset
    s0 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Cleared |  | initial | A new session starts with empty statistics. |  |
| Counting |  | normal | At least one command of the session was counted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Cleared | record-recv | `length > type && type < 0x6a` | Counting | A command from the server is added to its type's receive columns. | `recv_packets++`<br>`recv_bytes += length` |  | `nt_packet_stats.c:24` |
| 1 | Cleared | record-send | `length > type && type < 0x6a` | Counting | A command to the server is added to its type's send columns. | `sent_packets++`<br>`sent_bytes += length` |  | `nt_packet_stats.c:24` |
| 2 | Counting | record-recv | `length > type && type < 0x6a` | Counting | A command from the server is added to its type's receive columns. | `recv_packets++`<br>`recv_bytes += length` |  | `nt_packet_stats.c:24` |
| 3 | Counting | record-send | `length > type && type < 0x6a` | Counting | A command to the server is added to its type's send columns. | `sent_packets++`<br>`sent_bytes += length` |  | `nt_packet_stats.c:24` |
| 4 | Counting | reset |  | Cleared | A new connection attempt or the start of a new round wipes the table and the four totals. | `recv_packets = 0`<br>`recv_bytes = 0`<br>`sent_packets = 0`<br>`sent_bytes = 0` |  | `nt_packet_stats.c:11` |
| 5 | Cleared | reset |  | Cleared | The statistics are already empty, so nothing changes. |  |  | `nt_packet_stats.c:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | nt_ResetPacketStats() | First call in nt_ConnectTcp (nt_ConnectToHost in GOLD), and at every round start in main_RundenBeginn right after nt_FormatPacketStats (main_RundenBeginn.c:52-53). |
| `record-recv` | nt_RecordPacketStats(cmd, len, 1) | nt_Recv completed a command. |
| `record-send` | nt_RecordPacketStats(cmd, len, 0) | nt_FlushSend completed a command. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 32 | 0..255 | First byte of the command. |
| `length` | input | int | 24 | 0..153 | Length passed by the caller. |
| `recv_packets` | output | int | 0 |  | Column 0 of the row for the last recorded type. |
| `recv_bytes` | output | int | 0 |  | Column 1 of that row. |
| `sent_packets` | output | int | 0 |  | Column 2 of that row. |
| `sent_bytes` | output | int | 0 |  | Column 3 of that row. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_ResetPacketStats` | C source | RELOC | GOLDTL `0x00420b70` | [`nt_packet_stats.c`](../../../../src/Develop/Units/net/nt_packet_stats.c) |
| `nt_RecordPacketStats` | C source | RELOC | GOLDTL `0x00420ba0` | [`nt_packet_stats.c`](../../../../src/Develop/Units/net/nt_packet_stats.c) |
| `nt_FormatPacketStats` | C source | RELOC | GOLDTL `0x00420bf0` | [`nt_FormatPacketStats.c`](../../../../src/Develop/Units/net/nt_FormatPacketStats.c) |

## Notes

- The guard compares the length with the type byte (packetLength > *packetData). Byte 0 of a command is its type and the word at +1 its total length including the 3 byte header: nt_Recv reads those 3 bytes first (nt_Recv.c:40-41) and nt_FlushSend counts a send as complete when the offset equals the word at +1 (nt_FlushSend.c:39). The guard therefore skips every command whose total length is not above its type number. Why it compares with the type is not visible in the code.
- The model shows one row. The real table has 106 rows, one per command type.
- nt_ReceivedPacketCount and nt_SentPacketCount are cleared and printed but no reviewed function increments them, so nt_FormatPacketStats divides by them as they are (nt_FormatPacketStats.c:32).
- nt_FormatPacketStats builds its lines with sprintf into a local buffer and does not pass them on in the client.

# Raw payload staging buffer

Generated from [`data/commands/cm-raw-payload-staging.json`](../../data/commands/cm-raw-payload-staging.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md) / [Queue an outgoing command packet](cm-enqueue-client-packet.md)

Holds one variable length payload of up to 0x3fe bytes for the next queued command. The buffer is either empty or staged. Queuing the next command turns it into a chain of type 7 fragment packets and empties it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-raw-payload-staging)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `cm_StagedRawPacketLen` |

Reviewed: a second reader compared every transition with the code.

![Raw payload staging buffer](../../svg/commands/cm-raw-payload-staging.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Payload staged" as s1
    [*] --> s0
    s0 --> s1: stage [size ≤ 0x3fe]
    s0 --> s0: stage [size ＞ 0x3fe]
    s1 --> s1: stage
    s1 --> s1: flush [closed]
    s1 --> s0: flush
    s0 --> s0: flush
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty | `0` | initial | No attachment is waiting. The next command goes out on its own. |  |
| Payload staged | `size + 2` | normal | An attachment (variable length data such as a text) waits to ride along with the next command. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | stage | `size <= 0x3fe` | Payload staged | Game code deposits data that is too long for one packet. It will be attached to the next command. | `len = size + 2`<br>`ok = 1` |  | `cm_StageRawPacketPayload.c:18` |
| 1 | Empty | stage | `size > 0x3fe` | Empty | The data is larger than the buffer of 0x3fe bytes and is refused. | `ok = 0` |  | `cm_StageRawPacketPayload.c:16` |
| 2 | Payload staged | stage |  | Payload staged | A second payload is refused until the first one is flushed. | `ok = 0` |  | `cm_StageRawPacketPayload.c:13` |
| 3 | Payload staged | flush | `closed` | Payload staged | The connection is lost, so the attachment is not sent. It stays staged. | `fragments = 0` |  | `cm_FlushPendingDataPackets.c:35` |
| 4 | Payload staged | flush |  | Empty | Each fragment takes the next command tick, carries 0x80 bytes and links to the next one through next_fragment_tick. The function returns the tick of the first fragment. | `fragments = (len + 0x7f) / 0x80`<br>`len = 0` |  | `cm_FlushPendingDataPackets.c:69` |
| 5 | Empty | flush |  | Empty | No extra data is waiting, so the command goes out alone. | `fragments = 0` |  | `cm_FlushPendingDataPackets.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `stage` | cm_StageRawPacketPayload(size, data) | Game code deposits a long attachment for the next command. |
| `flush` | cm_FlushPendingDataPackets() | The next command is queued and takes the attachment along. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `size` | input | int | 100 | 0..65535 | Payload size passed to cm_StageRawPacketPayload. |
| `closed` | input | bool | 0 |  | nt_ConnectionClosed. |
| `len` | internal | int | 0 |  | cm_StagedRawPacketLen: payload size plus the 2 byte length prefix. |
| `ok` | output | int | 0 |  | Return value of cm_StageRawPacketPayload. |
| `fragments` | output | int | 0 |  | Type 7 packets produced by the last flush. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_StageRawPacketPayload` | C source | RELOC | GOLDTL `0x004c4df0` | [`cm_StageRawPacketPayload.c`](../../../../src/Develop/DieGildeAddOn/command/cm_StageRawPacketPayload.c) |
| `cm_FlushPendingDataPackets` | C source | RELOC | GOLDTL `0x004c4090` | [`cm_FlushPendingDataPackets.c`](../../../../src/Develop/DieGildeAddOn/command/cm_FlushPendingDataPackets.c) |

## Notes

- Each fragment also gets its own status slot set to pending (cm_FlushPendingDataPackets.c:53).

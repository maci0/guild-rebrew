# Queue an outgoing command packet

Generated from [`data/commands/cm-enqueue-client-packet.json`](../../data/commands/cm-enqueue-client-packet.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Copies a request into the outgoing ring slot for the next command tick, marks its status slot pending and appends it to the outgoing list. A staged raw payload is cut into type 7 fragments that follow the packet.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-enqueue-client-packet)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Queue an outgoing command packet](../../svg/commands/cm-enqueue-client-packet.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Check connection and slot" as s1
    state "Rejected, returns -1" as s2
    state "Stored in ring slot" as s3
    state "Queued" as s4
    state "Queued with fragment chain" as s5
    [*] --> s0
    s0 --> s1: enqueue
    s1 --> s2: [closed]
    s1 --> s2: [slot_busy]
    s1 --> s3
    s3 --> s5: [staged_len != 0]
    s3 --> s4
    s2 --> s0: return
    s4 --> s0: return
    s5 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No request is being stored. |  |
| Check connection and slot |  | choice | Decides whether the request can be taken at all right now. |  |
| Rejected, returns -1 |  | normal | The request was not taken. The caller gets -1 and must treat the action as not done. |  |
| Stored in ring slot |  | choice | The request has its place in the outgoing ring and its handle reads 'pending'. packet_size from ahm_GetCommandPayloadSize, sender slot 0, status_slot_index and command_tick set, status slot set to 0 with its sequence id, packet appended to the tail of the outgoing list. |  |
| Queued |  | normal | The request waits for the next network step. Nothing in the world has changed yet. |  |
| Queued with fragment chain |  | normal | The request has a long attachment (a text or a record), which follows it in 128 byte pieces. next_fragment_tick of the packet holds the tick of the first type 7 fragment. | [Raw payload staging buffer](cm-raw-payload-staging.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | enqueue |  | Check connection and slot | Game code hands in a filled command packet. |  |  | `cm_EnqueueClientPacket.c:32` |
| 1 | Check connection and slot | automatic | `closed` | Rejected, returns -1 | The connection is already lost, so no further requests are accepted. | `ret = -1` |  | `cm_EnqueueClientPacket.c:33` |
| 2 | Check connection and slot | automatic | `slot_busy` | Rejected, returns -1 | The place this request would take still holds an older packet that has not left yet. The ring of 0x8000 places has wrapped onto unsent data. Also cm_EnqueueClientPacket.c:43 for a slot still in the outgoing list. | `ret = -1` |  | `cm_EnqueueClientPacket.c:39` |
| 3 | Check connection and slot | automatic |  | Stored in ring slot | The request gets the next command number, and its handle is marked pending so the caller can wait for the outcome. | `tick++`<br>`ret = tick & 0x7fff`<br>`last_sync = is_sync ? tick : last_sync` | `ahm_GetCommandPayloadSize` | `cm_EnqueueClientPacket.c:46` |
| 4 | Stored in ring slot | automatic | `staged_len != 0` | Queued with fragment chain | An attachment was staged before this call. It is cut into pieces and sent right behind the request. | `tick += (staged_len + 0x7f) / 0x80` | `cm_FlushPendingDataPackets` | `cm_EnqueueClientPacket.c:72` |
| 5 | Stored in ring slot | automatic |  | Queued | A request without attachment is complete as it is. |  |  | `cm_EnqueueClientPacket.c:74` |
| 6 | Rejected, returns -1 | return |  | Idle | The caller is told the request was refused. |  |  | `cm_EnqueueClientPacket.c:33` |
| 7 | Queued | return |  | Idle | The caller receives the handle of the request. |  |  | `cm_EnqueueClientPacket.c:74` |
| 8 | Queued with fragment chain | return |  | Idle | The caller receives the handle. The pieces of the attachment have handles of their own. |  |  | `cm_EnqueueClientPacket.c:74` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enqueue` | cm_EnqueueClientPacket(packet) | Game code hands in a filled command packet. |
| `return` | return to caller | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `closed` | input | bool | 0 |  | nt_ConnectionClosed. |
| `slot_busy` | input | bool | 0 |  | The ring slot for tick+1 is still in the outgoing list, or (only with a server connection, nt_ClientSocket != -1) is the packet in nt_SendBuffer. |
| `staged_len` | input | int | 0 | 0..1024 | cm_StagedRawPacketLen. |
| `is_sync` | input | bool | 0 |  | Packet type 0x20 with sub type 0xe. |
| `tick` | internal | int | 0 |  | cm_CommandTick. |
| `last_sync` | output | int | 0 |  | cm_LastSyncCount. |
| `ret` | output | int | 0 |  | Returned handle: the status slot index, or -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_EnqueueClientPacket` | C source | RELOC | GOLDTL `0x004c4330` | [`cm_EnqueueClientPacket.c`](../../../../src/Develop/DieGildeAddOn/command/cm_EnqueueClientPacket.c) |
| `cm_FlushPendingDataPackets` | C source | RELOC | GOLDTL `0x004c4090` | [`cm_FlushPendingDataPackets.c`](../../../../src/Develop/DieGildeAddOn/command/cm_FlushPendingDataPackets.c) |

## Sub-machines

- [Raw payload staging buffer](cm-raw-payload-staging.md): Holds one variable length payload of up to 0x3fe bytes for the next queued command. The buffer is either empty or staged. Queuing the next command turns it into a chain of type 7 fragment packets and empties it.

## Notes

- The same file holds cm_RequestAssignWorker (builds command 0x3d) and cm_SendCutCommand55 (builds command 0x55). Both only fill a packet and call cm_EnqueueClientPacket.
- cm_FlushPendingDataPackets takes one ring slot per fragment without the busy tests of cm_EnqueueClientPacket, so a fragment can overwrite a ring slot whose packet is still queued or in the send buffer (cm_FlushPendingDataPackets.c:40-44).

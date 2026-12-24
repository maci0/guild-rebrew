# Server command queue processing

Generated from [`data/commands/cm-server-process-command-queue.json`](../../data/commands/cm-server-process-command-queue.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md)

The server walks the incoming queue of each of its 8 connection slots. A packet that may run is moved to the slot's free list and dispatched. Success is relayed to every connected client, failure is reported to the sender only.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-server-process-command-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 10 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![Server command queue processing](../../svg/commands/cm-server-process-command-queue.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Examine packet" as s1
    state "Group handling" as s2
    state "Moved to free list" as s3
    state "Type 0x6a or above" as s4
    state "Dispatch by id" as s5
    state "Handler returned" as s6
    state "Sync packet stored, not relayed" as s7
    state "Relayed to all clients" as s8
    state "Rejected" as s9
    [*] --> s0
    s0 --> s1: call [packets ＞ 0]
    s0 --> s0: call
    s1 --> s2: [in_group || type == 5]
    s1 --> s3
    s3 --> s4: [type ≥ 0x6a]
    s3 --> s5
    s5 --> s6: next
    s6 --> s7: [handler_ret == 0 && type == 0x20 && sub == 0xe]
    s6 --> s8: [handler_ret == 0]
    s6 --> s9
    s7 --> s1: next [packets ＞ 1]
    s7 --> s0: next
    s8 --> s1: next [packets ＞ 1]
    s8 --> s0: next
    s9 --> s1: next [packets ＞ 1]
    s9 --> s0: next
    s4 --> s1: next [packets ＞ 1]
    s4 --> s0: next
    s2 --> s1: next [packets ＞ 1]
    s2 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The server is not processing this player's commands. |  |
| Examine packet |  | choice | Looks at one command a player sent. |  |
| Group handling |  | normal | The command belongs to an all-or-nothing group, which is held until complete and then judged. | [Command group hold and all-or-nothing check](cm-command-group-check.md) |
| Moved to free list |  | choice | The command is taken out of the queue to be executed. |  |
| Type 0x6a or above |  | normal | A packet with an unknown command id, from a broken or tampered client. It is ignored. Logs 'Command-Type out of Range!'. Nothing is sent. |  |
| Dispatch by id |  | normal | The server applies the command to its own copy of the world. This is the authoritative decision whether the player's action is allowed. cm_CommandDispatchTable[type](pkt, 0). | [Command id dispatch (client and server tables)](cm-command-dispatch.md) |
| Handler returned |  | choice | The handler has said yes or no. |  |
| Sync packet stored, not relayed |  | normal | The player reported 'I am in sync'. The server remembers it per player and tells nobody. Command 0x20 sub type 0xe is copied to the sender's slot at +0x264154 (0x99 bytes). |  |
| Relayed to all clients |  | normal | The action is allowed. Every player, the sender included, receives the command and applies it. The sender gets the packet with its handle. Field +4 is then set to -1 and every other active slot gets that copy. |  |
| Rejected | `2` | normal | The action is not allowed. Only the sender is told, and its request ends as failed. Byte 0 is set to 2 and the packet goes to the sender if active. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `packets > 0` | Examine packet | The server's main loop turns to this player's incoming commands. |  |  | `cm_ProcessCommandQueue:28` |
| 1 | Idle | call |  | Idle | This player has sent nothing. |  |  | `cm_ProcessCommandQueue:28` |
| 2 | Examine packet | automatic | `in_group \|\| type == 5` | Group handling | A group start arrives or a group is still open. |  |  | `cm_ProcessCommandQueue:35` |
| 3 | Examine packet | automatic |  | Moved to free list | An ordinary command, or a member of a group that has been judged. |  |  | `cm_ProcessCommandQueue:55` |
| 4 | Moved to free list | automatic | `type >= 0x6a` | Type 0x6a or above | The id is not a known command. |  |  | `cm_ProcessCommandQueue:123` |
| 5 | Moved to free list | automatic |  | Dispatch by id | The command is handed to its server handler. Before the call, a sync from a slot whose flag 0x40 is still set logs 'Multisync!!!' (cm_ProcessCommandQueue:72). |  |  | `cm_ProcessCommandQueue:76` |
| 6 | Dispatch by id | next |  | Handler returned | The server has tried the player's command and knows whether it is allowed. |  |  | `cm_ProcessCommandQueue:76` |
| 7 | Handler returned | automatic | `handler_ret == 0 && type == 0x20 && sub == 0xe` | Sync packet stored, not relayed | A sync report succeeded. It only concerns the server's bookkeeping. | `sent_sender = 0`<br>`sent_others = 0` |  | `cm_ProcessCommandQueue:79` |
| 8 | Handler returned | automatic | `handler_ret == 0` | Relayed to all clients | The handler accepted the command. | `sent_sender = sender_active`<br>`sent_others = 1`<br>`out_type = type` | `srv_PutConnSCommand` | `cm_ProcessCommandQueue:90` |
| 9 | Handler returned | automatic |  | Rejected | The handler refused the command, for example because the player lacks the money. | `out_type = 2`<br>`sent_sender = sender_active`<br>`sent_others = 0` | `srv_PutConnSCommand` | `cm_ProcessCommandQueue:113` |
| 10 | Sync packet stored, not relayed | next | `packets > 1` | Examine packet | More packets from this player are waiting. The server looks at the next one. | `packets--` |  | `cm_ProcessCommandQueue:129` |
| 11 | Sync packet stored, not relayed | next |  | Idle | This player's queue is empty. The server is done with it for this round. | `packets = 0` |  | `cm_ProcessCommandQueue:132` |
| 12 | Relayed to all clients | next | `packets > 1` | Examine packet | More packets from this player are waiting. The server looks at the next one. | `packets--` |  | `cm_ProcessCommandQueue:129` |
| 13 | Relayed to all clients | next |  | Idle | This player's queue is empty. The server is done with it for this round. | `packets = 0` |  | `cm_ProcessCommandQueue:132` |
| 14 | Rejected | next | `packets > 1` | Examine packet | More packets from this player are waiting. The server looks at the next one. | `packets--` |  | `cm_ProcessCommandQueue:129` |
| 15 | Rejected | next |  | Idle | This player's queue is empty. The server is done with it for this round. | `packets = 0` |  | `cm_ProcessCommandQueue:132` |
| 16 | Type 0x6a or above | next | `packets > 1` | Examine packet | More packets from this player are waiting. The server looks at the next one. | `packets--` |  | `cm_ProcessCommandQueue:129` |
| 17 | Type 0x6a or above | next |  | Idle | This player's queue is empty. The server is done with it for this round. | `packets = 0` |  | `cm_ProcessCommandQueue:132` |
| 18 | Group handling | next | `packets > 1` | Examine packet | More packets from this player are waiting. The server looks at the next one. | `packets--` |  | `cm_ProcessCommandQueue:129` |
| 19 | Group handling | next |  | Idle | This player's queue is empty. The server is done with it for this round. | `packets = 0` |  | `cm_ProcessCommandQueue:132` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | cm_ProcessCommandQueue() | The game loop or server loop calls the queue walker. |
| `next` | advance | The current step is finished and the loop moves on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `packets` | input | int | 2 | 0..60 | Packets left in the current slot's queue. |
| `type` | input | int | 17 | 0..255 | Packet byte 0. |
| `sub` | input | int | 0 | 0..255 | Packet byte +0x10 (sub type of command 0x20). |
| `in_group` | input | bool | 0 |  | A type 5 packet is held. |
| `handler_ret` | input | int | 0 |  | Return value of the handler. 0 means success. |
| `sender_active` | input | bool | 1 |  | Mask 1 of the sender's connection flags: the slot is connected and active. |
| `sent_sender` | output | bool | 0 |  | A packet went back to the sender. |
| `sent_others` | output | bool | 0 |  | The packet was relayed to the other clients. |
| `out_type` | output | int | 0 |  | Type byte of the packet sent back. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ProcessCommandQueue` | C source | EXACT | SERVER `0x1000aac0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `cm_CheckCommandGroup` | C source | RELOC | SERVER `0x1000ca00` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- A failed srv_PutConnSCommand makes the function return -1 at once (cm_ProcessCommandQueue:91,100,117).
- SERVERDE indexes the per slot queue tables by slot number instead of walking a pointer (cm_ProcessCommandQueue:18-26). The logic is the same.
- The server passes a null result pointer, so handlers never write a status record there. The client that issued the command runs the same command again when it comes back and fills its own status slot.
- Unlike the client walker, the server does not test fragment chains here.
- The dispatch table cm_CommandDispatchTable has 106 entries (types 0 to 0x69). The handlers belong to the command slice.
- held is a local that starts at 0 for every slot and every call, so a group whose end marker has not arrived is examined again on the next call.
- A failed srv_PutConnSCommand during the broadcast to the other slots also returns -1 (cm_ProcessCommandQueue:99). The model does not show these -1 returns.

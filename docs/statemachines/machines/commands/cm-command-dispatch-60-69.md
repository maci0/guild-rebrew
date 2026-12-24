# Command ids 0x60 to 0x69

Generated from [`data/commands/cm-command-dispatch-60-69.json`](../../data/commands/cm-command-dispatch-60-69.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Handler routing for command ids 0x60 to 0x69: graveyard, alchemist, slot and route commands. Each id has one client handler and one server handler.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-dispatch-60-69)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 11 | 30 | `*(unsigned char*) node` |

Reviewed: a second reader compared every transition with the code.

![Command ids 0x60 to 0x69](../../svg/commands/cm-command-dispatch-60-69.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0x60 cmdt_PRODUCTION" as s1
    state "0x61 cmdt_MOVE_SLOT" as s2
    state "0x62 cmdt_ALLOC_GRAVEYARD_WORKER" as s3
    state "0x63 cmdt_ALLOC_ALCHEMIST" as s4
    state "0x64 cmdt_SIM_SPECIAL_ACTION" as s5
    state "0x65 cm_ExSetCutsceneState" as s6
    state "0x66 cm_ExDispatchSlotNCt" as s7
    state "0x67 cm_ExAdjustResourceSlots" as s8
    state "0x68 cm_ExSetEntityRoute" as s9
    state "0x69 cm_ExClearObjektResources" as s10
    [*] --> s0
    s0 --> s1: exec-client [cmd == 0x60]
    s0 --> s1: exec-server [cmd == 0x60]
    s1 --> s0: return
    s0 --> s2: exec-client [cmd == 0x61]
    s0 --> s2: exec-server [cmd == 0x61]
    s2 --> s0: return
    s0 --> s3: exec-client [cmd == 0x62]
    s0 --> s3: exec-server [cmd == 0x62]
    s3 --> s0: return
    s0 --> s4: exec-client [cmd == 0x63]
    s0 --> s4: exec-server [cmd == 0x63]
    s4 --> s0: return
    s0 --> s5: exec-client [cmd == 0x64]
    s0 --> s5: exec-server [cmd == 0x64]
    s5 --> s0: return
    s0 --> s6: exec-client [cmd == 0x65]
    s0 --> s6: exec-server [cmd == 0x65]
    s6 --> s0: return
    s0 --> s7: exec-client [cmd == 0x66]
    s0 --> s7: exec-server [cmd == 0x66]
    s7 --> s0: return
    s0 --> s8: exec-client [cmd == 0x67]
    s0 --> s8: exec-server [cmd == 0x67]
    s8 --> s0: return
    s0 --> s9: exec-client [cmd == 0x68]
    s0 --> s9: exec-server [cmd == 0x68]
    s9 --> s0: return
    s0 --> s10: exec-client [cmd == 0x69]
    s0 --> s10: exec-server [cmd == 0x69]
    s10 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No packet is being dispatched. The queue walker is between packets. |  |
| 0x60 cmdt_PRODUCTION | `0x60` | normal | Graveyard sub command: bury someone, rent a grave plot, extend, set holder, activate a section, update condition. Client handler: cm_DispatchGraveyardCommand. Server handler: cm_DispatchProduction. |  |
| 0x61 cmdt_MOVE_SLOT | `0x61` | normal | Moves an entry between graveyard slots: both handlers pass the payload at +0x10 to gv_MoveSlotEntry, and the client reports status 1 when it returns 0. Client handler: cm_ChkGraveyardTransfer. Server handler: cm_DispatchMoveSlot. |  |
| 0x62 cmdt_ALLOC_GRAVEYARD_WORKER | `0x62` | normal | Creates a graveyard worker. Client handler: cm_ExAllocGraveyardWorker. Server handler: cm_ExAllocGraveyardWorker. |  |
| 0x63 cmdt_ALLOC_ALCHEMIST | `0x63` | normal | Creates an alchemist. Client handler: cm_ClientExAllocAlchemist. Server handler: cm_ExAllocAlchemist. |  |
| 0x64 cmdt_SIM_SPECIAL_ACTION | `0x64` | normal | Alchemist sub command selected by a four character code. Client handler: ahm_DispatchCommand. Server handler: cm_ExSimSpecialAction. |  |
| 0x65 cm_ExSetCutsceneState | `0x65` | normal | Stores a new value in the field +0xc of a cutscene record, found by its id. By the handler name it is the state of the cutscene; the meaning of the values is unknown. Client handler: cm_ExSetCutsceneState. Server handler: cm_ChainNoop. |  |
| 0x66 cm_ExDispatchSlotNCt | `0x66` | normal | Reserves or frees one of the eight cannon tower slots (gm_CannonTowers) for an id. Code 0x6154436e calls d3_AcquireSlot170, code 0x6454436e calls d3_ReleaseSlot170; any other code fails with -1. Client handler: cm_ExDispatchSlotNCt. Server handler: cm_ChainNoop. |  |
| 0x67 cm_ExAdjustResourceSlots | `0x67` | normal | Fires a cannon tower shot: gm_ExecCannonFire finds the tower entry, takes the first of its three free shot slots, subtracts the given amount from one of its float counters (not below 0) and stores the shot data. Returns -1 when the tower or a free shot slot is missing. Client handler: cm_ExAdjustResourceSlots. Server handler: cm_ChainNoop. |  |
| 0x68 cm_ExSetEntityRoute | `0x68` | normal | Replaces the route of an object record, for example a cart. The old route points are freed and the new ones are copied from the attached data (cm_IncomingPacketData). Client handler: cm_ExSetEntityRoute. Server handler: cm_ChainNoop. |  |
| 0x69 cm_ExClearObjektResources | `0x69` | normal | Frees the route of an object record (gm_FindRecordById) and sets its route pointer to 0. Returns -1 when the record is missing. Client handler: cm_ExClearObjektResources. Server handler: cm_ChainNoop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec-client | `cmd == 0x60` | 0x60 cmdt_PRODUCTION | A client runs this command when it comes back from the server, or at once when playing offline. Graveyard sub command: bury someone, rent a grave plot, extend, set holder, activate a section, update condition. |  | `cm_DispatchGraveyardCommand` | `0x0068ab60` |
| 1 | Idle | exec-server | `cmd == 0x60` | 0x60 cmdt_PRODUCTION | The server first applies the command to its own copy of the world (cm_DispatchProduction), filling in ids or random seeds where clients must agree, and relays it only if that worked. Graveyard sub command: bury someone, rent a grave plot, extend, set holder, activate a section, update condition. |  | `cm_DispatchProduction` | `SERVER.cm_CommandDispatchTable:98` |
| 2 | 0x60 cmdt_PRODUCTION | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 3 | Idle | exec-client | `cmd == 0x61` | 0x61 cmdt_MOVE_SLOT | A client runs this command when it comes back from the server, or at once when playing offline. Moves an entry between graveyard slots through gv_MoveSlotEntry; status 1 when it returns 0. |  | `cm_ChkGraveyardTransfer` | `0x0068ab64` |
| 4 | Idle | exec-server | `cmd == 0x61` | 0x61 cmdt_MOVE_SLOT | The server first applies the command to its own copy of the world (cm_DispatchMoveSlot), filling in ids or random seeds where clients must agree, and relays it only if that worked. Moves an entry between graveyard slots through gv_MoveSlotEntry. |  | `cm_DispatchMoveSlot` | `SERVER.cm_CommandDispatchTable:99` |
| 5 | 0x61 cmdt_MOVE_SLOT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 6 | Idle | exec-client | `cmd == 0x62` | 0x62 cmdt_ALLOC_GRAVEYARD_WORKER | A client runs this command when it comes back from the server, or at once when playing offline. The handler treats negative allocation errors as success; with a result buffer it returns a pointer before the person table. |  | `cm_ExAllocGraveyardWorker` | `0x0068ab68` |
| 7 | Idle | exec-server | `cmd == 0x62` | 0x62 cmdt_ALLOC_GRAVEYARD_WORKER | The server applies the command, fills in the id and random seed, then relays it when its handler reports success. The handler only recognizes 0xffff as failure. |  | `cm_ExAllocGraveyardWorker` | `SERVER.cm_CommandDispatchTable:100` |
| 8 | 0x62 cmdt_ALLOC_GRAVEYARD_WORKER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 9 | Idle | exec-client | `cmd == 0x63` | 0x63 cmdt_ALLOC_ALCHEMIST | A client runs this command when it comes back from the server, or at once when playing offline. Creates an alchemist. |  | `cm_ClientExAllocAlchemist` | `0x0068ab6c` |
| 10 | Idle | exec-server | `cmd == 0x63` | 0x63 cmdt_ALLOC_ALCHEMIST | The server first applies the command to its own copy of the world (cm_ExAllocAlchemist), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates an alchemist. |  | `cm_ExAllocAlchemist` | `SERVER.cm_CommandDispatchTable:101` |
| 11 | 0x63 cmdt_ALLOC_ALCHEMIST | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 12 | Idle | exec-client | `cmd == 0x64` | 0x64 cmdt_SIM_SPECIAL_ACTION | A client runs this command when it comes back from the server, or at once when playing offline. Alchemist sub command selected by a four character code. |  | `ahm_DispatchCommand` | `0x0068ab70` |
| 13 | Idle | exec-server | `cmd == 0x64` | 0x64 cmdt_SIM_SPECIAL_ACTION | The server first applies the command to its own copy of the world (cm_ExSimSpecialAction), filling in ids or random seeds where clients must agree, and relays it only if that worked. Alchemist sub command selected by a four character code. |  | `cm_ExSimSpecialAction` | `SERVER.cm_CommandDispatchTable:102` |
| 14 | 0x64 cmdt_SIM_SPECIAL_ACTION | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 15 | Idle | exec-client | `cmd == 0x65` | 0x65 cm_ExSetCutsceneState | A client runs this command when it comes back from the server, or at once when playing offline. Stores a new value in field +0xc of the cutscene record; fails with 1 when the cutscene id is unknown. |  | `cm_ExSetCutsceneState` | `0x0068ab74` |
| 16 | Idle | exec-server | `cmd == 0x65` | 0x65 cm_ExSetCutsceneState | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:103` |
| 17 | 0x65 cm_ExSetCutsceneState | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 18 | Idle | exec-client | `cmd == 0x66` | 0x66 cm_ExDispatchSlotNCt | A client runs this command when it comes back from the server, or at once when playing offline. Reserves or frees a cannon tower slot by four character code; any other code or a failed call returns -1. |  | `cm_ExDispatchSlotNCt` | `0x0068ab78` |
| 19 | Idle | exec-server | `cmd == 0x66` | 0x66 cm_ExDispatchSlotNCt | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:104` |
| 20 | 0x66 cm_ExDispatchSlotNCt | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 21 | Idle | exec-client | `cmd == 0x67` | 0x67 cm_ExAdjustResourceSlots | A client runs this command when it comes back from the server, or at once when playing offline. Fires a cannon tower shot through gm_ExecCannonFire; fails with -1 when the tower or a free shot slot is missing. |  | `cm_ExAdjustResourceSlots` | `0x0068ab7c` |
| 22 | Idle | exec-server | `cmd == 0x67` | 0x67 cm_ExAdjustResourceSlots | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:105` |
| 23 | 0x67 cm_ExAdjustResourceSlots | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 24 | Idle | exec-client | `cmd == 0x68` | 0x68 cm_ExSetEntityRoute | A client runs this command when it comes back from the server, or at once when playing offline. Replaces the route of an object record with the points from the attached data; fails with -1 when the record is missing. |  | `cm_ExSetEntityRoute` | `0x0068ab80` |
| 25 | Idle | exec-server | `cmd == 0x68` | 0x68 cm_ExSetEntityRoute | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:106` |
| 26 | 0x68 cm_ExSetEntityRoute | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 27 | Idle | exec-client | `cmd == 0x69` | 0x69 cm_ExClearObjektResources | A client runs this command when it comes back from the server, or at once when playing offline. Frees the route of an object record; fails with -1 when the record is missing. |  | `cm_ExClearObjektResources` | `0x0068ab84` |
| 28 | Idle | exec-server | `cmd == 0x69` | 0x69 cm_ExClearObjektResources | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:107` |
| 29 | 0x69 cm_ExClearObjektResources | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec-client` | client dispatch (cm_ExecCommand) | A client's queue walker (cm_ExecCommand) runs the command after the server relayed it, or at once in single player. |
| `exec-server` | server dispatch (cm_ProcessCommandQueue) | The server's queue walker (cm_ProcessCommandQueue) runs the command when a player sent it. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 96 | 96..105 | Packet byte 0, the command id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `client command table (data, 106 handler pointers)` | native disassembly | UNKNOWN | GOLDTL `0x0068a9e0` |  |
| `cm_ProcessCommandQueue` | C source | EXACT | SERVER `0x1000aac0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `cm_CommandDispatchTable` | C source | UNKNOWN | SERVER `0x1002c3f8` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Graveyard worker allocation result](cm-graveyard-worker-allocation.md): GoldTL command 0x62 calls the graveyard worker allocator and interprets its return value. It recognizes 0xffff as failure, while negative allocator errors fall through as successful slot indices.

## Notes

- Client transitions cite the address of the table slot in the GOLDTL binary. Server transitions cite the table row in command.c.
- State labels use the names from command_ids.h where one exists, otherwise the client handler name. The names in command_ids.h are inferred, not original.
- cm_ChainNoop (server) and cm_ExNoop (client) return 0 and change nothing.

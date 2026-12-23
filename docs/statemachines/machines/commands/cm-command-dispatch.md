# Command id dispatch (client and server tables)

Generated from [`data/commands/cm-command-dispatch.json`](../../data/commands/cm-command-dispatch.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md)

Routes one queued command packet to its handler by packet byte 0. The client indexes its own 106-entry table in cm_ExecCommand, the server indexes cm_CommandDispatchTable in cm_ProcessCommandQueue. Ids 0x6a and above are never dispatched.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 10 | `*(unsigned char*) node` |

Reviewed: a second reader compared every transition with the code.

![Command id dispatch (client and server tables)](../../svg/commands/cm-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0x00 to 0x1f" as s1
    state "0x20 to 0x3f" as s2
    state "0x40 to 0x5f" as s3
    state "0x60 to 0x69" as s4
    state "Id 0x6a or above" as s5
    [*] --> s0
    s0 --> s1: exec [cmd ≥ 0x00 && cmd ≤ 0x1f]
    s0 --> s2: exec [cmd ≥ 0x20 && cmd ≤ 0x3f]
    s0 --> s3: exec [cmd ≥ 0x40 && cmd ≤ 0x5f]
    s0 --> s4: exec [cmd ≥ 0x60 && cmd ≤ 0x69]
    s0 --> s5: exec [cmd ≥ 0x6a]
    s1 --> s0: return
    s2 --> s0: return
    s3 --> s0: return
    s4 --> s0: return
    s5 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No packet is being dispatched. The queue walker is between packets. |  |
| 0x00 to 0x1f |  | normal | Ids 0x00 to 0x1f: control, allocation, economy and attribute commands. | [Command ids 0x00 to 0x1f](cm-command-dispatch-00-1f.md) |
| 0x20 to 0x3f |  | normal | Ids 0x20 to 0x3f: system, crime, cutscene, movement and building commands. | [Command ids 0x20 to 0x3f](cm-command-dispatch-20-3f.md) |
| 0x40 to 0x5f |  | normal | Ids 0x40 to 0x5f: market, office, election, cutscene and character commands. | [Command ids 0x40 to 0x5f](cm-command-dispatch-40-5f.md) |
| 0x60 to 0x69 |  | normal | Ids 0x60 to 0x69: graveyard, alchemist, slot and route commands. | [Command ids 0x60 to 0x69](cm-command-dispatch-60-69.md) |
| Id 0x6a or above |  | normal | The client drops the packet without a handler call. The server logs 'Command-Type out of Range!'. In both cases the node is already back on the free list. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec | `cmd >= 0x00 && cmd <= 0x1f` | 0x00 to 0x1f | The packet's id falls in the group of control, allocation, economy and attribute commands. The matching handler is picked on the linked page. |  |  | `cm_IsQueuedCommandComplete.c:182` |
| 1 | Idle | exec | `cmd >= 0x20 && cmd <= 0x3f` | 0x20 to 0x3f | The packet's id falls in the group of system, crime, cutscene, movement and building commands. The matching handler is picked on the linked page. |  |  | `cm_IsQueuedCommandComplete.c:182` |
| 2 | Idle | exec | `cmd >= 0x40 && cmd <= 0x5f` | 0x40 to 0x5f | The packet's id falls in the group of market, office, election, cutscene and character commands. The matching handler is picked on the linked page. |  |  | `cm_IsQueuedCommandComplete.c:182` |
| 3 | Idle | exec | `cmd >= 0x60 && cmd <= 0x69` | 0x60 to 0x69 | The packet's id falls in the group of graveyard, alchemist, slot and route commands. The matching handler is picked on the linked page. |  |  | `cm_IsQueuedCommandComplete.c:182` |
| 4 | Idle | exec | `cmd >= 0x6a` | Id 0x6a or above | The id is not a known command, which only happens with a corrupt or foreign packet. It is thrown away. Server twin: server.c:1683 and server.c:1739. |  |  | `cm_IsQueuedCommandComplete.c:141` |
| 5 | 0x00 to 0x1f | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_IsQueuedCommandComplete.c:188` |
| 6 | 0x20 to 0x3f | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_IsQueuedCommandComplete.c:188` |
| 7 | 0x40 to 0x5f | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_IsQueuedCommandComplete.c:188` |
| 8 | 0x60 to 0x69 | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_IsQueuedCommandComplete.c:188` |
| 9 | Id 0x6a or above | return |  | Idle | Nothing ran. The queue walker continues with the next queued command. |  |  | `cm_IsQueuedCommandComplete.c:188` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | dispatch one packet | The queue walker reached a packet that may run. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 0 | 0..255 | Packet byte 0, the command id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`cm_IsQueuedCommandComplete.c`](../../../../src/Develop/DieGildeAddOn/command/cm_IsQueuedCommandComplete.c) |
| `client command table (data, 106 handler pointers)` | native disassembly | UNKNOWN | GOLDTL `0x0068a9e0` |  |
| `cm_ProcessCommandQueue` | C source | EXACT | SERVER `0x1000aac0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `cm_CommandDispatchTable` | C source | UNKNOWN | SERVER `0x1002c3f8` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Action point change with clamp (command 0x5a)](cm-health-clamp.md): Command 0x5a adds a signed amount to a character's action points at +0x194 and clamps the result to 0..50. The names cmdt_MODIFY_HEALTH, cm_ExModifyHealth and cm_RequestModifyHealth say health, but the life of a character is a different value (gm_ApplyEntityHealthDelta). The server handlers for 0x5b and 0x5d do the same for a 0..0xff byte and for one of five stat bytes.
- [Alchemist action dispatch (command 0x64)](cm-sim-special-action-dispatch.md): Command 0x64 carries a four character action code at +0x10 and an entity id at +0x14. After the entity and its flag test pass, the code selects one of six alchemist operations on the entity's workplace data.
- [Apply attribute descriptors](cm-apply-field-delta.md): Handler loop of commands 0x16 and 0x17. Resolves the target record, then walks the descriptor list and switches on the element width. Command 0x16 adds each value to the field, command 0x17 overwrites the field.
- [Building upgrade step (command 0x3a)](cm-building-upgrade-level.md): Command 0x3a raises a building by one level. The building's type id is incremented, which selects the next level's type entry, and half of the missing condition is restored. A building at its highest level is refused.
- [CHANGE_BITS check and apply](cm-modify-entity-field-bits.md): Command 0x19 clears one mask and sets another in a field of 1, 2 or 4 bytes. Its group check refuses to set bit 0x800000 in a Spieler record's flag word at +0x1c8 when that bit is already set.
- [Command ids 0x00 to 0x1f](cm-command-dispatch-00-1f.md): Handler routing for command ids 0x00 to 0x1f: control, allocation, economy and attribute commands. Each id has one client handler and one server handler.
- [Command ids 0x20 to 0x3f](cm-command-dispatch-20-3f.md): Handler routing for command ids 0x20 to 0x3f: system, crime, cutscene, movement and building commands. Each id has one client handler and one server handler.
- [Command ids 0x40 to 0x5f](cm-command-dispatch-40-5f.md): Handler routing for command ids 0x40 to 0x5f: market, office, election, cutscene and character commands. Each id has one client handler and one server handler.
- [Command ids 0x60 to 0x69](cm-command-dispatch-60-69.md): Handler routing for command ids 0x60 to 0x69: graveyard, alchemist, slot and route commands. Each id has one client handler and one server handler.
- [Cutscene action dispatch (command 0x55)](cm-ex-dispatch-cutscene-action.md): Command 0x55 replays one actor action of the running cutscene on every client. The packet names the cutscene, the action kind and the actor. It is ignored unless it belongs to the cutscene that is active locally.
- [Cutscene participant reservation (command 0x59)](cm-cutscene-entity-lock.md): Command 0x59 reserves up to 16 characters for one cutscene by writing the cutscene id into each record's field +0x20c. A character of kind 6 or 7 that is already reserved for another cutscene makes the whole command fail.
- [Election candidate list (command 0x54)](cm-election-join-leave.md): Command 0x54 edits the four candidate slots of an office building's election object (prototype 0x12d). The action code is 'join', 'leav' or 'cler'. The group check and the handler repeat the same tests.
- [Employ worker (command 0x3d)](cm-employ-worker.md): Command 0x3d attaches a worker to a building. An existing unemployed character is reused, otherwise a citizen is created. The worker gets its role and occupation, a tool object for certain roles, and the building as its workplace.
- [Graveyard sub command dispatch (command 0x60)](cm-graveyard-command-dispatch.md): Command 0x60 carries a sub command number at +0x10 that selects one of seven graveyard operations. The client reports status 1 when the callee returns 0. The server stamps a fresh object id and a random seed into the packet before it dispatches.
- [Object 0x12c slot commands (command 0x53)](cm-election-or-trade.md): Command 0x53 keeps the evidence offer of a Dunkle Ecke (dark corner, building type 0x16): object 0x12c under the building's object 0x120 holds the ids of three offered pieces of evidence and a year. Code 'cler' (he_ClearDunkleEcke) empties the offer when more than one year has passed. Code 'buy ' (the player in d2_ShowDunkleEcke, the AI in ai_RequestBuyGood) removes one bought piece from the offer.
- [Object sale and transfer (command 0x11)](cm-sell-objekt.md): Command 0x11 moves a number of objects of one prototype from a source owner to a target owner and, when a unit price is given, moves credits the other way. Either side may be -1 for 'none'. The handler validates the source, then the target, then the sale limit and capacity, and only then changes anything.
- [Placeholder ids for records created in the same batch](cm-last-created-id-slots.md): Three remembered ids let a later command refer to a record that an earlier command just created. A packet field of -2, -3 or -4 is replaced by the last created Spieler, Gebaeude or Objekt id before the handler uses it. The server keeps the three ids per connection slot.
- [Production step (command 0x12)](cm-prod-objekt.md): Command 0x12 produces goods in a storage (Lager). The requested count is cut down to what the raw materials and the free storage space allow, the materials are consumed, the product is added and the owner's statistics are updated.
- [Relation matrix update (command 0x1b)](cm-relation-matrix-update.md): Command 0x1b changes sympathy values between characters. The kind field at +0x1c selects one of five operations on the two 0x300 by 0x300 byte matrices: a global decay pass, a scale of one column, or three ways to add a delta to one cell.
- [Residence occupant counter (command 0x39)](cm-residence-occupancy.md): Command 0x39 moves a character into a building as its Wohnsitz (residence). Buildings whose type class is 1 count their residents in byte +0x65 and refuse a move when the count has reached the type's limit.
- [Server assigned ids for created records](cm-server-id-assignment.md): Commands that create a record must produce the same id on every machine. The server handler writes the next id (and often a random seed) into the packet before relaying it. Each client then adopts that id when it is connected, or uses its own counter when it runs without a server.
- [Straftat (crime) record state](cm-straftat-record-state.md): Each of the 512 crime records is free, open, or claimed by a court trial. Commands 0x22, 0x23 and 0x3c move a record between these states on every client. A claimed record stores the id of the trial Handlung (action) in its state field.
- [System message dispatch (command 0x20)](cm-ex-sysmessage.md): Command 0x20 carries a one byte sub type at +0x10. The client handler switches over 21 sub types that set clocks, seeds, flags and view state. The server handler reacts to three of them and relays the rest unchanged.
- [War event record create or update (command 0x5e)](cm-war-event-upsert.md): Command 0x5e files a spy report (Gebaeude-Spionage). The spies' home building keeps one object of prototype 0xca per spied building. The handler reuses the report that already names the spied building or allocates a new one, copies the date and findings and adds the new knowledge to a level byte capped at 100 percent.

## Notes

- Client table addresses: GOLDTL 0x0068a9e0, GOLD 0x0060bd78, GOLDDETL 0x00635030 (cm_IsQueuedCommandComplete.c:59-61). The GOLDTL table was read from the binary; every slot resolves to a named function.
- The GOLD and GOLDDETL tables were also read. Every slot that resolves to a named function has the same name as GOLDTL except: GOLD 0x1f cm_ExExitToFrameLoop, GOLD 0x3a cm_ExUpgradeBuilding, GOLD 0x3e cm_ExReplaceCharacterModel, and slot 0x02, which resolves to a 'return 1' stub listed under another name in each edition. 12 GOLD slots point at functions without an inventory name.
- The server table in command.c matches the SERVER binary table at 0x1002c3f8 slot for slot.
- command.c has one table for the servers (command.c:2055) and one for the clients (command.c:2357). Slot 0x21 is cm_ExKillSpieler in the server table and cm_ExRemoveSpieler in the client table. The Gold clients differ from T&L in slots 0x1f, 0x3a and 0x3e.
- Handlers take (packet, result). The client passes the status slot of the request (or 0 when the packet carries handle -1). The server always passes 0.
- What follows a handler's return differs: the client ignores the return value (the handler marks the request's status slot itself), while the server relays a packet whose handler returned 0 and sends any other back to its sender as type 0x02; see cm-server-process-command-queue.

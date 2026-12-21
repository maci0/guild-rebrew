# commands: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

46 machines, 374 states, 835 transitions. 237 of 237 source files ruled on.

## Hierarchy

- [Command system overview](commands-overview.md) (dispatcher, level 1, 4 states)
  - [Client command pipeline](cm-client-command-pipeline.md) (sequence, level 2, 6 states)
    - [Attribute packet builder](cm-attribute-delta-packet.md) (lifecycle, level 3, 3 states)
      - [Desire packet builder](cm-desire-delta-packet.md) (lifecycle, level 4, 3 states)
    - [Cart dispatch](cm-cart-transfer.md) (sequence, level 3, 6 states)
    - [Command group hold and all-or-nothing check](cm-command-group-check.md) (fsm, level 3, 5 states)
      - [Group check handler dispatch](cm-chain-check-dispatch.md) (dispatcher, level 4, 12 states)
        - [Group check for CHANGE_ATTRIBUTE](cm-validate-attribute-delta.md) (sequence, level 4, 9 states)
    - [Command queue setup and handshake](cm-command-queue-lifecycle.md) (lifecycle, level 3, 6 states)
    - [Command status slot](cm-command-status-slot.md) (fsm, level 3, 3 states)
    - [Execute ready commands (client)](cm-exec-command.md) (sequence, level 3, 10 states)
      - [Fragment chain completion and reassembly](cm-fragment-reassembly.md) (fsm, level 4, 5 states)
    - [Flush outgoing packets](cm-flush-command-queue.md) (fsm, level 3, 5 states)
    - [Poll incoming packets](cm-poll-command-queue.md) (fsm, level 3, 3 states)
    - [Queue an outgoing command packet](cm-enqueue-client-packet.md) (sequence, level 3, 6 states)
      - [Raw payload staging buffer](cm-raw-payload-staging.md) (fsm, level 4, 2 states)
    - [Starting figures and bonus distribution](cm-distribute-starting-wares.md) (sequence, level 3, 6 states)
    - [Batch completion window](cm-command-sync-window.md) (fsm, level 4, 5 states)
  - [Command id dispatch (client and server tables)](cm-command-dispatch.md) (dispatcher, level 2, 6 states)
    - [Alchemist action dispatch (command 0x64)](cm-sim-special-action-dispatch.md) (dispatcher, level 3, 10 states)
    - [Apply attribute descriptors](cm-apply-field-delta.md) (dispatcher, level 3, 9 states)
    - [CHANGE_BITS check and apply](cm-modify-entity-field-bits.md) (dispatcher, level 3, 9 states)
    - [Command ids 0x00 to 0x1f](cm-command-dispatch-00-1f.md) (dispatcher, level 3, 33 states)
    - [Command ids 0x20 to 0x3f](cm-command-dispatch-20-3f.md) (dispatcher, level 3, 33 states)
    - [Command ids 0x40 to 0x5f](cm-command-dispatch-40-5f.md) (dispatcher, level 3, 33 states)
    - [Command ids 0x60 to 0x69](cm-command-dispatch-60-69.md) (dispatcher, level 3, 11 states)
      - [Graveyard worker allocation result](cm-graveyard-worker-allocation.md) (sequence, level 4, 5 states)
    - [Cutscene action dispatch (command 0x55)](cm-ex-dispatch-cutscene-action.md) (dispatcher, level 3, 10 states)
    - [Election candidate list (command 0x54)](cm-election-join-leave.md) (fsm, level 3, 2 states)
    - [Employ worker (command 0x3d)](cm-employ-worker.md) (sequence, level 3, 10 states)
    - [Graveyard sub command dispatch (command 0x60)](cm-graveyard-command-dispatch.md) (dispatcher, level 3, 9 states)
    - [Object 0x12c slot commands (command 0x53)](cm-election-or-trade.md) (dispatcher, level 3, 5 states)
    - [Object sale and transfer (command 0x11)](cm-sell-objekt.md) (sequence, level 3, 8 states)
    - [Production step (command 0x12)](cm-prod-objekt.md) (sequence, level 3, 7 states)
    - [Relation matrix update (command 0x1b)](cm-relation-matrix-update.md) (dispatcher, level 3, 10 states)
    - [Straftat (crime) record state](cm-straftat-record-state.md) (fsm, level 3, 3 states)
    - [System message dispatch (command 0x20)](cm-ex-sysmessage.md) (dispatcher, level 3, 25 states)
      - [Game speed index](cm-game-speed.md) (fsm, level 4, 5 states)
    - [Action point change with clamp (command 0x5a)](cm-health-clamp.md) (fsm, level 4, 4 states)
    - [Building upgrade step (command 0x3a)](cm-building-upgrade-level.md) (fsm, level 4, 2 states)
    - [Cutscene participant reservation (command 0x59)](cm-cutscene-entity-lock.md) (fsm, level 4, 2 states)
    - [Placeholder ids for records created in the same batch](cm-last-created-id-slots.md) (flags, level 4, 2 states)
    - [Residence occupant counter (command 0x39)](cm-residence-occupancy.md) (fsm, level 4, 2 states)
    - [Server assigned ids for created records](cm-server-id-assignment.md) (protocol, level 4, 4 states)
    - [War event record create or update (command 0x5e)](cm-war-event-upsert.md) (lifecycle, level 4, 6 states)
  - [Server command queue processing](cm-server-process-command-queue.md) (sequence, level 2, 10 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Action point change with clamp (command 0x5a)](cm-health-clamp.md) | fsm | 4 | 4 | 4 | source | Command 0x5a adds a signed amount to a character's action points at +0x194 and clamps the result to 0..50. The names cmdt_MODIFY_HEALTH, cm_ExModifyHealth and cm_RequestModifyHealth say health, but the life of a character is a different value (gm_ApplyEntityHealthDelta). The server handlers for 0x5b and 0x5d do the same for a 0..0xff byte and for one of five stat bytes. |
| [Alchemist action dispatch (command 0x64)](cm-sim-special-action-dispatch.md) | dispatcher | 3 | 10 | 18 | source | Command 0x64 carries a four character action code at +0x10 and an entity id at +0x14. After the entity and its flag test pass, the code selects one of six alchemist operations on the entity's workplace data. |
| [Apply attribute descriptors](cm-apply-field-delta.md) | dispatcher | 3 | 9 | 14 | source | Handler loop of commands 0x16 and 0x17. Resolves the target record, then walks the descriptor list and switches on the element width. Command 0x16 adds each value to the field, command 0x17 overwrites the field. |
| [Attribute packet builder](cm-attribute-delta-packet.md) | lifecycle | 3 | 3 | 5 | source | Builds the payload of a CHANGE_ATTRIBUTE (0x16) or SET_ATTRIBUTE (0x17) command in a global buffer. Begin clears it, each append adds one field descriptor while the payload stays under 0x77 bytes, and a send call copies it into a packet. |
| [Batch completion window](cm-command-sync-window.md) | fsm | 4 | 5 | 10 | source | Lets a caller queue several commands and wait for all of them. cm_BeginCommandSync and cm_EndCommandSync record the tick range, cm_AreQueuedCommandsDone scans the status slots of that range. |
| [Building upgrade step (command 0x3a)](cm-building-upgrade-level.md) | fsm | 4 | 2 | 4 | source | Command 0x3a raises a building by one level. The building's type id is incremented, which selects the next level's type entry, and half of the missing condition is restored. A building at its highest level is refused. |
| [Cart dispatch](cm-cart-transfer.md) | sequence | 3 | 6 | 8 | source | Sends a loaded cart from one building to another. Running actions for the cart are ended, a tutorial hook may veto the dispatch, then a transport action is requested and the escort fee is charged. |
| [CHANGE_BITS check and apply](cm-modify-entity-field-bits.md) | dispatcher | 3 | 9 | 16 | source | Command 0x19 clears one mask and sets another in a field of 1, 2 or 4 bytes. Its group check refuses to set bit 0x800000 in a Spieler record's flag word at +0x1c8 when that bit is already set. |
| [Client command pipeline](cm-client-command-pipeline.md) | sequence | 2 | 6 | 8 | source | The client side of the command system. Game code builds a 0x99 byte packet and queues it, then each call of cm_StepCommandQueue sends or loops back outgoing packets, receives incoming ones and executes what is ready. |
| [Command group hold and all-or-nothing check](cm-command-group-check.md) | fsm | 3 | 5 | 8 | source | Commands between a type 5 packet and a type 6 packet form a group. The queue walker holds the group until the type 6 packet is present, then runs every member's check handler. The result is written into the type bytes: 1 for accepted, 2 for rejected. |
| [Command id dispatch (client and server tables)](cm-command-dispatch.md) | dispatcher | 2 | 6 | 10 | native | Routes one queued command packet to its handler by packet byte 0. The client indexes its own 106-entry table in cm_ExecCommand, the server indexes cm_CommandDispatchTable in cm_ProcessCommandQueue. Ids 0x6a and above are never dispatched. |
| [Command ids 0x00 to 0x1f](cm-command-dispatch-00-1f.md) | dispatcher | 3 | 33 | 96 | native | Handler routing for command ids 0x00 to 0x1f: control, allocation, economy and attribute commands. Each id has one client handler and one server handler. |
| [Command ids 0x20 to 0x3f](cm-command-dispatch-20-3f.md) | dispatcher | 3 | 33 | 96 | native | Handler routing for command ids 0x20 to 0x3f: system, crime, cutscene, movement and building commands. Each id has one client handler and one server handler. |
| [Command ids 0x40 to 0x5f](cm-command-dispatch-40-5f.md) | dispatcher | 3 | 33 | 96 | native | Handler routing for command ids 0x40 to 0x5f: market, office, election, cutscene and character commands. Each id has one client handler and one server handler. |
| [Command ids 0x60 to 0x69](cm-command-dispatch-60-69.md) | dispatcher | 3 | 11 | 30 | native | Handler routing for command ids 0x60 to 0x69: graveyard, alchemist, slot and route commands. Each id has one client handler and one server handler. |
| [Command queue setup and handshake](cm-command-queue-lifecycle.md) | lifecycle | 3 | 6 | 10 | source | Builds the command node pool, clears the status slots, sends the type 3 init packet and waits for the server's type 3 reply before commands flow. A missing or wrong reply closes the connection. |
| [Command status slot](cm-command-status-slot.md) | fsm | 3 | 3 | 10 | source | One of 0x8000 ten byte records that report the outcome of a request to the code that issued it. The slot is pending from queuing until the command comes back and runs, then holds success or failure plus a result pointer. |
| [Command system overview](commands-overview.md) | dispatcher | 1 | 4 | 6 | source | Every change to the game world travels as a command packet. The map shows the client pipeline, the server queue and the table that routes a packet to its handler. |
| [Cutscene action dispatch (command 0x55)](cm-ex-dispatch-cutscene-action.md) | dispatcher | 3 | 10 | 18 | source | Command 0x55 replays one actor action of the running cutscene on every client. The packet names the cutscene, the action kind and the actor. It is ignored unless it belongs to the cutscene that is active locally. |
| [Cutscene participant reservation (command 0x59)](cm-cutscene-entity-lock.md) | fsm | 4 | 2 | 5 | source | Command 0x59 reserves up to 16 characters for one cutscene by writing the cutscene id into each record's field +0x20c. A character of kind 6 or 7 that is already reserved for another cutscene makes the whole command fail. |
| [Desire packet builder](cm-desire-delta-packet.md) | lifecycle | 4 | 3 | 4 | source | Second builder with its own buffer, used for CHANGE_DESIRE (0x18). Each entry is a one byte desire index and a four byte value, so an append costs 5 bytes under the same 0x77 limit. |
| [Election candidate list (command 0x54)](cm-election-join-leave.md) | fsm | 3 | 2 | 12 | source | Command 0x54 edits the four candidate slots of an office building's election object (prototype 0x12d). The action code is 'join', 'leav' or 'cler'. The group check and the handler repeat the same tests. |
| [Employ worker (command 0x3d)](cm-employ-worker.md) | sequence | 3 | 10 | 16 | source | Command 0x3d attaches a worker to a building. An existing unemployed character is reused, otherwise a citizen is created. The worker gets its role and occupation, a tool object for certain roles, and the building as its workplace. |
| [Execute ready commands (client)](cm-exec-command.md) | sequence | 3 | 10 | 21 | source | Walks the execute queue once. A closed connection fails everything. Otherwise each node is held back while a group is open or its fragment chain is incomplete, or it is unlinked, reassembled, sequence checked and dispatched through the client command table. |
| [Flush outgoing packets](cm-flush-command-queue.md) | fsm | 3 | 5 | 11 | source | Empties the outgoing list. Offline, each packet is copied into the execute queue. Online, one packet at a time is handed to the network send buffer, and the function stops when the buffer is still busy. |
| [Fragment chain completion and reassembly](cm-fragment-reassembly.md) | fsm | 4 | 5 | 9 | source | Decides whether a queued command may run. A command that names a follow up tick must wait until every type 7 fragment of its chain is in the execute queue. The chain is then copied into cm_IncomingPacketData. |
| [Game speed index](cm-game-speed.md) | fsm | 4 | 5 | 13 | source | The game speed is an index from 0 to 4 that selects the simulation tick interval. Clients never change it locally: they send system message 0x12 and every side applies the clamped index when the message executes. |
| [Graveyard sub command dispatch (command 0x60)](cm-graveyard-command-dispatch.md) | dispatcher | 3 | 9 | 24 | source | Command 0x60 carries a sub command number at +0x10 that selects one of seven graveyard operations. The client reports status 1 when the callee returns 0. The server stamps a fresh object id and a random seed into the packet before it dispatches. |
| [Graveyard worker allocation result](cm-graveyard-worker-allocation.md) | sequence | 4 | 5 | 5 | native | GoldTL command 0x62 calls the graveyard worker allocator and interprets its return value. It recognizes 0xffff as failure, while negative allocator errors fall through as successful slot indices. |
| [Group check for CHANGE_ATTRIBUTE](cm-validate-attribute-delta.md) | sequence | 4 | 9 | 14 | source | Precondition check for command 0x16 inside a group. Walks the same descriptor list as the handler and rejects writes to a Spieler record's id field and spouse links that point at a missing or already married partner. |
| [Group check handler dispatch](cm-chain-check-dispatch.md) | dispatcher | 4 | 12 | 33 | native | Routes each member of a command group to its precondition check by command id. Ten ids have a real check, all others map to a no-op. cm_CheckCommandGroup calls the table once per member before any member runs. |
| [Object 0x12c slot commands (command 0x53)](cm-election-or-trade.md) | dispatcher | 3 | 5 | 9 | source | Command 0x53 keeps the evidence offer of a Dunkle Ecke (dark corner, building type 0x16): object 0x12c under the building's object 0x120 holds the ids of three offered pieces of evidence and a year. Code 'cler' (he_ClearDunkleEcke) empties the offer when more than one year has passed. Code 'buy ' (the player in d2_ShowDunkleEcke, the AI in ai_RequestBuyGood) removes one bought piece from the offer. |
| [Object sale and transfer (command 0x11)](cm-sell-objekt.md) | sequence | 3 | 8 | 26 | source | Command 0x11 moves a number of objects of one prototype from a source owner to a target owner and, when a unit price is given, moves credits the other way. Either side may be -1 for 'none'. The handler validates the source, then the target, then the sale limit and capacity, and only then changes anything. |
| [Placeholder ids for records created in the same batch](cm-last-created-id-slots.md) | flags | 4 | 2 | 5 | source | Three remembered ids let a later command refer to a record that an earlier command just created. A packet field of -2, -3 or -4 is replaced by the last created Spieler, Gebaeude or Objekt id before the handler uses it. The server keeps the three ids per connection slot. |
| [Poll incoming packets](cm-poll-command-queue.md) | fsm | 3 | 3 | 6 | source | Moves every fully received packet from the single receive slot into the execute queue. Does nothing offline. Stops with 1 when the node pool is empty. |
| [Production step (command 0x12)](cm-prod-objekt.md) | sequence | 3 | 7 | 13 | source | Command 0x12 produces goods in a storage (Lager). The requested count is cut down to what the raw materials and the free storage space allow, the materials are consumed, the product is added and the owner's statistics are updated. |
| [Queue an outgoing command packet](cm-enqueue-client-packet.md) | sequence | 3 | 6 | 9 | source | Copies a request into the outgoing ring slot for the next command tick, marks its status slot pending and appends it to the outgoing list. A staged raw payload is cut into type 7 fragments that follow the packet. |
| [Raw payload staging buffer](cm-raw-payload-staging.md) | fsm | 4 | 2 | 6 | source | Holds one variable length payload of up to 0x3fe bytes for the next queued command. The buffer is either empty or staged. Queuing the next command turns it into a chain of type 7 fragment packets and empties it. |
| [Relation matrix update (command 0x1b)](cm-relation-matrix-update.md) | dispatcher | 3 | 10 | 17 | source | Command 0x1b changes sympathy values between characters. The kind field at +0x1c selects one of five operations on the two 0x300 by 0x300 byte matrices: a global decay pass, a scale of one column, or three ways to add a delta to one cell. |
| [Residence occupant counter (command 0x39)](cm-residence-occupancy.md) | fsm | 4 | 2 | 6 | source | Command 0x39 moves a character into a building as its Wohnsitz (residence). Buildings whose type class is 1 count their residents in byte +0x65 and refuse a move when the count has reached the type's limit. |
| [Server assigned ids for created records](cm-server-id-assignment.md) | protocol | 4 | 4 | 5 | source | Commands that create a record must produce the same id on every machine. The server handler writes the next id (and often a random seed) into the packet before relaying it. Each client then adopts that id when it is connected, or uses its own counter when it runs without a server. |
| [Server command queue processing](cm-server-process-command-queue.md) | sequence | 2 | 10 | 20 | source | The server walks the incoming queue of each of its 8 connection slots. A packet that may run is moved to the slot's free list and dispatched. Success is relayed to every connected client, failure is reported to the sender only. |
| [Starting figures and bonus distribution](cm-distribute-starting-wares.md) | sequence | 3 | 6 | 7 | source | Creates the starting figures of a new game in two command batches. Batch one allocates each figure and moves its starting credits. Batch two adjusts the five skill bytes of figures whose bonus choice is not the neutral one. Each batch is waited for through the completion window. |
| [Straftat (crime) record state](cm-straftat-record-state.md) | fsm | 3 | 3 | 12 | source | Each of the 512 crime records is free, open, or claimed by a court trial. Commands 0x22, 0x23 and 0x3c move a record between these states on every client. A claimed record stores the id of the trial Handlung (action) in its state field. |
| [System message dispatch (command 0x20)](cm-ex-sysmessage.md) | dispatcher | 3 | 25 | 51 | native | Command 0x20 carries a one byte sub type at +0x10. The client handler switches over 21 sub types that set clocks, seeds, flags and view state. The server handler reacts to three of them and relays the rest unchanged. |
| [War event record create or update (command 0x5e)](cm-war-event-upsert.md) | lifecycle | 4 | 6 | 9 | source | Command 0x5e files a spy report (Gebaeude-Spionage). The spies' home building keeps one object of prototype 0xca per spied building. The handler reuses the report that already names the spied building or allocates a new one, copies the date and findings and adds the new knowledge to a level byte capped at 100 percent. |

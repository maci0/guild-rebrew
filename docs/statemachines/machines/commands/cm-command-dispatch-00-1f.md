# Command ids 0x00 to 0x1f

Generated from [`data/commands/cm-command-dispatch-00-1f.json`](../../data/commands/cm-command-dispatch-00-1f.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Handler routing for command ids 0x00 to 0x1f: control, allocation, economy and attribute commands. Each id has one client handler and one server handler.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-dispatch-00-1f)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 33 | 96 | `*(unsigned char*) node` |

Reviewed: a second reader compared every transition with the code.

![Command ids 0x00 to 0x1f](../../svg/commands/cm-command-dispatch-00-1f.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0x00 plain packet type check" as s1
    state "0x01 status 1 (accepted) marker" as s2
    state "0x02 status 2 (rejected) marker" as s3
    state "0x03 queue init handshake" as s4
    state "0x04 net sync flags" as s5
    state "0x05 group begin" as s6
    state "0x06 group end" as s7
    state "0x07 raw payload fragment" as s8
    state "0x08 load buffer allocate" as s9
    state "0x09 load buffer chunk" as s10
    state "0x0a cmdt_ALLOC_RAUM" as s11
    state "0x0b cmdt_ALLOC_SPIELER" as s12
    state "0x0c cmdt_ALLOC_CLIENT_SPIELER" as s13
    state "0x0d cmdt_CHANGE_PLAYER_IDENTITY" as s14
    state "0x0e cmdt_FREE" as s15
    state "0x0f cmdt_MOVE_CREDITS" as s16
    state "0x10 cmdt_TRANSFER_CURRENCY_NO_KILL" as s17
    state "0x11 cmdt_SELL_OBJEKT" as s18
    state "0x12 cmdt_PROD_OBJEKT" as s19
    state "0x13 cmdt_MOVE_OBJEKT" as s20
    state "0x14 cmdt_CLEAR_LAGERSLOT" as s21
    state "0x15 cmdt_ALLOC_OBJEKT" as s22
    state "0x16 cmdt_CHANGE_ATTRIBUTE" as s23
    state "0x17 cmdt_SET_ATTRIBUTE" as s24
    state "0x18 cmdt_CHANGE_DESIRE" as s25
    state "0x19 cmdt_CHANGE_BITS" as s26
    state "0x1a cmdt_CHANGE_FLOAT" as s27
    state "0x1b cmdt_COPY_ENTITY_DATA" as s28
    state "0x1c cmdt_SET_HE" as s29
    state "0x1d cm_ExSetHE" as s30
    state "0x1e cm_ExAdvanceGameTick" as s31
    state "0x1f cm_ExExitToMainFrame" as s32
    [*] --> s0
    s0 --> s1: exec-client [cmd == 0x00]
    s0 --> s1: exec-server [cmd == 0x00]
    s1 --> s0: return
    s0 --> s2: exec-client [cmd == 0x01]
    s0 --> s2: exec-server [cmd == 0x01]
    s2 --> s0: return
    s0 --> s3: exec-client [cmd == 0x02]
    s0 --> s3: exec-server [cmd == 0x02]
    s3 --> s0: return
    s0 --> s4: exec-client [cmd == 0x03]
    s0 --> s4: exec-server [cmd == 0x03]
    s4 --> s0: return
    s0 --> s5: exec-client [cmd == 0x04]
    s0 --> s5: exec-server [cmd == 0x04]
    s5 --> s0: return
    s0 --> s6: exec-client [cmd == 0x05]
    s0 --> s6: exec-server [cmd == 0x05]
    s6 --> s0: return
    s0 --> s7: exec-client [cmd == 0x06]
    s0 --> s7: exec-server [cmd == 0x06]
    s7 --> s0: return
    s0 --> s8: exec-client [cmd == 0x07]
    s0 --> s8: exec-server [cmd == 0x07]
    s8 --> s0: return
    s0 --> s9: exec-client [cmd == 0x08]
    s0 --> s9: exec-server [cmd == 0x08]
    s9 --> s0: return
    s0 --> s10: exec-client [cmd == 0x09]
    s0 --> s10: exec-server [cmd == 0x09]
    s10 --> s0: return
    s0 --> s11: exec-client [cmd == 0x0a]
    s0 --> s11: exec-server [cmd == 0x0a]
    s11 --> s0: return
    s0 --> s12: exec-client [cmd == 0x0b]
    s0 --> s12: exec-server [cmd == 0x0b]
    s12 --> s0: return
    s0 --> s13: exec-client [cmd == 0x0c]
    s0 --> s13: exec-server [cmd == 0x0c]
    s13 --> s0: return
    s0 --> s14: exec-client [cmd == 0x0d]
    s0 --> s14: exec-server [cmd == 0x0d]
    s14 --> s0: return
    s0 --> s15: exec-client [cmd == 0x0e]
    s0 --> s15: exec-server [cmd == 0x0e]
    s15 --> s0: return
    s0 --> s16: exec-client [cmd == 0x0f]
    s0 --> s16: exec-server [cmd == 0x0f]
    s16 --> s0: return
    s0 --> s17: exec-client [cmd == 0x10]
    s0 --> s17: exec-server [cmd == 0x10]
    s17 --> s0: return
    s0 --> s18: exec-client [cmd == 0x11]
    s0 --> s18: exec-server [cmd == 0x11]
    s18 --> s0: return
    s0 --> s19: exec-client [cmd == 0x12]
    s0 --> s19: exec-server [cmd == 0x12]
    s19 --> s0: return
    s0 --> s20: exec-client [cmd == 0x13]
    s0 --> s20: exec-server [cmd == 0x13]
    s20 --> s0: return
    s0 --> s21: exec-client [cmd == 0x14]
    s0 --> s21: exec-server [cmd == 0x14]
    s21 --> s0: return
    s0 --> s22: exec-client [cmd == 0x15]
    s0 --> s22: exec-server [cmd == 0x15]
    s22 --> s0: return
    s0 --> s23: exec-client [cmd == 0x16]
    s0 --> s23: exec-server [cmd == 0x16]
    s23 --> s0: return
    s0 --> s24: exec-client [cmd == 0x17]
    s0 --> s24: exec-server [cmd == 0x17]
    s24 --> s0: return
    s0 --> s25: exec-client [cmd == 0x18]
    s0 --> s25: exec-server [cmd == 0x18]
    s25 --> s0: return
    s0 --> s26: exec-client [cmd == 0x19]
    s0 --> s26: exec-server [cmd == 0x19]
    s26 --> s0: return
    s0 --> s27: exec-client [cmd == 0x1a]
    s0 --> s27: exec-server [cmd == 0x1a]
    s27 --> s0: return
    s0 --> s28: exec-client [cmd == 0x1b]
    s0 --> s28: exec-server [cmd == 0x1b]
    s28 --> s0: return
    s0 --> s29: exec-client [cmd == 0x1c]
    s0 --> s29: exec-server [cmd == 0x1c]
    s29 --> s0: return
    s0 --> s30: exec-client [cmd == 0x1d]
    s0 --> s30: exec-server [cmd == 0x1d]
    s30 --> s0: return
    s0 --> s31: exec-client [cmd == 0x1e]
    s0 --> s31: exec-server [cmd == 0x1e]
    s31 --> s0: return
    s0 --> s32: exec-client [cmd == 0x1f]
    s0 --> s32: exec-server [cmd == 0x1f]
    s32 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No packet is being dispatched. The queue walker is between packets. |  |
| 0x00 plain packet type check | `0x00` | normal | Plain packet with no game effect. The client only marks the request as done. Spent payload fragments also end up with this type. Client handler: cm_ChkCommandType. Server handler: cm_ChkCommandType. |  |
| 0x01 status 1 (accepted) marker | `0x01` | normal | Marker that a command group passed its checks. It carries no game change; the group's members follow and run normally. Client handler: cm_MarkAndReturn. Server handler: cm_MarkAndReturn. |  |
| 0x02 status 2 (rejected) marker | `0x02` | normal | Marks a refused command. When a command group fails its checks, cm_CheckCommandGroup rewrites the group start, every member and the group end to 0x02, so none of them runs its own handler. The handler returns failure and nothing changes. Client handler: cm_RejectCommand. Server handler: cm_RejectCommand. |  |
| 0x03 queue init handshake | `0x03` | normal | Handshake a client sends when it sets up its command queue; the server answers it in the lobby receive path. If one reaches the game dispatch, cm_ChkCommandType rejects it because 0x03 is not one of the types 0x00, 0x05, 0x06 and 0x07 it accepts. Client handler: cm_ChkCommandType. Server handler: cm_ChkCommandType. |  |
| 0x04 net sync flags | `0x04` | normal | Carries network sync flag bits. The client ORs them into its sync flags, which the game loop uses to pause or resume for other players. Client handler: cm_OrCommandFlags. Server handler: cm_MarkAndReturn. |  |
| 0x05 group begin | `0x05` | normal | Start of a command group, a set of commands that must all be allowed or all be refused. The queue walker normally rewrites it to 1 or 2 before it is dispatched. Client handler: cm_ChkCommandType. Server handler: cm_ChkCommandType. |  |
| 0x06 group end | `0x06` | normal | End of a command group. Like the group start it is normally rewritten to 1 or 2 before dispatch. Client handler: cm_ChkCommandType. Server handler: cm_ChkCommandType. |  |
| 0x07 raw payload fragment | `0x07` | normal | One 128 byte piece of a long payload (for example a chat text or a record). The client never runs it; it is consumed when its owning command is reassembled. Client handler: cm_ChkCommandType. Server handler: cm_ChkCommandType. |  |
| 0x08 load buffer allocate | `0x08` | normal | Tells the client how large an incoming bulk transfer is so it can allocate the load buffer. What is transferred (most likely the host's game state for a joining player) was not traced. Client handler: cm_AllocateLoadBuffer. Server handler: cm_MarkAndReturn. |  |
| 0x09 load buffer chunk | `0x09` | normal | Carries one chunk of the bulk transfer and appends it to the load buffer. Client handler: cm_AppendLoadChunk. Server handler: cm_MarkAndReturn. |  |
| 0x0a cmdt_ALLOC_RAUM | `0x0a` | normal | Creates a Raum (room) or Gebaeude (building) record. The new id is remembered so later commands of the same batch can refer to it as -3. Client handler: cm_CreateGebaeude. Server handler: cm_ExAllocRaum. |  |
| 0x0b cmdt_ALLOC_SPIELER | `0x0b` | normal | Creates a Spieler record, the game's word for any person: dynasty member, worker or townsman. The new id is remembered as -2. Client handler: cm_ExAllocSpieler. Server handler: cm_ExAllocSpieler. |  |
| 0x0c cmdt_ALLOC_CLIENT_SPIELER | `0x0c` | normal | Creates the Spieler record of a connected human player's own character. Client handler: cm_ExAllocClientSpieler. Server handler: cm_ExAllocClientSpieler. |  |
| 0x0d cmdt_CHANGE_PLAYER_IDENTITY | `0x0d` | normal | Changes a player's identity, used when control passes to another family member. The client calls gm_TransferDynastyEstate and, on success, offers the new character from a graveyard slot to the office candidate pool; the server calls gm_ChangePlayerIdentityImpl. Client handler: cm_ExChangePlayerIdentity. Server handler: cm_ExChangePlayerIdentity. |  |
| 0x0e cmdt_FREE | `0x0e` | normal | Deletes a building or a person by id. An id that resolves to an Objekt is refused (the server logs "Can't free Objects"). Client handler: cm_ExFreeEntity. Server handler: cm_ExFree. |  |
| 0x0f cmdt_MOVE_CREDITS | `0x0f` | normal | Moves money: takes the amount from the paying owner and gives it to the receiving owner. Fails when the payer does not have enough. Client handler: cm_ClientExMoveCredits. Server handler: cm_ExMoveCredits. Group check: cm_ChkMoveCredits (client), cm_ChkMoveCredits (server). |  |
| 0x10 cmdt_TRANSFER_CURRENCY_NO_KILL | `0x10` | normal | Moves money like 0x0f but subtracts with gm_SubObjectNoKill, which keeps the payer's money record alive when it reaches zero. Client handler: cm_ExTransferCurrency. Server handler: cm_ExTransferCurrencyNoKill. |  |
| 0x11 cmdt_SELL_OBJEKT | `0x11` | normal | Sells or hands over wares: moves a number of items from one owner to another and pays the price the other way. Client handler: cm_ExSellObjekt. Server handler: cm_ExSellObjekt. Group check: cm_ChkClientSellObjekt (client), cm_ChkSellObjekt (server). |  |
| 0x12 cmdt_PROD_OBJEKT | `0x12` | normal | Runs one production step in a workshop storage: consumes raw materials and adds the product. Client handler: cm_ExProdObjekt. Server handler: cm_ExProdObjekt. |  |
| 0x13 cmdt_MOVE_OBJEKT | `0x13` | normal | Moves an item from one storage or inventory slot to another. Client handler: cm_ExMoveObjekt. Server handler: cm_ExMoveObjekt. |  |
| 0x14 cmdt_CLEAR_LAGERSLOT | `0x14` | normal | Empties one Lagerslot (storage slot). Client handler: cm_ExClearStorageSlot. Server handler: cm_ExClearLagerslot. |  |
| 0x15 cmdt_ALLOC_OBJEKT | `0x15` | normal | Creates an Objekt (item or ware) in an owner's possession. The new id is remembered as -4. Client handler: cm_ExAllocObjektCmd. Server handler: cm_ExAllocObjekt. |  |
| 0x16 cmdt_CHANGE_ATTRIBUTE | `0x16` | normal | Adds signed amounts to numeric fields of a person, building or object, for example skill points or a marriage link. Client handler: cm_ApplyFieldDeltaPacket. Server handler: cm_ExChangeAttribute. Group check: cm_ValidateAttributeDelta (client), cm_ChkChangeAttribute (server). |  |
| 0x17 cmdt_SET_ATTRIBUTE | `0x17` | normal | Overwrites numeric fields of a person, building or object with given values. Client handler: cm_ExSetAttribute. Server handler: cm_ExSetAttribute. |  |
| 0x18 cmdt_CHANGE_DESIRE | `0x18` | normal | Raises or lowers a character's desires (needs that drive AI behaviour), clamped to 0..1000. Client handler: cm_ExChangeDesire. Server handler: cm_ExChangeDesire. |  |
| 0x19 cmdt_CHANGE_BITS | `0x19` | normal | Clears and sets flag bits of a record, for example the 'has a lover' flag of a person. Client handler: cm_ExModifyEntityFieldBits. Server handler: cm_ExChangeBits. Group check: cm_ChkChangeBits (client), cm_ChkChangeBits (server). |  |
| 0x1a cmdt_CHANGE_FLOAT | `0x1a` | normal | Adds an amount to a floating point field of a record. Client handler: cm_ClientExChangeFloat. Server handler: cm_ExChangeFloat. |  |
| 0x1b cmdt_COPY_ENTITY_DATA | `0x1b` | normal | Changes how much characters like each other: one sympathy value, a whole column, or the periodic decay of all values. Client handler: cm_ExUpdateRelationMatrix. Server handler: cm_ExCopyEntityData. |  |
| 0x1c cmdt_SET_HE | `0x1c` | normal | Creates a Handlung, the record of an ongoing action or event (a trial, a journey, a job). The server numbers it. Client handler: cm_ExCreateEvent. Server handler: cm_ExSetHE. |  |
| 0x1d cm_ExSetHE | `0x1d` | normal | Client only: updates an existing Handlung record found by id: three 14 byte headers, the action state and the 0xa0 byte payload. An unknown id fails. Client handler: cm_ExSetHE. Server handler: cm_ChainNoop. |  |
| 0x1e cm_ExAdvanceGameTick | `0x1e` | normal | Client only: sets the game time to the timestamp in the packet when that is later than the current time, then runs the due actions, the population step and the AI turns, so every machine steps the world at the same command. Client handler: cm_ExAdvanceGameTick. Server handler: cm_ChainNoop. |  |
| 0x1f cm_ExExitToMainFrame | `0x1f` | normal | Client only: closes every frame stacked above the main game loop (main_ExitToFrameHandler with main_RunGameLoop), so open dialogs and screens return to the running game. It does not leave the game. Client handler: cm_ExExitToMainFrame. Server handler: cm_ChainNoop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec-client | `cmd == 0x00` | 0x00 plain packet type check | A client runs this command when it comes back from the server, or at once when playing offline. Plain packet with no game effect. The client only marks the request as done. Spent payload fragments also end up with this type. |  | `cm_ChkCommandType` | `0x0068a9e0` |
| 1 | Idle | exec-server | `cmd == 0x00` | 0x00 plain packet type check | The server keeps no state for this command. Its handler cm_ChkCommandType only reports success, and the packet is relayed to every player. |  | `cm_ChkCommandType` | `SERVER.cm_CommandDispatchTable:2` |
| 2 | 0x00 plain packet type check | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 3 | Idle | exec-client | `cmd == 0x01` | 0x01 status 1 (accepted) marker | A client runs this command when it comes back from the server, or at once when playing offline. Marker that a command group passed its checks. It carries no game change; the group's members follow and run normally. |  | `cm_MarkAndReturn` | `0x0068a9e4` |
| 4 | Idle | exec-server | `cmd == 0x01` | 0x01 status 1 (accepted) marker | The server keeps no state for this command. Its handler cm_MarkAndReturn only reports success, and the packet is relayed to every player. |  | `cm_MarkAndReturn` | `SERVER.cm_CommandDispatchTable:3` |
| 5 | 0x01 status 1 (accepted) marker | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 6 | Idle | exec-client | `cmd == 0x02` | 0x02 status 2 (rejected) marker | A client runs this command when it comes back from the server, or at once when playing offline. Marker that a command group failed its checks. The handler returns failure, so the player's request ends as refused and nothing changes. |  | `cm_RejectCommand` | `0x0068a9e8` |
| 7 | Idle | exec-server | `cmd == 0x02` | 0x02 status 2 (rejected) marker | The server reports failure for this packet, so it goes back to its sender only and no other player sees it. |  | `cm_RejectCommand` | `SERVER.cm_CommandDispatchTable:4` |
| 8 | 0x02 status 2 (rejected) marker | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 9 | Idle | exec-client | `cmd == 0x03` | 0x03 queue init handshake | A client runs this command when it comes back from the server, or at once when playing offline. cm_ChkCommandType returns 1 for type 0x03 without marking the request done, so nothing changes. |  | `cm_ChkCommandType` | `0x0068a9ec` |
| 10 | Idle | exec-server | `cmd == 0x03` | 0x03 queue init handshake | cm_ChkCommandType returns 1 for type 0x03 and logs "Invalid Commandtype in Execution". The server then sends the packet back to its sender only, as type 0x02, instead of relaying it. |  | `cm_ChkCommandType` | `SERVER.cm_CommandDispatchTable:5` |
| 11 | 0x03 queue init handshake | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 12 | Idle | exec-client | `cmd == 0x04` | 0x04 net sync flags | A client runs this command when it comes back from the server, or at once when playing offline. Carries network sync flag bits. The client ORs them into its sync flags, which the game loop uses to pause or resume for other players. |  | `cm_OrCommandFlags` | `0x0068a9f0` |
| 13 | Idle | exec-server | `cmd == 0x04` | 0x04 net sync flags | The server keeps no state for this command. Its handler cm_MarkAndReturn only reports success, and the packet is relayed to every player. |  | `cm_MarkAndReturn` | `SERVER.cm_CommandDispatchTable:6` |
| 14 | 0x04 net sync flags | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 15 | Idle | exec-client | `cmd == 0x05` | 0x05 group begin | A client runs this command when it comes back from the server, or at once when playing offline. Start of a command group, a set of commands that must all be allowed or all be refused. The queue walker normally rewrites it to 1 or 2 before it is dispatched. |  | `cm_ChkCommandType` | `0x0068a9f4` |
| 16 | Idle | exec-server | `cmd == 0x05` | 0x05 group begin | The server keeps no state for this command. Its handler cm_ChkCommandType only reports success, and the packet is relayed to every player. |  | `cm_ChkCommandType` | `SERVER.cm_CommandDispatchTable:7` |
| 17 | 0x05 group begin | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 18 | Idle | exec-client | `cmd == 0x06` | 0x06 group end | A client runs this command when it comes back from the server, or at once when playing offline. End of a command group. Like the group start it is normally rewritten to 1 or 2 before dispatch. |  | `cm_ChkCommandType` | `0x0068a9f8` |
| 19 | Idle | exec-server | `cmd == 0x06` | 0x06 group end | The server keeps no state for this command. Its handler cm_ChkCommandType only reports success, and the packet is relayed to every player. |  | `cm_ChkCommandType` | `SERVER.cm_CommandDispatchTable:8` |
| 20 | 0x06 group end | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 21 | Idle | exec-client | `cmd == 0x07` | 0x07 raw payload fragment | A client runs this command when it comes back from the server, or at once when playing offline. One 128 byte piece of a long payload (for example a chat text or a record). The client never runs it; it is consumed when its owning command is reassembled. |  | `cm_ChkCommandType` | `0x0068a9fc` |
| 22 | Idle | exec-server | `cmd == 0x07` | 0x07 raw payload fragment | The server keeps no state for this command. Its handler cm_ChkCommandType only reports success, and the packet is relayed to every player. |  | `cm_ChkCommandType` | `SERVER.cm_CommandDispatchTable:9` |
| 23 | 0x07 raw payload fragment | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 24 | Idle | exec-client | `cmd == 0x08` | 0x08 load buffer allocate | A client runs this command when it comes back from the server, or at once when playing offline. Tells the client how large an incoming bulk transfer is so it can allocate the load buffer. What is transferred (most likely the host's game state for a joining player) was not traced. |  | `cm_AllocateLoadBuffer` | `0x0068aa00` |
| 25 | Idle | exec-server | `cmd == 0x08` | 0x08 load buffer allocate | The server keeps no state for this command. Its handler cm_MarkAndReturn only reports success, and the packet is relayed to every player. |  | `cm_MarkAndReturn` | `SERVER.cm_CommandDispatchTable:10` |
| 26 | 0x08 load buffer allocate | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 27 | Idle | exec-client | `cmd == 0x09` | 0x09 load buffer chunk | A client runs this command when it comes back from the server, or at once when playing offline. Carries one chunk of the bulk transfer and appends it to the load buffer. |  | `cm_AppendLoadChunk` | `0x0068aa04` |
| 28 | Idle | exec-server | `cmd == 0x09` | 0x09 load buffer chunk | The server keeps no state for this command. Its handler cm_MarkAndReturn only reports success, and the packet is relayed to every player. |  | `cm_MarkAndReturn` | `SERVER.cm_CommandDispatchTable:11` |
| 29 | 0x09 load buffer chunk | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 30 | Idle | exec-client | `cmd == 0x0a` | 0x0a cmdt_ALLOC_RAUM | A client runs this command when it comes back from the server, or at once when playing offline. Creates a Raum (room) or Gebaeude (building) record. The new id is remembered so later commands of the same batch can refer to it as -3. |  | `cm_CreateGebaeude` | `0x0068aa08` |
| 31 | Idle | exec-server | `cmd == 0x0a` | 0x0a cmdt_ALLOC_RAUM | The server first applies the command to its own copy of the world (cm_ExAllocRaum), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates a Raum (room) or Gebaeude (building) record. The new id is remembered so later commands of the same batch can refer to it as -3. |  | `cm_ExAllocRaum` | `SERVER.cm_CommandDispatchTable:12` |
| 32 | 0x0a cmdt_ALLOC_RAUM | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 33 | Idle | exec-client | `cmd == 0x0b` | 0x0b cmdt_ALLOC_SPIELER | A client runs this command when it comes back from the server, or at once when playing offline. Creates a Spieler record, the game's word for any person: dynasty member, worker or townsman. The new id is remembered as -2. |  | `cm_ExAllocSpieler` | `0x0068aa0c` |
| 34 | Idle | exec-server | `cmd == 0x0b` | 0x0b cmdt_ALLOC_SPIELER | The server first applies the command to its own copy of the world (cm_ExAllocSpieler), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates a Spieler record, the game's word for any person: dynasty member, worker or townsman. The new id is remembered as -2. |  | `cm_ExAllocSpieler` | `SERVER.cm_CommandDispatchTable:13` |
| 35 | 0x0b cmdt_ALLOC_SPIELER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 36 | Idle | exec-client | `cmd == 0x0c` | 0x0c cmdt_ALLOC_CLIENT_SPIELER | A client runs this command when it comes back from the server, or at once when playing offline. Creates the Spieler record of a connected human player's own character. |  | `cm_ExAllocClientSpieler` | `0x0068aa10` |
| 37 | Idle | exec-server | `cmd == 0x0c` | 0x0c cmdt_ALLOC_CLIENT_SPIELER | The server first applies the command to its own copy of the world (cm_ExAllocClientSpieler), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates the Spieler record of a connected human player's own character. |  | `cm_ExAllocClientSpieler` | `SERVER.cm_CommandDispatchTable:14` |
| 38 | 0x0c cmdt_ALLOC_CLIENT_SPIELER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 39 | Idle | exec-client | `cmd == 0x0d` | 0x0d cmdt_CHANGE_PLAYER_IDENTITY | A client runs this command when it comes back from the server, or at once when playing offline. gm_TransferDynastyEstate moves the estate to the new character; on success a character found in a graveyard slot is offered to the office candidate pool. |  | `cm_ExChangePlayerIdentity` `gm_TransferDynastyEstate` `gv_FindEntityGraveyardSlot` `gv_RequestAddCandidateToOfficePool` | `0x0068aa14` |
| 40 | Idle | exec-server | `cmd == 0x0d` | 0x0d cmdt_CHANGE_PLAYER_IDENTITY | The server applies the change to its own copy of the world with gm_ChangePlayerIdentityImpl. The handler returns success even when that fails (it only logs "cm_ExChangePlayerIdentity() failed"), so the packet is always relayed. |  | `cm_ExChangePlayerIdentity` `gm_ChangePlayerIdentityImpl` | `SERVER.cm_CommandDispatchTable:15` |
| 41 | 0x0d cmdt_CHANGE_PLAYER_IDENTITY | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 42 | Idle | exec-client | `cmd == 0x0e` | 0x0e cmdt_FREE | A client runs this command when it comes back from the server, or at once when playing offline. Deletes a building (gm_FreeGebaeude) or a person (gm_KillSpieler) by id; an Objekt id is refused. |  | `cm_ExFreeEntity` | `0x0068aa18` |
| 43 | Idle | exec-server | `cmd == 0x0e` | 0x0e cmdt_FREE | The server first applies the command to its own copy of the world (cm_ExFree), filling in ids or random seeds where clients must agree, and relays it only if that worked. Deletes a building (gm_FreeGebaeude) or a person (gm_KillSpieler) by id; an Objekt id is refused. |  | `cm_ExFree` | `SERVER.cm_CommandDispatchTable:16` |
| 44 | 0x0e cmdt_FREE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 45 | Idle | exec-client | `cmd == 0x0f` | 0x0f cmdt_MOVE_CREDITS | A client runs this command when it comes back from the server, or at once when playing offline. Moves money: takes the amount from the paying owner and gives it to the receiving owner. Fails when the payer does not have enough. |  | `cm_ClientExMoveCredits` | `0x0068aa1c` |
| 46 | Idle | exec-server | `cmd == 0x0f` | 0x0f cmdt_MOVE_CREDITS | The server first applies the command to its own copy of the world (cm_ExMoveCredits), filling in ids or random seeds where clients must agree, and relays it only if that worked. Moves money: takes the amount from the paying owner and gives it to the receiving owner. Fails when the payer does not have enough. |  | `cm_ExMoveCredits` | `SERVER.cm_CommandDispatchTable:17` |
| 47 | 0x0f cmdt_MOVE_CREDITS | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 48 | Idle | exec-client | `cmd == 0x10` | 0x10 cmdt_TRANSFER_CURRENCY_NO_KILL | A client runs this command when it comes back from the server, or at once when playing offline. Moves money like 0x0f but subtracts with gm_SubObjectNoKill, which keeps the payer's money record alive when it reaches zero. |  | `cm_ExTransferCurrency` | `0x0068aa20` |
| 49 | Idle | exec-server | `cmd == 0x10` | 0x10 cmdt_TRANSFER_CURRENCY_NO_KILL | The server first applies the command to its own copy of the world (cm_ExTransferCurrencyNoKill), filling in ids or random seeds where clients must agree, and relays it only if that worked. Moves money like 0x0f but subtracts with gm_SubObjectNoKill, which keeps the payer's money record alive when it reaches zero. |  | `cm_ExTransferCurrencyNoKill` | `SERVER.cm_CommandDispatchTable:18` |
| 50 | 0x10 cmdt_TRANSFER_CURRENCY_NO_KILL | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 51 | Idle | exec-client | `cmd == 0x11` | 0x11 cmdt_SELL_OBJEKT | A client runs this command when it comes back from the server, or at once when playing offline. Sells or hands over wares: moves a number of items from one owner to another and pays the price the other way. |  | `cm_ExSellObjekt` | `0x0068aa24` |
| 52 | Idle | exec-server | `cmd == 0x11` | 0x11 cmdt_SELL_OBJEKT | The server first applies the command to its own copy of the world (cm_ExSellObjekt), filling in ids or random seeds where clients must agree, and relays it only if that worked. Sells or hands over wares: moves a number of items from one owner to another and pays the price the other way. |  | `cm_ExSellObjekt` | `SERVER.cm_CommandDispatchTable:19` |
| 53 | 0x11 cmdt_SELL_OBJEKT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 54 | Idle | exec-client | `cmd == 0x12` | 0x12 cmdt_PROD_OBJEKT | A client runs this command when it comes back from the server, or at once when playing offline. Runs one production step in a workshop storage: consumes raw materials and adds the product. |  | `cm_ExProdObjekt` | `0x0068aa28` |
| 55 | Idle | exec-server | `cmd == 0x12` | 0x12 cmdt_PROD_OBJEKT | The server first applies the command to its own copy of the world (cm_ExProdObjekt), filling in ids or random seeds where clients must agree, and relays it only if that worked. Runs one production step in a workshop storage: consumes raw materials and adds the product. |  | `cm_ExProdObjekt` | `SERVER.cm_CommandDispatchTable:20` |
| 56 | 0x12 cmdt_PROD_OBJEKT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 57 | Idle | exec-client | `cmd == 0x13` | 0x13 cmdt_MOVE_OBJEKT | A client runs this command when it comes back from the server, or at once when playing offline. Moves an item from one storage or inventory slot to another. |  | `cm_ExMoveObjekt` | `0x0068aa2c` |
| 58 | Idle | exec-server | `cmd == 0x13` | 0x13 cmdt_MOVE_OBJEKT | The server first applies the command to its own copy of the world (cm_ExMoveObjekt), filling in ids or random seeds where clients must agree, and relays it only if that worked. Moves an item from one storage or inventory slot to another. |  | `cm_ExMoveObjekt` | `SERVER.cm_CommandDispatchTable:21` |
| 59 | 0x13 cmdt_MOVE_OBJEKT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 60 | Idle | exec-client | `cmd == 0x14` | 0x14 cmdt_CLEAR_LAGERSLOT | A client runs this command when it comes back from the server, or at once when playing offline. Empties one Lagerslot (storage slot). |  | `cm_ExClearStorageSlot` | `0x0068aa30` |
| 61 | Idle | exec-server | `cmd == 0x14` | 0x14 cmdt_CLEAR_LAGERSLOT | The server first applies the command to its own copy of the world (cm_ExClearLagerslot), filling in ids or random seeds where clients must agree, and relays it only if that worked. Empties one Lagerslot (storage slot). |  | `cm_ExClearLagerslot` | `SERVER.cm_CommandDispatchTable:22` |
| 62 | 0x14 cmdt_CLEAR_LAGERSLOT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 63 | Idle | exec-client | `cmd == 0x15` | 0x15 cmdt_ALLOC_OBJEKT | A client runs this command when it comes back from the server, or at once when playing offline. Creates an Objekt (item or ware) in an owner's possession. The new id is remembered as -4. |  | `cm_ExAllocObjektCmd` | `0x0068aa34` |
| 64 | Idle | exec-server | `cmd == 0x15` | 0x15 cmdt_ALLOC_OBJEKT | The server first applies the command to its own copy of the world (cm_ExAllocObjekt), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates an Objekt (item or ware) in an owner's possession. The new id is remembered as -4. |  | `cm_ExAllocObjekt` | `SERVER.cm_CommandDispatchTable:23` |
| 65 | 0x15 cmdt_ALLOC_OBJEKT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 66 | Idle | exec-client | `cmd == 0x16` | 0x16 cmdt_CHANGE_ATTRIBUTE | A client runs this command when it comes back from the server, or at once when playing offline. Adds signed amounts to numeric fields of a person, building or object, for example skill points or a marriage link. |  | `cm_ApplyFieldDeltaPacket` | `0x0068aa38` |
| 67 | Idle | exec-server | `cmd == 0x16` | 0x16 cmdt_CHANGE_ATTRIBUTE | The server first applies the command to its own copy of the world (cm_ExChangeAttribute), filling in ids or random seeds where clients must agree, and relays it only if that worked. Adds signed amounts to numeric fields of a person, building or object, for example skill points or a marriage link. |  | `cm_ExChangeAttribute` | `SERVER.cm_CommandDispatchTable:24` |
| 68 | 0x16 cmdt_CHANGE_ATTRIBUTE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 69 | Idle | exec-client | `cmd == 0x17` | 0x17 cmdt_SET_ATTRIBUTE | A client runs this command when it comes back from the server, or at once when playing offline. Overwrites numeric fields of a person, building or object with given values. |  | `cm_ExSetAttribute` | `0x0068aa3c` |
| 70 | Idle | exec-server | `cmd == 0x17` | 0x17 cmdt_SET_ATTRIBUTE | The server first applies the command to its own copy of the world (cm_ExSetAttribute), filling in ids or random seeds where clients must agree, and relays it only if that worked. Overwrites numeric fields of a person, building or object with given values. |  | `cm_ExSetAttribute` | `SERVER.cm_CommandDispatchTable:25` |
| 71 | 0x17 cmdt_SET_ATTRIBUTE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 72 | Idle | exec-client | `cmd == 0x18` | 0x18 cmdt_CHANGE_DESIRE | A client runs this command when it comes back from the server, or at once when playing offline. Raises or lowers a character's desires (needs that drive AI behaviour), clamped to 0..1000. |  | `cm_ExChangeDesire` | `0x0068aa40` |
| 73 | Idle | exec-server | `cmd == 0x18` | 0x18 cmdt_CHANGE_DESIRE | The server first applies the command to its own copy of the world (cm_ExChangeDesire), filling in ids or random seeds where clients must agree, and relays it only if that worked. Raises or lowers a character's desires (needs that drive AI behaviour), clamped to 0..1000. |  | `cm_ExChangeDesire` | `SERVER.cm_CommandDispatchTable:26` |
| 74 | 0x18 cmdt_CHANGE_DESIRE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 75 | Idle | exec-client | `cmd == 0x19` | 0x19 cmdt_CHANGE_BITS | A client runs this command when it comes back from the server, or at once when playing offline. Clears and sets flag bits of a record, for example the 'has a lover' flag of a person. |  | `cm_ExModifyEntityFieldBits` | `0x0068aa44` |
| 76 | Idle | exec-server | `cmd == 0x19` | 0x19 cmdt_CHANGE_BITS | The server first applies the command to its own copy of the world (cm_ExChangeBits), filling in ids or random seeds where clients must agree, and relays it only if that worked. Clears and sets flag bits of a record, for example the 'has a lover' flag of a person. |  | `cm_ExChangeBits` | `SERVER.cm_CommandDispatchTable:27` |
| 77 | 0x19 cmdt_CHANGE_BITS | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 78 | Idle | exec-client | `cmd == 0x1a` | 0x1a cmdt_CHANGE_FLOAT | A client runs this command when it comes back from the server, or at once when playing offline. Adds an amount to a floating point field of a record. |  | `cm_ClientExChangeFloat` | `0x0068aa48` |
| 79 | Idle | exec-server | `cmd == 0x1a` | 0x1a cmdt_CHANGE_FLOAT | The server first applies the command to its own copy of the world (cm_ExChangeFloat), filling in ids or random seeds where clients must agree, and relays it only if that worked. Adds an amount to a floating point field of a record. |  | `cm_ExChangeFloat` | `SERVER.cm_CommandDispatchTable:28` |
| 80 | 0x1a cmdt_CHANGE_FLOAT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 81 | Idle | exec-client | `cmd == 0x1b` | 0x1b cmdt_COPY_ENTITY_DATA | A client runs this command when it comes back from the server, or at once when playing offline. Changes how much characters like each other: one sympathy value, a whole column, or the periodic decay of all values. |  | `cm_ExUpdateRelationMatrix` | `0x0068aa4c` |
| 82 | Idle | exec-server | `cmd == 0x1b` | 0x1b cmdt_COPY_ENTITY_DATA | The server first applies the command to its own copy of the world (cm_ExCopyEntityData), filling in ids or random seeds where clients must agree, and relays it only if that worked. Changes how much characters like each other: one sympathy value, a whole column, or the periodic decay of all values. |  | `cm_ExCopyEntityData` | `SERVER.cm_CommandDispatchTable:29` |
| 83 | 0x1b cmdt_COPY_ENTITY_DATA | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 84 | Idle | exec-client | `cmd == 0x1c` | 0x1c cmdt_SET_HE | A client runs this command when it comes back from the server, or at once when playing offline. Creates a Handlung, the record of an ongoing action or event (a trial, a journey, a job). The server numbers it. |  | `cm_ExCreateEvent` | `0x0068aa50` |
| 85 | Idle | exec-server | `cmd == 0x1c` | 0x1c cmdt_SET_HE | The server first applies the command to its own copy of the world (cm_ExSetHE), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates a Handlung, the record of an ongoing action or event (a trial, a journey, a job). The server numbers it. |  | `cm_ExSetHE` | `SERVER.cm_CommandDispatchTable:30` |
| 86 | 0x1c cmdt_SET_HE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 87 | Idle | exec-client | `cmd == 0x1d` | 0x1d cm_ExSetHE | A client runs this command when it comes back from the server, or at once when playing offline. The Handlung with the given id gets the new headers, action state and payload; if it is not found the request ends refused. |  | `cm_ExSetHE` | `0x0068aa54` |
| 88 | Idle | exec-server | `cmd == 0x1d` | 0x1d cm_ExSetHE | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:31` |
| 89 | 0x1d cm_ExSetHE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 90 | Idle | exec-client | `cmd == 0x1e` | 0x1e cm_ExAdvanceGameTick | A client runs this command when it comes back from the server, or at once when playing offline. A timestamp that is not later than the current game time changes nothing but still marks the request done. |  | `cm_ExAdvanceGameTick` | `0x0068aa58` |
| 91 | Idle | exec-server | `cmd == 0x1e` | 0x1e cm_ExAdvanceGameTick | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:32` |
| 92 | 0x1e cm_ExAdvanceGameTick | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 93 | Idle | exec-client | `cmd == 0x1f` | 0x1f cm_ExExitToMainFrame | A client runs this command when it comes back from the server, or at once when playing offline. Every frame above the game loop is asked to close and the player is back on the game screen. |  | `cm_ExExitToMainFrame` `main_ExitToFrameHandler` | `0x0068aa5c` |
| 94 | Idle | exec-server | `cmd == 0x1f` | 0x1f cm_ExExitToMainFrame | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:33` |
| 95 | 0x1f cm_ExExitToMainFrame | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec-client` | client dispatch (cm_ExecCommand) | A client's queue walker (cm_ExecCommand) runs the command after the server relayed it, or at once in single player. |
| `exec-server` | server dispatch (cm_ProcessCommandQueue) | The server's queue walker (cm_ProcessCommandQueue) runs the command when a player sent it. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 0 | 0..31 | Packet byte 0, the command id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `client command table (data, 106 handler pointers)` | native disassembly | UNKNOWN | GOLDTL `0x0068a9e0` |  |
| `cm_ProcessCommandQueue` | C source | EXACT | SERVER `0x1000aac0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `cm_CommandDispatchTable` | C source | UNKNOWN | SERVER `0x1002c3f8` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Client transitions cite the address of the table slot in the GOLDTL binary. Server transitions cite the table row in command.c.
- State labels use the names from command_ids.h where one exists, otherwise the client handler name. The names in command_ids.h are inferred, not original.
- cm_ChainNoop (server) and cm_ExNoop (client) return 0 and change nothing.

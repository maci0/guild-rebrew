# Europa 1400 Gold network wire protocol

This reference covers LAN discovery, lobby traffic, game-state transfer and
simulation commands in the reconstructed Gold family. Frame layouts come from
the senders and receivers. The [opcode index](#tcp-opcode-index) names the
handlers from the original English GoldTL client and English server DLL.
Compatibility between editions and unidentified payload fields remain open.

## Transports

| Transport | Destination | Use |
| --- | --- | --- |
| IPv4 UDP | `255.255.255.255:12345` | Server announcements and leaderboard datagrams |
| IPv4 TCP | Selected host and configured port, default 7531 (`0x1d6b`) | Lobby, save transfer and simulation |

The server reads `[Config] Port` from `game.ini`. The client reads
`[Network] Port` for its connection port. Socket address fields use network
byte order. Application integers are little-endian and may be unaligned.
Offsets below are zero-based and hexadecimal. `u8`, `u16` and `u32` are
unsigned integers of the indicated bit widths.

Sources: [server startup](../src/Develop/DieGildeAddOnServer/server.c),
[client configuration](../src/Develop/DieGildeAddOn/game/WinMain.c),
[client connection](../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c),
[broadcast sender](../src/Develop/Units/net/broadcast.c).

## UDP discovery and leaderboard

Each datagram begins with three little-endian words. All lengths include the
prefix.

```text
Offset   00       02       04       06
       +--------+--------+--------+---------------------+
       | 1 u16  | type   | length | type-specific bytes |
       +--------+--------+--------+---------------------+
```

| Type | Length | Meaning |
| --- | --- | --- |
| 1 | `0x6a` (106) | New game announcement |
| 2 | `0xb9` (185) | Leaderboard row |
| 3 | `0xcf` (207) | Leaderboard header |
| 4 | `0x6a` (106) | Saved game announcement |

### Game announcement, types 1 and 4

| Offset | Bytes | Field |
| --- | --- | --- |
| `00` | 2 | Constant 1 |
| `02` | 2 | Announcement type |
| `04` | 2 | Total length `0x6a` |
| `06` | `0x20` | NUL-terminated player/session name in a fixed field |
| `26` | 1 | Configured player count |
| `27` | 1 | Connected player count, set on broadcast |
| `28` | 2 | TCP port as a little-endian word |
| `2a` | `0x20` | Type 4 save name/path string |
| `4a` | `0x20` | Type 4 bytes copied from the save header at `+0x78` |

The server announces during the lobby after roughly three seconds and on
completion of the ready check. The browser listens for three seconds, lists
up to eight hosts and deduplicates by UDP source IPv4 address. It retains the
first `0x2a` announcement bytes for type 1 and all `0x6a` for type 4.
The browser uses the datagram's source IP as the host. The game loop passes
the configured client port to the TCP connector.

Sources: [new game writer](../src/Develop/Units/d2.v1/d2_HostNetworkGame.c),
[saved game writer](../src/Develop/DieGildeAddOn/loadsave/ls_LoadNetworkSaveHeader.c),
[browser](../src/Develop/Units/d2.v1/d2_ShowServerBrowser.c),
[listener](../src/Develop/Units/net/nt_ListenForServerAnnouncements.c).

### Leaderboard, types 3 and 2

A batch sends one type 3 header, then one type 2 row per ranked entry. The
browser's discovery path selects types 1 and 4.

| Type | Offset | Bytes | Field |
| --- | --- | --- | --- |
| 3 | `06` | `5 × 0x18` | Five localized column captions |
| 3 | `7e` | `0x20` | City display name |
| 3 | `9e` | `0x18` | Wealth caption |
| 3 | `b6` | `0x18` | Victory points caption |
| 3 | `ce` | 1 | Row count |
| 2 | `06` | 4 | Entity ID |
| 2 | `0a` | 4 | Wealth in town units |
| 2 | `0e` | 4 | Points from ranking record |
| 2 | `12` | 1 | Row count |
| 2 | `13` | 1 | Entity category, 1 for kinds 6 and 7, 2 otherwise |
| 2 | `14` | 5 | Raw entity bytes from `+0x80` |
| 2 | `19` | `0x18` | Entity name |
| 2 | `31` | `0x20` | Localized text selected by entity field `+0x164` |
| 2 | `51` | `0x20` | Localized text selected by `+0x0d` |
| 2 | `71` | `0x24` | Localized text selected by `+0x166` |
| 2 | `95` | `0x24` | Localized text selected by `+0x169` |

Interpret text within its field boundary. The producer uses game-localized
bytes and fixed-width copies. [Leaderboard producer](../src/Develop/DieGildeAddOn/game/he_BroadcastLeaderboard.c)

## TCP frames

```text
Offset   00     01–02    03     04–07     08–0b    0c–0f      10…
       +------+--------+------+---------+--------+----------+--------+
       | code | length | slot | status  | count  | next     | body   |
       | u8   | u16 LE | u8   | i32 LE  | u32 LE | u32 LE   |        |
       +------+--------+------+---------+--------+----------+--------+
```

The stream reader assembles the three-byte opcode and length prefix, reads the total length at
`01`, then assembles the rest of that frame. TCP segment boundaries are
independent of frame boundaries. Nonblocking I/O can span several update
cycles. The common command header is 16 bytes. The command size routine
includes it in every returned length. The `0x99`-byte in-memory packet
contains a `0x80`-byte body area, a byte at `90` and linked-list pointers at
`91` and `95`. The pointers are queue bookkeeping. The default transmitted
size is `0x91`.

| Offset | Meaning |
| --- | --- |
| `00` | One-byte opcode. See the [index](#tcp-opcode-index). |
| `01` | Total frame length, including the header. |
| `03` | Sender connection slot, stamped by the server in its normal command queue path. Server-generated startup messages can use `0xff`. |
| `04` | Request/status index. The client selects `count & 0x7fff` when queuing a request. `-1` (`ff ff ff ff`) means no local status slot. |
| `08` | Client command counter. Receivers use it for ordering diagnostics and fragment lookup. |
| `0c` | Next fragment's command counter. Zero ends the chain. |
| `10` | Body start. The opcode and session phase determine its meaning. |

For normal gameplay requests, the server stamps the sender slot, processes
the command, queues the accepted packet for the requester, then can relay it
to other active players with status index `-1`. Rejected requests can return
as opcode `02`. Server-generated and lobby traffic have their own paths.

Native receive entry points are GoldTL `0x004210a0` and English server
`0x1000a340`.

Sources: [queue record](../src/Develop/DieGildeAddOn/command/client_queued_packet.h),
[client enqueue](../src/Develop/DieGildeAddOn/command/cm_EnqueueClientPacket.c),
[client receive](../src/Develop/Units/net/nt_ReceivePacketFragments.c),
[server I/O and routing](../src/Develop/DieGildeAddOnServer/server.c),
[client dispatch](../src/Develop/DieGildeAddOn/command/cm_IsQueuedCommandComplete.c).

## Session sequence

```mermaid
sequenceDiagram
    participant H as Host client
    participant S as Server
    participant C as Joining client
    S-->>C: UDP session announcement
    C->>S: TCP connect and 03 request
    S->>C: 03 reply with assigned ID and role
    H->>S: 5f lobby requests
    C->>S: 5f lobby requests
    S->>H: 5f lobby replies and broadcasts
    S->>C: 5f lobby replies and broadcasts
    Note over H,C: Lobby completes when the configured players are ready
    S->>H: 04 flags and 20 startup messages
    S->>C: 04 flags and 20 startup messages
    H->>S: 08 total length, then 09 chunks
    opt Server redistributes game state
        S->>C: 08 total length, then 09 chunks
    end
    loop Simulation
        C->>S: Commands and synchronization
        S->>C: Results and simulation updates
        S->>H: Relayed updates
    end
```

The `03` request and reply are `0x1c` bytes and carry the
scene-init magic `0xa03ef57c` at `10`. The server writes the assigned
connection ID at `14` and role code 1 for the host or 2 for other clients
at `18`. The connection then enters lobby mode. This diagram shows the
major phases. Individual startup messages depend on role and mode.
[Scene-init writer](../src/Develop/DieGildeAddOn/command/cm_SendCommandQueueInit.c),
[client parser](../src/Develop/DieGildeAddOn/command/cm_RecvSceneInitPacket.c),
[server state machine](../src/Develop/DieGildeAddOnServer/server.c)

### Lobby opcode `5f`

Total length `0x80`. The `u32` at `10` selects the operation. Data begins
at `14`.

| Subcode | Operation | Fields and behavior |
| --- | --- | --- |
| 0 | List players | Reply has `u32` count at `14` and eight `u32` ID slots from `18`. |
| 1 | Set ready | Client ID at `14`, ready flag as `u32` at `18` (0 or 1). Server broadcasts valid changes to the lobby. |
| 2 | Join | Player record at `14`, `0x57` bytes. Server initializes readiness at `18` and handles slot selection at `20`. |
| 3 | Leave/state change | Broadcast contains the client ID at `14` and a host flag at `18`. |
| 4 | Update player record | `0x57` bytes at `14`, starting with client ID. Server updates its stored copy and broadcasts it. |
| 5 | Look up player record | Requested ID at `14`. Reply replaces that area with the `0x57`-byte record. |
| 6 | Route lobby message | Destination ID at `18`. Zero broadcasts to active lobby connections. A directed message goes to the recipient and is echoed to the sender when distinct. |

Sources: [lobby handlers](../src/Develop/DieGildeAddOn/command/lobbycommands.c),
[ready request](../src/Develop/DieGildeAddOn/command/lb_RequestToggleReady.c),
[leave request](../src/Develop/DieGildeAddOn/command/lb_RequestLeaveLobby.c).

### Save transfer

```text
08 | common header (length 0x14) | padded total bytes u32
09 | common header (length 0x91) | 128 consecutive save bytes | byte 0x90
09 | common header (length 0x91) | next 128 save bytes        | byte 0x90
…
```

The host sends the transfer length, then successive 128-byte slices of the
save. The sender computes `(file_size / 128 + 1) * 128` with integer
division, including one extra block for an already aligned save. The
receiver appends chunks in order and finishes once the accumulated length
reaches the announced total. Chunks carry no separate byte offset. The
extra frame byte at `90` is outside the 128-byte save slice and has no
established meaning. The server opens the uploaded save through the gzip
read path and can relay the buffered game state to other clients using the same frame pair.

Sources: [host upload](../src/Develop/DieGildeAddOn/loadsave/loadsave_c/ls_SendGame.c),
[client allocation](../src/Develop/DieGildeAddOn/command/cm_AllocateLoadBuffer.c),
[client chunk handling](../src/Develop/DieGildeAddOn/command/cm_AppendLoadChunk.c),
[server transfer](../src/Develop/DieGildeAddOnServer/server.c),
[save reader](../src/Develop/DieGildeAddOn/loadsave/loadsave.c).

### Command groups and attached data

Opcodes `05` and `06` bracket a command group. The queue holds the opener
until a closer arrives. The chain validator marks accepted boundaries as
`01` and failed group entries as `02`.
[Group and chain validation](../src/Develop/DieGildeAddOn/command/command.c)

Opcode `07` carries chunks of an attachment. The parent points to the
first chunk via `0c`. The receiver follows links by sender slot and
command counter before dispatching the parent.

```text
Parent    [next = count A] [opcode-specific body]
07 A      [next = count B] [u16 attachment length][first 126 bytes]
07 B      [next = count C] [next 128 bytes]
07 last   [next = 0]       [final bytes in 128-byte body area]
```

The declared attachment length determines the usable bytes. The client
staging code accepts up to 1022 attachment bytes, plus the two-byte length.
Each `07` frame has total length `0x91` and the attachment uses the
`10..8f` body. [Staging](../src/Develop/DieGildeAddOn/command/cm_StageRawPacketPayload.c),
[chunk send](../src/Develop/DieGildeAddOn/command/cm_FlushPendingDataPackets.c),
[reassembly](../src/Develop/DieGildeAddOn/command/cm_ReassembleQueuedCommand.c).

### Variable-size commands

| Opcode | Layout | Total length |
| --- | --- | --- |
| `16`, `17` | Entity ID `u32` at `10`, count `u8` at `14`, packed entries from `15`. Each entry has element width `u8`, element count `u8`, field offset `u16`, then the values. The writers use element widths 1, 2 or 4. | `0x15 + sum(4 + width * count)` |
| `18` | Entity ID `u32` at `10`, count `u8` at `14`, entries at `15`. Each entry has a desire selector `u8` and value `i32`. | `0x15 + 5 * count` |
| `20` | System message. Subtype `u8` at `10` and subtype fields at `11`. Subtype `0e` is the short synchronization message. | `0x11` for subtype `0e`, otherwise `0x8d` |

Example of a short synchronization frame with illustrative slot, status and
counter values. Length `11 00` is 17 bytes.

```text
20 11 00 00  01 00 00 00  01 00 00 00  00 00 00 00  0e
```

Sources: [size routine](../src/Develop/DieGildeAddOn/game/ahm_GetCommandPayloadSize.c),
[delta writer](../src/Develop/DieGildeAddOn/command/cm_AppendPacketFieldDelta.c),
[value writer](../src/Develop/DieGildeAddOn/command/cm_AppendPacketFieldValue.c),
[desire writer](../src/Develop/DieGildeAddOn/command/cm_AppendDesireDelta.c).

### System message subtypes

These meanings describe the English GoldTL-family client handler and
server send paths. Offsets are absolute within a TCP frame.

| Subtype | Known fields and effect |
| --- | --- |
| `00` | Day `i32@11` and RNG seed `u32@15`. Updates weather and sky. |
| `02` | Startup mode flag `i32@11`. Selects the client synchronization flag. |
| `03` | 14-byte game-clock record at `11`, read as 4, 2, 4 and 4 bytes. |
| `04` | Entity and query IDs at `11` and `15` for refreshing a building view. |
| `05` | RNG seed `u32@11`. Clears the history scroll state. |
| `06` | One-byte setting at `11`. |
| `07` | Per-client startup index `u32@11`. |
| `08` | Mission entity ID `i32@11` to activate. |
| `09` | Mission setting `u8@11` and word `u32@15`. |
| `0a` | Mission completion. Entity ID `i32@11`, exit flag `i32@21`, job argument `i32@31` when used. |
| `0c` | Rebuilds scene state. |
| `0d` | Building pennant texture update, `i32@11`. |
| `0e` | Short synchronization stamp, body contains the subtype byte alone. |
| `0f` | Value `i32@11` and NUL-terminated text at `15`. |
| `10` | Two values `i32@11` and `i32@15`, stored in a free pair slot. |
| `11` | Entity ID `i32@11`, used in the local player comparison. |
| `12` | Game speed index `i32@11`. |
| `13` | Setting value `i32@11`. |
| `14` | Special office index `i32@11`. |

Sources: [system message handlers](../src/Develop/DieGildeAddOn/command/command.c),
[server startup and synchronization](../src/Develop/DieGildeAddOnServer/server.c).

## TCP opcode index

Sizes below are total frame bytes. `default` denotes the size routine's
`0x91` fallback. Handler names identify dispatch entries. Phase-specific
handling can precede either table, notably for handshake, lobby and save
transfer. An entry alone establishes neither direction nor a complete body
schema.

| Opcode | Length | GoldTL client dispatch | English server game dispatch |
| --- | --- | --- | --- |
| `00` | `0x91` default | `cm_ChkCommandType` | `cm_ChkCommandType` |
| `01` | `0x91` default | `cm_MarkAndReturn` | `cm_MarkAndReturn` |
| `02` | `0x91` default | `cm_RejectCommand` | `cm_RejectCommand` |
| `03` | `0x1c` | `cm_ChkCommandType` | `cm_ChkCommandType` |
| `04` | `0x11` | `cm_OrCommandFlags` | `cm_MarkAndReturn` |
| `05` | `0x91` default | `cm_ChkCommandType` | `cm_ChkCommandType` |
| `06` | `0x91` default | `cm_ChkCommandType` | `cm_ChkCommandType` |
| `07` | `0x91` default | `cm_ChkCommandType` | `cm_ChkCommandType` |
| `08` | `0x14` | `cm_AllocateLoadBuffer` | `cm_MarkAndReturn` |
| `09` | `0x91` default | `cm_AppendLoadChunk` | `cm_MarkAndReturn` |
| `0a` | `0x50` | `cm_CreateGebaeude` | `cm_ExAllocRaum` |
| `0b` | `0x2a` | `cm_ExAllocSpieler` | `cm_ExAllocSpieler` |
| `0c` | `0x49` | `cm_ExAllocClientSpieler` | `cm_ExAllocClientSpieler` |
| `0d` | `0x18` | `cm_ExChangePlayerIdentity` | `cm_ExChangePlayerIdentity` |
| `0e` | `0x91` default | `cm_ExFreeEntity` | `cm_ExFree` |
| `0f` | `0x21` | `cm_ClientExMoveCredits` | `cm_ExMoveCredits` |
| `10` | `0x91` default | `cm_ExTransferCurrency` | `cm_ExTransferCurrencyNoKill` |
| `11` | `0x27` | `cm_ExSellObjekt` | `cm_ExSellObjekt` |
| `12` | `0x1e` | `cm_ExProdObjekt` | `cm_ExProdObjekt` |
| `13` | `0x1c` | `cm_ExMoveObjekt` | `cm_ExMoveObjekt` |
| `14` | `0x16` | `cm_ExClearStorageSlot` | `cm_ExClearLagerslot` |
| `15` | `0x39` | `cm_ExAllocObjektCmd` | `cm_ExAllocObjekt` |
| `16` | variable | `cm_ApplyFieldDeltaPacket` | `cm_ExChangeAttribute` |
| `17` | variable | `cm_ExSetAttribute` | `cm_ExSetAttribute` |
| `18` | variable | `cm_ExChangeDesire` | `cm_ExChangeDesire` |
| `19` | `0x24` | `cm_ExModifyEntityFieldBits` | `cm_ExChangeBits` |
| `1a` | `0x1c` | `cm_ClientExChangeFloat` | `cm_ExChangeFloat` |
| `1b` | `0x28` | `cm_ExUpdateRelationMatrix` | `cm_ExCopyEntityData` |
| `1c` | `0x14` | `cm_ExCreateEvent` | `cm_ExSetHE` |
| `1d` | `0x5f` | `cm_ExSetHE` | `cm_ChainNoop` |
| `1e` | `0x1e` | `cm_ExAdvanceGameTick` | `cm_ChainNoop` |
| `1f` | `0x91` default | `cm_ExExitToMainFrame` | `cm_ChainNoop` |
| `20` | variable | `cm_ExSysMessage` | `cm_ExSysMessage` |
| `21` | `0x18` | `cm_ExRemoveSpieler` | `cm_ExKillSpieler` |
| `22` | `0x3d` | `cm_ExAddStraftat` | `cm_ExAddStraftat` |
| `23` | `0x18` | `cm_ExRemoveStraftat` | `cm_ChainNoop` |
| `24` | `0x18` | `cm_ExLinkEvidence` | `cm_ChainNoop` |
| `25` | `0x1c` | `cm_ExClearEvidenceLink` | `cm_ChainNoop` |
| `26` | `0x18` | `cm_ExSendCutInfo` | `cm_ChainNoop` |
| `27` | `0x18` | `cm_ExAllocCutscene` | `cm_ExAllocCutscene` |
| `28` | `0x14` | `cm_ExCreateCutsceneEntry` | `cm_ChainNoop` |
| `29` | `0x18` | `cm_ExAddCutsceneParticipant` | `cm_ChainNoop` |
| `2a` | `0x18` | `cm_ExRemoveCutsceneParticipant` | `cm_ChainNoop` |
| `2b` | `0x1c` | `cm_ExRemoveLinkedObject` | `cm_ExRemoveLinkedObject` |
| `2c` | `0x21` | `plt_ExecutePlantSlotCommand` | `cm_ChainRecordLookup` |
| `2d` | `0x1f` | `cm_ExAllocThemaPredigt` | `cm_ExAllocThemaPredigt` |
| `2e` | `0x20` | `cm_ExWalkToDummyAction` | `cm_ChainNoop` |
| `2f` | `0x3c` | `cm_ExChrWalkToDummy` | `cm_ChainNoop` |
| `30` | `0x3c` | `cm_ExChrGotoSceneObject` | `cm_ChainNoop` |
| `31` | `0x14` | `cm_ExCancelCharacterActions` | `cm_ChainNoop` |
| `32` | `0x30` | `cm_SetCharacterPosition` | `cm_ChainNoop` |
| `33` | `0x18` | `cm_ExCreateAction0x38` | `cm_ChainNoop` |
| `34` | `0x1c` | `cm_ExSpawnBuildingCharacter` | `cm_ChainNoop` |
| `35` | `0x5d` | `cm_ExChrGotoBuilding` | `cm_ChainNoop` |
| `36` | `0x1c` | `cm_ExUseGate` | `cm_ChainNoop` |
| `37` | `0x45` | `cm_ExPlayCharacterAnimation` | `cm_ChainNoop` |
| `38` | `0x1c` | `cm_ExSetGebBesitzer` | `cm_ExSetGebBesitzer` |
| `39` | `0x18` | `cm_ExAssignResidence` | `cm_ExSetWohnsitz` |
| `3a` | `0x18` | `cm_ExGebUpgrade` | `cm_ExSetGebUpgrade` |
| `3b` | `0x14` | `cm_ExDestroyBuilding` | `cm_ExDestroyBuilding` |
| `3c` | `0x20` | `cm_ExUpdateStraftatState` | `cm_ChainNoop` |
| `3d` | `0x27` | `cm_ClientExEmployWorker` | `cm_ExEmployWorker` |
| `3e` | `0x34` | `cm_ExSwapEntityModel` | `cm_ChainNoop` |
| `3f` | `0x91` default | `cm_ExSetMarktSlot` | `cm_ChainNoop` |
| `40` | `0x2f` | `cm_ExMarktSlotDelta` | `cm_ChainNoop` |
| `41` | `0x4a` | `cm_ExUpdateCityEconomy` | `cm_ChainNoop` |
| `42` | `0x14` | `cm_ExUpdateBuildingSmoke` | `cm_ChainNoop` |
| `43` | `0x14` | `cm_ExUpdateResidenceDecor` | `cm_ChainNoop` |
| `44` | `0x17` | `cm_ExAssignOffice` | `cm_ExAssignOffice` |
| `45` | `0x1f` | `cm_ClientExExecuteOffice` | `cm_ExExecuteOffice` |
| `46` | `0x19` | `cm_ExSetLaw` | `cm_ChainNoop` |
| `47` | `0x1c` | `cm_ExChangePlayerHe` | `cm_ChainNoop` |
| `48` | `0x15` | `cm_ExSetEntityLevel` | `cm_ChainNoop` |
| `49` | `0x36` | `cm_ExAllocCharacter` | `cm_ExAllocCharacter` |
| `4a` | `0x14` | `cm_ExKillTransporter` | `cm_ExKillTransporter` |
| `4b` | `0x90` | `cm_ExBroadcastChatMessage` | `cm_ExCondWrite` |
| `4c` | `0x35` | `cm_ExCreateGeb` | `cm_ExCreateGeb` |
| `4d` | `0x14` | `cm_ExStopEntityScript` | `cm_ExCondWrite` |
| `4e` | `0x40` | `cm_ExCreateCutsceneCharAction` | `cm_ExCondWrite` |
| `4f` | `0x34` | `cm_ExUpdateCharacterSubRecord` | `cm_ExCondWrite` |
| `50` | `0x44` | `cm_ExUpdateCutsceneEntitySlot` | `cm_InitDefaultResponse` |
| `51` | `0x44` | `cm_ExSendCutCommand51` | `cm_InitDefaultResponse` |
| `52` | `0x1c` | `cm_ExReduceLifespan` | `cm_InitDefaultResponse` |
| `53` | `0x24` | `cm_ClientExElectionOrTrade` | `cm_ExElectionOrTrade` |
| `54` | `0x1c` | `cm_ClientExJoinLeaveElection` | `cm_ExJoinLeaveElection` |
| `55` | `0x61` | `cm_ExDispatchCutsceneAction` | `cm_InitDefaultResponse` |
| `56` | `0x38` | `cm_ExDisasterCommand` | `cm_ExCondWrite2` |
| `57` | `0x14` | `cm_ExDestroyEntityCharacter` | `cm_ChkEntityLookup` |
| `58` | `0x14` | `cut_RemoveCutsceneCommand` | `cm_ChainNoop` |
| `59` | `0x91` default | `cm_ExCutsceneReady` | `cm_ExCutsceneReady` |
| `5a` | `0x18` | `cm_ExModifyHealth` | `cm_ExModifyHealth` |
| `5b` | `0x1c` | `cm_ExBlockCharacter` | `cm_ExModifyStamina` |
| `5c` | `0x1a` | `cm_ExSimCommand` | `cm_ExSimCommand` |
| `5d` | `0x1c` | `cm_ExModifyEntityLevel` | `cm_ExModifyStat` |
| `5e` | `0x34` | `cm_ExUpdateWarEvent` | `cm_ExAllocWarEvent` |
| `5f` | `0x80` | `lb_DispatchLobbyCommand` | `cm_ChainNoop` |
| `60` | `0x2f` | `cm_DispatchGraveyardCommand` | `cm_DispatchProduction` |
| `61` | `0x29` | `cm_ChkGraveyardTransfer` | `cm_DispatchMoveSlot` |
| `62` | `0x29` | `cm_ExAllocGraveyardWorker` | `cm_ExAllocGraveyardWorker` |
| `63` | `0x34` | `cm_ClientExAllocAlchemist` | `cm_ExAllocAlchemist` |
| `64` | `0x28` | `ahm_DispatchCommand` | `cm_ExSimSpecialAction` |
| `65` | `0x91` default | `cm_ExSetCutsceneState` | `cm_ChainNoop` |
| `66` | `0x18` | `cm_ExDispatchSlotNCt` | `cm_ChainNoop` |
| `67` | `0x90` | `cm_ExAdjustResourceSlots` | `cm_ChainNoop` |
| `68` | `0x18` | `cm_ExSetEntityRoute` | `cm_ChainNoop` |
| `69` | `0x14` | `cm_ExClearObjektResources` | `cm_ChainNoop` |

The index uses the client size routine at GoldTL `0x004c3a50`. The
server reconstruction gives opcode `32` a length of `0x34` in both server
builds, compared with `0x30` in the client routine. Read the transmitted
length at `01` when comparing captures across directions.

The original dispatch tables contain 106 little-endian function addresses
each, at GoldTL `0x0068a9e0` and English server `0x1002c3f8`. Handler names
come from the project's address bindings. Other client dispatch table bases
are Gold `0x0060bd78` and German GoldTL `0x00635030`.
[Client sizes](../src/Develop/DieGildeAddOn/game/ahm_GetCommandPayloadSize.c),
[server sizes](../src/Develop/DieGildeAddOn/game/alchemistry_logic.c),
[client dispatch bases](../src/Develop/DieGildeAddOn/command/cm_IsQueuedCommandComplete.c),
[English server metadata](../rebrew-data.toml).

## Gameplay payload layouts

The following offsets include the 16-byte command header. C packet records
can be larger than the transmitted frame. Read their fields alongside the
opcode length and use the sender or handler for variant-specific meanings.

| Opcode | Body fields | Evidence |
| --- | --- | --- |
| `04` | Sync flag byte at `10`, ORed into client flags. Server startup sends 9 to the uploading host and 2 to the other clients. | [Client flag handler](../src/Develop/DieGildeAddOn/command/cm_OrCommandFlags.c) |
| `0b`, `0c` | Player allocation records. | [Player layout](../src/Develop/DieGildeAddOn/command/cm_alloc_spieler_cmd.h), [client player layout](../src/Develop/DieGildeAddOn/command/cm_alloc_client_spieler_cmd.h) |
| `0d` | Change player identity record. | [Layout](../src/Develop/DieGildeAddOn/command/cm_change_player_identity_cmd.h) |
| `0f` | Destination `i32@10`, source `i32@14`, assigned object `i32@18`, slot kind `u8@1c`, amount `i32@1d`. | [Layout](../src/Develop/DieGildeAddOn/command/cm_move_credits_cmd.h) |
| `11` | Target and source owners `i32@10,14`, item `u16@18`, field `i32@1a`, market `u8@1e`, amount and flags `i32@1f,23`. | [Layout](../src/Develop/DieGildeAddOn/command/cm_sell_objekt_cmd.h) |
| `12` | Production order record. | [Layout](../src/Develop/DieGildeAddOn/command/cm_production_order_cmd.h) |
| `13` | Destination and source owner IDs at `10,14`, object ID at `18`, all 32-bit. | [Layout](../src/Develop/DieGildeAddOn/command/cm_move_object_cmd.h) |
| `14` | Clear storage slot record. | [Layout](../src/Develop/DieGildeAddOn/command/cm_clear_storage_slot_cmd.h) |
| `24`, `25` | Link or clear evidence records. | [Clear layout](../src/Develop/DieGildeAddOn/command/cm_clear_evidence_link_cmd.h), [link layout](../src/Develop/DieGildeAddOn/command/cm_link_evidence_cmd.h) |
| `31` | Cancel character actions record. | [Layout](../src/Develop/DieGildeAddOn/command/cm_cancel_character_actions_cmd.h) |
| `32` | Character position update. See the writer for the position data and build-specific length above. | [Writer](../src/Develop/DieGildeAddOn/command/cm_SendSetCharacterPosition.c) |
| `38`, `39` | Assign building owner or residence. | [Owner layout](../src/Develop/DieGildeAddOn/command/cm_set_geb_besitzer_cmd.h), [residence layout](../src/Develop/DieGildeAddOn/command/cm_assign_residence_cmd.h) |
| `3c`, `3d` | Update crime state or employ a worker. | [Crime layout](../src/Develop/DieGildeAddOn/command/cm_ex_update_straftat_state_cmd.h), [employment layout](../src/Develop/DieGildeAddOn/command/cm_employ_worker_cmd.h) |
| `40`, `43` | Market slot delta or residence decoration update. | [Market layout](../src/Develop/DieGildeAddOn/command/cm_market_slot_delta.h), [decoration layout](../src/Develop/DieGildeAddOn/command/cm_update_residence_decor_cmd.h) |
| `44`, `45`, `46` | Assign office, execute office or set law. | [Assign office](../src/Develop/DieGildeAddOn/command/cm_assign_office_body.h), [execute office](../src/Develop/DieGildeAddOn/command/cm_execute_office_body.h), [set law](../src/Develop/DieGildeAddOn/command/cm_set_law_body.h) |
| `47`, `48` | Change player action state or set entity level. For `48`, entity ID `i32@10` and level `u8@14`. | [Player layout](../src/Develop/DieGildeAddOn/command/cm_change_player_he_cmd.h), [level layout](../src/Develop/DieGildeAddOn/command/cm_set_entity_level_cmd.h) |
| `4b` | In-game chat, fixed `0x80`-byte body copied at `10`. Lobby chat uses `5f/06`. | [In-game chat writer](../src/Develop/DieGildeAddOn/command/cm_RequestSendChat.c) |
| `52` | Reduce lifespan record. | [Layout](../src/Develop/DieGildeAddOn/command/cm_reduce_lifespan_cmd.h) |
| `55` | Cutscene ID `i32@10`, event kind `u8@14`, position words at `15,19,1d`, rotation words at `25,29,2d`. Event data occupies `35..60` and can include an entity ID at `45`. | [Layout](../src/Develop/DieGildeAddOn/command/cm_cut_command55.h), [writer](../src/Develop/DieGildeAddOn/command/cm_EnqueueClientPacket.c) |
| `5a` | Entity ID `i32@10`, health delta `i32@14`. | [Layout](../src/Develop/DieGildeAddOn/command/cm_modify_health_cmd.h) |
| `5b`, `5d` | Block character or modify entity level. | [Block layout](../src/Develop/DieGildeAddOn/command/cm_block_character_cmd.h), [level layout](../src/Develop/DieGildeAddOn/command/cm_modify_entity_level_cmd.h) |

Lobby chat (`5f/06`) writes the sender ID at `14`, destination/channel at
`18` and a 64-byte text field at `1c`. The writer NUL-terminates the text.
[Lobby chat writer](../src/Develop/DieGildeAddOn/command/cm_SendChatMessage.c)

## Evidence limits

- Dispatch coverage is complete for the two indexed binaries. Some payload
  fields and secondary gameplay subcommands are still unnamed or unmapped.
- The embedded save is a separate format. This reference covers its transfer
  envelope.
- Sequence diagrams describe the reconstructed code paths. Live captures,
  exact string encodings and cross-edition interoperability remain unverified.

To reproduce the native prefix reads from the checkout root:

```sh
uv run --frozen rebrew binary asm show 0x004210a0 --size 488 --imports
uv run --frozen rebrew binary asm show --target server.dll 0x1000a340 --size 303 --imports
```

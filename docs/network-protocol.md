# Europa 1400 Gold network wire protocol

LAN discovery, lobby, save transfer, and simulation frames (EN GoldTL & EN server [opcode index](#tcp-opcode-index)). Cross-edition compat and unnamed fields open.

## Transports

- **IPv4 UDP** `255.255.255.255:12345`: announcements & leaderboard ([broadcast.c](../src/Develop/Units/net/broadcast.c)).
- **IPv4 TCP** host + port (default `7531`/`0x1d6b`; `game.ini` server `[Config] Port`, client `[Network] Port`): lobby, save transfer, sim ([server.c](../src/Develop/DieGildeAddOnServer/server.c), [config](../src/Develop/DieGildeAddOn/main/main.c#L9695), [connect](../src/Develop/DieGildeAddOn/main/main.c#L8905)).
- Socket addrs big-endian; app ints little-endian (may be unaligned); 0-based hex offsets; `u8`/`u16`/`u32` unsigned.

## UDP discovery and leaderboard

Prefix: `00`: `1` (`u16`), `02`: `type` (`u16`), `04`: total `length` (`u16`), `06`: payload — types `1` (`0x6a`, new game), `2` (`0xb9`, leaderboard row), `3` (`0xcf`, leaderboard header), `4` (`0x6a`, saved game).

- **Announcements (`1`/`4`, `0x6a`B)**: `06` (`0x20`B) NUL session name, `26` (1B) max players, `27` (1B) connected players, `28` (`u16`) TCP port; type `4` adds `2a` (`0x20`B) save name/path & `4a` (`0x20`B) save header `+0x78`. Server broadcasts in lobby (~3 s) & post-ready. Browser listens 3 s, keeps <=8 hosts deduped by source IP (`0x2a`B type 1 / `0x6a`B type 4), connects to source IP on client's configured port ([new](../src/Develop/DieGildeAddOn/main/main.c#L2084), [save](../src/Develop/DieGildeAddOn/main/main.c#L2133), [browser](../src/Develop/DieGildeAddOn/main/main.c#L2291), [listener](../src/Develop/Units/net/broadcast.c#L207)).
- **Leaderboard (`3` header + `2` rows; browser ignores; localized fixed-width strings; [producer](../src/Develop/DieGildeAddOn/messages/he_events.c#L9770))**:
  - Type `3`: `06` (`5×0x18`B) column captions, `7e` (`0x20`B) city, `9e` (`0x18`B) wealth caption, `b6` (`0x18`B) VP caption, `ce` (1B) row count.
  - Type `2`: `06` (4B) entity ID, `0a` (4B) wealth, `0e` (4B) points, `12` (1B) row count, `13` (1B) category (`1` kinds 6/7 else `2`), `14` (5B) entity `+0x80`, `19` (`0x18`B) name, `31`/`51` (`0x20`B) texts by `+0x164`/`+0x0d`, `71`/`95` (`0x24`B) texts by `+0x166`/`+0x169`.

## TCP frames

Header (16B, included in `length`): `00` `code`(`u8`, [index](#tcp-opcode-index)), `01` `length`(`u16` LE), `03` `slot`(`u8`, server-stamped; startup `0xff`), `04` `status`(`i32` LE, `count & 0x7fff` client-queued, `-1` none), `08` `count`(`u32` LE), `0c` `next`(`u32` LE fragment, `0` ends chain), `10..` body.

Reads 3B prefix then rest (nonblocking TCP may span ticks). In-memory packet (`0x99`B): `0x80`B body, byte `90`, queue ptrs `91`/`95`; default wire length `0x91`. Server stamps slot, executes, replies, may relay (`status=-1`); rejects via `02`. Receive VAs: GoldTL `0x004210a0`, EN server `0x1000a340` ([queue](../src/Develop/DieGildeAddOn/command/client_queued_packet.h), [command.c](../src/Develop/DieGildeAddOn/command/command.c), [net.c](../src/Develop/Units/net/net.c), [server.c](../src/Develop/DieGildeAddOnServer/server.c)).

## Session flow, lobby, saves, groups, variable frames

```mermaid
sequenceDiagram
    participant H as Host
    participant S as Server
    participant C as Client
    S-->>C: UDP announce
    C->>S: TCP + 03 req
    S->>C: 03 reply (ID, role)
    H->>S: 5f lobby
    C->>S: 5f lobby
    S->>H: 5f replies/bcast
    S->>C: 5f replies/bcast
    Note over H,C: All ready
    S->>H: 04 flags + 20 startup
    S->>C: 04 flags + 20 startup
    H->>S: 08 total, 09 chunks
    opt Relay state
        S->>C: 08 total, 09 chunks
    end
    loop Sim
        C->>S: Commands/sync
        S->>C: Results/updates
        S->>H: Relayed updates
    end
```

- **Handshake (`03`, `0x1c`B)**: magic `0xa03ef57c` `@10`; server writes conn ID `@14`, role `@18` (`1` host, `2` client) -> lobby.
- **Lobby (`5f`, `0x80`B, `u32@10` subcode, data `@14`; [lobbycommands.c](../src/Develop/DieGildeAddOn/command/lobbycommands.c))**: `0` list (`u32@14` count, 8×`u32@18` IDs); `1` ready (ID `@14`, `0/1` `@18`, broadcasts); `2` join (`0x57`B record `@14`, inits ready `@18`/slot `@20`); `3` leave/state (ID `@14`, host `@18`); `4` update (`0x57`B `@14`, stores/broadcasts); `5` lookup (ID `@14` -> `0x57`B); `6` route/chat (sender `@14`, dest `@18`, `0` broadcasts, directed echoes distinct sender; 64B NUL text `@1c`).
- **Save transfer (`08`/`09`)**: `08` (`0x14`B) announces `u32` padded total `(file_size / 128 + 1) * 128` (+1 block even when aligned); `09` (`0x91`B) sends sequential 128B slices + unknown byte `90`; server gunzips and may relay ([loadsave.c](../src/Develop/DieGildeAddOn/loadsave/loadsave.c)).
- **Groups (`05`/`06`) & attachments (`07`)**: `05`/`06` bracket groups (validator marks `01` ok / `02` fail). `07` (`0x91`B, body `10..8f`) chains via `0c` (slot+counter, `0` ends); first chunk has `u16` length + 126B, rest 128B; client stages <=1022B + 2B length.
- **Variable frames** ([comlen.c](../src/Develop/DieGildeAddOn/command/comlen.c)): `16`/`17` (`0x15 + sum(4 + width*count)`: entity `u32@10`, count `u8@14`, entries `{width u8 in 1|2|4, count u8, off u16, vals}`); `18` (`0x15 + 5*count`: entity `u32@10`, count `u8@14`, `{sel u8, val i32}`); `20` sysmsg (`u8@10` sub, `0x11`B for `0e`, else `0x8d`B; short sync example `20 11 00 00  01 00 00 00  01 00 00 00  00 00 00 00  0e`).
- **Sysmsg `20` subtypes** (abs offsets): `00` day `i32@11` + seed `u32@15` (weather/sky); `02` startup mode `i32@11`; `03` 14B clock `@11` (4+2+4+4); `04` entity/query `@11,@15` (refresh building); `05` seed `u32@11` (clear scroll); `06` `u8@11`; `07` startup idx `u32@11`; `08` activate mission `i32@11`; `09` mission `u8@11`/`u32@15`; `0a` mission done `i32@11`, exit `@21`, opt job `@31`; `0c` rebuild scene; `0d` pennant `i32@11`; `0e` short sync; `0f` `i32@11` + NUL text `@15`; `10` pair `i32@11,@15`; `11` local player entity `i32@11`; `12` speed `i32@11`; `13` setting `i32@11`; `14` office idx `i32@11`.

## TCP opcode index

Format: `op` (`len`, `*`=`0x91`, `var`=variable): GoldTL client / EN server (omit `/ server` when identical; `NOOP`=`cm_ChainNoop`, `NONE`=`cm_ExNone`, `MARK`=`cm_MarkAndReturn`). Phase code can precede tables; entries prove neither direction nor full schema.

- `00` `*` `NONE` · `01` `*` `MARK` · `02` `*` `cm_RejectCommand` · `03` `0x1c` `NONE` · `04` `0x11` `cm_OrCommandFlags`/`MARK` · `05`–`07` `*` `NONE` · `08` `0x14` `cm_AllocateLoadBuffer`/`MARK` · `09` `*` `cm_AppendLoadChunk`/`MARK`
- `0a` `0x50` `cm_CreateGebaeude`/`cm_ExAllocRaum` · `0b` `0x2a` `cm_ExAllocSpieler` · `0c` `0x49` `cm_ExAllocClientSpieler` · `0d` `0x18` `cm_ExChangePlayerIdentity` · `0e` `*` `cm_ExFreeEntity`/`cm_ExFree` · `0f` `0x21` `cm_ClientExMoveCredits`/`cm_ExMoveCredits` · `10` `*` `cm_ExTransferCurrency`/`cm_ExTransferCurrencyNoKill` · `11` `0x27` `cm_ExSellObjekt` · `12` `0x1e` `cm_ExProdObjekt` · `13` `0x1c` `cm_ExMoveObjekt` · `14` `0x16` `cm_ExClearStorageSlot`/`cm_ExClearLagerslot` · `15` `0x39` `cm_ExAllocObjektCmd`/`cm_ExAllocObjekt`
- `16` `var` `cm_ApplyFieldDeltaPacket`/`cm_ExChangeAttribute` · `17` `var` `cm_ExSetAttribute` · `18` `var` `cm_ExChangeDesire` · `19` `0x24` `cm_ExModifyEntityFieldBits`/`cm_ExChangeBits` · `1a` `0x1c` `cm_ClientExChangeFloat`/`cm_ExChangeFloat` · `1b` `0x28` `cm_ExUpdateRelationMatrix`/`cm_ExCopyEntityData` · `1c` `0x14` `cm_ExCreateEvent`/`cm_ExSetHE` · `1d` `0x5f` `cm_ExSetHE`/`NOOP` · `1e` `0x1e` `cm_ExAdvanceGameTick`/`NOOP` · `1f` `*` `cm_ExExitToMainFrame`/`NOOP`
- `20` `var` `cm_ExSysMessage` · `21` `0x18` `cm_ExRemoveSpieler`/`cm_ExKillSpieler` · `22` `0x3d` `cm_ExAddStraftat` · `23` `0x18` `cm_ExKillStraftat`/`NOOP` · `24` `0x18` `cm_ExAddBeweis`/`NOOP` · `25` `0x1c` `cm_ExKillBeweis`/`NOOP` · `26` `0x18` `cm_ExSendCutInfo`/`NOOP` · `27` `0x18` `cm_ExStartCutscene` · `28` `0x14` `cm_ExAllocCutscene`/`NOOP` · `29` `0x18` `cm_ExAddPlayerToCutscene`/`NOOP` · `2a` `0x18` `cm_ExDelPlayerInCutscene`/`NOOP` · `2b` `0x1c` `cm_ExKillObjekt` · `2c` `0x21` `plt_ExecutePlantSlotCommand`/`cm_ChainRecordLookup` · `2d` `0x1f` `cm_ExAllocThemaPredigt`
- `2e` `0x20` `cm_ExWalkToDummyAction`/`NOOP` · `2f` `0x3c` `cm_ExChrWalkToDummy`/`NOOP` · `30` `0x3c` `cm_ExChrGotoSceneObject`/`NOOP` · `31` `0x14` `cm_ExChrAbort`/`NOOP` · `32` `0x30` `cm_ExChrSetPos`/`NOOP` · `33` `0x18` `cm_ExCreateAction0x38`/`NOOP` · `34` `0x1c` `cm_ExSpawnBuildingCharacter`/`NOOP` · `35` `0x5d` `cm_ExChrGotoBuilding`/`NOOP` · `36` `0x1c` `cm_ExChrUseGate`/`NOOP` · `37` `0x45` `cm_ExChrPlayAni`/`NOOP`
- `38` `0x1c` `cm_ExSetGebBesitzer` · `39` `0x18` `cm_ExAssignResidence`/`cm_ExSetWohnsitz` · `3a` `0x18` `cm_ExGebUpgrade`/`cm_ExSetGebUpgrade` · `3b` `0x14` `cm_ExGebDestroy` · `3c` `0x20` `cm_ExUpdateStraftatState`/`NOOP` · `3d` `0x27` `cm_ClientExEmployWorker`/`cm_ExEmployWorker` · `3e` `0x34` `cm_ExSwapEntityModel`/`NOOP` · `3f` `*` `cm_ExSetMarktSlot`/`NOOP` · `40` `0x2f` `cm_ExMarktSlotDelta`/`NOOP` · `41` `0x4a` `cm_ExUpdateCityEconomy`/`NOOP` · `42` `0x14` `cm_ExUpdateSmoke`/`NOOP` · `43` `0x14` `cm_ExUpdateResidenceDecor`/`NOOP`
- `44` `0x17` `cm_ExAmtsbewerbung` · `45` `0x1f` `cm_ClientExExecuteOffice`/`cm_ExExecuteOffice` · `46` `0x19` `cm_ExSetGesetz`/`NOOP` · `47` `0x1c` `cm_ExChangePlayerHe`/`NOOP` · `48` `0x15` `cm_ExSetEntityLevel`/`NOOP` · `49` `0x36` `cm_ExAllocCharacter` · `4a` `0x14` `cm_ExKillTransporter` · `4b` `0x90` `cm_ExChatMessage`/`cm_ExCondWrite` · `4c` `0x35` `cm_ExCreateGeb` · `4d` `0x14` `cm_ExChrKillScript`/`cm_ExCondWrite` · `4e` `0x40` `cm_ExCreateCutsceneCharAction`/`cm_ExCondWrite` · `4f` `0x34` `cm_ExUpdateCharacterSubRecord`/`cm_ExCondWrite`
- `50` `0x44` `cm_ExUpdateCutsceneEntitySlot`/`cm_InitDefaultResponse` · `51` `0x44` `cm_ExSendCutCommand51`/`cm_InitDefaultResponse` · `52` `0x1c` `cm_ExReduceLifespan`/`cm_InitDefaultResponse` · `53` `0x24` `cm_ClientExElectionOrTrade`/`cm_ExElectionOrTrade` · `54` `0x1c` `cm_ClientExJoinLeaveElection`/`cm_ExJoinLeaveElection` · `55` `0x61` `cm_ExDispatchCutsceneAction`/`cm_InitDefaultResponse` · `56` `0x38` `cm_ExSimDesaster`/`cm_ExCondWrite2` · `57` `0x14` `cm_ExDestroyEntityCharacter`/`cm_ChkEntityLookup` · `58` `0x14` `cm_ExKillCutscene`/`NOOP` · `59` `*` `cm_ExCutsceneReady`
- `5a` `0x18` `cm_ExChangePlayerAp` · `5b` `0x1c` `cm_ExBlockCharacter`/`cm_ExModifyStamina` · `5c` `0x1a` `cm_ExSwapAemter` · `5d` `0x1c` `cm_ExModifyEntityLevel`/`cm_ExModifyStat` · `5e` `0x34` `cm_ExUpdateWarEvent`/`cm_ExAllocWarEvent` · `5f` `0x80` `lb_DispatchLobbyCommand`/`NOOP` · `60` `0x2f` `cm_DispatchGraveyardCommand`/`cm_DispatchProduction` · `61` `0x29` `cm_ChkGraveyardTransfer`/`cm_DispatchMoveSlot` · `62` `0x29` `cm_ExAllocGraveyardWorker` · `63` `0x34` `cm_ClientExAllocAlchemist`/`cm_ExAllocAlchemist` · `64` `0x28` `ahm_DispatchCommand`/`cm_ExSimSpecialAction` · `65` `*` `cm_ExSetCutsceneState`/`NOOP` · `66` `0x18` `cm_ExDispatchSlotNCt`/`NOOP` · `67` `0x90` `cm_ExAdjustResourceSlots`/`NOOP` · `68` `0x18` `cm_ExSetEntityRoute`/`NOOP` · `69` `0x14` `cm_ExClearObjektResources`/`NOOP`

Client size VA: GoldTL `0x004c3a50` (servers give opcode `32` `0x34` vs client `0x30`; trust wire `@01`). 106-entry dispatch tables: GoldTL `0x0068a9e0`, EN server `0x1002c3f8`, Gold `0x0060bd78`, DE GoldTL `0x00635030` ([rebrew-data.toml](../rebrew-data.toml)).

## Gameplay payloads & limits

Offsets include 16B header; C structs in `src/Develop/DieGildeAddOn/command/command_packets.h` (line links below) may exceed wire size:
- `04` sync `u8@10` ORed (startup `9` host, `2` others) · `0b`/`0c` player/client alloc ([L46](../src/Develop/DieGildeAddOn/command/command_packets.h#L46), [L19](../src/Develop/DieGildeAddOn/command/command_packets.h#L19)) · `0d` identity ([hdr](../src/Develop/DieGildeAddOn/command/cm_change_player_identity_cmd.h)) · `0f` dest/src/obj `i32@10,14,18`, kind `u8@1c`, amt `i32@1d` ([L323](../src/Develop/DieGildeAddOn/command/command_packets.h#L323)) · `11` owners `i32@10,14`, item `u16@18`, field `i32@1a`, market `u8@1e`, amt/flags `i32@1f,23` ([L402](../src/Develop/DieGildeAddOn/command/command_packets.h#L402)) · `12` prod ([L360](../src/Develop/DieGildeAddOn/command/command_packets.h#L360)) · `13` owners/obj `i32@10,14,18` ([L346](../src/Develop/DieGildeAddOn/command/command_packets.h#L346)) · `14` clear slot ([L143](../src/Develop/DieGildeAddOn/command/command_packets.h#L143))
- `24`/`25` evidence ([L130](../src/Develop/DieGildeAddOn/command/command_packets.h#L130), [L243](../src/Develop/DieGildeAddOn/command/command_packets.h#L243)) · `31` abort ([L105](../src/Develop/DieGildeAddOn/command/command_packets.h#L105)) · `32` char pos (`command.c`) · `38`/`39` owner/residence ([L438](../src/Develop/DieGildeAddOn/command/command_packets.h#L438), [L77](../src/Develop/DieGildeAddOn/command/command_packets.h#L77)) · `3c`/`3d` crime/employ ([L218](../src/Develop/DieGildeAddOn/command/command_packets.h#L218), [L196](../src/Develop/DieGildeAddOn/command/command_packets.h#L196)) · `40`/`43` market/decor ([L257](../src/Develop/DieGildeAddOn/command/command_packets.h#L257), [L478](../src/Develop/DieGildeAddOn/command/command_packets.h#L478)) · `44`–`46` office/law ([L67](../src/Develop/DieGildeAddOn/command/command_packets.h#L67), [L231](../src/Develop/DieGildeAddOn/command/command_packets.h#L231), [L453](../src/Develop/DieGildeAddOn/command/command_packets.h#L453))
- `47`/`48` HE state/entity level (`48`: entity `i32@10`, level `u8@14`; [L117](../src/Develop/DieGildeAddOn/command/command_packets.h#L117), [L424](../src/Develop/DieGildeAddOn/command/command_packets.h#L424)) · `4b` chat (`0x80`B `@10`; lobby uses `5f/06`) · `52` lifespan ([L388](../src/Develop/DieGildeAddOn/command/command_packets.h#L388)) · `55` cutscene `i32@10`, kind `u8@14`, pos `@15,19,1d`, rot `@25,29,2d`, data `35..60` (entity `@45`; [L156](../src/Develop/DieGildeAddOn/command/command_packets.h#L156)) · `5a` entity/health `i32@10,14` ([L309](../src/Develop/DieGildeAddOn/command/command_packets.h#L309)) · `5b`/`5d` block/level ([L91](../src/Develop/DieGildeAddOn/command/command_packets.h#L91), [L294](../src/Develop/DieGildeAddOn/command/command_packets.h#L294))

Limits: dispatch complete for both indexed binaries; some fields/subcommands open; saves use own format; live captures, encodings, and cross-edition interop unverified. Repro prefix reads:

```sh
uv run --frozen rebrew binary asm show 0x004210a0 --size 488 --imports
uv run --frozen rebrew binary asm show --target server.dll 0x1000a340 --size 303 --imports
```

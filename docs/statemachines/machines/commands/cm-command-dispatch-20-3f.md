# Command ids 0x20 to 0x3f

Generated from [`data/commands/cm-command-dispatch-20-3f.json`](../../data/commands/cm-command-dispatch-20-3f.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Handler routing for command ids 0x20 to 0x3f: system, crime, cutscene, movement and building commands. Each id has one client handler and one server handler.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-dispatch-20-3f)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 33 | 96 | `*(unsigned char*) node` |

Reviewed: a second reader compared every transition with the code.

![Command ids 0x20 to 0x3f](../../svg/commands/cm-command-dispatch-20-3f.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0x20 cmdt_SYS_MESSAGE" as s1
    state "0x21 cmdt_KILL_SPIELER" as s2
    state "0x22 cmdt_ADD_STRAFTAT" as s3
    state "0x23 cm_ExRemoveStraftat" as s4
    state "0x24 cm_ExLinkEvidence" as s5
    state "0x25 cm_ExClearEvidenceLink" as s6
    state "0x26 cm_ExSendCutInfo" as s7
    state "0x27 cmdt_ALLOC_CUTSCENE" as s8
    state "0x28 cm_ExCreateCutsceneEntry" as s9
    state "0x29 cm_ExAddCutsceneParticipant" as s10
    state "0x2a cm_ExRemoveCutsceneParticipant" as s11
    state "0x2b cmdt_REMOVE_LINKED_OBJECT" as s12
    state "0x2c plt_ExecutePlantSlotCommand" as s13
    state "0x2d cmdt_ALLOC_THEMA_PREDIGT" as s14
    state "0x2e cm_ExWalkToDummyAction" as s15
    state "0x2f cm_ExChrWalkToDummy" as s16
    state "0x30 cm_ExChrGotoSceneObject" as s17
    state "0x31 cm_ExCancelCharacterActions" as s18
    state "0x32 cm_SetCharacterPosition" as s19
    state "0x33 cm_ExCreateAction0x38" as s20
    state "0x34 cm_ExSpawnBuildingCharacter" as s21
    state "0x35 cm_ExChrGotoBuilding" as s22
    state "0x36 cm_ExUseGate" as s23
    state "0x37 cm_ExPlayCharacterAnimation" as s24
    state "0x38 cmdt_SET_GEB_BESITZER" as s25
    state "0x39 cmdt_SET_WOHNSITZ" as s26
    state "0x3a cmdt_SET_GEB_UPGRADE" as s27
    state "0x3b cmdt_DESTROY_BUILDING" as s28
    state "0x3c cm_ExUpdateStraftatState" as s29
    state "0x3d cmdt_EMPLOY_WORKER" as s30
    state "0x3e cm_ExSwapEntityModel" as s31
    state "0x3f cm_ExSetMarktSlot" as s32
    [*] --> s0
    s0 --> s1: exec-client [cmd == 0x20]
    s0 --> s1: exec-server [cmd == 0x20]
    s1 --> s0: return
    s0 --> s2: exec-client [cmd == 0x21]
    s0 --> s2: exec-server [cmd == 0x21]
    s2 --> s0: return
    s0 --> s3: exec-client [cmd == 0x22]
    s0 --> s3: exec-server [cmd == 0x22]
    s3 --> s0: return
    s0 --> s4: exec-client [cmd == 0x23]
    s0 --> s4: exec-server [cmd == 0x23]
    s4 --> s0: return
    s0 --> s5: exec-client [cmd == 0x24]
    s0 --> s5: exec-server [cmd == 0x24]
    s5 --> s0: return
    s0 --> s6: exec-client [cmd == 0x25]
    s0 --> s6: exec-server [cmd == 0x25]
    s6 --> s0: return
    s0 --> s7: exec-client [cmd == 0x26]
    s0 --> s7: exec-server [cmd == 0x26]
    s7 --> s0: return
    s0 --> s8: exec-client [cmd == 0x27]
    s0 --> s8: exec-server [cmd == 0x27]
    s8 --> s0: return
    s0 --> s9: exec-client [cmd == 0x28]
    s0 --> s9: exec-server [cmd == 0x28]
    s9 --> s0: return
    s0 --> s10: exec-client [cmd == 0x29]
    s0 --> s10: exec-server [cmd == 0x29]
    s10 --> s0: return
    s0 --> s11: exec-client [cmd == 0x2a]
    s0 --> s11: exec-server [cmd == 0x2a]
    s11 --> s0: return
    s0 --> s12: exec-client [cmd == 0x2b]
    s0 --> s12: exec-server [cmd == 0x2b]
    s12 --> s0: return
    s0 --> s13: exec-client [cmd == 0x2c]
    s0 --> s13: exec-server [cmd == 0x2c]
    s13 --> s0: return
    s0 --> s14: exec-client [cmd == 0x2d]
    s0 --> s14: exec-server [cmd == 0x2d]
    s14 --> s0: return
    s0 --> s15: exec-client [cmd == 0x2e]
    s0 --> s15: exec-server [cmd == 0x2e]
    s15 --> s0: return
    s0 --> s16: exec-client [cmd == 0x2f]
    s0 --> s16: exec-server [cmd == 0x2f]
    s16 --> s0: return
    s0 --> s17: exec-client [cmd == 0x30]
    s0 --> s17: exec-server [cmd == 0x30]
    s17 --> s0: return
    s0 --> s18: exec-client [cmd == 0x31]
    s0 --> s18: exec-server [cmd == 0x31]
    s18 --> s0: return
    s0 --> s19: exec-client [cmd == 0x32]
    s0 --> s19: exec-server [cmd == 0x32]
    s19 --> s0: return
    s0 --> s20: exec-client [cmd == 0x33]
    s0 --> s20: exec-server [cmd == 0x33]
    s20 --> s0: return
    s0 --> s21: exec-client [cmd == 0x34]
    s0 --> s21: exec-server [cmd == 0x34]
    s21 --> s0: return
    s0 --> s22: exec-client [cmd == 0x35]
    s0 --> s22: exec-server [cmd == 0x35]
    s22 --> s0: return
    s0 --> s23: exec-client [cmd == 0x36]
    s0 --> s23: exec-server [cmd == 0x36]
    s23 --> s0: return
    s0 --> s24: exec-client [cmd == 0x37]
    s0 --> s24: exec-server [cmd == 0x37]
    s24 --> s0: return
    s0 --> s25: exec-client [cmd == 0x38]
    s0 --> s25: exec-server [cmd == 0x38]
    s25 --> s0: return
    s0 --> s26: exec-client [cmd == 0x39]
    s0 --> s26: exec-server [cmd == 0x39]
    s26 --> s0: return
    s0 --> s27: exec-client [cmd == 0x3a]
    s0 --> s27: exec-server [cmd == 0x3a]
    s27 --> s0: return
    s0 --> s28: exec-client [cmd == 0x3b]
    s0 --> s28: exec-server [cmd == 0x3b]
    s28 --> s0: return
    s0 --> s29: exec-client [cmd == 0x3c]
    s0 --> s29: exec-server [cmd == 0x3c]
    s29 --> s0: return
    s0 --> s30: exec-client [cmd == 0x3d]
    s0 --> s30: exec-server [cmd == 0x3d]
    s30 --> s0: return
    s0 --> s31: exec-client [cmd == 0x3e]
    s0 --> s31: exec-server [cmd == 0x3e]
    s31 --> s0: return
    s0 --> s32: exec-client [cmd == 0x3f]
    s0 --> s32: exec-server [cmd == 0x3f]
    s32 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No packet is being dispatched. The queue walker is between packets. |  |
| 0x20 cmdt_SYS_MESSAGE | `0x20` | normal | System message with a sub type: weather and random seeds, game clock, game speed, mission start and end, scene rebuild. Client handler: cm_ExSysMessage. Server handler: cm_ExSysMessage. |  |
| 0x21 cmdt_KILL_SPIELER | `0x21` | normal | Removes a person from the game (death or departure). Client handler: cm_ExRemoveSpieler. Server handler: cm_ExKillSpieler. |  |
| 0x22 cmdt_ADD_STRAFTAT | `0x22` | normal | Records a Straftat (crime) so it can later be brought to court. Client handler: cm_ExAddStraftat. Server handler: cm_ExAddStraftat. |  |
| 0x23 cm_ExRemoveStraftat | `0x23` | normal | Releases one reference to a crime record: gs_RemoveStraftat lowers its count and deletes the record, its crime grid entry and its evidence links only when the count reaches 0 (or the command forces it) and the record is in state 1. Client handler: cm_ExRemoveStraftat. Server handler: cm_ChainNoop. |  |
| 0x24 cm_ExLinkEvidence | `0x24` | normal | Stores an (owner, key) pair in a free slot of the 0x800 entry evidence link table, which ties a person who holds evidence to a crime record. Client handler: cm_ExLinkEvidence. Server handler: cm_ChainNoop. |  |
| 0x25 cm_ExClearEvidenceLink | `0x25` | normal | Removes the matching (owner, key) pair from the evidence link table. Client handler: cm_ExClearEvidenceLink. Server handler: cm_ChainNoop. |  |
| 0x26 cm_ExSendCutInfo | `0x26` | normal | Delivers one participant's cutscene status (valid, ready and time fields) and stores it in that participant's slot when the cutscene is the active one. Client handler: cm_ExSendCutInfo. Server handler: cm_ChainNoop. |  |
| 0x27 cmdt_ALLOC_CUTSCENE | `0x27` | normal | Creates a cutscene record. Cutscenes are the staged scenes such as trials, elections and weddings. The server numbers it and stamps the start time. Client handler: cm_ExAllocCutscene. Server handler: cm_ExAllocCutscene. |  |
| 0x28 cm_ExCreateCutsceneEntry | `0x28` | normal | Creates a cutscene record in the cutscene queue from the payload, like 0x27 but without taking the server's cutscene id and timestamp. A full queue is reported as "Cutscene-Queue is full!". Client handler: cm_ExCreateCutsceneEntry. Server handler: cm_ChainNoop. |  |
| 0x29 cm_ExAddCutsceneParticipant | `0x29` | normal | Adds a character as participant of a cutscene. Client handler: cm_ExAddCutsceneParticipant. Server handler: cm_ChainNoop. |  |
| 0x2a cm_ExRemoveCutsceneParticipant | `0x2a` | normal | Removes a participant from a cutscene. Client handler: cm_ExRemoveCutsceneParticipant. Server handler: cm_ChainNoop. |  |
| 0x2b cmdt_REMOVE_LINKED_OBJECT | `0x2b` | normal | Removes an object that is linked to another record. Client handler: cm_ExRemoveLinkedObject. Server handler: cm_ExRemoveLinkedObject. |  |
| 0x2c plt_ExecutePlantSlotCommand | `0x2c` | normal | Plants, removes or changes a plant in a field or garden slot. The server checks that the zone is free and numbers the new entry. Client handler: plt_ExecutePlantSlotCommand. Server handler: cm_ChainRecordLookup. |  |
| 0x2d cmdt_ALLOC_THEMA_PREDIGT | `0x2d` | normal | Creates the ThemaPredigt object, the sermon topic a priest character preaches about. Client handler: cm_ExAllocThemaPredigt. Server handler: cm_ExAllocThemaPredigt. |  |
| 0x2e cm_ExWalkToDummyAction | `0x2e` | normal | Queues the walk action 0x2d (ch_WalkOnPath, animation "bewegung/gehen") for the character named sp_<id>, with three parameters from the packet. Client handler: cm_ExWalkToDummyAction. Server handler: cm_ChainNoop. |  |
| 0x2f cm_ExChrWalkToDummy | `0x2f` | normal | Makes a character stand up and walk to a named dummy marker in the scene of an Objekt or Gebaeude, or, without a dummy name, enter that scene with action 0x39. Client handler: cm_ExChrWalkToDummy. Server handler: cm_ChainNoop. |  |
| 0x30 cm_ExChrGotoSceneObject | `0x30` | normal | Makes a character walk to an object or to the entrance of a building in its scene. Client handler: cm_ExChrGotoSceneObject. Server handler: cm_ChainNoop. |  |
| 0x31 cm_ExCancelCharacterActions | `0x31` | normal | Cancels every queued action of a character (ch_CancelActionQueue). Client handler: cm_ExCancelCharacterActions. Server handler: cm_ChainNoop. |  |
| 0x32 cm_SetCharacterPosition | `0x32` | normal | Puts a character at a given place in the 3D scene at once. The character is found by its id as scene name and moved with ch_SetPosition. Client handler: cm_SetCharacterPosition. Server handler: cm_ChainNoop. |  |
| 0x33 cm_ExCreateAction0x38 | `0x33` | normal | Makes a character, found by name, fade in or out: it creates the character action 0x38 with ch_CreateAction (characters/ch-fade-action), not a Handlung of kind 0x38. Client handler: cm_ExCreateAction0x38. Server handler: cm_ChainNoop. |  |
| 0x34 cm_ExSpawnBuildingCharacter | `0x34` | normal | Creates the 3D character of a person in a building (init_SpawnBuildingCharacter); a person that already has a character is refused. Client handler: cm_ExSpawnBuildingCharacter. Server handler: cm_ChainNoop. |  |
| 0x35 cm_ExChrGotoBuilding | `0x35` | normal | Sends a character to a building. (Meaning taken from the handler name; the native body was read only for its result: status 1 with kind 7 and the character, 0x004cb434.) Client handler: cm_ExChrGotoBuilding. Server handler: cm_ChainNoop. |  |
| 0x36 cm_ExUseGate | `0x36` | normal | Makes a character walk through a gate of a building into the scene behind it (ch_UseGate). Client handler: cm_ExUseGate. Server handler: cm_ChainNoop. |  |
| 0x37 cm_ExPlayCharacterAnimation | `0x37` | normal | Queues an animation, named in the packet, on a character (ch_QueuePlayAnimation). Client handler: cm_ExPlayCharacterAnimation. Server handler: cm_ChainNoop. |  |
| 0x38 cmdt_SET_GEB_BESITZER | `0x38` | normal | Sets the Besitzer (owner) of a building, as when a building is bought, inherited or seized. Client handler: cm_ExSetGebBesitzer. Server handler: cm_ExSetGebBesitzer. Group check: cm_ChkSetGebBesitzer (client), cm_ChkSetGebBesitzer (server). |  |
| 0x39 cmdt_SET_WOHNSITZ | `0x39` | normal | Sets a character's Wohnsitz (residence). Client handler: cm_ExAssignResidence. Server handler: cm_ExSetWohnsitz. |  |
| 0x3a cmdt_SET_GEB_UPGRADE | `0x3a` | normal | Upgrades a building by one level. Client handler: cm_ExGebUpgrade. Server handler: cm_ExSetGebUpgrade. |  |
| 0x3b cmdt_DESTROY_BUILDING | `0x3b` | normal | Destroys a building. Client handler: cm_ExDestroyBuilding. Server handler: cm_ExDestroyBuilding. |  |
| 0x3c cm_ExUpdateStraftatState | `0x3c` | normal | Marks crime records as claimed by a court trial, or releases them when the trial ends. Client handler: cm_ExUpdateStraftatState. Server handler: cm_ChainNoop. |  |
| 0x3d cmdt_EMPLOY_WORKER | `0x3d` | normal | Employs a worker in a building. Client handler: cm_ClientExEmployWorker. Server handler: cm_ExEmployWorker. |  |
| 0x3e cm_ExSwapEntityModel | `0x3e` | normal | Replaces the 3D model of a person's character with the model named in the packet, keeping position and rotation. Objects without a character are refused. Client handler: cm_ExSwapEntityModel. Server handler: cm_ChainNoop. |  |
| 0x3f cm_ExSetMarktSlot | `0x3f` | normal | Replaces the record of one ware on the Markt (market) of a town, so that every client has the same market data for it. The slot is found by town index and item id with gm_FindSlotById, then 0x80 bytes are copied. Client handler: cm_ExSetMarktSlot. Server handler: cm_ChainNoop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec-client | `cmd == 0x20` | 0x20 cmdt_SYS_MESSAGE | A client runs this command when it comes back from the server, or at once when playing offline. System message with a sub type: weather and random seeds, game clock, game speed, mission start and end, scene rebuild. |  | `cm_ExSysMessage` | `0x0068aa60` |
| 1 | Idle | exec-server | `cmd == 0x20` | 0x20 cmdt_SYS_MESSAGE | The server first applies the command to its own copy of the world (cm_ExSysMessage), filling in ids or random seeds where clients must agree, and relays it only if that worked. System message with a sub type: weather and random seeds, game clock, game speed, mission start and end, scene rebuild. |  | `cm_ExSysMessage` | `SERVER.cm_CommandDispatchTable:34` |
| 2 | 0x20 cmdt_SYS_MESSAGE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 3 | Idle | exec-client | `cmd == 0x21` | 0x21 cmdt_KILL_SPIELER | A client runs this command when it comes back from the server, or at once when playing offline. Removes a person from the game (death or departure). |  | `cm_ExRemoveSpieler` | `0x0068aa64` |
| 4 | Idle | exec-server | `cmd == 0x21` | 0x21 cmdt_KILL_SPIELER | The server kills the person in its own copy of the world (cm_ExKillSpieler). It returns success even when the id is unknown (it only logs "Could not find SpielerID!"), so the packet is always relayed. Removes a person from the game (death or departure). |  | `cm_ExKillSpieler` | `SERVER.cm_CommandDispatchTable:35` |
| 5 | 0x21 cmdt_KILL_SPIELER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 6 | Idle | exec-client | `cmd == 0x22` | 0x22 cmdt_ADD_STRAFTAT | A client runs this command when it comes back from the server, or at once when playing offline. Records a Straftat (crime) so it can later be brought to court. |  | `cm_ExAddStraftat` | `0x0068aa68` |
| 7 | Idle | exec-server | `cmd == 0x22` | 0x22 cmdt_ADD_STRAFTAT | The server first applies the command to its own copy of the world (cm_ExAddStraftat), filling in ids or random seeds where clients must agree, and relays it only if that worked. Records a Straftat (crime) so it can later be brought to court. |  | `cm_ExAddStraftat` | `SERVER.cm_CommandDispatchTable:36` |
| 8 | 0x22 cmdt_ADD_STRAFTAT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 9 | Idle | exec-client | `cmd == 0x23` | 0x23 cm_ExRemoveStraftat | A client runs this command when it comes back from the server, or at once when playing offline. The crime record loses one reference. It is deleted when no reference is left or the command forces it; otherwise the handler returns 1, 2 or 3 without marking the request done. |  | `cm_ExRemoveStraftat` | `0x0068aa6c` |
| 10 | Idle | exec-server | `cmd == 0x23` | 0x23 cm_ExRemoveStraftat | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:37` |
| 11 | 0x23 cm_ExRemoveStraftat | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 12 | Idle | exec-client | `cmd == 0x24` | 0x24 cm_ExLinkEvidence | A client runs this command when it comes back from the server, or at once when playing offline. The evidence link is stored when gs_AllocEvidenceSlot finds a slot; the request is marked done either way. |  | `cm_ExLinkEvidence` | `0x0068aa70` |
| 13 | Idle | exec-server | `cmd == 0x24` | 0x24 cm_ExLinkEvidence | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:38` |
| 14 | 0x24 cm_ExLinkEvidence | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 15 | Idle | exec-client | `cmd == 0x25` | 0x25 cm_ExClearEvidenceLink | A client runs this command when it comes back from the server, or at once when playing offline. The first matching evidence link is cleared. If none matches, the request ends refused. |  | `cm_ExClearEvidenceLink` | `0x0068aa74` |
| 16 | Idle | exec-server | `cmd == 0x25` | 0x25 cm_ExClearEvidenceLink | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:39` |
| 17 | 0x25 cm_ExClearEvidenceLink | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 18 | Idle | exec-client | `cmd == 0x26` | 0x26 cm_ExSendCutInfo | A client runs this command when it comes back from the server, or at once when playing offline. The status block of the named participant is copied into its slot of the active cutscene. A participant that is not among the 16 slots makes the request fail. |  | `cm_ExSendCutInfo` | `0x0068aa78` |
| 19 | Idle | exec-server | `cmd == 0x26` | 0x26 cm_ExSendCutInfo | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:40` |
| 20 | 0x26 cm_ExSendCutInfo | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 21 | Idle | exec-client | `cmd == 0x27` | 0x27 cmdt_ALLOC_CUTSCENE | A client runs this command when it comes back from the server, or at once when playing offline. Creates a cutscene record. Cutscenes are the staged scenes such as trials, elections and weddings. The server numbers it and stamps the start time. |  | `cm_ExAllocCutscene` | `0x0068aa7c` |
| 22 | Idle | exec-server | `cmd == 0x27` | 0x27 cmdt_ALLOC_CUTSCENE | The server first applies the command to its own copy of the world (cm_ExAllocCutscene), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates a cutscene record. Cutscenes are the staged scenes such as trials, elections and weddings. The server numbers it and stamps the start time. |  | `cm_ExAllocCutscene` | `SERVER.cm_CommandDispatchTable:41` |
| 23 | 0x27 cmdt_ALLOC_CUTSCENE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 24 | Idle | exec-client | `cmd == 0x28` | 0x28 cm_ExCreateCutsceneEntry | A client runs this command when it comes back from the server, or at once when playing offline. A cutscene record is created locally from the payload. If the queue is full the client reports it and the request fails. |  | `cm_ExCreateCutsceneEntry` | `0x0068aa80` |
| 25 | Idle | exec-server | `cmd == 0x28` | 0x28 cm_ExCreateCutsceneEntry | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:42` |
| 26 | 0x28 cm_ExCreateCutsceneEntry | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 27 | Idle | exec-client | `cmd == 0x29` | 0x29 cm_ExAddCutsceneParticipant | A client runs this command when it comes back from the server, or at once when playing offline. The character joins the cutscene; an unknown cutscene or a failed cut_AddParticipant refuses the request. |  | `cm_ExAddCutsceneParticipant` | `0x0068aa84` |
| 28 | Idle | exec-server | `cmd == 0x29` | 0x29 cm_ExAddCutsceneParticipant | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:43` |
| 29 | 0x29 cm_ExAddCutsceneParticipant | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 30 | Idle | exec-client | `cmd == 0x2a` | 0x2a cm_ExRemoveCutsceneParticipant | A client runs this command when it comes back from the server, or at once when playing offline. The character leaves the cutscene; an unknown cutscene or a failed cut_RemoveParticipant refuses the request. |  | `cm_ExRemoveCutsceneParticipant` | `0x0068aa88` |
| 31 | Idle | exec-server | `cmd == 0x2a` | 0x2a cm_ExRemoveCutsceneParticipant | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:44` |
| 32 | 0x2a cm_ExRemoveCutsceneParticipant | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 33 | Idle | exec-client | `cmd == 0x2b` | 0x2b cmdt_REMOVE_LINKED_OBJECT | A client runs this command when it comes back from the server, or at once when playing offline. Removes an object that is linked to another record. |  | `cm_ExRemoveLinkedObject` | `0x0068aa8c` |
| 34 | Idle | exec-server | `cmd == 0x2b` | 0x2b cmdt_REMOVE_LINKED_OBJECT | The server first applies the command to its own copy of the world (cm_ExRemoveLinkedObject), filling in ids or random seeds where clients must agree, and relays it only if that worked. Removes an object that is linked to another record. |  | `cm_ExRemoveLinkedObject` | `SERVER.cm_CommandDispatchTable:45` |
| 35 | 0x2b cmdt_REMOVE_LINKED_OBJECT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 36 | Idle | exec-client | `cmd == 0x2c` | 0x2c plt_ExecutePlantSlotCommand | A client runs this command when it comes back from the server, or at once when playing offline. Plants, removes or changes a plant in a field or garden slot. The server checks that the zone is free and numbers the new entry. |  | `plt_ExecutePlantSlotCommand` | `0x0068aa90` |
| 37 | Idle | exec-server | `cmd == 0x2c` | 0x2c plt_ExecutePlantSlotCommand | The server first applies the command to its own copy of the world (cm_ChainRecordLookup), filling in ids or random seeds where clients must agree, and relays it only if that worked. Plants, removes or changes a plant in a field or garden slot. The server checks that the zone is free and numbers the new entry. |  | `cm_ChainRecordLookup` | `SERVER.cm_CommandDispatchTable:46` |
| 38 | 0x2c plt_ExecutePlantSlotCommand | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 39 | Idle | exec-client | `cmd == 0x2d` | 0x2d cmdt_ALLOC_THEMA_PREDIGT | A client runs this command when it comes back from the server, or at once when playing offline. Creates the ThemaPredigt object, the sermon topic a priest character preaches about. |  | `cm_ExAllocThemaPredigt` | `0x0068aa94` |
| 40 | Idle | exec-server | `cmd == 0x2d` | 0x2d cmdt_ALLOC_THEMA_PREDIGT | The server first applies the command to its own copy of the world (cm_ExAllocThemaPredigt), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates the ThemaPredigt object, the sermon topic a priest character preaches about. |  | `cm_ExAllocThemaPredigt` | `SERVER.cm_CommandDispatchTable:47` |
| 41 | 0x2d cmdt_ALLOC_THEMA_PREDIGT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 42 | Idle | exec-client | `cmd == 0x2e` | 0x2e cm_ExWalkToDummyAction | A client runs this command when it comes back from the server, or at once when playing offline. The character gets the walk action. A character that is not found is ignored and the handler still returns 0. |  | `cm_ExWalkToDummyAction` | `0x0068aa98` |
| 43 | Idle | exec-server | `cmd == 0x2e` | 0x2e cm_ExWalkToDummyAction | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:48` |
| 44 | 0x2e cm_ExWalkToDummyAction | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 45 | Idle | exec-client | `cmd == 0x2f` | 0x2f cm_ExChrWalkToDummy | A client runs this command when it comes back from the server, or at once when playing offline. The character stands up and walks. A missing character, scene, busy scene or dummy refuses the request with return codes 1 to 4. |  | `cm_ExChrWalkToDummy` | `0x0068aa9c` |
| 46 | Idle | exec-server | `cmd == 0x2f` | 0x2f cm_ExChrWalkToDummy | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:49` |
| 47 | 0x2f cm_ExChrWalkToDummy | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 48 | Idle | exec-client | `cmd == 0x30` | 0x30 cm_ExChrGotoSceneObject | A client runs this command when it comes back from the server, or at once when playing offline. The character starts walking; a missing character, building or object returns 1, 2 or 3. |  | `cm_ExChrGotoSceneObject` | `0x0068aaa0` |
| 49 | Idle | exec-server | `cmd == 0x30` | 0x30 cm_ExChrGotoSceneObject | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:50` |
| 50 | 0x30 cm_ExChrGotoSceneObject | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 51 | Idle | exec-client | `cmd == 0x31` | 0x31 cm_ExCancelCharacterActions | A client runs this command when it comes back from the server, or at once when playing offline. The character's action queue is cancelled; a missing character returns 2. |  | `cm_ExCancelCharacterActions` | `0x0068aaa4` |
| 52 | Idle | exec-server | `cmd == 0x31` | 0x31 cm_ExCancelCharacterActions | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:51` |
| 53 | 0x31 cm_ExCancelCharacterActions | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 54 | Idle | exec-client | `cmd == 0x32` | 0x32 cm_SetCharacterPosition | A client runs this command when it comes back from the server, or at once when playing offline. The character named sp_<id> is moved to the position in the packet with ch_SetPosition; a missing character returns 1. |  | `cm_SetCharacterPosition` | `0x0068aaa8` |
| 55 | Idle | exec-server | `cmd == 0x32` | 0x32 cm_SetCharacterPosition | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:52` |
| 56 | 0x32 cm_SetCharacterPosition | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 57 | Idle | exec-client | `cmd == 0x33` | 0x33 cm_ExCreateAction0x38 | A client runs this command when it comes back from the server, or at once when playing offline. Makes a character, found by name, fade in or out: it creates the character action 0x38 with ch_CreateAction (characters/ch-fade-action), not a Handlung of kind 0x38. |  | `cm_ExCreateAction0x38` | `0x0068aaac` |
| 58 | Idle | exec-server | `cmd == 0x33` | 0x33 cm_ExCreateAction0x38 | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:53` |
| 59 | 0x33 cm_ExCreateAction0x38 | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 60 | Idle | exec-client | `cmd == 0x34` | 0x34 cm_ExSpawnBuildingCharacter | A client runs this command when it comes back from the server, or at once when playing offline. The character appears in the building; on failure the request ends refused. |  | `cm_ExSpawnBuildingCharacter` | `0x0068aab0` |
| 61 | Idle | exec-server | `cmd == 0x34` | 0x34 cm_ExSpawnBuildingCharacter | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:54` |
| 62 | 0x34 cm_ExSpawnBuildingCharacter | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 63 | Idle | exec-client | `cmd == 0x35` | 0x35 cm_ExChrGotoBuilding | A client runs this command when it comes back from the server, or at once when playing offline. Sends a character to a building. (Meaning taken from the handler name; the native body was not read in full.) |  | `cm_ExChrGotoBuilding` | `0x0068aab4` |
| 64 | Idle | exec-server | `cmd == 0x35` | 0x35 cm_ExChrGotoBuilding | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:55` |
| 65 | 0x35 cm_ExChrGotoBuilding | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 66 | Idle | exec-client | `cmd == 0x36` | 0x36 cm_ExUseGate | A client runs this command when it comes back from the server, or at once when playing offline. The character uses the gate. The building looked up by id is not checked for null. |  | `cm_ExUseGate` | `0x0068aab8` |
| 67 | Idle | exec-server | `cmd == 0x36` | 0x36 cm_ExUseGate | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:56` |
| 68 | 0x36 cm_ExUseGate | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 69 | Idle | exec-client | `cmd == 0x37` | 0x37 cm_ExPlayCharacterAnimation | A client runs this command when it comes back from the server, or at once when playing offline. The character plays the animation; a missing character returns 2. |  | `cm_ExPlayCharacterAnimation` | `0x0068aabc` |
| 70 | Idle | exec-server | `cmd == 0x37` | 0x37 cm_ExPlayCharacterAnimation | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:57` |
| 71 | 0x37 cm_ExPlayCharacterAnimation | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 72 | Idle | exec-client | `cmd == 0x38` | 0x38 cmdt_SET_GEB_BESITZER | A client runs this command when it comes back from the server, or at once when playing offline. Sets the Besitzer (owner) of a building, as when a building is bought, inherited or seized. |  | `cm_ExSetGebBesitzer` | `0x0068aac0` |
| 73 | Idle | exec-server | `cmd == 0x38` | 0x38 cmdt_SET_GEB_BESITZER | The server first applies the command to its own copy of the world (cm_ExSetGebBesitzer), filling in ids or random seeds where clients must agree, and relays it only if that worked. Sets the Besitzer (owner) of a building, as when a building is bought, inherited or seized. |  | `cm_ExSetGebBesitzer` | `SERVER.cm_CommandDispatchTable:58` |
| 74 | 0x38 cmdt_SET_GEB_BESITZER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 75 | Idle | exec-client | `cmd == 0x39` | 0x39 cmdt_SET_WOHNSITZ | A client runs this command when it comes back from the server, or at once when playing offline. Sets a character's Wohnsitz (residence). |  | `cm_ExAssignResidence` | `0x0068aac4` |
| 76 | Idle | exec-server | `cmd == 0x39` | 0x39 cmdt_SET_WOHNSITZ | The server first applies the command to its own copy of the world (cm_ExSetWohnsitz), filling in ids or random seeds where clients must agree, and relays it only if that worked. Sets a character's Wohnsitz (residence). |  | `cm_ExSetWohnsitz` | `SERVER.cm_CommandDispatchTable:59` |
| 77 | 0x39 cmdt_SET_WOHNSITZ | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 78 | Idle | exec-client | `cmd == 0x3a` | 0x3a cmdt_SET_GEB_UPGRADE | A client runs this command when it comes back from the server, or at once when playing offline. Upgrades a building by one level. |  | `cm_ExGebUpgrade` | `0x0068aac8` |
| 79 | Idle | exec-server | `cmd == 0x3a` | 0x3a cmdt_SET_GEB_UPGRADE | The server first applies the command to its own copy of the world (cm_ExSetGebUpgrade), filling in ids or random seeds where clients must agree, and relays it only if that worked. Upgrades a building by one level. |  | `cm_ExSetGebUpgrade` | `SERVER.cm_CommandDispatchTable:60` |
| 80 | 0x3a cmdt_SET_GEB_UPGRADE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 81 | Idle | exec-client | `cmd == 0x3b` | 0x3b cmdt_DESTROY_BUILDING | A client runs this command when it comes back from the server, or at once when playing offline. Destroys a building. |  | `cm_ExDestroyBuilding` | `0x0068aacc` |
| 82 | Idle | exec-server | `cmd == 0x3b` | 0x3b cmdt_DESTROY_BUILDING | The server first applies the command to its own copy of the world (cm_ExDestroyBuilding), filling in ids or random seeds where clients must agree, and relays it only if that worked. Destroys a building. |  | `cm_ExDestroyBuilding` | `SERVER.cm_CommandDispatchTable:61` |
| 83 | 0x3b cmdt_DESTROY_BUILDING | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 84 | Idle | exec-client | `cmd == 0x3c` | 0x3c cm_ExUpdateStraftatState | A client runs this command when it comes back from the server, or at once when playing offline. Marks crime records as claimed by a court trial, or releases them when the trial ends. |  | `cm_ExUpdateStraftatState` | `0x0068aad0` |
| 85 | Idle | exec-server | `cmd == 0x3c` | 0x3c cm_ExUpdateStraftatState | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:62` |
| 86 | 0x3c cm_ExUpdateStraftatState | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 87 | Idle | exec-client | `cmd == 0x3d` | 0x3d cmdt_EMPLOY_WORKER | A client runs this command when it comes back from the server, or at once when playing offline. Employs a worker in a building. |  | `cm_ClientExEmployWorker` | `0x0068aad4` |
| 88 | Idle | exec-server | `cmd == 0x3d` | 0x3d cmdt_EMPLOY_WORKER | The server first applies the command to its own copy of the world (cm_ExEmployWorker), filling in ids or random seeds where clients must agree, and relays it only if that worked. Employs a worker in a building. |  | `cm_ExEmployWorker` | `SERVER.cm_CommandDispatchTable:63` |
| 89 | 0x3d cmdt_EMPLOY_WORKER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 90 | Idle | exec-client | `cmd == 0x3e` | 0x3e cm_ExSwapEntityModel | A client runs this command when it comes back from the server, or at once when playing offline. The new model is created and the old one destroyed. A person without a character, or a model that fails to load, refuses the request. |  | `cm_ExSwapEntityModel` | `0x0068aad8` |
| 91 | Idle | exec-server | `cmd == 0x3e` | 0x3e cm_ExSwapEntityModel | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:64` |
| 92 | 0x3e cm_ExSwapEntityModel | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 93 | Idle | exec-client | `cmd == 0x3f` | 0x3f cm_ExSetMarktSlot | A client runs this command when it comes back from the server, or at once when playing offline. The market record of the ware is found by town index and item id and overwritten with the 0x80 bytes of the packet; an unknown slot refuses the request. |  | `cm_ExSetMarktSlot` | `0x0068aadc` |
| 94 | Idle | exec-server | `cmd == 0x3f` | 0x3f cm_ExSetMarktSlot | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:65` |
| 95 | 0x3f cm_ExSetMarktSlot | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec-client` | client dispatch (cm_ExecCommand) | A client's queue walker (cm_ExecCommand) runs the command after the server relayed it, or at once in single player. |
| `exec-server` | server dispatch (cm_ProcessCommandQueue) | The server's queue walker (cm_ProcessCommandQueue) runs the command when a player sent it. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 32 | 32..63 | Packet byte 0, the command id. |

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
- Oddity: cm_SetCharacterPosition returns 0 (success) after it moved the character, but writes 2, the failure mark, as the command status. A caller that polls the status would see a failed command although the character was moved. Handlers 0x2e, 0x30, 0x31, 0x33, 0x34, 0x36, 0x37 and 0x3e do the same.
- Client cm_ExAllocCutscene reads byte 8 of the new record even when cut_AllocCutscene returned 0 (cm_ExAllocCutscene:33), and raises cut_NextCutsceneId on failure too.

# Command ids 0x40 to 0x5f

Generated from [`data/commands/cm-command-dispatch-40-5f.json`](../../data/commands/cm-command-dispatch-40-5f.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Handler routing for command ids 0x40 to 0x5f: market, office, election, cutscene and character commands. Each id has one client handler and one server handler.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-dispatch-40-5f)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 33 | 96 | `*(unsigned char*) node` |

Reviewed: a second reader compared every transition with the code.

![Command ids 0x40 to 0x5f](../../svg/commands/cm-command-dispatch-40-5f.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0x40 cm_ExMarktSlotDelta" as s1
    state "0x41 cm_ExUpdateCityEconomy" as s2
    state "0x42 cm_ExUpdateBuildingSmoke" as s3
    state "0x43 cm_ExUpdateResidenceDecor" as s4
    state "0x44 cmdt_ASSIGN_OFFICE" as s5
    state "0x45 cmdt_EXECUTE_OFFICE" as s6
    state "0x46 cmdt_SET_LAW" as s7
    state "0x47 cm_ExChangePlayerHe" as s8
    state "0x48 cmdt_SET_ENTITY_LEVEL" as s9
    state "0x49 cmdt_ALLOC_CHARACTER" as s10
    state "0x4a cmdt_KILL_TRANSPORTER" as s11
    state "0x4b cm_ExBroadcastChatMessage" as s12
    state "0x4c cmdt_CREATE_GEB" as s13
    state "0x4d cm_ExStopEntityScript" as s14
    state "0x4e cm_ExCreateCutsceneCharAction" as s15
    state "0x4f cm_ExUpdateCharacterSubRecord" as s16
    state "0x50 cm_ExUpdateCutsceneEntitySlot" as s17
    state "0x51 cm_ExSendCutCommand51" as s18
    state "0x52 cm_ExReduceLifespan" as s19
    state "0x53 cmdt_ELECTION_OR_TRADE" as s20
    state "0x54 cmdt_JOIN_LEAVE_ELECTION" as s21
    state "0x55 cm_ExDispatchCutsceneAction" as s22
    state "0x56 cmdt_COND_WRITE2" as s23
    state "0x57 cm_ExDestroyEntityCharacter" as s24
    state "0x58 cut_RemoveCutsceneCommand" as s25
    state "0x59 cmdt_CUTSCENE_READY" as s26
    state "0x5a cmdt_MODIFY_HEALTH" as s27
    state "0x5b cmdt_MODIFY_STAMINA" as s28
    state "0x5c cmdt_SIM_COMMAND" as s29
    state "0x5d cmdt_MODIFY_STAT" as s30
    state "0x5e cmdt_ALLOC_WAR_EVENT" as s31
    state "0x5f lb_DispatchLobbyCommand" as s32
    [*] --> s0
    s0 --> s1: exec-client [cmd == 0x40]
    s0 --> s1: exec-server [cmd == 0x40]
    s1 --> s0: return
    s0 --> s2: exec-client [cmd == 0x41]
    s0 --> s2: exec-server [cmd == 0x41]
    s2 --> s0: return
    s0 --> s3: exec-client [cmd == 0x42]
    s0 --> s3: exec-server [cmd == 0x42]
    s3 --> s0: return
    s0 --> s4: exec-client [cmd == 0x43]
    s0 --> s4: exec-server [cmd == 0x43]
    s4 --> s0: return
    s0 --> s5: exec-client [cmd == 0x44]
    s0 --> s5: exec-server [cmd == 0x44]
    s5 --> s0: return
    s0 --> s6: exec-client [cmd == 0x45]
    s0 --> s6: exec-server [cmd == 0x45]
    s6 --> s0: return
    s0 --> s7: exec-client [cmd == 0x46]
    s0 --> s7: exec-server [cmd == 0x46]
    s7 --> s0: return
    s0 --> s8: exec-client [cmd == 0x47]
    s0 --> s8: exec-server [cmd == 0x47]
    s8 --> s0: return
    s0 --> s9: exec-client [cmd == 0x48]
    s0 --> s9: exec-server [cmd == 0x48]
    s9 --> s0: return
    s0 --> s10: exec-client [cmd == 0x49]
    s0 --> s10: exec-server [cmd == 0x49]
    s10 --> s0: return
    s0 --> s11: exec-client [cmd == 0x4a]
    s0 --> s11: exec-server [cmd == 0x4a]
    s11 --> s0: return
    s0 --> s12: exec-client [cmd == 0x4b]
    s0 --> s12: exec-server [cmd == 0x4b]
    s12 --> s0: return
    s0 --> s13: exec-client [cmd == 0x4c]
    s0 --> s13: exec-server [cmd == 0x4c]
    s13 --> s0: return
    s0 --> s14: exec-client [cmd == 0x4d]
    s0 --> s14: exec-server [cmd == 0x4d]
    s14 --> s0: return
    s0 --> s15: exec-client [cmd == 0x4e]
    s0 --> s15: exec-server [cmd == 0x4e]
    s15 --> s0: return
    s0 --> s16: exec-client [cmd == 0x4f]
    s0 --> s16: exec-server [cmd == 0x4f]
    s16 --> s0: return
    s0 --> s17: exec-client [cmd == 0x50]
    s0 --> s17: exec-server [cmd == 0x50]
    s17 --> s0: return
    s0 --> s18: exec-client [cmd == 0x51]
    s0 --> s18: exec-server [cmd == 0x51]
    s18 --> s0: return
    s0 --> s19: exec-client [cmd == 0x52]
    s0 --> s19: exec-server [cmd == 0x52]
    s19 --> s0: return
    s0 --> s20: exec-client [cmd == 0x53]
    s0 --> s20: exec-server [cmd == 0x53]
    s20 --> s0: return
    s0 --> s21: exec-client [cmd == 0x54]
    s0 --> s21: exec-server [cmd == 0x54]
    s21 --> s0: return
    s0 --> s22: exec-client [cmd == 0x55]
    s0 --> s22: exec-server [cmd == 0x55]
    s22 --> s0: return
    s0 --> s23: exec-client [cmd == 0x56]
    s0 --> s23: exec-server [cmd == 0x56]
    s23 --> s0: return
    s0 --> s24: exec-client [cmd == 0x57]
    s0 --> s24: exec-server [cmd == 0x57]
    s24 --> s0: return
    s0 --> s25: exec-client [cmd == 0x58]
    s0 --> s25: exec-server [cmd == 0x58]
    s25 --> s0: return
    s0 --> s26: exec-client [cmd == 0x59]
    s0 --> s26: exec-server [cmd == 0x59]
    s26 --> s0: return
    s0 --> s27: exec-client [cmd == 0x5a]
    s0 --> s27: exec-server [cmd == 0x5a]
    s27 --> s0: return
    s0 --> s28: exec-client [cmd == 0x5b]
    s0 --> s28: exec-server [cmd == 0x5b]
    s28 --> s0: return
    s0 --> s29: exec-client [cmd == 0x5c]
    s0 --> s29: exec-server [cmd == 0x5c]
    s29 --> s0: return
    s0 --> s30: exec-client [cmd == 0x5d]
    s0 --> s30: exec-server [cmd == 0x5d]
    s30 --> s0: return
    s0 --> s31: exec-client [cmd == 0x5e]
    s0 --> s31: exec-server [cmd == 0x5e]
    s31 --> s0: return
    s0 --> s32: exec-client [cmd == 0x5f]
    s0 --> s32: exec-server [cmd == 0x5f]
    s32 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No packet is being dispatched. The queue walker is between packets. |  |
| 0x40 cm_ExMarktSlotDelta | `0x40` | normal | Adds to or subtracts from the stock of a market slot. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExMarktSlotDelta. Server handler: cm_ChainNoop. |  |
| 0x41 cm_ExUpdateCityEconomy | `0x41` | normal | Updates the city's economy figures. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExUpdateCityEconomy. Server handler: cm_ChainNoop. |  |
| 0x42 cm_ExUpdateBuildingSmoke | `0x42` | normal | Updates the chimney smoke shown on a building. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExUpdateBuildingSmoke. Server handler: cm_ChainNoop. |  |
| 0x43 cm_ExUpdateResidenceDecor | `0x43` | normal | Updates the decoration shown on a residence. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExUpdateResidenceDecor. Server handler: cm_ChainNoop. |  |
| 0x44 cmdt_ASSIGN_OFFICE | `0x44` | normal | Puts a character into an Amt (public office). Client handler: cm_ExAssignOffice. Server handler: cm_ExAssignOffice. Group check: cm_ValidateOfficeCandidateCmd (client), cm_ChkOfficeCandidate (server). |  |
| 0x45 cmdt_EXECUTE_OFFICE | `0x45` | normal | Uses the power of an office the character holds. Client handler: cm_ClientExExecuteOffice. Server handler: cm_ExExecuteOffice. Group check: cm_ValidateGeneric (client), cm_ValidateGeneric (server). |  |
| 0x46 cmdt_SET_LAW | `0x46` | normal | Changes one of the city's laws. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExSetLaw. Server handler: cm_ChainNoop. |  |
| 0x47 cm_ExChangePlayerHe | `0x47` | normal | Changes the Handlung a player is taking part in. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExChangePlayerHe. Server handler: cm_ChainNoop. |  |
| 0x48 cmdt_SET_ENTITY_LEVEL | `0x48` | normal | Sets the profession number of a character (byte +0x164), for example after a change of profession, and gives the character the matching head icon. Calls gm_SetEntityLevel and ch_AssignHeadIcon. Client handler: cm_ExSetEntityLevel. Server handler: cm_ChainNoop. |  |
| 0x49 cmdt_ALLOC_CHARACTER | `0x49` | normal | Creates a non player character record. The new id is remembered as -2. Client handler: cm_ExAllocCharacter. Server handler: cm_ExAllocCharacter. |  |
| 0x4a cmdt_KILL_TRANSPORTER | `0x4a` | normal | Removes a Transporter (cart) from the game. Client handler: cm_ExKillTransporter. Server handler: cm_ExKillTransporter. |  |
| 0x4b cm_ExBroadcastChatMessage | `0x4b` | normal | Delivers a quick chat message to up to eight addressed players: a client appends the text at +0x30 to its quick chat buffer only when it sent the command or its player id is one of the eight ids at +0x10. Client handler: cm_ExBroadcastChatMessage. Server handler: cm_ExCondWrite. |  |
| 0x4c cmdt_CREATE_GEB | `0x4c` | normal | Builds a new Gebaeude (building) on the map. The server numbers it. Client handler: cm_ExCreateGeb. Server handler: cm_ExCreateGeb. |  |
| 0x4d cm_ExStopEntityScript | `0x4d` | normal | Stops the script that drives a character. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExStopEntityScript. Server handler: cm_ExCondWrite. |  |
| 0x4e cm_ExCreateCutsceneCharAction | `0x4e` | normal | Creates an action of a character inside a cutscene. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExCreateCutsceneCharAction. Server handler: cm_ExCondWrite. |  |
| 0x4f cm_ExUpdateCharacterSubRecord | `0x4f` | normal | Updates a sub record of a character. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExUpdateCharacterSubRecord. Server handler: cm_ExCondWrite. |  |
| 0x50 cm_ExUpdateCutsceneEntitySlot | `0x50` | normal | Updates one actor slot of a cutscene. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExUpdateCutsceneEntitySlot. Server handler: cm_InitDefaultResponse. |  |
| 0x51 cm_ExSendCutCommand51 | `0x51` | normal | Cutscene command 0x51. Its game meaning is unknown. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExSendCutCommand51. Server handler: cm_InitDefaultResponse. |  |
| 0x52 cm_ExReduceLifespan | `0x52` | normal | Shortens a character's remaining lifespan. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cm_ExReduceLifespan. Server handler: cm_InitDefaultResponse. |  |
| 0x53 cmdt_ELECTION_OR_TRADE | `0x53` | normal | Clears or buys out slots of a building's object 0x12c. What that object is in game terms was not traced. Client handler: cm_ClientExElectionOrTrade. Server handler: cm_ExElectionOrTrade. Group check: cm_ChkClientElectionOrTrade (client), cm_ChkElectionOrTrade (server). |  |
| 0x54 cmdt_JOIN_LEAVE_ELECTION | `0x54` | normal | Enters or withdraws a candidate in an office election. Client handler: cm_ClientExJoinLeaveElection. Server handler: cm_ExJoinLeaveElection. Group check: cm_ChkJoinLeaveElection (client), cm_ChkJoinLeaveElection (server). |  |
| 0x55 cm_ExDispatchCutsceneAction | `0x55` | normal | Replays one actor action of the running cutscene on every machine. Client handler: cm_ExDispatchCutsceneAction. Server handler: cm_InitDefaultResponse. |  |
| 0x56 cmdt_COND_WRITE2 | `0x56` | normal | Client: runs a disaster command (the catastrophes of the add-on). (Meaning taken from the handler name. The body was not read for this slice.) The server only acknowledges it. Client handler: cm_ExDisasterCommand. Server handler: cm_ExCondWrite2. |  |
| 0x57 cm_ExDestroyEntityCharacter | `0x57` | normal | Removes the visible character of a person from the scene. (Meaning taken from the handler name. The body was not read for this slice.) The server only checks that the person exists. Client handler: cm_ExDestroyEntityCharacter. Server handler: cm_ChkEntityLookup. |  |
| 0x58 cut_RemoveCutsceneCommand | `0x58` | normal | Removes a cutscene. (Meaning taken from the handler name. The body was not read for this slice.) Client handler: cut_RemoveCutsceneCommand. Server handler: cm_ChainNoop. |  |
| 0x59 cmdt_CUTSCENE_READY | `0x59` | normal | Reserves characters for a cutscene so no second cutscene can take them. Client handler: cm_ExCutsceneReady. Server handler: cm_ExCutsceneReady. Group check: cm_ChkCutsceneReady (client), cm_ChkCutsceneReady (server). |  |
| 0x5a cmdt_MODIFY_HEALTH | `0x5a` | normal | Changes a character's action points (+0x194); the word Health in the name is wrong. Client handler: cm_ExModifyHealth. Server handler: cm_ExModifyHealth. |  |
| 0x5b cmdt_MODIFY_STAMINA | `0x5b` | normal | Both handlers add a delta to the character's byte +0x1b1 (kept within 0..255) and call amt_ReleaseEntityOffices with the flag at +0x18. The client also leaves the world HUD when the character is the local player and the byte is above 0. The names (stamina, block) disagree; the game meaning of the byte is unsettled. Client handler: cm_ExBlockCharacter. Server handler: cm_ExModifyStamina. |  |
| 0x5c cmdt_SIM_COMMAND | `0x5c` | normal | Runs an office holder swap: the server calls amt_SwapOfficeHolders and the client amt_SwapOfficeOccupants with the payload at +0x10 (meaning taken from those names). A failed swap returns 1. Client handler: cm_ExSimCommand. Server handler: cm_ExSimCommand. |  |
| 0x5d cmdt_MODIFY_STAT | `0x5d` | normal | Changes one of a character's five stat bytes (+0x80 + index 0..4) by a delta, kept within 0..252, on server and client alike. The client handler name says level, the body changes the stat byte. Client handler: cm_ExModifyEntityLevel. Server handler: cm_ExModifyStat. |  |
| 0x5e cmdt_ALLOC_WAR_EVENT | `0x5e` | normal | Files a spy report: creates or updates the object 0xca that records how well the spies' home building knows a spied building (see cm-war-event-upsert). Client handler: cm_ExUpdateWarEvent. Server handler: cm_ExAllocWarEvent. |  |
| 0x5f lb_DispatchLobbyCommand | `0x5f` | normal | Client only: a lobby update from the server (player list, ready flags, chat). Client handler: lb_DispatchLobbyCommand. Server handler: cm_ChainNoop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec-client | `cmd == 0x40` | 0x40 cm_ExMarktSlotDelta | A client runs this command when it comes back from the server, or at once when playing offline. Adds to or subtracts from the stock of a market slot. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExMarktSlotDelta` | `0x0068aae0` |
| 1 | Idle | exec-server | `cmd == 0x40` | 0x40 cm_ExMarktSlotDelta | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:66` |
| 2 | 0x40 cm_ExMarktSlotDelta | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 3 | Idle | exec-client | `cmd == 0x41` | 0x41 cm_ExUpdateCityEconomy | A client runs this command when it comes back from the server, or at once when playing offline. Updates the city's economy figures. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExUpdateCityEconomy` | `0x0068aae4` |
| 4 | Idle | exec-server | `cmd == 0x41` | 0x41 cm_ExUpdateCityEconomy | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:67` |
| 5 | 0x41 cm_ExUpdateCityEconomy | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 6 | Idle | exec-client | `cmd == 0x42` | 0x42 cm_ExUpdateBuildingSmoke | A client runs this command when it comes back from the server, or at once when playing offline. Updates the chimney smoke shown on a building. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExUpdateBuildingSmoke` | `0x0068aae8` |
| 7 | Idle | exec-server | `cmd == 0x42` | 0x42 cm_ExUpdateBuildingSmoke | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:68` |
| 8 | 0x42 cm_ExUpdateBuildingSmoke | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 9 | Idle | exec-client | `cmd == 0x43` | 0x43 cm_ExUpdateResidenceDecor | A client runs this command when it comes back from the server, or at once when playing offline. Updates the decoration shown on a residence. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExUpdateResidenceDecor` | `0x0068aaec` |
| 10 | Idle | exec-server | `cmd == 0x43` | 0x43 cm_ExUpdateResidenceDecor | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:69` |
| 11 | 0x43 cm_ExUpdateResidenceDecor | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 12 | Idle | exec-client | `cmd == 0x44` | 0x44 cmdt_ASSIGN_OFFICE | A client runs this command when it comes back from the server, or at once when playing offline. Puts a character into an Amt (public office). |  | `cm_ExAssignOffice` | `0x0068aaf0` |
| 13 | Idle | exec-server | `cmd == 0x44` | 0x44 cmdt_ASSIGN_OFFICE | The server first applies the command to its own copy of the world (cm_ExAssignOffice), filling in ids or random seeds where clients must agree, and relays it only if that worked. Puts a character into an Amt (public office). |  | `cm_ExAssignOffice` | `SERVER.cm_CommandDispatchTable:70` |
| 14 | 0x44 cmdt_ASSIGN_OFFICE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 15 | Idle | exec-client | `cmd == 0x45` | 0x45 cmdt_EXECUTE_OFFICE | A client runs this command when it comes back from the server, or at once when playing offline. Uses the power of an office the character holds. |  | `cm_ClientExExecuteOffice` | `0x0068aaf4` |
| 16 | Idle | exec-server | `cmd == 0x45` | 0x45 cmdt_EXECUTE_OFFICE | The server first applies the command to its own copy of the world (cm_ExExecuteOffice), filling in ids or random seeds where clients must agree, and relays it only if that worked. Uses the power of an office the character holds. |  | `cm_ExExecuteOffice` | `SERVER.cm_CommandDispatchTable:71` |
| 17 | 0x45 cmdt_EXECUTE_OFFICE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 18 | Idle | exec-client | `cmd == 0x46` | 0x46 cmdt_SET_LAW | A client runs this command when it comes back from the server, or at once when playing offline. Changes one of the city's laws. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExSetLaw` | `0x0068aaf8` |
| 19 | Idle | exec-server | `cmd == 0x46` | 0x46 cmdt_SET_LAW | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:72` |
| 20 | 0x46 cmdt_SET_LAW | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 21 | Idle | exec-client | `cmd == 0x47` | 0x47 cm_ExChangePlayerHe | A client runs this command when it comes back from the server, or at once when playing offline. Changes the Handlung a player is taking part in. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExChangePlayerHe` | `0x0068aafc` |
| 22 | Idle | exec-server | `cmd == 0x47` | 0x47 cm_ExChangePlayerHe | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:73` |
| 23 | 0x47 cm_ExChangePlayerHe | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 24 | Idle | exec-client | `cmd == 0x48` | 0x48 cmdt_SET_ENTITY_LEVEL | A client runs this command when it comes back from the server, or at once when playing offline. Sets the profession number of a character through gm_SetEntityLevel and gives it the matching head icon; fails with 1 when the character id is unknown. |  | `cm_ExSetEntityLevel` | `0x0068ab00` |
| 25 | Idle | exec-server | `cmd == 0x48` | 0x48 cmdt_SET_ENTITY_LEVEL | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:74` |
| 26 | 0x48 cmdt_SET_ENTITY_LEVEL | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 27 | Idle | exec-client | `cmd == 0x49` | 0x49 cmdt_ALLOC_CHARACTER | A client runs this command when it comes back from the server, or at once when playing offline. Creates a non player character record. The new id is remembered as -2. |  | `cm_ExAllocCharacter` | `0x0068ab04` |
| 28 | Idle | exec-server | `cmd == 0x49` | 0x49 cmdt_ALLOC_CHARACTER | The server first applies the command to its own copy of the world (cm_ExAllocCharacter), filling in ids or random seeds where clients must agree, and relays it only if that worked. Creates a non player character record. The new id is remembered as -2. |  | `cm_ExAllocCharacter` | `SERVER.cm_CommandDispatchTable:75` |
| 29 | 0x49 cmdt_ALLOC_CHARACTER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 30 | Idle | exec-client | `cmd == 0x4a` | 0x4a cmdt_KILL_TRANSPORTER | A client runs this command when it comes back from the server, or at once when playing offline. Removes a Transporter (cart) from the game. |  | `cm_ExKillTransporter` | `0x0068ab08` |
| 31 | Idle | exec-server | `cmd == 0x4a` | 0x4a cmdt_KILL_TRANSPORTER | The server first applies the command to its own copy of the world (cm_ExKillTransporter), filling in ids or random seeds where clients must agree, and relays it only if that worked. Removes a Transporter (cart) from the game. |  | `cm_ExKillTransporter` | `SERVER.cm_CommandDispatchTable:76` |
| 32 | 0x4a cmdt_KILL_TRANSPORTER | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 33 | Idle | exec-client | `cmd == 0x4b` | 0x4b cm_ExBroadcastChatMessage | A client runs this command when it comes back from the server, or at once when playing offline. Appends the quick chat text to the chat buffer, but only on the sender's machine and on machines whose player is one of the eight addressees. |  | `cm_ExBroadcastChatMessage` | `0x0068ab0c` |
| 34 | Idle | exec-server | `cmd == 0x4b` | 0x4b cm_ExBroadcastChatMessage | The server keeps no state for this command. Its handler cm_ExCondWrite only reports success, and the packet is relayed to every player. |  | `cm_ExCondWrite` | `SERVER.cm_CommandDispatchTable:77` |
| 35 | 0x4b cm_ExBroadcastChatMessage | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 36 | Idle | exec-client | `cmd == 0x4c` | 0x4c cmdt_CREATE_GEB | A client runs this command when it comes back from the server, or at once when playing offline. Builds a new Gebaeude (building) on the map. The server numbers it. |  | `cm_ExCreateGeb` | `0x0068ab10` |
| 37 | Idle | exec-server | `cmd == 0x4c` | 0x4c cmdt_CREATE_GEB | The server first applies the command to its own copy of the world (cm_ExCreateGeb), filling in ids or random seeds where clients must agree, and relays it only if that worked. Builds a new Gebaeude (building) on the map. The server numbers it. |  | `cm_ExCreateGeb` | `SERVER.cm_CommandDispatchTable:78` |
| 38 | 0x4c cmdt_CREATE_GEB | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 39 | Idle | exec-client | `cmd == 0x4d` | 0x4d cm_ExStopEntityScript | A client runs this command when it comes back from the server, or at once when playing offline. Stops the script that drives a character. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExStopEntityScript` | `0x0068ab14` |
| 40 | Idle | exec-server | `cmd == 0x4d` | 0x4d cm_ExStopEntityScript | The server keeps no state for this command. Its handler cm_ExCondWrite only reports success, and the packet is relayed to every player. |  | `cm_ExCondWrite` | `SERVER.cm_CommandDispatchTable:79` |
| 41 | 0x4d cm_ExStopEntityScript | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 42 | Idle | exec-client | `cmd == 0x4e` | 0x4e cm_ExCreateCutsceneCharAction | A client runs this command when it comes back from the server, or at once when playing offline. Creates an action of a character inside a cutscene. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExCreateCutsceneCharAction` | `0x0068ab18` |
| 43 | Idle | exec-server | `cmd == 0x4e` | 0x4e cm_ExCreateCutsceneCharAction | The server keeps no state for this command. Its handler cm_ExCondWrite only reports success, and the packet is relayed to every player. |  | `cm_ExCondWrite` | `SERVER.cm_CommandDispatchTable:80` |
| 44 | 0x4e cm_ExCreateCutsceneCharAction | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 45 | Idle | exec-client | `cmd == 0x4f` | 0x4f cm_ExUpdateCharacterSubRecord | A client runs this command when it comes back from the server, or at once when playing offline. Updates a sub record of a character. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExUpdateCharacterSubRecord` | `0x0068ab1c` |
| 46 | Idle | exec-server | `cmd == 0x4f` | 0x4f cm_ExUpdateCharacterSubRecord | The server keeps no state for this command. Its handler cm_ExCondWrite only reports success, and the packet is relayed to every player. |  | `cm_ExCondWrite` | `SERVER.cm_CommandDispatchTable:81` |
| 47 | 0x4f cm_ExUpdateCharacterSubRecord | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 48 | Idle | exec-client | `cmd == 0x50` | 0x50 cm_ExUpdateCutsceneEntitySlot | A client runs this command when it comes back from the server, or at once when playing offline. Updates one actor slot of a cutscene. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExUpdateCutsceneEntitySlot` | `0x0068ab20` |
| 49 | Idle | exec-server | `cmd == 0x50` | 0x50 cm_ExUpdateCutsceneEntitySlot | The server keeps no state for this command. Its handler cm_InitDefaultResponse only reports success, and the packet is relayed to every player. |  | `cm_InitDefaultResponse` | `SERVER.cm_CommandDispatchTable:82` |
| 50 | 0x50 cm_ExUpdateCutsceneEntitySlot | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 51 | Idle | exec-client | `cmd == 0x51` | 0x51 cm_ExSendCutCommand51 | A client runs this command when it comes back from the server, or at once when playing offline. Cutscene command 0x51. Its game meaning is unknown. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExSendCutCommand51` | `0x0068ab24` |
| 52 | Idle | exec-server | `cmd == 0x51` | 0x51 cm_ExSendCutCommand51 | The server keeps no state for this command. Its handler cm_InitDefaultResponse only reports success, and the packet is relayed to every player. |  | `cm_InitDefaultResponse` | `SERVER.cm_CommandDispatchTable:83` |
| 53 | 0x51 cm_ExSendCutCommand51 | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 54 | Idle | exec-client | `cmd == 0x52` | 0x52 cm_ExReduceLifespan | A client runs this command when it comes back from the server, or at once when playing offline. Shortens a character's remaining lifespan. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cm_ExReduceLifespan` | `0x0068ab28` |
| 55 | Idle | exec-server | `cmd == 0x52` | 0x52 cm_ExReduceLifespan | The server keeps no state for this command. Its handler cm_InitDefaultResponse only reports success, and the packet is relayed to every player. |  | `cm_InitDefaultResponse` | `SERVER.cm_CommandDispatchTable:84` |
| 56 | 0x52 cm_ExReduceLifespan | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 57 | Idle | exec-client | `cmd == 0x53` | 0x53 cmdt_ELECTION_OR_TRADE | A client runs this command when it comes back from the server, or at once when playing offline. Clears or buys out slots of a building's object 0x12c. What that object is in game terms was not traced. |  | `cm_ClientExElectionOrTrade` | `0x0068ab2c` |
| 58 | Idle | exec-server | `cmd == 0x53` | 0x53 cmdt_ELECTION_OR_TRADE | The server first applies the command to its own copy of the world (cm_ExElectionOrTrade), filling in ids or random seeds where clients must agree, and relays it only if that worked. Clears or buys out slots of a building's object 0x12c. What that object is in game terms was not traced. |  | `cm_ExElectionOrTrade` | `SERVER.cm_CommandDispatchTable:85` |
| 59 | 0x53 cmdt_ELECTION_OR_TRADE | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 60 | Idle | exec-client | `cmd == 0x54` | 0x54 cmdt_JOIN_LEAVE_ELECTION | A client runs this command when it comes back from the server, or at once when playing offline. Enters or withdraws a candidate in an office election. |  | `cm_ClientExJoinLeaveElection` | `0x0068ab30` |
| 61 | Idle | exec-server | `cmd == 0x54` | 0x54 cmdt_JOIN_LEAVE_ELECTION | The server first applies the command to its own copy of the world (cm_ExJoinLeaveElection), filling in ids or random seeds where clients must agree, and relays it only if that worked. Enters or withdraws a candidate in an office election. |  | `cm_ExJoinLeaveElection` | `SERVER.cm_CommandDispatchTable:86` |
| 62 | 0x54 cmdt_JOIN_LEAVE_ELECTION | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 63 | Idle | exec-client | `cmd == 0x55` | 0x55 cm_ExDispatchCutsceneAction | A client runs this command when it comes back from the server, or at once when playing offline. Replays one actor action of the running cutscene on every machine. |  | `cm_ExDispatchCutsceneAction` | `0x0068ab34` |
| 64 | Idle | exec-server | `cmd == 0x55` | 0x55 cm_ExDispatchCutsceneAction | The server keeps no state for this command. Its handler cm_InitDefaultResponse only reports success, and the packet is relayed to every player. |  | `cm_InitDefaultResponse` | `SERVER.cm_CommandDispatchTable:87` |
| 65 | 0x55 cm_ExDispatchCutsceneAction | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 66 | Idle | exec-client | `cmd == 0x56` | 0x56 cmdt_COND_WRITE2 | A client runs this command when it comes back from the server, or at once when playing offline. Client: runs a disaster command (the catastrophes of the add-on). (Meaning taken from the handler name. The body was not read for this slice.) The server only acknowledges it. |  | `cm_ExDisasterCommand` | `0x0068ab38` |
| 67 | Idle | exec-server | `cmd == 0x56` | 0x56 cmdt_COND_WRITE2 | The server keeps no state for this command. Its handler cm_ExCondWrite2 only reports success, and the packet is relayed to every player. |  | `cm_ExCondWrite2` | `SERVER.cm_CommandDispatchTable:88` |
| 68 | 0x56 cmdt_COND_WRITE2 | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 69 | Idle | exec-client | `cmd == 0x57` | 0x57 cm_ExDestroyEntityCharacter | A client runs this command when it comes back from the server, or at once when playing offline. Removes the visible character of a person from the scene. (Meaning taken from the handler name. The body was not read for this slice.) The server only checks that the person exists. |  | `cm_ExDestroyEntityCharacter` | `0x0068ab3c` |
| 70 | Idle | exec-server | `cmd == 0x57` | 0x57 cm_ExDestroyEntityCharacter | The server first applies the command to its own copy of the world (cm_ChkEntityLookup), filling in ids or random seeds where clients must agree, and relays it only if that worked. Removes the visible character of a person from the scene. |  | `cm_ChkEntityLookup` | `SERVER.cm_CommandDispatchTable:89` |
| 71 | 0x57 cm_ExDestroyEntityCharacter | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 72 | Idle | exec-client | `cmd == 0x58` | 0x58 cut_RemoveCutsceneCommand | A client runs this command when it comes back from the server, or at once when playing offline. Removes a cutscene. (Meaning taken from the handler name. The body was not read for this slice.) |  | `cut_RemoveCutsceneCommand` | `0x0068ab40` |
| 73 | Idle | exec-server | `cmd == 0x58` | 0x58 cut_RemoveCutsceneCommand | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:90` |
| 74 | 0x58 cut_RemoveCutsceneCommand | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 75 | Idle | exec-client | `cmd == 0x59` | 0x59 cmdt_CUTSCENE_READY | A client runs this command when it comes back from the server, or at once when playing offline. Reserves characters for a cutscene so no second cutscene can take them. |  | `cm_ExCutsceneReady` | `0x0068ab44` |
| 76 | Idle | exec-server | `cmd == 0x59` | 0x59 cmdt_CUTSCENE_READY | The server first applies the command to its own copy of the world (cm_ExCutsceneReady), filling in ids or random seeds where clients must agree, and relays it only if that worked. Reserves characters for a cutscene so no second cutscene can take them. |  | `cm_ExCutsceneReady` | `SERVER.cm_CommandDispatchTable:91` |
| 77 | 0x59 cmdt_CUTSCENE_READY | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 78 | Idle | exec-client | `cmd == 0x5a` | 0x5a cmdt_MODIFY_HEALTH | A client runs this command when it comes back from the server, or at once when playing offline. Changes a character's action points (+0x194); the word Health in the name is wrong. |  | `cm_ExModifyHealth` | `0x0068ab48` |
| 79 | Idle | exec-server | `cmd == 0x5a` | 0x5a cmdt_MODIFY_HEALTH | The server first applies the command to its own copy of the world (cm_ExModifyHealth), filling in ids or random seeds where clients must agree, and relays it only if that worked. Changes a character's action points (+0x194); the word Health in the name is wrong. |  | `cm_ExModifyHealth` | `SERVER.cm_CommandDispatchTable:92` |
| 80 | 0x5a cmdt_MODIFY_HEALTH | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 81 | Idle | exec-client | `cmd == 0x5b` | 0x5b cmdt_MODIFY_STAMINA | A client runs this command when it comes back from the server, or at once when playing offline. Both handlers add a delta to the character's byte +0x1b1 (kept within 0..255) and call amt_ReleaseEntityOffices with the flag at +0x18. The client also leaves the world HUD when the character is the local player and the byte is above 0. The names (stamina, block) disagree; the game meaning of the byte is unsettled. |  | `cm_ExBlockCharacter` | `0x0068ab4c` |
| 82 | Idle | exec-server | `cmd == 0x5b` | 0x5b cmdt_MODIFY_STAMINA | The server first applies the command to its own copy of the world (cm_ExModifyStamina), filling in ids or random seeds where clients must agree, and relays it only if that worked. Both handlers add a delta to the character's byte +0x1b1 (kept within 0..255) and call amt_ReleaseEntityOffices with the flag at +0x18. The client also leaves the world HUD when the character is the local player and the byte is above 0. The names (stamina, block) disagree; the game meaning of the byte is unsettled. |  | `cm_ExModifyStamina` | `SERVER.cm_CommandDispatchTable:93` |
| 83 | 0x5b cmdt_MODIFY_STAMINA | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 84 | Idle | exec-client | `cmd == 0x5c` | 0x5c cmdt_SIM_COMMAND | A client runs this command when it comes back from the server, or at once when playing offline. Runs an office holder swap: the server calls amt_SwapOfficeHolders and the client amt_SwapOfficeOccupants with the payload at +0x10 (meaning taken from those names). A failed swap returns 1. |  | `cm_ExSimCommand` | `0x0068ab50` |
| 85 | Idle | exec-server | `cmd == 0x5c` | 0x5c cmdt_SIM_COMMAND | The server first applies the command to its own copy of the world (cm_ExSimCommand), filling in ids or random seeds where clients must agree, and relays it only if that worked. Runs an office holder swap: the server calls amt_SwapOfficeHolders and the client amt_SwapOfficeOccupants with the payload at +0x10 (meaning taken from those names). A failed swap returns 1. |  | `cm_ExSimCommand` | `SERVER.cm_CommandDispatchTable:94` |
| 86 | 0x5c cmdt_SIM_COMMAND | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 87 | Idle | exec-client | `cmd == 0x5d` | 0x5d cmdt_MODIFY_STAT | A client runs this command when it comes back from the server, or at once when playing offline. Changes one of a character's five stat bytes (+0x80 + index 0..4) by a delta, kept within 0..252, on server and client alike. The client handler name says level, the body changes the stat byte. |  | `cm_ExModifyEntityLevel` | `0x0068ab54` |
| 88 | Idle | exec-server | `cmd == 0x5d` | 0x5d cmdt_MODIFY_STAT | The server first applies the command to its own copy of the world (cm_ExModifyStat), filling in ids or random seeds where clients must agree, and relays it only if that worked. Changes one of a character's five stat bytes (+0x80 + index 0..4) by a delta, kept within 0..252, on server and client alike. The client handler name says level, the body changes the stat byte. |  | `cm_ExModifyStat` | `SERVER.cm_CommandDispatchTable:95` |
| 89 | 0x5d cmdt_MODIFY_STAT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 90 | Idle | exec-client | `cmd == 0x5e` | 0x5e cmdt_ALLOC_WAR_EVENT | A client runs this command when it comes back from the server, or at once when playing offline. Files a spy report: creates or updates the object 0xca that records how well the spies' home building knows a spied building (see cm-war-event-upsert). |  | `cm_ExUpdateWarEvent` | `0x0068ab58` |
| 91 | Idle | exec-server | `cmd == 0x5e` | 0x5e cmdt_ALLOC_WAR_EVENT | The server first applies the command to its own copy of the world (cm_ExAllocWarEvent), filling in ids or random seeds where clients must agree, and relays it only if that worked. Files a spy report: creates or updates the object 0xca that records how well the spies' home building knows a spied building (see cm-war-event-upsert). |  | `cm_ExAllocWarEvent` | `SERVER.cm_CommandDispatchTable:96` |
| 92 | 0x5e cmdt_ALLOC_WAR_EVENT | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |
| 93 | Idle | exec-client | `cmd == 0x5f` | 0x5f lb_DispatchLobbyCommand | A client runs this command when it comes back from the server, or at once when playing offline. Client only: a lobby update from the server (player list, ready flags, chat). |  | `lb_DispatchLobbyCommand` | `0x0068ab5c` |
| 94 | Idle | exec-server | `cmd == 0x5f` | 0x5f lb_DispatchLobbyCommand | The server keeps no state for this command. Its handler cm_ChainNoop only reports success, and the packet is relayed to every player. |  | `cm_ChainNoop` | `SERVER.cm_CommandDispatchTable:97` |
| 95 | 0x5f lb_DispatchLobbyCommand | return |  | Idle | The handler is done with this packet. The queue walker continues with the next queued command. |  |  | `cm_ExecCommand:123` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec-client` | client dispatch (cm_ExecCommand) | A client's queue walker (cm_ExecCommand) runs the command after the server relayed it, or at once in single player. |
| `exec-server` | server dispatch (cm_ProcessCommandQueue) | The server's queue walker (cm_ProcessCommandQueue) runs the command when a player sent it. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 64 | 64..95 | Packet byte 0, the command id. |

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

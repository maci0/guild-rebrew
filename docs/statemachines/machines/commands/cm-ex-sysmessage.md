# System message dispatch (command 0x20)

Generated from [`data/commands/cm-ex-sysmessage.json`](../../data/commands/cm-ex-sysmessage.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x20 carries a one byte sub type at +0x10. The client handler switches over 21 sub types that set clocks, seeds, flags and view state. The server handler reacts to three of them and relays the rest unchanged.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-ex-sysmessage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 25 | 51 | `*(unsigned char*) (pkt + 0x10)` |

Reviewed: a second reader compared every transition with the code.

![System message dispatch (command 0x20)](../../svg/commands/cm-ex-sysmessage.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0 weather day and RNG seed" as s1
    state "1 no client action" as s2
    state "2 net sync flags" as s3
    state "3 set game time" as s4
    state "4 refresh building view" as s5
    state "5 reseed RNG" as s6
    state "6 store byte 0x6a375c" as s7
    state "7 store dword 0x14cbcb4" as s8
    state "8 begin mission entity" as s9
    state "9 store mode byte 0x6a3440" as s10
    state "10 end mission entity" as s11
    state "11 no client action" as s12
    state "12 rebuild scene" as s13
    state "13 refresh Wimpel textures" as s14
    state "14 sync marker, no client action" as s15
    state "15 store id and text" as s16
    state "16 append id pair" as s17
    state "17 count foreign event" as s18
    state "18 game speed" as s19
    state "19 store dword 0x68a9dc" as s20
    state "20 special office index" as s21
    state "Refused, status 2" as s22
    state "Sub type above 20" as s23
    state "Server∶ no action for this sub type" as s24
    [*] --> s0
    s0 --> s1: exec-client [sub == 0]
    s1 --> s0: return
    s0 --> s2: exec-client [sub == 1]
    s2 --> s0: return
    s0 --> s3: exec-client [sub == 2]
    s3 --> s0: return
    s0 --> s4: exec-client [sub == 3]
    s4 --> s0: return
    s0 --> s5: exec-client [sub == 4]
    s5 --> s0: return
    s0 --> s6: exec-client [sub == 5]
    s6 --> s0: return
    s0 --> s7: exec-client [sub == 6]
    s7 --> s0: return
    s0 --> s8: exec-client [sub == 7]
    s8 --> s0: return
    s0 --> s9: exec-client [sub == 8 && !mission_active && entity_ok]
    s9 --> s0: return
    s0 --> s10: exec-client [sub == 9]
    s10 --> s0: return
    s0 --> s11: exec-client [sub == 10 && id_match]
    s11 --> s0: return
    s0 --> s12: exec-client [sub == 11]
    s12 --> s0: return
    s0 --> s13: exec-client [sub == 12]
    s13 --> s0: return
    s0 --> s14: exec-client [sub == 13]
    s14 --> s0: return
    s0 --> s15: exec-client [sub == 14]
    s15 --> s0: return
    s0 --> s16: exec-client [sub == 15]
    s16 --> s0: return
    s0 --> s17: exec-client [sub == 16]
    s17 --> s0: return
    s0 --> s18: exec-client [sub == 17]
    s18 --> s0: return
    s0 --> s19: exec-client [sub == 18]
    s19 --> s0: return
    s0 --> s20: exec-client [sub == 19]
    s20 --> s0: return
    s0 --> s21: exec-client [sub == 20]
    s21 --> s0: return
    s0 --> s22: exec-client [sub == 8 || sub == 10]
    s0 --> s23: exec-client [sub ＞ 20]
    s22 --> s0: return
    s23 --> s0: return
    s0 --> s2: exec-server [sub == 1]
    s0 --> s15: exec-server [sub == 0xe]
    s0 --> s19: exec-server [sub == 0x12]
    s0 --> s24: exec-server
    s24 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No system message is being handled. |  |
| 0 weather day and RNG seed | `0` | normal | At the start of a round every client gets the same weather and the same random numbers. Calls srv_SeedRandom with +0x15 and gm_UpdateWeatherAndSky with day +0x11. |  |
| 1 no client action | `1` | normal | The server sets flag 0x20 of the sender's connection slot. |  |
| 2 net sync flags | `2` | normal | The server announces that the day is over and tells each client whether it is the one that runs the night's calculations. Sets the round end flag at 0xfb5744 (ai_SysMessageRoundFlag) to 1. Payload nonzero: nt_NetSyncFlags = (flags & ~0x10) \| 8. Payload zero: (flags & ~8) \| 0x10. |  |
| 3 set game time | `3` | normal | Pauses the gm_AdvanceGameClock callback if it was running, stores the 14 byte time stamp at 0x7f4c00, copies it to 0x7e1f70, then resumes the callback. |  |
| 4 refresh building view | `4` | normal | Looks up the Gebaeude by id +0x11 and calls d3_UpdateBuildingView with the object found for +0x15, or 0xfd when none is found. |  |
| 5 reseed RNG | `5` | normal | All clients get the same random numbers before a due history scroll is shown, and may then show it. Calls srv_SeedRandom with +0x11 and clears hst_DueHistoryScrollActive, for which hst_ShowDueHistoryScroll waits. |  |
| 6 store byte 0x6a375c | `6` | normal | Stores bits 8..15 of the dword at +0x10. |  |
| 7 store dword 0x14cbcb4 | `7` | normal | Stores the dword at +0x11. |  |
| 8 begin mission entity | `8` | normal | Accepted only when gm_ActiveMissionEntityId is -1 and the entity exists. Stores the id. |  |
| 9 store mode byte 0x6a3440 | `9` | normal | Stores bits 8..15 at 0x6a3440 and the dword +0x15 at 0x7e1f60. |  |
| 10 end mission entity | `10` | normal | Accepted only when the id equals gm_ActiveMissionEntityId. Resets it to -1. +0x21 == 1 sets main_ExitGameLoopFlag. Mode byte 5 calls gm_SetFirstMissionJob. |  |
| 11 no client action | `11` | normal | Sub type 11 does nothing on the client. Its purpose is unknown. |  |
| 12 rebuild scene | `12` | normal | Selects scene context 0, calls d3sm_Rebuild, restores the context and clears the pointer at 0x6b5c54. |  |
| 13 refresh Wimpel textures | `13` | normal | d3_UpdateBuildingWimpelTextures with +0x11. Wimpel is the building pennant. |  |
| 14 sync marker, no client action | `14` | normal | The server sets flag 0x40 of the sender's slot and keeps the packet instead of relaying it. |  |
| 15 store id and text | `15` | normal | Dword +0x11 to 0x774980, zero terminated string +0x15 to 0x774988. |  |
| 16 append id pair | `16` | normal | A player reports during a network save that his client has its save header ready. The entity id (+0x11) and the header checksum (+0x15) go into the first free entry (first dword -1) of the 8 entry table at 0x7f3ac0; ls_SaveNetworkGame waits until all players are in it. |  |
| 17 count foreign event | `17` | normal | If a local player slot exists and its field +0x20c differs from +0x11, or +0x11 is -1, increments the counter at 0x772e84. |  |
| 18 game speed | `18` | normal | Clamps +0x11 to 4, stores the index at 0x68a9cc and the tick interval from the table at 0x664ea8 at 0x68a9c8, shows a banner and applies the settings. |  |
| 19 store dword 0x68a9dc | `19` | normal | Stores the dword at +0x11. |  |
| 20 special office index | `20` | normal | Tells every client which of the three title offices is awarded this year. Calls amt_SetSpecialOfficeIndex with +0x11. |  |
| Refused, status 2 | `2` | normal | Sub type 8 while a mission entity is active or the entity is unknown, or sub type 10 with a different id. |  |
| Sub type above 20 |  | normal | No action, status 1. |  |
| Server: no action for this sub type |  | normal | The server has no bookkeeping for this sub type and simply relays the message. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec-client | `sub == 0` | 0 weather day and RNG seed | A new game day begins: every client gets the same weather and the same random seed. | `status = 1` | `srv_SeedRandom` `gm_UpdateWeatherAndSky` | `0x004c9596` |
| 1 | 0 weather day and RNG seed | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 2 | Idle | exec-client | `sub == 1` | 1 no client action | Sub type 1 is for the server only: the sender's connection is flagged. Clients ignore it. Jump table slot points at the common exit 0x004c98e9. | `status = 1` |  | `0x004c9924` |
| 3 | 1 no client action | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 4 | Idle | exec-client | `sub == 2` | 2 net sync flags | The server ends the day: it sends this at hour 23 or later, payload 1 to the first connected player and 0 to the rest. The round end flag makes the client close the day. | `status = 1` |  | `0x004c95ce` |
| 5 | 2 net sync flags | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 6 | Idle | exec-client | `sub == 3` | 3 set game time | All clients set their game clock to the host's time. | `status = 1` | `tb_IsCallbackPaused` `tb_SetCallbackPaused` | `0x004c960a` |
| 7 | 3 set game time | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 8 | Idle | exec-client | `sub == 4` | 4 refresh building view | A building's appearance has changed and its view is refreshed. | `status = 1` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `d3_UpdateBuildingView` | `0x004c9698` |
| 9 | 4 refresh building view | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 10 | Idle | exec-client | `sub == 5` | 5 reseed RNG | All clients restart their random numbers from the same seed, and hst_ShowDueHistoryScroll stops waiting and may show the due history scroll. | `status = 1` | `srv_SeedRandom` | `0x004c96ef` |
| 11 | 5 reseed RNG | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 12 | Idle | exec-client | `sub == 6` | 6 store byte 0x6a375c | A one byte setting is distributed. Its game meaning is unknown. | `status = 1` |  | `0x004c9713` |
| 13 | 6 store byte 0x6a375c | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 14 | Idle | exec-client | `sub == 7` | 7 store dword 0x14cbcb4 | The server sends each connected player its index in the connection loop at game start (server.c:422). What the client uses the value for was not traced. | `status = 1` |  | `0x004c9704` |
| 15 | 7 store dword 0x14cbcb4 | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 16 | Idle | exec-client | `sub == 8 && !mission_active && entity_ok` | 8 begin mission entity | A mission begins for one character. Only one mission can be active. | `status = 1` | `gm_LookupEntityRecordById` | `0x004c971e` |
| 17 | 8 begin mission entity | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 18 | Idle | exec-client | `sub == 9` | 9 store mode byte 0x6a3440 | A mode byte and a value are distributed. Mode 5 is tested when a mission ends; the rest is unknown. | `status = 1` |  | `0x004c9747` |
| 19 | 9 store mode byte 0x6a3440 | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 20 | Idle | exec-client | `sub == 10 && id_match` | 10 end mission entity | The active mission ends. It can also end the running game. | `status = 1` | `gm_SetFirstMissionJob` | `0x004c975c` |
| 21 | 10 end mission entity | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 22 | Idle | exec-client | `sub == 11` | 11 no client action | Sub type 11 has no client code. Jump table slot points at the common exit 0x004c98e9. | `status = 1` |  | `0x004c994c` |
| 23 | 11 no client action | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 24 | Idle | exec-client | `sub == 12` | 12 rebuild scene | The 3D scene is rebuilt, for example after a load. | `status = 1` | `d3_SelectSceneContext` `d3sm_Rebuild` | `0x004c97c6` |
| 25 | 12 rebuild scene | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 26 | Idle | exec-client | `sub == 13` | 13 refresh Wimpel textures | The pennants on a player's buildings get new textures, for example after a change of coat of arms. | `status = 1` | `d3_UpdateBuildingWimpelTextures` | `0x004c9801` |
| 27 | 13 refresh Wimpel textures | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 28 | Idle | exec-client | `sub == 14` | 14 sync marker, no client action | The sync report is for the server only. Clients ignore it. Jump table slot points at the common exit 0x004c98e9. | `status = 1` |  | `0x004c9958` |
| 29 | 14 sync marker, no client action | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 30 | Idle | exec-client | `sub == 15` | 15 store id and text | An id and a text are stored for later display. Where they are shown is unknown. | `status = 1` |  | `0x004c9810` |
| 31 | 15 store id and text | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 32 | Idle | exec-client | `sub == 16` | 16 append id pair | A player's save header report (entity id and checksum) goes into the first free entry of the eight entry table that ls_SaveNetworkGame waits on. When all eight entries are used, nothing is stored. | `status = 1` |  | `0x004c9830` |
| 33 | 16 append id pair | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 34 | Idle | exec-client | `sub == 17` | 17 count foreign event | Counts an event that concerns another player's cutscene. The exact use is unknown. | `status = 1` |  | `0x004c9864` |
| 35 | 17 count foreign event | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 36 | Idle | exec-client | `sub == 18` | 18 game speed | The game speed changes for everybody. The player sees a banner with the new speed. | `status = 1` | `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `0x004c989a` |
| 37 | 18 game speed | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 38 | Idle | exec-client | `sub == 19` | 19 store dword 0x68a9dc | A four byte value is distributed. Its game meaning is unknown. | `status = 1` |  | `0x004c98d0` |
| 39 | 19 store dword 0x68a9dc | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 40 | Idle | exec-client | `sub == 20` | 20 special office index | Selects the special office (Amt) index used by the office screens. | `status = 1` | `amt_SetSpecialOfficeIndex` | `0x004c98dc` |
| 41 | 20 special office index | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 42 | Idle | exec-client | `sub == 8 \|\| sub == 10` | Refused, status 2 | A mission cannot start while another is active, and cannot be ended by the wrong character. The request fails. | `status = 2` |  | `0x004c97b9` |
| 43 | Idle | exec-client | `sub > 20` | Sub type above 20 | A sub type this version does not know. It is accepted and ignored. | `status = 1` |  | `0x004c9589` |
| 44 | Refused, status 2 | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 45 | Sub type above 20 | return |  | Idle | The message is handled. The queue walker continues. |  |  | `0x004c98e9` |
| 46 | Idle | exec-server | `sub == 1` | 1 no client action | The server notes that this player sent message 1. What flag 0x20 is used for was not traced. Sets connection flag 0x20. |  |  | `command.c:5606` |
| 47 | Idle | exec-server | `sub == 0xe` | 14 sync marker, no client action | The server notes that this player is in sync. Sets connection flag 0x40. |  |  | `command.c:5610` |
| 48 | Idle | exec-server | `sub == 0x12` | 18 game speed | The server adopts the new game speed as well, so its own tick length matches. Clamps the index to 4 and sets cm_SimulationTickIntervalMs and cm_GameSpeedIndex. |  |  | `command.c:5614` |
| 49 | Idle | exec-server |  | Server: no action for this sub type | Any other sub type passes through the server untouched. |  |  | `command.c:5622` |
| 50 | Server: no action for this sub type | return |  | Idle | The message is handled. The queue walker continues. |  |  | `command.c:5622` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec-client` | client handler | A client's queue walker (cm_ExecCommand) runs the command after the server relayed it, or at once in single player. |
| `exec-server` | server handler | The server's queue walker (cm_ProcessCommandQueue) runs the command when a player sent it. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sub` | input | int | 0 | 0..255 | Low byte of the dword at +0x10. |
| `mission_active` | input | bool | 0 |  | gm_ActiveMissionEntityId != -1. |
| `entity_ok` | input | bool | 1 |  | gm_LookupEntityRecordById finds the id (sub type 8). |
| `id_match` | input | bool | 1 |  | Payload id equals gm_ActiveMissionEntityId (sub type 10). |
| `status` | output | int | 1 |  | Status byte written to the result record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExSysMessage` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004c9550` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExSysMessage` | C source | SIZE_MISMATCH | SERVER `0x1000efb0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Game speed index](cm-game-speed.md): The game speed is an index from 0 to 4 that selects the simulation tick interval. Clients never change it locally: they send system message 0x12 and every side applies the clamped index when the message executes.

## Notes

- The client function is SIZE_MISMATCH in GOLDTL, so the dispatch was read from the binary: the bounds check at 0x004c9586, the 21 entry jump table at 0x004c9920 and each case target. The calls and global stores of every case were compared with the C body and agree.
- Global addresses are GOLDTL addresses. Most have no name in the inventory; state labels use the address.
- The handler copies the 0x99 byte packet to the stack first and formats 'cm_ExSysMessage() type: %i' into that copy before writing the result.
- The client always returns 0. The result record gets kind 0 and a null pointer.
- GOLD and GOLDDETL twins (0x004c89b0, 0x004b6d30) were disassembled and compared with GOLDTL: the instruction sequence is the same apart from absolute addresses (GOLD and GOLDDETL add 12 bytes of trailing nop padding), the 21 entry jump tables send every case to the same offset from the function start, and the calls come in the same order. GOLD names the scene rebuild callee d3sm_Rebuild where GOLDTL has d3sm_Rebuild.

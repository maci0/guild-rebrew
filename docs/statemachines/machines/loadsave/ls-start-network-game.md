# ls_StartNetworkGame: client start of a new network game

Generated from [`data/loadsave/ls-start-network-game.json`](../../data/loadsave/ls-start-network-game.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md)

What a client does between leaving the lobby and playing a new network game. It waits for its role from the server, the host uploads the start savegame, every client downloads and loads it, creates its player character, receives mission and start money, waits for the go command and syncs twice with the other clients.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-start-network-game)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 14 | 26 | `position in ls_StartNetworkGame; nt_NetSyncFlags` |

Reviewed: a second reader compared every transition with the code.

![ls_StartNetworkGame: client start of a new network game](../../svg/loadsave/ls-start-network-game.svg)

```mermaid
stateDiagram-v2
    state "Wait for role" as s0
    state "Upload savegame" as s1
    state "Download and load" as s2
    state "Loading screen" as s3
    state "Request player character" as s4
    state "Wait for player character" as s5
    state "Wait for mission" as s6
    state "Mission job and start money" as s7
    state "Wait for go" as s8
    state "First sync" as s9
    state "Local data and second sync" as s10
    state "Host stocks the markets" as s11
    state "Game started" as s12
    state "Start failed" as s13
    [*] --> s0
    s0 --> s0: step [sync_flags == 0]
    s0 --> s1: step [sync_flags & 1]
    s0 --> s2: step
    s1 --> s13: step [!send_ok]
    s1 --> s2: step
    s2 --> s13: step [!load_ok]
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s4: step [ticket == -1]
    s4 --> s5: step
    s5 --> s5: step [!alloc_done]
    s5 --> s6: step
    s6 --> s6: step [mission == 0xfe]
    s6 --> s7: step [mission != 0xff]
    s6 --> s7: step
    s7 --> s8: step [cheat_money]
    s7 --> s8: step
    s8 --> s8: step [(sync_flags & 4) == 0]
    s8 --> s9: step [is_host]
    s8 --> s9: step
    s9 --> s9: step [!synced]
    s9 --> s10: step
    s10 --> s10: step [!synced]
    s10 --> s11: step
    s11 --> s12: [is_host]
    s11 --> s12
    s12 --> [*]
    s13 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Wait for role |  | initial | The loading screen shows text 7352 "Waiting for the other players to connect..." (formatted with the player count, which the English text does not print). The client waits until the server's first start command sets a bit in nt_NetSyncFlags. | [Client network sync flags (nt_NetSyncFlags)](ls-net-sync-flags.md) |
| Upload savegame |  | normal | Host only. Status text 7348 "Sending town data...". The start savegame (default <cities>/AUGSBURG.NET) is sent to the server. | [ls_SendGame: host uploads the savegame](ls-send-game.md) |
| Download and load |  | normal | Status text 7349 "Receiving town data...". ls_WaitAndLoadNetSave waits for the complete savegame from the server and loads the world from it. |  |
| Loading screen |  | normal | The network backdrop scene is loaded into a free scene context and cleared again, the player's name and family name are stored in game.ini and one of two backdrop pictures (0x791 or 0x78e) is shown at random. |  |
| Request player character |  | normal | The host first tells everyone the player count (system message 6). Then the client asks the server to create its player character from the menu choices. The request is repeated until it can be queued. |  |
| Wait for player character |  | normal | The client waits until the server executed the allocation. |  |
| Wait for mission |  | normal | The host draws a random seed and announces that no fixed mission is set (system message 9 with -1). Clients wait while the mission index is still 0xfe. |  |
| Mission job and start money |  | normal | A mission index other than 0xff gives the player a mission job; for an index other than 5 the random seed is first reset from timeGetTime. The dynasty then receives its start money: 2000 units, or 500000 when main_PostInitMenuFlag is set. |  |
| Wait for go |  | normal | The client waits for bit 4 of nt_NetSyncFlags, which the server sets with its go command once every player is allocated. |  |
| First sync |  | normal | The host initializes city and trade state (status text 7350 "Initialising town..."). Then all clients meet at a sync point. |  |
| Local data and second sync |  | normal | Status text 7351 "Initialising local data...". Each client builds its local data (init_LocalData) and all clients meet at a second sync point. |  |
| Host stocks the markets |  | choice | Host only: the town market is restocked, every town's stock slots are updated and sent, and the game speed is set to 2. |  |
| Game started |  | final | The overlay is shown again. For a mission index 0 to 5 the mission briefing is displayed first, on the host as on every other client. The player is in the game. |  |
| Start failed |  | final | The caller gets 1 or 2 and the network game does not start. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Wait for role | step | `sync_flags == 0` | Wait for role | The server has not sent the start command yet. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_StartNetworkGame.c:84` |
| 1 | Wait for role | step | `sync_flags & 1` | Upload savegame | This client is the host and must provide the world. |  | `d2_ShowNetworkLoadStatus` | `ls_StartNetworkGame.c:88` |
| 2 | Wait for role | step |  | Download and load | This client joins and only receives the world. | `is_host = 0` | `d2_ShowNetworkLoadStatus` | `ls_StartNetworkGame.c:97` |
| 3 | Upload savegame | step | `!send_ok` | Start failed | The start savegame could not be opened or read. | `ret = 1` | `ls_SendGame` | `ls_StartNetworkGame.c:93` |
| 4 | Upload savegame | step |  | Download and load | The upload is queued completely. The host now receives the same data back like every other client. | `is_host = sync_flags & 1` | `ls_SendGame` `d2_ShowNetworkLoadStatus` | `ls_StartNetworkGame.c:97` |
| 5 | Download and load | step | `!load_ok` | Start failed | The received savegame could not be loaded. | `ret = 2` | `ls_WaitAndLoadNetSave` | `ls_StartNetworkGame.c:99` |
| 6 | Download and load | step |  | Loading screen | The world is loaded on this client. |  | `ls_WaitAndLoadNetSave` | `ls_StartNetworkGame.c:102` |
| 7 | Loading screen | step |  | Request player character | The backdrop is on screen and the player setup is saved for the next session. |  | `d3_LoadScene` `WritePrivateProfileStringA` `d2_SetBackdropResource` `d2_RenderAndPresentFrame` | `ls_StartNetworkGame.c:109` |
| 8 | Request player character | step | `ticket == -1` | Request player character | The request could not be queued and is tried again. |  | `cm_SendAllocClientSpieler` `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_StartNetworkGame.c:137` |
| 9 | Request player character | step |  | Wait for player character | The request for the player character is on its way. |  | `cm_RequestSysMessage` `cm_SendAllocClientSpieler` | `ls_StartNetworkGame.c:122` |
| 10 | Wait for player character | step | `!alloc_done` | Wait for player character | The server has not answered yet. |  | `cm_GetCommandStatus` `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_StartNetworkGame.c:152` |
| 11 | Wait for player character | step |  | Wait for mission | The player character exists. The host announces the mission setting and the random seed. |  | `cm_GetCommandResult` `cm_RequestSysMessage` | `ls_StartNetworkGame.c:156` |
| 12 | Wait for mission | step | `mission == 0xfe` | Wait for mission | The mission announcement has not arrived. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_StartNetworkGame.c:165` |
| 13 | Wait for mission | step | `mission != 0xff` | Mission job and start money | A mission is set: the player character gets a mission job. |  | `timeGetTime` `gm_AllocRandomMissionJob` | `ls_StartNetworkGame.c:169` |
| 14 | Wait for mission | step |  | Mission job and start money | No mission (0xff, which the host itself announces): no mission job. |  |  | `ls_StartNetworkGame.c:169` |
| 15 | Mission job and start money | step | `cheat_money` | Wait for go | The cheat start flag is set: the dynasty is given 500000 units. |  | `cm_RequestMoveCredits` `gm_ConvertUnitsToAmount` | `ls_StartNetworkGame.c:175` |
| 16 | Mission job and start money | step |  | Wait for go | Normal start: the dynasty is given 2000 units. |  | `cm_RequestMoveCredits` `gm_ConvertUnitsToAmount` | `ls_StartNetworkGame.c:184` |
| 17 | Wait for go | step | `(sync_flags & 4) == 0` | Wait for go | Other players are still being allocated. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_StartNetworkGame.c:191` |
| 18 | Wait for go | step | `is_host` | First sync | The server released the start; the host initializes the active town's city and trade state. |  | `d2_ShowNetworkLoadStatus` `gm_InitCityAndTradeState` | `ls_StartNetworkGame.c:195` |
| 19 | Wait for go | step |  | First sync | The server released the start; a joining client goes straight to the sync point. |  |  | `ls_StartNetworkGame.c:199` |
| 20 | First sync | step | `!synced` | First sync | Not every client reached the sync point. After 1500 ms a wait message appears. |  | `sv_WaitForNetworkSync` | `ls_StartNetworkGame.c:199` |
| 21 | First sync | step |  | Local data and second sync | All clients are at the same point and build their local data. |  | `d2_ShowNetworkLoadStatus` `init_LocalData` | `ls_StartNetworkGame.c:200` |
| 22 | Local data and second sync | step | `!synced` | Local data and second sync | Not every client finished its local data. |  | `sv_WaitForNetworkSync` | `ls_StartNetworkGame.c:202` |
| 23 | Local data and second sync | step |  | Host stocks the markets | All clients are ready to play. |  |  | `ls_StartNetworkGame.c:203` |
| 24 | Host stocks the markets | automatic | `is_host` | Game started | The host fills the markets for everybody and sets the game speed to 2, then shows the mission briefing when the mission index is 0 to 5. | `ret = 0` | `gm_RestockTownMarket` `gm_UpdateMarketStockSlots` `cm_SendRandomMarktSlotDelta` `cm_SetGameSpeedSetting` `d2_ShowMissionForEntity` | `ls_StartNetworkGame.c:203` |
| 25 | Host stocks the markets | automatic |  | Game started | A joining client has nothing more to prepare and shows the mission briefing when the mission index is 0 to 5. | `ret = 0` | `d2_ShowMissionForEntity` | `ls_StartNetworkGame.c:218` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Loop pass or next call | One pass of the current wait loop (main_PumpWindowMessages, cm_StepCommandQueue) or the next statement group. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sync_flags` | input | int | 0 | 0..31 | nt_NetSyncFlags. Mask 1: this client is the host and uploads the savegame (the server's role command carries 9 for the host, 2 for the others). Mask 4: the server sent the go command. |
| `send_ok` | input | bool | 1 |  | ls_SendGame returned non zero. |
| `load_ok` | input | bool | 1 |  | ls_WaitAndLoadNetSave returned non zero. |
| `ticket` | input | int | 1 | -1..1 | Result of cm_SendAllocClientSpieler. -1 means the request could not be queued yet. |
| `alloc_done` | input | bool | 1 |  | cm_GetCommandStatus(ticket) is not 0. |
| `mission` | input | int | 255 | 254 = not yet announced, 255 = no mission | gm_SelectedMissionIndex (signed char, compared as an unsigned byte). Values 0 to 5 show a mission briefing at the end; any value other than 0xff also gives the player a mission job. |
| `cheat_money` | input | bool | 0 |  | main_PostInitMenuFlag is not 0. |
| `synced` | input | bool | 1 |  | The sync system message was answered (cm_GetCommandStatus in sv_WaitForNetworkSync). |
| `is_host` | internal | bool | 0 |  | Local is_host, mask 1 of nt_NetSyncFlags sampled after the upload. |
| `ret` | output | int | 0 | 0 = game started, 1 = upload failed, 2 = download or load failed | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_StartNetworkGame` | C source | RELOC | GOLD `0x00510e80` | [`ls_StartNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_StartNetworkGame.c) |
| `ls_StartNetworkGame` | native disassembly | RELOC | GOLDTL `0x005145a0` | [`ls_StartNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_StartNetworkGame.c) |
| `sv_WaitForNetworkSync` | C source | RELOC | GOLDTL `0x00535770` | [`sv_WaitForNetworkSync.c`](../../../../src/Develop/DieGildeAddOn/game/sv_WaitForNetworkSync.c) |

## Sub-machines

- [Client network sync flags (nt_NetSyncFlags)](ls-net-sync-flags.md): A bit set on the client that the server controls with commands. During a network start it tells the client its role and when to go. During play one bit says whether this client is the first in the server's list at the last round end.
- [ls_SendGame: host uploads the savegame](ls-send-game.md): The host client reads a savegame file into memory, announces its size rounded up to the next multiple of 128 and queues it in 128 byte chunks for the server, pumping the command queue between chunks. It returns when the client packet queue is empty.

## Notes

- Evidence: the C body is byte verified for GOLD (0x00510e80, RELOC). GOLDTL (0x005145a0) and GOLDDETL (0x004ff040), both SIZE_MISMATCH with the same 1149 byte length, were disassembled and compared with GOLD instruction by instruction: all 335 instructions agree in opcode and every non-address operand, including call arguments and branch conditions; only absolute addresses differ, and GOLDDETL adds 3 bytes of trailing nop padding.
- The server side of these waits: command 4 with payload 9 or 2 (server.c:418) sets the role bits, command 4 with payload 4 (server.c:646) sets the go bit. See server-main-thread-phases.
- System message meanings read in the client handler: 6 stores one byte in a global (command.c:5726), 9 stores the mission index byte and a dword (command.c:5739). That the byte of message 6 is the player count follows from the sender (ls_StartNetworkGame.c:123).
- Status text ids 7348 to 7352 index txt_TextEntries. Their wording was read from the game's text data (keys _OPTIONEN_NETZWERK_STATUS_SEND, _RECIEVE, _INIT, _INIT_LOCAL and _WAIT_CLIENTS). The English 7352 has no format field, so the player count passed by sprintf is not shown.

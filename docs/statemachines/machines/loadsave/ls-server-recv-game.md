# srv_RecvGame: server loads the uploaded savegame

Generated from [`data/loadsave/ls-server-recv-game.json`](../../data/loadsave/ls-server-recv-game.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md)

The server parses the savegame the host uploaded into srv_DownloadState. It reads the same blocks as the client up to the Aemter and then turns saved ids into pointers. It reads no scene and no client only blocks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-server-recv-game)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 14 | 23 | `position in srv_RecvGame` |

Reviewed: a second reader compared every transition with the code.

![srv_RecvGame: server loads the uploaded savegame](../../svg/loadsave/ls-server-recv-game.svg)

```mermaid
stateDiagram-v2
    state "Waiting for upload" as s0
    state "Header" as s1
    state "Header check" as s2
    state "Counters and clock" as s3
    state "Objects" as s4
    state "Buildings" as s5
    state "Dynasties" as s6
    state "Players" as s7
    state "Players become computer controlled" as s8
    state "Towns" as s9
    state "Aemter" as s10
    state "Ids to pointers" as s11
    state "World loaded" as s12
    state "Load failed" as s13
    [*] --> s0
    s0 --> s13: call [!open_ok]
    s0 --> s1: call
    s1 --> s2: step
    s2 --> s13: [!server_flag || version ＞ 0x1005a || version ＜ …]
    s2 --> s3
    s3 --> s13: step [!ok]
    s3 --> s4: step
    s4 --> s13: step [!ok]
    s4 --> s5: step
    s5 --> s13: step [!ok]
    s5 --> s6: step
    s6 --> s13: step [!ok]
    s6 --> s7: step
    s7 --> s13: step [!ok]
    s7 --> s8: step
    s8 --> s9: step
    s9 --> s13: step [!ok]
    s9 --> s11: step [version ＜ 0x10045]
    s9 --> s10: step
    s10 --> s13: step [!ok]
    s10 --> s11: step
    s11 --> s13: step [!ok]
    s11 --> s12: step
    s12 --> [*]
    s13 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for upload |  | initial | The server has no world yet. |  |
| Header |  | normal | The download buffer is opened as a compressed stream and the save header is read into g_save_info. |  |
| Header check |  | choice | Only server saves of a supported version are accepted. |  |
| Counters and clock |  | normal | Next object id, next action chain id, the game clock, the active town, the city entity id and three family and character counters are read. Then the saved dynasty field, the session state and, by version, the cutscene and crime id counters. |  |
| Objects |  | normal | The Objekte (item instances) are read. |  |
| Buildings |  | normal | The Gebaeude (buildings) are read. |  |
| Dynasties |  | normal | The dynasty records are read. |  |
| Players |  | normal | The character records are read. |  |
| Players become computer controlled |  | normal | Every used entity slot of kind 6 is changed to kind 5. Kind 6 marks a human player in ls_SaveNetworkGame's player count, so loaded human players start without a client until one allocates them. The names of the kinds are not in the code. |  |
| Towns |  | normal | Town data and markets are read. |  |
| Aemter |  | normal | The Aemter (public offices) are read. Only files from version 0x10045 on have them at this position. |  |
| Ids to pointers |  | normal | The loaded people, buildings and objects are linked to each other again, because the file names them only by id. ls_ID2Ptr resolves the city entity, the duelist items, two entity references per character and links every object to its owner. |  |
| World loaded |  | final | The server holds the world and can relay the raw save to the other clients. |  |
| Load failed |  | final | 0 is returned. ServerMainThread does not check it and goes on to the send phase. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for upload | call | `!open_ok` | Load failed | Log "ls_RecvGame(): Can't open File". The upload is empty or not a valid stream. | `ret = 0` | `vfs_OpenStream` `m_FreeTracked` | `srv_RecvGame:12` |
| 1 | Waiting for upload | call |  | Header | The uploaded bytes are opened for reading. |  | `vfs_OpenStream` | `srv_RecvGame:7` |
| 2 | Header | step |  | Header check | The header is read. Its result is not tested. |  | `ls_LoadSavegameHeader` | `srv_RecvGame:25` |
| 3 | Header check | automatic | `!server_flag \|\| version > 0x1005a \|\| version < 0x10013` | Load failed | Log "srv_RecvGame(): Can't load Counter". The host sent a normal single player save or a file from another game version. | `ret = 0` | `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:26` |
| 4 | Header check | automatic |  | Counters and clock | The file is a server save of a supported version. |  |  | `srv_RecvGame:39` |
| 5 | Counters and clock | step | `!ok` | Load failed | Log "srv_RecvGame(): Can't load Counter". One of the eight checked counter reads failed. | `ret = 0` | `ls_ReadVfsDataChecked` `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:48` |
| 6 | Counters and clock | step |  | Objects | The counters are set. The crime id counter defaults to 1000000 below version 0x1003d. |  | `ls_ReadVfsDataChecked` | `srv_RecvGame:62` |
| 7 | Objects | step | `!ok` | Load failed | Log "srv_RecvGame(): Can't load Objects". The server world stays incomplete. | `ret = 0` | `ls_LoadExistingEntities` `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:74` |
| 8 | Objects | step |  | Buildings | The block was read and the next one follows. |  | `ls_LoadExistingEntities` | `srv_RecvGame:73` |
| 9 | Buildings | step | `!ok` | Load failed | Log "LoadGame(): Can't load Buildings". The server world stays incomplete. | `ret = 0` | `ls_LoadBuildingEntityState` `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:89` |
| 10 | Buildings | step |  | Dynasties | The block was read and the next one follows. |  | `ls_LoadBuildingEntityState` | `srv_RecvGame:88` |
| 11 | Dynasties | step | `!ok` | Load failed | Log "srv_RecvGame(): Can't load Dynasties". The server world stays incomplete. | `ret = 0` | `ls_LoadDynamicEntities` `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:104` |
| 12 | Dynasties | step |  | Players | The block was read and the next one follows. |  | `ls_LoadDynamicEntities` | `srv_RecvGame:103` |
| 13 | Players | step | `!ok` | Load failed | Log "srv_RecvGame(): Can't load Players". The server world stays incomplete. | `ret = 0` | `ls_LoadEntities` `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:119` |
| 14 | Players | step |  | Players become computer controlled | The block was read and the next one follows. |  | `ls_LoadEntities` | `srv_RecvGame:118` |
| 15 | Players become computer controlled | step |  | Towns | All loaded human player slots are handed to the computer. |  |  | `srv_RecvGame:133` |
| 16 | Towns | step | `!ok` | Load failed | Log "srv_RecvGame(): Can't load Towns". | `ret = 0` | `ls_LoadTownData` `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:141` |
| 17 | Towns | step | `version < 0x10045` | Ids to pointers | Older files have no Aemter block at this position, so the server keeps its initial offices. |  | `ls_LoadTownData` | `srv_RecvGame:155` |
| 18 | Towns | step |  | Aemter | The server knows the towns and reads the Aemter (public offices) next. |  | `ls_LoadTownData` | `srv_RecvGame:140` |
| 19 | Aemter | step | `!ok` | Load failed | Log "srv_RecvGame(): Can't load Aemter". This path does not free g_recv_game_buffer. | `ret = 0` | `amt_fio_LoadAemter` `CloseVfsStream` | `srv_RecvGame:157` |
| 20 | Aemter | step |  | Ids to pointers | The offices and their holders are read. |  | `amt_fio_LoadAemter` | `srv_RecvGame:156` |
| 21 | Ids to pointers | step | `!ok` | Load failed | Log "srv_RecvGame(): Can't convert IDs to Pointers". The city entity id was not found (log "ls_ID2Ptr(): Stadtspieler Id not found"). | `ret = 0` | `ls_ID2Ptr` `CloseVfsStream` `m_FreeTracked` | `srv_RecvGame:171` |
| 22 | Ids to pointers | step |  | World loaded | The world is linked and the stream is closed. | `ret = 1` | `ls_ID2Ptr` `CloseVfsStream` | `srv_RecvGame:181` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | srv_RecvGame() | ServerMainThread calls it after the receive loop (ServerMainThread:251). |
| `step` | Next block | The next loader function runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open_ok` | input | bool | 1 |  | vfs_OpenStream on the download buffer returned a stream. |
| `ok` | input | bool | 1 |  | The loader called in the current step returned non zero. |
| `version` | input | int | 65626 | 65536..65632 | g_save_info[0], the save format version. Accepted range 0x10013 to 0x1005a. |
| `server_flag` | input | bool | 1 |  | g_save_info[1] & 2: the file was written as a server save. |
| `ret` | output | int | 0 | 0 = failed, 1 = loaded | Return value. ServerMainThread ignores it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_RecvGame` | C source | EXACT | SERVER `0x10014260` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |
| `ls_ID2Ptr` | C source | EXACT | SERVER `0x10014070` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |
| `ls_LoadSavegameHeader` | C source | RELOC | SERVER `0x10012470` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- The failure paths free g_recv_game_buffer (0x101de560), not srv_DownloadState.buffer. ServerMainThread frees the download buffer later (ServerMainThread:345).
- ls_ID2Ptr logs "ls_ID2Ptr(): Houston, wir haben ein Problem..." for an object whose owner id cannot be resolved and continues (ls_ID2Ptr:68).
- SERVERDE 0x10012f20 has no log calls (srv_RecvGame:12). Its status is RELOC.
- The client counterpart for a joining player is ls_WaitAndLoadNetSave (src/Develop/DieGildeAddOn/loadsave/loadsave.c), which reads the same blocks from cm_LoadBuf and belongs to the runtime slice.

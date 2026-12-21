# Network save game load

Generated from [`data/runtime/runtime-ls-net-save-load.json`](../../data/runtime/runtime-ls-net-save-load.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

ls_WaitAndLoadNetSave is the client side of joining a multiplayer game. It waits until the save game sent by the host has arrived completely in cm_LoadBuf, opens that buffer as a memory stream and reads the game state block by block in a fixed order. Any block that fails ends the load. The file sits under Units/vfs by address, it is save game code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-ls-net-save-load)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 15 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![Network save game load](../../svg/runtime/runtime-ls-net-save-load.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No load requested" as s0
    state "Waiting for the save data" as s1
    state "Open the buffer as a stream" as s2
    state "Check the save header" as s3
    state "Read global counters" as s4
    state "Load existing entities" as s5
    state "Load building state" as s6
    state "Load dynamic entities" as s7
    state "Load entity records" as s8
    state "Load town data" as s9
    state "Load offices" as s10
    state "Load scene and terrain" as s11
    state "Rebuild references" as s12
    state "Save loaded" as s13
    state "Load failed" as s14
    [*] --> s0
    s0 --> s1: load
    s1 --> s1: pump [!buffer_complete]
    s1 --> s2: pump
    s2 --> s14: [fail_at == 1]
    s2 --> s3
    s3 --> s14: [fail_at == 2 || version ＞ 0x1005a]
    s3 --> s4
    s4 --> s14: [fail_at == 3]
    s4 --> s5
    s5 --> s14: [fail_at == 4]
    s5 --> s6
    s6 --> s14: [fail_at == 5]
    s6 --> s7
    s7 --> s14: [fail_at == 6]
    s7 --> s8
    s8 --> s14: [fail_at == 7]
    s8 --> s9
    s9 --> s14: [fail_at == 8]
    s9 --> s10
    s10 --> s14: [version ≥ 0x10045 && fail_at == 9]
    s10 --> s11
    s11 --> s14: [has_scene && fail_at == 10]
    s11 --> s12
    s12 --> s14: [fail_at == 11]
    s12 --> s13
    s13 --> [*]
    s14 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No load requested |  | initial | The client is not loading a network save. |  |
| Waiting for the save data |  | normal | The host sends the save in pieces. The client keeps its window responsive and steps the command queue until the whole buffer has arrived. |  |
| Open the buffer as a stream |  | choice | The received buffer is wrapped as a memory stream in "rb" mode, which also unpacks gzip data. |  |
| Check the save header |  | choice | The header carries the save version and option bits. |  |
| Read global counters |  | choice | The next entity id, the event serial, the game time, the active town, the city entity, the dynasty counter, the human family count and the entity count are read. |  |
| Load existing entities |  | choice | Entity slots that already exist on this client are matched with the save (ls_LoadExistingEntities). |  |
| Load building state |  | choice | The state of the Gebaeude (buildings) is read (ls_LoadClientBuildingEntityState). |  |
| Load dynamic entities |  | choice | Entities that are created at run time are read (ls_LoadDynamicEntities). |  |
| Load entity records |  | choice | The entity records themselves are read (ls_LoadEntities). Afterwards every used slot of kind 6 (the local human player) is set back to kind 5 (computer dynasty). |  |
| Load town data |  | choice | The data of the town is read (ls_LoadTownData). |  |
| Load offices |  | choice | The Aemter (public offices) are read for saves of version 0x10045 or later (amt_fio_LoadAemter). |  |
| Load scene and terrain |  | choice | The 3D scene and terrain are read unless header flag mask 4 says the save has none (d3_LoadSceneAndTerrain). |  |
| Rebuild references |  | choice | Pointers between the loaded objects are rebuilt from their ids (gm_RebuildLoadedReferences). |  |
| Save loaded |  | final | The client holds the same game state as the host. Stream and buffer are released and the function returns 1. |  |
| Load failed |  | final | The stream is closed, the buffer freed and the function returns 0. The client cannot join the game. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No load requested | load |  | Waiting for the save data | The client was told to load the game state from the host. | `ret = 0` |  | `ls_WaitAndLoadNetSave.c:53` |
| 1 | Waiting for the save data | pump | `!buffer_complete` | Waiting for the save data | Not all bytes are there yet. Window messages and network commands are processed and the loop continues. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_WaitAndLoadNetSave.c:54` |
| 2 | Waiting for the save data | pump |  | Open the buffer as a stream | The buffer exists and its fill offset has reached its size. |  |  | `ls_WaitAndLoadNetSave.c:57` |
| 3 | Open the buffer as a stream | automatic | `fail_at == 1` | Load failed | The buffer cannot be opened as a stream, for example when its gzip header is damaged. |  | `vfs_OpenStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:59` |
| 4 | Open the buffer as a stream | automatic |  | Check the save header | The stream is open and the header is read. |  | `vfs_OpenStream` `ls_LoadSavegameHeader` | `ls_WaitAndLoadNetSave.c:64` |
| 5 | Check the save header | automatic | `fail_at == 2 \|\| version > 0x1005a` | Load failed | Header flag mask 2 is missing or the save was written by a newer game version than 0x1005a. The save is refused. |  | `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:66` |
| 6 | Check the save header | automatic |  | Read global counters | The save sent by the host carries header flag mask 2 and is not from a newer version, so its content is read. What mask 2 stands for is not established here; ls_SaveNetworkGame sets it in the .SRV copy (flags 6) and not in the .SAV copy (flags 5). |  |  | `ls_WaitAndLoadNetSave.c:71` |
| 7 | Read global counters | automatic | `fail_at == 3` | Load failed | The save data ends inside the global counters. |  | `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:79` |
| 8 | Read global counters | automatic |  | Load existing entities | The counters are in place. The sync time is set to the loaded game time; saves from version 0x10030 also carry the next cutscene id and from 0x1003d the last crime id (older saves start it at 1000000). |  |  | `ls_WaitAndLoadNetSave.c:96` |
| 9 | Load existing entities | automatic | `fail_at == 4` | Load failed | The existing entity block cannot be read. |  | `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:97` |
| 10 | Load existing entities | automatic |  | Load building state | Existing entities are matched. |  |  | `ls_WaitAndLoadNetSave.c:102` |
| 11 | Load building state | automatic | `fail_at == 5` | Load failed | The building block cannot be read. |  | `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:103` |
| 12 | Load building state | automatic |  | Load dynamic entities | The buildings are known. Next come the records created while playing. |  |  | `ls_WaitAndLoadNetSave.c:108` |
| 13 | Load dynamic entities | automatic | `fail_at == 6` | Load failed | The dynamic entity block cannot be read. |  | `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:109` |
| 14 | Load dynamic entities | automatic |  | Load entity records | Dynamic entities are loaded. |  |  | `ls_WaitAndLoadNetSave.c:114` |
| 15 | Load entity records | automatic | `fail_at == 7` | Load failed | The entity records cannot be read. |  | `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:115` |
| 16 | Load entity records | automatic |  | Load town data | Entity records are loaded and the local human player records (kind 6) were turned into computer dynasty records (kind 5). |  |  | `ls_WaitAndLoadNetSave.c:126` |
| 17 | Load town data | automatic | `fail_at == 8` | Load failed | The town block cannot be read. |  | `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:127` |
| 18 | Load town data | automatic |  | Load offices | The town is known. Next come the Aemter (public offices). |  |  | `ls_WaitAndLoadNetSave.c:132` |
| 19 | Load offices | automatic | `version >= 0x10045 && fail_at == 9` | Load failed | The office block cannot be read. |  | `amt_fio_LoadAemter` `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:133` |
| 20 | Load offices | automatic |  | Load scene and terrain | Offices are loaded, or the save is older than version 0x10045 and has none. |  |  | `ls_WaitAndLoadNetSave.c:138` |
| 21 | Load scene and terrain | automatic | `has_scene && fail_at == 10` | Load failed | The scene block cannot be read. |  | `d3_LoadSceneAndTerrain` `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:139` |
| 22 | Load scene and terrain | automatic |  | Rebuild references | Scene and terrain are loaded, or the save carries none. |  |  | `ls_WaitAndLoadNetSave.c:144` |
| 23 | Rebuild references | automatic | `fail_at == 11` | Load failed | An id in the save points at an object that does not exist. |  | `gm_RebuildLoadedReferences` `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:145` |
| 24 | Rebuild references | automatic |  | Save loaded | Everything is linked. The multiplayer game can start on this client. | `ret = 1` | `gm_RebuildLoadedReferences` `CloseVfsStream` `m_FreeTracked` | `ls_WaitAndLoadNetSave.c:150` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | ls_WaitAndLoadNetSave() | The client starts to take over the host's game state. |
| `pump` | Wait loop turn | One turn of the wait loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `buffer_complete` | input | bool | 0 |  | cm_LoadBuf is set and cm_LoadBufOffset has reached cm_LoadBufSize. |
| `fail_at` | input | int | 0 | 0 = none, 1 = stream open, 2 = header flag, 3 = global counters, 4 = existing entities, 5 = building state, 6 = dynamic entities, 7 = entity records, 8 = town data, 9 = offices, 10 = scene and terrain, 11 = reference rebuild | Which step fails in this run. |
| `version` | input | int | 65626 |  | Save version from the header (hdr[0], also ls_SaveVersion). |
| `has_scene` | input | bool | 1 |  | Header flag mask 4 is clear, so the save contains scene and terrain. |
| `ret` | output | int | 0 |  | 1 when the game state was loaded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_WaitAndLoadNetSave` | C source | RELOC | GOLDTL `0x00525b40` | [`ls_WaitAndLoadNetSave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_WaitAndLoadNetSave.c) |

## Notes

- Every failure path runs the same three steps: CloseVfsStream, m_FreeTracked(cm_LoadBuf), cm_LoadBuf = 0, return 0. The stream open failure skips the close.
- The return value of ls_LoadSavegameHeader is not checked (ls_WaitAndLoadNetSave.c:64). gm_CityEntity is cleared before it (ls_WaitAndLoadNetSave.c:63) and stays 0 when the header check fails.
- The wait loop has no timeout. If the host never completes the transfer the client stays in it.
- The reads at ls_WaitAndLoadNetSave.c:85 to ls_WaitAndLoadNetSave.c:91 (an unnamed dword, 0x18 bytes of AI turn state, cutscene id, crime id) are not checked for failure.
- The state is the person kind byte +0x02: 5 is a computer dynasty, 6 the local human player, 7 another human player (see entity-kind-lifecycle). Which record is made kind 6 again after the load was not traced here.
- GOLD 0x00520bb0 and GOLDDETL 0x0050ee10 are built from the same source text (status RELOC in all three targets).

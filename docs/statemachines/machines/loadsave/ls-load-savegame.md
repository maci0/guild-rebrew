# ls_LoadSavegame read sequence

Generated from [`data/loadsave/ls-load-savegame.json`](../../data/loadsave/ls-load-savegame.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md)

Loads a savegame file into the running client. The world is cleared first, then the blocks are read in the order ls_SaveGame wrote them. The save format version decides which blocks exist. A file with header flag 2 ends after the scene. Any failing block closes the file and returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-load-savegame)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 34 | 71 | `position in ls_LoadSavegame; save version from the header` |

Reviewed: a second reader compared every transition with the code.

![ls_LoadSavegame read sequence](../../svg/loadsave/ls-load-savegame.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not loading" as s0
    state "Clear world, read header" as s1
    state "Version check" as s2
    state "Counters and clock" as s3
    state "Objects" as s4
    state "Buildings" as s5
    state "Dynasties" as s6
    state "Characters" as s7
    state "Towns" as s8
    state "Aemter (new position)" as s9
    state "Scene and terrain" as s10
    state "Short server save?" as s11
    state "Aemter (old position)" as s12
    state "Crime records" as s13
    state "Relation matrices" as s14
    state "Statistics and crime grid" as s15
    state "Avatar states" as s16
    state "Actions and events" as s17
    state "Cutscenes" as s18
    state "History" as s19
    state "Command queue" as s20
    state "Tab and weather state" as s21
    state "Rebuild references" as s22
    state "Figures" as s23
    state "Mission jobs" as s24
    state "Camera bookmarks" as s25
    state "Production settings" as s26
    state "Alchemy draw slots" as s27
    state "High office targets" as s28
    state "Route points" as s29
    state "Loaded" as s30
    state "Short save loaded" as s31
    state "Load failed" as s32
    state "Load failed after rebuild" as s33
    [*] --> s0
    s0 --> s32: call [!open_ok]
    s0 --> s1: call
    s1 --> s32: step [!ok]
    s1 --> s2: step
    s2 --> s32: [version ＞ 0x1005a || version ＜ 0x10026]
    s2 --> s3
    s3 --> s32: step [!ok]
    s3 --> s4: step
    s4 --> s32: step [!ok]
    s4 --> s5: step
    s5 --> s32: step [!ok]
    s5 --> s6: step
    s6 --> s32: step [!ok]
    s6 --> s7: step
    s7 --> s32: step [!ok]
    s7 --> s8: step
    s8 --> s32: step [!ok]
    s8 --> s9: step
    s9 --> s10: step [version ＜ 0x10045]
    s9 --> s32: step [!ok]
    s9 --> s10: step
    s10 --> s32: step [!ok]
    s10 --> s11: step
    s11 --> s32: [net_flag && !ok]
    s11 --> s31: [net_flag]
    s11 --> s12
    s12 --> s13: step [version ≥ 0x10045]
    s12 --> s32: step [!ok]
    s12 --> s13: step
    s13 --> s32: step [!ok]
    s13 --> s14: step
    s14 --> s15: step [version ＜ 0x10016]
    s14 --> s32: step [!ok]
    s14 --> s15: step
    s15 --> s32: step [!ok]
    s15 --> s16: step
    s16 --> s17: step [version ＜ 0x1002a]
    s16 --> s32: step [!ok]
    s16 --> s17: step
    s17 --> s32: step [!ok]
    s17 --> s18: step
    s18 --> s32: step [!ok]
    s18 --> s19: step
    s19 --> s32: step [!ok]
    s19 --> s20: step
    s20 --> s32: step [!ok]
    s20 --> s21: step
    s21 --> s22: step [version ＜ 0x1002e]
    s21 --> s32: step [!ok]
    s21 --> s22: step
    s22 --> s32: step [!ok]
    s22 --> s23: step
    s23 --> s33: step [!ok]
    s23 --> s24: step
    s24 --> s33: step [!ok]
    s24 --> s25: step
    s25 --> s26: step [version ＜ 0x10029]
    s25 --> s33: step [!ok]
    s25 --> s26: step
    s26 --> s27: step [version ＜ 0x10047]
    s26 --> s33: step [!ok]
    s26 --> s27: step
    s27 --> s28: step [version ＜ 0x10049]
    s27 --> s33: step [!ok]
    s27 --> s28: step
    s28 --> s29: step [version ＜ 0x10052]
    s28 --> s33: step [!ok]
    s28 --> s29: step
    s29 --> s30: step [version ＜ 0x10053]
    s29 --> s33: step [!ok]
    s29 --> s30: step
    s30 --> [*]
    s31 --> [*]
    s32 --> [*]
    s33 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not loading |  | initial | The current game, if any, is still intact. |  |
| Clear world, read header |  | normal | All players and characters are removed, the scene contexts are cleared and the file header is read. | [ls_LoadSavegameHeader](ls-load-savegame-header.md) |
| Version check |  | choice | Files from versions outside 0x10026 to 0x1005a are refused. |  |
| Counters and clock |  | normal | The id counters and the game clock are read, from version 0x10022 one more dword, then 0x18 bytes of session state. The clock is copied to the sync clock. For a file without header flag 2 the header dword +0x98 is copied to g_6f23fc. |  |
| Objects |  | normal | The Objekte (item instances) are read. |  |
| Buildings |  | normal | The Gebaeude (buildings) are read. A saved building state above 4 is replaced by 2. |  |
| Dynasties |  | normal | The dynasty records are read. |  |
| Characters |  | normal | The character records are read. |  |
| Towns |  | normal | Town data and markets are read. |  |
| Aemter (new position) |  | normal | Saves from version 0x10045 on keep the Aemter (public offices) before the scene. |  |
| Scene and terrain |  | normal | The 3D town scene is rebuilt from the file. |  |
| Short server save? |  | choice | A file written with flag 2 holds nothing after the scene. |  |
| Aemter (old position) |  | normal | Older saves keep the Aemter after the scene. |  |
| Crime records |  | normal | Known crimes and evidence links are read. Unused records are reset. |  |
| Relation matrices |  | normal | The relationship tables are read. |  |
| Statistics and crime grid |  | normal | City statistics and the crime map are read. |  |
| Avatar states |  | normal | The use state of the preset characters is read. | [Preset character slot state on load](ls-avatar-slot-restore.md) |
| Actions and events |  | normal | Pending actions and scheduled events are read. |  |
| Cutscenes |  | normal | Running and queued cutscenes are read. |  |
| History |  | normal | The chronicle state is read. |  |
| Command queue |  | normal | Queued commands are read. |  |
| Tab and weather state |  | normal | Weather and the cannon tower slots are read (ls_LoadRenderSlots). |  |
| Rebuild references |  | normal | Saved ids are turned back into pointers and the world scene and its quadtree are rebuilt. |  |
| Figures |  | normal | The walking figures are read and placed in the rebuilt scene. |  |
| Mission jobs |  | normal | Mission goals are read. |  |
| Camera bookmarks |  | normal | Stored camera positions are read. |  |
| Production settings |  | normal | Workshop production orders are read. |  |
| Alchemy draw slots |  | normal | The alchemy slot state is read. |  |
| High office targets |  | normal | Targets of the highest offices are read. |  |
| Route points |  | normal | Trade routes are read. |  |
| Loaded |  | final | The file is closed, building pennants and the scene are refreshed and the save title becomes the current title. The player is back in the saved game. |  |
| Short save loaded |  | final | A server save was loaded up to the scene and the references were rebuilt. |  |
| Load failed |  | final | The file was closed and 0 returned. The old world is already gone, so the caller must not continue the game. |  |
| Load failed after rebuild |  | final | As failed, and the buffer g_f31140 is freed and cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not loading | call | `!open_ok` | Load failed | The file cannot be opened. Nothing was changed yet. | `ret = 0` | `vfs_Tfopen` | `ls_LoadSavegame.c:84` |
| 1 | Not loading | call |  | Clear world, read header | The running world is thrown away to make room for the saved one. |  | `gm_KillAllSpieler` `ch_ClearCharacters` `d3_ClearAllSceneContexts` | `ls_LoadSavegame.c:87` |
| 2 | Clear world, read header | step | `!ok` | Load failed | The header is damaged or from a version below 0x10025. | `ret = 0` | `ls_LoadSavegameHeader` `CloseVfsStream` | `ls_LoadSavegame.c:93` |
| 3 | Clear world, read header | step |  | Version check | The savegame's header was read, so its version can be checked. |  | `ls_LoadSavegameHeader` | `ls_LoadSavegame.c:97` |
| 4 | Version check | automatic | `version > 0x1005a \|\| version < 0x10026` | Load failed | The file comes from a newer or a too old game version. | `ret = 0` | `CloseVfsStream` | `ls_LoadSavegame.c:97` |
| 5 | Version check | automatic |  | Counters and clock | This version of the game can load the file. |  |  | `ls_LoadSavegame.c:101` |
| 6 | Counters and clock | step | `!ok` | Load failed | One of the first eight counter fields could not be read. | `ret = 0` | `ls_ReadVfsDataChecked` `CloseVfsStream` | `ls_LoadSavegame.c:105` |
| 7 | Counters and clock | step |  | Objects | Counters and clock are set. The cutscene id counter exists from version 0x10030, the crime id counter from 0x1003d (default 1000000). |  | `ls_ReadVfsDataChecked` | `ls_LoadSavegame.c:108` |
| 8 | Objects | step | `!ok` | Load failed | The items cannot be read, so the game does not load. ls_LoadExistingEntities failed and the file is closed. | `ret = 0` | `ls_LoadExistingEntities` `CloseVfsStream` | `ls_LoadSavegame.c:129` |
| 9 | Objects | step |  | Buildings | The block was read and the next one follows. |  | `ls_LoadExistingEntities` | `ls_LoadSavegame.c:128` |
| 10 | Buildings | step | `!ok` | Load failed | The buildings cannot be read, so the game does not load. ls_LoadClientBuildingEntityState failed and the file is closed. | `ret = 0` | `ls_LoadClientBuildingEntityState` `CloseVfsStream` | `ls_LoadSavegame.c:133` |
| 11 | Buildings | step |  | Dynasties | The block was read and the next one follows. |  | `ls_LoadClientBuildingEntityState` | `ls_LoadSavegame.c:132` |
| 12 | Dynasties | step | `!ok` | Load failed | The dynasties cannot be read, so the game does not load. ls_LoadDynamicEntities failed and the file is closed. | `ret = 0` | `ls_LoadDynamicEntities` `CloseVfsStream` | `ls_LoadSavegame.c:137` |
| 13 | Dynasties | step |  | Characters | The block was read and the next one follows. |  | `ls_LoadDynamicEntities` | `ls_LoadSavegame.c:136` |
| 14 | Characters | step | `!ok` | Load failed | The characters cannot be read, so the game does not load. ls_LoadEntities failed and the file is closed. | `ret = 0` | `ls_LoadEntities` `CloseVfsStream` | `ls_LoadSavegame.c:141` |
| 15 | Characters | step |  | Towns | The block was read and the next one follows. |  | `ls_LoadEntities` | `ls_LoadSavegame.c:140` |
| 16 | Towns | step | `!ok` | Load failed | The town and its markets cannot be read, so the game does not load. ls_LoadTownData failed and the file is closed. | `ret = 0` | `ls_LoadTownData` `CloseVfsStream` | `ls_LoadSavegame.c:145` |
| 17 | Towns | step |  | Aemter (new position) | The block was read and the next one follows. |  | `ls_LoadTownData` | `ls_LoadSavegame.c:144` |
| 18 | Aemter (new position) | step | `version < 0x10045` | Scene and terrain | The file is older than version 0x10045 and does not contain this block. |  |  | `ls_LoadSavegame.c:148` |
| 19 | Aemter (new position) | step | `!ok` | Load failed | The Aemter (public offices) of a newer save cannot be read, so the game does not load. amt_fio_LoadAemter failed and the file is closed. | `ret = 0` | `amt_fio_LoadAemter` `CloseVfsStream` | `ls_LoadSavegame.c:149` |
| 20 | Aemter (new position) | step |  | Scene and terrain | The block was read and the next one follows. |  | `amt_fio_LoadAemter` | `ls_LoadSavegame.c:148` |
| 21 | Scene and terrain | step | `!ok` | Load failed | d3_LoadSceneAndTerrain could not read its block. The file is closed and the load fails. | `ret = 0` | `d3_LoadSceneAndTerrain` `CloseVfsStream` | `ls_LoadSavegame.c:153` |
| 22 | Scene and terrain | step |  | Short server save? | The block was read and the next one follows. |  | `d3_LoadSceneAndTerrain` | `ls_LoadSavegame.c:152` |
| 23 | Short server save? | automatic | `net_flag && !ok` | Load failed | The references of the short save could not be rebuilt. | `ret = 0` | `CloseVfsStream` `gm_RebuildLoadedReferences` | `ls_LoadSavegame.c:160` |
| 24 | Short server save? | automatic | `net_flag` | Short save loaded | A server save ends here: the file is closed and saved ids are turned back into pointers. | `ret = 1` | `CloseVfsStream` `gm_RebuildLoadedReferences` | `ls_LoadSavegame.c:156` |
| 25 | Short server save? | automatic |  | Aemter (old position) | A full save continues with the client only blocks. |  |  | `ls_LoadSavegame.c:166` |
| 26 | Aemter (old position) | step | `version >= 0x10045` | Crime records | The file has version 0x10045 or newer and stores this block elsewhere. |  |  | `ls_LoadSavegame.c:166` |
| 27 | Aemter (old position) | step | `!ok` | Load failed | The Aemter (public offices) of an older save cannot be read, so the game does not load. amt_fio_LoadAemter failed and the file is closed. | `ret = 0` | `amt_fio_LoadAemter` `CloseVfsStream` | `ls_LoadSavegame.c:167` |
| 28 | Aemter (old position) | step |  | Crime records | The block was read and the next one follows. |  | `amt_fio_LoadAemter` | `ls_LoadSavegame.c:166` |
| 29 | Crime records | step | `!ok` | Load failed | The known crimes cannot be read, or the block's own version dword is not 0x1d, so the game does not load. ls_LoadCrimeRecords failed and the file is closed. | `ret = 0` | `ls_LoadCrimeRecords` `CloseVfsStream` | `ls_LoadSavegame.c:171` |
| 30 | Crime records | step |  | Relation matrices | The block was read and the next one follows. |  | `ls_LoadCrimeRecords` | `ls_LoadSavegame.c:170` |
| 31 | Relation matrices | step | `version < 0x10016` | Statistics and crime grid | The file is older than version 0x10016 and does not contain this block. |  |  | `ls_LoadSavegame.c:174` |
| 32 | Relation matrices | step | `!ok` | Load failed | The relationships between the characters cannot be read, so the game does not load. ls_LoadGameMatrices failed and the file is closed. | `ret = 0` | `ls_LoadGameMatrices` `CloseVfsStream` | `ls_LoadSavegame.c:175` |
| 33 | Relation matrices | step |  | Statistics and crime grid | The block was read and the next one follows. |  | `ls_LoadGameMatrices` | `ls_LoadSavegame.c:174` |
| 34 | Statistics and crime grid | step | `!ok` | Load failed | The city statistics and the crime map cannot be read, so the game does not load. ls_LoadStatsAndCrimeGrid failed and the file is closed. | `ret = 0` | `ls_LoadStatsAndCrimeGrid` `CloseVfsStream` | `ls_LoadSavegame.c:179` |
| 35 | Statistics and crime grid | step |  | Avatar states | The block was read and the next one follows. |  | `ls_LoadStatsAndCrimeGrid` | `ls_LoadSavegame.c:178` |
| 36 | Avatar states | step | `version < 0x1002a` | Actions and events | The file is older than version 0x1002a and does not contain this block. |  |  | `ls_LoadSavegame.c:182` |
| 37 | Avatar states | step | `!ok` | Load failed | Which preset characters are in use cannot be read, so the game does not load. ls_ReloadAvatarStatesWrapper failed and the file is closed. | `ret = 0` | `ls_ReloadAvatarStatesWrapper` `CloseVfsStream` | `ls_LoadSavegame.c:183` |
| 38 | Avatar states | step |  | Actions and events | The block was read and the next one follows. |  | `ls_ReloadAvatarStatesWrapper` | `ls_LoadSavegame.c:182` |
| 39 | Actions and events | step | `!ok` | Load failed | The pending actions and events cannot be read, so the game does not load. ls_LoadActionsAndEvents failed and the file is closed. | `ret = 0` | `ls_LoadActionsAndEvents` `CloseVfsStream` | `ls_LoadSavegame.c:187` |
| 40 | Actions and events | step |  | Cutscenes | The block was read and the next one follows. |  | `ls_LoadActionsAndEvents` | `ls_LoadSavegame.c:186` |
| 41 | Cutscenes | step | `!ok` | Load failed | The running and queued cutscenes cannot be read, so the game does not load. ls_LoadCutscenes failed and the file is closed. | `ret = 0` | `ls_LoadCutscenes` `CloseVfsStream` | `ls_LoadSavegame.c:191` |
| 42 | Cutscenes | step |  | History | The block was read and the next one follows. |  | `ls_LoadCutscenes` | `ls_LoadSavegame.c:190` |
| 43 | History | step | `!ok` | Load failed | The town chronicle cannot be read, so the game does not load. ls_LoadHistoryState failed and the file is closed. | `ret = 0` | `ls_LoadHistoryState` `CloseVfsStream` | `ls_LoadSavegame.c:195` |
| 44 | History | step |  | Command queue | The block was read and the next one follows. |  | `ls_LoadHistoryState` | `ls_LoadSavegame.c:194` |
| 45 | Command queue | step | `!ok` | Load failed | The command queue could not be read. The file is closed and gm_RebuildLoadedReferences still runs before the load fails. | `ret = 0` | `ls_LoadCommandQueue` `CloseVfsStream` `gm_RebuildLoadedReferences` | `ls_LoadSavegame.c:199` |
| 46 | Command queue | step |  | Tab and weather state | The block was read and the next one follows. |  | `ls_LoadCommandQueue` | `ls_LoadSavegame.c:198` |
| 47 | Tab and weather state | step | `version < 0x1002e` | Rebuild references | The file is older than version 0x1002e and does not contain this block. |  |  | `ls_LoadSavegame.c:203` |
| 48 | Tab and weather state | step | `!ok` | Load failed | The weather and the cannon towers cannot be read, so the game does not load. ls_LoadTabAndWeatherState failed and the file is closed. | `ret = 0` | `ls_LoadTabAndWeatherState` `CloseVfsStream` | `ls_LoadSavegame.c:204` |
| 49 | Tab and weather state | step |  | Rebuild references | The block was read and the next one follows. |  | `ls_LoadTabAndWeatherState` | `ls_LoadSavegame.c:203` |
| 50 | Rebuild references | step | `!ok` | Load failed | A saved id points to nothing, so the world cannot be linked. | `ret = 0` | `gm_RebuildLoadedReferences` `CloseVfsStream` | `ls_LoadSavegame.c:207` |
| 51 | Rebuild references | step |  | Figures | The world is linked and the town scene is built. |  | `gm_RebuildLoadedReferences` `d3_SelectSceneContext` `d3_RebuildWorldScene` `d3_RebuildSceneQuadtree` | `ls_LoadSavegame.c:211` |
| 52 | Figures | step | `!ok` | Load failed after rebuild | The walking figures cannot be read, so the game does not load, although the scene was already rebuilt. ls_LoadCharacter failed and the file is closed. | `ret = 0` | `ls_LoadCharacter` `CloseVfsStream` `m_FreeTracked` | `ls_LoadSavegame.c:215` |
| 53 | Figures | step |  | Mission jobs | The block was read and the next one follows. |  | `ls_LoadCharacter` | `ls_LoadSavegame.c:214` |
| 54 | Mission jobs | step | `!ok` | Load failed after rebuild | The mission goals cannot be read, so the game does not load, although the scene was already rebuilt. ls_LoadMissionJobs failed and the file is closed. | `ret = 0` | `ls_LoadMissionJobs` `CloseVfsStream` `m_FreeTracked` | `ls_LoadSavegame.c:223` |
| 55 | Mission jobs | step |  | Camera bookmarks | The block was read and the next one follows. |  | `ls_LoadMissionJobs` | `ls_LoadSavegame.c:222` |
| 56 | Camera bookmarks | step | `version < 0x10029` | Production settings | The file is older than version 0x10029 and does not contain this block. |  |  | `ls_LoadSavegame.c:228` |
| 57 | Camera bookmarks | step | `!ok` | Load failed after rebuild | The stored camera positions cannot be read, and even that stops the loading. ls_LoadCameraBookmarks failed and the file is closed. | `ret = 0` | `ls_LoadCameraBookmarks` `CloseVfsStream` `m_FreeTracked` | `ls_LoadSavegame.c:229` |
| 58 | Camera bookmarks | step |  | Production settings | The block was read and the next one follows. |  | `ls_LoadCameraBookmarks` | `ls_LoadSavegame.c:228` |
| 59 | Production settings | step | `version < 0x10047` | Alchemy draw slots | The file is older than version 0x10047 and does not contain this block. |  |  | `ls_LoadSavegame.c:234` |
| 60 | Production settings | step | `!ok` | Load failed after rebuild | The production orders of the workshops cannot be read, so the game does not load. ls_LoadProdSettings failed and the file is closed. | `ret = 0` | `ls_LoadProdSettings` `CloseVfsStream` `m_FreeTracked` | `ls_LoadSavegame.c:235` |
| 61 | Production settings | step |  | Alchemy draw slots | The block was read and the next one follows. |  | `ls_LoadProdSettings` | `ls_LoadSavegame.c:234` |
| 62 | Alchemy draw slots | step | `version < 0x10049` | High office targets | The file is older than version 0x10049 and does not contain this block. |  |  | `ls_LoadSavegame.c:240` |
| 63 | Alchemy draw slots | step | `!ok` | Load failed after rebuild | The alchemy slots cannot be read, so the game does not load. ls_LoadAlchemyDrawSlots failed and the file is closed. | `ret = 0` | `ls_LoadAlchemyDrawSlots` `CloseVfsStream` `m_FreeTracked` | `ls_LoadSavegame.c:241` |
| 64 | Alchemy draw slots | step |  | High office targets | The block was read and the next one follows. |  | `ls_LoadAlchemyDrawSlots` | `ls_LoadSavegame.c:240` |
| 65 | High office targets | step | `version < 0x10052` | Route points | The file is older than version 0x10052 and does not contain this block. |  |  | `ls_LoadSavegame.c:246` |
| 66 | High office targets | step | `!ok` | Load failed after rebuild | The targets of the highest offices cannot be read, so the game does not load. ls_LoadHighOfficeTargets failed and the file is closed. | `ret = 0` | `ls_LoadHighOfficeTargets` `CloseVfsStream` `m_FreeTracked` | `ls_LoadSavegame.c:247` |
| 67 | High office targets | step |  | Route points | The block was read and the next one follows. |  | `ls_LoadHighOfficeTargets` | `ls_LoadSavegame.c:246` |
| 68 | Route points | step | `version < 0x10053` | Loaded | The file is older than version 0x10053 and does not contain this block. | `ret = 1` | `CloseVfsStream` `d3_RefreshBuildingPennants` `d3_RebuildWorldScene` `d3_ResetWorldSceneState` `d3_UpdateSceneDetailLevel` | `ls_LoadSavegame.c:252` |
| 69 | Route points | step | `!ok` | Load failed after rebuild | The trade routes, the last block, cannot be read, so the game does not load. ls_LoadRoutePoints failed and the file is closed. | `ret = 0` | `ls_LoadRoutePoints` `CloseVfsStream` `m_FreeTracked` | `ls_LoadSavegame.c:253` |
| 70 | Route points | step |  | Loaded | The last block was read. The file is closed and the world is shown. | `ret = 1` | `ls_LoadRoutePoints` `CloseVfsStream` `d3_RefreshBuildingPennants` `d3_RebuildWorldScene` `d3_ResetWorldSceneState` `d3_UpdateSceneDetailLevel` | `ls_LoadSavegame.c:252` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ls_LoadSavegame(path) | The load dialog, a mission start or ls_LoadNetworkGame asks for a file. |
| `step` | Next block | The next loader function runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open_ok` | input | bool | 1 |  | vfs_Tfopen returned a stream. |
| `ok` | input | bool | 1 |  | The loader called in the current step returned non zero. |
| `version` | input | int | 65626 | 65536..65632 | Save format version, the first dword of the header. Accepted range 0x10026 to 0x1005a. |
| `net_flag` | input | bool | 0 |  | Header flag byte & 2: the file is a short server save. |
| `ret` | output | int | 0 | 0 = failed, 1 = loaded | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_LoadSavegame` | C source | RELOC | GOLDTL `0x00521920` | [`ls_LoadSavegame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadSavegame.c) |
| `ls_LoadSavegameHeader` | C source | RELOC | GOLDTL `0x00521eb0` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |
| `ls_LoadClientBuildingEntityState` | C source | RELOC | GOLDTL `0x00522510` | [`ls_LoadClientBuildingEntityState.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadClientBuildingEntityState.c) |
| `ls_LoadCrimeRecords` | C source | RELOC | GOLDTL `0x004f4c40` | [`ls_LoadCrimeRecords.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadCrimeRecords.c) |

## Sub-machines

- [ls_LoadSavegameHeader](ls-load-savegame-header.md): Reads the save header field by field. The first dword is the format version and decides which later fields exist. The header also carries the 160 by 120 preview picture shown in the load dialog.
- [Preset character slot state on load](ls-avatar-slot-restore.md): While ls_LoadAvatarStates reads the saved avatar list, each of the 32 preset character slots is first marked unseen. A saved record with the slot's key restores its state. Slots that no record named end with state 0.

## Notes

- The source of ls_LoadSavegame uses address named globals. g_623658 is read as the save format version in every gate, g_76f920 is the header buffer and g_76f924 its flag byte. ls_WaitAndLoadNetSave uses ls_SaveVersion in the same gates.
- The loaders are opaque steps here. ls_LoadCharacter and ls_LoadActionsAndEvents (SIZE_MISMATCH), ls_LoadCommandQueue (NEAR_MATCHING) and ls_LoadRenderSlots (SIZE_MISMATCH, reached through ls_LoadTabAndWeatherState) were not used as evidence beyond their call sites.
- On the short save path the file is closed twice when gm_RebuildLoadedReferences fails (ls_LoadSavegame.c:157, ls_LoadSavegame.c:161).
- ls_LoadNetworkGame calls this function with a second argument 5 through a cast (ls_LoadNetworkGame.c:55). The function takes one parameter.
- GOLD 0x0051c980 and GOLDDETL 0x0050abf0 build the same body, status RELOC.

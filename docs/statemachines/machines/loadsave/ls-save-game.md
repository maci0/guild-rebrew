# ls_SaveGame write sequence

Generated from [`data/loadsave/ls-save-game.json`](../../data/loadsave/ls-save-game.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md)

Writes a savegame file block by block in a fixed order. Any failing block closes the file and returns 0. With mask 2 in the flags the sequence stops after the scene snapshot, which gives the short file: the .SRV file of a network save and the city start files (.CTY, .NET) written by main_LoadCitySelectionScene.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-save-game)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 27 | 51 | `position in ls_SaveGame` |

Reviewed: a second reader compared every transition with the code.

![ls_SaveGame write sequence](../../svg/loadsave/ls-save-game.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not saving" as s0
    state "Header and counters" as s1
    state "Objects" as s2
    state "Buildings" as s3
    state "Dynasties" as s4
    state "Characters" as s5
    state "Towns, markets, seasons" as s6
    state "Aemter" as s7
    state "Scene snapshot" as s8
    state "Crime records" as s9
    state "Relation matrices" as s10
    state "City statistics, crime grid" as s11
    state "Avatar states" as s12
    state "Events" as s13
    state "Cutscenes" as s14
    state "History" as s15
    state "Node pools" as s16
    state "Weather and slots" as s17
    state "Figures and animation queue" as s18
    state "Mission jobs" as s19
    state "Camera bookmarks" as s20
    state "Production settings" as s21
    state "Alchemy draw slots" as s22
    state "High office targets" as s23
    state "Routes" as s24
    state "Saved" as s25
    state "Save failed" as s26
    [*] --> s0
    s0 --> s26: call [!open_ok]
    s0 --> s1: call
    s1 --> s26: step [!ok]
    s1 --> s2: step
    s2 --> s26: step [!ok]
    s2 --> s3: step
    s3 --> s26: step [!ok]
    s3 --> s4: step
    s4 --> s26: step [!ok]
    s4 --> s5: step
    s5 --> s26: step [!ok]
    s5 --> s6: step
    s6 --> s26: step [!ok]
    s6 --> s7: step
    s7 --> s26: step [!ok]
    s7 --> s8: step
    s8 --> s26: step [!ok]
    s8 --> s25: step [flags & 2]
    s8 --> s9: step
    s9 --> s26: step [!ok]
    s9 --> s10: step
    s10 --> s26: step [!ok]
    s10 --> s11: step
    s11 --> s26: step [!ok]
    s11 --> s12: step
    s12 --> s26: step [!ok]
    s12 --> s13: step
    s13 --> s26: step [!ok]
    s13 --> s14: step
    s14 --> s26: step [!ok]
    s14 --> s15: step
    s15 --> s26: step [!ok]
    s15 --> s16: step
    s16 --> s26: step [!ok]
    s16 --> s17: step
    s17 --> s26: step [!ok]
    s17 --> s18: step
    s18 --> s26: step [!ok]
    s18 --> s19: step
    s19 --> s26: step [!ok]
    s19 --> s20: step
    s20 --> s26: step [!ok]
    s20 --> s21: step
    s21 --> s26: step [!ok]
    s21 --> s22: step
    s22 --> s26: step [!ok]
    s22 --> s23: step
    s23 --> s26: step [!ok]
    s23 --> s24: step
    s24 --> s26: step [!ok]
    s24 --> s25: step
    s25 --> [*]
    s26 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not saving |  | initial | No save is in progress. |  |
| Header and counters |  | normal | The file is open for writing. Scene references are detached (ls_PrepareSavedSceneRefs), the header with title, flags and preview picture is written, then the id counters and the game clock. |  |
| Objects |  | normal | The Objekte (item instances: goods, tools, documents) are written. |  |
| Buildings |  | normal | Every Gebaeude (building) with its rooms and production state is written. |  |
| Dynasties |  | normal | The dynasty records (families) are written. |  |
| Characters |  | normal | The character records (players and other persons) are written. |  |
| Towns, markets, seasons |  | normal | Town data with market stock and the season state are written. |  |
| Aemter |  | normal | The Aemter (public offices) and their holders are written. |  |
| Scene snapshot |  | normal | The 3D scene and terrain of the town are written. |  |
| Crime records |  | normal | Known crimes and their evidence links are written. |  |
| Relation matrices |  | normal | Who likes whom: the relationship tables between characters are written. |  |
| City statistics, crime grid |  | normal | City statistics and the crime map are written. |  |
| Avatar states |  | normal | Which preset characters are already in use is written. |  |
| Events |  | normal | Pending actions and scheduled events are written. |  |
| Cutscenes |  | normal | Running and queued cutscenes are written. |  |
| History |  | normal | The chronicle state is written. |  |
| Node pools |  | normal | Queue node pools are written. ls_LoadSavegame reads this block with ls_LoadCommandQueue. |  |
| Weather and slots |  | normal | Weather and the cannon tower slots are written. |  |
| Figures and animation queue |  | normal | Walking figures and their animation queue are written. |  |
| Mission jobs |  | normal | Mission goals of the players are written. |  |
| Camera bookmarks |  | normal | The player's stored camera positions are written. |  |
| Production settings |  | normal | Production orders of the workshops are written. |  |
| Alchemy draw slots |  | normal | The alchemy slot state is written. |  |
| High office targets |  | normal | Targets of the highest offices are written. |  |
| Routes |  | normal | Trade routes are written. |  |
| Saved |  | final | The file is complete and closed. The game continues with its scene references restored. |  |
| Save failed |  | final | The save was abandoned. The player's file is missing or incomplete. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not saving | call | `!open_ok` | Save failed | The save file cannot be created, so nothing is written. | `ret = 0` | `vfs_Tfopen` | `ls_SaveGame.c:39` |
| 1 | Not saving | call |  | Header and counters | The save starts: the title is stored and the scene references are detached for writing. |  | `vfs_Tfopen` `ls_PrepareSavedSceneRefs` | `ls_SaveGame.c:42` |
| 2 | Header and counters | step | `!ok` | Save failed | The header could not be written. The file is closed and the scene references are restored. | `ret = 0` | `ls_WriteSaveHeader` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:44` |
| 3 | Header and counters | step |  | Objects | Header and the 12 counter fields are on disk. |  | `ls_WriteSaveHeader` `vfs_fwrite` | `ls_SaveGame.c:47` |
| 4 | Objects | step | `!ok` | Save failed | The items cannot be written, for example on a full disk, so the game is not saved. ls_fio_SaveObjekteINST reported a write error and the file is closed. | `ret = 0` | `ls_fio_SaveObjekteINST` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:59` |
| 5 | Objects | step |  | Buildings | The block is written and the next one follows. |  | `ls_fio_SaveObjekteINST` | `ls_SaveGame.c:59` |
| 6 | Buildings | step | `!ok` | Save failed | The buildings cannot be written, so the game is not saved. ls_WriteBuildingEntityState reported a write error and the file is closed. | `ret = 0` | `ls_WriteBuildingEntityState` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:65` |
| 7 | Buildings | step |  | Dynasties | The block is written and the next one follows. |  | `ls_WriteBuildingEntityState` | `ls_SaveGame.c:65` |
| 8 | Dynasties | step | `!ok` | Save failed | The dynasties cannot be written, so the game is not saved. ls_SaveDynamicEntities reported a write error and the file is closed. | `ret = 0` | `ls_SaveDynamicEntities` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:71` |
| 9 | Dynasties | step |  | Characters | The block is written and the next one follows. |  | `ls_SaveDynamicEntities` | `ls_SaveGame.c:71` |
| 10 | Characters | step | `!ok` | Save failed | The characters cannot be written, so the game is not saved. ls_SaveEntities reported a write error and the file is closed. | `ret = 0` | `ls_SaveEntities` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:77` |
| 11 | Characters | step |  | Towns, markets, seasons | The block is written and the next one follows. |  | `ls_SaveEntities` | `ls_SaveGame.c:77` |
| 12 | Towns, markets, seasons | step | `!ok` | Save failed | The towns and their markets cannot be written, so the game is not saved. ls_SaveMarketsAndSeasons reported a write error and the file is closed. | `ret = 0` | `ls_SaveMarketsAndSeasons` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:83` |
| 13 | Towns, markets, seasons | step |  | Aemter | The block is written and the next one follows. |  | `ls_SaveMarketsAndSeasons` | `ls_SaveGame.c:83` |
| 14 | Aemter | step | `!ok` | Save failed | The Aemter (public offices) cannot be written, so the game is not saved. amt_fio_SaveAemter reported a write error and the file is closed. | `ret = 0` | `amt_fio_SaveAemter` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:89` |
| 15 | Aemter | step |  | Scene snapshot | The block is written and the next one follows. |  | `amt_fio_SaveAemter` | `ls_SaveGame.c:89` |
| 16 | Scene snapshot | step | `!ok` | Save failed | The 3D scene of the town cannot be written, so the game is not saved. gm_SaveSceneSnapshot reported a write error and the file is closed. | `ret = 0` | `gm_SaveSceneSnapshot` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:95` |
| 17 | Scene snapshot | step | `flags & 2` | Saved | A short save (mask 2) ends here: the .SRV file of a network save or a city start file. It holds only what is needed to build the world. | `ret = 1` | `gm_SaveSceneSnapshot` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:224` |
| 18 | Scene snapshot | step |  | Crime records | The block is written and the next one follows. |  | `gm_SaveSceneSnapshot` | `ls_SaveGame.c:95` |
| 19 | Crime records | step | `!ok` | Save failed | The known crimes cannot be written, so the game is not saved. ls_SaveCrimeRecords reported a write error and the file is closed. | `ret = 0` | `ls_SaveCrimeRecords` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:101` |
| 20 | Crime records | step |  | Relation matrices | The block is written and the next one follows. |  | `ls_SaveCrimeRecords` | `ls_SaveGame.c:101` |
| 21 | Relation matrices | step | `!ok` | Save failed | The relationships between the characters cannot be written, so the game is not saved. ls_SaveRelationMatrices reported a write error and the file is closed. | `ret = 0` | `ls_SaveRelationMatrices` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:107` |
| 22 | Relation matrices | step |  | City statistics, crime grid | The block is written and the next one follows. |  | `ls_SaveRelationMatrices` | `ls_SaveGame.c:107` |
| 23 | City statistics, crime grid | step | `!ok` | Save failed | The city statistics and the crime map cannot be written, so the game is not saved. ls_SaveCityStatsAndCrimeGrid reported a write error and the file is closed. | `ret = 0` | `ls_SaveCityStatsAndCrimeGrid` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:113` |
| 24 | City statistics, crime grid | step |  | Avatar states | The block is written and the next one follows. |  | `ls_SaveCityStatsAndCrimeGrid` | `ls_SaveGame.c:113` |
| 25 | Avatar states | step | `!ok` | Save failed | Which preset characters are in use cannot be written, so the game is not saved. ls_SaveAvatarStatesThunk reported a write error and the file is closed. | `ret = 0` | `ls_SaveAvatarStatesThunk` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:119` |
| 26 | Avatar states | step |  | Events | The block is written and the next one follows. |  | `ls_SaveAvatarStatesThunk` | `ls_SaveGame.c:119` |
| 27 | Events | step | `!ok` | Save failed | The pending actions and events cannot be written, so the game is not saved. he_SaveEvents reported a write error and the file is closed. | `ret = 0` | `he_SaveEvents` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:125` |
| 28 | Events | step |  | Cutscenes | The block is written and the next one follows. |  | `he_SaveEvents` | `ls_SaveGame.c:125` |
| 29 | Cutscenes | step | `!ok` | Save failed | The running and queued cutscenes cannot be written, so the game is not saved. ls_SaveCutscenes reported a write error and the file is closed. | `ret = 0` | `ls_SaveCutscenes` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:131` |
| 30 | Cutscenes | step |  | History | The block is written and the next one follows. |  | `ls_SaveCutscenes` | `ls_SaveGame.c:131` |
| 31 | History | step | `!ok` | Save failed | The town chronicle cannot be written, so the game is not saved. ls_SaveHistoryState reported a write error and the file is closed. | `ret = 0` | `ls_SaveHistoryState` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:137` |
| 32 | History | step |  | Node pools | The block is written and the next one follows. |  | `ls_SaveHistoryState` | `ls_SaveGame.c:137` |
| 33 | Node pools | step | `!ok` | Save failed | The commands still waiting in the queue cannot be written, so the game is not saved. ls_SaveNodePools reported a write error and the file is closed. | `ret = 0` | `ls_SaveNodePools` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:143` |
| 34 | Node pools | step |  | Weather and slots | The block is written and the next one follows. |  | `ls_SaveNodePools` | `ls_SaveGame.c:143` |
| 35 | Weather and slots | step | `!ok` | Save failed | The weather and the cannon towers cannot be written, so the game is not saved. ls_SaveWeatherAndSlots reported a write error and the file is closed. | `ret = 0` | `ls_SaveWeatherAndSlots` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:149` |
| 36 | Weather and slots | step |  | Figures and animation queue | The block is written and the next one follows. |  | `ls_SaveWeatherAndSlots` | `ls_SaveGame.c:149` |
| 37 | Figures and animation queue | step | `!ok` | Save failed | The walking figures cannot be written, so the game is not saved. ls_SaveFiguresAndAnimQueue reported a write error and the file is closed. | `ret = 0` | `ls_SaveFiguresAndAnimQueue` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:155` |
| 38 | Figures and animation queue | step |  | Mission jobs | The block is written and the next one follows. |  | `ls_SaveFiguresAndAnimQueue` | `ls_SaveGame.c:155` |
| 39 | Mission jobs | step | `!ok` | Save failed | The mission goals cannot be written, so the game is not saved. ls_SaveMissionJobs reported a write error and the file is closed. | `ret = 0` | `ls_SaveMissionJobs` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:163` |
| 40 | Mission jobs | step |  | Camera bookmarks | The block is written and the next one follows. |  | `ls_SaveMissionJobs` | `ls_SaveGame.c:163` |
| 41 | Camera bookmarks | step | `!ok` | Save failed | The stored camera positions cannot be written, and even that makes the save fail. ls_SaveCameraBookmarks reported a write error and the file is closed. | `ret = 0` | `ls_SaveCameraBookmarks` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:169` |
| 42 | Camera bookmarks | step |  | Production settings | The block is written and the next one follows. |  | `ls_SaveCameraBookmarks` | `ls_SaveGame.c:169` |
| 43 | Production settings | step | `!ok` | Save failed | The production orders of the workshops cannot be written, so the game is not saved. ls_SaveProdSettings reported a write error and the file is closed. | `ret = 0` | `ls_SaveProdSettings` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:175` |
| 44 | Production settings | step |  | Alchemy draw slots | The block is written and the next one follows. |  | `ls_SaveProdSettings` | `ls_SaveGame.c:175` |
| 45 | Alchemy draw slots | step | `!ok` | Save failed | The alchemy slots cannot be written, so the game is not saved. ls_SaveAlchemyDrawSlots reported a write error and the file is closed. | `ret = 0` | `ls_SaveAlchemyDrawSlots` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:181` |
| 46 | Alchemy draw slots | step |  | High office targets | The block is written and the next one follows. |  | `ls_SaveAlchemyDrawSlots` | `ls_SaveGame.c:181` |
| 47 | High office targets | step | `!ok` | Save failed | The targets of the highest offices cannot be written, so the game is not saved. ls_SaveHighOfficeTargets reported a write error and the file is closed. | `ret = 0` | `ls_SaveHighOfficeTargets` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:189` |
| 48 | High office targets | step |  | Routes | The block is written and the next one follows. |  | `ls_SaveHighOfficeTargets` | `ls_SaveGame.c:189` |
| 49 | Routes | step | `!ok` | Save failed | The trade routes, the last block, cannot be written, so the game is not saved. ls_SaveRoutes reported a write error and the file is closed. | `ret = 0` | `ls_SaveRoutes` `CloseVfsStream` `ls_RebindSavedSceneRefs` | `ls_SaveGame.c:197` |
| 50 | Routes | step |  | Saved | The last block is written, the file is closed and the scene references are restored. | `ret = 1` | `ls_SaveRoutes` | `ls_SaveGame.c:204` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ls_SaveGame(name, title, flags) | A save is requested by the save dialog, the autosave, the quicksave, main_LoadCitySelectionScene or ls_SaveNetworkGame. |
| `step` | Next block | The next writer function runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open_ok` | input | bool | 1 |  | vfs_Tfopen(name, "wb") returned a stream. |
| `ok` | input | bool | 1 |  | The writer called in the current step returned non zero. |
| `flags` | input | int | 1 | 0..7 | Third argument, also written into the header. Mask 2 selects the short save. Callers pass 1 (save dialog, autosave, quicksave), 2 (city start file .CTY or .NET from main_LoadCitySelectionScene), and ls_SaveNetworkGame passes 6 for the .SRV file and 5 for the .SAV file. |
| `ret` | output | int | 0 | 0 = failed, 1 = saved | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_SaveGame` | C source | RELOC | GOLDTL `0x0051e080` | [`ls_SaveGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_SaveGame.c) |
| `ls_SaveEntities` | C source | RELOC | GOLDTL `0x0051f480` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- The counters written after the header are, in order: gm_NextEntityId, he_NextEventSerial, gm_GameTime (14 bytes), gm_ActiveTownIndex, the id of gm_CityEntity, gm_DynastySequenceCounter, gm_CurrentHumanFamilyCount, gm_ActiveCharacterCount, g_773d7c, ai_NextTurnEntityIndex (24 bytes), cut_NextCutsceneId, cm_LastCrimeId (ls_SaveGame.c:47). Their vfs_fwrite results are not checked.
- Only the call order in ls_SaveGame is modelled. The writers are opaque steps. ls_SaveEntities, ls_WriteSaveHeader, ls_SaveFiguresAndAnimQueue and ls_SaveRenderSlots have status SIZE_MISMATCH in GOLDTL and their bodies were not used as evidence.
- The block meanings are taken from the writer names and from the log texts of srv_RecvGame for the matching loaders.
- GOLD 0x005190e0 and GOLDDETL 0x00507350 build the same body, status RELOC.

# Character flag +0x1b4 bit 0: master active, assistant idling

Generated from [`data/game-rules/character-script-flag.json`](../../data/game-rules/character-script-flag.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

Bit 0 of the character flag word at +0x1b4 (the bit he_SetEntityScriptFlag writes). On a building master (kind 1 or 2 with +0x164 set) it is the Meisterbrief option 'allowed to meddle in the business': the master runs the building and the player's own building dialogs answer 'X is taking care of that!'. On an assistant (role 0x1b or 0x1c, the Friedhof Gehilfe) it means the assistant is idling: the scene plays 'faulenzen', work counts for little and the player can thrash him back to work.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/character-script-flag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 14 | `*(unsigned int*)(character + 0x1b4) & 1` |

Reviewed: a second reader compared every transition with the code.

![Character flag +0x1b4 bit 0: master active, assistant idling](../../svg/game-rules/character-script-flag.svg)

```mermaid
stateDiagram-v2
    state "Bit 0 clear" as s0
    state "Bit 0 set" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: alloc [is_master]
    any_state --> s0: alloc
    any_state --> s1: employ [stored_active]
    any_state --> s0: employ
    any_state --> s1: box-on
    any_state --> s0: box-off
    s0 --> s1: city-tick [city_building && is_master]
    s1 --> s0: owner-change [player_takes_building]
    s0 --> s1: a93-idle [!is_master && job_ok && roll ＞ 75]
    s1 --> s0: a93-resume [!is_master && job_ok && (roll ＞ 75 || master_ac…]
    s1 --> s0: shift-hour [!is_master && roll ＞ 75]
    s1 --> s0: thrash [!is_owner_guard]
    s1 --> s1: thrash [is_owner_guard]
    any_state --> any_state: load
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit 0 clear | `0` | initial | A master leaves the business to the player; an assistant works normally. |  |
| Bit 0 set | `1` | normal | A master runs the building himself: the player's production, storage, Rohstoffsuchen, Razzia and Friedhof assistant dialogs are blocked with 'X is taking care of that!' and event messages for the building use the master message kinds 0x60b or 0x60d or are not shown. An assistant idles: his scene script is 'faulenzen', his work rate drops and hovering him offers to thrash him. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | alloc | `is_master` | Bit 0 set | A new master starts out running the business. ahm_ResetEntityState clears the word block again, sets +0x1c0 to -1 and sets bit 0 for kind 1 or 2 slots with the master byte. | `flag = 1` | `ahm_ResetEntityState` | `alchemistry_logic.c:169` |
| 1 | any state | alloc |  | Bit 0 clear | Any other new character starts with the bit clear. | `flag = 0` |  | `0x0050b660` |
| 2 | any state | employ | `stored_active` | Bit 0 set | The new employee takes over the master settings the building remembers from the last Meisterbrief, including 'allowed to meddle'. The bit set by ahm_ResetEntityState just before is overwritten. | `flag = 1` | `ahm_ResetEntityState` | `command.c:12740` |
| 3 | any state | employ |  | Bit 0 clear | The building's stored settings say the master stays out of the business. | `flag = 0` |  | `command.c:12740` |
| 4 | any state | box-on |  | Bit 0 set | The player lets the master run the business. The word is sent as an attribute change for master+0x1b4 and again for building+0x99. | `flag = 1` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `d2_InitProdSettingControls` | `d2_RunProdSettingsDialog.c:274` |
| 5 | any state | box-off |  | Bit 0 clear | The player takes the business back from the master. | `flag = 0` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `d2_InitProdSettingControls` | `d2_RunProdSettingsDialog.c:290` |
| 6 | Bit 0 clear | city-tick | `city_building && is_master` | Bit 0 set | A master of a city owned building of class 0xb, 0xc or 0xd is always made to run it: the word with bit 0 set is sent as an attribute change. A city building without a master gets one requested instead. | `flag = 1` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `0x0054249e` |
| 7 | Bit 0 set | owner-change | `player_takes_building` | Bit 0 clear | When a dynasty takes over the building, the character found for it loses its role byte +0x165 and stops running the business; for building classes 5 and 9 its +0x16c link is also cleared. | `flag = 0` |  | `spiel.c:6105` |
| 8 | Bit 0 clear | a93-idle | `!is_master && job_ok && roll > 75` | Bit 0 set | A Friedhof worker on one of the jobs 4, 0x8c or 0x8d starts idling. The threshold rises with the building's tech effect 0x15, so better equipped buildings idle less. | `flag = 1`<br>`script_exits++` | `he_SetEntityScriptFlag` | `0x0057b457` |
| 9 | Bit 0 set | a93-resume | `!is_master && job_ok && (roll > 75 \|\| master_active)` | Bit 0 clear | An idling worker who is not the building's master goes back to work one time in four, or always when the building has an active master and the worker has a job record. | `flag = 0`<br>`script_exits++` | `he_SetEntityScriptFlag` | `0x0057b5da` |
| 10 | Bit 0 set | shift-hour | `!is_master && roll > 75` | Bit 0 clear | At a shift hour one idling assistant (role 0x1c, kind 0x14) working at the household's home may be put back to work, one time in four. | `flag = 0`<br>`script_exits++` | `he_SetEntityScriptFlag` | `gm_UpdateWorkerArrival.c:52` |
| 11 | Bit 0 set | thrash | `!is_owner_guard` | Bit 0 clear | The player thrashes the idling assistant: the flag is cleared, a copy-entity request with code -5 goes out and the FRIEDHOF schlag gfx script is attached to him. | `flag = 0`<br>`script_exits++` | `he_SetEntityScriptFlag` `cm_RequestCopyEntityData` `ch_AttachEntityGfxScript` | `he_DispatchEntityInteractReturn.c:17` |
| 12 | Bit 0 set | thrash | `is_owner_guard` | Bit 0 set | In GOLDTL and GOLD the clear is refused for a character that owns its own building: he_SetEntityScriptFlag returns before it requests the script exit, so the thrash script still plays but the flag stays. |  | `he_SetEntityScriptFlag` | `he_SetEntityScriptFlag.c:15` |
| 13 | any state | load |  | same state | The saved word block replaces the current one; the bit keeps its saved value. |  |  | `loadsave.c:4032` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | gm_AllocClientSpieler(slot) | A character slot is filled. The four dwords +0x1b4..+0x1c0 are cleared, then ahm_ResetEntityState runs. |
| `employ` | cm_ClientExEmployWorker | A character is employed in a building; its 16 byte word block at +0x1b4 is copied from the building's stored settings at +0x99. |
| `box-on` | Meisterbrief: allowed to meddle | The player ticks the first Meisterbrief check box (text 0x1952 'Allowed to meddle in the business.'). |
| `box-off` | Meisterbrief: stay out | The player clears the first Meisterbrief check box (text 0x1951 'Had better stay out of it!'). |
| `city-tick` | gm_UpdateOwnerBuildings | Periodic pass over owned buildings. |
| `owner-change` | gm_AssignBuildingOwner | A building changes owner. |
| `a93-idle` | action 0x93 state 0 | The Friedhof worker cycle rolls whether each worker of the building starts idling. |
| `a93-resume` | action 0x93 state 1 | The Friedhof worker cycle rolls whether each idling worker goes back to work. |
| `shift-hour` | gm_UpdateWorkerArrival | At 7:00, 12:00 and 18:00 one idling assistant of the household may be put back to work (see worker-hour-latch). |
| `thrash` | left click on idling assistant | The player left-clicks a hovered character whose bit is set (he_DispatchEntityInteractReturn). |
| `load` | ls_LoadEntities | A savegame is loaded; the 16 bytes at +0x1b4 are read back, so the bit has the saved value. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_master` | input | bool | 0 |  | The character is a building master: kind byte +2 is 1 or 2 and the master byte +0x164 is set. gm_FindBuildingOwner returns such a character (or a kind 6 or 7 player) for the building at its +0x16c. |
| `stored_active` | input | bool | 0 |  | Bit 0 of the building's stored master settings word at building+0x99, which the Meisterbrief dialog writes together with the master's own word. |
| `city_building` | input | bool | 0 |  | The master's building has class 0xb, 0xc or 0xd and belongs to the city (gm_CityEntity). |
| `player_takes_building` | input | bool | 0 |  | gm_AssignBuildingOwner gives the building to an owner of kind 6 or 7 (a dynasty) and finds a character attached to it. |
| `is_owner_guard` | input | bool | 0 |  | The character is the owner returned by gm_FindBuildingOwner for its own +0x16c building. GOLDTL and GOLD he_SetEntityScriptFlag then return without touching the flag; GOLDDETL has no such check. |
| `job_ok` | input | bool | 1 |  | Action 0x93: the character's job byte +0x180 is 4, 0x8c or 0x8d (state 1 also accepts 0). |
| `roll` | input | int | 0 | 0..100 | gm_RandomFloat01() times 100. Action 0x93 state 0 starts idling above 75 plus the building tech effect 0x15 bonus (0.25 percent per point); state 1, gm_UpdateWorkerArrival and the thrash do not need it except for the 75 threshold. |
| `master_active` | input | bool | 0 |  | Action 0x93 state 1: the building's master has this same bit set and the assistant has a job record at +0x184. Then the assistant always stops idling. |
| `flag` | internal | bool | 0 | 0 = master stays out of the business / assistant working, 1 = master runs the business / assistant idling | Bit 0 of +0x1b4. The other bits of the word are separate latches (worker-hour-latch, the ai-meister-*-latch machines, 0x10 recovery). |
| `script_exits` | output | int | 0 |  | Times he_SetEntityScriptFlag wrote the bit. Before the write it asks the character's running gfx script (id at job record +0x28) to exit when that id is not -1 and the script is found, so the scene script is rebuilt for the new state. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_SetEntityScriptFlag` | C source | RELOC | GOLDTL `0x005904a0` | [`he_SetEntityScriptFlag.c`](../../../../src/Develop/DieGildeAddOn/game/he_SetEntityScriptFlag.c) |
| `ahm_ResetEntityState` | C source | EXACT | GOLDTL `0x0047ddf0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `gm_AllocClientSpieler` | native disassembly | RELOC | GOLDTL `0x0050a7e0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `cm_ClientExEmployWorker` | C source | RELOC | GOLDTL `0x004cbde0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `d2_RunProdSettingsDialog` | C source | RELOC | GOLDTL `0x005ceef0` | [`d2_RunProdSettingsDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunProdSettingsDialog.c) |
| `gm_UpdateOwnerBuildings` | native disassembly | RELOC | GOLDTL `0x005422c0` | [`gm_UpdateOwnerBuildings.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateOwnerBuildings.c) |
| `gm_AssignBuildingOwner` | C source | RELOC | GOLDTL `0x005059b0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `he_RunAction0x93` | native disassembly | RELOC | GOLDTL `0x0057b390` | [`he_RunAction0x93.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x93.c) |
| `gm_UpdateWorkerArrival` | C source | RELOC | GOLDTL `0x004833a0` | [`gm_UpdateWorkerArrival.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWorkerArrival.c) |
| `he_DispatchEntityInteractReturn` | C source | RELOC | GOLDTL `0x0058f020` | [`he_DispatchEntityInteractReturn.c`](../../../../src/Develop/DieGildeAddOn/game/he_DispatchEntityInteractReturn.c) |
| `ls_LoadEntities` | C source | RELOC | GOLDTL `0x00522e30` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- Readers, all of the bit on the character: as master test through gm_FindBuildingOwner, d2_CheckOwnerBlocked (blocks d2_OpenFriedhofGehilfenDialog, d2_RunProductionTradeDialog, d2_RunRohstoffsuchenDialog, d2_ShowLagerOptions, d2_RunFriedhofUpgradeWorkerDialog, d2_OpenRazziaDialog with text 0x78), ai_EvaluateMeister and ai_RepairMeisterObjects (the AI master only works while the bit is set), he_RunHireWorkerJob, he_RunEntfuehrungHostage, he_RunTrainierenSkill, he_RunUpgradeDummy, he_RunSellGebaeudeObjekt, he_RunProduktion (lines 121, 183, 432), he_RunGebSpionage, he_RunTaschendieb, he_RunUpgraden, he_RunGetier, he_RunBuildingExpansion, he_RunGrabpflege (line 129), he_RunLagerErweitern, he_RunSetGebUpgrade, he_RunKraeuter, he_RunGebaeudeReparieren, he_RunRohstoffsuchen (line 230), he_RunAction0x93 state 1. As assistant test on the character itself: d3_UpdateBuildingSceneScripts (faulenzen), sv_UpdateSceneHover (text 0x414c 'Clout X one...', cursor 0x2e), sv_HandleObjects (an idling role 0x1c character cannot be selected), he_DispatchEntityInteractReturn, he_RunProduktion line 262 (work rate 0.01), he_RunGrabpflege line 96 (grave care at a quarter), he_RunRohstoffsuchen line 101 (not counted as a contributor), gm_UpdateWorkerArrival.
- The C of he_RunEntfuehrungHostage, he_RunRohstoffsuchen, he_RunProduktion, he_RunGebSpionage, sv_HandleObjects, sv_UpdateSceneHover, gm_UpdateOwnerBuildings, he_RunAction0x93 and he_RunKraeuter is not proven equal to the program. Each of their bit 0 tests was checked in GOLDTL native code (test byte ptr [reg + 0x1b4], 1 with the branch sense of the C), so the reader list holds.
- The two meanings share one bit because gm_FindBuildingOwner only returns kind 1, 2, 6 or 7 characters while the assistant tests look at role 0x1b or 0x1c characters. Whether one character can be both was not checked.
- ls_SaveEntities writes the 16 bytes at +0x1b4; its native code was not read.

# Battle arena setup

Generated from [`data/cutscenes/cut-battle-arena-setup.json`](../../data/cutscenes/cut-battle-arena-setup.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

Builds the battlefield for a shown fight: picks the scenario scene from the fight type and the target building, clears all per-battle tables, loads weapon sounds and the voice sets of both sides, spawns the fighters, puts the raided carts and their goods on the map and blocks the map border.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-battle-arena-setup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 19 |  |

Reviewed: a second reader compared every transition with the code.

![Battle arena setup](../../svg/cutscenes/cut-battle-arena-setup.svg)

```mermaid
stateDiagram-v2
    state "Pick scenario" as s0
    state "Reset battle tables" as s1
    state "Load weapon sounds" as s2
    state "Load voice sets" as s3
    state "Prepare map" as s4
    state "Sync raided carts" as s5
    state "Spawn fighters" as s6
    state "Place carts and goods" as s7
    state "Block border" as s8
    state "Arena ready" as s9
    [*] --> s0
    s0 --> s1: [(flags & 1) && (flags & 8)]
    s0 --> s1: [(flags & 1) || (flags & 4)]
    s0 --> s1: [special_site && category == 0x10]
    s0 --> s1: [special_site && category == 0xc]
    s0 --> s1: [special_site && category == 0xb]
    s0 --> s1: [special_site && category == 0xd]
    s0 --> s1: [!special_site && category == 4]
    s0 --> s1: [!special_site && category == 0x13]
    s0 --> s1
    s1 --> s2: advance
    s2 --> s3: advance
    s3 --> s4: [type_two == type_target]
    s3 --> s4
    s4 --> s5: advance [local_is_host && (flags & 1)]
    s4 --> s6: advance
    s5 --> s6: advance
    s6 --> s7: advance
    s7 --> s8: advance
    s8 --> s9: advance
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Pick scenario |  | initial, choice | The scenario .ed3 scene is chosen. |  |
| Reset battle tables |  | normal | Status popups, action timers, bombs, thrown pots, the 32 combat unit records and the unit cards are cleared. |  |
| Load weapon sounds |  | normal | Sample banks kampf, armbrust (crossbow), bombeundtopf (bomb and pot), dolche (daggers), pistole and schwerter (swords) are loaded. |  |
| Load voice sets |  | choice | Click, attack, order, taunt and pain voices are loaded for both sides by combat type. |  |
| Prepare map |  | normal | The boot marker model is acquired, the walk map is created if the scene has none, camera pan speed is set and the arena markers are collected. |  |
| Sync raided carts |  | normal | The owning machine sends one sell command per raided cart and waits until the command queue is empty. |  |
| Spawn fighters |  | normal | Party one's fighters appear at dummy_OFFENSE_ENTRY with texture set 5, party two's at dummy_DEFENSE_ENTRY with texture set 4 and a 1.2 times scale factor on field +0x1a0. |  |
| Place carts and goods |  | normal | All nine WARE markers are hidden, then each raided cart gets a small, medium or large cart model and up to three goods crates on shuffled WARE markers that can be clicked. A cart whose record no longer has goods is struck from the cutscene's cart list (set to -1), and an unused dummy_KARREN marker is hidden. |  |
| Block border |  | normal | The walk map is rebuilt and the outer rim cells are marked 0xd, not walkable. |  |
| Arena ready |  | final | The damage scale is set from tech effect 6 of the target building (+0x14) plus 1.4, or 1.0 without a building. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Pick scenario | automatic | `(flags & 1) && (flags & 8)` | Reset battle tables | Cart raid inside the town. | `scenario = 1` | `cut_StartSceneCutscene` | `0x004d2014` |
| 1 | Pick scenario | automatic | `(flags & 1) \|\| (flags & 4)` | Reset battle tables | Cart raid on the road, or an ambush: the mountain pass. | `scenario = 2` | `cut_StartSceneCutscene` | `0x004d2022` |
| 2 | Pick scenario | automatic | `special_site && category == 0x10` | Reset battle tables | Attack on a robber camp. The blocked rim grows to 15 cells. | `scenario = 3`<br>`border = 15` | `cut_StartSceneCutscene` | `0x004d2067` |
| 3 | Pick scenario | automatic | `special_site && category == 0xc` | Reset battle tables | Attack on a quarry. | `scenario = 4` | `cut_StartSceneCutscene` | `0x004d2082` |
| 4 | Pick scenario | automatic | `special_site && category == 0xb` | Reset battle tables | Attack on a forest plot. | `scenario = 5` | `cut_StartSceneCutscene` | `0x004d2090` |
| 5 | Pick scenario | automatic | `special_site && category == 0xd` | Reset battle tables | Attack on a mine. | `scenario = 6` | `cut_StartSceneCutscene` | `0x004d209b` |
| 6 | Pick scenario | automatic | `!special_site && category == 4` | Reset battle tables | Attack on a level 1 to 3 thieves' building: smugglers' hole, hideout or thieves' guild. | `scenario = 6 + level` | `cut_StartSceneCutscene` | `0x004d20c6` |
| 7 | Pick scenario | automatic | `!special_site && category == 0x13` | Reset battle tables | Attack on a small, medium or large town guard house. | `scenario = 9 + level` | `cut_StartSceneCutscene` | `0x004d20f2` |
| 8 | Pick scenario | automatic |  | Reset battle tables | No rule matches, so no scenario scene is loaded and the current scene is used. |  |  | `0x004d2115` |
| 9 | Reset battle tables | advance |  | Load weapon sounds | Tables are cleared. |  | `d3_UpdateSeasonTextures` | `0x004d21f3` |
| 10 | Load weapon sounds | advance |  | Load voice sets | Weapon banks are loaded. |  | `sb_LoadSampleBank` | `0x004d2269` |
| 11 | Load voice sets | automatic | `type_two == type_target` | Prepare map | Both buildings have the same combat type, so the five banks loaded for the building at +0x10c are reused for the other side. | `shared_voices = 1` | `sb_LoadLocalizedSampleBank` | `0x004d23a7` |
| 12 | Load voice sets | automatic |  | Prepare map | The sides differ, so a second voice set (DIEBE, RAEUBER or SOELDNER) is loaded. | `shared_voices = 0` | `sb_LoadLocalizedSampleBank` | `0x004d23ad` |
| 13 | Prepare map | advance | `local_is_host && (flags & 1)` | Sync raided carts | This machine owns the cutscene and the fight is a cart raid. |  | `cm_BeginCommandSync` `cm_SendSellObjekt` `cm_EndCommandSync` `cm_AreQueuedCommandsDone` `cm_StepCommandQueue` | `0x004d25a9` |
| 14 | Prepare map | advance |  | Spawn fighters | No cart bookkeeping is needed. |  | `cut_SpawnCombatActor` `SelectTextureSet` | `0x004d2608` |
| 15 | Sync raided carts | advance |  | Spawn fighters | All queued commands are confirmed. |  | `cut_SpawnCombatActor` `SelectTextureSet` | `0x004d2604` |
| 16 | Spawn fighters | advance |  | Place carts and goods | The units standing in the arena scene are collected into ch_ContextCharacters. |  | `d3_TraverseSceneObjects` `d3_FindSceneObject` `d3_SetObjectVisible` `gm_ShuffleBytes` `gm_QueryEntities` `gm_FindRecordById` `gm_NextEntityQueryMatch` `d3_TransformPoint` `d3_LoadObjectFile` `d3_SetNodePosition` `d3_SetSubtreeVisible` | `0x004d270b` |
| 17 | Place carts and goods | advance |  | Block border | Carts and crates are placed. |  | `d3sm_Rebuild` | `0x004d297a` |
| 18 | Block border | advance |  | Arena ready | The rim is blocked. |  | `gm_GetBuildingTechEffect` | `0x004d2a21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `advance` | next step | The current setup step is finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 2 | 1 = cart raid, 2 = building attack, 4 = mountain pass ambush, 8 = cart raid inside town | Fight type byte at cutscene +0x7c. |
| `special_site` | input | bool | 0 |  | gm_CheckEntityType on the target building returns nonzero. In that branch the categories 0x10, 0xc, 0xb and 0xd (robber camp, quarry, forest, mine) are tested. |
| `category` | input | int | 4 | 4 = thieves' den line, 11 = forest plot (Waldstueck), 12 = quarry (Steinbruch), 13 = mine, 16 = robber camp (Raeuberlager), 19 = town guard (Stadtwache) | Category byte of the target building's prototype. |
| `level` | input | int | 1 | 1..3 | Building level 1 to 3, used for thieves' dens and guard houses. |
| `type_two` | input | int | 0 | 0 = mercenaries (Soeldner), 1 = robbers (Raeuber), 2 = thieves (Diebe) | cut_GetBuildingCombatType of the building at cutscene +0x10c, the aggressor's (party one's) home building, which also receives the plunder in a cart raid. The value is kept from the last fight when the building is not found. |
| `type_target` | input | int | 0 | 0 = mercenaries (Soeldner), 1 = robbers (Raeuber), 2 = thieves (Diebe) | cut_GetBuildingCombatType of the target building at cutscene +0x14. The value is kept from the last fight when the building is not found. |
| `local_is_host` | input | bool | 1 |  | cut_CombatActive (the cutscene's owning player id) equals the local player's id. |
| `scenario` | output | int | 0 | 0 = none loaded, 1 = STADT, 2 = BERGPASS, 3 = RAEUBERLAGER, 4 = STEINBRUCH, 5 = WALDSTUECK, 6 = MINE, 7 = SCHMUGGLERLOCH, 8 = UNTERSCHLUPF, 9 = DIEBESGILDE, 10 = STADTWACHE_KLEIN, 11 = STADTWACHE_MITTEL, 12 = STADTWACHE_GROSS | Scenario scene that was loaded. |
| `border` | output | int | 10 | 10..15 | Width in map cells of the blocked rim around the arena (15 in the robber camp). |
| `shared_voices` | output | bool | 0 |  | 1 when both sides use the same voice set, so it is loaded once. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_SetupBattleArena` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d1ff0` | [`cut_SetupBattleArena.c`](../../../../src/Develop/DieGildeAddOn/game/cut_SetupBattleArena.c) |

## Notes

- Symbol names and roles disagree: cut_CombatDefenderEntity is the party at cutscene +0x34 whose team list is +0xc0, spawns at dummy_OFFENSE_ENTRY and receives the plunder, so it acts as the aggressor. cut_CombatAttackerEntity (+0x38, team list +0x80, dummy_DEFENSE_ENTRY) is the party under attack. The machines call them party one (aggressor) and party two (attacked).
- GOLDTL status is NEAR_MATCHING. Every branch, call and string reference of 0x004d1ff0 was compared with the C body and agrees. The table resets (0x4d2170 to 0x4d21f0: start and end addresses, counts 0x20, 0x400, 0x40, 0x80, 0x10e0, strides 0x14, 0x21c and 0x20), the float constants (1.1 at 0x664ef8 for the arena scale, 1.2 at 0x6629d8, 1.4f at 0x662998 for the damage factor) and the four index formulas of the border loop (0x4d2988 to 0x4d2a1a) were also compared and agree with cut_SetupBattleArena.c:206 to 226, 313, 349 and 442 to 461.
- Cart entity types 0x134, 0x135 and 0x136 select the small, medium and large cart model.
- The sample bank globals are named Attacker* for the building at +0x10c and Defender* for the building at +0x14.

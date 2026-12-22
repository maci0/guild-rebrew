# Building interior visit

Generated from [`data/ui/ui-d2-enter-gebaeude-interior.json`](../../data/ui/ui-d2-enter-gebaeude-interior.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Takes the player from the town view into a building (Gebaeude) and back. It checks that entry is allowed, loads or reuses the interior scene, runs the interior screen that fits the building type and restores the town scene and camera when that screen returns.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-enter-gebaeude-interior)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 17 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![Building interior visit](../../svg/ui/ui-d2-enter-gebaeude-interior.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Outside" as s0
    state "May the building be entered?" as s1
    state "Entry refused" as s2
    state "Save view and claim a scene slot" as s3
    state "Load the interior scene" as s4
    state "Switch to the interior" as s5
    state "Pick the interior loop" as s6
    state "Holzfaeller (lumberjack) HUD" as s7
    state "Steinbruch (quarry) HUD" as s8
    state "Schmiede (smithy) HUD" as s9
    state "Raeuber (robber camp) HUD" as s10
    state "Kontor (trading post) HUD" as s11
    state "Friedhof (graveyard) actions" as s12
    state "Zigeuner (gypsy camp) HUD" as s13
    state "Standard interior loop" as s14
    state "Leave the interior" as s15
    state "Back outside" as s16
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [!can_enter]
    s1 --> s3
    s3 --> s6: [context == 0]
    s3 --> s4: [context == -1 || slot_dirty]
    s3 --> s5
    s4 --> s5: loaded
    s5 --> s6: ready
    s6 --> s7: [building_type == 0x1e]
    s7 --> s15: leave
    s6 --> s8: [building_type == 0x1f]
    s8 --> s15: leave
    s6 --> s9: [building_type == 0x20]
    s9 --> s15: leave
    s6 --> s10: [building_type == 0x27]
    s10 --> s15: leave
    s6 --> s11: [building_type == 0x47]
    s11 --> s15: leave
    s6 --> s12: [building_type ≥ 0x48 && building_type ≤ 0x4a]
    s12 --> s15: leave
    s6 --> s13: [building_type ≥ 0x4e && building_type ≤ 0x50]
    s13 --> s15: leave
    s6 --> s14
    s14 --> s15: leave
    s15 --> s16: ready
    s2 --> [*]
    s16 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Outside |  | initial | The player is in the town view. No building interior is loaded for viewing. |  |
| May the building be entered? |  | choice | The player wants to go inside and the game decides whether that is allowed. gm_CanEnterGebaeude decides, for example by ownership, opening state or legal status. |  |
| Entry refused |  | final | The building cannot be entered. The pending entry flag is cleared and nothing changes on screen. |  |
| Save view and claim a scene slot |  | choice | The town camera is remembered, selections are cleared, footstep sounds switch to the indoor set and a scene context is assigned to the building. |  |
| Load the interior scene |  | normal | The scene is not in memory. Two frames are drawn with overlays suppressed (mask 0x603c7), then the scene file is loaded. |  |
| Switch to the interior |  | normal | The interior becomes the active scene: main room found, floor detail applied, furniture set up, the scene's enter script called and the camera placed. |  |
| Pick the interior loop |  | choice | Some building types have their own interior screen. All others use the standard interior loop. |  |
| Holzfaeller (lumberjack) HUD | `0x1e` | normal | The player is inside and this screen's own loop runs until the player leaves. Function d2_RunHolzfaellerInteriorHud. | [Holzfaeller interior HUD](ui-d2-holzfaeller-interior-hud.md) |
| Steinbruch (quarry) HUD | `0x1f` | normal | The player is inside and this screen's own loop runs until the player leaves. Function d2_RunSteinbruchInteriorHud. | [Steinbruch (quarry) interior HUD](ui-d2-steinbruch-interior-hud.md) |
| Schmiede (smithy) HUD | `0x20` | normal | The player is inside and this screen's own loop runs until the player leaves. Function d2_RunSchmiedeInteriorHud. | [Schmiede interior menu loop](ui-d2-schmiede-interior-hud.md) |
| Raeuber (robber camp) HUD | `0x27` | normal | The player is inside and this screen's own loop runs until the player leaves. Function d2_RunRaeuberInteriorHud. | [Raeuber interior HUD loop](ui-d2-raeuber-interior-hud.md) |
| Kontor (trading post) HUD | `0x47` | normal | The player is inside and this screen's own loop runs until the player leaves. Function d2_RunKontorTradeHud. | [Kontor trade HUD loop](ui-d2-kontor-trade-hud.md) |
| Friedhof (graveyard) actions | `0x48` | normal | The player is inside and this screen's own loop runs until the player leaves. Function d2_RunFriedhofActions. | [Friedhof action menu](ui-d2-friedhof-actions.md) |
| Zigeuner (gypsy camp) HUD | `0x4e` | normal | The player is inside and this screen's own loop runs until the player leaves. Function d2_RunZigeunerInteriorHud. | [Zigeuner (gypsy camp) interior HUD](ui-d2-zigeuner-interior-hud.md) |
| Standard interior loop |  | normal | The common walk around interior with clickable room objects (d2_RunDefaultBuildingInterior). |  |
| Leave the interior |  | normal | Selections are cleared, the scene's graphics script is asked to exit and awaited, the scene's leave script runs, sounds are freed and the town scene and camera are restored. |  |
| Back outside |  | final | d2_InteriorBuilding is 0 again and the player sees the town. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Outside | enter |  | May the building be entered? | The HUD loop asks to go inside a building. |  | `gm_CanEnterGebaeude` | `0x005a80e1` |
| 1 | May the building be entered? | automatic | `!can_enter` | Entry refused | Entry is not allowed for this player right now. |  |  | `0x005a80e1` |
| 2 | May the building be entered? | automatic |  | Save view and claim a scene slot | Entry is allowed. The base frame depth is raised so that dialogs opened inside count from here. |  | `sv_ResetSelectionState` `sv_ClearObjectSelection` `init_AllocateGebaeudeSceneSlot` | `0x005a8118` |
| 3 | Save view and claim a scene slot | automatic | `context == 0` | Pick the interior loop | Scene slot 0 means the building has no interior scene of its own. The interior loop runs over the current scene. This path skips the store of d2_InteriorBuilding (0x005a81f7), so the interior loop and the teardown get whatever d2_InteriorBuilding held before. |  |  | `0x005a819e` |
| 4 | Save view and claim a scene slot | automatic | `context == -1 \|\| slot_dirty` | Load the interior scene | The building's voices are loaded and the scene must be read from disk first. |  | `sb_LoadBuildingVoiceBanks` `main_RunFrameLoop` | `0x005a81b5` |
| 5 | Save view and claim a scene slot | automatic |  | Switch to the interior | The scene is still in memory from an earlier visit. |  | `sb_LoadBuildingVoiceBanks` | `0x005a81ad` |
| 6 | Load the interior scene | loaded |  | Switch to the interior | The interior scene has been loaded. |  | `init_LoadGebaeudeScene` | `0x005a81e9` |
| 7 | Switch to the interior | ready |  | Pick the interior loop | The camera goes to the owner's saved position in own buildings and to the visitor position otherwise (class 0x1c buildings always use the default). |  | `gm_QueryEntities` `d3_SelectSceneContext` `d3_InitUniverse` `d3_UpdateBuildingView` `d3_SetupInteriorScene` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x005a824d` |
| 8 | Pick the interior loop | automatic | `building_type == 0x1e` | Holzfaeller (lumberjack) HUD | Building type 0x1e has a dedicated interior screen. |  | `d2_RunHolzfaellerInteriorHud` `d3_HideSubtreeEntries` | `0x005a84b8` |
| 9 | Holzfaeller (lumberjack) HUD | leave |  | Leave the interior | The player left the interior screen. Only for this type the scene subtree of building field +0x71 is hidden again afterwards (d3_HideSubtreeEntries at 0x005a84c7). |  |  | `0x005a852f` |
| 10 | Pick the interior loop | automatic | `building_type == 0x1f` | Steinbruch (quarry) HUD | Building type 0x1f has a dedicated interior screen. |  | `d2_RunSteinbruchInteriorHud` | `0x005a84d1` |
| 11 | Steinbruch (quarry) HUD | leave |  | Leave the interior | The player left the interior screen. |  |  | `0x005a852f` |
| 12 | Pick the interior loop | automatic | `building_type == 0x20` | Schmiede (smithy) HUD | Building type 0x20 has a dedicated interior screen. |  | `d2_RunSchmiedeInteriorHud` | `0x005a84aa` |
| 13 | Schmiede (smithy) HUD | leave |  | Leave the interior | The player left the interior screen. |  |  | `0x005a852f` |
| 14 | Pick the interior loop | automatic | `building_type == 0x27` | Raeuber (robber camp) HUD | Building type 0x27 has a dedicated interior screen. |  | `d2_RunRaeuberInteriorHud` | `0x005a84df` |
| 15 | Raeuber (robber camp) HUD | leave |  | Leave the interior | The player left the interior screen. |  |  | `0x005a852f` |
| 16 | Pick the interior loop | automatic | `building_type == 0x47` | Kontor (trading post) HUD | Building type 0x47 has a dedicated interior screen. |  | `d2_RunKontorTradeHud` | `0x005a84ec` |
| 17 | Kontor (trading post) HUD | leave |  | Leave the interior | The player left the interior screen. |  |  | `0x005a852f` |
| 18 | Pick the interior loop | automatic | `building_type >= 0x48 && building_type <= 0x4a` | Friedhof (graveyard) actions | Building type 0x48 to 0x4a has a dedicated interior screen. |  | `d2_RunFriedhofActions` | `0x005a84fa` |
| 19 | Friedhof (graveyard) actions | leave |  | Leave the interior | The player left the interior screen. |  |  | `0x005a852f` |
| 20 | Pick the interior loop | automatic | `building_type >= 0x4e && building_type <= 0x50` | Zigeuner (gypsy camp) HUD | Building type 0x4e to 0x50 has a dedicated interior screen. |  | `d2_RunZigeunerInteriorHud` | `0x005a8508` |
| 21 | Zigeuner (gypsy camp) HUD | leave |  | Leave the interior | The player left the interior screen. |  |  | `0x005a852f` |
| 22 | Pick the interior loop | automatic |  | Standard interior loop | Every other building type uses the standard interior loop. |  | `d2_RunDefaultBuildingInterior` | `0x005a8516` |
| 23 | Standard interior loop | leave |  | Leave the interior | The player left the building. |  |  | `0x005a852f` |
| 24 | Leave the interior | ready |  | Back outside | The town scene is active again and the saved camera position and rotation are put back. |  | `evt_RequestScriptExit` `evt_WaitForScriptExit` `d3snd_FreeObjectSoundBanks` `d3_CleanupBuildingScene` `d3_DeinitUniverse` `d3_SelectSceneContext` `d3_ResetWorldSceneState` | `0x005a85f8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_EnterGebaeudeInterior(building) | The world HUD loop carries out a pending building entry. |
| `loaded` | Scene load finished | The interior scene file has been read from disk. |
| `ready` | Setup or teardown step finished | The blocking setup or teardown calls of this phase have returned. |
| `leave` | Interior loop returns | The interior screen ended because the player left the building or a close was requested from outside. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_enter` | input | bool | 1 |  | gm_CanEnterGebaeude(building) is nonzero. |
| `context` | input | int | 1 |  | Scene context index from init_AllocateGebaeudeSceneSlot. 0 none, -1 not loaded. |
| `slot_dirty` | input | bool | 0 |  | The context's reload flag is set. |
| `building_type` | input | int | 32 |  | First byte of the building record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_EnterGebaeudeInterior` | native disassembly | NEAR_MATCHING | GOLDTL `0x005a80d0` | [`d2_EnterGebaeudeInterior.c`](../../../../src/Develop/Units/d2.v1/d2_EnterGebaeudeInterior.c) |

## Sub-machines

- [Room visit inside a building](ui-d2-enter-objekt-interior.md): Takes the player from a building's main room into one of its rooms (Objekt) and back. It loads or reuses the room scene, runs the screen that belongs to the room id and then restores the main room.

## Notes

- d2_EnterGebaeudeInterior clears d2_InsideBuildingActive only when entry is refused (0x005a80ed is its only write of 0x7e2700). After a successful visit the flag is left for d3_UpdateBuildingInteriorState, which the dedicated interior loops call.
- The teardown runs for every path, also for scene slot 0: d3_CleanupBuildingScene(d2_InteriorBuilding), d3_DeinitUniverse(3), d3_SelectSceneContext(saved context), then d2_InteriorBuilding is set to 0 (0x005a85e0). When the slot is not -1 its scene record field +0x1043378 and 0x6b89c0 are cleared first (0x005a8523).
- The C body is SIZE_MISMATCH in GOLDTL (1488 bytes) and GOLD, NEAR_MATCHING in GOLDDETL. Call order and the type switch were read from the GOLDTL listing. The switch covers types 0x1e to 0x50 through the jump table at 0x005a8640: 0x1e Holzfaeller, 0x1f Steinbruch, 0x20 Schmiede, 0x27 Raeuber, 0x47 Kontor, 0x48 to 0x4a Friedhof, 0x4e to 0x50 Zigeuner, everything else default.
- Camera placement, read from 0x005a82f8 to 0x005a843e and equal to the C body: in an own building the camera takes the default position +0x5c and rotation +0x90. In someone else's building of category 2 it takes the visitor position +0x114 and rotation +0x120 unless either vector is within 0.1 of zero, in which case it stays where the scene put it. Other categories do the same, except prototype class 0x1c, which always uses +0x5c and +0x90. The result is then stored as d3_SavedCameraPos and d3_CameraTargetRotation.
- Rooms inside a building are entered by d2_EnterObjektInterior (machine ui-d2-enter-objekt-interior) from within the interior loops.

# Room visit inside a building

Generated from [`data/ui/ui-d2-enter-objekt-interior.json`](../../data/ui/ui-d2-enter-objekt-interior.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [Building interior visit](ui-d2-enter-gebaeude-interior.md)

Takes the player from a building's main room into one of its rooms (Objekt) and back. It loads or reuses the room scene, runs the screen that belongs to the room id and then restores the main room.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-enter-objekt-interior)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 17 | 30 |  |

Reviewed: a second reader compared every transition with the code.

![Room visit inside a building](../../svg/ui/ui-d2-enter-objekt-interior.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "In the building's main room" as s0
    state "Save view, find the room scene" as s1
    state "Switch to the room scene" as s2
    state "Pick the room screen" as s3
    state "0x2d Workshop book" as s4
    state "0x33 Wache (guard room)" as s5
    state "0x2c Upgrade tree" as s6
    state "0x37 Mine" as s7
    state "0x107 Gilde (guild) information" as s8
    state "0x205 Friedhof Kapelle (graveyard chapel) menu" as s9
    state "0x211 Friedhof (graveyard) interior" as s10
    state "0x21b Seance menu" as s11
    state "0x276 Contact menu" as s12
    state "0x28a Fortune teller" as s13
    state "0x27f Theater" as s14
    state "Standard interior loop" as s15
    state "Return to the main room" as s16
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [scene_index == 0xfe]
    s1 --> s2: [scene_index == 0xff || slot_dirty]
    s1 --> s2
    s2 --> s3: ready
    s3 --> s4: [room_id == 0x2d]
    s4 --> s16: leave
    s3 --> s5: [room_id == 0x33]
    s5 --> s16: leave
    s3 --> s6: [room_id == 0x2c || room_id == 0x109]
    s6 --> s16: leave
    s3 --> s7: [room_id == 0x37]
    s7 --> s16: leave
    s3 --> s8: [room_id == 0x107]
    s8 --> s16: leave
    s3 --> s9: [room_id == 0x205]
    s9 --> s16: leave
    s3 --> s10: [room_id == 0x211]
    s10 --> s16: leave
    s3 --> s11: [room_id == 0x21b]
    s11 --> s16: leave
    s3 --> s12: [room_id == 0x276]
    s12 --> s16: leave
    s3 --> s13: [room_id == 0x28a]
    s13 --> s16: leave
    s3 --> s14: [room_id == 0x27f]
    s14 --> s16: leave
    s3 --> s15
    s15 --> s16: leave
    s16 --> s0: ready
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| In the building's main room |  | initial | The player is inside a building but in no special room. |  |
| Save view, find the room scene |  | choice | The room becomes sv_SelectedBuilding, the camera is remembered and the room's scene index is looked up. |  |
| Switch to the room scene |  | normal | The room scene becomes active, its enter script runs and the camera goes to the room's default position. |  |
| Pick the room screen |  | choice | The room id selects a dedicated screen. Ambient sound is switched off while it runs. |  |
| 0x2d Workshop book | `0x2d` | normal | The room's own screen runs until the player leaves it. Function d2_RunWorkshopBookHud. | [Workshop book HUD](ui-d2-workshop-book-hud.md) |
| 0x33 Wache (guard room) | `0x33` | normal | The room's own screen runs until the player leaves it. Function d2_RunWacheInteriorHud. | [Wache (guard house) interior HUD](ui-d2-wache-interior-hud.md) |
| 0x2c Upgrade tree | `0x2c` | normal | The room's own screen runs until the player leaves it. Function d2_RunUpgradeTechTreeHud. | [Upgrade tech tree HUD](ui-d2-upgrade-tech-tree-hud.md) |
| 0x37 Mine | `0x37` | normal | The room's own screen runs until the player leaves it. Function d2_RunMineInteriorHud. | [Mine interior HUD loop](ui-d2-mine-interior-hud.md) |
| 0x107 Gilde (guild) information | `0x107` | normal | The room's own screen runs until the player leaves it. Function d2_RunGildeInfoHud. | [Gilde info room HUD](ui-d2-gilde-info-hud.md) |
| 0x205 Friedhof Kapelle (graveyard chapel) menu | `0x205` | normal | The room's own screen runs until the player leaves it. Function d2_RunFriedhofKapelleMenu. | [Friedhofskapelle menu](ui-d2-friedhof-kapelle-menu.md) |
| 0x211 Friedhof (graveyard) interior | `0x211` | normal | The room's own screen runs until the player leaves it. Function d2_RunFriedhofInteriorHud. | [Friedhof interior menu](ui-d2-friedhof-interior-hud.md) |
| 0x21b Seance menu | `0x21b` | normal | The room's own screen runs until the player leaves it. Function d2_RunFriedhofSeanceMenu. | [Friedhof seance menu](ui-d2-friedhof-seance-menu.md) |
| 0x276 Contact menu | `0x276` | normal | The room's own screen runs until the player leaves it. Function d2_RunContactMenu. | [Zigeuner contact menu](ui-d2-contact-menu.md) |
| 0x28a Fortune teller | `0x28a` | normal | The room's own screen runs until the player leaves it. Function d2_RunFortuneTellerHud. | [Fortune teller menu](ui-d2-fortune-teller-hud.md) |
| 0x27f Theater | `0x27f` | normal | The room's own screen runs until the player leaves it. Function d2_RunTheaterInteriorHud. | [Theater interior HUD](ui-d2-theater-interior-hud.md) |
| Standard interior loop |  | normal | Rooms without a dedicated screen use the common interior loop with the room as argument. |  |
| Return to the main room |  | normal | Ambient sound returns, selections and status texts are cleared, the room's script is ended and the building's main room 0xfd becomes the rendered sector again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | In the building's main room | enter |  | Save view, find the room scene | A room object was chosen inside a building. The base frame depth is raised for the room's dialogs. |  | `sv_ResetSelectionState` `sv_ClearObjectSelection` | `d2_EnterObjektInterior.c:57` |
| 1 | Save view, find the room scene | automatic | `scene_index == 0xfe` | Pick the room screen | Scene index 0xfe marks a room without a scene of its own. Its screen runs over the current scene. |  |  | `d2_EnterObjektInterior.c:72` |
| 2 | Save view, find the room scene | automatic | `scene_index == 0xff \|\| slot_dirty` | Switch to the room scene | The room scene is not in memory (0xff) or must be reloaded, so it is loaded first with overlays suppressed. |  | `init_LoadObjektScene` | `d2_EnterObjektInterior.c:73` |
| 3 | Save view, find the room scene | automatic |  | Switch to the room scene | The room scene is already loaded. |  |  | `d2_EnterObjektInterior.c:78` |
| 4 | Switch to the room scene | ready |  | Pick the room screen | The player now sees the room. The building remembers the room id in its field +0x29. |  | `d3_SelectSceneContext` `d3_InitUniverse` `d3_UpdateBuildingView` `d3_SetupInteriorScene` `d3_SetNodePosition` `d3_SetObjectRotation` | `d2_EnterObjektInterior.c:79` |
| 5 | Pick the room screen | automatic | `room_id == 0x2d` | 0x2d Workshop book | Room id 0x2d opens this screen. |  | `d2_RunWorkshopBookHud` | `d2_EnterObjektInterior.c:106` |
| 6 | 0x2d Workshop book | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 7 | Pick the room screen | automatic | `room_id == 0x33` | 0x33 Wache (guard room) | Room id 0x33 opens this screen. |  | `d2_RunWacheInteriorHud` | `d2_EnterObjektInterior.c:109` |
| 8 | 0x33 Wache (guard room) | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 9 | Pick the room screen | automatic | `room_id == 0x2c \|\| room_id == 0x109` | 0x2c Upgrade tree | Room id 0x2c or 0x109 opens this screen. |  | `d2_RunUpgradeTechTreeHud` | `d2_EnterObjektInterior.c:112` |
| 10 | 0x2c Upgrade tree | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 11 | Pick the room screen | automatic | `room_id == 0x37` | 0x37 Mine | Room id 0x37 opens this screen. |  | `d2_RunMineInteriorHud` | `d2_EnterObjektInterior.c:115` |
| 12 | 0x37 Mine | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 13 | Pick the room screen | automatic | `room_id == 0x107` | 0x107 Gilde (guild) information | Room id 0x107 opens this screen. |  | `d2_RunGildeInfoHud` | `d2_EnterObjektInterior.c:118` |
| 14 | 0x107 Gilde (guild) information | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 15 | Pick the room screen | automatic | `room_id == 0x205` | 0x205 Friedhof Kapelle (graveyard chapel) menu | Room id 0x205 opens this screen. |  | `d2_RunFriedhofKapelleMenu` | `d2_EnterObjektInterior.c:124` |
| 16 | 0x205 Friedhof Kapelle (graveyard chapel) menu | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 17 | Pick the room screen | automatic | `room_id == 0x211` | 0x211 Friedhof (graveyard) interior | Room id 0x211 opens this screen. |  | `d2_RunFriedhofInteriorHud` | `d2_EnterObjektInterior.c:127` |
| 18 | 0x211 Friedhof (graveyard) interior | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 19 | Pick the room screen | automatic | `room_id == 0x21b` | 0x21b Seance menu | Room id 0x21b opens this screen. |  | `d2_RunFriedhofSeanceMenu` | `d2_EnterObjektInterior.c:130` |
| 20 | 0x21b Seance menu | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 21 | Pick the room screen | automatic | `room_id == 0x276` | 0x276 Contact menu | Room id 0x276 opens this screen. |  | `d2_RunContactMenu` | `d2_EnterObjektInterior.c:133` |
| 22 | 0x276 Contact menu | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 23 | Pick the room screen | automatic | `room_id == 0x28a` | 0x28a Fortune teller | Room id 0x28a opens this screen. |  | `d2_RunFortuneTellerHud` | `d2_EnterObjektInterior.c:136` |
| 24 | 0x28a Fortune teller | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 25 | Pick the room screen | automatic | `room_id == 0x27f` | 0x27f Theater | Room id 0x27f opens this screen. |  | `d2_RunTheaterInteriorHud` | `d2_EnterObjektInterior.c:139` |
| 26 | 0x27f Theater | leave |  | Return to the main room | The player left the room screen. |  |  | `d2_EnterObjektInterior.c:146` |
| 27 | Pick the room screen | automatic |  | Standard interior loop | The room has no screen of its own, so the common interior loop runs for it. |  | `d2_RunDefaultBuildingInterior` | `d2_EnterObjektInterior.c:143` |
| 28 | Standard interior loop | leave |  | Return to the main room | The player left the room and goes back to the main room of the building. |  |  | `d2_EnterObjektInterior.c:146` |
| 29 | Return to the main room | ready |  | In the building's main room | The previous scene context, camera position and camera step values are restored, the building field +0x29 goes back to the main room 0xfd and the base frame depth is lowered again. For a room without its own scene (0xfe) the two camera step values are restored from locals that only the scene branch fills (d2_EnterObjektInterior.c:93 and 100), so they get whatever the stack held. |  | `d2_ClearStatusTextSlots` `evt_RequestScriptExit` `evt_WaitForScriptExit` `d3_DeinitUniverse` `d3_SelectSceneContext` `gm_QueryEntities` | `d2_EnterObjektInterior.c:168` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_EnterObjektInterior(room) | The player clicked a room object inside a building, or a pending room entry is carried out. |
| `ready` | Setup or teardown step finished | The blocking setup or teardown calls of this phase have returned. |
| `leave` | Room screen returns | The room screen ended because the player left the room or a close was requested from outside. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scene_index` | input | int | 1 | 254 = 0xfe no own scene, 255 = 0xff not loaded | Byte from init_SceneContextIndices for the room id. |
| `slot_dirty` | input | bool | 0 |  | The scene context's reload flag is set. |
| `room_id` | input | int | 45 |  | First word of the room record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_EnterObjektInterior` | C source | RELOC | GOLDTL `0x005a86a0` | [`d2_EnterObjektInterior.c`](../../../../src/Develop/Units/d2.v1/d2_EnterObjektInterior.c) |

## Notes

- RELOC in GOLD (0x0059f560), GOLDDETL (0x0058d3a0) and GOLDTL (1418 bytes each).
- GOLD opens the fortune teller screen (d2_RunFortuneTellerHud, GOLD 0x005d9c70) for room id 0x28a.
- The English glosses of the room ids come from the called function names. Room ids 0x2c and 0x109 share the upgrade tree screen.

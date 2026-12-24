# Gebaeude (building) visit

Generated from [`data/game-rules/gebaeude-visit.json`](../../data/game-rules/gebaeude-visit.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

gm_RunGebaeudeVisit takes the player inside a building: it checks entry, plays the door sound, then loops over rooms, loading each interior scene and running the room menu until the player leaves, and finally restores the city view.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gebaeude-visit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 10 | `d2_VisitedBuilding` |

Reviewed: a second reader compared every transition with the code.

![Gebaeude (building) visit](../../svg/game-rules/gebaeude-visit.svg)

```mermaid
stateDiagram-v2
    state "In the city" as s0
    state "May the player enter?" as s1
    state "Find the current room" as s2
    state "Room menu running" as s3
    state "Between rooms" as s4
    [*] --> s0
    s0 --> s1: visit
    s1 --> s0: [!can_enter]
    s1 --> s2
    s2 --> s3: [room_found && scene_ready]
    s2 --> s3: [room_found]
    s2 --> s4
    s3 --> s4: menu-returns [visited_cleared]
    s3 --> s4: menu-returns
    s4 --> s2: frame [loop_alive]
    s4 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| In the city |  | initial | The player is in the city view and no building is being visited. |  |
| May the player enter? |  | choice | Entry can be refused by gm_CanEnterGebaeude, for example for a closed building. |  |
| Find the current room |  | choice | Top of the visit loop: the room object for the current room type is looked up in the building. |  |
| Room menu running |  | normal | The interior scene is shown and the menu of this room type runs until the player moves on. The child machine lists the room menus. | [Room menu dispatcher](gebaeude-visit-room-dispatch.md) |
| Between rooms |  | normal | The room was cleaned up; the loop waits for the frame loop to say whether the visit goes on. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | In the city | visit |  | May the player enter? | The player tries to enter a building. |  |  | `gm_RunGebaeudeVisit.c:99` |
| 1 | May the player enter? | automatic | `!can_enter` | In the city | Entry is refused and the player stays in the city. | `inside = 0`<br>returns `0` |  | `gm_RunGebaeudeVisit.c:113` |
| 2 | May the player enter? | automatic |  | Find the current room | The requested room type is stored in building +0x29, the camera position is saved, selections are cleared (and d2_VisitedBuilding when the room argument is 0) and a door sound plays: one voice for an own building, another for a foreign business. | `door_sound = own_building ? 1 : 2` | `d2_ResetUiInputAndBounds` `main_RunFrameLoop` `sv_ResetSelectionState` `sv_ClearObjectSelection` `sb_PlayVoice` `gm_QueryEntities` `sb_LoadBuildingVoiceBanks` | `gm_RunGebaeudeVisit.c:135` |
| 3 | Find the current room | automatic | `room_found && scene_ready` | Room menu running | The room's scene context byte is 0xfe, so the menu starts without any scene setup; d2_VisitedBuilding keeps whatever value it had. |  | `gm_QueryEntities` `d2_DispatchTutorialInput` | `gm_RunGebaeudeVisit.c:150` |
| 4 | Find the current room | automatic | `room_found` | Room menu running | The room becomes current: its object scene is loaded only when the context byte is 0xff or the per context flag at VISIT_FLAGS is set, otherwise the loaded scene is reused. The universe is rebuilt for the room's context, d2_VisitedBuilding is set, the camera is placed, and in a foreign building of category 1 or 8 the visitor camera spot is used when it is defined. Then the menu starts. | `inside = 1` | `gm_QueryEntities` `init_LoadObjektScene` `d3_DeinitUniverse` `d3_SelectSceneContext` `d3_InitUniverse` `ch_PreloadBuildingMotions` `d3_UpdateBuildingView` `d3_SetupInteriorScene` `d2_DispatchTutorialInput` | `gm_RunGebaeudeVisit.c:151` |
| 5 | Find the current room | automatic |  | Between rooms | No room of the wanted type exists; the loop idles for a frame. |  |  | `gm_RunGebaeudeVisit.c:148` |
| 6 | Room menu running | menu-returns | `visited_cleared` | Between rooms | The player chose to leave: room scripts are stopped, the scene is cleaned up and the dialog loop is asked to close. | `inside = 0` | `evt_RequestScriptExit` `d3_CleanupBuildingScene` `d3_DeinitUniverse` | `gm_RunGebaeudeVisit.c:377` |
| 7 | Room menu running | menu-returns |  | Between rooms | The player went to another room: gm_ChangeBuildingRoom stored the new room type in building +0x29, closed the menu and played the RaumWechseln sound; then room scripts are stopped and the scene is cleaned up. |  | `gm_ChangeBuildingRoom` `evt_RequestScriptExit` `d3_CleanupBuildingScene` | `gm_RunGebaeudeVisit.c:374` |
| 8 | Between rooms | frame | `loop_alive` | Find the current room | The visit continues with the next room. |  |  | `gm_RunGebaeudeVisit.c:381` |
| 9 | Between rooms | frame |  | In the city | The visit ends: the city scene and the saved camera are restored and the leaving sound plays. | `inside = 0`<br>`door_sound = 3` | `sv_ResetSelectionState` `sv_ClearObjectSelection` `d3snd_FreeObjectSoundBanks` `d3_SelectSceneContext` `d3_ResetWorldSceneState` `sb_PlayVoice` | `gm_RunGebaeudeVisit.c:400` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | gm_RunGebaeudeVisit(building, room) | The player clicks a building entrance in the city view. |
| `menu-returns` | Room menu returns | The room HUD ended: the player chose another room or the exit. |
| `frame` | main_RunFrameLoop returns | One pass of the visit loop ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_enter` | input | bool | 1 |  | gm_CanEnterGebaeude(building) allows entry. |
| `own_building` | input | bool | 1 |  | The building owner slot +0x27 is the local player. |
| `room_found` | input | bool | 1 |  | The building has a room object of the type stored at building +0x29. |
| `scene_ready` | input | bool | 0 |  | The room's byte in init_SceneContextIndices is 0xfe. Then the whole scene setup of lines 148 to 216 is skipped, including the write of d2_VisitedBuilding and the camera placement; what 0xfe stands for is not established. |
| `visited_cleared` | input | bool | 0 |  | The room menu cleared d2_VisitedBuilding, which means the player walked out. |
| `loop_alive` | input | bool | 1 |  | main_RunFrameLoop(gm_RunGebaeudeVisit, 0x67fff) returned nonzero. |
| `inside` | output | bool | 0 |  | d2_VisitedBuilding points at the building. |
| `door_sound` | output | int | 0 | 1 = EigenesGebaeudeBetreten_s, 2 = FremdesGeschaeftBetreten_s, 3 = GebaeudeVerlassen_s | Door voice played. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunGebaeudeVisit` | C source | RELOC | GOLDTL `0x005a76b0` | [`gm_RunGebaeudeVisit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunGebaeudeVisit.c) |
| `gm_ChangeBuildingRoom` | C source | RELOC | GOLDTL `0x005a7320` | [`gm_ChangeBuildingRoom.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ChangeBuildingRoom.c) |

## Sub-machines

- [Room menu dispatcher](gebaeude-visit-room-dispatch.md): Inside a building the type id of the current room object selects one of 44 room menus (45 room types; 0xe5 and 0xe6 share the church menu), or the default interior for plain rooms. Tutorial hooks 0x19 and 0x1a fire before and after the menu.

## Notes

- The scene load is also forced when the context byte is 0xff or the per context flag at VISIT_FLAGS is set.
- VISIT_MSG, VISIT_FLAGS and VISIT_STRIDE differ per edition (GoldTL 0x7746d0, 0x1043695, 0x3dc; GOLDDETL 0x71d7ec, 0xfe8595, 0x3dc; GOLD 0x6f2314, 0xfd7f75, 0x3e0).
- gm_ChangeBuildingRoom is called while the menu runs, by d2_UpdateBuildingCameraAndUi and by the ground plan (d2_UpdateBuildingGroundplan). It takes either a room type or the number of a state 2 room object, and leaves the menu by setting d2_DialogCloseRequested to the current frame loop depth.
- Called from d2_RunWorldHudLoop.

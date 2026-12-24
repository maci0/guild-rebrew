# World HUD loop (town view)

Generated from [`data/ui/ui-d2-world-hud-loop.json`](../../data/ui/ui-d2-world-hud-loop.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Main loop of the 3D town view. Setup saves the mouse bounds and starts ambience; each frame handles jail, camera, chimney smoke, the build button, entering the selected building and the pending building entry flag; teardown restores cursor and bounds.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-world-hud-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 6 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![World HUD loop (town view)](../../svg/ui/ui-d2-world-hud-loop.svg)

```mermaid
stateDiagram-v2
    state "Setup" as s0
    state "Town view frame loop" as s1
    state "In d2_ShowBuildingMenu" as s2
    state "In d2_EnterGebaeudeInterior" as s3
    state "In gm_RunGebaeudeVisit" as s4
    state "Teardown" as s5
    [*] --> s0
    s0 --> s1: call
    s1 --> s2: build-btn
    s2 --> s1: returned
    s1 --> s3: enter-click [uiFlag1 && !locked && hasInterior && tutorialOk]
    s1 --> s4: enter-click [uiFlag1 && !locked && !warehouse && tutorialOk]
    s1 --> s1: request-entry
    s1 --> s1: frame [insidePending && !haveObjekt]
    s1 --> s1: frame [insidePending && locked]
    s1 --> s3: frame [insidePending && hasInterior]
    s1 --> s4: frame [insidePending && !warehouse]
    s1 --> s1: frame [insidePending && warehouse]
    s1 --> s1: dbl-click
    s3 --> s1: returned
    s4 --> s1: returned
    s1 --> s5: exit
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Setup |  | initial | Resets the world scene, rebuilds floor geometry if dirty, saves mouse bounds. With client mode bit 4 it may open d2_ChooseWappen; with bit 1 on turn tick 1 it snaps the camera to the first own building that is not the residence. |  |
| Town view frame loop |  | normal | Loop flags 0x67fff. Calls lc_PlayerInJail while the jail byte is positive, d3_UpdateCameraController, d3_HandleCameraLevelKey and d2_HandleMarketSquareObjects each frame. | [World HUD chimney smoke phase](ui-d2-world-hud-smoke-phase.md) |
| In d2_ShowBuildingMenu |  | normal | The player is choosing a building to construct. | [Building menu (construct a new building)](ui-d2-building-menu.md) |
| In d2_EnterGebaeudeInterior |  | normal | Building interior screen. |  |
| In gm_RunGebaeudeVisit |  | normal | Visit of a building without an own interior HUD. |  |
| Teardown |  | final | Stops ambience, clears tooltip, banner and selection, resets cursor state, restores the saved mouse bounds and calls main_RunFrameLoop(0, 0x67fff). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Setup | call |  | Town view frame loop | The player arrives in the town view. Ambient sound starts and the game clock runs. | `inHud = 1` | `gm_GetSeason` `d3_ResetWorldSceneState` `d3_BuildFloorGeometry` `d2_ChooseWappen` `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `d3_SnapCameraToEntity` `snd_PlayMarketAmbient` `tb_SetCallbackPaused` | `d2_RunWorldHudLoop.c:76` |
| 1 | Town view frame loop | build-btn |  | In d2_ShowBuildingMenu | The player presses the build button in the info panel. |  | `d2_ShowBuildingMenu` | `d2_RunWorldHudLoop.c:176` |
| 2 | In d2_ShowBuildingMenu | returned |  | Town view frame loop | The player has closed the build menu and is back in the town view. |  |  | `d2_RunWorldHudLoop.c:177` |
| 3 | Town view frame loop | enter-click | `uiFlag1 && !locked && hasInterior && tutorialOk` | In d2_EnterGebaeudeInterior | The player clicks the selected building to go inside, and it has an interior the player may enter. |  | `d2_DispatchTutorialEvent` `d2_EnterGebaeudeInterior` | `d2_RunWorldHudLoop.c:187` |
| 4 | Town view frame loop | enter-click | `uiFlag1 && !locked && !warehouse && tutorialOk` | In gm_RunGebaeudeVisit | Also taken when the building has an interior but tutorial event 0x1b was refused. |  | `d2_DispatchTutorialEvent` `gm_RunGebaeudeVisit` | `d2_RunWorldHudLoop.c:190` |
| 5 | Town view frame loop | request-entry |  | Town view frame loop | Another part of the game asks the town view to walk into a building. | `insidePending = 1` |  | `d2_RunWorldHudLoop.c:201` |
| 6 | Town view frame loop | frame | `insidePending && !haveObjekt` | Town view frame loop | The requested building has no entry object, so the camera only centres on it. | `insidePending = 0` | `d3_FocusCameraOnEntity` | `d2_RunWorldHudLoop.c:225` |
| 7 | Town view frame loop | frame | `insidePending && locked` | Town view frame loop | The requested building is locked, so the request is dropped. | `insidePending = 0` |  | `d2_RunWorldHudLoop.c:205` |
| 8 | Town view frame loop | frame | `insidePending && hasInterior` | In d2_EnterGebaeudeInterior | The flag is not cleared on this path. |  | `d3_SnapCameraToEntity` `d2_EnterGebaeudeInterior` | `d2_RunWorldHudLoop.c:209` |
| 9 | Town view frame loop | frame | `insidePending && !warehouse` | In gm_RunGebaeudeVisit | The flag is not cleared on this path. |  | `d3_SnapCameraToEntity` `gm_RunGebaeudeVisit` | `d2_RunWorldHudLoop.c:213` |
| 10 | Town view frame loop | frame | `insidePending && warehouse` | Town view frame loop | The requested building is a warehouse, which has no visit screen, so the camera only centres on it. | `insidePending = 0` | `d3_FocusCameraOnEntity` | `d2_RunWorldHudLoop.c:217` |
| 11 | Town view frame loop | dbl-click |  | Town view frame loop | Needs the right button up and no active camera animation. |  | `d3_FocusCameraOnEntity` | `d2_RunWorldHudLoop.c:173` |
| 12 | In d2_EnterGebaeudeInterior | returned |  | Town view frame loop | The player has left the building interior. |  |  | `d2_RunWorldHudLoop.c:231` |
| 13 | In gm_RunGebaeudeVisit | returned |  | Town view frame loop | The building visit has ended. |  |  | `d2_RunWorldHudLoop.c:231` |
| 14 | Town view frame loop | exit |  | Teardown | The town view frame loop reports that it is finished; this function does not show why. | `inHud = 0` | `snd_StopMarketAmbient` `d2_SetMouseTooltip` `d2_ShowStatusBanner` `sv_ResetSelectionState` `io_SetMouseCursorPos` `main_RunFrameLoop` | `d2_RunWorldHudLoop.c:233` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | d2_RunWorldHudLoop is entered. |
| `frame` | HUD frame | One frame of the town view. |
| `build-btn` | Info panel build button clicked | d2_DialogButtonAction != -1 and d2_CurrentElementId == d2_InfoPanelBuildBtnId. |
| `enter-click` | Click or drag on the selected building | The hovered building is the selected one and io_LeftButtonDragLock is set, or the left button was clicked with cursor state 0xb. |
| `request-entry` | d2_InsideBuildingActive set by other code | Code outside this loop marks a building as entered. |
| `dbl-click` | Double click on a hovered building | The player double clicks a building. |
| `returned` | Nested screen returns | The nested screen has closed. |
| `exit` | main_RunFrameLoop returns 0 | The town view frame loop ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlag1` | input | bool | 1 |  | gm_GetEntityUiFlags(local player, selected building) has bit 1. |
| `locked` | input | bool | 0 |  | Building byte +0x5a has bit 1. |
| `hasInterior` | input | bool | 1 |  | gm_CheckEntityType(building) != 0. |
| `warehouse` | input | bool | 0 |  | gm_IsWarehouse(building) != 0. |
| `tutorialOk` | input | bool | 1 |  | d2_DispatchTutorialEvent returns 1 (event 0x1b for interiors, 0x19 for visits). |
| `haveObjekt` | input | bool | 1 |  | d2_EnteredBuilding.objekt is not null. |
| `insidePending` | internal | bool | 0 |  | d2_InsideBuildingActive. |
| `inHud` | output | bool | 0 |  | gm_InWorldHud and d3snd_AmbientEnabled. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWorldHudLoop` | C source | RELOC | GOLDTL `0x0059a340` | [`d2_RunWorldHudLoop.c`](../../../../src/Develop/Units/d2.v1/d2_RunWorldHudLoop.c) |

## Sub-machines

- [Building menu (construct a new building)](ui-d2-building-menu.md): Build menu of the town view. The left window holds category buttons, the right window the buildable types of the selected category with their price. Clicking an affordable type hides the form and starts placement; a placed building sends command 0x0d and closes the menu.
- [World HUD chimney smoke phase](ui-d2-world-hud-smoke-phase.md): Local phase counter of the town view loop that switches building smoke scripts off outside opening hours and on inside them. It only advances; after one full day cycle it stays in phase 3.

## Notes

- On the pending entry paths that enter an interior or a visit, d2_InsideBuildingActive is left set by this function; whoever clears it is outside this file.
- GOLD is 1445 bytes, GOLDTL and GOLDDETL 1443; GOLD casts the cursor position to short.
- main_BaseFrameLoopDepth is set to main_FrameLoopDepth every frame.

# Building placement (lc_GebaeudeAusrichten)

Generated from [`data/ui/ui-lc-building-placement.json`](../../data/ui/ui-lc-building-placement.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Stadt bauen dialog](ui-d2-stadt-bauen-dialog.md)

Modal loop in which the player picks a free construction site for a new building. It loads the 3D variants of the building type, marks every unused site of the matching kind with a pennant, opens the city scroll map once, and then lets a ghost of the building follow the mouse, snapping to the nearest free site and turning green there or red elsewhere. A left click on a site asks to confirm the cost; the function returns the chosen site object and the variant file name, or 0. Called from d2_RunStadtBauenDialog and d2_ShowBuildingMenu, whose 'placing' states it details.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-lc-building-placement)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 22 |  |

Reviewed: a second reader compared every transition with the code.

![Building placement (lc_GebaeudeAusrichten)](../../svg/ui/ui-lc-building-placement.svg)

```mermaid
stateDiagram-v2
    state "Duplicate check" as s0
    state "Find variants" as s1
    state "Collect sites" as s2
    state "Load ghost" as s3
    state "City scroll map" as s4
    state "Placing ghost" as s5
    state "Cost confirmation" as s6
    state "Closing" as s7
    state "Site chosen" as s8
    state "Cancelled" as s9
    state "No free site" as s10
    state "Model missing" as s11
    [*] --> s0
    s0 --> s9: [owns_same_type2 && !confirm_dup]
    s0 --> s1: [!owns_same_type2 || confirm_dup]
    s1 --> s11: [groups == 0]
    s1 --> s2: [groups ＞ 0]
    s2 --> s9: [!prefix_ok]
    s2 --> s10: [prefix_ok && sites ≤ 0]
    s2 --> s3: [prefix_ok && sites ＞ 0]
    s3 --> s11: [!load_ok]
    s3 --> s4: [load_ok]
    s4 --> s5: [map_pick]
    s4 --> s7: [!map_pick && first_map]
    s4 --> s5: [!map_pick && !first_map]
    s5 --> s5: frame [near_site]
    s5 --> s5: frame [!near_site]
    s5 --> s4: map-button
    s5 --> s7: right-release
    s5 --> s6: left-click [near_site]
    s5 --> s5: left-click [!near_site]
    s6 --> s7: [confirm_cost]
    s6 --> s7: [!confirm_cost]
    s7 --> s8: [result]
    s7 --> s9: [!result]
    s8 --> [*]
    s9 --> [*]
    s10 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Duplicate check |  | initial, choice | For buildings of prototype class 2 the local player's buildings are searched (gm_StartFilteredEntitySearch(2, 4, player, 5, 2)) for one of the same type. |  |
| Find variants |  | choice | Up to 128 variant model paths are probed; one variant index is drawn at random for the result name, for type class 0x21 it is byte 9 of the local player's slot record != 1 instead. |  |
| Collect sites |  | choice | Unused construction sites of the building's kind are collected; each gets a waving pennant tinted 0xc0a080 and the one nearest to the camera is remembered. |  |
| Load ghost |  | choice | Scene lighting is refreshed, mouse buttons are cleared, the key scancode is set to 0x32 and a randomly chosen variant is loaded as the ghost at the position of the last pennant site, aligned to the terrain and tinted by whether a site is near. |  |
| City scroll map |  | choice | d2_RunCityScrollMapDialog shows the town map with the pennant sites. On the first frame it always opens because the scancode was preset to 0x32. |  |
| Placing ghost |  | normal | The ghost follows the mouse over the terrain; near a free site it snaps onto it facing the site's direction, shows no banner and is green, otherwise it shows the banner text at g_14ab2e4 and is red. On the first pass it also gets transparency key 0xdd. |  |
| Cost confirmation |  | choice | A message box shows the building name, its cost for the local player and a prototype value at +0x243; closing is requested either way. |  |
| Closing |  | choice | main_RunFrameLoop has returned 0. The ghost and the pennants are destroyed on both paths; with a result the ghost goes after the variant path is copied (0x00599318). |  |
| Site chosen |  | final | Returns the site object; name_aus holds the variant path picked at the start. |  |
| Cancelled |  | final | Returns 0 without building. Covers the refused duplicate warning, a missing site prefix, a refused cost and closing the map or right-clicking. |  |
| No free site |  | final | No unused construction site exists for this building; the message box text at g_14ab2e0 is shown and 0 is returned. |  |
| Model missing |  | final | No variant model was found or the chosen one failed to load; a 'Could not find/load 3D-Object-Group' text goes to ReportClientMessage and 0 is returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Duplicate check | automatic | `owns_same_type2 && !confirm_dup` | Cancelled | The player already has this one-per-player kind of building and declines to build another. |  | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x00598986` |
| 1 | Duplicate check | automatic | `!owns_same_type2 \|\| confirm_dup` | Find variants | No duplicate, or the player wants a second one anyway. |  |  | `0x0059898c` |
| 2 | Find variants | automatic | `groups == 0` | Model missing | Neither the base model file nor the first lettered variant (_A) exists. A missing base file alone does not stop the search (0x00598ac7). |  | `vfs_ResolvePath` `ReportClientMessage` | `0x00598afd` |
| 3 | Find variants | automatic | `groups > 0` | Collect sites | The variant paths are stored and the result variant is chosen. |  | `vfs_ResolvePath` `gm_RandomMod` | `0x00598b36` |
| 4 | Collect sites | automatic | `!prefix_ok` | Cancelled | The building type has no construction site kind; the function returns 0 without a message. |  | `lc_GetBauplatzPrefix` | `0x00598b94` |
| 5 | Collect sites | automatic | `prefix_ok && sites <= 0` | No free site | Every site of this kind is taken, so the player is told there is no room. |  | `d3_CollectUnusedSceneObjects` `d2_ShowModalMessageBox` | `0x00598be3` |
| 6 | Collect sites | automatic | `prefix_ok && sites > 0` | Load ghost | Pennants appear over all free sites and the site list is handed to the city map through d2_CityScrollMapObjects. |  | `d3_CollectUnusedSceneObjects` `d3_TransformPoint` `d3_LoadObjectFile` `d3_ChangeObjectTransparency` `d3_SetSubtreeColor` `d3_ApplyObjectAnimation` | `0x00598be9` |
| 7 | Load ghost | automatic | `!load_ok` | Model missing | The chosen variant model fails to load; the pennants are removed. |  | `ReportClientMessage` `d3_DestroyObject` | `0x00598dc0` |
| 8 | Load ghost | automatic | `load_ok` | City scroll map | The ghost appears and the first frame goes straight to the city map because of the preset scancode. | `colour = near_site ? 1 : 2` | `UpdateSceneLighting` `io_ClearInputButtonFlags` `gm_RandomMod` `d3_LoadObjectFile` `d3_AlignObjectToTerrain` `d3_FindNearestSceneObject` `d3_SetSubtreeColor` `d3_ComputeObjectWorldBounds` | `0x00598ee5` |
| 9 | City scroll map | automatic | `map_pick` | Placing ghost | The camera flies to the site picked on the map and the ghost is set down there. | `first_map = 0` | `d2_RunCityScrollMapDialog` `d3_AnimateCameraToObject` `d3_SetObjectGroundPosition` | `0x00598f2a` |
| 10 | City scroll map | automatic | `!map_pick && first_map` | Closing | Closing the map the first time without a pick ends placement after this frame. | `first_map = 0`<br>`close_req = 1`<br>`result = 0` | `d2_RunCityScrollMapDialog` | `0x00598f57` |
| 11 | City scroll map | automatic | `!map_pick && !first_map` | Placing ghost | Closing a later map leaves the ghost where it was. |  | `d2_RunCityScrollMapDialog` | `0x00598f61` |
| 12 | Placing ghost | frame | `near_site` | Placing ghost | The ghost is on or next to a free site: it snaps to the site, takes the site's rotation and is green. | `colour = 1` | `d3_FindNearestSceneObject` `d3_TransformPoint` `d3_SetNodePosition` `d3_ComputeObjectYawToTarget` `d3_SetObjectRotation` `d2_ShowStatusBanner` `d3_SetSubtreeColor` `d3_UpdateCameraController` `d3sm_RaycastScreenPoint` `d3_GridPointToWorld` `d3_AlignObjectToTerrain` `d3_BuildEulerRotationMatrix` `main_RunFrameLoop` | `0x00598f85` |
| 13 | Placing ghost | frame | `!near_site` | Placing ghost | No free site near the mouse: the ghost is red and the banner shows the text at g_14ab2e4. | `colour = 2` | `d3_FindNearestSceneObject` `d2_ShowStatusBanner` `d3_SetSubtreeColor` `d3_UpdateCameraController` `d3sm_RaycastScreenPoint` `d3_GridPointToWorld` `d3_SetNodePosition` `d3_AlignObjectToTerrain` `d3_BuildEulerRotationMatrix` `main_RunFrameLoop` | `0x00598ff5` |
| 14 | Placing ghost | map-button |  | City scroll map | The player opens the city scroll map to jump to another site. |  |  | `0x00598ee5` |
| 15 | Placing ghost | right-release |  | Closing | Right click gives up placement. | `close_req = 1`<br>`result = 0` |  | `0x0059902d` |
| 16 | Placing ghost | left-click | `near_site` | Cost confirmation | The player clicks while the ghost sits on a site and is asked to pay the cost. |  | `gm_CalcBuildingCost` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x00599194` |
| 17 | Placing ghost | left-click | `!near_site` | Placing ghost | A click away from any site does nothing. |  |  | `0x005991a2` |
| 18 | Cost confirmation | automatic | `confirm_cost` | Closing | The player accepts the cost; the site the ghost last snapped to becomes the result. | `close_req = 1`<br>`result = 1` |  | `0x00599226` |
| 19 | Cost confirmation | automatic | `!confirm_cost` | Closing | The player declines the cost; placement ends without building. | `close_req = 1`<br>`result = 0` |  | `0x00599230` |
| 20 | Closing | automatic | `result` | Site chosen | The pennants and the ghost are removed and the variant path is copied to name_aus. |  | `d3_DestroyObject` | `0x005992d5` |
| 21 | Closing | automatic | `!result` | Cancelled | The ghost and the pennants are removed and name_aus is set to an empty string. |  | `d3_DestroyObject` | `0x005992b9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | frame | One pass of the placement loop: the ghost follows the mouse over the terrain and snaps to the nearest free site. |
| `map-button` | city map / compass / key 0x32 | The player presses the left button on the HUD city map or compass button, or the last key scancode is 0x32 (DIK_M in DirectInput numbering), which opens the city scroll map. |
| `right-release` | right button released | The player releases the right mouse button to give up placing. |
| `left-click` | left click | The player clicks the left mouse button to build on the current site. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owns_same_type2` | input | bool | 0 |  | The building type has prototype class 2 and the local player already owns a building of this type. |
| `confirm_dup` | input | bool | 1 |  | The player answers yes to text 0x17f2, which warns about building a second one of this type. |
| `groups` | input | int | 2 | 0..128 | Number of 3D variant files gebaeude/*gb_<NAME>.ogr, then gebaeude/*gb_<NAME>_A.ogr, _B and so on, that resolve in the file system; the search stops at the first missing lettered file. |
| `prefix_ok` | input | bool | 1 |  | lc_GetBauplatzPrefix knows the construction site object prefix for this building type. |
| `sites` | input | int | 3 | 0.. | Unused construction site objects with that prefix in the scene, as collected by d3_CollectUnusedSceneObjects; each gets a BAU_WIMPEL pennant. |
| `load_ok` | input | bool | 1 |  | The randomly picked variant model loads (d3_LoadObjectFile returns an object). |
| `map_pick` | input | bool | 1 |  | The player clicks a site in the city scroll map dialog instead of closing it. |
| `near_site` | input | bool | 1 |  | d3_FindNearestSceneObject finds a free site close to the ghost's position this frame. |
| `confirm_cost` | input | bool | 1 |  | The player answers yes to text 0x17ef, which shows the cost from gm_CalcBuildingCost. |
| `colour` | internal | int | 0 | 0 = not yet tinted, 1 = green, on a site, 2 = red, no site | Frame slot iRot: the tint last applied to the ghost, so the colour is only changed when it differs. |
| `first_map` | internal | bool | 1 |  | Frame slot iFlag44: the city map has not been closed yet. Closing it the first time without a pick ends placement. |
| `close_req` | internal | bool | 0 |  | d2_DialogCloseRequested: main_RunFrameLoop returns 0 at the end of the frame and the loop ends. |
| `result` | output | bool | 0 |  | Frame slot iErgebnis is the chosen site object (returned and name_aus gets the variant path) or 0 (the ghost is destroyed and name_aus is emptied). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lc_GebaeudeAusrichten` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005988b0` | [`lc_GebaeudeAusrichten.c`](../../../../src/Develop/DieGildeAddOn/game/lc_GebaeudeAusrichten.c) |

## Notes

- lc_GebaeudeAusrichten is SIZE_MISMATCH in GOLDTL and GOLDDETL, so the flow was read from GOLDTL 0x005988b0 to 0x0059934d. GOLDDETL 0x0057e060 was disassembled too: its 789 instructions equal the GOLDTL ones after masking addresses (only trailing padding differs), and the same strings are pushed.
- The variant returned in name_aus is drawn once before the loop (frame slot 0x28, 0x00598b47), while the ghost model is drawn separately (0x00598d7d), so the model shown during placement can differ from the one returned.
- The ghost load block runs only once: the reload flag (frame slot 0x58) is cleared at 0x00598ee1 and never set again, so its destroy-and-reload branch for an existing ghost is unreachable.
- Right release, a refused cost and a first map close all only set d2_DialogCloseRequested; the rest of the frame still runs before main_RunFrameLoop (handler 0x005988b0, flags 0x657c7) returns 0.
- io_LastKeyScancode (0x014cf950) is set to 0 at the start of each input drain (io_PollKeyboardInput, 0x004124b3), so a key does not stay set across drains and the city map does not reopen every frame.
- The placing states of ui-d2-stadt-bauen-dialog and ui-d2-building-menu both link here; the parent is the first of the two.
- Each frame the ghost follows the mouse only when d3_UpdateCameraController returns 0 (0x005990ea); while the camera controller handles the input the raycast and repositioning are skipped.

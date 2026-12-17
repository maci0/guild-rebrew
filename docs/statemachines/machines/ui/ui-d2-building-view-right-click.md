# Right click and Enter handling in the world and building views

Generated from [`data/ui/ui-d2-building-view-right-click.json`](../../data/ui/ui-d2-building-view-right-click.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Per frame input handler shared by the world HUD and building interiors. It decides what a right click or the Enter key means: confirm or dismiss the open action popup, leave a room for the building overview, leave the building for the town, or just clear the selection. Clicking a door inside a building changes the room.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-view-right-click)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 28 |  |

Reviewed: a second reader compared every transition with the code.

![Right click and Enter handling in the world and building views](../../svg/ui/ui-d2-building-view-right-click.svg)

```mermaid
stateDiagram-v2
    state "Town view" as s0
    state "Building overview" as s1
    state "Inside a room" as s2
    [*] --> s0
    s0 --> s0: right-click [popup_open && (popup_type == 0x11 || popup_type…]
    s0 --> s0: right-click [popup_open && popup_type == 0x87]
    s0 --> s0: right-click [popup_open]
    s0 --> s0: enter [popup_open]
    s1 --> s1: right-click [popup_open && (popup_type == 0x11 || popup_type…]
    s1 --> s1: right-click [popup_open && popup_type == 0x87]
    s1 --> s1: right-click [popup_open]
    s1 --> s1: enter [popup_open]
    s2 --> s2: right-click [popup_open && (popup_type == 0x11 || popup_type…]
    s2 --> s2: right-click [popup_open && popup_type == 0x87]
    s2 --> s2: right-click [popup_open]
    s2 --> s2: enter [popup_open]
    s1 --> s2: enter-room
    s0 --> s1: enter-building
    s1 --> s1: door-click [world_input && !something_selected]
    s2 --> s2: door-click [world_input && !something_selected]
    s2 --> s2: right-click [world_input && something_selected]
    s2 --> s2: right-click [world_input && !tutorial_allows]
    s2 --> s1: right-click [world_input && nested_loop]
    s2 --> s2: right-click [world_input && !nested_loop && camera_off_home]
    s2 --> s0: right-click [world_input && visited_view]
    s2 --> s1: right-click [world_input && !visited_view]
    s1 --> s1: right-click [world_input && something_selected]
    s1 --> s1: right-click [world_input && !tutorial_allows]
    s1 --> s0: right-click [world_input && nested_loop]
    s1 --> s1: right-click [world_input && camera_off_home]
    s1 --> s0: right-click [world_input]
    s0 --> s0: right-click [world_input]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Town view |  | initial | The player looks at the town. No building interior is open. |  |
| Building overview |  | normal | A building interior is open and no room is selected. |  |
| Inside a room |  | normal | A room of the building is shown; sv_SelectedBuilding names the room object. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Town view | right-click | `popup_open && (popup_type == 0x11 \|\| popup_type == 0x26 \|\| popup_type == 0x69)` | Town view | An action popup of type 0x11, 0x26 or 0x69 is open: the click is handed to the popup as its confirmation by setting the modal flag. | `modal_confirm = 1` | `io_ClearInputButtonFlags` | `0x00533125` |
| 1 | Town view | right-click | `popup_open && popup_type == 0x87` | Town view | The tutorial page is open: the click advances the tutorial directly. |  | `d2_StepTutorialStateMachine` `io_ClearInputButtonFlags` | `0x00533132` |
| 2 | Town view | right-click | `popup_open` | Town view | Any other popup is open: the click closes it by removing the control highlight. |  | `d2_HighlightSelectedControl` `io_ClearInputButtonFlags` | `0x0053313a` |
| 3 | Town view | enter | `popup_open` | Town view | Enter does the same as a right click on the open popup, and the key is consumed. | `modal_confirm = (popup_type == 0x11 \|\| popup_type == 0x26 \|\| popup_type == 0x69) ? 1 : modal_confirm` | `io_ClearInputButtonFlags` | `0x00533104` |
| 4 | Building overview | right-click | `popup_open && (popup_type == 0x11 \|\| popup_type == 0x26 \|\| popup_type == 0x69)` | Building overview | An action popup of type 0x11, 0x26 or 0x69 is open: the click is handed to the popup as its confirmation by setting the modal flag. | `modal_confirm = 1` | `io_ClearInputButtonFlags` | `0x00533125` |
| 5 | Building overview | right-click | `popup_open && popup_type == 0x87` | Building overview | The tutorial page is open: the click advances the tutorial directly. |  | `d2_StepTutorialStateMachine` `io_ClearInputButtonFlags` | `0x00533132` |
| 6 | Building overview | right-click | `popup_open` | Building overview | Any other popup is open: the click closes it by removing the control highlight. |  | `d2_HighlightSelectedControl` `io_ClearInputButtonFlags` | `0x0053313a` |
| 7 | Building overview | enter | `popup_open` | Building overview | Enter does the same as a right click on the open popup, and the key is consumed. | `modal_confirm = (popup_type == 0x11 \|\| popup_type == 0x26 \|\| popup_type == 0x69) ? 1 : modal_confirm` | `io_ClearInputButtonFlags` | `0x00533104` |
| 8 | Inside a room | right-click | `popup_open && (popup_type == 0x11 \|\| popup_type == 0x26 \|\| popup_type == 0x69)` | Inside a room | An action popup of type 0x11, 0x26 or 0x69 is open: the click is handed to the popup as its confirmation by setting the modal flag. | `modal_confirm = 1` | `io_ClearInputButtonFlags` | `0x00533125` |
| 9 | Inside a room | right-click | `popup_open && popup_type == 0x87` | Inside a room | The tutorial page is open: the click advances the tutorial directly. |  | `d2_StepTutorialStateMachine` `io_ClearInputButtonFlags` | `0x00533132` |
| 10 | Inside a room | right-click | `popup_open` | Inside a room | Any other popup is open: the click closes it by removing the control highlight. |  | `d2_HighlightSelectedControl` `io_ClearInputButtonFlags` | `0x0053313a` |
| 11 | Inside a room | enter | `popup_open` | Inside a room | Enter does the same as a right click on the open popup, and the key is consumed. | `modal_confirm = (popup_type == 0x11 \|\| popup_type == 0x26 \|\| popup_type == 0x69) ? 1 : modal_confirm` | `io_ClearInputButtonFlags` | `0x00533104` |
| 12 | Building overview | enter-room |  | Inside a room | A room becomes the shown part of the building. This handler only reads the result (sv_SelectedBuilding). |  |  | `0x0053361b` |
| 13 | Town view | enter-building |  | Building overview | A building interior was opened by other code. |  |  | `0x005336e6` |
| 14 | Building overview | door-click | `world_input && !something_selected` | Building overview | The player picked a door: the room change sound plays, the target room is stored at building +0x29, d2_DialogCloseRequested becomes depth - base depth + 1 so the caller reopens the new room, and the camera is put back on its stored spot. | `close_levels = nested_loop ? 2 : 1` | `sb_PlayVoice` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00533254` |
| 15 | Inside a room | door-click | `world_input && !something_selected` | Inside a room | The player picked a door. In a d2_VisitedBuilding view the room change sound plays and the target room is stored at building +0x29; in a d2_InteriorBuilding view with a selected room only the loops are closed (depth - base depth + 1), without sound. The camera is put back on its stored spot. | `close_levels = nested_loop ? 2 : 1` | `sb_PlayVoice` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00533254` |
| 16 | Inside a room | right-click | `world_input && something_selected` | Inside a room | The selection guard flag is set or a type 0x1d item is carried: the selection is reset and the right click is consumed. With only persons selected nothing happens here and the view stays. |  | `sv_ResetSelectionState` `io_ClearInputButtonFlags` | `0x00533342` |
| 17 | Inside a room | right-click | `world_input && !tutorial_allows` | Inside a room | The tutorial event for the open view returned 0 (the clock is paused or a lesson filter refused). This runs every frame, not only on a click: mouse and key input are cleared, so the click has no effect. |  | `d2_DispatchTutorialEvent` `io_ClearMouseAndKeyState` | `0x00533390` |
| 18 | Inside a room | right-click | `world_input && nested_loop` | Building overview | A nested frame loop is open, so the click ends one loop level. When d2_CameraUiFrameLoopDepth has reached the level below, the camera also starts flying back to its stored spot. | `close_levels = 1` | `d3_FreeObjectAnimation` `d3_AnimateCameraToStoredTransform` `sv_ResetSelectionState` | `0x0053346f` |
| 19 | Inside a room | right-click | `world_input && !nested_loop && camera_off_home` | Inside a room | The camera was moved away from its stored spot, so the first right click only flies it back; the room stays open. |  | `d3_AnimateCameraToStoredTransform` `sv_ResetSelectionState` | `0x00533526` |
| 20 | Inside a room | right-click | `world_input && visited_view` | Town view | In a d2_VisitedBuilding view, clearing the room also clears d2_VisitedBuilding, so one right click leaves the room and the building for the town. A room of type 0xf2 instead changes room through gm_ChangeBuildingRoom (not modelled). | `close_levels = 1` | `d2_DispatchTutorialEvent` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00533688` |
| 21 | Inside a room | right-click | `world_input && !visited_view` | Building overview | In a d2_InteriorBuilding view the player steps back from the room to the building overview. sv_SelectedBuilding is cleared, one loop level closes and the camera is placed on its stored transform. A room of type 0xf2 instead changes to the room gm_SetupEntityQuery finds (not modelled). | `close_levels = 1` | `d2_DispatchTutorialEvent` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00533672` |
| 22 | Building overview | right-click | `world_input && something_selected` | Building overview | The selection guard flag is set or a type 0x1d item is carried: the selection is reset and the right click is consumed. With only persons selected nothing happens here and the view stays. |  | `sv_ResetSelectionState` `io_ClearInputButtonFlags` | `0x00533342` |
| 23 | Building overview | right-click | `world_input && !tutorial_allows` | Building overview | The tutorial event for the open view returned 0 (the clock is paused or a lesson filter refused). This runs every frame, not only on a click: mouse and key input are cleared, so the click has no effect. |  | `d2_DispatchTutorialEvent` `io_ClearMouseAndKeyState` | `0x00533390` |
| 24 | Building overview | right-click | `world_input && nested_loop` | Town view | A nested frame loop is open, so the click ends one loop level and the interior closes. When d2_CameraUiFrameLoopDepth has reached the level below, the camera also starts flying back to its stored spot. | `close_levels = 1` | `d3_FreeObjectAnimation` `d3_AnimateCameraToStoredTransform` `sv_ResetSelectionState` | `0x0053346f` |
| 25 | Building overview | right-click | `world_input && camera_off_home` | Building overview | The camera was moved away from its stored spot, so the first right click only flies it back; the building stays open. |  | `d3_AnimateCameraToStoredTransform` `sv_ResetSelectionState` | `0x00533526` |
| 26 | Building overview | right-click | `world_input` | Town view | The camera is at its stored spot: both building pointers are cleared, the view closes one level and the camera is placed on the stored transform. | `close_levels = 1` | `d3_SetNodePosition` `d3_SetObjectRotation` | `0x0053365b` |
| 27 | Town view | right-click | `world_input` | Town view | In the town a right click plays the click sound when something was selected and clears the selection. |  | `sb_PlayVoice` `sv_ResetSelectionState` | `0x005330e9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `right-click` | right mouse button released | The player releases the right mouse button. |
| `enter` | Enter key (scancode 0x1c) | The player presses Enter. |
| `door-click` | interior door or stair selected | Inside a building the player selects an interior object that leads to another room. |
| `enter-building` | building entered | Other code opened a building interior (d2_VisitedBuilding or d2_InteriorBuilding set). |
| `enter-room` | room entered | Other code switched to a room of the building (sv_SelectedBuilding set). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `popup_open` | input | bool | 0 |  | An action popup is the active HUD popup (tp_d2_ActiveHudSlot). |
| `popup_type` | input | int | 0 |  | First byte of the popup's record. 0x11, 0x26 and 0x69 are popups with their own confirm logic, 0x87 is the tutorial page. |
| `world_input` | input | bool | 1 |  | Loop flag 0x800 is set: the view accepts world interaction. |
| `something_selected` | input | bool | 0 |  | Persons are selected (sv_SelectedPersonCount), the selection guard flag is set, or a carried item of type 0x1d is selected. Only the guard flag and the item make this handler reset the selection; with only persons selected the click is left alone here. |
| `tutorial_allows` | input | bool | 1 |  | d2_DispatchTutorialEvent returned nonzero for the per frame tutorial events of the open view (0x1a with d2_VisitedBuilding and the room type, 0x1c with d2_InteriorBuilding). It returns 0 while the game clock is paused (tb_TimerPaused, for example while a tutorial cue waits) or when a lesson filter returns 0. |
| `modal_confirm` | output | bool | 0 |  | d2_UiActionModalActive: 1 asks the popup's own handler to treat the input as its confirmation. |
| `close_levels` | output | int | 0 |  | Value written to d2_DialogCloseRequested: how many nested frame loops should end. |
| `nested_loop` | input | bool | 0 |  | main_FrameLoopDepth is greater than main_BaseFrameLoopDepth: a frame loop runs nested inside the base loop of this view. |
| `camera_off_home` | input | bool | 0 |  | Both the camera rotation (+0x84) and its position (+0x4c) differ from the stored transform d3_CameraTargetRotation / d3_SavedCameraPos by more than 0.1 on some axis (CompareVector3WithinTolerance returns 0 for both). If either one is at home the leave logic runs. |
| `visited_view` | input | bool | 0 |  | The open building is d2_VisitedBuilding (its current room is stored at building +0x29), not d2_InteriorBuilding. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateBuildingCameraAndUi` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00533090` | [`d2_UpdateBuildingCameraAndUi.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingCameraAndUi.c) |

## Notes

- GOLDTL 0x00533090 (1798 bytes) is SIZE_MISMATCH in all three editions. Verified from the native body: the popup type compares 0x11, 0x26, 0x69, 0x87 and their three outcomes, the Enter scancode 0x1c, the 0x800, 0x100 and 8 flag tests, the tutorial event ids 0x1a and 0x1c, the room change call, the close request writes and the call order.
- Camera branch, read from 0x005333ba to 0x0053358e: a running camera animation (d3_ActiveCameraAnimation) is freed first; if the camera target already equals d3_SavedCameraPos within 0.1 the camera is also snapped to the stored position and rotation, so the leave logic below runs in the same click. With a nested frame loop and no snap, d2_DialogCloseRequested = 1; if d2_CameraUiFrameLoopDepth >= depth - 1 the camera flies back (d3_AnimateCameraToStoredTransform), d2_CameraUiFrameLoopDepth becomes depth - 1 and the scene object callback +0x18c is called with 3. Otherwise, when both the rotation and the position differ from the stored transform by more than 0.1, the camera only flies back; if either is within 0.1 the leave logic runs. Only with the camera at home does the leave logic at 0x00533548 run. A running animation with neither building pointer set ends the handler without action.
- Not modelled: a right click on a popup's own button writes -1 to the popup record field +0x70 and clears the modal flag (0x005331bd); room object 0xf2 leads to gm_SetupEntityQuery and a room change instead of leaving (0x0053361b); the scene object callback at +0x18c is called with 3 when the view is left (0x005334ce).
- After the input part the function refreshes the selection panels (flag 0x100), scrolls the camera at the screen edges for own buildings (flag 8) and recomputes d2_SelectedEntityUiFlags when the shown building or room changed.
- The frame handler address compared at 0x005330a8 is 0x59a340 in GOLDTL, 0x57f660 in GOLDDETL and 0x591600 in GOLD.
- The leave logic at 0x00533548 ends by placing the camera on the stored transform and jumps to the panel refresh at 0x005336bf; it does not call sv_ResetSelectionState or d3_AnimateCameraToStoredTransform.
- While an action popup is open the handler returns at 0x00533792 after the popup branch, so the selection panels, edge scrolling and UI flag refresh are skipped in those frames.

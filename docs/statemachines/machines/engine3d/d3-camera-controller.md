# Player camera controller

Generated from [`data/engine3d/d3-camera-controller.json`](../../data/engine3d/d3-camera-controller.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md)

d3_UpdateCameraController is the per frame entry for player control of the town map camera. With a camera present and the game timer running it reads keyboard panning, mouse dragging and the height adjustment and stores the camera pose on the local player's entity. While the timer is paused or no camera exists it drops the pan flag and gives the mouse cursor back.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-controller)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Player camera controller](../../svg/engine3d/d3-camera-controller.svg)

```mermaid
stateDiagram-v2
    state "Player controls camera" as s0
    state "Held by UI" as s1
    state "Suspended" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: frame [!has_camera || paused]
    any_state --> s1: frame [ui_busy]
    any_state --> s0: frame [right_drag]
    any_state --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Player controls camera |  | initial | The player can scroll, drag, turn and raise the camera. The resulting pose becomes the new rest pose and is saved on the player's entity so it survives scene changes. | [Right button camera drag](d3-camera-mouse-drag.md) |
| Held by UI |  | normal | A rubber band selection or a tooltip is in progress, so mouse movement must not move the camera. The last pan flag is returned unchanged. |  |
| Suspended |  | normal | No camera or the game timer is paused. Camera input is ignored and the cursor is free. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `!has_camera \|\| paused` | Suspended | The game is paused or has no camera. A drag in progress is abandoned: the mouse limits go back to the full screen and the cursor is released. io_SetMouseCursorPos receives the cursor x for both coordinates (d3_UpdateCameraController:61), so the cursor is placed at (x, x), not at its old position. | `pan_active = 0`<br>`cursor_bypass = 1`<br>returns `0` | `io_SetMouseCursorPos` | `d3_UpdateCameraController:40` |
| 1 | any state | frame | `ui_busy` | Held by UI | The mouse is busy with a selection box or tooltip, so the camera keeps still this frame. | returns `pan_active` |  | `d3_UpdateCameraController:6` |
| 2 | any state | frame | `right_drag` | Player controls camera | The right button is down, so key and edge panning is skipped and only the mouse drag moves the camera. The pan flag of the last frame stays and still decides whether the pose is saved on the player's entity. | returns `pan_active` | `d3_UpdateCameraFromMouse` `d3_AdjustCameraHeight` `gm_GetEntityTableEntry` | `d3_UpdateCameraController:11` |
| 3 | any state | frame |  | Player controls camera | Normal play: keys and screen edges pan the camera, the wheel changes height, and the pose is stored for the player when it moved. | `pan_active = pan_input`<br>returns `pan_active` | `d3_PanCameraFromInput` `d3_UpdateCameraFromMouse` `d3_AdjustCameraHeight` `gm_GetEntityTableEntry` | `d3_UpdateCameraController:8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateCameraController() | Called once per frame from the game loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_camera` | input | bool | 1 |  | d3_ActiveCamera is not null. |
| `paused` | input | bool | 0 |  | tb_TimerPaused is nonzero: the game timer is stopped, as in menus. |
| `ui_busy` | input | bool | 0 |  | A selection box is being dragged (d3_SelectionBoxActive) or a scene tooltip is open (d2_SceneTooltipFormId is not -1). |
| `right_drag` | input | bool | 0 |  | io_MiddleButtonHeld (0x14ce8e8), the right button drag latch. |
| `pan_input` | input | bool | 0 |  | d3_PanCameraFromInput reported that keys or screen edges moved the camera. |
| `pan_active` | output | bool | 0 |  | d3_CameraPanActive, also the return value. |
| `cursor_bypass` | output | bool | 1 |  | CursorOsBypass: 1 lets the operating system cursor move freely, 0 means the game has captured it for a drag. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCameraController` | C source | RELOC | GOLDTL `0x0052c9b0` | [`d3_UpdateCameraController.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraController.c) |
| `d3_UpdateCameraController` | C source | RELOC | GOLD `0x00527680` | [`d3_UpdateCameraController.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraController.c) |

## Sub-machines

- [Cannon aiming view recoil](d3-cannon-aim-recoil.md): In the cannon minigame (d2_RunKanoneUI) the camera looks along the barrel. d3_UpdateCannonAimCamera rebuilds that view every frame and, after a shot, plays a recoil: the cannon model (node +0x98) is pushed back along the horizontal aim direction, rising over the first four ticks and returning over the rest of 0x54 (84) ticks. The camera itself is not shaken, and the aim vectors are frozen while the recoil plays.
- [Right button camera drag](d3-camera-mouse-drag.md): d3_UpdateCameraFromMouse turns mouse input into camera motion on the town map. Holding the right button captures the cursor and drags the camera over the map; also holding the left button switches to turning the camera, where vertical mouse movement raises and tilts it and horizontal movement turns it. Otherwise the wheel changes the camera height. All of it is ignored while a scripted camera animation runs.
- [Right button drag latch of d3_UpdateMouseDragCamera](d3-camera-debug-drag.md): d3_UpdateMouseDragCamera is a second mouse camera routine that only exists in GOLDTL. A latch (d3_CameraDragActive) remembers that the right button went down; while it is held the camera is moved from mouse deltas, with Tab selecting an alternate motion, and the latch drops when the button is released.
- [Scene editor free camera input](d3-free-camera-input.md): d3_UpdateFreeCameraInput lets the built-in scene editor move the selected debug node with the mouse. A left drag rotates it, a right drag moves it and the wheel pushes it along its view axis. During a drag the cursor is captured, and it is released when the buttons are up.
- [Screen edge preset camera views](d3-camera-edge-preset-view.md): Inside buildings and in battles the camera is fixed to preset views stored on the camera object: a main view plus optional left, right, upper and lower views. Moving the cursor to a screen edge glides the camera to the neighbouring view. A latch then waits for the cursor to leave the edge before another step is allowed.
- [Scripted camera animation](d3-camera-animation.md): A cutscene or script can take the camera away from the player by attaching an animation to it. d3_CameraAnimating is set while it plays, which blocks mouse control, and d3_UpdateCameraAnimAndSunRays frees the animation and returns control when it has finished.

## Notes

- d3_UpdateCameraFromMouse is skipped while main_LoopFlags has mask 0x8000 set (d3_UpdateCameraController:10), and d3_AdjustCameraHeight runs only when cut_CameraUpdateEnabled is set and Tab is not held (d3_UpdateCameraController:13).
- The camera pose is saved to the player's entity only in the outermost frame loop and outside buildings (d3_UpdateCameraController:16).
- CursorOsBypass is the shared cursor capture flag. Inside this part it is cleared by d3-camera-mouse-drag (0x0052c0f6) and d3-free-camera-input (0x0044923f, 0x00449311) and set again when those drags end and by the suspended branch here.
- GOLD (0x00527680) uses its own viewport size globals and cursor variable in the suspended branch (d3_UpdateCameraController:42-54). GOLDDETL twin at 0x005156d0.
- The flag read here, 0x14ce8e8 (C name io_MiddleButtonHeld), is the right button drag latch: io_UpdateMouseClickState sets its source (input state index 10, 0x14ce948) while DirectInput button 1 (the right button, swapped with the left when 0x6b5c94 is set) is down for more than 0x0f ticks or has moved more than 3 pixels (0x00411d2a, 0x00411d6b), and io_PopQueuedInputState copies it to 0x14ce8e8 (0x00412709). The middle button (DirectInput button 2) feeds state indices 12 to 15 only.

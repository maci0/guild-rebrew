# Screen edge preset camera views

Generated from [`data/engine3d/d3-camera-edge-preset-view.json`](../../data/engine3d/d3-camera-edge-preset-view.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

Inside buildings and in battles the camera is fixed to preset views stored on the camera object: a main view plus optional left, right, upper and lower views. Moving the cursor to a screen edge glides the camera to the neighbouring view. A latch then waits for the cursor to leave the edge before another step is allowed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-edge-preset-view)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 40 |  |

Reviewed: a second reader compared every transition with the code.

![Screen edge preset camera views](../../svg/engine3d/d3-camera-edge-preset-view.svg)

```mermaid
stateDiagram-v2
    state "Main view" as s0
    state "Left view" as s1
    state "Right view" as s2
    state "Upper view" as s3
    state "Lower view" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: frame [cooldown && edge == 0]
    any_state --> any_state: frame [cooldown]
    any_state --> s0: reset
    s0 --> s1: frame [edge == 1 && has_left]
    s0 --> s1: frame [edge == 1]
    s0 --> s2: frame [edge == 2 && has_right]
    s0 --> s2: frame [edge == 2]
    s0 --> s3: frame [edge == 3 && has_up]
    s0 --> s3: frame [edge == 3]
    s0 --> s4: frame [edge == 4 && has_down]
    s0 --> s4: frame [edge == 4]
    s0 --> s0: frame
    s1 --> s1: frame [edge == 1]
    s1 --> s0: frame [edge == 2]
    s1 --> s3: frame [edge == 3 && has_up]
    s1 --> s3: frame [edge == 3]
    s1 --> s4: frame [edge == 4 && has_down]
    s1 --> s4: frame [edge == 4]
    s1 --> s1: frame
    s2 --> s0: frame [edge == 1]
    s2 --> s2: frame [edge == 2]
    s2 --> s3: frame [edge == 3 && has_up]
    s2 --> s3: frame [edge == 3]
    s2 --> s4: frame [edge == 4 && has_down]
    s2 --> s4: frame [edge == 4]
    s2 --> s2: frame
    s3 --> s1: frame [edge == 1 && has_left]
    s3 --> s1: frame [edge == 1]
    s3 --> s2: frame [edge == 2 && has_right]
    s3 --> s2: frame [edge == 2]
    s3 --> s3: frame [edge == 3]
    s3 --> s0: frame [edge == 4]
    s3 --> s3: frame
    s4 --> s1: frame [edge == 1 && has_left]
    s4 --> s1: frame [edge == 1]
    s4 --> s2: frame [edge == 2 && has_right]
    s4 --> s2: frame [edge == 2]
    s4 --> s0: frame [edge == 3]
    s4 --> s4: frame [edge == 4]
    s4 --> s4: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Main view | `h 0 / v 0` | initial | The camera shows the main view of the room or battlefield. The UI draws arrows for every side that can be reached. |  |
| Left view | `h -1` | normal | The horizontal index is -1: the camera looks at the left part of the scene. |  |
| Right view | `h 1` | normal | The horizontal index is 1: the camera looks at the right part of the scene. |  |
| Upper view | `v -1` | normal | The vertical step is -1: the camera shows the upper view. |  |
| Lower view | `v 1` | normal | The vertical step is 1: the camera shows the lower view. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `cooldown && edge == 0` | same state | The cursor is back inside the screen after a view change, which re-arms the edges. Without this the view would keep stepping while the cursor rests on an edge. | `cooldown = 0` |  | `0x0052af01` |
| 1 | any state | frame | `cooldown` | same state | The cursor is still on an edge after a view change. Nothing happens until it has been moved back in. |  |  | `0x0052aea7` |
| 2 | any state | reset |  | Main view | Entering a building or changing room starts from the room's main view again. |  |  | `src/Develop/DieGildeAddOn/game/gm_ChangeBuildingRoom.c:39` |
| 3 | Main view | frame | `edge == 1 && has_left` | Left view | The cursor touched the left edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 4 | Main view | frame | `edge == 1` | Left view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052af5a` |
| 5 | Main view | frame | `edge == 2 && has_right` | Right view | The cursor touched the right edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 6 | Main view | frame | `edge == 2` | Right view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052af5a` |
| 7 | Main view | frame | `edge == 3 && has_up` | Upper view | The cursor touched the top edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 8 | Main view | frame | `edge == 3` | Upper view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052affb` |
| 9 | Main view | frame | `edge == 4 && has_down` | Lower view | The cursor touched the bottom edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 10 | Main view | frame | `edge == 4` | Lower view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052affb` |
| 11 | Main view | frame |  | Main view | The cursor is not on any edge: the view stays. |  |  | `0x0052af0c` |
| 12 | Left view | frame | `edge == 1` | Left view | The view is already the outermost one on the left, so pushing further does nothing. |  |  | `0x0052af2f` |
| 13 | Left view | frame | `edge == 2` | Main view | The cursor touched the right edge: the camera glides back to the main view of the room or battlefield. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 14 | Left view | frame | `edge == 3 && has_up` | Upper view | The cursor touched the top edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 15 | Left view | frame | `edge == 3` | Upper view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052affb` |
| 16 | Left view | frame | `edge == 4 && has_down` | Lower view | The cursor touched the bottom edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 17 | Left view | frame | `edge == 4` | Lower view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052affb` |
| 18 | Left view | frame |  | Left view | The cursor is not on any edge: the view stays. |  |  | `0x0052af0c` |
| 19 | Right view | frame | `edge == 1` | Main view | The cursor touched the left edge: the camera glides back to the main view of the room or battlefield. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 20 | Right view | frame | `edge == 2` | Right view | The view is already the outermost one on the right, so pushing further does nothing. |  |  | `0x0052af48` |
| 21 | Right view | frame | `edge == 3 && has_up` | Upper view | The cursor touched the top edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 22 | Right view | frame | `edge == 3` | Upper view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052affb` |
| 23 | Right view | frame | `edge == 4 && has_down` | Lower view | The cursor touched the bottom edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 24 | Right view | frame | `edge == 4` | Lower view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052affb` |
| 25 | Right view | frame |  | Right view | The cursor is not on any edge: the view stays. |  |  | `0x0052af0c` |
| 26 | Upper view | frame | `edge == 1 && has_left` | Left view | The cursor touched the left edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 27 | Upper view | frame | `edge == 1` | Left view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052af5a` |
| 28 | Upper view | frame | `edge == 2 && has_right` | Right view | The cursor touched the right edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 29 | Upper view | frame | `edge == 2` | Right view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052af5a` |
| 30 | Upper view | frame | `edge == 3` | Upper view | The view is already the outermost one at the top, so pushing further does nothing. |  |  | `0x0052afda` |
| 31 | Upper view | frame | `edge == 4` | Main view | The cursor touched the bottom edge: the camera glides back to the main view of the room or battlefield. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 32 | Upper view | frame |  | Upper view | The cursor is not on any edge: the view stays. |  |  | `0x0052af0c` |
| 33 | Lower view | frame | `edge == 1 && has_left` | Left view | The cursor touched the left edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 34 | Lower view | frame | `edge == 1` | Left view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052af5a` |
| 35 | Lower view | frame | `edge == 2 && has_right` | Right view | The cursor touched the right edge and the scene defines a view on that side: the camera glides to it over d3_CameraAnimDuration. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 36 | Lower view | frame | `edge == 2` | Right view | The scene has no view on that side (its stored position is all zero). The index has already been stepped, so the on-screen arrows change, but the camera stays put and the edge is not latched. |  |  | `0x0052af5a` |
| 37 | Lower view | frame | `edge == 3` | Main view | The cursor touched the top edge: the camera glides back to the main view of the room or battlefield. | `cooldown = 1`<br>`moves++` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b214` |
| 38 | Lower view | frame | `edge == 4` | Lower view | The view is already the outermost one at the bottom, so pushing further does nothing. |  |  | `0x0052afda` |
| 39 | Lower view | frame |  | Lower view | The cursor is not on any edge: the view stays. |  |  | `0x0052af0c` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateCameraAtScreenEdges() | Called every frame from the building interior UI and the battle loops. |
| `reset` | Indices reset | gm_ChangeBuildingRoom, gm_RunGebaeudeVisit, d2_EnterGebaeudeInterior, d2_EnterObjektInterior and d2_UpdateBuildingCameraAndUi write 0 to both indices. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `edge` | input | int | 0 | 0 = inside, 1 = left edge, 2 = right edge, 3 = top edge, 4 = bottom edge | Where the cursor is. |
| `has_left` | input | bool | 1 |  | The camera stores a left view (+0xe4 is not the zero vector). |
| `has_right` | input | bool | 1 |  | The camera stores a right view (+0xfc). |
| `has_up` | input | bool | 1 |  | The camera stores an upper view (+0xb4). |
| `has_down` | input | bool | 1 |  | The camera stores a lower view (+0xcc). |
| `cooldown` | internal | bool | 0 |  | d3_CameraEdgeScrollCooldown (0x00774734): a view change happened and the cursor has not left the edge yet. |
| `moves` | output | int | 0 |  | Camera glides started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCameraAtScreenEdges` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0052ae80` | [`d3_UpdateCameraAtScreenEdges.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraAtScreenEdges.c) |
| `gm_ChangeBuildingRoom` | C source | RELOC |  | [`gm_ChangeBuildingRoom.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ChangeBuildingRoom.c) |

## Notes

- C status SIZE_MISMATCH in all editions (GOLD 0x00526030, GOLDDETL 0x00514090). Read from GOLDTL bytes: cooldown test at 0x0052aea7 and clear at 0x0052af01, horizontal index 0x00774688 read at 0x0052af2f and 0x0052af48 and written at 0x0052af5a, vertical step 0x0077468c zeroed at 0x0052af5f, read at 0x0052afda and written at 0x0052affb, horizontal index zeroed at 0x0052b002, the four empty view tests (CompareVector3WithinTolerance against zero with tolerance 0.2) and the tail from d3_FreeObjectAnimation at 0x0052b1e3 to the cooldown write at 0x0052b214.
- A horizontal step clears the vertical step and a vertical step clears the horizontal index, so only the five states shown exist.
- When the cursor y equals exactly the top or bottom limit the vertical branch runs without changing the step, zeroes the horizontal index and replays the glide to the current vertical view, so a left or right view falls back to the main view (C lines 127 to 130, native 0x0052afed to 0x0052b002). This case is not modelled.
- d2_DrawCameraPanArrows and d2_DrawCameraScrollArrows read both indices to draw the edge arrows.
- d2_EnterObjektInterior saves both indices, sets them to 0 for the visit and restores them afterwards (lines 92 to 184).

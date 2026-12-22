# Tutorial pointer arrow animation

Generated from [`data/ui/ui-d2-tutorial-arrow.json`](../../data/ui/ui-d2-tutorial-arrow.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

Moves the arrow image that shows the player where to click during an interactive lesson. The arrow rests at a start point, glides along a cubic Bezier path to the target, rests there and jumps back. A lesson callback can pick which path is used.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-arrow)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 9 | `*(int*)(d2_TutorialState + 0x58)` |

Reviewed: a second reader compared every transition with the code.

![Tutorial pointer arrow animation](../../svg/ui/ui-d2-tutorial-arrow.svg)

```mermaid
stateDiagram-v2
    state "1 No arrow" as s0
    state "2 Resting at start" as s1
    state "3 Gliding" as s2
    state "4 Resting at target" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: tick [path_invalid]
    any_state --> s0: show [path_invalid]
    any_state --> s0: hide
    any_state --> s1: show
    any_state --> s1: tick [path_changed]
    s1 --> s2: tick [rest_elapsed]
    s2 --> s3: tick [glide_elapsed]
    s2 --> s2: tick
    s3 --> s1: tick [rest_elapsed]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 1 No arrow | `1` | initial | The arrow element does not exist (handle -1). |  |
| 2 Resting at start | `2` | normal | The arrow stands at the first point of its path. |  |
| 3 Gliding | `3` | normal | The arrow moves along the Bezier curve toward the control the player should click. |  |
| 4 Resting at target | `4` | normal | The arrow points at the target control. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `path_invalid` | 1 No arrow | The lesson's path callback returns a negative index on any call, so the call is handled as a hide: the arrow element is destroyed. |  | `d2_DestroyElement` | `d2_UpdateTutorialArrow.c:45` |
| 1 | any state | show | `path_invalid` | 1 No arrow | A show call whose path callback returns a negative index is turned into a hide: no arrow is created and an existing one is destroyed. |  | `d2_DestroyElement` | `d2_UpdateTutorialArrow.c:45` |
| 2 | any state | hide |  | 1 No arrow | The arrow element is destroyed. |  | `d2_DestroyElement` | `d2_UpdateTutorialArrow.c:144` |
| 3 | any state | show |  | 2 Resting at start | The arrow element (image 0x1d) is created if needed and placed at the path's start point. It is only visible in the frame loop depth it was shown in. |  | `d2_CreateElement` `d2_PositionControl` | `d2_UpdateTutorialArrow.c:73` |
| 4 | any state | tick | `path_changed` | 2 Resting at start | The lesson switched to another path: the arrow restarts its cycle on the new path. |  |  | `d2_UpdateTutorialArrow.c:51` |
| 5 | 2 Resting at start | tick | `rest_elapsed` | 3 Gliding | The rest at the start is over, the glide begins. |  |  | `d2_UpdateTutorialArrow.c:96` |
| 6 | 3 Gliding | tick | `glide_elapsed` | 4 Resting at target | The glide time is over. The arrow is put exactly on the end point. |  | `d2_PositionControl` | `d2_UpdateTutorialArrow.c:117` |
| 7 | 3 Gliding | tick |  | 3 Gliding | The arrow is moved to the curve point for the elapsed fraction of the glide time. |  | `d2_EvalCubicBezier2D` `d2_PositionControl` | `d2_UpdateTutorialArrow.c:105` |
| 8 | 4 Resting at target | tick | `rest_elapsed` | 2 Resting at start | The rest at the target is over. The arrow jumps back to the start and the cycle repeats. |  | `d2_PositionControl` | `d2_UpdateTutorialArrow.c:133` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_UpdateTutorialArrow(0) | The step message of the lesson appears. |
| `tick` | d2_UpdateTutorialArrow(1) | One frame while the lesson is in state 9. |
| `hide` | d2_UpdateTutorialArrow(2) | The lesson leaves state 9 or the player ends the action. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `rest_elapsed` | input | bool | 0 |  | The rest time of the current phase has passed (path record +0x20 at the start, +0x28 at the target). |
| `glide_elapsed` | input | bool | 0 |  | The glide time (path record +0x24) has passed. |
| `path_changed` | input | bool | 0 |  | The lesson's path callback (lesson +0x60) returned a different valid path index. |
| `path_invalid` | input | bool | 0 |  | The lesson's path callback returned a negative index: no arrow should be shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateTutorialArrow` | C source | RELOC | GOLDTL `0x00584160` | [`d2_UpdateTutorialArrow.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutorialArrow.c) |

## Notes

- State word is d2_TutorialState +0x58, path index +0x54, phase start tick +0x5c, element handle +0x60, owning frame loop depth +0x64.
- The function does nothing when d2_TutorialActive is 0 or the lesson has no path table (lesson +0x64 is 0 or lesson +0x5c is below 1).
- GOLD 0x0057bb60 is SIZE_MISMATCH against this C. The GOLDTL and GOLDDETL bodies match.

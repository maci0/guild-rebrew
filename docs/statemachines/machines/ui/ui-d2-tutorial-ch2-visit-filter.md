# Tutorial chapter 2 visit lesson filter

Generated from [`data/ui/ui-d2-tutorial-ch2-visit-filter.json`](../../data/ui/ui-d2-tutorial-ch2-visit-filter.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

Event filter shared in form by two chapter 2 lessons that send the player into a place and out again. Entering the right place starts the countdown, leaving it finishes the lesson.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-ch2-visit-filter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 2 | `d2_TutorialState[1]` |

Reviewed: a second reader compared every transition with the code.

![Tutorial chapter 2 visit lesson filter](../../svg/ui/ui-d2-tutorial-ch2-visit-filter.svg)

```mermaid
stateDiagram-v2
    state "4 Waiting for the visit" as s0
    state "10 Inside, countdown" as s1
    state "11 Lesson finished" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: enter [match]
    any_state --> s2: leave [match]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 4 Waiting for the visit | `4` | initial | Lesson state 4: the player has not gone to the place yet. |  |
| 10 Inside, countdown | `10` | normal | Lesson state 10: the player is in the right place and the completion countdown runs. |  |
| 11 Lesson finished | `11` | normal | Lesson state 11: the player left the place again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 4 Waiting for the visit | enter | `match` | 10 Inside, countdown | The player entered the place the lesson asks for. | `ret = 1` |  | `d2_UpdateTutCh2Cat0dStep.c:14` |
| 1 | any state | leave | `match` | 11 Lesson finished | The player left the place. This ends the lesson from any state. | `ret = 1` |  | `d2_UpdateTutCh2Cat0dStep.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | event 0x1b / 0x19 | The player opens the smithy interior HUD (0x1b, Cat0d variant) or switches to a room (0x19, Node13 variant). |
| `leave` | event 0x1c / 0x1a | The player leaves the building interior (0x1c) or leaves the room (0x1a). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `match` | input | bool | 1 |  | The event's subject is the place this lesson wants: a building of category 0xd (Cat0d variant) or the room object type 0x13 (Node13 variant). |
| `ret` | output | int | 3 |  | 1 when the filter changed the lesson state, 3 otherwise. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateTutCh2Cat0dStep` | C source | RELOC | GOLDTL `0x0057f220` | [`d2_UpdateTutCh2Cat0dStep.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh2Cat0dStep.c) |
| `d2_UpdateTutCh2Node13Step` | C source | RELOC | GOLDTL `0x0057f310` | [`d2_UpdateTutCh2Node13Step.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh2Node13Step.c) |

## Notes

- d2_UpdateTutCh2Node13Step.c:10 and :17 are the same two writes for room type 0x13.
- Event ids are confirmed by their raisers: 0x19 in d2_UpdateBuildingGroundplan (room click), 0x1a and 0x1c in d2_UpdateBuildingCameraAndUi (right click leaves room or building). Of the 60 GOLDTL calls to d2_DispatchTutorialInput, the only raiser of 0x1b is d2_RunSchmiedeInteriorHud (RELOC), (0x1b, building, 0, 0) at 0x0059c822 when the smithy interior HUD opens; the same function also raises 0x1c at 0x0059c987 when its loop ends.
- An enter event in a state other than 4 falls through to the leave test in the C, which cannot match because the event id differs.

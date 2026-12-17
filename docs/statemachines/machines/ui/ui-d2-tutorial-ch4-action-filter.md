# Tutorial chapter 4 building action lesson filter

Generated from [`data/ui/ui-d2-tutorial-ch4-action-filter.json`](../../data/ui/ui-d2-tutorial-ch4-action-filter.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

Event filter used by three chapter 4 lessons. The player must open the panel of an own building of a given category, start one of a few listed actions there and close the panel. A flag remembers that the action was started.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-ch4-action-filter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 4 | `d2_TutorialState[1]` |

![Tutorial chapter 4 building action lesson filter](../../svg/ui/ui-d2-tutorial-ch4-action-filter.svg)

```mermaid
stateDiagram-v2
    state "4 Waiting" as s0
    state "9 Panel open" as s1
    state "10 Action started" as s2
    state "11 Lesson finished" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: action [own_building && action_ok && !started]
    s0 --> s1: panel-open [own_building && !started]
    s1 --> s0: panel-close [own_building && !started]
    any_state --> s3: panel-close [own_building && started]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 4 Waiting | `4` | initial | Lesson state 4: the panel is closed and no listed action was started. |  |
| 9 Panel open | `9` | normal | Lesson state 9: the panel is open, prompt and arrow show which action to start. |  |
| 10 Action started | `10` | normal | Lesson state 10: the player started a listed action, the countdown runs. |  |
| 11 Lesson finished | `11` | normal | Lesson state 11: the panel was closed after the action was started. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | action | `own_building && action_ok && !started` | 10 Action started | The player started one of the listed actions on an own building of the right category. This is remembered in the flag. | `started = 1`<br>`ret = 3` |  | `d2_UpdateTutCh4Cat02Msg10Step.c:46` |
| 1 | 4 Waiting | panel-open | `own_building && !started` | 9 Panel open | The player opened the building panel before starting the action. | `ret = 1` |  | `d2_UpdateTutCh4Cat02Msg10Step.c:55` |
| 2 | 9 Panel open | panel-close | `own_building && !started` | 4 Waiting | The panel was closed without starting the action, so the lesson waits again. | `ret = 1` |  | `d2_UpdateTutCh4Cat02Msg10Step.c:62` |
| 3 | any state | panel-close | `own_building && started` | 11 Lesson finished | The panel was closed after the action was started, which completes the lesson. | `ret = 1` |  | `d2_UpdateTutCh4Cat02Msg10Step.c:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `panel-open` | event 0x10 / 0x11, arg 0 | A building panel opens (event 0x10, or 0x11 in the Msg11 variant, third value 0). |
| `panel-close` | event 0x10 / 0x11, arg 1 | The building panel closes (third value 1). |
| `action` | event 0x2b | An action is started on a building; value 3 carries the action id. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `own_building` | input | bool | 1 |  | The event's building has the wanted category (2 or 0x12) and belongs to the local player. |
| `action_ok` | input | bool | 1 |  | The started action id (event value 3) is in the lesson's list: 5, 2, 0xd, 8 (Cat02), 0xc, 0x1df (Cat12 Msg10) or 0x78, 0x79, 0x7a (Cat12 Msg11). |
| `started` | internal | bool | 0 |  | d2_TutorialState[0xe]: 1 once the player started a listed action. |
| `ret` | output | int | 3 |  | 1 for a handled panel event, 3 otherwise. The action event leaves 3. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateTutCh4Cat02Msg10Step` | C source | RELOC | GOLDTL `0x0057f770` | [`d2_UpdateTutCh4Cat02Msg10Step.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh4Cat02Msg10Step.c) |
| `d2_UpdateTutCh4Cat12Msg10Step` | C source | RELOC | GOLDTL `0x0057f430` | [`d2_UpdateTutCh4Cat12Msg10Step.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh4Cat12Msg10Step.c) |
| `d2_UpdateTutCh4Cat12Msg11Step` | C source | RELOC | GOLDTL `0x0057f5d0` | [`d2_UpdateTutCh4Cat12Msg11Step.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh4Cat12Msg11Step.c) |

## Notes

- The three files differ only in building category, panel event id and action id list.
- A panel-open event after the action was started keeps the resume state and only refreshes state[0] and the timer.
- Building categories 2 and 0x12 and the action ids are prototype table values; their names were not looked up.

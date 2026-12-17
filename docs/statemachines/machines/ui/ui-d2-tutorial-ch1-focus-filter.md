# Tutorial chapter 1 focus lesson filter

Generated from [`data/ui/ui-d2-tutorial-ch1-focus-filter.json`](../../data/ui/ui-d2-tutorial-ch1-focus-filter.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

Event filter of one chapter 1 lesson. It follows the player opening the player ranking dialog (event 10 with flag 0), showing the tooltip of a person whose entity state byte is 5 (event 7) and closing the ranking dialog again (event 10 with flag 1), and writes the lesson state for each.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-ch1-focus-filter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 4 | `d2_TutorialState[1]` |

Reviewed: a second reader compared every transition with the code.

![Tutorial chapter 1 focus lesson filter](../../svg/ui/ui-d2-tutorial-ch1-focus-filter.svg)

```mermaid
stateDiagram-v2
    state "4 Waiting for the player" as s0
    state "9 View opened" as s1
    state "10 Goal reached" as s2
    state "11 Lesson finished" as s3
    [*] --> s0
    s0 --> s1: ev10-open
    s1 --> s0: ev10-close
    s1 --> s2: ev7 [sub_kind == 5]
    s2 --> s3: ev10-close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 4 Waiting for the player | `4` | initial | Lesson state 4: the player has not opened the taught view yet. |  |
| 9 View opened | `9` | normal | Lesson state 9: prompt and arrow guide the player inside the opened view. |  |
| 10 Goal reached | `10` | normal | Lesson state 10: the player has looked at the required person tooltip, the countdown runs. |  |
| 11 Lesson finished | `11` | normal | Lesson state 11: the view is closed again and the lesson lingers. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 4 Waiting for the player | ev10-open |  | 9 View opened | The player opened the view the lesson talks about. | `ret = 1` |  | `d2_UpdateTutCh1FocusStep.c:18` |
| 1 | 9 View opened | ev10-close |  | 4 Waiting for the player | The player closed the view without doing the step, so the lesson waits again. | `ret = 1` |  | `d2_UpdateTutCh1FocusStep.c:25` |
| 2 | 9 View opened | ev7 | `sub_kind == 5` | 10 Goal reached | The player opened the tooltip of a person whose entity state byte is 5. The code does not check that the tooltip belongs to the ranking dialog; any person tooltip counts while the lesson is in state 9. | `ret = 1` |  | `d2_UpdateTutCh1FocusStep.c:41` |
| 3 | 10 Goal reached | ev10-close |  | 11 Lesson finished | The player closed the view after doing the step, which completes the lesson. | `ret = 1` |  | `d2_UpdateTutCh1FocusStep.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ev10-open` | event 0xa, arg 0 | Tutorial event 0xa with third value 0: the player ranking dialog (d2_RunPlayerRankingDialog, forms panel\pcompare8 and panel\pcompare4plus6) opens (GOLDTL 0x005d4753). |
| `ev10-close` | event 0xa, arg 1 | Tutorial event 0xa with third value 1: the player ranking dialog closes (GOLDTL 0x005d4a01). |
| `ev7` | event 7 | Tutorial event 7 with the entity slot of a person: d2_ShowPersonTooltip raises it after drawing the person's skill bars (GOLDTL 0x0059189f). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sub_kind` | input | int | 5 |  | Byte +2 (entity_state) of the person entity slot passed with event 7 by d2_ShowPersonTooltip. Only 5 counts; a null slot pointer is ignored. What entity state 5 stands for is not established here. |
| `ret` | output | int | 3 |  | 1 when the filter changed the lesson state, 3 otherwise. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateTutCh1FocusStep` | C source | RELOC | GOLDTL `0x0057ef30` | [`d2_UpdateTutCh1FocusStep.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh1FocusStep.c) |

## Notes

- The filter compares d2_TutorialState[1] (the resume state) and writes both state words plus the timer state[3].
- All 60 GOLDTL calls to d2_DispatchTutorialInput (0x0057e880) were listed. Event 0xa is raised only by d2_RunPlayerRankingDialog (RELOC): (0xa, 0, 0, 0) at 0x005d4753 when it opens and (0xa, 0, 1, 0) at 0x005d4a01 when it closes. Event 7 is raised only by d2_ShowPersonTooltip (RELOC) at 0x0059189f with the person's entity slot. In GOLD the same events come from d2_RunCompareDialog and d2_CreatePersonTooltip.

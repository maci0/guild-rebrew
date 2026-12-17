# Tutorial hint box blink

Generated from [`data/ui/ui-d2-tutorial-hint-blink.json`](../../data/ui/ui-d2-tutorial-hint-blink.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

While a lesson waits for the player in state 4, a small hint box appears after the lesson's hint delay and disappears again after 0x238 ticks. Leaving state 4 hides it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-hint-blink)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `d2_TutorialState[10]` |

Reviewed: a second reader compared every transition with the code.

![Tutorial hint box blink](../../svg/ui/ui-d2-tutorial-hint-blink.svg)

```mermaid
stateDiagram-v2
    state "0 Hint hidden" as s0
    state "1 Hint shown" as s1
    [*] --> s0
    s0 --> s1: step [delay_elapsed && has_hint]
    s1 --> s0: step [show_elapsed && !delay_elapsed]
    s1 --> s1: step
    s1 --> s0: leave
    s0 --> s0: leave
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Hint hidden | `0` | initial | d2_TutorialState[10] is 0. The player sees no hint box. |  |
| 1 Hint shown | `1` | normal | d2_TutorialState[10] is 1. The inline hint form is on screen and kept in front of other forms. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Hint hidden | step | `delay_elapsed && has_hint` | 1 Hint shown | The player has not acted for the lesson's hint delay, so the hint box appears. |  | `d2_ShowTutorialInlineForm` | `0x0057e31c` |
| 1 | 1 Hint shown | step | `show_elapsed && !delay_elapsed` | 0 Hint hidden | The hint has been visible for 0x238 ticks and is taken away. The delay timer restarts. |  | `d2_HideTutorialHint` | `0x0057e31c` |
| 2 | 1 Hint shown | step |  | 1 Hint shown | The hint stays and is brought to the front. |  | `d2_BringFormToFront` | `0x0057e31c` |
| 3 | 1 Hint shown | leave |  | 0 Hint hidden | The lesson moved on, so a visible hint is hidden first. |  | `d2_HideTutorialHint` | `0x0057e3c2` |
| 4 | 0 Hint hidden | leave |  | 0 Hint hidden | On entering state 5 the hint is hidden and the timer restarted even when no hint is shown; states 9 to 12 do this only when the hint is visible. |  | `d2_HideTutorialHint` | `0x0057e3c2` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | state 4 step | One frame of the lesson state 4. |
| `leave` | state 5, 9, 10, 11 or 12 step | The lesson left the waiting state. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_hint` | input | bool | 1 |  | Lesson field +0x14 is nonzero: the lesson has a hint text. |
| `delay_elapsed` | input | bool | 0 |  | gm_GameTicks passed state[2] plus lesson +0x2c. |
| `show_elapsed` | input | bool | 0 |  | gm_GameTicks passed state[2] plus 0x238. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StepTutorialStateMachine` | native disassembly | NEAR_MATCHING | GOLDTL `0x0057e0a0` | [`d2_StepTutorialStateMachine.c`](../../../../src/Develop/Units/d2.v1/d2_StepTutorialStateMachine.c) |

## Notes

- Read from the native body of d2_StepTutorialStateMachine (NEAR_MATCHING). The 0x238 constant is at the add in case 4.
- The native order tests the hint delay first. When it has passed, the timer restarts whether or not a hint exists.
- When lesson field +0x40 is 3, state 4 only dispatches tutorial input 0 and returns (0x0057e31f), so the hint timer is neither tested nor restarted in that lesson kind.

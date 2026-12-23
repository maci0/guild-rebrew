# Tutorial completion countdown gauge

Generated from [`data/ui/ui-d2-tutorial-progress-gauge.json`](../../data/ui/ui-d2-tutorial-progress-gauge.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

Shows a shrinking gauge while a finished lesson counts down before the next one starts. It exists only in lesson state 10.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-progress-gauge)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 4 | `d2_TutorialState[26]` |

Reviewed: a second reader compared every transition with the code.

![Tutorial completion countdown gauge](../../svg/ui/ui-d2-tutorial-progress-gauge.svg)

```mermaid
stateDiagram-v2
    state "No gauge" as s0
    state "Gauge shown" as s1
    [*] --> s0
    s0 --> s1: update [in_countdown]
    s1 --> s1: update [in_countdown]
    s1 --> s0: update
    s0 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No gauge |  | initial | The gauge form handle (state[26]) is -1. |  |
| Gauge shown |  | normal | The gauge shows the remaining share of lesson +0x44 ticks, scaled to 400 units. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No gauge | update | `in_countdown` | Gauge shown | The countdown began: the gauge form is opened and set to the remaining time. |  | `d2_OpenTutorialProgress` `d2_SetElementValue` | `d2_UpdateTutorialProgress.c:21` |
| 1 | Gauge shown | update | `in_countdown` | Gauge shown | The gauge value shrinks with the elapsed time. |  | `d2_SetElementValue` | `d2_UpdateTutorialProgress.c:26` |
| 2 | Gauge shown | update |  | No gauge | The lesson left the countdown, the gauge is closed. |  | `d2_CloseTutorialProgress` | `d2_UpdateTutorialProgress.c:29` |
| 3 | No gauge | update |  | No gauge | No countdown is running. The close helper is called and finds nothing to close. |  | `d2_CloseTutorialProgress` | `d2_UpdateTutorialProgress.c:29` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateTutorialProgress() | Called from every tutorial step that is not paused. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_countdown` | input | bool | 0 |  | A lesson is current and the lesson state is 10. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateTutorialProgress` | C source | RELOC | GOLDTL `0x00580610` | [`d2_UpdateTutorialProgress.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutorialProgress.c) |

## Notes

- d2_OpenTutorialProgress (GOLDTL 0x00580560, RELOC) loads the tutorial progress form into state[26], centres it and adds a value gauge into state[27] (x = width / 2 - 200, y 5, length 0x190, range 0..0x190, resource 0x75, flags 0x42). d2_CloseTutorialProgress (0x005805e0, RELOC) destroys the form in state[26] (+0x68) and sets it to -1 only if it is not already -1; state[27] is left stale.

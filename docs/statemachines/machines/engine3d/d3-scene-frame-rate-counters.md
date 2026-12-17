# Scene frame rate counters

Generated from [`data/engine3d/d3-scene-frame-rate-counters.json`](../../data/engine3d/d3-scene-frame-rate-counters.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md)

Two frame counters kept by d3_UpdateScene. Each counts updates and, once more than 60 ticks (long window) or more than 10 ticks (short window) have passed since its last reset, publishes frames * 1000 / (elapsed * tb_TimerDelay) and restarts.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-frame-rate-counters)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Scene frame rate counters](../../svg/engine3d/d3-scene-frame-rate-counters.svg)

```mermaid
stateDiagram-v2
    state "Counting" as s0
    state "Window closed" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: frame [elapsed_long ＞ 60 || elapsed_short ＞ 10]
    any_state --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Counting |  | initial | Scene updates are being counted. The published rates still show the previous window. |  |
| Window closed |  | normal | A new updates-per-second figure is available for display or pacing. At least one of the two windows closed on this pass and its rate was rewritten. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `elapsed_long > 60 \|\| elapsed_short > 10` | Window closed | Enough game time has passed, so a fresh updates-per-second value is published and the count starts over. | `frames_long++`<br>`frames_short++`<br>`rate_long = elapsed_long > 60 ? frames_long * 1000 / (elapsed_long * scale) : rate_long`<br>`frames_long = elapsed_long > 60 ? 0 : frames_long`<br>`rate_short = elapsed_short > 10 ? frames_short * 1000 / (elapsed_short * scale) : rate_short`<br>`frames_short = elapsed_short > 10 ? 0 : frames_short` |  | `0x0043b269` |
| 1 | any state | frame |  | Counting | One more scene update is counted inside the running window. | `frames_long++`<br>`frames_short++` |  | `0x0043b276` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | forced d3_UpdateScene pass | One scene update that had the force argument set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed_long` | input | int | 0 | 0.. | gm_GameTicks minus the tick stored at 0x6b806c. |
| `elapsed_short` | input | int | 0 | 0.. | gm_GameTicks minus the tick stored at 0x6b8074. |
| `scale` | input | int | 1 | 1.. | tb_TimerDelay (0x1052c50). |
| `frames_long` | internal | int | 0 |  | Counter at 0x6b8070. |
| `frames_short` | internal | int | 0 |  | Counter at 0x6b8078. |
| `rate_long` | output | int | 0 |  | Published rate at 0x6b8048. |
| `rate_short` | output | int | 0 |  | Published rate at 0x6b804c. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateScene` | native disassembly | NEAR_MATCHING | GOLDTL `0x0043b170` | [`d3_UpdateScene.c`](../../../../src/Develop/Units/d3/d3_UpdateScene.c) |

## Notes

- The stored last tick of a window is set to the current tick when it closes. In the simulator the elapsed inputs stand for that difference and must be reset by hand.

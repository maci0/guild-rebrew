# Smoke puff activity window

Generated from [`data/engine3d/d3-smoke-particle-window.json`](../../data/engine3d/d3-smoke-particle-window.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

One keyframe record of a smoke track updated by d3_UpdateSmokeParticles. A puff is active only while the tick lies inside its window (startTick to startTick + duration). Inside the window it moves along its direction by the progress fraction, and its level rises linearly until peakProgress and then decays.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-smoke-particle-window)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 3 | `keyframe+0x51 mask 0x01` |

Reviewed: a second reader compared every transition with the code.

![Smoke puff activity window](../../svg/engine3d/d3-smoke-particle-window.svg)

```mermaid
stateDiagram-v2
    state "Inactive" as s0
    state "Rising" as s1
    state "Decaying" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: update [!in_window]
    any_state --> s1: update [progress ＜ peak]
    any_state --> s2: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Inactive |  | initial | The puff is not shown. Active mask 1 of byte +0x51 clear: before the start tick or after the window. |  |
| Rising |  | normal | The puff is growing denser. level = gain * scale * progress. |  |
| Decaying |  | normal | The puff is thinning out. level = (1 - (progress - peakProgress) * decay) * scale. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `!in_window` | Inactive | The puff has not started yet or its time is over, so it is not drawn. |  |  | `d3_UpdateSmokeParticles.c:62` |
| 1 | any state | update | `progress < peak` | Rising | Early in its time the puff thickens while it drifts away from the source. |  |  | `d3_UpdateSmokeParticles.c:54` |
| 2 | any state | update |  | Decaying | Past its peak the puff thins out until its time ends. |  |  | `d3_UpdateSmokeParticles.c:57` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateSmokeParticles(track, tick) | One frame of the smoke track. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_window` | input | bool | 0 |  | tick >= startTick and tick <= startTick + duration. |
| `progress` | input | int | 0 | 0..1000 | (tick - startTick) / duration in thousandths. |
| `peak` | input | int | 300 | 0..1000 | peakProgress in thousandths. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSmokeParticles` | C source | RELOC | GOLDTL `0x00417f00` | [`d3_UpdateSmokeParticles.c`](../../../../src/Develop/Units/d3/d3_UpdateSmokeParticles.c) |

## Notes

- The function returns 1 while at least one record is active and 0 when all are inactive (line 67).
- Gold stores the keyframe count at track+0xd0, the add-ons at +0xd8.

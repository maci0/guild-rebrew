# Emitter particle phase oscillators

Generated from [`data/engine3d/d3-emitter-particle-phase.json`](../../data/engine3d/d3-emitter-particle-phase.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle emitter lifecycle](d3-particle-emitter-lifecycle.md)

Each live particle carries five phase angles: opacityPhase, sizePhase and positionPhaseX, Y, Z. Each starts at a random angle in 0..2*pi, advances by elapsed ticks times its emitter rate on every update, and is folded back with fmod 2*pi. Their sines scale the opacity, point size and position offsets.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-emitter-particle-phase)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Emitter particle phase oscillators](../../svg/engine3d/d3-emitter-particle-phase.svg)

```mermaid
stateDiagram-v2
    state "Advancing" as s0
    state "Wrapped" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: spawn
    any_state --> s1: update [phase + elapsed * rate ≥ 6283 || phase + elaps…]
    any_state --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Advancing |  | initial | The wave moves on smoothly inside one cycle. |  |
| Wrapped |  | normal | The wave just began a new cycle. The phase passed 2*pi (or fell below -2*pi) on this update and was reduced with fmod. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | spawn |  | Advancing | A new particle starts each of its waves at a random point, so particles do not pulse in step. | `phase = rnd` |  | `d3_UpdateDirectedEmitter:50` |
| 1 | any state | update | `phase + elapsed * rate >= 6283 \|\| phase + elapsed * rate <= -6283` | Wrapped | The wave completed a cycle and continues from the start of the next one. | `phase = (phase + elapsed * rate) % 6283` |  | `d3_UpdateDirectedEmitter:124` |
| 2 | any state | update |  | Advancing | Time passed, so the wave moves on. | `phase = phase + elapsed * rate` |  | `d3_UpdateDirectedEmitter:120` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `spawn` | particle spawned | A dead slot becomes a new particle. |
| `update` | particle update | One frame for a live particle. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 1 | 0.. | Ticks since the particle's last update (0 after a pause above 150). |
| `rate` | input | int | 100 |  | Phase rate in milliradians per tick (opacityPhaseRate, sizePhaseRate, positionPhaseRateX/Y/Z). |
| `rnd` | input | int | 0 | 0..6283 | Random start angle in milliradians. |
| `phase` | internal | int | 0 |  | Phase in milliradians. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateDirectedEmitter` | C source | RELOC | GOLDTL `0x00452c60` | [`d3_particle_emitters.c`](../../../../src/Develop/Units/d3/d3_particle_emitters.c) |
| `d3_UpdateDriftEmitter` | C source | RELOC | GOLDTL `0x00453470` | [`d3_particle_emitters.c`](../../../../src/Develop/Units/d3/d3_particle_emitters.c) |

## Notes

- fmod keeps the sign of the dividend, so a negative rate leaves a negative phase. The integer % used here behaves the same way.
- The same statements appear for the drift emitter at d3_UpdateDriftEmitter:180-187.

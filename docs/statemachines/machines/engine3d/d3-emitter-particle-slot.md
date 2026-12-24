# Emitter particle slot life

Generated from [`data/engine3d/d3-emitter-particle-slot.json`](../../data/engine3d/d3-emitter-particle-slot.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle effect object lifecycle](d3-particle-effect-lifecycle.md)

d3_StepParticleEmitter runs the generic emitter used for smoke, fire and dust. Every particle slot is either empty or carries a particle that fades in, holds full opacity, fades out and dies by its age in game ticks. Empty slots are refilled while the emitter has spawn budget.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-emitter-particle-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Emitter particle slot life](../../svg/engine3d/d3-emitter-particle-slot.svg)

```mermaid
stateDiagram-v2
    state "Empty slot" as s0
    state "Fading in" as s1
    state "Full opacity" as s2
    state "Fading out" as s3
    [*] --> s0
    s0 --> s1: step [can_spawn]
    s0 --> s0: step
    s1 --> s1: step [age ＜ fade_in_end]
    s1 --> s2: step [age ＜ fade_out_start]
    s1 --> s3: step [age ＜ life_end]
    s1 --> s0: step
    s2 --> s1: step [age ＜ fade_in_end]
    s2 --> s2: step [age ＜ fade_out_start]
    s2 --> s3: step [age ＜ life_end]
    s2 --> s0: step
    s3 --> s1: step [age ＜ fade_in_end]
    s3 --> s2: step [age ＜ fade_out_start]
    s3 --> s3: step [age ＜ life_end]
    s3 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty slot | `flags bit 0 = 0` | initial | No particle in this slot. It is not drawn and waits for the emitter to spawn into it. |  |
| Fading in | `flags bit 0 = 1` | normal | A young particle whose opacity is rising. |  |
| Full opacity | `flags bit 0 = 1` | normal | The particle is fully visible and drifts with its velocity and the emitter's forces. |  |
| Fading out | `flags bit 0 = 1` | normal | The particle is thinning out toward the end of its lifetime. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty slot | step | `can_spawn` | Fading in | The emitter still has spawn budget for this step, so the empty slot becomes a new particle at the emitter position with alpha 0. | `spawned++` |  | `d3_StepParticleEmitter:41` |
| 1 | Empty slot | step |  | Empty slot | The budget for this step is used up, or the emitter is gated and no burst was requested: the slot stays empty. |  |  | `d3_StepParticleEmitter:40` |
| 2 | Fading in | step | `age < fade_in_end` | Fading in | The particle is young: its opacity rises with age so it does not pop into view. |  |  | `d3_StepParticleEmitter:149` |
| 3 | Fading in | step | `age < fade_out_start` | Full opacity | The particle is in the middle of its life and is shown at the full opacity of the emitter. |  |  | `d3_StepParticleEmitter:153` |
| 4 | Fading in | step | `age < life_end` | Fading out | The particle is old: its opacity falls linearly to 0 at the end of its lifetime. |  |  | `d3_StepParticleEmitter:156` |
| 5 | Fading in | step |  | Empty slot | The lifetime is over. The slot is released and counted, which is what lets a one-shot emitter finish. | `expired++` |  | `d3_StepParticleEmitter:161` |
| 6 | Full opacity | step | `age < fade_in_end` | Fading in | The particle is young: its opacity rises with age so it does not pop into view. |  |  | `d3_StepParticleEmitter:149` |
| 7 | Full opacity | step | `age < fade_out_start` | Full opacity | The particle is in the middle of its life and is shown at the full opacity of the emitter. |  |  | `d3_StepParticleEmitter:153` |
| 8 | Full opacity | step | `age < life_end` | Fading out | The particle is old: its opacity falls linearly to 0 at the end of its lifetime. |  |  | `d3_StepParticleEmitter:156` |
| 9 | Full opacity | step |  | Empty slot | The lifetime is over. The slot is released and counted, which is what lets a one-shot emitter finish. | `expired++` |  | `d3_StepParticleEmitter:161` |
| 10 | Fading out | step | `age < fade_in_end` | Fading in | The particle is young: its opacity rises with age so it does not pop into view. |  |  | `d3_StepParticleEmitter:149` |
| 11 | Fading out | step | `age < fade_out_start` | Full opacity | The particle is in the middle of its life and is shown at the full opacity of the emitter. |  |  | `d3_StepParticleEmitter:153` |
| 12 | Fading out | step | `age < life_end` | Fading out | The particle is old: its opacity falls linearly to 0 at the end of its lifetime. |  |  | `d3_StepParticleEmitter:156` |
| 13 | Fading out | step |  | Empty slot | The lifetime is over. The slot is released and counted, which is what lets a one-shot emitter finish. | `expired++` |  | `d3_StepParticleEmitter:161` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | d3_StepParticleEmitter(emitter, tick) | The effect callback advances the emitter to a new game tick. A second call in the same tick returns at once. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_spawn` | input | bool | 1 |  | Fewer particles than the per step limit were spawned in this call, and the emitter is either free running (mask 0x80 of f_d4 clear) or has a burst request (mask 2 of f_d5). The limit is particleCapacity when free running and particleCapacity * particleCapacityFraction when gated (d3_StepParticleEmitter:25-30). |
| `age` | input | int | 0 | 0..1000 | Game ticks since the particle was born. |
| `fade_in_end` | input | int | 10 |  | Emitter field fadeInEndAge: age at which the particle is fully opaque. |
| `fade_out_start` | input | int | 50 |  | Emitter field fadeOutStartAge: age at which the particle starts to vanish. |
| `life_end` | input | int | 80 |  | Emitter field lifetimeEndAge: age at which the particle dies. |
| `spawned` | output | int | 0 |  | Particles spawned so far (reset per call in the game, cumulative here). |
| `expired` | output | int | 0 |  | Emitter counter f_20: particles that reached the end of their life. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_StepParticleEmitter` | C source | RELOC | GOLDTL `0x00453d80` | [`d3_StepParticleEmitter.c`](../../../../src/Develop/Units/d3/d3_StepParticleEmitter.c) |

## Notes

- Return value: 0 when the emitter is one-shot (bit 0 of f_d5) and f_20 reached the spawn limit, otherwise 1. A return of 0 ends the whole effect through d3-particle-effect-lifecycle.
- After the slot loop the call clears mask 0x20 of f_d4 and the burst mask 2 of f_d5 (d3_StepParticleEmitter:168-173), so a burst request lasts one step.
- The call returns 1 at once without touching any slot when the emitter was already stepped at this tick (d3_StepParticleEmitter:22). A live particle whose last update lies more than 150 ticks back has its birth tick moved forward by the gap and moves 0 this step (d3_StepParticleEmitter:87-92), so particles of an emitter that was not stepped for a while do not age or jump.
- Mask 0x40 of f_d4 gives new particles a random age so a fresh emitter does not start with all particles in phase (d3_StepParticleEmitter:69). The low five bits of f_d4 select a texture frame from the particle age (d3_StepParticleEmitter:94).
- d3_StepParticleEmitter:139-148 (RELOC body): only the z axis is limited. When the emitter's positionLimitZ is negative and the particle's drawn z falls below it, or positive and the drawn z rises above it, the drawn z is set to the limit and the particle velocity is multiplied per axis by limitVelocityScaleX/Y/Z (+0xa4 to +0xac). The particle stays alive; its stored position is not changed.
- GOLDDETL twin at 0x00449630. No GOLD address is listed.
- This is the stepped callback (settings word 2) of d3-particle-emitter-lifecycle; the directed and drift callbacks are in d3-emitter-particle-life.

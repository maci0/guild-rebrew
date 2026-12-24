# Emitter particle life phases

Generated from [`data/engine3d/d3-emitter-particle-life.json`](../../data/engine3d/d3-emitter-particle-life.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle emitter lifecycle](d3-particle-emitter-lifecycle.md)

One particle slot (0x54 bytes) of a directed or drift emitter. A dead slot is spawned when the emitter still has spawn budget. A live particle is aged on every update: alpha fades in until fadeInEndAge, follows the opacity wave until fadeOutStartAge, fades out until lifetimeEndAge, then the slot dies and the emitter's expired counter grows.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-emitter-particle-life)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 8 | `particle+0x51 bit 0x01` |

Reviewed: a second reader compared every transition with the code.

![Emitter particle life phases](../../svg/engine3d/d3-emitter-particle-life.svg)

```mermaid
stateDiagram-v2
    state "Dead slot" as s0
    state "Classify by age" as s1
    state "Fading in" as s2
    state "Full opacity wave" as s3
    state "Fading out" as s4
    [*] --> s0
    s0 --> s2: update [can_spawn]
    s2 --> s1: update
    s3 --> s1: update
    s4 --> s1: update
    s1 --> s2: [age ＜ fade_in_end]
    s1 --> s3: [age ＜ fade_out_start]
    s1 --> s4: [age ＜ life_end]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dead slot |  | initial | The slot shows nothing and waits to be reused. Bit 0x01 of the particle flag byte (+0x51) clear. |  |
| Classify by age |  | choice | The particle's age decides which part of its life it is in. |  |
| Fading in |  | normal | The particle is young and becomes visible gradually. |  |
| Full opacity wave |  | normal | The particle is fully visible and only flickers with its opacity wave. |  |
| Fading out |  | normal | The particle is old and fades towards invisible. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dead slot | update | `can_spawn` | Fading in | A new particle is born with random colour, direction and wave offsets, still invisible. Random phases, colour and direction. birthTick = tick, or tick - lifetimeEndAge * random when prewarm is set. The particle is not aged in the update that spawns it. | `alpha = 0` | `rand` `d3_NormalizeVector` | `d3_UpdateDirectedEmitter:49` |
| 1 | Fading in | update |  | Classify by age | A frame passes for a young particle: it moves and its age is checked. |  |  | `d3_UpdateDirectedEmitter:115` |
| 2 | Full opacity wave | update |  | Classify by age | A frame passes for a fully visible particle: it moves and its age is checked. |  |  | `d3_UpdateDirectedEmitter:115` |
| 3 | Fading out | update |  | Classify by age | A frame passes for a fading particle: it moves and its age is checked. |  |  | `d3_UpdateDirectedEmitter:115` |
| 4 | Classify by age | automatic | `age < fade_in_end` | Fading in | Still in the fade-in time: visibility grows with age. | `alpha = max(0, min(255, (fade_in_end - (fade_in_end - age)) * opacity / fade_in_end))` |  | `d3_UpdateDirectedEmitter:155` |
| 5 | Classify by age | automatic | `age < fade_out_start` | Full opacity wave | Between fade-in and fade-out: the particle shows at its wave opacity. | `alpha = max(0, min(255, opacity))` |  | `d3_UpdateDirectedEmitter:164` |
| 6 | Classify by age | automatic | `age < life_end` | Fading out | In the fade-out time: visibility shrinks as the end of life approaches. | `alpha = max(0, min(255, (life_end - age) * opacity / (life_end - fade_out_start)))` |  | `d3_UpdateDirectedEmitter:167` |
| 7 | Classify by age | automatic |  | Dead slot | The lifetime is over. The particle disappears and its slot can be reused. | `expired++` |  | `d3_UpdateDirectedEmitter:172` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | emitter update with a new tick | One frame of the owning emitter. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_spawn` | input | bool | 1 |  | Fewer than spawn_limit slots were spawned so far in this update (spawned_count is a local counter reset on every call; spawn_limit is the slot count, or count * capacity fraction when mask 0x80 of +0xd4 is set). With mask 0x80 the trigger mask 0x02 of +0xd5 must also be set; the update clears that trigger at its end, so it releases one burst. |
| `prewarm` | input | bool | 0 |  | Mask 0x60 of +0xd4. The particle is born with a random age and radius. The update clears mask 0x20 at its end, so that part prewarms one update only; mask 0x40 stays. |
| `age` | input | int | 0 | 0.. | tick minus birthTick. |
| `fade_in_end` | input | int | 100 | 1.. | fadeInEndAge (+0xc4). |
| `fade_out_start` | input | int | 300 | 1.. | fadeOutStartAge (+0xc8). |
| `life_end` | input | int | 400 | 2.. | lifetimeEndAge (+0xcc). |
| `opacity` | input | int | 255 | 0..255 | Result of the opacity wave: sin(opacityPhase) * amplitude + base. |
| `alpha` | output | int | 0 |  | Particle alpha byte (+0x4f), clamped to 0..255. |
| `expired` | output | int | 0 |  | Emitter expired counter (+0x20). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateDirectedEmitter` | C source | RELOC | GOLDTL `0x00452c60` | [`d3_particle_emitters.c`](../../../../src/Develop/Units/d3/d3_particle_emitters.c) |
| `d3_UpdateDriftEmitter` | C source | RELOC | GOLDTL `0x00453470` | [`d3_particle_emitters.c`](../../../../src/Develop/Units/d3/d3_particle_emitters.c) |
| `d3_UpdateParticleTimeAndAlpha` | C source | RELOC | GOLD `0x0040f4f0` | [`d3_UpdateParticleTimeAndAlpha.c`](../../../../src/Develop/Units/d3/d3_UpdateParticleTimeAndAlpha.c) |

## Notes

- If more than 150 ticks passed since the particle's last update, birthTick is pushed forward by the gap and the elapsed time is treated as 0, so the particle does not age across the pause (d3_UpdateDirectedEmitter:111).
- When positionLimitZ is nonzero and the rendered z crosses it (below a negative limit, above a positive one), z is clamped to the limit and the velocity is multiplied by limitVelocityScale (d3_UpdateDirectedEmitter:148-154).
- Bits 0x1f of +0xd4 give an animation frame period: frame = (age / period) % frameCount.
- The drift variant runs the same phases at d3_UpdateDriftEmitter:248-252.
- Gold only: d3_UpdateParticleTimeAndAlpha is a script call that writes three ints at emitter+0xbc, +0xc0, +0xc4 and a float at +0xb8. Gold's emitter layout is 8 bytes shorter before these fields, so they are the fade ages and the base opacity. That mapping is inferred from the offset shift, not from a Gold struct definition.

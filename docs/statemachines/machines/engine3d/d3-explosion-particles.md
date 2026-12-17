# Explosion fragment track

Generated from [`data/engine3d/d3-explosion-particles.json`](../../data/engine3d/d3-explosion-particles.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle effect object lifecycle](d3-particle-effect-lifecycle.md)

d3_UpdateExplosionParticles moves the fragments of an explosion outward along stored directions for a fixed duration. Progress runs from 0 to 1 over the duration; after that the callback returns 0 and the effect is freed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-explosion-particles)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Explosion fragment track](../../svg/engine3d/d3-explosion-particles.svg)

```mermaid
stateDiagram-v2
    state "Expanding" as s0
    state "Burned out" as s1
    [*] --> s0
    s0 --> s0: update [elapsed ＜ duration]
    s0 --> s1: update
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Expanding |  | initial | Fragments fly outward from the blast point and are lifted by the track's vertical lift, scaled by progress. |  |
| Burned out |  | final | The duration is over. The explosion is no longer drawn and its effect object is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Expanding | update | `elapsed < duration` | Expanding | The blast is still running: every fragment is placed at its direction times the eased progress (plus the track's vertical lift on y), grows from 1 to 1.4 times the base size and fades its intensity byte from 255 toward 0. The offsets are relative to the effect node, no start point is added. | `ret = 1`<br>returns `1` |  | `d3_UpdateExplosionParticles.c:48` |
| 1 | Expanding | update |  | Burned out | The current tick has reached start time plus duration, which ends the explosion. | `ret = 0`<br>returns `0` |  | `d3_UpdateExplosionParticles.c:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateExplosionParticles(track, tick) | Per frame callback. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 0 | 0..200 | Game ticks since the start time of the track. |
| `duration` | input | int | 100 | 1..200 | Length of the explosion in ticks. |
| `ret` | output | int | 1 |  | Return value; 0 frees the effect. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateExplosionParticles` | C source | RELOC | GOLDTL `0x00417bf0` | [`d3_UpdateExplosionParticles.c`](../../../../src/Develop/Units/d3/d3_UpdateExplosionParticles.c) |

## Notes

- GOLD 0x00415f30 and GOLDDETL 0x004159f0 are RELOC twins; the GOLD struct has a different field order (see the #if at line 26).
- Positions are only written while progress lies in 0..1 (line 48); progress is eased as 1 - (cos((p + 1) * pi/2) + 1), which equals sin(p * pi/2) (line 49). The elapsed time is unsigned, so a tick before the start time gives a huge progress: nothing is written, but the callback still returns 1.

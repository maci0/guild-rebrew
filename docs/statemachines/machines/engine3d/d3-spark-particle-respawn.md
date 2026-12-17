# Continuous spark particle respawn

Generated from [`data/engine3d/d3-spark-particle-respawn.json`](../../data/engine3d/d3-spark-particle-respawn.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle effect object lifecycle](d3-particle-effect-lifecycle.md)

d3_UpdateParticleEmitter keeps a continuous effect alive: each particle rises and dims while alive, is marked dead when its brightness reaches 0, and is reseeded on the next call. The callback always returns 1, so the effect lasts until its owner removes it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-spark-particle-respawn)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Continuous spark particle respawn](../../svg/engine3d/d3-spark-particle-respawn.svg)

```mermaid
stateDiagram-v2
    state "Waiting to respawn" as s0
    state "Glowing" as s1
    [*] --> s0
    s0 --> s1: update
    s1 --> s1: update [bright]
    s1 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting to respawn | `+0x51 mask 1 clear` | initial | The particle burned out in an earlier call and is not drawn in this frame. |  |
| Glowing | `+0x51 mask 1 set` | normal | The particle is visible and moving while its brightness decays. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting to respawn | update |  | Glowing | A burned out particle is given a new random position, velocity, colour and a brightness of 0 to 63 (rand() & 0x3f) so the effect never thins out. It is not moved in this call; a brightness of 0 makes it die again on the next one. |  |  | `d3_UpdateParticleEmitter.c:60` |
| 1 | Glowing | update | `bright` | Glowing | The particle still glows: it moves on and loses some brightness. |  |  | `d3_UpdateParticleEmitter.c:31` |
| 2 | Glowing | update |  | Waiting to respawn | The brightness reached 0. The particle disappears for one frame before it is reseeded. |  |  | `d3_UpdateParticleEmitter.c:35` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateParticleEmitter(obj) | Per frame callback. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bright` | input | bool | 1 |  | The particle value at +0x10 is still above 0 after this step. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateParticleEmitter` | C source | RELOC | GOLDTL `0x00417570` | [`d3_UpdateParticleEmitter.c`](../../../../src/Develop/Units/d3/d3_UpdateParticleEmitter.c) |

## Notes

- Only a GOLDTL address is listed. Nothing installs this callback in GOLDTL: 0x00417570 has no call reference and its address is stored nowhere in the image, and its helper d3_ResetParticleEmitter (0x00417530) has no reference either. The callback is unreached, so the description as sparks remains an inference from the rise and decay arithmetic.

# Rock debris particles

Generated from [`data/engine3d/d3-rock-debris-particles.json`](../../data/engine3d/d3-rock-debris-particles.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

One debris particle of the rock effect updated by d3_UpdateRockDebrisParticles. A burst request (bit 0x01 of emitter+0x20) launches every inactive particle. A flying particle falls under gravity, bounces on the floor height with damped velocity, comes to rest once its vertical speed after a bounce is below 0.2, and loses alpha every update until it is switched off.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-rock-debris-particles)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 7 | `particle+0x51 bit 0x01` |

Reviewed: a second reader compared every transition with the code.

![Rock debris particles](../../svg/engine3d/d3-rock-debris-particles.svg)

```mermaid
stateDiagram-v2
    state "Inactive" as s0
    state "Flying" as s1
    state "Resting" as s2
    [*] --> s0
    s0 --> s1: burst
    s1 --> s0: update [alpha - fade ≤ 0]
    s1 --> s2: update [below_floor && slow]
    s1 --> s1: update [below_floor]
    s1 --> s1: update
    s2 --> s0: update [alpha - fade ≤ 0]
    s2 --> s2: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Inactive |  | initial | The stone chip is not shown. Bit 0x01 of particle+0x51 clear. |  |
| Flying |  | normal | The stone chip is in the air or bouncing. |  |
| Resting |  | normal | The chip lies on the ground. All three velocity components are 0. The particle keeps fading. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Inactive | burst |  | Flying | A rock debris burst is requested: the chip is thrown out with random colour, direction and speed. Which game event asks for it is not covered by this machine. Random colour around the emitter colour, random offset and velocity. A launch speed outside 0.4..1.0 of emitter+0x10 in the xz plane is rescaled. | `alpha = rnd + 0xc0` | `rand` | `d3_UpdateRockDebrisParticles.c:71` |
| 1 | Flying | update | `alpha - fade <= 0` | Inactive | The chip has faded out completely while still moving and is removed. | `alpha = alpha - fade` |  | `d3_UpdateRockDebrisParticles.c:153` |
| 2 | Flying | update | `below_floor && slow` | Resting | The chip hit the ground with too little bounce left and stays where it landed. | `alpha = alpha - fade` |  | `d3_UpdateRockDebrisParticles.c:136` |
| 3 | Flying | update | `below_floor` | Flying | The chip hits the ground and bounces back up, losing most of its speed. y is clamped to the floor, vx *= 0.71, vy *= -0.34, vz *= 0.69. | `alpha = alpha - fade` |  | `d3_UpdateRockDebrisParticles.c:130` |
| 4 | Flying | update |  | Flying | The chip flies on and gravity pulls it down. vy -= dt * emitter+0x04 while vy is not exactly 0. | `alpha = alpha - fade` |  | `d3_UpdateRockDebrisParticles.c:143` |
| 5 | Resting | update | `alpha - fade <= 0` | Inactive | The lying chip has faded out completely and is removed. | `alpha = alpha - fade` |  | `d3_UpdateRockDebrisParticles.c:153` |
| 6 | Resting | update |  | Resting | The chip lies still and keeps getting fainter. | `alpha = alpha - fade` |  | `d3_UpdateRockDebrisParticles.c:148` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `burst` | update with bit 0x01 of emitter+0x20 set | The bit is cleared by the update. The spawner that sets it is not covered by this machine. |
| `update` | d3_UpdateRockDebrisParticles(emitter, now) | One frame of the debris effect. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `below_floor` | input | bool | 0 |  | After integration the particle's y (+0x3c) is below the floor value emitter+0x0c. |
| `slow` | input | bool | 0 |  | abs(vy * -0.34) < 0.2 after the bounce. |
| `fade` | input | int | 16 | 0.. | dt * emitter+0x08, the alpha lost in this update. |
| `rnd` | input | int | 0 | 0..63 | rand() & 0x3f. |
| `alpha` | internal | int | 0 |  | Float alpha at particle+0x10, written to byte +0x4f while positive. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateRockDebrisParticles` | C source | RELOC | GOLDTL `0x00418210` | [`d3_UpdateRockDebrisParticles.c`](../../../../src/Develop/Units/d3/d3_UpdateRockDebrisParticles.c) |

## Notes

- The function returns 0 when every particle is inactive and bit 0x02 of emitter+0x20 is clear, otherwise 1 (line 160).
- dt is (now - particle+0x30) / 3.
- Gold reads the particle capacity at emitter+0xd0 and the texture info at +0xd4. GoldTL and GOLDDETL use +0xd8 and +0xdc. Same logic.

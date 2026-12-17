# Bouncing particle system

Generated from [`data/engine3d/d3-bounce-particle-system.json`](../../data/engine3d/d3-bounce-particle-system.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle effect object lifecycle](d3-particle-effect-lifecycle.md)

d3_UpdateParticleSystem drives particles that fly out, bounce off the terrain and fade. The system word at +0x20 carries two bits: bit 0 asks for all dead particles to be respawned, bit 1 reports that the last update found no live particle.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-bounce-particle-system)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 |  |

![Bouncing particle system](../../svg/engine3d/d3-bounce-particle-system.svg)

```mermaid
stateDiagram-v2
    state "Particles flying" as s0
    state "All particles dead" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: burst
    any_state --> s0: update [respawn]
    any_state --> s0: update [any_live]
    any_state --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Particles flying | `bit 1 = 0` | initial | At least one particle is in the air or a respawn is pending. Particles move, bounce where they meet the ground and lose brightness. |  |
| All particles dead | `bit 1 = 1` | normal | The last update had nothing to move. The system stays allocated and waits for its owner to ask for a new burst or to remove it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | burst |  | Particles flying | The owner asks for a new throw of particles; the next update seeds them. | `respawn = 1` |  | `0x00416d99` |
| 1 | any state | update | `respawn` | Particles flying | Dead slots are reseeded up to the spawn cap at +0x24, each with a random direction, and the request bit is cleared at the end of the call. | `respawn = 0`<br>`idle_bit = 0` |  | `0x00416dae` |
| 2 | any state | update | `any_live` | Particles flying | Live particles are advanced. One is killed when it bounces off a surface facing down, or when its alpha or height reaches 0. | `idle_bit = 0` |  | `0x00416d7c` |
| 3 | any state | update |  | All particles dead | No particle was alive and none was requested, so the idle bit is raised for the owner to see. | `idle_bit = 1` |  | `0x00417165` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `burst` | Respawn requested | The owner sets bit 0 of +0x20 to throw a new set of particles. |
| `update` | d3_UpdateParticleSystem(system) | Per frame callback. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `respawn` | internal | bool | 1 |  | Bit 0 of +0x20: respawn request, set by the effect's creator. |
| `any_live` | input | bool | 1 |  | At least one particle was alive and updated in this call. |
| `idle_bit` | output | bool | 0 |  | Bit 1 of +0x20: nothing was alive. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateParticleSystem` | native disassembly | NEAR_MATCHING | GOLDTL `0x00416d50` | [`d3_UpdateParticleSystem.c`](../../../../src/Develop/Units/d3/d3_UpdateParticleSystem.c) |

## Notes

- C status NEAR_MATCHING in all three editions (GOLD 0x004156a0, GOLDDETL 0x00415150). Read from GOLDTL bytes: bit 1 cleared at 0x00416d7c, bit 0 test at 0x00416d99, spawn cap compare at 0x00416dae, bit 0 cleared and bit 1 set in the tail at 0x00417159 to 0x0041716e.
- Unverified remainder: the bounce arithmetic between 0x00416e00 and 0x00417130 (reflection about the terrain normal, damping factors) was not checked instruction by instruction.
- The function returns 1 on every path, so this callback never ends its effect by itself. Which effects install it was not traced.

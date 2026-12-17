# Bouncing particle system

Generated from [`data/engine3d/d3-bounce-particle-system.json`](../../data/engine3d/d3-bounce-particle-system.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle effect object lifecycle](d3-particle-effect-lifecycle.md)

d3_UpdateParticleSystem drives particles that fly out, bounce off a sphere around the coordinate origin and fade. It is the callback of the building smoke ("Rauch") and score points ("punkte_nm_2") effects. The system word at +0x20 carries two bits: bit 0 asks for all dead particles to be respawned, bit 1 reports that the last update found no live particle.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-bounce-particle-system)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 |  |

Not yet reviewed by a second reader.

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
| 2 | any state | update | `any_live` | Particles flying | Live particles are advanced. A particle faster than +0x14 that lies within distance +0x0c of the coordinate origin is moved onto that sphere, its velocity is mirrored about the sphere normal and scaled by the damping factor +0x18; on the lower half of the sphere (normal y below 0) it dies instead. Other particles fall by gravity +0x1c. A particle also dies when its brightness or height reaches 0. | `idle_bit = 0` |  | `0x00416d7c` |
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
- The bounce arithmetic from 0x00416e00 to 0x00417130 was compared with d3_UpdateParticleSystem.c:48 to 128 instruction by instruction and agrees: distance test against +0x0c at 0x00416e49, speed test against +0x14 at 0x00416e5b, kill when normal y is below 0.0 at 0x00416e93, reflection factor -2.0 (0x00662aa8), damping +0x18 at 0x00416f24, gravity +0x1c at 0x00416f43, brightness min(1.0, 0.2 + max(0, y / +0x04)) * 255 at 0x00416f4c to 0x00416faf, respawn jitter rand() * (1/32767) * 10 - 5 at 0x00417015.
- The function returns 1 on every path (0x00417172), so this callback never ends its effect by itself. Its only installer is d3_CreateObjectParticleEffect (0x00417180, RELOC; pointer pushed at 0x004171bf), called only by he_SpawnTimedRauchEffect (0x00557f00, building smoke "Rauch") and he_SpawnTimedPunkteEffect (0x00557f70, "punkte_nm_2"), both RELOC. The creator sets the radius +0x0c to 0.75 times the height of the object's model and raises the start position by that height.

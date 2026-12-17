# Spark burst particles

Generated from [`data/engine3d/d3-lens-flare-particles.json`](../../data/engine3d/d3-lens-flare-particles.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle effect object lifecycle](d3-particle-effect-lifecycle.md)

d3_UpdateLensFlareParticles (reconstruction name) updates a burst of bright particles. A pending spawn request at +0x20 seeds every dead particle with a random velocity; live particles fall, bounce at the stored floor height, lose alpha and die at alpha 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-lens-flare-particles)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Spark burst particles](../../svg/engine3d/d3-lens-flare-particles.svg)

```mermaid
stateDiagram-v2
    state "Dead particle" as s0
    state "Flying particle" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: request
    s0 --> s1: update [spawn_requested]
    s0 --> s0: update
    s1 --> s0: update [alpha ≤ 0]
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dead particle | `+0x51 mask 1 clear` | initial | The slot is empty and invisible until the next burst. |  |
| Flying particle | `+0x51 mask 1 set` | normal | The particle is visible, falls, bounces on the floor height and dims a little every frame. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | request |  | same state | The owner asks for a new burst. Live particles are not disturbed; dead ones are relaunched on the next update. | `spawn_requested = 1` |  | `0x004172f1` |
| 1 | Dead particle | update | `spawn_requested` | Flying particle | A burst was requested: the dead particle is relaunched at a random point of a 4 by 3 by 4 box with random velocity, size 1 to 2 and alpha 127 to 254, and is stepped in the same update. The request is consumed once for the whole system at 0x00417305. | `spawn_requested = 0` |  | `0x0041741a` |
| 2 | Dead particle | update |  | Dead particle | No burst pending: the slot stays empty. |  |  | `0x0041730e` |
| 3 | Flying particle | update | `alpha <= 0` | Dead particle | The particle has dimmed to nothing and is removed. |  |  | `0x00417509` |
| 4 | Flying particle | update |  | Flying particle | The particle keeps flying: position advanced, bounce applied at the floor height, alpha reduced. |  |  | `0x00417445` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | Burst requested | The owner writes a nonzero value to +0x20. |
| `update` | d3_UpdateLensFlareParticles(system) | Per frame callback. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `spawn_requested` | internal | bool | 1 |  | Word at +0x20 is nonzero: a burst is wanted. |
| `alpha` | input | int | 200 | 0..255 | Particle alpha after this step's decay. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateLensFlareParticles` | native disassembly | NEAR_MATCHING | GOLDTL `0x004172e0` | [`d3_UpdateLensFlareParticles.c`](../../../../src/Develop/Units/d3/d3_UpdateLensFlareParticles.c) |

## Notes

- C status NEAR_MATCHING; only a GOLDTL address is listed. The request test at 0x004172f1, its clear at 0x00417305, the alive bit set at 0x0041741a and the clear at 0x00417509 were read from bytes. The eight random draws (calls to 0x0064d3f8) feed the seed values.
- The function returns 1 on every path, so it never ends its effect itself. Its only installer is d3_CreateLensFlareEmitter (GOLDTL 0x004177d0, RELOC; pointer pushed at 0x004177f7), which creates the particle system "Ref-Map-Linse" (Linse, lens) at position (-37, 35, 0). That creator has no call reference and no stored pointer in the GOLDTL image, so the effect is never created in the shipped game.

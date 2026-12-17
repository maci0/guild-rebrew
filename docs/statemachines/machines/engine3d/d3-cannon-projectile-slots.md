# Cannon tower volley slots

Generated from [`data/engine3d/d3-cannon-projectile-slots.json`](../../data/engine3d/d3-cannon-projectile-slots.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

gm_CannonTowers holds eight slots, one per firing cannon position, each with up to three cannonballs. d3_UpdateCannonProjectiles advances every ball of a slot whose volley bit is set, shows a kugel (ball) model for it, hands impacts to the game rules and ends the volley when all three balls are at rest.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-cannon-projectile-slots)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 2 | 5 |  |

Not yet reviewed by a second reader.

![Cannon tower volley slots](../../svg/engine3d/d3-cannon-projectile-slots.svg)

```mermaid
stateDiagram-v2
    state "No volley" as s0
    state "Volley in flight" as s1
    [*] --> s0
    s0 --> s1: fire
    s1 --> s0: update [at_rest ≥ 3]
    s1 --> s1: update
    s0 --> s0: update [light_bit]
    s0 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No volley | `flags bit 1 = 0` | initial | The cannon position is assigned (id is not -1) but nothing is in the air. Only the reload values advance. |  |
| Volley in flight | `flags bit 1 = 1` | normal | At least one cannonball of this slot may be flying. Each ball is stepped and drawn until it lands or leaves the map. | [Cannonball flight state](d3-projectile-flight.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No volley | fire |  | Volley in flight | A cannon fires. The setter is not covered by this machine; line 91 is where the update loop reads the bit. | `as_attacker = 1` |  | `d3_UpdateCannonProjectiles.c:91` |
| 1 | Volley in flight | update | `at_rest >= 3` | No volley | All three balls have landed or were never fired, so the volley is over. The flash light of the slot is released when it had one. | `as_attacker = 0`<br>`volleys++` | `d3_ReleaseLightSlot` | `d3_UpdateCannonProjectiles.c:175` |
| 2 | Volley in flight | update |  | Volley in flight | Balls are still in the air: each one is advanced and its model moved. The slot mode picks the simple ballistic stepper (0) or the Heun integrator. |  | `d3_StepBallisticProjectile` `d3_StepProjectileHeun` `gm_ApplyCannonImpact` | `d3_UpdateCannonProjectiles.c:97` |
| 3 | No volley | update | `light_bit` | No volley | No volley is running but the slot still holds a flash light, which is released. |  | `d3_ReleaseLightSlot` | `d3_UpdateCannonProjectiles.c:93` |
| 4 | No volley | update |  | No volley | Nothing to do for this slot besides the reload values. |  |  | `d3_UpdateCannonProjectiles.c:91` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `fire` | Volley started | Game code not covered by this machine sets bit 1 of the slot flags and puts the ball entries into state 1. |
| `update` | d3_UpdateCannonProjectiles() | Runs from the game loop. Elapsed game minutes also refill three per slot values toward 1.0, most likely reload progress. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `at_rest` | input | int | 0 | 0..3 | Balls of the slot that are idle or hit the ground in this update. |
| `light_bit` | input | bool | 0 |  | Bit 2 of the slot flags: the slot owns a light slot (muzzle flash) that is to be released. |
| `as_attacker` | internal | bool | 0 |  | Bit 0 of the slot flags. It is passed to gm_ApplyCannonImpact as the first argument and cleared with the volley bit; its exact meaning is set by the caller that fires. |
| `volleys` | output | int | 0 |  | Finished volleys. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCannonProjectiles` | C source | RELOC | GOLDTL `0x004efde0` | [`d3_UpdateCannonProjectiles.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonProjectiles.c) |

## Sub-machines

- [Cannonball flight state](d3-projectile-flight.md): Each cannonball entry has a state word at +0x5c: 0 idle, 1 flying, 2 hit the terrain, 3 left the map. The step functions integrate the flight and set 2 or 3; d3_UpdateCannonProjectiles then removes the ball model, applies the impact and returns the entry to idle.

## Notes

- Slots with id -1 are unused and skipped (line 83). The function switches to scene context 0 (the town map) for the update and restores the previous context after.
- The three floats x, y, z of a slot rise by elapsed minutes / 60 * 0.1 per call and are capped at 1.0 (lines 85 to 90). Their reader is not covered by this machine, so the reload reading is an inference.
- GOLD 0x004edf80 and GOLDDETL 0x004dc150 are RELOC twins. GOLD sets different object flag bytes on the ball model (lines 123 to 131).

# Cannon tower volley slots

Generated from [`data/engine3d/d3-cannon-projectile-slots.json`](../../data/engine3d/d3-cannon-projectile-slots.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

gm_CannonTowers holds eight slots, one per firing cannon position, each with up to three cannonballs. d3_UpdateCannonProjectiles advances every ball of a slot whose volley mask 2 is set, shows a kugel (ball) model for it, hands impacts to the game rules and ends the volley when all three balls are at rest. A slot whose release mask 4 is set is freed (id -1) once it has no volley.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-cannon-projectile-slots)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Cannon tower volley slots](../../svg/engine3d/d3-cannon-projectile-slots.svg)

```mermaid
stateDiagram-v2
    state "No volley" as s0
    state "Volley in flight" as s1
    state "Slot free" as s2
    [*] --> s0
    s0 --> s1: fire
    s1 --> s2: update [at_rest ≥ 3 && light_bit]
    s1 --> s0: update [at_rest ≥ 3]
    s1 --> s1: update
    s0 --> s2: update [light_bit]
    s0 --> s0: update
    s2 --> s0: acquire
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No volley | `flags mask 2 clear` | initial | The cannon position is assigned (id is not -1) but nothing is in the air. Only the reload values advance. |  |
| Volley in flight | `flags mask 2 set` | normal | At least one cannonball of this slot may be flying. Each ball is stepped and drawn until it lands (state 2) or ends without impact (state 3). | [Cannonball flight state](d3-projectile-flight.md) |
| Slot free | `id -1` | normal | The slot belongs to no cannon and is skipped by the update until d3_AcquireSlot170 hands it out again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No volley | fire |  | Volley in flight | A cannon fires. The setter is not covered by this machine; d3_UpdateCannonProjectiles:30 is where the update loop reads the bit. | `as_attacker = 1` |  | `d3_UpdateCannonProjectiles:30` |
| 1 | Volley in flight | update | `at_rest >= 3 && light_bit` | Slot free | The volley is over and a release was requested: d3_ReleaseLightSlot frees the slot (id -1, flags 0). When all three entries were already idle at the start of the update the call runs twice (d3_UpdateCannonProjectiles:43,116). | `as_attacker = 0`<br>`volleys++` | `d3_ReleaseLightSlot` | `d3_UpdateCannonProjectiles:114` |
| 2 | Volley in flight | update | `at_rest >= 3` | No volley | All three balls have landed or were never fired, so the volley is over and masks 1 and 2 are cleared. | `as_attacker = 0`<br>`volleys++` |  | `d3_UpdateCannonProjectiles:114` |
| 3 | Volley in flight | update |  | Volley in flight | Balls are still in the air: each one is advanced and its model moved. The slot mode picks the simple ballistic stepper (0) or the Heun integrator. A ball that lands (state 2) loses its model, goes to gm_ApplyCannonImpact and the slot callback and counts as at rest. A ball that ends in state 3 loses its model and fires the callback with no impact; it counts as at rest only from the next update. |  | `d3_StepBallisticProjectile` `d3_StepProjectileHeun` `d3_CreateSceneModelObject` `d3_SetNodePosition` `d3_DestroyObject` `gm_ApplyCannonImpact` | `d3_UpdateCannonProjectiles:36` |
| 4 | No volley | update | `light_bit` | Slot free | No volley is running and a release was requested: d3_ReleaseLightSlot frees the slot (id -1, flags 0). |  | `d3_ReleaseLightSlot` | `src/Develop/Units/d3/d3_ReleaseLightSlot.c:32` |
| 5 | No volley | update |  | No volley | Nothing to do for this slot besides the reload values. |  |  | `d3_UpdateCannonProjectiles:30` |
| 6 | Slot free | acquire |  | No volley | A cannon claims the free slot; its id is stored and the flags stay 0. |  | `d3_AcquireSlot170` | `src/Develop/Units/d3/d3_AcquireSlot170.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `fire` | Volley started | Game code not covered by this machine sets mask 2 of the slot flags and puts the ball entries into state 1. |
| `update` | d3_UpdateCannonProjectiles() | Runs from the game loop. Elapsed game minutes also refill three per slot values toward 1.0, most likely reload progress. |
| `acquire` | d3_AcquireSlot170(id) | cm_ExDispatchSlotNCt assigns a free slot to a cannon id (or finds the slot already holding it). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `at_rest` | input | int | 0 | 0..3 | Balls of the slot that are idle or hit the ground in this update. |
| `light_bit` | input | bool | 0 |  | Mask 4 of the slot flags: release requested. d3_ReleaseLightSlot (a misleading name, RELOC at 0x004efd70) sets this mask and frees the slot (id -1, flags 0) unless one of its balls is in state 2 or 3. |
| `as_attacker` | internal | bool | 0 |  | Mask 1 of the slot flags. It is passed to gm_ApplyCannonImpact as the first argument and cleared with the volley mask; its exact meaning is set by the caller that fires. |
| `volleys` | output | int | 0 |  | Finished volleys. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCannonProjectiles` | C source | RELOC | GOLDTL `0x004efde0` | [`d3_UpdateCannonProjectiles.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonProjectiles.c) |
| `d3_ReleaseLightSlot` | C source | RELOC | GOLDTL `0x004efd70` | [`d3_ReleaseLightSlot.c`](../../../../src/Develop/Units/d3/d3_ReleaseLightSlot.c) |
| `d3_AcquireSlot170` | C source | RELOC | GOLDTL `0x004f0960` | [`d3_AcquireSlot170.c`](../../../../src/Develop/Units/d3/d3_AcquireSlot170.c) |

## Sub-machines

- [Cannonball flight state](d3-projectile-flight.md): Each cannonball entry has a state word at +0x5c: 0 idle, 1 flying, 2 hit the terrain, 3 left the map. The step functions integrate the flight and set 2 or 3; d3_UpdateCannonProjectiles then removes the ball model, applies the impact and returns the entry to idle.

## Notes

- Slots with id -1 are unused and skipped (d3_UpdateCannonProjectiles:22). The function switches to scene context 0 (the town map) for the update and restores the previous context after.
- The three floats x, y, z of a slot rise by elapsed minutes / 60 * 0.1 per call and are capped at 1.0 (d3_UpdateCannonProjectiles:24-29). Their reader is not covered by this machine, so the reload reading is an inference.
- GOLD 0x004edf80 and GOLDDETL 0x004dc150 are RELOC twins. GOLD sets different object flag bytes on the ball model (d3_UpdateCannonProjectiles:62-70).
- The state 3 branch writes data[i * 4 + 2] = -1 and the state 2 branch writes *data = -1 without checking data for null (d3_UpdateCannonProjectiles:82,109).
- d3_AcquireSlot170 tests free >= -1, which is always true, so with all eight slots taken it writes the id to gm_CannonTowers[-1] (d3_AcquireSlot170:20).

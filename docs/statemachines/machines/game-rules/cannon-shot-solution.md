# Cannon shot solution cache

Generated from [`data/game-rules/cannon-shot-solution.json`](../../data/game-rules/cannon-shot-solution.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Fights and movement](map-game-rules-combat.md)

gm_ComputeCannonShot works out whether a Kanone (cannon) building can hit a target and stores the firing solution in globals keyed by gunner and building. Every call first invalidates the stored solution; only a call that passes all checks leaves one behind.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cannon-shot-solution)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 14 | `gm_CachedCannonActorId, gm_CachedCannonBuildingId` |

Reviewed: a second reader compared every transition with the code.

![Cannon shot solution cache](../../svg/game-rules/cannon-shot-solution.svg)

```mermaid
stateDiagram-v2
    state "No solution" as s0
    state "Solution stored" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: compute [!slot_found]
    any_state --> s0: compute [!endpoints_ok]
    any_state --> s0: compute [!ap_ok]
    any_state --> s0: compute [!trajectory_ok]
    any_state --> s0: compute [!ammo_ok]
    any_state --> s0: compute [!can_fire]
    any_state --> s0: compute [!funds_ok]
    any_state --> s1: compute
    s1 --> s1: fire [!ids_match]
    s1 --> s1: fire [ammo_kind == 1]
    s1 --> s1: fire [ammo_kind == 2]
    s1 --> s1: fire [ammo_kind == 3]
    s1 --> s1: fire
    s0 --> s0: fire
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No solution | `-1` | initial | No shot is prepared. gm_CachedCannonActorId and gm_CachedCannonBuildingId are -1. |  |
| Solution stored |  | normal | A shot is prepared for one gunner and one cannon building and can be fired. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | compute | `!slot_found` | No solution | The building has no artillery record, so it cannot fire. Any older solution is discarded. |  | `gm_LookupSlot170ByKey` | `gm_ComputeCannonShot.c:106` |
| 1 | any state | compute | `!endpoints_ok` | No solution | The muzzle position or the target position cannot be determined. Any older solution is discarded. |  | `gm_GetCannonShotEndpoints` | `gm_ComputeCannonShot.c:109` |
| 2 | any state | compute | `!ap_ok` | No solution | The gunner has fewer action points (+0x194) than the randomly chosen cannon type needs. Any older solution is discarded. |  | `gm_GetArtilleryLimits` `gm_ComputeCannonShotStats` | `gm_ComputeCannonShot.c:115` |
| 3 | any state | compute | `!trajectory_ok` | No solution | No ballistic arc between -15 and +45 degrees reaches the target within the cannon's muzzle speed range. Any older solution is discarded. |  | `gm_GetCannonPowerScale` `d3_CalcParticleSphereMass` `d3_CalcSpeedRangeFromMass` `gm_SolveBallisticTrajectory` | `gm_ComputeCannonShot.c:142` |
| 4 | any state | compute | `!ammo_ok` | No solution | The volley needs more ammunition of the chosen kind than the building has in stock. Any older solution is discarded. |  | `gm_CalcArtilleryVolleyCost` | `gm_ComputeCannonShot.c:147` |
| 5 | any state | compute | `!can_fire` | No solution | The gunner cannot pay for the shot. gm_CanFireCannonShot needs 2 to 6 action points (+0x194), depending on the cannon type, and enough money for the calculated price. Any older solution is discarded. |  | `gm_CanFireCannonShot` | `gm_ComputeCannonShot.c:150` |
| 6 | any state | compute | `!funds_ok` | No solution | The shot costs more than a quarter of the gunner's available money. Any older solution is discarded. |  | `gm_SumQueryEntryValues` | `gm_ComputeCannonShot.c:154` |
| 7 | any state | compute |  | Solution stored | A valid shot is found. Origin, velocity, direction, spread axis, damage, cost, power, ammunition kind and effect index are stored together with the gunner and building ids. |  |  | `gm_ComputeCannonShot.c:168` |
| 8 | Solution stored | fire | `!ids_match` | Solution stored | A solution is stored, but for another gunner or another cannon, so ai_FireCannonVolley returns 0 without firing. The stored solution stays. | `balls = 0` |  | `0x004a656b` |
| 9 | Solution stored | fire | `ammo_kind == 1` | Solution stored | The cannon fires one ball, spawned 50 units ahead of the muzzle along the stored velocity and scattered by the building's spread. The stored solution stays stored for the next volley. | `balls = 1` | `gm_CalcArtillerySpread` `gm_GetCannonPowerScale` `d3_SpawnPhysicsParticle` `d3_PerturbParticleVelocity` `gm_CalcArtilleryVolleyCost` `gm_SendCannonVolleys` | `0x004a65e4` |
| 10 | Solution stored | fire | `ammo_kind == 2` | Solution stored | The cannon fires two balls 40 units ahead of the muzzle, set 5 units to each side along the spread axis. | `balls = 2` | `gm_CalcArtillerySpread` `gm_GetCannonPowerScale` `d3_SpawnPhysicsParticle` `d3_PerturbParticleVelocity` `gm_CalcArtilleryVolleyCost` `gm_SendCannonVolleys` | `0x004a66cb` |
| 11 | Solution stored | fire | `ammo_kind == 3` | Solution stored | The cannon fires three balls 40 units ahead of the muzzle: one 5 units forward along the shot direction and two 3 units back, set 5 units to each side along the spread axis. | `balls = 3` | `gm_CalcArtillerySpread` `gm_GetCannonPowerScale` `d3_SpawnPhysicsParticle` `d3_PerturbParticleVelocity` `gm_CalcArtilleryVolleyCost` `gm_SendCannonVolleys` | `0x004a68af` |
| 12 | Solution stored | fire |  | Solution stored | Any other stored ammunition kind fires nothing and the function returns 0. | `balls = 0` |  | `0x004a68b2` |
| 13 | No solution | fire |  | No solution | The stored ids do not match the gunner and cannon, so ai_FireCannonVolley returns without firing. | `balls = 0` |  | `0x004a656b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `compute` | gm_ComputeCannonShot(actor, building, target) | The AI or a debug key asks for a shot at a target building. |
| `fire` | ai_FireCannonVolley(actor, cannon) | The volley is fired with the stored solution. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_found` | input | bool | 1 |  | gm_LookupSlot170ByKey(building id) returns the artillery record. |
| `endpoints_ok` | input | bool | 1 |  | gm_GetCannonShotEndpoints returns 0. |
| `ap_ok` | input | bool | 1 |  | The gunner has at least as many action points (+0x194) as the rolled cannon type costs. |
| `trajectory_ok` | input | bool | 1 |  | gm_SolveBallisticTrajectory returns 0. |
| `ammo_ok` | input | bool | 1 |  | gm_CalcArtilleryVolleyCost does not exceed the stock float of the rolled ammunition kind. |
| `can_fire` | input | bool | 1 |  | gm_CanFireCannonShot returns nonzero and yields damage and cost. |
| `funds_ok` | input | bool | 1 |  | A quarter of gm_SumQueryEntryValues(gunner +0x178) covers the cost. |
| `ids_match` | input | bool | 1 |  | The gunner and cannon passed to ai_FireCannonVolley are the ones the stored solution was computed for (0x00772848 equals the gunner id, 0x0077284c the building id). |
| `ammo_kind` | input | int | 1 | 1 = one ball, 2 = two balls side by side, 3 = three balls | Stored ammunition kind gm_CannonAmmoKind (0x00772894), rolled by gm_ComputeCannonShot. It sets how many projectiles one volley spawns. |
| `balls` | output | int | 0 | 0..3 | Number of projectiles the last fire call spawned and passed to gm_SendCannonVolleys; 0 when nothing was fired. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ComputeCannonShot` | C source | RELOC | GOLDTL `0x004a6210` | [`gm_ComputeCannonShot.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ComputeCannonShot.c) |
| `ai_FireCannonVolley` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004a6550` | [`ai_FireCannonVolley.c`](../../../../src/Develop/DieGildeAddOn/game/ai_FireCannonVolley.c) |

## Notes

- Lines 102 and 103 reset both ids before any check.
- ai_FireCannonVolley is SIZE_MISMATCH in C and was read from GoldTL 0x004a6550 to 0x004a6bac. It returns 0 unless 0x00772848 equals the gunner id (0x004a6569) and 0x0077284c the building id (0x004a657e). It then branches on the ammunition kind 0x00772894 (1 at 0x004a65e4, 2 at 0x004a66cb, 3 at 0x004a68af, else exit at 0x004a6ba0), spawns that many particles, perturbs each with the spread, and calls gm_CalcArtilleryVolleyCost with the ball count and gm_SendCannonVolleys(cannon, gunner, up to three particles, cost, 0x007728b8, 0x007728b4), returning 1. It never writes the stored ids. The call order and arguments match ai_FireCannonVolley.c:85-210; the x87 offset arithmetic was not compared instruction by instruction.
- The cannon type and the ammunition kind are rolled with gm_RandomMod within the limits from gm_GetArtilleryLimits (lines 112 and 118).
- The shot power is the solved speed as a percentage of the allowed speed range (line 144).
- GoldDETL stores the results in separate globals, GoldTL and Gold in the struct at g_77284c (lines 169 to 187).

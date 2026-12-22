# Cannonball flight state

Generated from [`data/engine3d/d3-projectile-flight.json`](../../data/engine3d/d3-projectile-flight.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Cannon tower volley slots](d3-cannon-projectile-slots.md)

Each cannonball entry has a state word at +0x5c: 0 idle, 1 flying, 2 hit the terrain, 3 left the map. The step functions integrate the flight and set 2 or 3; d3_UpdateCannonProjectiles then removes the ball model, applies the impact and returns the entry to idle.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-projectile-flight)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Cannonball flight state](../../svg/engine3d/d3-projectile-flight.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Flying" as s1
    state "Hit terrain" as s2
    state "Left the map" as s3
    [*] --> s0
    s0 --> s1: launch
    s1 --> s3: step [!on_map]
    s1 --> s2: step [terrain_hit && steps ＞ 50]
    s1 --> s1: step
    s3 --> s0: collect
    s2 --> s0: collect
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle | `0` | initial | No ball in this entry. It counts as at rest for the end of the volley. |  |
| Flying | `1` | normal | The ball is in the air. The player sees a kugel (ball) model that is created on the first successful step and moved every update. |  |
| Hit terrain | `2` | normal | The ball struck the terrain. Its kinetic energy at that moment (0.5 * mass +0x54 * speed squared) is stored at +0x58 for the damage calculation. |  |
| Left the map | `3` | normal | The ball flew outside the terrain grid, so there is nothing to damage. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | launch |  | Flying | A cannon shot starts. The setter is not covered by this machine; line 108 is where the update loop tests for state 1. | `steps = 0`<br>`has_energy = 0` |  | `d3_UpdateCannonProjectiles.c:109` |
| 1 | Flying | step | `!on_map` | Left the map | The ball position at the start of the call is no longer over the map. The shot is written off with zero energy. The map test runs once per call, before the substep loop. | `has_energy = 0`<br>returns `0` |  | `0x005e98ea` |
| 2 | Flying | step | `terrain_hit && steps > 50` | Hit terrain | A substep's flight path crossed the terrain (height plus clearance above the point). The first 50 steps are exempt so the ball cannot hit the ground right at the muzzle. | `has_energy = 1`<br>returns `0` |  | `0x005e9d64` |
| 3 | Flying | step |  | Flying | The ball catches up with the game clock: the step function runs one integration substep under gravity and drag for every tick from +0x60 to gm_GameTicks (0x006b7fac), stopping early at a terrain hit, so one call can move the ball many steps or none. The model is then placed at the new position. | `steps++`<br>returns `1` | `d3_TraceTerrainSegment` `d3_CreateSceneModelObject` `d3_SetNodePosition` | `d3_UpdateCannonProjectiles.c:134` |
| 4 | Left the map | collect |  | Idle | The ball model is removed and the owner's shot record is marked -1 (no target reached) before its callback runs. |  | `d3_DestroyObject` | `d3_UpdateCannonProjectiles.c:148` |
| 5 | Hit terrain | collect |  | Idle | The ball model is removed and gm_ApplyCannonImpact deals the damage at the impact point; then the owner's callback is told which ball landed. |  | `d3_DestroyObject` `gm_ApplyCannonImpact` | `d3_UpdateCannonProjectiles.c:169` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `launch` | Ball fired | The firing code not covered by this machine fills position and velocity and sets the state to 1. |
| `step` | Step function | d3_StepBallisticProjectile or d3_StepProjectileHeun, called once per update for a flying ball. |
| `collect` | Update loop post-processing | d3_UpdateCannonProjectiles looks at the state right after the step. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `on_map` | input | bool | 1 |  | d3sm_3D2SuperMap could map the ball position to a terrain cell. |
| `terrain_hit` | input | bool | 0 |  | d3_TraceTerrainSegment found the terrain between the old and new position. |
| `steps` | internal | int | 0 | 0..100000 | Step counter at +0x64, raised once per integration substep. +0x60 counts the game tick the ball has been integrated up to. |
| `has_energy` | output | bool | 0 |  | +0x58 holds the kinetic energy at impact (nonzero) or 0 when the ball was lost. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCannonProjectiles` | C source | RELOC | GOLDTL `0x004efde0` | [`d3_UpdateCannonProjectiles.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonProjectiles.c) |
| `d3_StepBallisticProjectile` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005e9870` | [`d3_StepBallisticProjectile.c`](../../../../src/Develop/Units/d3/d3_StepBallisticProjectile.c) |
| `d3_StepProjectileHeun` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005e9da0` | [`d3_StepProjectileHeun.c`](../../../../src/Develop/Units/d3/d3_StepProjectileHeun.c) |
| `d3_StepProjectile` | native disassembly | NEAR_MATCHING | GOLDTL `0x005e94b0` | [`d3_StepProjectile.c`](../../../../src/Develop/Units/d3/d3_StepProjectile.c) |
| `d3_StepProjectilePhysics` | native disassembly | NEAR_MATCHING | GOLDTL `0x005e90e0` | [`d3_StepProjectilePhysics.c`](../../../../src/Develop/Units/d3/d3_StepProjectilePhysics.c) |
| `d3_TraceTerrainSegment` | C source | RELOC | GOLDTL `0x005ea2d0` | [`d3_TraceTerrainSegment.c`](../../../../src/Develop/Units/d3/d3_TraceTerrainSegment.c) |

## Notes

- All four step functions are SIZE_MISMATCH or NEAR_MATCHING in C. Read from GOLDTL bytes, the state writes only: d3_StepBallisticProjectile 3 at 0x005e98ea and 2 at 0x005e9d64; d3_StepProjectileHeun 0x005e9e1a and 0x005ea294; d3_StepProjectile 0x005e9511 and 0x005e983f; d3_StepProjectilePhysics 0x005e9141 and 0x005e946f. All four share the same rule (off map gives 3, terrain hit after more than 0x32 steps gives 2).
- In GOLDTL d3_StepBallisticProjectile (0x005e9870) and d3_StepProjectileHeun (0x005e9da0) are the same 1318 byte body; the only difference is the time step constant (1/74 at 0x006660ec against 1/148 at 0x006660f0), both with gravity 9.81 (0x006660e8). Their drag and integration arithmetic was not traced further because no state depends on it. d3_StepProjectile (0x005e94b0) and d3_StepProjectilePhysics (0x005e90e0) have no call reference and no stored pointer in the GOLDTL image, so they are never run there.
- d3_TraceTerrainSegment (RELOC) walks the grid cells between two points and reports the first cell whose height lies above the segment. It keeps no state.
- The GOLD twins (0x005dc5f0, 0x005dcb20) and GOLDDETL d3_StepProjectileHeun (0x005ca8c0) have the GOLDTL instruction sequence with only relocated addresses changed; GOLD calls d3_SampleHeightmap where GOLDTL calls d3sm_3D2SuperMap. GOLDDETL d3_StepBallisticProjectile (0x005ca390) is listed at 976 bytes, but its body runs to the ret at 0x005ca8b5 (1318 bytes); the listed part matches GOLDTL instruction for instruction. All write state 3 at offset 0x7a and state 2 at offset 0x4f4 of the body.
- Both live step functions loop gm_GameTicks - (+0x60) times (0x005e98bc, loop back at 0x005e9d2d in d3_StepBallisticProjectile; 0x005e9dec and 0x005ea25d in d3_StepProjectileHeun). When the ball is already up to date the loop does not run and the call returns 1 without moving it.

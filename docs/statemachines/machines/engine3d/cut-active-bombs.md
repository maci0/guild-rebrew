# Thrown bomb slot

Generated from [`data/engine3d/cut-active-bombs.json`](../../data/engine3d/cut-active-bombs.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

A timed bomb (item 0x174) thrown in a fight occupies one of 32 slots (scene object and spawn tick). cut_UpdateActiveBombs lets it explode 350 ticks later, hurts every fighter within 170 units and frees the slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-active-bombs)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 4 | `d3_ActiveBombs[i].object` |

Reviewed: a second reader compared every transition with the code.

![Thrown bomb slot](../../svg/engine3d/cut-active-bombs.svg)

```mermaid
stateDiagram-v2
    state "Slot empty" as s0
    state "Bomb lying on the ground" as s1
    [*] --> s0
    s0 --> s1: spawn
    s1 --> s1: update [age ≤ 0x15e]
    s1 --> s0: update
    s0 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot empty | `0` | initial | No bomb uses the slot. |  |
| Bomb lying on the ground |  | normal | The 'ob_BOMBE' model is in the scene and its fuse is burning. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot empty | spawn |  | Bomb lying on the ground | A bomb model is created at the given place in the first free slot and the current tick is stored as fuse start. |  | `d3_CreateSceneModelObject` | `d3_SpawnBombObject.c:24` |
| 1 | Bomb lying on the ground | update | `age <= 0x15e` | Bomb lying on the ground | The fuse of 0x15e (350) ticks has not run out; the bomb is counted as alive. | `alive += 1` |  | `cut_UpdateActiveBombs.c:82` |
| 2 | Bomb lying on the ground | update |  | Slot empty | The bomb explodes: a sound plays and smoke, debris and a fireball appear. Each active fighter closer than 170 units loses hit points, a random value in the range of weapon spec 0x174 scaled by the fighter's percentage at +0x1c and falling off linearly with distance. Survivors play the 'Explosion_s' animation. The model is destroyed. | `alive += 1` | `sb_PlayVoice` `d3_CreateSmokeEmitter` `d3_SpawnRockDebrisEffect` `d3_CreateExplosionEmitter` `d3_ScheduleActionTimer` `cut_HandleUnitDefeat` `ch_QueuePlayAnimation` `d3_DestroyObject` | `cut_UpdateActiveBombs.c:147` |
| 3 | Slot empty | update |  | Slot empty | No bomb lies here, so nothing can explode. |  |  | `cut_UpdateActiveBombs.c:80` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `spawn` | d3_SpawnBombObject(pos) | A fighter throws a bomb to a place on the battlefield. |
| `update` | cut_UpdateActiveBombs() | The fight loop checks all bombs once per update. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `age` | input | int | 0 | 0..1000 | gm_GameTicks minus the slot's spawn tick. |
| `alive` | output | int | 0 |  | Return value contribution: bombs seen alive in this update. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateActiveBombs` | C source | RELOC | GOLDTL `0x004cf180` | [`cut_UpdateActiveBombs.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateActiveBombs.c) |
| `d3_SpawnBombObject` | C source | RELOC | GOLDTL `0x004cf110` | [`d3_SpawnBombObject.c`](../../../../src/Develop/Units/d3/d3_SpawnBombObject.c) |

## Notes

- cut_UpdateActiveBombs is RELOC in GOLDTL and NEAR_MATCHING in GOLD and GOLDDETL; the GOLDTL C text was used.
- d3_SpawnBombObject returns 0 when all 32 slots are used. The slot table is zeroed in main_InitFrameProfile.c:15 (seen by grep only).
- The damage timer argument is 1 when the fighter belongs to the defender's side and 2 otherwise.

# Mine slot fuse and explosion

Generated from [`data/engine3d/d3-mine-explosion.json`](../../data/engine3d/d3-mine-explosion.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

d3_UpdateMineExplosions watches the placed mines of a battle. Each slot holds a mine object whose fuse is an object animation. When the animation reports finished, the mine blows up: smoke, earth debris and an explosion effect appear, the floor cell is cleared and rebuilt, the sound Explosion_s plays, characters within 100 units are hurt and the mine object is destroyed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-mine-explosion)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 4 |  |

Not yet reviewed by a second reader.

![Mine slot fuse and explosion](../../svg/engine3d/d3-mine-explosion.svg)

```mermaid
stateDiagram-v2
    state "Empty slot" as s0
    state "Fuse burning" as s1
    [*] --> s0
    s0 --> s1: place
    s1 --> s1: update [!fuse_done]
    s1 --> s0: update
    s0 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty slot | `o = 0` | initial | No mine in this slot. |  |
| Fuse burning | `o != 0` | normal | The mine lies on the map and its fuse animation is playing. It is counted in the return value. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty slot | place |  | Fuse burning | A mine is laid. The setter is not covered by this machine; the address is where the update loop reads the slot and the fuse flag. | `live++` |  | `0x004cf6f9` |
| 1 | Fuse burning | update | `!fuse_done` | Fuse burning | The fuse is still burning; the mine stays where it is. |  |  | `0x004cf6f9` |
| 2 | Fuse burning | update |  | Empty slot | The fuse ran out. The player sees and hears the explosion, the ground under the mine changes, nearby fighters take damage or are defeated, and the mine is removed from the map. | `blasts++`<br>`live--` | `d3_CreateSmokeEmitter` `d3_SpawnRockDebrisEffect` `d3_CreateExplosionEmitter` `d3_BuildFloorGeometry` `d3_UpdateFloorLighting` `sb_PlayVoice` `cut_HandleUnitDefeat` `d3_DestroyObject` | `0x004cf79b` |
| 3 | Empty slot | update |  | Empty slot | No mine lies in this slot, so it is skipped. |  |  | `0x004cf6f9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `place` | Mine placed | Battle code not covered by this machine stores a mine object in a free slot and starts its fuse animation. |
| `update` | d3_UpdateMineExplosions() | Per frame check of every slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fuse_done` | input | bool | 0 |  | Bit 0x20 of the animation byte at +0x2d of the mine's animation record: the fuse animation has ended. |
| `victims` | input | int | 0 | 0..8 | Characters within 100 units of the mine. |
| `live` | output | int | 0 |  | Return value: mines still waiting. |
| `blasts` | output | int | 0 |  | Mines that exploded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateMineExplosions` | native disassembly | NEAR_MATCHING | GOLDTL `0x004cf6b0` | [`d3_UpdateMineExplosions.c`](../../../../src/Develop/Units/d3/d3_UpdateMineExplosions.c) |

## Notes

- C status NEAR_MATCHING in all editions (GOLD 0x004ce830, GOLDDETL 0x004bcb90). Read from GOLDTL bytes: the weapon spec lookup at 0x004cf6d1, the fuse test at 0x004cf6f9, the three effect calls at 0x004cf79b, 0x004cf7d4 and 0x004cf7fa, the floor rebuild and relight at 0x004cf842 and 0x004cf84e, the sound at 0x004cf86a, the victim loop with cut_RandMod, d3_ScheduleActionTimer, cut_HandleUnitDefeat and ch_QueuePlayAnimation from 0x004cf917 to 0x004cf9a8, and d3_DestroyObject at 0x004cf9c3.
- Unverified remainder: how the damage amount is computed from the weapon spec and the random draw (0x004cf8c0 to 0x004cf970) was not worked out, and the number of slots was not confirmed from the loop bound.
- The rock debris effect it spawns is the creation path of d3-particle-effect-lifecycle.

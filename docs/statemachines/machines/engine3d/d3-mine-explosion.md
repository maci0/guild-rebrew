# Pot grenade slot fuse and explosion

Generated from [`data/engine3d/d3-mine-explosion.json`](../../data/engine3d/d3-mine-explosion.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

d3_UpdateMineExplosions watches the pot grenades (item 0x176, Topfgranate in A_Obj.dat) placed in a battle; the function name says mine, but the weapon it looks up is the pot grenade. Each slot holds a grenade object whose fuse is an object animation. When the animation reports finished, the grenade goes off: smoke, earth debris and an explosion effect appear, the floor cell is cleared and rebuilt, the sound Explosion_s plays, fighters within 100 units are hurt and the grenade object is destroyed. The timed bomb (item 0x174) is handled separately by cut_UpdateActiveBombs (cut-active-bombs).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-mine-explosion)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Pot grenade slot fuse and explosion](../../svg/engine3d/d3-mine-explosion.svg)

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
| Empty slot | `o = 0` | initial | No pot grenade in this slot. |  |
| Fuse burning | `o != 0` | normal | The pot grenade lies on the map and its fuse animation is playing. It is counted in the return value. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty slot | place |  | Fuse burning | A pot grenade is laid. The setter is not covered by this machine; the address is where the update loop reads the slot and the fuse flag. | `live++` |  | `0x004cf6f9` |
| 1 | Fuse burning | update | `!fuse_done` | Fuse burning | The fuse is still burning; the pot grenade stays where it is. |  |  | `0x004cf6f9` |
| 2 | Fuse burning | update |  | Empty slot | The fuse ran out. The player sees and hears the explosion and the pot grenade is removed. The floor is changed only when the cell byte at floor +0x14 is nonzero: the height byte at +0x10 drops by 5, the cell byte is cleared and the floor is rebuilt and relit. Every fighter within 100 units loses hit points (+0x24); one who survives plays kampf/arm_greifen. The bomb still counts in this update's return value. | `blasts++` | `d3_CreateSmokeEmitter` `d3_SpawnRockDebrisEffect` `d3_CreateExplosionEmitter` `d3_BuildFloorGeometry` `d3_UpdateFloorLighting` `sb_PlayVoice` `d3_GridPointToWorld` `cut_RandMod` `d3_ScheduleActionTimer` `cut_HandleUnitDefeat` `ch_QueuePlayAnimation` `d3_DestroyObject` | `0x004cf79b` |
| 3 | Empty slot | update |  | Empty slot | No pot grenade lies in this slot, so it is skipped. |  |  | `0x004cf6f9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `place` | Pot grenade placed | Battle code not covered by this machine stores a pot grenade object in a free slot and starts its fuse animation. |
| `update` | d3_UpdateMineExplosions() | Per frame check of every slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fuse_done` | input | bool | 0 |  | Mask 0x20 of the animation byte at +0x2d of the pot grenade's animation record: the fuse animation has ended. |
| `victims` | input | int | 0 | 0..8 | Live characters of the 32 entry ch_ContextCharacters table within 100 units of the pot grenade's grid point. |
| `live` | output | int | 0 |  | Return value: slots that held a pot grenade at the start of this update, including bombs that go off in it (the count is raised before the fuse test, 0x004cf6f1). |
| `blasts` | output | int | 0 |  | Pot grenades that went off. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateMineExplosions` | native disassembly | NEAR_MATCHING | GOLDTL `0x004cf6b0` | [`d3_UpdateMineExplosions.c`](../../../../src/Develop/Units/d3/d3_UpdateMineExplosions.c) |

## Notes

- C status NEAR_MATCHING in all editions (GOLD 0x004ce830, GOLDDETL 0x004bcb90). Read from GOLDTL bytes: the weapon spec lookup at 0x004cf6d1, the fuse test at 0x004cf6f9, the three effect calls at 0x004cf79b, 0x004cf7d4 and 0x004cf7fa, the floor rebuild and relight at 0x004cf842 and 0x004cf84e, the sound at 0x004cf86a, the victim loop with cut_RandMod, d3_ScheduleActionTimer, cut_HandleUnitDefeat and ch_QueuePlayAnimation from 0x004cf917 to 0x004cf9a8, and d3_DestroyObject at 0x004cf9c3.
- Damage per victim (0x004cf906 to 0x004cf970), with spec the weapon row of gm_LookupWeaponSpec(0x176) (+5 minimum, +6 maximum): n = trunc((cut_RandMod(max - min) + min) * (victim +0x1c) * 0.01), damage = trunc(n * (1 - distance * 0.01)) for distances below 100, subtracted from victim +0x24. d3_ScheduleActionTimer gets mode 1 when the victim's +0x16c is cut_CombatDefenderEntity, else 2. There are 32 projectile slots of 16 bytes from 0x009b9ec0 (bound 0x009ba0cc at 0x004cf9d3).
- The rock debris effect it spawns is the creation path of d3-particle-effect-lifecycle.
- Item 0x176 is the Topfgranate (pot grenade): it follows Bombe (0x174) and Lebenselexir (0x175) in the object prototype file A_Obj.dat, and cut-combat-hover-cursor names it Pot Grenade from the game's text. The maintainer's answer calls it the stink bomb, but the stink bomb is object 0x178 Unkendunk, the building item of timed-object-expiry.

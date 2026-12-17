# Combat hit resolution

Generated from [`data/game-rules/duel-hit-resolution.json`](../../data/game-rules/duel-hit-resolution.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Fights and movement](map-game-rules-combat.md) / [Tactical combat unit task](combat-unit-task.md)

gm_ResolveDuelHit runs when an attack animation reaches its hit frame. It decides whether the blow lands (weapon range and the damage value rolled by the task), plays hit or miss sounds by weapon type, applies the damage timer and lets the target flinch, parry, dodge or go down.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/duel-hit-resolution)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Combat hit resolution](../../svg/game-rules/duel-hit-resolution.svg)

```mermaid
stateDiagram-v2
    state "Waiting for a hit frame" as s0
    state "Range check" as s1
    state "Damage and pain" as s2
    state "Weapon sound" as s3
    state "Target reaction" as s4
    state "Resolved" as s5
    [*] --> s0
    s0 --> s1: hit-frame [combat_active && ranged]
    s0 --> s1: hit-frame
    s5 --> s1: hit-frame [combat_active && ranged]
    s5 --> s1: hit-frame
    s1 --> s2: [in_range && damage ＞ 0]
    s1 --> s3
    s2 --> s3
    s3 --> s5: [!both_alive || !in_range]
    s3 --> s4
    s4 --> s5: [defeated]
    s4 --> s5: [hit && weapon == 0x16e]
    s4 --> s5: [hit]
    s4 --> s5: [target_free && weapon != 0x15e && weapon != 0x1…]
    s4 --> s5: [target_free]
    s4 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a hit frame |  | initial | No blow is being resolved. |  |
| Range check |  | choice | A blow only counts if the target is still within weapon range. |  |
| Damage and pain |  | choice | A landed blow starts the damage timer on the target and may play a pain sound. |  |
| Weapon sound |  | choice | Sword, dagger and pistol have their own hit and miss sounds. |  |
| Target reaction |  | choice | The target goes down, flinches, parries or dodges. |  |
| Resolved |  | normal | The blow is resolved; control returns to the action system. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a hit frame | hit-frame | `combat_active && ranged` | Range check | The gear of both fighters is looked up and the distance is measured. The attacker fights in the active battle with gear of class 1 or 2 (+0x58), so its active item is used up (field +0x20 set to -1) before the hit test, whether or not the blow lands. | `item_used = 1` | `gm_GetEquippedCombatGear` `gm_CalcEntityFlatDistance` `gm_FindEntityActiveItem` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` | `gm_ResolveDuelHit.c:56` |
| 1 | Waiting for a hit frame | hit-frame |  | Range check | The gear of both fighters is looked up and the distance is measured. | `item_used = 0` | `gm_GetEquippedCombatGear` `gm_CalcEntityFlatDistance` | `gm_ResolveDuelHit.c:47` |
| 2 | Resolved | hit-frame | `combat_active && ranged` | Range check | A fighter strikes or shoots again, and the new blow is judged from the start. The attacker fights in the active battle with gear of class 1 or 2 (+0x58), so its active item is used up (field +0x20 set to -1) before the hit test, whether or not the blow lands. | `item_used = 1` | `gm_GetEquippedCombatGear` `gm_CalcEntityFlatDistance` `gm_FindEntityActiveItem` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` | `gm_ResolveDuelHit.c:56` |
| 3 | Resolved | hit-frame |  | Range check | A fighter strikes or shoots again, and the new blow is judged from the start. | `item_used = 0` | `gm_GetEquippedCombatGear` `gm_CalcEntityFlatDistance` | `gm_ResolveDuelHit.c:47` |
| 4 | Range check | automatic | `in_range && damage > 0` | Damage and pain | In range with damage: the target gets a damage timer (variant 1 if it belongs to the defender entity, else 2). | `hit = 1` | `d3_ScheduleActionTimer` | `gm_ResolveDuelHit.c:70` |
| 5 | Range check | automatic |  | Weapon sound | Out of range or no damage rolled: the blow is a miss. | `hit = 0` |  | `gm_ResolveDuelHit.c:54` |
| 6 | Damage and pain | automatic |  | Weapon sound | One time in ten the target shouts K_C2C_SCHMERZ from its voice bank, three times in ten a generic Schmerzschrei plays. |  | `cut_RandMod` `d3snd_QueueSound` `sb_PlayVoice` | `gm_ResolveDuelHit.c:75` |
| 7 | Weapon sound | automatic | `!both_alive \|\| !in_range` | Resolved | A dead fighter or a blow out of range ends here without sound or reaction. | `reaction = 0` |  | `gm_ResolveDuelHit.c:93` |
| 8 | Weapon sound | automatic |  | Target reaction | Hit sound "Treffer" or the miss sound "Daneben_s" of the sword or dagger bank; the pistol always plays "schuss_s". |  | `sb_PlayVoice` | `gm_ResolveDuelHit.c:96` |
| 9 | Target reaction | automatic | `defeated` | Resolved | The target is beaten; the defeat handler takes over. | `reaction = 5` | `cut_HandleUnitDefeat` | `gm_ResolveDuelHit.c:127` |
| 10 | Target reaction | automatic | `hit && weapon == 0x16e` | Resolved | Weapon 0x16e knocks the target out. Blood sprays and a free target first clutches its arm or belly as on a plain hit, then its alive byte becomes 4 and a status banner (text 0x1188) names the victim. | `reaction = 4` | `d3_SpawnBlutEffect` `ch_CancelActionQueue` `ch_NewAnimationAction` `d2_ShowStatusBanner` | `gm_ResolveDuelHit.c:145` |
| 11 | Target reaction | automatic | `hit` | Resolved | Blood sprays and a free target clutches its arm or belly (kampf/arm_greifen or kampf/bauch_greifen). | `reaction = target_free ? 1 : 0` | `d3_SpawnBlutEffect` `ch_CancelActionQueue` `ch_NewAnimationAction` | `gm_ResolveDuelHit.c:142` |
| 12 | Target reaction | automatic | `target_free && weapon != 0x15e && weapon != 0x160` | Resolved | A missed melee blow is parried (kampf_stich_abwehr). | `reaction = 2` | `ch_NewAnimationAction` | `gm_ResolveDuelHit.c:155` |
| 13 | Target reaction | automatic | `target_free` | Resolved | A missed shot makes the target dodge sideways (kampf_ausweichen_seite). | `reaction = 3` | `ch_NewAnimationAction` | `gm_ResolveDuelHit.c:159` |
| 14 | Target reaction | automatic |  | Resolved | The target is busy with another action and shows no reaction. | `reaction = 0` |  | `gm_ResolveDuelHit.c:153` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `hit-frame` | gm_ResolveDuelHit(action) | The attack action of a unit reaches its hit frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `damage` | input | int | 5 | 0..255 | Action field +0x184: the damage rolled for this attack, 0 for a miss. |
| `in_range` | input | bool | 1 |  | The attacker has gear and the target is within the gear range (+0xc). |
| `both_alive` | input | bool | 1 |  | Alive byte +8 of target and attacker are both nonzero. |
| `weapon` | input | int | 342 | 340 = 0x154, dagger sounds, 342 = 0x156, sword sounds, 344 = 0x158, sword sounds, 350 = 0x15e, pistol, 352 = 0x160, 366 = 0x16e, knock out weapon, 370 = 0x172, dagger sounds | Gear type id (+0) of the attacker. |
| `defeated` | input | bool | 0 |  | cut_HandleUnitDefeat(target) reports that the target went down. |
| `target_free` | input | bool | 1 |  | The target has no current action, or only an idle one (action byte +9 is ";"). |
| `combat_active` | input | bool | 0 |  | cut_CombatActive equals the id at cut_ActivePlayerEntity +4: the fight is part of the active battle. |
| `ranged` | input | bool | 0 |  | The attacker's gear class at +0x58 is 1 or 2, gear that uses up the attacker's active item on each blow. |
| `hit` | output | bool | 0 |  | The blow landed. |
| `reaction` | output | int | 0 | 0 = nothing, 1 = flinch (arm or belly grab), 2 = parry, 3 = dodge sideways, 4 = knocked out, 5 = defeated | What the target does. |
| `item_used` | output | bool | 0 |  | This blow cleared the attacker's active item (gm_FindEntityActiveItem, field +0x20 set to -1). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ResolveDuelHit` | C source | RELOC | GOLDTL `0x004d4950` | [`gm_ResolveDuelHit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ResolveDuelHit.c) |

## Notes

- The damage value comes from the attack task: combat-unit-task writes the rolled damage into task +0x24 and the hit flag into +0x20 before it sends cut command 2.
- Weapon type names are inferred from the sample banks used (cut_SwordSampleBank for 0x156 and 0x158, cut_DaggerSampleBank for 0x154, 0x16e and 0x172, cut_PistolSampleBank for 0x15e). Type 0x160 plays "Treffer" only on a hit; unarmed (type 0) always plays it.
- The damage itself is applied by the timer scheduled with d3_ScheduleActionTimer, outside this function.

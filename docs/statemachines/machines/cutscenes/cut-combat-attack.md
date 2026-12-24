# One attack of a fighter

Generated from [`data/cutscenes/cut-combat-attack.json`](../../data/cutscenes/cut-combat-attack.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

Shows one blow, shot or throw on every machine after the host has rolled the result. The weapon decides about the animation and whether the fighter needs a new order afterwards.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-attack)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![One attack of a fighter](../../svg/cutscenes/cut-combat-attack.svg)

```mermaid
stateDiagram-v2
    state "Ready" as s0
    state "Choosing the attack" as s1
    state "Striking" as s2
    state "Throwing a bomb" as s3
    state "Throwing a pot grenade" as s4
    state "Catching breath" as s5
    [*] --> s0
    s0 --> s1: attack [valid]
    s0 --> s0: attack
    s1 --> s3: [weapon == 3 && hit]
    s1 --> s4: [weapon == 4 && in_range]
    s1 --> s2: [weapon ＜ 3 && in_range && idle && hit]
    s1 --> s2: [weapon ＜ 3 && in_range && idle]
    s1 --> s0
    s2 --> s5: impact
    s3 --> s0: impact
    s4 --> s5: impact
    s5 --> s0: recovered
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Ready |  | initial | The fighter can strike. |  |
| Choosing the attack |  | choice | The weapon decides how the attack looks. |  |
| Striking |  | normal | The fighter hits or shoots. About one time in ten he shouts a battle cry. |  |
| Throwing a bomb |  | normal | The fighter lights and throws a bomb. | [Thrown weapon leaves the hand](cut-combat-thrown-weapon.md) |
| Throwing a pot grenade |  | normal | The fighter throws a pot grenade (item 0x176, Topfgranate) at a place. | [Thrown weapon leaves the hand](cut-combat-thrown-weapon.md) |
| Catching breath |  | normal | The fighter needs a moment before the next attack. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Ready | attack | `valid` | Choosing the attack | The fighter carries out his attack order. |  |  | `cut_StartCombatAttack:16` |
| 1 | Ready | attack |  | Ready | The order is already gone. |  |  | `cut_StartCombatAttack:19` |
| 2 | Choosing the attack | automatic | `weapon == 3 && hit` | Throwing a bomb | The bomb is thrown only if the host allowed it. On the hosting machine the fighter is at once sent to a nearby balanced tile and his order is cleared; if his position is off the walk map the function returns before that. |  | `ch_CreateQueuedAction` `d3sm_3D2SuperMap` `gm_FindBestBalancedTile` `cm_RequestChTalkAction` | `cut_StartCombatAttack:94` |
| 3 | Choosing the attack | automatic | `weapon == 4 && in_range` | Throwing a pot grenade | The target place is near enough for a throw. | `order_kept = 0` | `ch_CreateQueuedAction` `ch_CreateAction` `cut_RandMod` `sb_PlayVoice` | `cut_StartCombatAttack:125` |
| 4 | Choosing the attack | automatic | `weapon < 3 && in_range && idle && hit` | Striking | The blow hits. The health bar of the target drops at once. | `target_health = target_health - damage`<br>`order_kept = weapon == 2 ? 0 : 1` | `gm_RandomMod` `d3snd_QueueSound` `ch_CreateQueuedAction` `ch_CreateAction` `cut_RandMod` | `cut_StartCombatAttack:56` |
| 5 | Choosing the attack | automatic | `weapon < 3 && in_range && idle` | Striking | The blow misses. |  | `gm_RandomMod` `d3snd_QueueSound` `ch_CreateQueuedAction` `ch_CreateAction` `cut_RandMod` | `cut_StartCombatAttack:68` |
| 6 | Choosing the attack | automatic |  | Ready | The fighter is too far away or still busy, so nothing is shown. |  |  | `cut_StartCombatAttack:44` |
| 7 | Striking | impact |  | Catching breath | The target reacts with blood, a dodge or a fall. |  | `gm_ResolveDuelHit` | `cut_StartCombatAttack:88` |
| 8 | Throwing a bomb | impact |  | Ready | The bomb leaves the hand; the fighter waits for a new order. | `order_kept = 0` | `cut_FinishBombThrow` | `cut_StartCombatAttack:97` |
| 9 | Throwing a pot grenade | impact |  | Catching breath | The pot grenade flies. |  | `cut_FinishPotThrow` | `cut_StartCombatAttack:134` |
| 10 | Catching breath | recovered |  | Ready | The fighter can strike again. |  |  | `cut_StartCombatAttack:88` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attack` | Attack starts | The host reports an attack of this fighter. |
| `impact` | Moment of impact | The animation reaches the point where the weapon strikes or leaves the hand. |
| `recovered` | Ready again | The short pause of 140 to 169 ticks after the blow is over. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `weapon` | input | int | 0 | 0 = fists or close combat weapon, 1 = other weapon, 2 = one-time weapon 0x16e or 0x172, 3 = bomb (0x174), 4 = pot grenade (0x176) | Weapon in hand. |
| `valid` | input | bool | 1 |  | The order slot still holds a fighter and an order. |
| `in_range` | input | bool | 1 |  | Slot byte +0x1d: the target is within reach. |
| `idle` | input | bool | 1 |  | The fighter has no other movement to finish. |
| `hit` | input | bool | 1 |  | The host rolled a hit. |
| `damage` | input | int | 10 | 0..1000 | Damage rolled by the host. |
| `target_health` | output | int | 100 | -1000..1000 | Health of the target as shown on screen. |
| `order_kept` | output | bool | 1 |  | The fighter keeps attacking on his own after this blow. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_StartCombatAttack` | C source | RELOC | GOLDTL `0x004d8200` | [`cut_StartCombatAttack.c`](../../../../src/Develop/DieGildeAddOn/game/cut_StartCombatAttack.c) |

## Sub-machines

- [Thrown weapon leaves the hand](cut-combat-thrown-weapon.md): Last step of a throw. A bomb or a pot grenade appears in the world and the host takes one piece from the stock of the thrower.

## Notes

- cut_StartCombatAttack:90 reads the weapon record without the null check of cut_StartCombatAttack:29. That cannot crash: gm_GetEquippedCombatGear falls back to gm_LookupWeaponSpec(0), and the static weapon table gm_WeaponSpecs (GOLDTL 0x68b400, ten 0x5c byte entries, written by no code) holds id 0 as its last entry (0x68b734, animation kampf/schlagen1, bare fists). The null branches at cut_StartCombatAttack:29,59 are therefore dead code.
- Before the weapon is looked at, the target's shown health (+0x24) is set to the host's value p[10] for every attack report, also for a miss or a skipped attack (cut_StartCombatAttack:25-28). Only the host clears the order of a bomb thrower (cut_StartCombatAttack:104).

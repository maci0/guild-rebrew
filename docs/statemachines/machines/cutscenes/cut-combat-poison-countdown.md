# Lingering damage of a fighter

Generated from [`data/cutscenes/cut-combat-poison-countdown.json`](../../data/cutscenes/cut-combat-poison-countdown.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

A fighter hit by weapon 0x16e keeps losing health for a few intervals. The hosting machine counts them down every 350 ticks. That the weapon is poison is inferred from this effect.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-poison-countdown)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 | `unit +8` |

Reviewed: a second reader compared every transition with the code.

![Lingering damage of a fighter](../../svg/cutscenes/cut-combat-poison-countdown.svg)

```mermaid
stateDiagram-v2
    state "Normal" as s0
    state "Just hit" as s1
    state "Losing health" as s2
    [*] --> s0
    s0 --> s1: poisoned
    s1 --> s2: interval
    s2 --> s0: interval [status == 2]
    s2 --> s2: interval
    s1 --> s1: poisoned
    s2 --> s1: poisoned
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Normal | `100` | initial | The fighter suffers no lingering damage. |  |
| Just hit | `4` | normal | The fighter is so weakened that he does not count when the sides are compared. |  |
| Losing health |  | normal | The worst is over, but health still drops. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Normal | poisoned |  | Just hit | The weapon wounds the fighter and its effect begins. A message tells the player. | `status = 4` | `d2_ShowStatusBanner` | `gm_ResolveDuelHit.c:145` |
| 1 | Just hit | interval |  | Losing health | The fighter loses health and counts as fit again. | `status = 3`<br>`hits++` | `gm_LookupWeaponSpec` `cm_RequestReduceLifespan` | `0x004d0117` |
| 2 | Losing health | interval | `status == 2` | Normal | The effect wears off without further damage. | `status = 100` |  | `0x004d00c2` |
| 3 | Losing health | interval |  | Losing health | The fighter loses health once more. | `status = status - 1`<br>`hits++` | `gm_LookupWeaponSpec` `cm_RequestReduceLifespan` | `0x004d0117` |
| 4 | Just hit | poisoned |  | Just hit | A second hit changes nothing while the first is fresh. | `status = 4` |  | `gm_ResolveDuelHit.c:145` |
| 5 | Losing health | poisoned |  | Just hit | A second hit starts the effect again. | `status = 4` |  | `gm_ResolveDuelHit.c:145` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `poisoned` | Hit by weapon 0x16e | An enemy wounds the fighter with this weapon. |
| `interval` | 350 ticks passed | A frame of the hosting machine on which gm_GameTicks is an exact multiple of 350 (0x15e). A frame that skips that tick value skips the interval. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `status` | internal | int | 100 | 0 = dead, 2 = two intervals left, 3 = three intervals left, 4 = just hit, does not count as a fit fighter, 100 = normal | Status byte +8 of the fighter. |
| `hits` | output | int | 0 | 0..100 | How often the lingering damage was dealt. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateCombatEffects` | native disassembly | RELOC | GOLDTL `0x004d0070` | [`cut_UpdateCombatEffects.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatEffects.c) |
| `gm_ResolveDuelHit` | C source | RELOC | GOLDTL `0x004d4950` | [`gm_ResolveDuelHit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ResolveDuelHit.c) |

## Notes

- Damage can kill the fighter at any time; that end is handled in duel-hit-resolution and the battle winner check.
- Each damaging interval passes (min + cut_RandMod(max - min)) * unit field +0x1c * 0.01 to cm_RequestReduceLifespan, with min and max the bytes +5 and +6 of weapon 0x16e's record; the host test compares cut_ActivePlayerEntity's id with the cutscene owner (0x004d0070-0x004d011c). All 32 context characters are processed in one pass.

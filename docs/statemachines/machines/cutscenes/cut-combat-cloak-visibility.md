# Hidden fighter

Generated from [`data/cutscenes/cut-combat-cloak-visibility.json`](../../data/cutscenes/cut-combat-cloak-visibility.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

A fighter who wears item 0x172 is hidden. His own side sees him half transparent. Enemies see him only when one of their people comes near, and then the more clearly the nearer that person is.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-cloak-visibility)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Hidden fighter](../../svg/cutscenes/cut-combat-cloak-visibility.svg)

```mermaid
stateDiagram-v2
    state "Visible" as s0
    state "Half transparent" as s1
    state "Invisible" as s2
    state "Discovered" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: frame [cloak && own_side]
    any_state --> s3: frame [cloak && distance ＜ 100]
    any_state --> s2: frame [cloak]
    any_state --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Visible |  | initial | Everybody sees the fighter. |  |
| Half transparent |  | normal | The own player sees his hidden man as a shadow. |  |
| Invisible |  | normal | The enemy player does not see him. |  |
| Discovered |  | normal | An enemy is near and the fighter becomes visible the closer he is. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `cloak && own_side` | Half transparent | The player always knows where his own hidden man is. |  | `gm_GetEquippedCombatGear` `gm_GetEntityControlMask` `d3_SetSubtreeVisible` `d3_ChangeObjectTransparency` | `0x004d017b` |
| 1 | any state | frame | `cloak && distance < 100` | Discovered | An enemy within 100 units notices the hidden man. His opacity is 255 minus 2.55 per unit of distance to the nearest living enemy. |  | `gm_GetEquippedCombatGear` `gm_GetEntityControlMask` `gm_EntitiesDifferByOwnerPtr` `gm_CalcEntityFlatDistance` `d3_SetSubtreeVisible` `d3_ChangeObjectTransparency` | `0x004d02b7` |
| 2 | any state | frame | `cloak` | Invisible | Nobody is near, so he stays unseen. |  | `gm_GetEquippedCombatGear` `gm_GetEntityControlMask` `gm_EntitiesDifferByOwnerPtr` `gm_CalcEntityFlatDistance` `d3_SetSubtreeVisible` | `0x004d0251` |
| 3 | any state | frame |  | Visible | Without the item there is nothing to hide. |  | `gm_GetEquippedCombatGear` | `0x004d015a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Next frame | The battle picture is updated. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cloak` | input | bool | 1 |  | The fighter carries item 0x172. |
| `own_side` | input | bool | 0 |  | The local player commands this fighter. |
| `distance` | input | int | 200 | 0..10000 | Distance to the nearest living enemy of the fighter in world units. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateCombatEffects` | native disassembly | RELOC | GOLDTL `0x004d0070` | [`cut_UpdateCombatEffects.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatEffects.c) |

## Notes

- The code never makes a fighter visible again who loses the item during the fight; the last rule only means that he is left as he is.

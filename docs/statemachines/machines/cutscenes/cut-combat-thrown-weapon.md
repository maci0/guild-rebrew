# Thrown weapon leaves the hand

Generated from [`data/cutscenes/cut-combat-thrown-weapon.json`](../../data/cutscenes/cut-combat-thrown-weapon.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md) / [One attack of a fighter](cut-combat-attack.md)

Last step of a throw. A bomb or a pot appears in the world and the host takes one piece from the stock of the thrower.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-thrown-weapon)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 3 | 4 |  |

Not yet reviewed by a second reader.

![Thrown weapon leaves the hand](../../svg/cutscenes/cut-combat-thrown-weapon.svg)

```mermaid
stateDiagram-v2
    state "Swinging" as s0
    state "Bomb lit" as s1
    state "Pot flies" as s2
    [*] --> s0
    s0 --> s2: release [pot && is_host]
    s0 --> s2: release [pot]
    s0 --> s1: release [is_host]
    s0 --> s1: release
    s1 --> [*]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Swinging |  | initial | The throwing animation runs. |  |
| Bomb lit |  | final | The bomb lies in the world and its fuse burns. |  |
| Pot flies |  | final | The pot flies to the chosen place. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Swinging | release | `pot && is_host` | Pot flies | The pot leaves the hand and the host counts one less. | `stock = stock - 1` | `cm_RequestChangeAttribute` `cut_SpawnBombThrow` | `cut_FinishPotThrow.c:32` |
| 1 | Swinging | release | `pot` | Pot flies | The pot leaves the hand. |  | `cut_SpawnBombThrow` | `cut_FinishPotThrow.c:32` |
| 2 | Swinging | release | `is_host` | Bomb lit | The bomb is thrown and the host counts one less. | `stock = stock - 1` | `d3_SpawnBombObject` `cm_RequestChangeAttribute` | `cut_FinishBombThrow.c:31` |
| 3 | Swinging | release |  | Bomb lit | The bomb is thrown. |  | `d3_SpawnBombObject` | `cut_FinishBombThrow.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `release` | Weapon leaves the hand | The throwing animation reaches the moment of release. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pot` | input | bool | 0 |  | The weapon is a pot (0x176), otherwise a bomb (0x174). |
| `is_host` | input | bool | 1 |  | This machine hosts the fight and keeps the stock. |
| `stock` | output | int | 3 | 0..100 | Pieces left in the active item of the thrower. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_FinishBombThrow` | C source | RELOC | GOLDTL `0x004d4d80` | [`cut_FinishBombThrow.c`](../../../../src/Develop/DieGildeAddOn/game/cut_FinishBombThrow.c) |
| `cut_FinishPotThrow` | C source | RELOC | GOLDTL `0x004d4e30` | [`cut_FinishPotThrow.c`](../../../../src/Develop/DieGildeAddOn/game/cut_FinishPotThrow.c) |

## Notes

- What a bomb does afterwards is described in cut-active-bombs.

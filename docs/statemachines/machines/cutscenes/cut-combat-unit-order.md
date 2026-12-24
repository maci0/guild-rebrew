# Order of one fighter

Generated from [`data/cutscenes/cut-combat-unit-order.json`](../../data/cutscenes/cut-combat-unit-order.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md) / [Task mix of a computer-led party](cut-combat-team-mode-assignment.md)

Turns the battle task of one computer-led fighter into a concrete order with a target. Without a suitable target the fighter keeps his old order.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-unit-order)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 13 | `e[0x1c4]` |

Reviewed: a second reader compared every transition with the code.

![Order of one fighter](../../svg/cutscenes/cut-combat-unit-order.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for an order" as s0
    state "Understanding the task" as s1
    state "Looking for a target" as s2
    state "Order sent" as s3
    state "No new order" as s4
    [*] --> s0
    s0 --> s1: order [fit]
    s0 --> s4: order
    s1 --> s2: [task == 0]
    s1 --> s3: [task == 5 && found]
    s1 --> s3: [task == 1 && found]
    s1 --> s3: [task == 2 && found]
    s1 --> s3: [task == 4 && found]
    s1 --> s3: [task == 3]
    s1 --> s4
    s2 --> s4: [weapon != 0 && ammo ≤ 0]
    s2 --> s3: [weapon == 2 && found]
    s2 --> s3: [weapon != 2 && found]
    s2 --> s4
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for an order |  | initial | The fighter does what he was told before. |  |
| Understanding the task |  | choice | The task is matched with the situation of the fighter. |  |
| Looking for a target |  | choice | The fighter wants to attack and checks weapon and ammunition. |  |
| Order sent |  | final | The fighter has a new order. |  |
| No new order |  | final | The fighter goes on as before. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for an order | order | `fit` | Understanding the task | The fighter is able to act. |  |  | `cut_AssignCombatUnitOrder:9` |
| 1 | Waiting for an order | order |  | No new order | The fighter is dead or lies on the ground. |  |  | `cut_AssignCombatUnitOrder:9` |
| 2 | Understanding the task | automatic | `task == 0` | Looking for a target | Task: attack. |  | `gm_GetEquippedCombatGear` | `cut_AssignCombatUnitOrder:11` |
| 3 | Understanding the task | automatic | `task == 5 && found` | Order sent | Task: run for the nearest exit. | `order = 3` | `d3_FindNearestEscapeNode` `gm_IssueEscapeOrder` | `cut_AssignCombatUnitOrder:46` |
| 4 | Understanding the task | automatic | `task == 1 && found` | Order sent | Task: carry off the nearest goods of the enemy. | `order = 6` | `d3_FindNearestEnemyWare` `he_QueueTradeWareCommand` | `cut_AssignCombatUnitOrder:53` |
| 5 | Understanding the task | automatic | `task == 2 && found` | Order sent | Task: take the nearest conquest point. | `order = 4` | `d3_FindNearestConquerNode` `cut_AssignConquerTarget` | `cut_AssignCombatUnitOrder:60` |
| 6 | Understanding the task | automatic | `task == 4 && found` | Order sent | Task: guard. The fighter steps back (order 7) to a good place near the current position. | `order = 7` | `cut_AssignGuardOrder` | `cut_AssignCombatUnitOrder:65` |
| 7 | Understanding the task | automatic | `task == 3` | Order sent | Task: cheer. The fighter gets order 8 and cheers. | `order = 8` | `cut_SendExitSlotCommand` | `cut_AssignCombatUnitOrder:68` |
| 8 | Understanding the task | automatic |  | No new order | There is no exit, no goods, no conquest point or no tile to guard within reach. A guard order is not sent when gm_FindBestBalancedTile finds no tile (cut_AssignGuardOrder returns -1). |  |  | `cut_AssignCombatUnitOrder:49` |
| 9 | Looking for a target | automatic | `weapon != 0 && ammo <= 0` | No new order | The weapon is empty. |  |  | `cut_AssignCombatUnitOrder:14` |
| 10 | Looking for a target | automatic | `weapon == 2 && found` | Order sent | A thrown weapon is aimed at the nearby cell with the most enemies and the fewest comrades close to it. | `order = 2` | `gm_FindBestCombatCell` `cut_AssignTargetOrder` | `cut_AssignCombatUnitOrder:30` |
| 11 | Looking for a target | automatic | `weapon != 2 && found` | Order sent | The fighter goes for a chosen enemy. | `order = 2` | `cut_FindCombatTarget` `cut_AssignTargetOrder` | `cut_AssignCombatUnitOrder:38` |
| 12 | Looking for a target | automatic |  | No new order | No worthwhile target was found. |  |  | `cut_AssignCombatUnitOrder:42` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `order` | Give the order | The party leader has finished planning. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `task` | input | int | 0 | 0 = attack, 1 = loot goods, 2 = conquer a point, 3 = cheer, 4 = guard, 5 = escape | Battle task, unit byte +0x1c4. |
| `fit` | input | bool | 1 |  | The fighter is alive and standing. |
| `weapon` | input | int | 0 | 0 = close combat or no ammunition needed, 1 = shoots at a person, 2 = thrown at a place | Weapon class from the weapon table. |
| `ammo` | input | int | 3 | 0..100 | Shots left. Only classes 1 and 2 use it. |
| `found` | input | bool | 1 |  | A target of the wanted kind (enemy, throwing place, goods, conquest point, exit, or for guarding a balanced tile within 8 cells) was found. |
| `order` | output | int | 0 | 0 = unchanged, 2 = attack, 3 = flee, 4 = conquer, 6 = loot (carry off goods), 7 = step back (to a guard place), 8 = cheer | Order code sent to the battle: 0 idle, 1 walk, 2 attack, 3 flee, 4 conquer, 5 surrender, 6 loot, 7 step back, 8 cheer. 0 here means no new order. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_AssignCombatUnitOrder` | C source | RELOC | GOLDTL `0x004d4250` | [`cut_AssignCombatUnitOrder.c`](../../../../src/Develop/DieGildeAddOn/game/cut_AssignCombatUnitOrder.c) |
| `cut_AssignGuardOrder` | C source | RELOC | GOLDTL `0x004d14b0` | [`cut_AssignGuardOrder.c`](../../../../src/Develop/DieGildeAddOn/game/cut_AssignGuardOrder.c) |

## Notes

- Task 3 gives order 8, cheer; order 7 is step back. The function name says that the fighter leaves his order slot, which the order codes do not support.
- gm_FindBestCombatCell (RELOC, gm_FindBestCombatCell:34) walks the grid cells in a diamond around the thrower, skips empty cells (0) and border cells (0xd), and scores each with gm_ScorePositionBalance (RELOC): plus 70/d for every living enemy and minus 70/d for every living comrade other than the thrower within twice the search radius (d = distance to the cell). It returns the best cell, and reports success only when its score exceeds 5, so a throw that would hit friends as much as foes is not made.
- The test at cut_AssignCombatUnitOrder:8 is wide: a fighter without a character object also passes it and would be read through a null pointer at cut_AssignCombatUnitOrder:18.

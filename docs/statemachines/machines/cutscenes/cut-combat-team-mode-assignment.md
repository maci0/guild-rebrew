# Task mix of a computer-led party

Generated from [`data/cutscenes/cut-combat-team-mode-assignment.json`](../../data/cutscenes/cut-combat-team-mode-assignment.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

Hands out battle tasks to the men of a computer-led party. It draws as many tasks as there are men, using the weights of the party, and gives each task to the man who suits it best. Afterwards every man gets the matching order.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-team-mode-assignment)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Task mix of a computer-led party](../../svg/cutscenes/cut-combat-team-mode-assignment.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "Drawing tasks" as s1
    state "Giving orders" as s2
    state "Orders given" as s3
    [*] --> s0
    s0 --> s1: plan [men ＞ 0]
    s0 --> s3: plan
    s1 --> s1: next [left ＞ 0 && (was_attacking || roll ＞ 25)]
    s1 --> s1: next [left ＞ 0]
    s1 --> s2: [left ≤ 0]
    s2 --> s3: next
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | The men carry out their current tasks. |  |
| Drawing tasks |  | normal | A task is drawn and the party looks for the man who suits it best. |  |
| Giving orders |  | normal | Each man turns his task into a concrete order. | [Order of one fighter](cut-combat-unit-order.md) |
| Orders given |  | final | The party has finished planning. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | plan | `men > 0` | Drawing tasks | The party gathers its men. | `left = men` | `cut_GetCombatActionWeights` | `cut_AssignCombatTeamOrders.c:56` |
| 1 | Waiting | plan |  | Orders given | There is nobody left to command. |  |  | `cut_AssignCombatTeamOrders.c:56` |
| 2 | Drawing tasks | next | `left > 0 && (was_attacking \|\| roll > 25)` | Drawing tasks | The best man takes the task and is out of the choice for the next one. | `left = left - 1`<br>`assigned++` | `cut_ScoreCombatUnitMode` | `cut_AssignCombatTeamOrders.c:77` |
| 3 | Drawing tasks | next | `left > 0` | Drawing tasks | The best man keeps his old task, so this draw is wasted. | `left = left - 1` | `cut_ScoreCombatUnitMode` | `cut_AssignCombatTeamOrders.c:81` |
| 4 | Drawing tasks | automatic | `left <= 0` | Giving orders | All draws are used up. |  |  | `cut_AssignCombatTeamOrders.c:84` |
| 5 | Giving orders | next |  | Orders given | Every man of the party has been told what to do. |  | `cut_AssignCombatUnitOrder` | `cut_AssignCombatTeamOrders.c:86` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `plan` | Reconsider | It is time for the party to think again. |
| `next` | Next draw | The next task is drawn and the best man for it is found. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `men` | input | int | 4 | 0..16 | Men on the list of the party. |
| `drawn` | input | int | 0 | 0 = attack, 1 = loot goods, 2 = conquer a point, 3 = give up the order, 4 = guard, 5 = escape | The task drawn by a random number against six cumulative weights of the party. |
| `was_attacking` | input | bool | 0 |  | The most suitable man already has the task attack, so he takes the new task for sure. |
| `roll` | input | int | 50 | 0..99 | Random percentage. Above 25 a man with another task accepts the new one. |
| `left` | internal | int | 0 | 0..16 | Tasks still to be drawn. |
| `assigned` | output | int | 0 | 0..16 | Men who received a new task in this pass. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_AssignCombatTeamOrders` | C source | RELOC | GOLDTL `0x004d3fe0` | [`cut_AssignCombatTeamOrders.c`](../../../../src/Develop/DieGildeAddOn/game/cut_AssignCombatTeamOrders.c) |
| `cut_ScoreCombatUnitMode` | C source | RELOC | GOLDTL `0x004d3e90` | [`cut_ScoreCombatUnitMode.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ScoreCombatUnitMode.c) |

## Sub-machines

- [Order of one fighter](cut-combat-unit-order.md): Turns the battle task of one computer-led fighter into a concrete order with a target. Without a suitable target the fighter keeps his old order.

## Notes

- Suitability (cut_ScoreCombatUnitMode.c): strong men attack, weak men and men without ammunition loot, men already conquering keep conquering, and wounded men guard or escape.

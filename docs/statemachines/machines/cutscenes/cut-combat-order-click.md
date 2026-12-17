# Order by mouse click

Generated from [`data/cutscenes/cut-combat-order-click.json`](../../data/cutscenes/cut-combat-order-click.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

Gives an order to one selected fighter after a left click on the battle map. What was clicked decides about the order.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-order-click)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Order by mouse click](../../svg/cutscenes/cut-combat-order-click.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for a click" as s0
    state "Looking at the target" as s1
    state "Order given" as s2
    [*] --> s0
    s0 --> s1: click
    s1 --> s2: [target == 1 && (enemy || shift) && possible]
    s1 --> s2: [target == 2]
    s1 --> s2: [target == 3]
    s1 --> s2: [target == 4]
    s1 --> s2: [target == 0 && possible]
    s1 --> s0: [target == 0]
    s1 --> s0
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a click |  | initial | The fighter is selected and listens. |  |
| Looking at the target |  | choice | The game finds out what was clicked. |  |
| Order given |  | final | The fighter has a new order and will be deselected. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a click | click |  | Looking at the target | The player points at something. |  |  | `cut_DispatchTacticalOrder.c:52` |
| 1 | Looking at the target | automatic | `target == 1 && (enemy \|\| shift) && possible` | Order given | The fighter attacks the clicked person. | `order = 2` | `cut_AssignTargetOrder` | `cut_DispatchTacticalOrder.c:58` |
| 2 | Looking at the target | automatic | `target == 2` | Order given | The fighter runs to the exit. | `order = 3` | `gm_IssueEscapeOrder` | `cut_DispatchTacticalOrder.c:66` |
| 3 | Looking at the target | automatic | `target == 3` | Order given | The fighter takes the conquest point. | `order = 4` | `cut_AssignConquerTarget` | `cut_DispatchTacticalOrder.c:71` |
| 4 | Looking at the target | automatic | `target == 4` | Order given | The fighter carries off the goods. | `order = 6` | `he_QueueTradeWareCommand` | `cut_DispatchTacticalOrder.c:76` |
| 5 | Looking at the target | automatic | `target == 0 && possible` | Order given | The fighter walks to the clicked spot. | `order = 1` | `cm_SendUpdateCutsceneEntitySlot` | `cut_DispatchTacticalOrder.c:95` |
| 6 | Looking at the target | automatic | `target == 0` | Waiting for a click | The spot cannot be reached and a message says so. |  | `d2_ShowStatusBanner` | `cut_DispatchTacticalOrder.c:102` |
| 7 | Looking at the target | automatic |  | Waiting for a click | A friend or an unimportant object was clicked. Nothing happens. |  |  | `cut_DispatchTacticalOrder.c:106` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `click` | Left click | The player clicks on the battle map. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target` | input | int | 1 | 0 = ground, 1 = a person, 2 = exit point (sp_ESCAPE), 3 = conquest point (sp_CONQUER), 4 = goods (WARE), 5 = something without function | What lies under the mouse pointer. |
| `enemy` | input | bool | 1 |  | The clicked person belongs to another party. |
| `shift` | input | bool | 0 |  | Right shift key held. The player then also attacks his own people. |
| `possible` | input | bool | 1 |  | The order can be carried out: the target is valid, or the clicked ground lies on the walkable map. |
| `order` | output | int | 0 | 0 = none, 1 = walk there, 2 = attack, 3 = escape, 4 = conquer, 6 = carry off goods | Order code sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_DispatchTacticalOrder` | C source | RELOC | GOLDTL `0x004d15c0` | [`cut_DispatchTacticalOrder.c`](../../../../src/Develop/DieGildeAddOn/game/cut_DispatchTacticalOrder.c) |

## Notes

- cut_UpdateCombatSelectionBox calls this once for every selected fighter of the player. When it returns 1 the fighter acknowledges with the voice sample K_C2C_BEFEHL_ERHALTEN and is deselected (+0x188 = 0).
- Escape, conquest and goods clicks return 1 without checking the sender's result: gm_IssueEscapeOrder, cut_AssignConquerTarget and he_QueueTradeWareCommand can still send nothing (no map cell; he_QueueTradeWareCommand also refuses while fighter field +0x1ac is set), and the fighter is deselected all the same. Only the attack order checks its result (-1 keeps the fighter selected).

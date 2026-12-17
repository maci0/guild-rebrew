# Battle screen loop

Generated from [`data/cutscenes/cut-combat-tactical-loop.json`](../../data/cutscenes/cut-combat-tactical-loop.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

Runs the real-time part of a fight on the battle map. Every frame it updates the battle picture, lets computer-led parties give new orders about every 420 timer ticks, and on the hosting machine moves the fighters and looks for a winner. In single player games the space bar stops the fight.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-tactical-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Battle screen loop](../../svg/cutscenes/cut-combat-tactical-loop.svg)

```mermaid
stateDiagram-v2
    state "Fight in progress" as s0
    state "Fight paused" as s1
    state "Computer parties decide" as s2
    state "Looking for a winner" as s3
    state "Battle over" as s4
    [*] --> s0
    s0 --> s1: space [single]
    s1 --> s0: space [single]
    s1 --> s4: frame [gave_up || resolved]
    s1 --> s1: frame
    s0 --> s4: frame [gave_up || resolved]
    s0 --> s2: frame [orders_due]
    s0 --> s3: frame
    s2 --> s3
    s3 --> s4: [is_host && gave_up]
    s3 --> s0: [is_host]
    s3 --> s0
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Fight in progress | `0` | initial | Fighters move, attack and loot, and the player gives orders. |  |
| Fight paused | `1` | normal | All fighters stand still and a pause message is shown. No orders are carried out. | [Battle pause switch](cut-combat-pause.md) |
| Computer parties decide |  | normal | Each party without a human leader hands out new tasks to its men. | [Task mix of a computer-led party](cut-combat-team-mode-assignment.md) |
| Looking for a winner |  | choice | The host checks whether a side is beaten and moves every fighter one step. | [Deciding a battle](cut-combat-winner.md) |
| Battle over |  | final | The battle display closes and the ending of the scene follows. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Fight in progress | space | `single` | Fight paused | The player stops the fight to think. Network games cannot be paused. |  | `ch_SetAnimationPaused` | `cut_RunTacticalCombat.c:91` |
| 1 | Fight paused | space | `single` | Fight in progress | The fight goes on. |  | `ch_SetAnimationPaused` | `cut_RunTacticalCombat.c:92` |
| 2 | Fight paused | frame | `gave_up \|\| resolved` | Battle over | The fight was settled while it was paused. |  | `d2_ShowStatusBanner` `d2_DestroyCombatHud` | `cut_RunTacticalCombat.c:107` |
| 3 | Fight paused | frame |  | Fight paused | The pause message stays on screen. |  | `d2_ShowStatusBanner` | `cut_RunTacticalCombat.c:102` |
| 4 | Fight in progress | frame | `gave_up \|\| resolved` | Battle over | One side has lost, so the battle screen closes. |  | `d2_DestroyCombatHud` | `cut_RunTacticalCombat.c:107` |
| 5 | Fight in progress | frame | `orders_due` | Computer parties decide | The computer-led parties reconsider their tactics. |  | `d2_UpdateCombatFrame` `gm_LookupEntityRecordById` `cut_AssignCombatTeamOrders` | `cut_RunTacticalCombat.c:111` |
| 6 | Fight in progress | frame |  | Looking for a winner | A normal moment of the fight passes. |  | `d2_UpdateCombatFrame` | `cut_RunTacticalCombat.c:123` |
| 7 | Computer parties decide | automatic |  | Looking for a winner | The new orders are given and the fight goes on. | `orders_due = 0` |  | `cut_RunTacticalCombat.c:121` |
| 8 | Looking for a winner | automatic | `is_host && gave_up` | Battle over | The host just found a winner. |  | `cut_ResolveCombatWinner` | `cut_RunTacticalCombat.c:131` |
| 9 | Looking for a winner | automatic | `is_host` | Fight in progress | Nobody is beaten yet. The host moves all fighters. |  | `cut_ResolveCombatWinner` `gm_UpdateTaskProgress` | `cut_RunTacticalCombat.c:127` |
| 10 | Looking for a winner | automatic |  | Fight in progress | Other machines only show what the host reports. |  |  | `cut_RunTacticalCombat.c:123` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Next frame | One picture of the battle is drawn. |
| `space` | Space bar | The player presses the space bar. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `single` | input | bool | 1 |  | Single player game. Only there may the fight be paused. |
| `is_host` | input | bool | 1 |  | This machine hosts the fight and computes movement, hits and the winner. |
| `orders_due` | input | bool | 0 |  | More than 420 (0x1a4) timer ticks have passed since the computer-led parties last gave orders. The first orders come after about 70 ticks. |
| `gave_up` | input | bool | 0 |  | cut_CombatCancelledEntity is set: one side has lost or surrendered, or the clock ran out. |
| `resolved` | input | bool | 0 |  | cut_CombatResolved is set: the fight was settled elsewhere, for example by an agreement in the opening dialog. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunTacticalCombat` | C source | RELOC | GOLDTL `0x004d9f20` | [`cut_RunTacticalCombat.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunTacticalCombat.c) |
| `cut_SkipCombatCutscene` | C source | RELOC | GOLDTL `0x004da170` | [`cut_SkipCombatCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_SkipCombatCutscene.c) |

## Sub-machines

- [Battle pause switch](cut-combat-pause.md): The space bar freezes and releases all fighters on the battle map.
- [Deciding a battle](cut-combat-winner.md): Finds the side that has lost a battle. A side loses when none of its fighters can stand, and the attacked side also loses when the aggressor holds every conquest point. The loser then gives up on all machines.
- [Hidden fighter](cut-combat-cloak-visibility.md): A fighter who wears item 0x172 is hidden. His own side sees him half transparent. Enemies see him only when one of their people comes near, and then the more clearly the nearer that person is.
- [Lingering damage of a fighter](cut-combat-poison-countdown.md): A fighter hit by weapon 0x16e keeps losing health for a few intervals. The hosting machine counts them down every 350 ticks. That the weapon is poison is inferred from this effect.
- [Mouse pointer on the battle map](cut-combat-hover-cursor.md): The mouse pointer shows what a click would do with the selected fighters. It is worked out anew every frame.
- [One attack of a fighter](cut-combat-attack.md): Shows one blow, shot or throw on every machine after the host has rolled the result. The weapon decides about the animation and whether the fighter needs a new order afterwards.
- [Order by mouse click](cut-combat-order-click.md): Gives an order to one selected fighter after a left click on the battle map. What was clicked decides about the order.
- [Selecting fighters with the mouse](cut-combat-selection-box.md): Lets the player pull a frame around his fighters, gives an order with a left click and drops the selection with a right click. Selected fighters are tinted.
- [Task mix of a computer-led party](cut-combat-team-mode-assignment.md): Hands out battle tasks to the men of a computer-led party. It draws as many tasks as there are men, using the weights of the party, and gives each task to the man who suits it best. Afterwards every man gets the matching order.

## Notes

- The movement and attack steps of a single fighter are described in combat-unit-task, the frame update in ui-d2-combat-turn-frame.
- Before the loop the function rolls gm_RandomMod(100) to start ambient track Kampfathmo_1 (roll < 50) or Kampfathmo_2, refreshes the context characters, builds the combat HUD and clears the pause flag (cut_RunTacticalCombat.c:75-86). A set cut_CombatResolved ends the loop at the top of a frame before the pause key and the picture are handled (line 88).
- Type 3 registers cut_SkipCombatCutscene as the human handler and no AI handler (he_consolidated.c, cut_InitCutsceneRegistry), so this loop runs only inside a human participant's turn of the second turn round; with cut_DuelTurnCounter 0 the handler calls cut_ResolveSimpleCombat instead (cut_SkipCombatCutscene.c:10).

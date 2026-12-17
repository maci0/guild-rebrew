# Combat turn frame update

Generated from [`data/ui/ui-d2-combat-turn-frame.json`](../../data/ui/ui-d2-combat-turn-frame.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Runs once per frame while the player controls a combat turn. It shows the turn timer, updates unit HUD, hover, selection box, effects, bombs and pot grenades, and ends the turn screen when the clock runs out or the fight is called off.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-combat-turn-frame)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Combat turn frame update](../../svg/ui/ui-d2-combat-turn-frame.svg)

```mermaid
stateDiagram-v2
    state "Turn running" as s0
    state "Turn screen closing" as s1
    [*] --> s0
    s0 --> s1: frame [clock_expired || cancelled]
    s0 --> s0: frame
    s0 --> s0: special-click
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Turn running |  | initial | The timer gauge shows cut_ClockDeadline minus cut_CurrentTick plus 1 out of cut_TurnDurationTicks. The player can select and order units. |  |
| Turn screen closing |  | final | d2_DialogCloseRequested is 1; the combat frame loop ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Turn running | frame | `clock_expired \|\| cancelled` | Turn screen closing | Time is up or a side gave up, so the turn screen is closed. The overlays of this frame are still drawn first. |  | `d2_SetElementValue` `d3_UpdateCameraAtScreenEdges` `d2_UpdateCombatUnitHud` `cut_UpdateCombatHoverTarget` `d2_SelectClickedCombatWorker` `cut_UpdateCombatSelectionBox` `cut_UpdateCombatEffects` `d2_UpdateEntityOverlays` `cut_UpdateActiveBombs` `d3_UpdateMineExplosions` | `d2_UpdateCombatFrame.c:51` |
| 1 | Turn running | frame |  | Turn running | All combat overlays are refreshed for this frame. |  | `d2_SetElementValue` `d3_UpdateCameraAtScreenEdges` `d2_UpdateCombatUnitHud` `cut_UpdateCombatHoverTarget` `d2_SelectClickedCombatWorker` `cut_UpdateCombatSelectionBox` `cut_UpdateCombatEffects` `d2_UpdateEntityOverlays` `cut_UpdateActiveBombs` `d3_UpdateMineExplosions` | `d2_UpdateCombatFrame.c:41` |
| 2 | Turn running | special-click |  | Turn running | The player presses the give up button: his entity slot of the fight is sent to the server with order code 5, surrender. The overlays of this frame are drawn first; a frame that ends the turn sends nothing. |  | `d2_SetElementValue` `d3_UpdateCameraAtScreenEdges` `d2_UpdateCombatUnitHud` `cut_UpdateCombatHoverTarget` `d2_SelectClickedCombatWorker` `cut_UpdateCombatSelectionBox` `cut_UpdateCombatEffects` `d2_UpdateEntityOverlays` `cut_UpdateActiveBombs` `d3_UpdateMineExplosions` `gm_FindOrCreateEntitySlot` `cm_SendUpdateCutsceneEntitySlot` | `d2_UpdateCombatFrame.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateCombatFrame(record) | One frame of the combat screen. |
| `special-click` | click on the special action button | The player presses the button d2_CombatSpecialActionBtnId, the give up button. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `clock_expired` | input | bool | 0 |  | cut_ClockExpired is nonzero. |
| `cancelled` | input | bool | 0 |  | cut_CombatCancelledEntity is nonzero. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateCombatFrame` | C source | RELOC | GOLDTL `0x004d7d70` | [`d2_UpdateCombatFrame.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCombatFrame.c) |

## Notes

- Order codes of a fight: 0 idle, 1 walk, 2 attack, 3 flee, 4 conquer, 5 surrender (the give up button), 6 loot, 7 step back, 8 cheer.

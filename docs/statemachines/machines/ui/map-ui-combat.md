# Fight and cannon screens

Generated from [`data/ui/map-ui-combat.json`](../../data/ui/map-ui-combat.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Fight and cannon screens: the 9 machines of this part of the game and what activates them. A fight or the cannon view is on screen, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-combat)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 10 | 18 |  |

![Fight and cannon screens](../../svg/ui/map-ui-combat.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Combat command popup form" as s1
    state "Combat end cutscene" as s2
    state "Combat slot status banner" as s3
    state "Combat turn frame update" as s4
    state "Combat unit card selection toggle" as s5
    state "Combat unit card weapon icon" as s6
    state "Hit result log box" as s7
    state "Kanone aiming screen" as s8
    state "Kanone fire trigger" as s9
    [*] --> s0
    s0 --> s1: to-ui-d2-combat-command-form
    s1 --> s0: done
    s0 --> s2: to-ui-d2-combat-end-cutscene
    s2 --> s0: done
    s0 --> s3: to-ui-d2-combat-slot-status
    s3 --> s0: done
    s0 --> s4: to-ui-d2-combat-turn-frame
    s4 --> s0: done
    s0 --> s5: to-ui-d2-combat-unit-select-toggle
    s5 --> s0: done
    s0 --> s6: to-ui-d2-combat-unit-weapon-icon
    s6 --> s0: done
    s0 --> s7: to-ui-d2-deal-summary-log
    s7 --> s0: done
    s0 --> s8: to-ui-d2-kanone-ui
    s8 --> s0: done
    s0 --> s9: to-ui-d2-kanone-fire-input
    s9 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Combat command popup form |  | normal | The small command form (Cutscenes combat_cmd) that appears next to a combat unit on screen. At most one exists; its id is kept in d2_CombatCommandFormId. Showing it for a unit replaces the previous one, and clearing the combat status overlays destroys it. | [Combat command popup form](ui-d2-combat-command-form.md) |
| Combat end cutscene |  | normal | Screen shown when a fight is over. It names the winner, lists both parties, and then settles the spoils: loot, the fate of a conquered building (take over, plunder, damage or spare), or the arena payout. | [Combat end cutscene (result pages and spoils)](ui-d2-combat-end-cutscene.md) |
| Combat slot status banner |  | normal | Formats the status banner for one fighter from the state field +4 of its combat entity slot. State 2 also tints the opponent red when it maps onto the super map. | [Combat slot status banner](ui-d2-combat-slot-status.md) |
| Combat turn frame update |  | normal | Runs once per frame while the player controls a combat turn. It shows the turn timer, updates unit HUD, hover, selection box, effects, bombs and pot grenades, and ends the turn screen when the clock runs out or the fight is called off. | [Combat turn frame update](ui-d2-combat-turn-frame.md) |
| Combat unit card selection toggle |  | normal | One bit per combat unit card: whether the unit is part of the selected group. A click on the card icon copies the icon control's toggle value into the unit; every frame the bit drives the icon state and the selected unit count. | [Combat unit card selection toggle](ui-d2-combat-unit-select-toggle.md) |
| Combat unit card weapon icon |  | normal | Lifetime of the weapon icon element on a combat unit card. The refresh compares the icon's resource id with the unit's current weapon and replaces the element when the weapon changed. | [Combat unit card weapon icon](ui-d2-combat-unit-weapon-icon.md) |
| Hit result log box |  | normal | A text box owned by the Kanone (cannon) screen that reports the outcome of a shot. Three result rows wait in d2_KanoneHitTable; a row is pending while its state equals its own index. | [Hit result log box](ui-d2-deal-summary-log.md) |
| Kanone aiming screen |  | normal | Full screen aiming mode of a town cannon. | [Kanone (cannon) aiming screen](ui-d2-kanone-ui.md) |
| Kanone fire trigger |  | normal | Decides once per frame whether the cannon of the Kanone screen fires. A shot needs the view ramp at rest and either a click on the fire control or a pending fire key. After a shot the trigger is locked until the recoil time has passed. | [Kanone (cannon) fire trigger](ui-d2-kanone-fire-input.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-combat-command-form |  | Combat command popup form | A fight or the cannon view is on screen. |  |  |  |
| 1 | Combat command popup form | done |  | View shown | Combat command popup form has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-combat-end-cutscene |  | Combat end cutscene | A fight or the cannon view is on screen. |  |  |  |
| 3 | Combat end cutscene | done |  | View shown | Combat end cutscene has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-combat-slot-status |  | Combat slot status banner | A fight or the cannon view is on screen. |  |  |  |
| 5 | Combat slot status banner | done |  | View shown | Combat slot status banner has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-combat-turn-frame |  | Combat turn frame update | A fight or the cannon view is on screen. |  |  |  |
| 7 | Combat turn frame update | done |  | View shown | Combat turn frame update has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-combat-unit-select-toggle |  | Combat unit card selection toggle | A fight or the cannon view is on screen. |  |  |  |
| 9 | Combat unit card selection toggle | done |  | View shown | Combat unit card selection toggle has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-combat-unit-weapon-icon |  | Combat unit card weapon icon | A fight or the cannon view is on screen. |  |  |  |
| 11 | Combat unit card weapon icon | done |  | View shown | Combat unit card weapon icon has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-d2-deal-summary-log |  | Hit result log box | A fight or the cannon view is on screen. |  |  |  |
| 13 | Hit result log box | done |  | View shown | Hit result log box has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-d2-kanone-ui |  | Kanone aiming screen | A fight or the cannon view is on screen. |  |  |  |
| 15 | Kanone aiming screen | done |  | View shown | Kanone aiming screen has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-ui-d2-kanone-fire-input |  | Kanone fire trigger | A fight or the cannon view is on screen. |  |  |  |
| 17 | Kanone fire trigger | done |  | View shown | Kanone fire trigger has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-combat-command-form` | Combat command popup form | A fight or the cannon view is on screen: Combat command popup form. |
| `to-ui-d2-combat-end-cutscene` | Combat end cutscene | A fight or the cannon view is on screen: Combat end cutscene (result pages and spoils). |
| `to-ui-d2-combat-slot-status` | Combat slot status banner | A fight or the cannon view is on screen: Combat slot status banner. |
| `to-ui-d2-combat-turn-frame` | Combat turn frame update | A fight or the cannon view is on screen: Combat turn frame update. |
| `to-ui-d2-combat-unit-select-toggle` | Combat unit card selection toggle | A fight or the cannon view is on screen: Combat unit card selection toggle. |
| `to-ui-d2-combat-unit-weapon-icon` | Combat unit card weapon icon | A fight or the cannon view is on screen: Combat unit card weapon icon. |
| `to-ui-d2-deal-summary-log` | Hit result log box | A fight or the cannon view is on screen: Hit result log box. |
| `to-ui-d2-kanone-ui` | Kanone aiming screen | A fight or the cannon view is on screen: Kanone (cannon) aiming screen. |
| `to-ui-d2-kanone-fire-input` | Kanone fire trigger | A fight or the cannon view is on screen: Kanone (cannon) fire trigger. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowCombatCommandForm` | C source | RELOC | GOLDTL `0x004cffe0` | [`d2_ShowCombatCommandForm.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatCommandForm.c) |
| `d2_ShowCombatEndCutscene` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d6170` | [`d2_ShowCombatEndCutscene.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatEndCutscene.c) |
| `d2_ShowCombatSlotStatus` | C source | RELOC | GOLDTL `0x004cfe60` | [`d2_ShowCombatSlotStatus.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatSlotStatus.c) |
| `d2_UpdateCombatFrame` | C source | RELOC | GOLDTL `0x004d7d70` | [`d2_UpdateCombatFrame.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCombatFrame.c) |
| `d2_UpdateCombatUnitHud` | C source | RELOC | GOLDTL `0x004d0a20` | [`d2_UpdateCombatUnitHud.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCombatUnitHud.c) |
| `d2_UpdateDealSummaryLog` | C source | RELOC | GOLDTL `0x00588000` | [`d2_UpdateDealSummaryLog.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateDealSummaryLog.c) |
| `d2_RunKanoneUI` | C source | RELOC | GOLDTL `0x00586c10` | [`d2_RunKanoneUI.c`](../../../../src/Develop/Units/d2.v1/d2_RunKanoneUI.c) |
| `d2_CheckKanoneFireInput` | C source | RELOC | GOLDTL `0x00587f90` | [`d2_CheckKanoneFireInput.c`](../../../../src/Develop/Units/d2.v1/d2_CheckKanoneFireInput.c) |

## Sub-machines

- [Combat command popup form](ui-d2-combat-command-form.md): The small command form (Cutscenes combat_cmd) that appears next to a combat unit on screen. At most one exists; its id is kept in d2_CombatCommandFormId. Showing it for a unit replaces the previous one, and clearing the combat status overlays destroys it.
- [Combat end cutscene (result pages and spoils)](ui-d2-combat-end-cutscene.md): Screen shown when a fight is over. It names the winner, lists both parties, and then settles the spoils: loot, the fate of a conquered building (take over, plunder, damage or spare), or the arena payout. A human winner chooses in a message box, a computer family rolls a die.
- [Combat slot status banner](ui-d2-combat-slot-status.md): Formats the status banner for one fighter from the state field +4 of its combat entity slot. State 2 also tints the opponent red when it maps onto the super map.
- [Combat turn frame update](ui-d2-combat-turn-frame.md): Runs once per frame while the player controls a combat turn. It shows the turn timer, updates unit HUD, hover, selection box, effects, bombs and pot grenades, and ends the turn screen when the clock runs out or the fight is called off.
- [Combat unit card selection toggle](ui-d2-combat-unit-select-toggle.md): One bit per combat unit card: whether the unit is part of the selected group. A click on the card icon copies the icon control's toggle value into the unit; every frame the bit drives the icon state and the selected unit count.
- [Combat unit card weapon icon](ui-d2-combat-unit-weapon-icon.md): Lifetime of the weapon icon element on a combat unit card. The refresh compares the icon's resource id with the unit's current weapon and replaces the element when the weapon changed.
- [Hit result log box](ui-d2-deal-summary-log.md): A text box owned by the Kanone (cannon) screen that reports the outcome of a shot. Three result rows wait in d2_KanoneHitTable; a row is pending while its state equals its own index. The box is refreshed every 0x15e ticks, prints the first pending row and marks it done.
- [Kanone (cannon) aiming screen](ui-d2-kanone-ui.md): Full screen aiming mode of a town cannon. The screen fades out, the view switches to a letterboxed cannon camera with its own controls, the player aims, picks a single, double or triple barrel and fires, and on leaving the normal view is restored behind a second fade.
- [Kanone (cannon) fire trigger](ui-d2-kanone-fire-input.md): Decides once per frame whether the cannon of the Kanone screen fires. A shot needs the view ramp at rest and either a click on the fire control or a pending fire key. After a shot the trigger is locked until the recoil time has passed.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

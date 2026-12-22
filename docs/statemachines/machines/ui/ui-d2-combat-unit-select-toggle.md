# Combat unit card selection toggle

Generated from [`data/ui/ui-d2-combat-unit-select-toggle.json`](../../data/ui/ui-d2-combat-unit-select-toggle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

One bit per combat unit card: whether the unit is part of the selected group. A click on the card icon copies the icon control's toggle value into the unit; every frame the bit drives the icon state and the selected unit count.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-combat-unit-select-toggle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 6 | `*(char*) (g_9b4840[i].unit + 0x188)` |

Reviewed: a second reader compared every transition with the code.

![Combat unit card selection toggle](../../svg/ui/ui-d2-combat-unit-select-toggle.svg)

```mermaid
stateDiagram-v2
    state "0 Not selected" as s0
    state "1 Selected" as s1
    [*] --> s0
    s0 --> s1: click [ctl_checked]
    s1 --> s0: click [!ctl_checked]
    s1 --> s1: frame [hidden]
    s1 --> s1: frame
    s0 --> s0: frame [hidden]
    s0 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not selected | `0` | initial | The unit is not part of the selected group. Its icon value is 0. |  |
| 1 Selected | `1` | normal | The unit's portrait id (unit+0x18c) is added to the display counters and the unit counts as selected. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not selected | click | `ctl_checked` | 1 Selected | The click left the icon control toggled on, so byte +0x188 of the unit is set to 1. |  |  | `d2_UpdateCombatUnitHud.c:354` |
| 1 | 1 Selected | click | `!ctl_checked` | 0 Not selected | The click left the icon control toggled off, so byte +0x188 is cleared. |  |  | `d2_UpdateCombatUnitHud.c:357` |
| 2 | 1 Selected | frame | `hidden` | 1 Selected | Hidden card of a selected unit: both card elements are hidden and the unit is not counted. | `counted = 0` | `d2_SetSlotVisibility` | `d2_UpdateCombatUnitHud.c:368` |
| 3 | 1 Selected | frame |  | 1 Selected | The unit stays in the selected group and its card is shown as marked. Its portrait is added to the display counters, the icon value is set to 1 and the unit is counted. | `counted = 1`<br>`icon_value = 1` | `d2_AddDisplayCounter` `d2_SetElementValue` | `d2_UpdateCombatUnitHud.c:373` |
| 4 | 0 Not selected | frame | `hidden` | 0 Not selected | Hidden card: both card elements are hidden and nothing else is drawn. | `counted = 0` | `d2_SetSlotVisibility` | `d2_UpdateCombatUnitHud.c:368` |
| 5 | 0 Not selected | frame |  | 0 Not selected | The unit stays out of the selected group and its card is shown unmarked. The icon value is 0 and the unit is not counted. | `counted = 0`<br>`icon_value = 0` | `d2_SetElementValue` | `d2_UpdateCombatUnitHud.c:378` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `click` | Click on the card icon | d2_DialogButtonAction != -1, the card window exists and d2_CurrentElementId is the card icon. |
| `frame` | d2_UpdateCombatUnitHud() | One HUD refresh. The counter is reset to 0 first and rebuilt from all six cards. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ctl_checked` | input | bool | 0 |  | Field +0x38 of the card's icon control after the click (the control's own toggle value). |
| `hidden` | input | bool | 0 |  | Chain unit+0x184, +0x34, +0x218 equals 1. The card window and frame are hidden and the unit is skipped. |
| `counted` | output | bool | 0 |  | This card added 1 to cut_CombatSelectedUnitCount this frame. |
| `icon_value` | output | bool | 0 |  | Value written to the icon element with d2_SetElementValue. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateCombatUnitHud` | C source | RELOC | GOLDTL `0x004d0a20` | [`d2_UpdateCombatUnitHud.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCombatUnitHud.c) |

## Notes

- Six cards in g_9b4840 (GOLDTL name, d2_CombatUnitCards in the GOLD body), 0x20 bytes each. Line numbers refer to the GOLDTL and GOLDDETL body in the second half of the file.
- GOLD keeps the same logic with other control offsets (selection at +0x28) and window stride 0x3c4. The GOLD twin is NEAR_MATCHING, the GOLDTL and GOLDDETL bodies are RELOC.
- The cards are built by d2_InitCombatUnitCards and closed by d2_ClearCombatHudSlots. Those functions were not modelled here.
- Byte +0x188 has other writers in a fight: d2_SelectClickedCombatWorker sets it for a unit clicked in the scene (d2_SelectClickedCombatWorker.c:52) and cut_UpdateCombatSelectionBox clears and sets it for the drag box (cut_UpdateCombatSelectionBox.c:74). The card follows those changes on the next frame; the model shows only the card's own click.

# Training row item button

Generated from [`data/ui/ui-d2-training-row-item-button.json`](../../data/ui/ui-d2-training-row-item-button.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md) / [Training dialog unit row](ui-d2-training-row.md)

Lifetime of one of the six item amount buttons of a training row. A button appears for each Objekt (item) type in the unit's inventory and is destroyed when the unit no longer holds that type.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-training-row-item-button)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 3 | `d2_TrainingRows[i].item[j].objekt_id` |

Reviewed: a second reader compared every transition with the code.

![Training row item button](../../svg/ui/ui-d2-training-row-item-button.svg)

```mermaid
stateDiagram-v2
    state "0 No button" as s0
    state "Button for an item type" as s1
    [*] --> s0
    s0 --> s1: refresh [held]
    s1 --> s0: refresh [!held]
    s1 --> s1: refresh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No button | `0` | initial | No item type is shown at this place of the unit's row. objekt_id is 0 and button is -1. |  |
| Button for an item type |  | normal | The unit holds an item of this type and the player can set an amount of it. The field element sits at (j * 0x36 + 0x50, i * 0x78 + 0x28) with resource type + 0xdf and style 10. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 No button | refresh | `held` | Button for an item type | A held item type without a button takes the first free slot of the row. | `value = chosen`<br>`built = value != 0` | `d2_SetForm` `d2_AddWindowField` `d2_SetElementValue` `d2_GetControlValue` `d2_AddDisplayCounter` | `d2_UpdateTrainingRows:83` |
| 1 | Button for an item type | refresh | `!held` | 0 No button | The unit no longer holds the type: destroy the button and clear the slot. | `value = 0`<br>`built = 0` | `gm_QueryEntities` `d2_DestroyElement` | `d2_UpdateTrainingRows:52` |
| 2 | Button for an item type | refresh |  | Button for an item type | The unit still holds this item, so its button follows the amount. The range is set to 0..quantity and a nonzero value is reported. | `value = chosen`<br>`built = value != 0` | `d2_GetControlValue` `d2_SetElementValue` `d2_AddDisplayCounter` | `d2_UpdateTrainingRows:88` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateTrainingRows(dialog, form) | One refresh of the owning row. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `held` | input | bool | 0 |  | The unit's container (entity+0x178) holds this type. For a free button: a held type without a button whose prototype kind is not 9. |
| `quantity` | input | int | 0 | 0..99 | Amount of the held item. |
| `chosen` | input | int | 0 | 0..99 | Value the player set on the button. |
| `value` | internal | int | 0 | 0..99 | Button value after the range update. |
| `built` | output | bool | 0 |  | This button made d2_UpdateTrainingRows return 1 and added (objekt_id + 0xdf, value) to the display counters. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateTrainingRows` | C source | RELOC | GOLDTL `0x005c6a10` | [`d2_UpdateTrainingRows.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTrainingRows.c) |

## Notes

- The range update is d2_SetElementValue(button, 0, quantity, current value). The button is a d2_AddWindowField field (kind 0x41) with flags 10; d2_SetElementValue (GOLDTL 0x00472380, RELOC) takes the numeric branch (flag 2), stores min 0 at +0x1c, max quantity at +0x18 and the old value at +0x12c, and does not clamp: only flag 0x80 fields get the step and minimum adjustment. So the value stays as chosen even when quantity has dropped below it.
- When a held type has no button and all six are taken, d2_UpdateTrainingRows:81 jumps to the value update with j == 6, which reads the button field one entry past the row's item array. This is what the RELOC body does.
- Item types whose Objekt prototype kind byte is 9 never get a button (d2_UpdateTrainingRows:69).

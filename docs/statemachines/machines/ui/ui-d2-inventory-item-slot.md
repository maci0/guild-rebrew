# Inventory panel item slot

Generated from [`data/ui/ui-d2-inventory-item-slot.json`](../../data/ui/ui-d2-inventory-item-slot.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

One of six item buttons of the inventory panel. A slot binds to an item instance carried by the shown person, shows its count, greys out while a special item is in use, and is removed when the item is gone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-inventory-item-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 8 | `d2_InventoryItemButtons[i]` |

Reviewed: a second reader compared every transition with the code.

![Inventory panel item slot](../../svg/ui/ui-d2-inventory-item-slot.svg)

```mermaid
stateDiagram-v2
    state "Slot free" as s0
    state "Item shown, usable" as s1
    state "Item shown, in use" as s2
    [*] --> s0
    s0 --> s2: update [new_item && is_special && in_use]
    s0 --> s1: update [new_item]
    s1 --> s0: update [!item_exists]
    s2 --> s0: update [!item_exists]
    s1 --> s2: update [is_special && in_use]
    s2 --> s1: update [!in_use]
    s1 --> s1: update
    s2 --> s2: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot free |  | initial | The slot holds no item pointer and no button (handle -1). |  |
| Item shown, usable |  | normal | The button shows the item picture with a tooltip of name and count. |  |
| Item shown, in use |  | normal | The button is disabled and its fill shows how much of the special item's duration is left. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot free | update | `new_item && is_special && in_use` | Item shown, in use | A new special item that is already in use gets a disabled button with a progress fill. |  | `d2_AddWindowField` `d2_SetElementEnabled` | `0x005c6164` |
| 1 | Slot free | update | `new_item` | Item shown, usable | A new item gets a button at column slot % 3, row slot / 3 of the panel. |  | `d2_AddWindowField` | `0x005c60ae` |
| 2 | Item shown, usable | update | `!item_exists` | Slot free | The item left the container. The button is destroyed. |  | `d2_DestroyElement` | `0x005c5ec9` |
| 3 | Item shown, in use | update | `!item_exists` | Slot free | The item left the container. The button is destroyed. |  | `d2_DestroyElement` | `0x005c5ec9` |
| 4 | Item shown, usable | update | `is_special && in_use` | Item shown, in use | The special item was activated, so its button is disabled. |  | `d2_SetElementEnabled` | `0x005c5f5a` |
| 5 | Item shown, in use | update | `!in_use` | Item shown, usable | The effect ended. The button is enabled again and its fill cleared. |  | `d2_SetElementEnabled` | `0x005c5f91` |
| 6 | Item shown, usable | update |  | Item shown, usable | Count and tooltip are refreshed. A picked amount is passed to the display counter of the item's picture. | `result = clicked_amount != 0` | `d2_SetElementValue` `d2_SetDisplayCounter` | `0x005c5fdc` |
| 7 | Item shown, in use | update |  | Item shown, in use | Count and tooltip are refreshed as for a ready button, the button stays disabled and the fill is updated to 1 minus elapsed over total duration. A picked amount still goes to the display counter of the item's picture. | `result = clicked_amount != 0` | `d2_SetElementValue` `d2_SetElementEnabled` `d2_SetDisplayCounter` | `0x005c5f5a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateActiveItemSlots() | Per frame update while the inventory panel is open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `item_exists` | input | bool | 1 |  | The bound item is still found in the person's container. |
| `new_item` | input | bool | 0 |  | The container holds an item of a kind other than 9 that no slot shows yet. |
| `is_special` | input | bool | 0 |  | gm_LookupSpecialObject knows the item type. |
| `in_use` | input | bool | 0 |  | The item's field +0x21 is nonzero: its effect is running. |
| `clicked_amount` | input | int | 0 |  | The button's control value: nonzero when the player picked an amount this frame. |
| `result` | output | bool | 0 |  | Return value: 1 when any slot reported a picked amount. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateActiveItemSlots` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005c5e70` | [`d2_UpdateActiveItemSlots.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c) |

## Notes

- GOLDTL 0x005c5e70 and GOLDDETL 0x005a80f0 are SIZE_MISMATCH. The call sequence, the slot table bounds (0x776c64 to 0x776c94), the kind 9 exclusion and the six slot limit were read from the native body and agree with the C.
- Item prototype kind 9 is excluded from the buttons; its meaning is not named.
- The tooltip strings are "%s~ %li %s" on refresh and "%s~ %li St" on creation.

# Combat unit card weapon icon

Generated from [`data/ui/ui-d2-combat-unit-weapon-icon.json`](../../data/ui/ui-d2-combat-unit-weapon-icon.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Lifetime of the weapon icon element on a combat unit card. The refresh compares the icon's resource id with the unit's current weapon and replaces the element when the weapon changed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-combat-unit-weapon-icon)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 3 | `g_9b4840[i].name` |

Reviewed: a second reader compared every transition with the code.

![Combat unit card weapon icon](../../svg/ui/ui-d2-combat-unit-weapon-icon.svg)

```mermaid
stateDiagram-v2
    state "-1 No icon" as s0
    state "Icon element exists" as s1
    [*] --> s0
    s0 --> s1: frame [active && weapon != 0]
    s1 --> s1: frame [active && weapon != 0 && weapon != shown_weapon]
    s1 --> s1: frame [active && weapon != 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No icon | `-1` | initial | g_9b4840[i].name is -1: no weapon icon element is on the card. |  |
| Icon element exists |  | normal | Element at (0x54, 0xf) with resource weapon + 0xdf and scale -2. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No icon | frame | `active && weapon != 0` | Icon element exists | First weapon record seen: add the icon element for weapon + 0xdf. | `shown_weapon = weapon`<br>`ammo_text = (ammo_class == 1 \|\| ammo_class == 2) && has_item` | `d2_AddElementToWindow` `d2_SetElementScale` | `d2_UpdateCombatUnitHud.c:398` |
| 1 | Icon element exists | frame | `active && weapon != 0 && weapon != shown_weapon` | Icon element exists | Weapon changed: destroy the old element and add a new one. | `shown_weapon = weapon`<br>`ammo_text = (ammo_class == 1 \|\| ammo_class == 2) && has_item` | `d2_DestroyElement` `d2_AddElementToWindow` `d2_SetElementScale` | `d2_UpdateCombatUnitHud.c:390` |
| 2 | Icon element exists | frame | `active && weapon != 0` | Icon element exists | The icon already shows this weapon. Only the count label is refreshed. | `ammo_text = (ammo_class == 1 \|\| ammo_class == 2) && has_item` |  | `d2_UpdateCombatUnitHud.c:394` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateCombatUnitHud() | One HUD refresh for this card. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `active` | input | bool | 1 |  | The card window exists and the card is not hidden. |
| `weapon` | input | int | 0 | 0..8 | First field of the record from gm_GetUnitWeaponSpec, 0 when the unit has no weapon record. |
| `ammo_class` | input | int | 0 | 0..3 | Field r[0x16] of the weapon record. Values 1 and 2 show a count from the unit's active item. |
| `has_item` | input | bool | 0 |  | gm_FindEntityActiveItem returned an item. |
| `shown_weapon` | internal | int | 0 |  | Weapon whose icon (resource weapon + 0xdf) is on the card. |
| `ammo_text` | output | bool | 0 |  | The card's count label shows item+0x20 instead of an empty string. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateCombatUnitHud` | C source | RELOC | GOLDTL `0x004d0a20` | [`d2_UpdateCombatUnitHud.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCombatUnitHud.c) |

## Notes

- This function never removes the icon when the unit loses its weapon record. With weapon == 0 the icon and the count label keep their last content.
- The count label (field label of the card) is only written when it exists (not -1).
- d2_InitCombatUnitCards sets name to -1 and may create the first icon while building the card. That path was not modelled here.

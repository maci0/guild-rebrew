# Combat command popup form

Generated from [`data/ui/ui-d2-combat-command-form.json`](../../data/ui/ui-d2-combat-command-form.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

The small command form (Cutscenes combat_cmd) that appears next to a combat unit on screen. At most one exists; its id is kept in d2_CombatCommandFormId. Showing it for a unit replaces the previous one, and clearing the combat status overlays destroys it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-combat-command-form)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 6 | `d2_CombatCommandFormId` |

Reviewed: a second reader compared every transition with the code.

![Combat command popup form](../../svg/ui/ui-d2-combat-command-form.svg)

```mermaid
stateDiagram-v2
    state "No form" as s0
    state "Form shown" as s1
    [*] --> s0
    s0 --> s1: show [on_screen]
    s0 --> s0: show [!on_screen]
    s1 --> s1: show [on_screen]
    s1 --> s0: show [!on_screen]
    s1 --> s0: destroy
    s0 --> s0: destroy
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No form | `-1` | initial | No command popup is shown. |  |
| Form shown |  | normal | The command popup is drawn 0x30 pixels right of and 0x1e pixels above the top left of the unit's screen rectangle. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No form | show | `on_screen` | Form shown | The unit is visible, so the popup is loaded next to it. | `form_id = 1` | `d3_GetObjectScreenRect` `d2_LoadForm` | `d2_ShowCombatCommandForm.c:18` |
| 1 | No form | show | `!on_screen` | No form | The unit has no screen rectangle, so no popup appears. |  |  | `d2_ShowCombatCommandForm.c:18` |
| 2 | Form shown | show | `on_screen` | Form shown | The old popup is destroyed and a new one is loaded next to the unit, so it follows the newly chosen unit. | `form_id = 1` | `d2_DestroyForm` `d3_GetObjectScreenRect` `d2_LoadForm` | `d2_ShowCombatCommandForm.c:13` |
| 3 | Form shown | show | `!on_screen` | No form | The old popup is destroyed and, because the unit is not on screen, none replaces it. | `form_id = -1` | `d2_DestroyForm` | `d2_ShowCombatCommandForm.c:13` |
| 4 | Form shown | destroy |  | No form | The popup is destroyed and the id reset. | `form_id = -1` | `d2_DestroyForm` | `d2_DestroyHudForm.c:25` |
| 5 | No form | destroy |  | No form | Nothing to destroy. |  |  | `d2_DestroyHudForm.c:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_ShowCombatCommandForm(unused, unit) | The command popup is requested for a combat unit. |
| `destroy` | d2_DestroyHudForm() | The popup is removed, for example when cut_ClearStatusOverlaySlots clears the combat overlays after a worker was clicked. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `on_screen` | input | bool | 1 |  | 1 when d3_GetObjectScreenRect finds a screen rectangle for the unit's 3D object, 0 when the unit is not visible. |
| `form_id` | output | int | -1 |  | d2_CombatCommandFormId: id of the loaded form, -1 when none exists. The model uses 1 for any loaded form. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowCombatCommandForm` | C source | RELOC | GOLDTL `0x004cffe0` | [`d2_ShowCombatCommandForm.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatCommandForm.c) |
| `d2_DestroyHudForm` | C source | RELOC | GOLDTL `0x004d0050` | [`d2_DestroyHudForm.c`](../../../../src/Develop/Units/d2.v1/d2_DestroyHudForm.c) |

## Notes

- d2_ShowCombatCommandForm (0x004cffe0) has no call, jump or data reference in GoldTL; only the closing function d2_DestroyHudForm (0x004d0050) is used, by a tail jump from cut_ClearStatusOverlaySlots (0x004d1960). The form is therefore probably never shown (the maintainer's inference; a computed pointer is not ruled out). The unit's 3D object is read through unit+0x184 and then +0x34.
- GOLD d2_DestroyHudForm frees the slot held at 0x60cb40 with d2_DestroyForm; only GOLDTL has a row for d2_ShowCombatCommandForm (0x004cffe0).

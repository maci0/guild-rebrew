# Kanone dialog control gates

Generated from [`data/ui/ui-d2-kanone-dialog-controls.json`](../../data/ui/ui-d2-kanone-dialog-controls.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md) / [Kanone (cannon) aiming screen](ui-d2-kanone-ui.md)

Enable and check flags of the Kanone (cannon) dialog controls, recomputed on every refresh: the three barrel radio buttons (single, double, triple barrel), the fire button and the second action button.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kanone-dialog-controls)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Kanone dialog control gates](../../svg/ui/ui-d2-kanone-dialog-controls.svg)

```mermaid
stateDiagram-v2
    state "Fire button disabled" as s0
    state "Fire button enabled" as s1
    [*] --> s0
    s0 --> s1: refresh [ramp_zero && can_fire && stock_ok && !busy]
    s0 --> s0: refresh
    s1 --> s0: refresh [!(ramp_zero && can_fire && stock_ok && !busy)]
    s1 --> s1: refresh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Fire button disabled | `0` | initial | Element f_b8 is disabled: the shot is not allowed right now. |  |
| Fire button enabled | `1` | normal | Element f_b8 is enabled: ramp at rest, shot allowed and affordable, cannon not busy. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Fire button disabled | refresh | `ramp_zero && can_fire && stock_ok && !busy` | Fire button enabled | All four fire conditions hold: enable the fire button. | `ammo1_enabled = limit >= 1`<br>`ammo2_enabled = limit >= 2`<br>`abort_enabled = !busy`<br>`checked = ammo` | `d2_SetElementEnabled` | `d2_UpdateKanoneDialog.c:216` |
| 1 | Fire button disabled | refresh |  | Fire button disabled | A fire condition fails: the button stays disabled. Radio and abort flags are refreshed. | `ammo1_enabled = limit >= 1`<br>`ammo2_enabled = limit >= 2`<br>`abort_enabled = !busy`<br>`checked = ammo` | `d2_SetElementEnabled` | `d2_UpdateKanoneDialog.c:218` |
| 2 | Fire button enabled | refresh | `!(ramp_zero && can_fire && stock_ok && !busy)` | Fire button disabled | A fire condition no longer holds: disable the fire button. | `ammo1_enabled = limit >= 1`<br>`ammo2_enabled = limit >= 2`<br>`abort_enabled = !busy`<br>`checked = ammo` | `d2_SetElementEnabled` | `d2_UpdateKanoneDialog.c:216` |
| 3 | Fire button enabled | refresh |  | Fire button enabled | The conditions still hold: the button stays enabled. Radio and abort flags are refreshed. | `ammo1_enabled = limit >= 1`<br>`ammo2_enabled = limit >= 2`<br>`abort_enabled = !busy`<br>`checked = ammo` | `d2_SetElementEnabled` | `d2_UpdateKanoneDialog.c:218` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateKanoneDialog() | Called each frame by d2_RunKanoneUI and after a barrel switch by d2_SwitchKanoneMode. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ammo` | input | int | 0 | 0..2 | panel->f_a0, the selected barrel mode (0 single, 1 double, 2 triple barrel). Written by d2_RunKanoneUI and d2_SwitchKanoneMode. |
| `limit` | input | int | 0 | 0..2 | panel->f_dc from gm_GetArtilleryLimits: highest barrel mode the building allows: 2 when it holds object 0x265, 1 when it holds 0x263, else 0 (gm_GetArtilleryLimits, RELOC). |
| `ramp_zero` | input | bool | 1 |  | panel->f_20 <= 0.01 (see ui-d2-kanone-shift-ramp). |
| `can_fire` | input | bool | 1 |  | gm_CanFireCannonShot for the local player, the slider level, the percent slider and ammo + 1 returned nonzero. |
| `stock_ok` | input | bool | 1 |  | Float at res + 8 + ammo * 4 is at least gm_CalcArtilleryVolleyCost(level, percent, 1). The cost uses the slider level read before it is clamped to f_e0 (d2_UpdateKanoneDialog.c:193), while gm_CanFireCannonShot gets the clamped level. |
| `busy` | input | bool | 0 |  | Mask 2 of the dword at res + 4. |
| `ammo1_enabled` | output | bool | 0 |  | Second radio button (element f_cc) enabled. |
| `ammo2_enabled` | output | bool | 0 |  | Third radio button (element f_d0) enabled. |
| `abort_enabled` | output | bool | 1 |  | Element f_bc enabled. |
| `checked` | output | int | 0 | 0..2 | Index of the radio button whose control fields +0x38 and +0x3c are 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateKanoneDialog` | C source | RELOC | GOLDTL `0x00588200` | [`d2_UpdateKanoneDialog.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateKanoneDialog.c) |

## Notes

- Line numbers refer to the GOLDTL and GOLDDETL body (second half of the file). GOLD differs only in the window stride 0x3c4 and a 16 bit width read. All three editions are RELOC.
- The level slider (element f_b0) is clamped to f_e0 from gm_GetArtilleryLimits (lines 195 to 199).
- The refresh also fills three gauges (weather strength, d2_CalcKanoneProgress, the mode's charge value at a2+8+4*mode, also tested against the shot cost for the fire button) and saves the slider level, percent, barrel mode and the three fields +0x10, +0x14, +0x18 to the globals g_9a9214, g_9a9218, g_9a921c, g_9a9208, g_9a920c, g_9a9210 (lines 265 to 270).
- The barrel switch itself (f_a0 writes) is in d2_SwitchKanoneMode and d2_RunKanoneUI and is not modelled here.
- The radio buttons choose the cannon model, not ammunition: d2_SwitchKanoneMode (d2_SwitchKanoneMode.c:89-92, native 0x005888ce and 0x005888ea) hides the three scene objects at state+0x8c, +0x90 and +0x94, named KANONE_ROHR_Aa, KANONE_DOPPEL_ROHR_Aa and KANONE_DREIFACH_ROHR_Aa (created at d2_RunKanoneUI.c:257-261 from GOLDTL strings 0x006a945c, 0x006a9444, 0x006a942c), and shows the selected one, sliding the cannon out and back in around the swap.

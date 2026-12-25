# Graveyard rent menu loop

Generated from [`data/ui/ui-d2-rent-a-grave-menu.json`](../../data/ui/ui-d2-rent-a-grave-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal two button row on an already open graveyard form. The first button opens the graveyard confirm dialog, the second opens the rent grave dialog. Either sub dialog closes the menu when it returns 1. A right click closes it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-rent-a-grave-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Graveyard rent menu loop](../../svg/ui/ui-d2-rent-a-grave-menu.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Button loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s1: press-first
    s1 --> s1: press-second [!second_disabled]
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The graveyard button row does not exist yet. The graveyard form is already on screen. |  |
| Button loop |  | normal | The player sees two buttons under the graveyard form and can pick one or cancel. d2_CreateButtonRow built two buttons in window s->x18. The form s->x0 is hidden while a sub dialog runs. |  |
| Closed |  | final | The button row is done. The player either finished a graveyard sub dialog or cancelled. The function returns nothing. The form is left to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Button loop | The two buttons are created. The second one is greyed out when the caller's state value is 3, whose meaning is unknown here. | `opened = 0`<br>`close_requested = 0` | `d2_CreateButtonRow` `d2_SetElementEnabled` | `d2_RunRentAGraveMenu.c:32` |
| 1 | Button loop | right-click |  | Button loop | The player cancels the menu without choosing an action. | `close_requested = 1` |  | `d2_RunRentAGraveMenu.c:40` |
| 2 | Button loop | press-first |  | Button loop | The graveyard form is hidden while the confirm dialog runs. The form is shown again afterwards in both cases. If the player completed the dialog (it returned 1), the menu closes on the next frame. | `opened = 1`<br>`close_requested = close_requested \|\| sub_result` | `d2_SetFormVisibility` `d2_ShowGraveyardConfirm` | `d2_RunRentAGraveMenu.c:44` |
| 3 | Button loop | press-second | `!second_disabled` | Button loop | The graveyard form is hidden while the rent grave dialog runs. The form is shown again afterwards in both cases. If the player completed the dialog (it returned 1), the menu closes on the next frame. | `opened = 2`<br>`close_requested = close_requested \|\| sub_result` | `d2_SetFormVisibility` `d2_RunRentGraveDialog` | `d2_RunRentAGraveMenu.c:51` |
| 4 | Button loop | frame | `close_requested` | Closed | A cancel or a completed sub dialog ends the menu and control returns to the graveyard screen. |  |  | `d2_RunRentAGraveMenu.c:59` |
| 5 | Button loop | frame |  | Button loop | Nothing asked for a close, so the dialog stays on screen for another frame. |  |  | `d2_RunRentAGraveMenu.c:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRentAGraveMenu(input, s) | The graveyard screen asks the player to choose between its two actions. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the general cancel gesture of the 2D UI. Tested first. Button presses in the same frame are ignored. |
| `press-first` | First button pressed | The player picks the first graveyard action. Its button text is not named in this file. d2_CurrentElementId equals ids[0], text txt_TextEntries[0x4118]. |
| `press-second` | Second button pressed | The player picks the second action, renting a grave. d2_CurrentElementId equals ids[1], text txt_TextEntries[0x4119]. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. Frame mask 0x677c7. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `second_disabled` | input | bool | 0 |  | *s->x1c equals 3, so the second button is disabled on entry. |
| `sub_result` | input | bool | 0 |  | The sub dialog started by a button returns 1. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowGraveyardConfirm, 2 = d2_RunRentGraveDialog | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRentAGraveMenu` | C source | RELOC | GOLDTL `0x0058cc90` | [`d2_RunRentAGraveMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunRentAGraveMenu.c) |

## Sub-machines

- [Grave choice dialog](ui-d2-rent-grave-dialog.md): Form Locations\Friedhof\RentAGrave with four grave options and one action button. Option 0 is always offered; options 1 to 3 are enabled by the graveyard's flags at +0x19, +0x1a and +0x1b. Clicking another option rebuilds the row with that option selected; an option that is not enabled falls back to option 0. d2_OpenRentAGraveDialog (no grave rented yet) confirms the choice through d2_ConfirmRentAGrave. d2_RunRentGraveDialog (from the rent a grave menu) also disables the options 0 to the current one and enables each higher option only when gv_CheckSlotActive finds both its flag (+0x18 + option) and its dword (+8 + 4 * option) set in the graveyard record, and passes the choice to d2_RunFriedhofDialog. A right click closes either variant.

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.
- The meaning of the value 3 in *s->x1c is not visible in this file.

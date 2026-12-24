# Grave choice dialog

Generated from [`data/ui/ui-d2-rent-grave-dialog.json`](../../data/ui/ui-d2-rent-grave-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Graveyard rent menu loop](ui-d2-rent-a-grave-menu.md)

Form Locations\Friedhof\RentAGrave with four grave options and one action button. Option 0 is always offered; options 1 to 3 are enabled by the graveyard's flags at +0x19, +0x1a and +0x1b. Clicking another option rebuilds the row with that option selected; an option that is not enabled falls back to option 0. d2_OpenRentAGraveDialog (no grave rented yet) confirms the choice through d2_ConfirmRentAGrave. d2_RunRentGraveDialog (from the rent a grave menu) also disables the options 0 to the current one and enables each higher option only when gv_CheckSlotActive finds both its flag (+0x18 + option) and its dword (+8 + 4 * option) set in the graveyard record, and passes the choice to d2_RunFriedhofDialog. A right click closes either variant.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-rent-grave-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 7 | `sel` |

Reviewed: a second reader compared every transition with the code.

![Grave choice dialog](../../svg/ui/ui-d2-rent-grave-dialog.svg)

```mermaid
stateDiagram-v2
    state "Choosing" as s0
    state "Sub dialog open" as s1
    state "Close requested" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s2: frame [right_click]
    s0 --> s0: frame [!right_click && clicked ≥ 0 && clicked != sel …]
    s0 --> s0: frame [!right_click && clicked ≥ 0 && clicked != sel …]
    s0 --> s1: frame [!right_click && button]
    s1 --> s2: [confirmed]
    s1 --> s0: [!confirmed]
    s2 --> s3: closed
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Choosing |  | initial | The four options are shown with sel highlighted. In d2_RunRentGraveDialog the action button is enabled only when d2_UpdateRentGraveOptions found an enabled option above the current one. |  |
| Sub dialog open |  | normal | The form is hidden while d2_ConfirmRentAGrave (rent variant) or d2_RunFriedhofDialog (menu variant) runs for sel. |  |
| Close requested |  | normal | d2_DialogCloseRequested is set. |  |
| Closed |  | final | The form is destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Choosing | frame | `right_click` | Close requested | Right click closes without a choice. |  |  | `d2_RefreshRentAGraveOptions.c:160` |
| 1 | Choosing | frame | `!right_click && clicked >= 0 && clicked != sel && available` | Choosing | The option row is rebuilt with the clicked option selected; the menu variant recomputes the enabled options and the button. | `sel = clicked` | `d2_RefreshRentAGraveOptions` `d2_UpdateRentGraveOptions` | `d2_RefreshRentAGraveOptions.c:180` |
| 2 | Choosing | frame | `!right_click && clicked >= 0 && clicked != sel && !available` | Choosing | The clicked option is not offered by the graveyard, so option 0 is selected instead. In the menu variant d2_UpdateRentGraveOptions then moves the selection to the first enabled option above the current one when option 0 is disabled. | `sel = 0` | `d2_RefreshRentAGraveOptions` `d2_UpdateRentGraveOptions` | `d2_RefreshRentAGraveOptions.c:81` |
| 3 | Choosing | frame | `!right_click && button` | Sub dialog open | The form is hidden and the sub dialog runs with sel. |  | `d2_SetFormVisibility` | `d2_RefreshRentAGraveOptions.c:164` |
| 4 | Sub dialog open | automatic | `confirmed` | Close requested | The sub dialog succeeded; the form is shown again and closes on the next frame. | `result = 1` | `d2_SetFormVisibility` | `d2_RefreshRentAGraveOptions.c:166` |
| 5 | Sub dialog open | automatic | `!confirmed` | Choosing | The sub dialog was cancelled or failed; the form is shown again. |  | `d2_SetFormVisibility` | `d2_RefreshRentAGraveOptions.c:170` |
| 6 | Close requested | closed |  | Closed | The form is destroyed and d2_RunRentGraveDialog returns result. |  | `d2_DestroyForm` | `d2_RefreshRentAGraveOptions.c:186` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | main_RunFrameLoop returns nonzero | One frame of the modal loop. |
| `closed` | main_RunFrameLoop returns 0 | d2_DialogCloseRequested ended the loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sel` | internal | int | 0 | 0..3 | The selected grave option. |
| `clicked` | input | int | -1 | -1..3 | Option index of the clicked option control, -1 when no option was clicked. |
| `available` | input | bool | 1 |  | The graveyard flag of the clicked option (+0x18 + option) is 1; option 0 counts as available. |
| `button` | input | bool | 0 |  | The action button (list item with text 0x4117 or 0x4119) was clicked. |
| `right_click` | input | bool | 0 |  | io_RightButtonReleased. |
| `confirmed` | input | bool | 0 |  | The sub dialog (d2_ConfirmRentAGrave or d2_RunFriedhofDialog) returned 1. |
| `result` | output | int | 0 |  | Return value of d2_RunRentGraveDialog: 1 when the Friedhof dialog succeeded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenRentAGraveDialog` | C source | RELOC | GOLDTL `0x0058d020` | [`d2_RefreshRentAGraveOptions.c`](../../../../src/Develop/Units/d2.v1/d2_RefreshRentAGraveOptions.c) |
| `d2_RunRentGraveDialog` | C source | RELOC | GOLDTL `0x0058cae0` | [`d2_RefreshRentAGraveOptions.c`](../../../../src/Develop/Units/d2.v1/d2_RefreshRentAGraveOptions.c) |
| `d2_RefreshRentAGraveOptions` | C source | RELOC | GOLDTL `0x0058c4f0` | [`d2_RefreshRentAGraveOptions.c`](../../../../src/Develop/Units/d2.v1/d2_RefreshRentAGraveOptions.c) |
| `d2_UpdateRentGraveOptions` | C source | RELOC | GOLDTL `0x0058c780` | [`d2_RefreshRentAGraveOptions.c`](../../../../src/Develop/Units/d2.v1/d2_RefreshRentAGraveOptions.c) |

## Notes

- d2_OpenRentAGraveDialog keeps a second copy of the selection (selected) that it passes to d2_ConfirmRentAGrave; it is updated from sel after each rebuild, so both stay equal.
- d2_UpdateRentGraveOptions takes the current option count a1 and disables options 0 to a1; options above it are enabled when gv_CheckSlotActive reports them active for the graveyard (flag byte +0x18 + option and dword +8 + 4 * option both nonzero, friedhof_logic.c:25, EXACT). Option 0 is therefore always disabled in this variant. It returns whether any option was enabled, which enables the action button.
- The option controls are recreated on every rebuild: the window is cleared with $C and four new elements (images from d2_GraveSlotIconIds, objects from d2_GraveSlotObjektIds) are added.

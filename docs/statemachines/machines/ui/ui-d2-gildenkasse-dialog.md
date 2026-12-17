# Gildenkasse (guild treasury) dialog

Generated from [`data/ui/ui-d2-gildenkasse-dialog.json`](../../data/ui/ui-d2-gildenkasse-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows the money in the treasury of a Zunfthaus (guild house). The guild master of that house also gets an amount slider and can withdraw money to himself.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gildenkasse-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 8 |  |

![Gildenkasse (guild treasury) dialog](../../svg/ui/ui-d2-gildenkasse-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Guild master?" as s1
    state "Balance only" as s2
    state "Balance and slider" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s3: [is_master]
    s1 --> s2
    s2 --> s4: right-click
    s3 --> s4: right-click
    s3 --> s4: click-take [has_stock]
    s3 --> s3: click-take
    s3 --> s4: click-cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Guild master? |  | choice | Only the master of this guild may move money. |  |
| Balance only |  | normal | Text 0x1a1a shows the treasury balance. |  |
| Balance and slider |  | normal | Text 0x1a1b adds a slider starting at 0x640, limited by d2_ClampAmountToRange, and two buttons. |  |
| Closed |  | final | Camera mode ended and form destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Guild master? | The player clicks the treasury chest in the guild house. |  | `gm_QueryEntities` `gm_SumQueryEntryValues` `d2_LoadForm` | `d2_RunGildenkasseDialog.c:57` |
| 1 | Guild master? | automatic | `is_master` | Balance and slider | The guild master gets the amount slider. |  | `d2_ClampAmountToRange` `d2_SetElementValue` | `d2_RunGildenkasseDialog.c:91` |
| 2 | Guild master? | automatic |  | Balance only | Everyone else only reads the balance. |  |  | `d2_RunGildenkasseDialog.c:108` |
| 3 | Balance only | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGildenkasseDialog.c:110` |
| 4 | Balance and slider | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGildenkasseDialog.c:110` |
| 5 | Balance and slider | click-take | `has_stock` | Closed | The chosen amount is moved between treasury and guild master by network command. |  | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `cm_RequestMoveCredits` | `d2_RunGildenkasseDialog.c:122` |
| 6 | Balance and slider | click-take |  | Balance and slider | The stock check failed; nothing happens. |  |  | `d2_RunGildenkasseDialog.c:117` |
| 7 | Balance and slider | click-cancel |  | Closed | The player presses the cancel button. |  |  | `d2_RunGildenkasseDialog.c:132` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGildenkasseDialog(building) | The game calls this function. |
| `click-take` | First button below the slider | The player clicks this control of the dialog. |
| `click-cancel` | Second button below the slider | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_master` | input | bool | 0 |  | Building category and the local player's grade match: 0x17 with 0x1e, 0x18 with 0x1f, 0x19 with 0x20 or 0x1a with 0x21 (the four guild houses and their master titles). |
| `has_stock` | input | bool | 1 |  | gm_CheckEntityStock accepts the slider amount for the local player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGildenkasseDialog` | C source | RELOC | GOLDTL `0x005a9dd0` | [`d2_RunGildenkasseDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGildenkasseDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The direction of cm_RequestMoveCredits(treasury id, player id, town, amount) and what gm_CheckEntityStock tests were not traced; the form text decides whether the player sees it as a withdrawal.
- Loop flags 0x677c7.

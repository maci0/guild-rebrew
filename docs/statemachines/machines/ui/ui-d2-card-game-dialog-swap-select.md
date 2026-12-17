# Card game dialog: exchange toggles

Generated from [`data/ui/ui-d2-card-game-dialog-swap-select.json`](../../data/ui/ui-d2-card-game-dialog-swap-select.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Tavern card game dialog](ui-d2-card-game-dialog.md) / [Card game dialog: per round state handling](ui-d2-card-game-dialog-round.md)

The two card toggle buttons of the exchange step. Clicking one inverts it and clears the other; the swap button is enabled while one is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-card-game-dialog-swap-select)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 9 | `control field +0x38 of toggles +0x20 and +0x24` |

Reviewed: a second reader compared every transition with the code.

![Card game dialog: exchange toggles](../../svg/ui/ui-d2-card-game-dialog-swap-select.svg)

```mermaid
stateDiagram-v2
    state "No card picked" as s0
    state "Card 1 picked" as s1
    state "Card 2 picked" as s2
    state "Exchange step left" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: pick-card1
    s1 --> s0: pick-card1
    s2 --> s1: pick-card1
    s0 --> s2: pick-card2
    s2 --> s0: pick-card2
    s1 --> s2: pick-card2
    s1 --> s3: click-swap
    s2 --> s3: click-swap
    any_state --> s3: click-continue
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No card picked | `0` | initial | Neither card is marked, so the swap button is greyed out. |  |
| Card 1 picked |  | normal | The player has marked the first card for exchange. The swap button then calls gm_ReplaceActivePlayerCardSlot(0). |  |
| Card 2 picked |  | normal | The player has marked the second card for exchange. The swap button then calls gm_ReplaceActivePlayerCardSlot(1). |  |
| Exchange step left |  | final | The exchange step is over and the toggles are hidden again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No card picked | pick-card1 |  | Card 1 picked | The player marks the first card. | `swap_enabled = 1` | `d2_SetElementEnabled` | `0x005e74d4` |
| 1 | Card 1 picked | pick-card1 |  | No card picked | The player unmarks the first card. | `swap_enabled = 0` | `d2_SetElementEnabled` | `0x005e74d4` |
| 2 | Card 2 picked | pick-card1 |  | Card 1 picked | The player switches the mark to the first card. | `swap_enabled = 1` | `d2_SetElementEnabled` | `0x005e74d4` |
| 3 | No card picked | pick-card2 |  | Card 2 picked | The player marks the second card. | `swap_enabled = 1` | `d2_SetElementEnabled` | `0x005e751d` |
| 4 | Card 2 picked | pick-card2 |  | No card picked | The player unmarks the second card. | `swap_enabled = 0` | `d2_SetElementEnabled` | `0x005e751d` |
| 5 | Card 1 picked | pick-card2 |  | Card 2 picked | The player switches the mark to the second card. | `swap_enabled = 1` | `d2_SetElementEnabled` | `0x005e751d` |
| 6 | Card 1 picked | click-swap |  | Exchange step left | The player swaps the first card for a new one. | `swap_enabled = 0` | `d2_SetElementEnabled` `gm_ReplaceActivePlayerCardSlot` `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e75ac` |
| 7 | Card 2 picked | click-swap |  | Exchange step left | The player swaps the second card for a new one. | `swap_enabled = 0` | `d2_SetElementEnabled` `gm_ReplaceActivePlayerCardSlot` `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e75ac` |
| 8 | any state | click-continue |  | Exchange step left | The player keeps the hand and moves on. | `swap_enabled = 0` | `d2_SetElementEnabled` `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e7635` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pick-card1` | Card toggle 1 (control +0x20) | The player clicks this control of the dialog. |
| `pick-card2` | Card toggle 2 (control +0x24) | The player clicks this control of the dialog. |
| `click-swap` | Swap button (control +0xc) | The player clicks this control of the dialog. |
| `click-continue` | Continue button (control +0x10) | The player clicks this control of the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `swap_enabled` | output | bool | 0 |  | d2_SetElementEnabled state of the swap button (control +0xc). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCardGameDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005e6e00` | [`d2_RunCardGameDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCardGameDialog.c) |

## Notes

- Read from GoldTL 0x005e6e00 (C status SIZE_MISMATCH).
- The toggle value lives in field +0x38 of each control record (stride 0x2f4, table pointer at 0x1015ea0).

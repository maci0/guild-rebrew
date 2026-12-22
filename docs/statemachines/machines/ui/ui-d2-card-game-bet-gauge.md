# Card game bet gauge

Generated from [`data/ui/ui-d2-card-game-bet-gauge.json`](../../data/ui/ui-d2-card-game-bet-gauge.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Tavern card game dialog](ui-d2-card-game-dialog.md)

The slider with which the player sets a bet in the tavern card game. It is created the first time it is asked for and only made visible afterwards.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-card-game-bet-gauge)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 4 | `d2_CardGameBetGaugeId` |

Reviewed: a second reader compared every transition with the code.

![Card game bet gauge](../../svg/ui/ui-d2-card-game-bet-gauge.svg)

```mermaid
stateDiagram-v2
    state "No gauge" as s0
    state "Gauge exists" as s1
    [*] --> s0
    s0 --> s1: update [show]
    s1 --> s1: update [show]
    s0 --> s0: update
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No gauge |  | initial | d2_CardGameBetGaugeId is -1. |  |
| Gauge exists |  | normal | The gauge element exists in window part 5 of the card game form. Its range runs from the minimum bet (g_776644) to the maximum (g_776648), both converted to the town's currency units. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No gauge | update | `show` | Gauge exists | The gauge is created and set to the minimum bet. |  | `d2_SetForm` `d2_AddWindowValueGauge` `gm_AmountToUnits` `d2_SetElementValue` | `d2_UpdateCardGameBetGauge.c:74` |
| 1 | Gauge exists | update | `show` | Gauge exists | The existing gauge is made visible. |  | `d2_SetSlotVisibility` | `d2_UpdateCardGameBetGauge.c:93` |
| 2 | No gauge | update |  | No gauge | The bet slider is not needed and does not exist yet. A call with 0 does nothing. |  |  | `d2_UpdateCardGameBetGauge.c:71` |
| 3 | Gauge exists | update |  | Gauge exists | A call with 0 does nothing; this function never hides the gauge. |  |  | `d2_UpdateCardGameBetGauge.c:71` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateCardGameBetGauge(show) | The card game dialog reaches a betting step. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `show` | input | bool | 1 |  | Argument: nonzero asks for the gauge. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateCardGameBetGauge` | C source | RELOC | GOLDTL `0x005e6d10` | [`d2_UpdateCardGameBetGauge.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCardGameBetGauge.c) |

## Notes

- Only two places write d2_CardGameBetGaugeId (0x6ad580, 0 in the image data): this function and d2_OpenPokerDialog, which sets it to -1 right after it loads the card game form (0x005e6bd3, function EXACT). Each new card game dialog therefore starts in state none.

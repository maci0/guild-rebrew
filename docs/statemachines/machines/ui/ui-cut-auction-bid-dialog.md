# Auction bid prompt

Generated from [`data/ui/ui-cut-auction-bid-dialog.json`](../../data/ui/ui-cut-auction-bid-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Timed bid prompt of the lease auction cutscene (form cutscenes\pacht). The bidder must be listed in the auction record and able to pay the minimum bid. A number control starts at the minimum bid, a gauge counts down, and the accept button stores the chosen amount in the bidder record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-cut-auction-bid-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Auction bid prompt](../../svg/ui/ui-cut-auction-bid-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Bid prompt" as s2
    state "Closed" as s3
    state "No prompt" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!bidder_listed]
    s1 --> s4: [!slot_valid]
    s1 --> s4: [!entity_found]
    s1 --> s4: [funds ＜ min_bid]
    s1 --> s2
    s2 --> s2: timeout
    s2 --> s2: accept
    s2 --> s2: other-button
    s2 --> s3: frame [close_requested]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Prechecks |  | choice | The game checks that this bidder takes part in the auction and can afford the minimum bid. |  |
| Bid prompt |  | normal | Gauge resource 0x75, duration 0x5dc. Frame mask cut_EventLoopFlags. | [Countdown progress bar](ui-progress-bar-countdown.md) |
| Closed |  | final | The prompt is gone. The auction reads whether a bid was placed and how high it is. |  |
| No prompt |  | final | The bidder is not asked. The auction treats this as no bid. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The lease auction (Pacht) asks one bidder for an offer. The bid placed flag starts cleared. | `bid_placed = 0`<br>`close_requested = 0` |  | `cut_RunAuctionBidDialog.c:48` |
| 1 | Prechecks | automatic | `!bidder_listed` | No prompt | The bidder is not on the auction's list of participants. |  |  | `cut_RunAuctionBidDialog.c:54` |
| 2 | Prechecks | automatic | `!slot_valid` | No prompt | The bidder's slot in the auction record is marked unused (-1). |  |  | `cut_RunAuctionBidDialog.c:57` |
| 3 | Prechecks | automatic | `!entity_found` | No prompt | The bidder's entity record no longer exists. The minimum bid is noted but nobody is asked. | `bid = min_bid` |  | `cut_RunAuctionBidDialog.c:64` |
| 4 | Prechecks | automatic | `funds < min_bid` | No prompt | The bidder cannot pay the minimum bid, so no prompt is shown. | `bid = min_bid` | `gm_AccumulateTyped2` `d2_ClampAmountToRange` `gm_AmountToUnits` | `cut_RunAuctionBidDialog.c:71` |
| 5 | Prechecks | automatic |  | Bid prompt | The prompt opens with a number control from the minimum bid up to what the bidder can pay, under a countdown gauge. | `bid = min_bid` | `d2_LoadForm` `d2_CenterForm` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` `d2_SetElementValue` `d2_AddWindowValueGauge` `d2_UpdateProgressBar` | `cut_RunAuctionBidDialog.c:74` |
| 6 | Bid prompt | timeout |  | Bid prompt | The countdown ran out. The prompt closes without a bid. | `close_requested = 1` |  | `cut_RunAuctionBidDialog.c:86` |
| 7 | Bid prompt | accept |  | Bid prompt | The player confirms. The entered amount becomes the bidder's offer. | `bid_placed = 1`<br>`bid = entered_bid`<br>`close_requested = 1` | `d2_GetControlValue` `gm_ConvertUnitsToAmount` | `cut_RunAuctionBidDialog.c:93` |
| 8 | Bid prompt | other-button |  | Bid prompt | The player presses cancel or another button. The prompt closes without a bid. | `close_requested = 1` |  | `cut_RunAuctionBidDialog.c:92` |
| 9 | Bid prompt | frame | `close_requested` | Closed | The prompt window is removed and the auction cutscene continues. |  | `d2_DestroyForm` | `cut_RunAuctionBidDialog.c:100` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | cut_RunAuctionBidDialog(bidder, auction) | The lease auction cutscene reaches a bidder and asks for a bid. |
| `accept` | Accept button | Button action 2 in GOLDTL and GOLDDETL, 0 in GOLD. |
| `other-button` | Any other button action | The player clicked some control that is neither accept nor the number control. It does not decide the bid. |
| `timeout` | d2_UpdateProgressBar returns 0 | The countdown gauge has run out before the player accepted a bid. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop has drawn the screen and read the mouse and keyboard. The dialog now looks at the result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bidder_listed` | input | bool | 1 |  | The bidder id (a +0x10) is one of the b[0x12] ids at b[9]. |
| `slot_valid` | input | bool | 1 |  | b[i] for that bidder is not -1. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById found the bidder. |
| `min_bid` | input | int | 100 | 0.. | b[8], the current minimum bid. |
| `funds` | input | int | 500 | 0.. | gm_AccumulateTyped2(bidder). |
| `entered_bid` | input | int | 150 | 0.. | Amount in the number control when accept is pressed. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested as seen by this loop. |
| `bid_placed` | output | bool | 0 |  | Flag in the bidder record (+0x98) that says this bidder made a bid in the current round. |
| `bid` | output | int | 0 |  | Amount of money the bidder offers, stored in the bidder record (+0x94). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunAuctionBidDialog` | C source | RELOC | GOLDTL `0x004e3de0` | [`cut_RunAuctionBidDialog.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunAuctionBidDialog.c) |

## Notes

- Same code in GOLD 0x004e24c0 and GOLDDETL 0x004d07f0 (all RELOC, 514 bytes). GOLD reads the window width as a short at +8 and uses accept code 0.
- The control range is min_bid to d2_ClampAmountToRange(min_bid, funds, 0x20), both converted with gm_AmountToUnits for the active town. That clamp (d2_ClampAmountToRange.c:13) caps the upper end at min_bid + 0x20 * 10000, so the most a bidder can enter is the smaller of its funds and min_bid + 320000. With min_bid below 1 the clamp returns without writing the upper end, which stays uninitialised.

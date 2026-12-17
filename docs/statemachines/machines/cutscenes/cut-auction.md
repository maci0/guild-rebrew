# Auction of a lease (Auktion)

Generated from [`data/cutscenes/cut-auction.json`](../../data/cutscenes/cut-auction.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Sells a Waldstueck (piece of forest), a Mine or a Steinbruch (quarry) to the highest bidder. Every bidder names one price per round, for at most five rounds. The machine that hosts the event moves the money and the property.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-auction)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 14 |  |

![Auction of a lease (Auktion)](../../svg/cutscenes/cut-auction.svg)

```mermaid
stateDiagram-v2
    state "Announced" as s0
    state "Opening" as s1
    state "Bidding" as s2
    state "Comparing the bids" as s3
    state "Going once, going twice" as s4
    state "The hammer falls" as s5
    state "Closing words" as s6
    state "Over" as s7
    [*] --> s0
    s0 --> s7: start [sellable == 0]
    s0 --> s1: start
    s1 --> s2: step
    s2 --> s3: round-done
    s3 --> s5: [bid_count ＜ 2]
    s3 --> s4
    s4 --> s2: [counter ＞ 5]
    s4 --> s5
    s5 --> s6: [has_leader && is_host && official == 0]
    s5 --> s6: [has_leader && is_host && official == 2]
    s5 --> s6: [has_leader && is_host]
    s5 --> s6: [has_leader]
    s5 --> s6
    s6 --> s7: step
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Announced |  | initial | The auction is planned. |  |
| Opening |  | normal | The auctioneer, one of three figures, presents the building and the bidders take their seats. |  |
| Bidding |  | normal | Everybody may name a price. | [Turn round of a cutscene](cut-combat-turn-round.md) |
| Comparing the bids |  | choice | The auctioneer looks for the highest bid. |  |
| Going once, going twice |  | choice | The auctioneer names the price and calls for more. The minimum for the next bid rises by 32 money units. |  |
| The hammer falls |  | choice | No more bids are taken. |  |
| Closing words |  | normal | The auctioneer says goodbye and the guests leave. |  |
| Over |  | final | The auction house is empty. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Announced | start | `sellable == 0` | Over | There is nothing to sell. |  |  | `0x004e3402` |
| 1 | Announced | start |  | Opening | The bidders enter the room. Places of missing bidders stay empty. | `counter = 10` | `cut_StartSceneCutscene` `evt_StartGfxScript` | `0x004e3544` |
| 2 | Opening | step |  | Bidding | The first round begins. |  | `cut_RunTurnRound` | `0x004e397a` |
| 3 | Bidding | round-done |  | Comparing the bids | All bids are on the table. | `bid_count = bids` |  | `0x004e39d7` |
| 4 | Comparing the bids | automatic | `bid_count < 2` | The hammer falls | Fewer than two people are bidding, so there is no competition left. | `has_leader = has_leader \|\| bid_count > 0`<br>`price = bid_count > 0 ? best_bid : price` |  | `0x004e3a2c` |
| 5 | Comparing the bids | automatic |  | Going once, going twice | The highest bid leads. | `has_leader = 1`<br>`price = best_bid`<br>`counter = counter - 1` |  | `0x004e3a3e` |
| 6 | Going once, going twice | automatic | `counter > 5` | Bidding | The auctioneer asks for higher bids. | `price = price + 32` | `d3snd_QueueSoundIfAllowed` `cut_RunTurnRound` | `0x004e3a92` |
| 7 | Going once, going twice | automatic |  | The hammer falls | The last of five rounds is over. |  |  | `0x004e3af7` |
| 8 | The hammer falls | automatic | `has_leader && is_host && official == 0` | Closing words | The winner pays the full price to the town because the office is vacant. | `owner = 1` | `cm_SendSetGebBesitzer` `cm_RequestTransferCurrencyNoKill` | `0x004e3ca3` |
| 9 | The hammer falls | automatic | `has_leader && is_host && official == 2` | Closing words | The winner holds the office himself and pays only the reduced price. | `owner = 1` | `cm_SendSetGebBesitzer` `cm_RequestTransferCurrencyNoKill` | `0x004e3c25` |
| 10 | The hammer falls | automatic | `has_leader && is_host` | Closing words | The winner pays the reduced price to the town and a tenth of the price to the office holder. | `owner = 1` | `cm_SendSetGebBesitzer` `cm_RequestTransferCurrencyNoKill` | `0x004e3c59` |
| 11 | The hammer falls | automatic | `has_leader` | Closing words | The winner is announced. The host does the rest. | `owner = 1` |  | `0x004e3b84` |
| 12 | The hammer falls | automatic |  | Closing words | Nobody wanted it. The building stays with the town. | `owner = 2` | `cm_SendSetGebBesitzer` | `0x004e3cb2` |
| 13 | Closing words | step |  | Over | The room is cleared. |  | `evt_StartGfxScript` `cut_FadeToBlack` `cut_CleanupCutscene` | `0x004e3d32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Auction opens | The planned time has come. |
| `step` | Continue | The auctioneer has finished speaking. |
| `round-done` | All bids in | Every bidder has decided for this round. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sellable` | input | bool | 1 |  | The building exists and is a forest, a mine or a quarry. |
| `bids` | input | int | 3 | 0..8 | People who made a bid in this round. |
| `best_bid` | input | int | 1200 | 0..10000000 | Highest bid of this round. |
| `is_host` | input | bool | 1 |  | This machine hosts the auction. |
| `official` | input | int | 1 | 0 = the office is vacant, 1 = somebody else holds it, 2 = the winner holds it | Holder of office 0xb, who earns from every sale. Which Amt this is was not looked up. |
| `price` | internal | int | 1000 | 0..10000000 | Current price. It starts with the value stored in the event. |
| `counter` | internal | int | 10 | 5..10 | Round counter, from 10 down to 6. |
| `has_leader` | internal | bool | 0 |  | Somebody has made a bid in this auction. |
| `bid_count` | internal | int | 0 | 0..8 | Bids counted in the round that just ended. |
| `owner` | output | int | 0 | 0 = undecided, 1 = the highest bidder, 2 = the town keeps it | Who gets the building. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunAuction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e33a0` | [`cut_RunAuction.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunAuction.c) |

## Sub-machines

- [Bid of a computer character](cut-auction-ai-bid.md): Decides whether a computer character bids in an auction round and how much. He spends at most a third to nearly half of his wealth.

## Findings

Native code differs from the recovered C source here.

- cut_RunAuction.c:276 and :279 delay the voice by 500, native 0x004e3a4d by 250.
- cut_RunAuction.c:312 writes the end-of-auction flag into building field 0x69, native 0x004e3bc9 writes the winning bid.
- cut_RunAuction.c:302 announces the stored bid of the winner, native 0x004e3b4e the running price, which is normally the same.

## Notes

- The reduced price is 90 percent of the full one (constant 0.9 at 0x00664090). The other tenth goes to the office holder.
- If nobody bids in a later round, the stored bid of the former leader becomes -1 while he stays the winner (0x004e3a19, 0x004e3b24). He would then be charged -1. This follows from reading the code and was not tested in the game.

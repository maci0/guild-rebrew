# Bid of a computer character

Generated from [`data/cutscenes/cut-auction-ai-bid.json`](../../data/cutscenes/cut-auction-ai-bid.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Auction of a lease (Auktion)](cut-auction.md)

Decides whether a computer character bids in an auction round and how much. He spends at most 30 to about 47 percent of his wealth (cut_RandFloat() / 6 + 0.3).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-auction-ai-bid)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Bid of a computer character](../../svg/cutscenes/cut-auction-ai-bid.svg)

```mermaid
stateDiagram-v2
    state "Listening" as s0
    state "Still in the race?" as s1
    state "Can he afford it?" as s2
    state "Bid made" as s3
    state "No bid" as s4
    [*] --> s0
    s0 --> s1: ask
    s1 --> s4: [listed == 0 || dropped_out || !record_found]
    s1 --> s2
    s2 --> s4: [budget ＜ price]
    s2 --> s4: [roll ≤ price / max(1, budget / 100)]
    s2 --> s3
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Listening |  | initial | The character waits for the next round. |  |
| Still in the race? |  | choice | Only listed bidders who have not dropped out may bid. |  |
| Can he afford it? |  | choice | The price is compared with his limit. |  |
| Bid made |  | final | He has named a price. |  |
| No bid |  | final | He stays silent and is out of the auction. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Listening | ask |  | Still in the race? | A new round begins. | `bid = 0` |  | `cut_HandleAuctionEvent:10` |
| 1 | Still in the race? | automatic | `listed == 0 \|\| dropped_out \|\| !record_found` | No bid | He is not a bidder, has already given up, or his record cannot be found. |  |  | `cut_HandleAuctionEvent:15` |
| 2 | Still in the race? | automatic |  | Can he afford it? | He works out his limit. | `budget = min(wealth / 100 * share, price + counter * 32000)` | `gm_AccumulateTyped2` | `cut_HandleAuctionEvent:28` |
| 3 | Can he afford it? | automatic | `budget < price` | No bid | The price is above his limit. |  |  | `cut_HandleAuctionEvent:33` |
| 4 | Can he afford it? | automatic | `roll <= price / max(1, budget / 100)` | No bid | The price is close to his limit and he loses interest. |  |  | `cut_HandleAuctionEvent:36` |
| 5 | Can he afford it? | automatic |  | Bid made | He raises the price, but never to more than about double. | `bid = price + (min(budget, price * 2) - price) / 100 * spread * counter / 10` |  | `cut_HandleAuctionEvent:44` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ask` | Bids please | The auctioneer asks for bids. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `listed` | input | bool | 1 |  | The character is on the list of bidders. |
| `dropped_out` | input | bool | 0 |  | He did not bid in the last round and is out for good. |
| `record_found` | input | bool | 1 |  | gm_LookupEntityRecordById finds the bidder's record (+0x10). Without it he makes no bid. |
| `wealth` | input | int | 10000 | 0..10000000 | Wealth of the character. |
| `share` | input | int | 40 | 30..46 | Random share of the wealth he would spend, in percent. |
| `price` | input | int | 1000 | 1..10000000 | Minimum bid. |
| `counter` | input | int | 10 | 6..10 | Round counter of the auction. It makes late bids smaller. |
| `roll` | input | int | 60 | 0..99 | Random percentage for the wish to bid. |
| `spread` | input | int | 50 | 0..99 | Random percentage for the size of the raise. |
| `budget` | internal | int | 0 | 0..10000000 | The most he would pay now. |
| `bid` | output | int | 0 | 0..10000000 | His bid. 0 means no bid. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_HandleAuctionEvent` | C source | RELOC | GOLDTL `0x004e3ff0` | [`cut_HandleAuctionEvent.c`](../../../../src/Develop/DieGildeAddOn/game/cut_HandleAuctionEvent.c) |

## Notes

- The result is raised by its remainder modulo 32 (cut_HandleAuctionEvent:45); the model leaves this out.
- The wealth share is rolled twice (cut_HandleAuctionEvent:30,31), once for the comparison and once for the value, so the final limit can differ a little from the compared one.

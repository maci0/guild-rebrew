# Money lender offer cache

Generated from [`data/game-rules/bank-loan-offer-cache.json`](../../data/game-rules/bank-loan-offer-cache.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

A money lender building keeps three loan offers (principal, term in days, interest percent) at +0x71, +0x7d and +0x89 for player borrowers. gm_GenerateLoanOffers rolls new offers only while all three principals are 0; after that it hands out the stored ones. d2_ChooseNewLoan marks a taken offer with principal -1, so each offer can be taken once per round; the round end clears the three amounts.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/bank-loan-offer-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 5 | `bank + 0x71 + slot * 0xc (principal)` |

Reviewed: a second reader compared every transition with the code.

![Money lender offer cache](../../svg/game-rules/bank-loan-offer-cache.svg)

```mermaid
stateDiagram-v2
    state "No offer" as s0
    state "Offer open" as s1
    state "Offer taken" as s2
    [*] --> s0
    s0 --> s1: player-asks [!any_slot_set && active_loans ＜ 9]
    s0 --> s0: player-asks [!any_slot_set && active_loans ≥ 9]
    s1 --> s1: player-asks
    s1 --> s2: take-offer
    s2 --> s2: player-asks
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No offer | `0` | initial | The lender has not yet made player offers. |  |
| Offer open | `> 0` | normal | The stored offer is shown to every player who asks, as long as the lender can still pay it out. |  |
| Offer taken | `-1` | normal | A player took this offer; it is no longer listed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No offer | player-asks | `!any_slot_set && active_loans < 9` | Offer open | Three offers are rolled from the borrower's wealth (30, 45 or 60 percent by privilege) and half the lender's cash, at a quarter, half and full size, with 2 to 7 days and interest from the lender's rate; they are stored for later players. | `principal = rolled_principal` | `gm_QueryEntitySum` `cm_RequestMoveCredits` `he_GetActiveKrediteByLender` `gm_CalcPersonWealth` `gm_CheckPrivilege` `gm_RandomMod` `gm_CalcEntityFavor` | `gm_GenerateLoanOffers.c:164` |
| 1 | No offer | player-asks | `!any_slot_set && active_loans >= 9` | No offer | The lender already runs nine credits and makes no offer. | returns `0` |  | `gm_GenerateLoanOffers.c:120` |
| 2 | Offer open | player-asks |  | Offer open | The stored offer is returned unchanged; when its principal is not below the lender's cash it is reported as -1 for this call only. | returns `3` |  | `gm_GenerateLoanOffers.c:98` |
| 3 | Offer open | take-offer |  | Offer taken | The player borrows the offered sum; the slot is marked taken in the local building record. | `principal = -1` | `cm_RequestTransferCurrencyNoKill` `cm_SendCopyEntityData` | `d2_ChooseNewLoan.c:261` |
| 4 | Offer taken | player-asks |  | Offer taken | A taken slot counts as a stored offer, so no new offers are rolled while any slot is set. | returns `3` |  | `gm_GenerateLoanOffers.c:108` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `player-asks` | gm_GenerateLoanOffers(bank, player, 3, out) | A player borrower (kind byte 6) opens the new loan dialog of a money lender (d2_ChooseNewLoan.c:196). |
| `take-offer` | Player takes the offer | The player picks this offer in the dialog, the principal is paid out and the credit command is sent. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `principal` | internal | int | 0 | 0 = no offer yet, -1 = offer taken | Principal of the stored offer in this slot; positive values are an open offer. Term and interest follow at +4 and +8. |
| `rolled_principal` | input | int | 0 |  | Principal rolled for this slot from the borrower's wealth and the lender's cash. It is 0 or negative when the lender has no cash or the borrower's wealth is not positive; such a value is stored but counts as no offer (only positive values and -1 count as set). |
| `any_slot_set` | input | bool | 0 |  | At least one of the three stored principals is nonzero (positive or -1). |
| `bank_credits` | input | int | 0 |  | Cash the lender holds in the active town currency (gm_QueryEntitySum of its object list). |
| `active_loans` | input | int | 0 |  | Running credits of this lender from he_GetActiveKrediteByLender; at 9 or more no new offers are made. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_GenerateLoanOffers` | C source | RELOC | GOLDTL `0x0050d6d0` | [`gm_GenerateLoanOffers.c`](../../../../src/Develop/DieGildeAddOn/game/gm_GenerateLoanOffers.c) |
| `d2_ChooseNewLoan` | C source | RELOC | GOLDTL `0x005a4090` | [`d2_ChooseNewLoan.c`](../../../../src/Develop/Units/d2.v1/d2_ChooseNewLoan.c) |

## Notes

- Only player borrowers (kind byte 6 at borrower +2) read or write the stored offers. Computer borrowers (ai_StartKreditNehmen) get freshly rolled offers on every call and nothing is stored.
- The end of the round clears the three principals (confirmed by replaying a recorded game; the clearing code was not located here), so a lender rolls new offers in the next round once all three are 0. Within a round a taken offer stays -1.
- The stored offers and the -1 mark are written directly to the local building record, not through a command, so other clients in a network game do not see them.
- For a player borrower in game years below 6, a lender whose owner slot kind is not 6 or 7 is topped up with up to 20 percent of the borrower's wealth (at most 64000) through cm_RequestMoveCredits when its cash is lower than that.

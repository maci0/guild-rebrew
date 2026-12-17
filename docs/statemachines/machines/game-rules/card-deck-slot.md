# Card deck slot owner

Generated from [`data/game-rules/card-deck-slot.json`](../../data/game-rules/card-deck-slot.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Tavern games](map-game-rules-games.md) / [Tavern card game session](card-game-session.md)

Where one of the 24 cards of the tavern card game is: in the deck, in the hand of a seat, or discarded. The owner field of gm_CardGameSlots changes on draw, exchange, round settlement and table reset.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/card-deck-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 8 | `gm_CardGameSlots[i].count` |

Reviewed: a second reader compared every transition with the code.

![Card deck slot owner](../../svg/game-rules/card-deck-slot.svg)

```mermaid
stateDiagram-v2
    state "3 In deck" as s0
    state "0..2 In a hand" as s1
    state "4 Discarded" as s2
    [*] --> s0
    s0 --> s1: draw [deck_left ＞ 0]
    s1 --> s1: deal-open
    s1 --> s2: replace [slot_idx ＜ 2]
    s1 --> s0: reset
    s2 --> s0: reset
    s0 --> s0: reset
    s1 --> s0: settle
    s2 --> s0: settle
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 3 In deck | `3` | initial | The card is available to be drawn. |  |
| 0..2 In a hand | `0, 1, 2` | normal | The card belongs to the seat whose index is stored in the field. The first two cards of a hand are hidden, later ones lie face up. |  |
| 4 Discarded | `4` | normal | The card was exchanged away and is out of play for this round. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 3 In deck | draw | `deck_left > 0` | 0..2 In a hand | The card is drawn for a seat. With more than 10 cards left the pick is random, otherwise the first free card is taken. | `holder = seat`<br>`deck_left--`<br>`face_up = 0` |  | `gm_DrawCard.c:37` |
| 1 | 0..2 In a hand | deal-open |  | 0..2 In a hand | The third card of the initial deal and the fourth and fifth cards are dealt face up for all to see. | `face_up = 1` |  | `gm_DealInitialCards.c:25` |
| 2 | 0..2 In a hand | replace | `slot_idx < 2` | 4 Discarded | The seat exchanges one of its two hidden cards: this card is discarded and a replacement is drawn face down for the same seat. | `holder = -1` | `gm_DrawCard` | `gm_ReplaceCardSlot.c:25` |
| 3 | 0..2 In a hand | reset |  | 3 In deck | The table is reset and the card goes back into the deck. | `holder = -1`<br>`deck_left = 24`<br>`face_up = 0` |  | `gm_ResetCardGameRound.c:52` |
| 4 | 4 Discarded | reset |  | 3 In deck | The table is reset and the discarded card goes back into the deck. | `deck_left = 24`<br>`face_up = 0` |  | `gm_ResetCardGameRound.c:52` |
| 5 | 3 In deck | reset |  | 3 In deck | A reset leaves an undrawn card in the deck and refills the counter. | `deck_left = 24`<br>`face_up = 0` |  | `gm_ResetCardGameRound.c:45` |
| 6 | 0..2 In a hand | settle |  | 3 In deck | After the pot is paid the card is marked as in the deck again. The deck counter keeps its value until the next gm_ResetCardGameRound. | `holder = -1`<br>`face_up = 0` |  | `gm_card_game_settlement.c:65` |
| 7 | 4 Discarded | settle |  | 3 In deck | After the pot is paid the discarded card is marked as in the deck again. The deck counter keeps its value. | `face_up = 0` |  | `gm_card_game_settlement.c:65` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `draw` | gm_DrawCard(seat) | This card is the one picked for a seat. |
| `deal-open` | Third, fourth or fifth card dealt | The deal functions mark the card as face up. |
| `replace` | gm_ReplaceCardSlot(seat, slotIdx) | A seat throws this card away and draws a new one. |
| `reset` | gm_ResetCardGameRound(game) | gm_InitCardGame resets the table: every card goes back to the deck and the deck counter is refilled to 24. |
| `settle` | gm_SettleCardGameRound() | The round sequencer pays out the pot at step 10 and marks every card as in the deck again, without touching the deck counter. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `deck_left` | internal | int | 24 | 0..24 | Game byte +0xb4: cards left in the deck. |
| `seat` | input | int | 0 | 0 = local player, 1 = guest 1, 2 = guest 2 | Seat that draws. |
| `slot_idx` | input | int | 0 | 0..4 | Hand position passed to gm_ReplaceCardSlot. Only positions 0 and 1, the two hidden cards, can be exchanged. |
| `holder` | internal | int | -1 | -1..2 | Seat that holds the card, -1 if none. |
| `face_up` | output | bool | 0 |  | Slot field +0xc: the card lies open on the table. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DrawCard` | C source | RELOC | GOLDTL `0x004a7880` | [`gm_DrawCard.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DrawCard.c) |
| `gm_ReplaceCardSlot` | C source | RELOC | GOLDTL `0x004a7af0` | [`gm_ReplaceCardSlot.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ReplaceCardSlot.c) |
| `gm_ResetCardGameRound` | C source | RELOC | GOLDTL `0x004a6ea0` | [`gm_ResetCardGameRound.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ResetCardGameRound.c) |
| `gm_SettleCardGameRound` | C source | RELOC | GOLDTL `0x004a87b0` | [`gm_card_game_settlement.c`](../../../../src/Develop/DieGildeAddOn/game/gm_card_game_settlement.c) |
| `gm_DealInitialCards` | C source | RELOC | GOLDTL `0x004a8640` | [`gm_DealInitialCards.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DealInitialCards.c) |

## Notes

- gm_DrawCard returns -1 without drawing when the deck counter is 0.
- The source uses three names for the same 0x10 byte slot record: fields rank, suit, count (+8) and owner (+0xc) in gm_DrawCard, a to d in gm_ResetCardGameRound, state and flag in gm_ReplaceCardSlot.
- gm_DealFourthCard and gm_DealFifthCard set the face up flag the same way; they are outside this file set.

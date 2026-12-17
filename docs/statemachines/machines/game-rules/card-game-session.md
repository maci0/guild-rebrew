# Tavern card game session

Generated from [`data/game-rules/card-game-session.json`](../../data/game-rules/card-game-session.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Tavern games](map-game-rules-games.md)

Life of one card game in the Wirtshaus (tavern): gm_InitCardGame seats the local player against two random guests and sets the stake, each round takes an ante, and gm_SettleCardGameRound pays the pot to the player on a win.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/card-game-session)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 12 | `gm_CardGameState` |

Reviewed: a second reader compared every transition with the code.

![Tavern card game session](../../svg/game-rules/card-game-session.svg)

```mermaid
stateDiagram-v2
    state "No game" as s0
    state "Validate owner" as s1
    state "Seated, round ready" as s2
    state "Round in progress" as s3
    state "Round settled" as s4
    [*] --> s0
    s0 --> s1: init
    s2 --> s1: init
    s4 --> s1: init
    s1 --> s0: [!owner_ok]
    s1 --> s2
    s2 --> s3: step
    s3 --> s3: step [step == 1]
    s3 --> s3: step [step ＜ 10]
    s3 --> s4: step [step == 10 && winner == 0]
    s3 --> s4: step [step == 10]
    s4 --> s2: reset
    s3 --> s2: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No game | `gm_CardGameState == 0` | initial | No card game is set up. gm_CardGameState is null. |  |
| Validate owner |  | choice | Only the local player can sit down at the card table. |  |
| Seated, round ready |  | normal | Two random guests (name, sex, portrait, skill level 1 to 4) sit at the table, the stake is fixed and all 24 cards are back in the deck. |  |
| Round in progress |  | normal | Antes are paid and cards are dealt, bet on and exchanged. The steps are in card-game-round; the child machine follows a single card. | [Card deck slot owner](card-deck-slot.md) |
| Round settled |  | normal | The winner is known and stored in field +0xb8; the pot was paid out if the player won. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No game | init |  | Validate owner | The player sits down to play cards. |  |  | `gm_InitCardGame.c:63` |
| 1 | Seated, round ready | init |  | Validate owner | The dialog is opened again and the table is set up from scratch. |  |  | `gm_InitCardGame.c:63` |
| 2 | Round settled | init |  | Validate owner | The dialog is opened again and the table is set up from scratch. |  |  | `gm_InitCardGame.c:63` |
| 3 | Validate owner | automatic | `!owner_ok` | No game | The caller is not the local player, so no game is created and gm_CardGameState stays null. | returns `0` |  | `gm_InitCardGame.c:72` |
| 4 | Validate owner | automatic |  | Seated, round ready | The budget (+0xa8) is derived from the cash of the player (at least 10000 units, damped by log10), the stake is a seventh to a ninth of it, and two opponents are rolled; the second always has the other sex of the first. | `step = 0`<br>`pot = 0`<br>`result = 4` | `gm_SumQueryEntryValues` `gm_AmountToUnits` `gm_ConvertUnitsToAmount` `gm_RandomMod` `gm_FindHeadIconIndex` `gm_ResetCardGameRound` | `gm_InitCardGame.c:141` |
| 5 | Seated, round ready | step |  | Round in progress | The first step asks the dialog to start the round. | `step = 1` |  | `gm_StepCardGameRound.c:16` |
| 6 | Round in progress | step | `step == 1` | Round in progress | Ante: the pot becomes three stakes and the player pays one stake to the bank; then three cards go to each seat. | `pot = stake * 3`<br>`balance -= stake`<br>`step = 2` | `gm_CollectCardGameAnte` `cm_RequestTransferCurrencyNoKill` `gm_DealInitialCards` | `gm_card_game_settlement.c:40` |
| 7 | Round in progress | step | `step < 10` | Round in progress | Betting, fourth card, card exchange and fifth card follow one step at a time. | `step++` |  | `gm_StepCardGameRound.c:26` |
| 8 | Round in progress | step | `step == 10 && winner == 0` | Round settled | Showdown: the player holds the best hand and receives the whole pot. All cards return to the deck. | `step = 11`<br>`result = 0`<br>`balance += pot` | `gm_SettleCardGameRound` `gm_ResolveCardGameWinner` `cm_RequestTransferCurrencyNoKill` | `gm_card_game_settlement.c:56` |
| 9 | Round in progress | step | `step == 10` | Round settled | Showdown: a guest holds the best hand, so the player gets nothing back. All cards return to the deck. | `step = 11`<br>`result = winner` | `gm_SettleCardGameRound` `gm_ResolveCardGameWinner` | `gm_card_game_settlement.c:55` |
| 10 | Round settled | reset |  | Seated, round ready | Another round: the deck is refilled to 24 cards, hands are cleared and the opening seat (+0xb0, 0 to 2; 0 means the player opens and sets the stake) is rolled again. | `step = 0`<br>`pot = 0` |  | `gm_ResetCardGameRound.c:37` |
| 11 | Round in progress | reset |  | Seated, round ready | The round is abandoned and the table is reset. | `step = 0`<br>`pot = 0` |  | `gm_ResetCardGameRound.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | gm_InitCardGame(owner, game) | The card game dialog opens at a tavern table. |
| `step` | gm_StepCardGameRound() | The dialog advances the round by one step. |
| `reset` | gm_ResetCardGameRound(game) | The dialog starts another round with a fresh deck. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_ok` | input | bool | 1 |  | The owner is a valid local player record (state byte +2 equals 6) and the game buffer exists. |
| `stake` | input | int | 100 | 0..100000 | Game field +0xac: the ante and bet unit each seat pays. gm_InitCardGame sets it and the limit +0xa4 to budget / (7 + rand(3)); in a round that the player opens (+0xb0 = 0) d2_RunCardGameDialog replaces it with the amount the player picks. |
| `winner` | input | int | 0 | 0 = local player, 1 = guest 1, 2 = guest 2 | Result of gm_ResolveCardGameWinner: seat index of the best hand. |
| `step` | internal | int | 0 | 0..11 | Game field +0x00, the round step counter of card-game-round. |
| `pot` | internal | int | 0 |  | Game field +0xa0: money on the table. |
| `result` | internal | int | 4 | 0..4 | Game field +0xb8: winner of the last round, 4 before any round. |
| `balance` | output | int | 0 |  | Net money moved to the player by this machine. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_InitCardGame` | C source | RELOC | GOLDTL `0x004a6bb0` | [`gm_InitCardGame.c`](../../../../src/Develop/DieGildeAddOn/game/gm_InitCardGame.c) |
| `gm_ResetCardGameRound` | C source | RELOC | GOLDTL `0x004a6ea0` | [`gm_ResetCardGameRound.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ResetCardGameRound.c) |
| `gm_CollectCardGameAnte` | C source | RELOC | GOLDTL `0x004a8770` | [`gm_card_game_settlement.c`](../../../../src/Develop/DieGildeAddOn/game/gm_card_game_settlement.c) |
| `gm_SettleCardGameRound` | C source | RELOC | GOLDTL `0x004a87b0` | [`gm_card_game_settlement.c`](../../../../src/Develop/DieGildeAddOn/game/gm_card_game_settlement.c) |
| `gm_StepCardGameRound` | C source | RELOC | GOLDTL `0x004a6f50` | [`gm_StepCardGameRound.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StepCardGameRound.c) |
| `gm_ResolveCardGameWinner` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004a82b0` | [`gm_ResolveCardGameWinner.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ResolveCardGameWinner.c) |

## Sub-machines

- [Card deck slot owner](card-deck-slot.md): Where one of the 24 cards of the tavern card game is: in the deck, in the hand of a seat, or discarded. The owner field of gm_CardGameSlots changes on draw, exchange, round settlement and table reset.

## Notes

- The step sequence between ante and showdown is documented in card-game-round.
- gm_ResolveCardGameWinner is SIZE_MISMATCH in every edition. The GoldTL native code (0x004a82b0, 908 bytes) was read in full and agrees with the C body on every branch.
- Winner rule: seats that folded (field +0x2c not negative) are skipped, the higher hand rank of gm_EvaluateCardHand wins, equal ranks are decided by pair rank, kicker or gm_GetHighestCard, and a full tie goes to the later seat.
- Quirk present in both native and C (gm_ResolveCardGameWinner.c line 112): when the provisional winner and guest 2 both hold rank 0, the cards of guest 1 are compared instead of those of guest 2, so guest 2 cannot win a pure high card showdown on his own cards.
- gm_SettleCardGameRound credits only field +0xa0. Later bets are added to it by gm_CollectCardGameBets, which is outside this file set, so pot here is the ante part only.
- The deck has 6 ranks times 4 suits (gm_InitCardGame fills gm_CardGameSlots).

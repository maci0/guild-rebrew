# Card game round sequencer

Generated from [`data/game-rules/card-game-round.json`](../../data/game-rules/card-game-round.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Tavern games](map-game-rules-games.md)

Advances one round of the tavern card game. Each call runs the step for the current state and returns a flag word that tells the dialog what to do before the next call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/card-game-round)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 11 | `gm_CardGameState->state` |

Reviewed: a second reader compared every transition with the code.

![Card game round sequencer](../../svg/game-rules/card-game-round.svg)

```mermaid
stateDiagram-v2
    state "0 Start" as s0
    state "1 Ante and deal" as s1
    state "2 First prompt" as s2
    state "3 Fourth card" as s3
    state "4 Second bet" as s4
    state "5 Collect bets" as s5
    state "6 AI turn" as s6
    state "7 Fifth card" as s7
    state "8 Final evaluation" as s8
    state "9 Final bets" as s9
    state "10 Settle" as s10
    state "11 Round over" as s11
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> s8: step
    s8 --> s9: step
    s9 --> s10: step
    s10 --> s11: step
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Start | `0` | initial | The round has not started. The table is set and the next call opens the round. |  |
| 1 Ante and deal | `1` | normal | Players pay the ante and the first cards are dealt. |  |
| 2 First prompt | `2` | normal | The dialog shows the dealt cards and prompts for the first decision. |  |
| 3 Fourth card | `3` | normal | Computer players decide whether to fold, then the fourth card is dealt and the bets are collected. |  |
| 4 Second bet | `4` | normal | The board is evaluated again and each player picks a bet for the second betting round. |  |
| 5 Collect bets | `5` | normal | Computer players may fold and the second round of bets goes into the pot. |  |
| 6 AI turn | `6` | normal | The computer players take their turn. |  |
| 7 Fifth card | `7` | normal | The fifth and last card is dealt. |  |
| 8 Final evaluation | `8` | normal | The final hands are evaluated before the last betting round. |  |
| 9 Final bets | `9` | normal | Computer players may fold a last time and the final bets are collected. |  |
| 10 Settle | `10` | normal | The pot is paid out to the winner. |  |
| 11 Round over | `11` | final | The round is finished. No case handles 11, so further calls do nothing and return 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Start | step |  | 1 Ante and deal | Opens the round. The return flags tell the dialog to wait for the player to set the stake (0x21, the player opens) or to continue with a guest's stake (0x10). | `ret = xb0 ? 0x10 : 0x21` |  | `gm_StepCardGameRound.c:17` |
| 1 | 1 Ante and deal | step |  | 2 First prompt | Collects every player's ante, deals the opening cards, scores the board and lets each player choose a bet. The dialog continues without waiting. | `ret = 0` | `gm_CollectCardGameAnte` `gm_DealInitialCards` `gm_EvaluateCardGameBoard` `gm_PickCardGameBet` | `gm_StepCardGameRound.c:20` |
| 2 | 2 First prompt | step |  | 3 Fourth card | Asks the dialog to present the hands. Bit 0x20 is added when the dialog must wait for input. | `ret = (xb0 ? 0 : 0x20) \| 9` |  | `gm_StepCardGameRound.c:27` |
| 3 | 3 Fourth card | step |  | 4 Second bet | Scores the board, lets computer players fold, deals the fourth card and moves the bets to the pot. | `ret = 0` | `gm_EvaluateCardGameBoard` `ai_EvaluateCardGameFold` `gm_DealFourthCard` `gm_CollectCardGameBets` | `gm_StepCardGameRound.c:30` |
| 4 | 4 Second bet | step |  | 5 Collect bets | Scores the board again and has every player choose a bet, then asks the dialog to present it. | `ret = (xb0 ? 0 : 0x20) \| 9` | `gm_EvaluateCardGameBoard` `gm_PickCardGameBet` | `gm_StepCardGameRound.c:37` |
| 5 | 5 Collect bets | step |  | 6 AI turn | Lets computer players fold and collects the second round of bets. Return 0x1c asks the dialog to redraw cards, bets and pot. | `ret = 0x1c` | `ai_EvaluateCardGameFold` `gm_CollectCardGameBets` | `gm_StepCardGameRound.c:42` |
| 6 | 6 AI turn | step |  | 7 Fifth card | Runs the computer players' turn and asks the dialog to continue. | `ret = 0x10` | `ai_PlayCardGameTurn` | `gm_StepCardGameRound.c:47` |
| 7 | 7 Fifth card | step |  | 8 Final evaluation | Deals the fifth card. The dialog continues without waiting. | `ret = 0` | `gm_DealFifthCard` | `gm_StepCardGameRound.c:51` |
| 8 | 8 Final evaluation | step |  | 9 Final bets | Scores the final board and asks the dialog to present it. | `ret = (xb0 ? 0 : 0x20) \| 9` | `gm_EvaluateCardGameBoard` | `gm_StepCardGameRound.c:55` |
| 9 | 9 Final bets | step |  | 10 Settle | Lets computer players fold and collects the last bets. | `ret = 0` | `ai_EvaluateCardGameFold` `gm_CollectCardGameBets` | `gm_StepCardGameRound.c:59` |
| 10 | 10 Settle | step |  | 11 Round over | Pays out the pot and reports the round as settled. | `ret = 0x10` | `gm_SettleCardGameRound` | `gm_StepCardGameRound.c:64` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | gm_StepCardGameRound() | One call from the card game dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `xb0` | input | int | 0 | 0 = the player opens, 1 = guest 1 opens, 2 = guest 2 opens | Field +0xb0 of the card game state: the seat that opens the round, rolled 0 to 2 by gm_ResetCardGameRound. When it is 0 the player sets the stake in the dialog, so the sequencer adds flag 0x20 and the dialog waits for his input; when a guest opens, the dialog shows the guest's stake and continues. |
| `ret` | output | int | 0 |  | Flag word returned to the card game dialog after each call. 0 means call again immediately. Observed values: 0x10 continue, 0x21 and 0x29 present cards and wait for the player, 0x09 present without waiting, 0x1c redraw cards, bets and pot. Individual bits are not yet verified. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_StepCardGameRound` | C source | RELOC | GOLDDETL `0x00495950` | [`gm_StepCardGameRound.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StepCardGameRound.c) |

## Sub-machines

- [Card game AI fold decision](card-game-ai-fold.md): ai_EvaluateCardGameFold decides for each AI player (index 1 and 2) whether it leaves the round. Folding stores the current round state in the player's fold marker, which is negative while the player is in.
- [Card game AI hand rating](card-game-ai-hand-rating.md): gm_EvaluateCardGameBoard rates the hand of each of the two AI players (index 1 and 2) from the 24 slot card table and stores 0 to 3 in the player record. ai_EvaluateCardGameFold switches on this value.

## Notes

- The meaning of the returned flag bits (0x01, 0x08, 0x10, 0x20) is inferred from how d2_RunCardGameDialog uses them and is not yet verified bit by bit.
- The deck has 24 cards, 6 ranks by 4 suits; three players get five cards each. Hands rank high card, pair, two pairs, three of a kind, straight, full house, flush, four of a kind, straight flush (maintainer's reading; the rating is in card-game-ai-hand-rating).

# Card game AI fold decision

Generated from [`data/game-rules/card-game-ai-fold.json`](../../data/game-rules/card-game-ai-fold.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Tavern games](map-game-rules-games.md) / [Card game round sequencer](card-game-round.md)

ai_EvaluateCardGameFold decides for each AI player (index 1 and 2) whether it leaves the round. Folding stores the current round state in the player's fold marker, which is negative while the player is in.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/card-game-ai-fold)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 7 | `gm_CardGameState + 4 + i * 0x34 + 0x28, i = 1, 2` |

Reviewed: a second reader compared every transition with the code.

![Card game AI fold decision](../../svg/game-rules/card-game-ai-fold.svg)

```mermaid
stateDiagram-v2
    state "In the round" as s0
    state "Folded" as s1
    [*] --> s0
    s0 --> s1: evaluate [rating == 0 && !x20 && cards ≥ 4]
    s0 --> s1: evaluate [opp_in && rating == 0 && x20 && opp_groups ＞ 2]
    s0 --> s1: evaluate [opp_in && rating == 0 && !x20 && (opp_groups ＞ …]
    s0 --> s1: evaluate [opp_in && rating == 1 && x20 && my_group ＜ opp_…]
    s0 --> s1: evaluate [opp_in && rating == 1 && !x20 && round ≥ 6 && …]
    s0 --> s1: evaluate [opp_in && rating == 2 && !x20 && cards ＜ 5 && m…]
    s0 --> s1: evaluate [opp_in && rating == 3 && !x20 && cards ＜ 5 && m…]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| In the round |  | initial | The AI player still plays this round. Its fold marker is negative. |  |
| Folded |  | normal | The AI player has left the round. The fold marker holds the round state of the fold. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | In the round | evaluate | `rating == 0 && !x20 && cards >= 4` | Folded | With four or more cards and the worst rating the AI gives up without looking at anyone else. | `marker = round` |  | `0x004a7d80` |
| 1 | In the round | evaluate | `opp_in && rating == 0 && x20 && opp_groups > 2` | Folded | Worst rating with flag +0x20 set: the AI only folds when an opponent shows more than two matching cards. | `marker = round` |  | `0x004a7de2` |
| 2 | In the round | evaluate | `opp_in && rating == 0 && !x20 && (opp_groups > 1 \|\| roll4 == 1)` | Folded | Worst rating: the AI folds when an opponent shows a pair or better, and otherwise in one of four cases by chance. | `marker = round` |  | `0x004a7e11` |
| 3 | In the round | evaluate | `opp_in && rating == 1 && x20 && my_group < opp_groups && round >= 6 && cards >= 5` | Folded | Average hand with flag +0x20 set: late in the round with a full hand, the AI folds if the opponent's match is larger than its own. | `marker = round` | `gm_FindCardRankGroup` | `0x004a7e39` |
| 4 | In the round | evaluate | `opp_in && rating == 1 && !x20 && round >= 6 && my_group <= opp_groups && (my_group < opp_groups \|\| my_rank < opp_rank)` | Folded | Average hand late in the round: the AI folds when the opponent's match is larger, or equal in size but of a higher group. | `marker = round` | `gm_FindCardRankGroup` | `0x004a7ea9` |
| 5 | In the round | evaluate | `opp_in && rating == 2 && !x20 && cards < 5 && my_group == 3 && roll4 == 1` | Folded | Strong hand: the AI folds only by a one in four chance, and only while it holds three of a group and fewer than five cards. This reads like a bluff or a mistake built into the AI; the intent is not known. | `marker = round` | `gm_FindCardRankGroup` `gm_RandomMod` | `0x004a7efb` |
| 6 | In the round | evaluate | `opp_in && rating == 3 && !x20 && cards < 5 && my_group == 3 && roll5 == 1` | Folded | Unformed hand: the same rare fold with a one in five chance. | `marker = round` | `gm_FindCardRankGroup` `gm_RandomMod` | `0x004a7f46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `evaluate` | ai_EvaluateCardGameFold() | The round sequencer lets the AI players decide whether to stay in. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `rating` | input | int | 1 | 0..3 | Player record +0x2c, the hand rating written by gm_EvaluateCardGameBoard. |
| `x20` | input | bool | 0 |  | Player record +0x20 is nonzero. Its meaning was not resolved. |
| `cards` | input | int | 3 | 0..5 | Byte +0xb5 of the card game state, cards dealt so far. |
| `round` | input | int | 5 | 0..11 | Dword +0 of the card game state. |
| `opp_in` | input | bool | 1 |  | A player with a lower index has a negative fold marker, so is still in the round. |
| `opp_groups` | input | int | 0 | 0..4 | First result of gm_CountBoardCardRanksAndSuits for that opponent: how many matching cards the opponent shows. |
| `opp_rank` | input | int | 0 | 0..6 | Second result of gm_CountBoardCardRanksAndSuits: the group of the opponent's match. |
| `my_group` | input | int | 0 | 0..4 | gm_FindCardRankGroup(own record + 8, 0, 7, &my_rank): size of the AI player's own match. |
| `my_rank` | input | int | 0 | 0..6 | Group index of the AI player's own match. |
| `roll4` | input | int | 0 | 0..3 | gm_RandomMod(4). |
| `roll5` | input | int | 0 | 0..4 | gm_RandomMod(5). |
| `marker` | output | int | -1 |  | Player record +0x28: negative while in the round, otherwise the round state at which the player folded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_EvaluateCardGameFold` | native disassembly | NEAR_MATCHING | GOLDTL `0x004a7d40` | [`gm_FindCardRankGroup.c`](../../../../src/Develop/DieGildeAddOn/game/gm_FindCardRankGroup.c) |
| `gm_FindCardRankGroup` | C source | RELOC | GOLDTL `0x004a7770` | [`gm_FindCardRankGroup.c`](../../../../src/Develop/DieGildeAddOn/game/gm_FindCardRankGroup.c) |

## Notes

- Read from GoldTL 0x004a7d40 (C status NEAR_MATCHING). The C body in gm_FindCardRankGroup.c uses offsets 4 bytes lower (+0x1c, +0x24, +0x28) than the listing (+0x20, +0x28, +0x2c).
- The inner loop covers players 0 and 1 only and skips the player itself, so player 1 compares against player 0 and player 2 against players 0 and 1. The random rolls of ratings 0, 2 and 3 are made once per opponent still in the round, so player 2 facing two players gets two chances of the one in four or one in five fold.
- The function does not test the player's own marker. A folded player that meets a guard again gets the marker rewritten with the current round state.
- card-game-round calls this function in states 3, 5 and 9. That file belongs to another author and does not link here.
- gm_FindCardRankGroup returns the slot count of the first group other than skip in which the count for holder 2 exceeds 1 (the loop over k leaves the counts of k = 2), and stores the group index.
- The switch on the rating uses the jump table at 0x004a7f80.

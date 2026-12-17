# Card game AI hand rating

Generated from [`data/game-rules/card-game-ai-hand-rating.json`](../../data/game-rules/card-game-ai-hand-rating.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Tavern games](map-game-rules-games.md) / [Card game round sequencer](card-game-round.md)

gm_EvaluateCardGameBoard rates the hand of each of the two AI players (index 1 and 2) from the 24 slot card table and stores 0 to 3 in the player record. ai_EvaluateCardGameFold switches on this value.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/card-game-ai-hand-rating)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 5 | `gm_CardGameState + 0x30 + i * 0x34 (player record +0x2c), i = 1, 2` |

Not yet reviewed by a second reader.

![Card game AI hand rating](../../svg/game-rules/card-game-ai-hand-rating.svg)

```mermaid
stateDiagram-v2
    state "Not rated yet" as s0
    state "0" as s1
    state "1" as s2
    state "2" as s3
    state "3" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: evaluate [cards ＜ 5 && dup_groups ≤ 1 && max_group ＜ 2]
    any_state --> s3: evaluate [cards == best_col]
    any_state --> s3: evaluate [round ＜ 6 && cards - best_col ≤ 1 && col_open]
    any_state --> s1: evaluate [cards == 5 && max_group ＜ 2]
    any_state --> s2: evaluate
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not rated yet |  | initial | The AI player has not judged its hand in this game. The stored value before the first evaluation was not read. |  |
| 0 | `0` | normal | Worst rating: a full hand of five cards with no two cards in the same group. The AI folds readily. |  |
| 1 | `1` | normal | Default rating: an ordinary hand with some matching cards. |  |
| 2 | `2` | normal | Strong hand: all cards in one column, or one short of it early in the round with the column still open. |  |
| 3 | `3` | normal | Unformed hand: fewer than five cards and nothing matching yet. The AI almost never folds on it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | evaluate | `cards < 5 && dup_groups <= 1 && max_group < 2` | 3 | The hand is still incomplete and holds no pair, so it is too early to judge. |  |  | `0x004a7c9e` |
| 1 | any state | evaluate | `cards == best_col` | 2 | Every card the player holds lies in the same column of the card table, the strongest pattern this function knows. |  |  | `0x004a7cb7` |
| 2 | any state | evaluate | `round < 6 && cards - best_col <= 1 && col_open` | 2 | Early in the round the player is one card short of a full column and the missing slots can still be won. |  |  | `0x004a7cf3` |
| 3 | any state | evaluate | `cards == 5 && max_group < 2` | 0 | The hand is complete and has no pair at all. |  |  | `0x004a7d08` |
| 4 | any state | evaluate |  | 1 | Anything else counts as an average hand. |  |  | `0x004a7d16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `evaluate` | gm_EvaluateCardGameBoard() | The round sequencer asks the AI players to judge their hands. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cards` | input | int | 3 | 0..5 | Byte +0xb5 of the card game state, the number of cards each player holds so far. |
| `round` | input | int | 1 | 0..11 | Dword +0 of the card game state, the round sequencer state. |
| `dup_groups` | input | int | 0 | 0..6 | Number of the 6 groups of 4 slots in which the player holds more than one slot. |
| `max_group` | input | int | 1 | 0..4 | Largest slot count of the player in one group. |
| `best_col` | input | int | 1 | 0..6 | Largest slot count of the player in one of the 4 columns of 6 slots. |
| `col_open` | input | bool | 0 |  | Every slot of that column is held by the player or has a nonzero dword +0x0c. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_EvaluateCardGameBoard` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004a7be0` | [`gm_EvaluateCardGameBoard.c`](../../../../src/Develop/DieGildeAddOn/game/gm_EvaluateCardGameBoard.c) |

## Notes

- Read from GoldTL 0x004a7be0 (C status SIZE_MISMATCH in all three editions). The card table is at 0x01007ce0, 16 bytes per slot, holder index at +8.
- The meaning of groups and columns as rank and suit is not confirmed by this function. The words pair and strong in the docs follow from how ai_EvaluateCardGameFold treats each rating.
- card-game-round calls this function in states 1, 3, 4 and 8. That file belongs to another author and does not link here.

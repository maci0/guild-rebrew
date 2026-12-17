# AI card swap in the tavern card game

Generated from [`data/ai/ai-card-game-turn.json`](../../data/ai/ai-card-game-turn.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

ai_PlayCardGameTurn plays the swap step for both seats of the tavern card game (step 6 of card-game-round). It counts how many cards of each rank and suit a seat holds on the 6 by 4 board and, depending on the seat's strategy (0 to 3), replaces the first hand card, the second, or none.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-card-game-turn)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 3 | 6 |  |

![AI card swap in the tavern card game](../../svg/ai/ai-card-game-turn.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Evaluating the hand" as s0
    state "Card replaced" as s1
    state "Hand kept" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: turn [strategy == 0]
    any_state --> s1: turn [((strategy == 1 && (pairs == 1 || pairs == 2)) …]
    any_state --> s1: turn [((strategy == 1 && (pairs == 1 || pairs == 2)) …]
    any_state --> s1: turn [strategy == 3 && pairs == 1 && first_fits]
    any_state --> s1: turn [strategy == 3 && pairs == 1 && !second_fits]
    any_state --> s2: turn
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Evaluating the hand |  | initial | The seat's cards are counted by rank and suit. |  |
| Card replaced |  | normal | The player has thrown away a hand card and drawn a new one. gm_ReplaceCardSlot put it in the chosen position. |  |
| Hand kept |  | normal | Both hand cards fit the plan; no card is replaced. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | turn | `strategy == 0` | Card replaced | Strategy 0 replaces a random position (0, 1 or 2). | `move = rnd3` | `gm_RandomMod` `gm_ReplaceCardSlot` | `ai_PlayCardGameTurn.c:74` |
| 1 | any state | turn | `((strategy == 1 && (pairs == 1 \|\| pairs == 2)) \|\| strategy == 2) && !first_fits` | Card replaced | Strategy 1 or 2: the first hand card does not help, it goes. | `move = 0` | `gm_ReplaceCardSlot` | `ai_PlayCardGameTurn.c:78` |
| 2 | any state | turn | `((strategy == 1 && (pairs == 1 \|\| pairs == 2)) \|\| strategy == 2) && !second_fits` | Card replaced | Strategy 1 or 2: the first card helps, the second does not. | `move = 1` | `gm_ReplaceCardSlot` | `ai_PlayCardGameTurn.c:85` |
| 3 | any state | turn | `strategy == 3 && pairs == 1 && first_fits` | Card replaced | Strategy 3 with one pair throws away a card of the pair: the first if it belongs to it. | `move = 0` | `gm_ReplaceCardSlot` | `ai_PlayCardGameTurn.c:115` |
| 4 | any state | turn | `strategy == 3 && pairs == 1 && !second_fits` | Card replaced | Strategy 3 with one pair: neither hand card is in the pair, the second is replaced. | `move = 1` | `gm_ReplaceCardSlot` | `ai_PlayCardGameTurn.c:118` |
| 5 | any state | turn |  | Hand kept | The player is content with both hand cards or its strategy knows no better swap, so no card is replaced and move is -1. | `move = -1` |  | `ai_PlayCardGameTurn.c:124` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `turn` | seat's turn in ai_PlayCardGameTurn() | The function handles one of the two seats. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `strategy` | input | int | 1 | 0 = 0 random, 1 = 1 keep pairs, 2 = 2 keep best suit, 3 = 3 break the pair | Field +0x2c of the seat. |
| `pairs` | input | int | 1 | 0..3 | Number of ranks of which the seat holds more than one card. |
| `first_fits` | input | bool | 0 |  | The first hand card belongs to the seat's best rank (strategies 1 and 3; with two pairs: to one of the two best ranks) or best suit (strategy 2). |
| `second_fits` | input | bool | 1 |  | The same for the second hand card. |
| `rnd3` | input | int | 0 | 0..2 | gm_RandomMod(3). |
| `move` | output | int | -1 |  | Card that was replaced: 0 first, 1 second, 2 as drawn by strategy 0, -1 none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PlayCardGameTurn` | C source | RELOC | GOLDTL `0x004a7900` | [`ai_PlayCardGameTurn.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlayCardGameTurn.c) |

## Notes

- The variable 'move' is not reset between the two seats (ai_PlayCardGameTurn.c:35), so when the second seat decides to keep its hand, the first seat's move is applied to it again. The function is RELOC matched in all editions (GOLD 0x004a77e0, GOLDDETL 0x00495c50). The model handles one seat and does not carry the stale value.
- The suit counting loop overwrites the first four rank counts (ai_PlayCardGameTurn.c:69); the counts are not used afterwards.
- Strategy 3 reads like a deliberately weak player. Whether the strategies map to difficulty or to NPC character was not established.
- The surrounding round is documented in game-rules/card-game-round (state 6, AI turn).

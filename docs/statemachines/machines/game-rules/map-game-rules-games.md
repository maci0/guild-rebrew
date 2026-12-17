# Tavern games

Generated from [`data/game-rules/map-game-rules-games.json`](../../data/game-rules/map-game-rules-games.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md)

Tavern games: the 3 machines of this part of the game and what activates them. The player sits down at a tavern game, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-game-rules-games)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 6 |  |

![Tavern games](../../svg/game-rules/map-game-rules-games.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "Card game round sequencer" as s1
    state "Tavern card game session" as s2
    state "Tavern dice game state" as s3
    [*] --> s0
    s0 --> s1: to-card-game-round
    s1 --> s0: done
    s0 --> s2: to-card-game-session
    s2 --> s0: done
    s0 --> s3: to-dice-game-state
    s3 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| Card game round sequencer |  | normal | Advances one round of the tavern card game. Each call runs the step for the current state and returns a flag word that tells the dialog what to do before the next call. | [Card game round sequencer](card-game-round.md) |
| Tavern card game session |  | normal | Life of one card game in the Wirtshaus (tavern): gm_InitCardGame seats the local player against two random guests and sets the stake, each round takes an ante, and gm_SettleCardGameRound pays the pot to the player on a win. | [Tavern card game session](card-game-session.md) |
| Tavern dice game state |  | normal | Decides whose turn it is and who wins the Wirtshaus (tavern) dice game. Each call of gm_UpdateDiceGameState looks at both sides (dice thrown, status) and moves game field +8 to the next turn or to a result. | [Tavern dice game state](dice-game-state.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-card-game-round |  | Card game round sequencer | The player sits down at a tavern game. |  |  |  |
| 1 | Card game round sequencer | done |  | Rules waiting | Card game round sequencer has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-card-game-session |  | Tavern card game session | The player sits down at a tavern game. |  |  |  |
| 3 | Tavern card game session | done |  | Rules waiting | Tavern card game session has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-dice-game-state |  | Tavern dice game state | The player sits down at a tavern game. |  |  |  |
| 5 | Tavern dice game state | done |  | Rules waiting | Tavern dice game state has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-card-game-round` | Card game round sequencer | The player sits down at a tavern game: Card game round sequencer. |
| `to-card-game-session` | Tavern card game session | The player sits down at a tavern game: Tavern card game session. |
| `to-dice-game-state` | Tavern dice game state | The player sits down at a tavern game: Tavern dice game state. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_StepCardGameRound` | C source | RELOC | GOLDDETL `0x00495950` | [`gm_StepCardGameRound.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StepCardGameRound.c) |
| `gm_InitCardGame` | C source | RELOC | GOLDTL `0x004a6bb0` | [`gm_InitCardGame.c`](../../../../src/Develop/DieGildeAddOn/game/gm_InitCardGame.c) |
| `gm_UpdateDiceGameState` | C source | EXACT | GOLDTL `0x00493000` | [`gm_UpdateDiceGameState.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateDiceGameState.c) |

## Sub-machines

- [Card game round sequencer](card-game-round.md): Advances one round of the tavern card game. Each call runs the step for the current state and returns a flag word that tells the dialog what to do before the next call.
- [Tavern card game session](card-game-session.md): Life of one card game in the Wirtshaus (tavern): gm_InitCardGame seats the local player against two random guests and sets the stake, each round takes an ante, and gm_SettleCardGameRound pays the pot to the player on a win.
- [Tavern dice game state](dice-game-state.md): Decides whose turn it is and who wins the Wirtshaus (tavern) dice game. Each call of gm_UpdateDiceGameState looks at both sides (dice thrown, status) and moves game field +8 to the next turn or to a result.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

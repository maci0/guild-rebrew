# Dice game player stage

Generated from [`data/game-rules/dice-game-player-stage.json`](../../data/game-rules/dice-game-player-stage.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Tavern games](map-game-rules-games.md) / [Tavern dice game state](dice-game-state.md)

Stage of one of the two players in the Wirtshaus (tavern) dice game. gm_ExecuteDiceStage accepts a requested stage only if the pair (current, requested) is one of nine edges in a constant table, then pays the stake, rolls and stores the new stage.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dice-game-player-stage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 14 | `game +0x28 (player entity +0x0c) and game +0x4c (player entity +0x30)` |

Reviewed: a second reader compared every transition with the code.

![Dice game player stage](../../svg/game-rules/dice-game-player-stage.svg)

```mermaid
stateDiagram-v2
    state "0 Not started" as s0
    state "1 First stake and roll" as s1
    state "2 Stake and roll again" as s2
    state "3 Stake, no roll" as s3
    state "4 No stake, no roll" as s4
    [*] --> s0
    s0 --> s1: execute [want == 1]
    s1 --> s2: execute [want == 2]
    s1 --> s3: execute [want == 3]
    s1 --> s4: execute [want == 4]
    s2 --> s2: execute [want == 2]
    s2 --> s3: execute [want == 3]
    s2 --> s4: execute [want == 4]
    s3 --> s3: execute [want == 3]
    s3 --> s4: execute [want == 4]
    s0 --> s0: execute
    s1 --> s1: execute
    s2 --> s2: execute
    s3 --> s3: execute
    s4 --> s4: execute
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not started | `0` | initial | The player has not staked or rolled yet. |  |
| 1 First stake and roll | `1` | normal | The player paid the opening stake and rolled once. |  |
| 2 Stake and roll again | `2` | normal | The player raised and rolled again. This move can be repeated. Button 0x1880 'Raise by %T and throw again'. |  |
| 3 Stake, no roll | `3` | normal | The player paid and stands on the current dice. When both players stand the dice sums are compared. Button 0x1881 'My dice are good - raise by %T'. |  |
| 4 No stake, no roll | `4` | normal | The player has given up. This ends the game for the other side. No table edge leaves stage 4. Button 0x1882 'I quit...'. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not started | execute | `want == 1` | 1 First stake and roll | The player joins the game: the opening stake goes into the pot and the dice are rolled for the first time. Allowed by table edge 0 at 0x006641a0. | `stake_pot += stake0`<br>`ret = 1` | `cm_RequestTransferCurrencyNoKill` `ai_RollWirtshausDice` `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:14` |
| 1 | 1 First stake and roll | execute | `want == 2` | 2 Stake and roll again | The player pays the second stake into the pot and rolls again. Allowed by table edge 1 at 0x006641a8. | `stake_pot += stake1`<br>`ret = 1` | `cm_RequestTransferCurrencyNoKill` `ai_RollWirtshausDice` `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:22` |
| 2 | 1 First stake and roll | execute | `want == 3` | 3 Stake, no roll | The player pays the second stake and keeps the dice as they are. Allowed by table edge 2 at 0x006641b0. | `stake_pot += stake1`<br>`ret = 1` | `cm_RequestTransferCurrencyNoKill` `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:30` |
| 3 | 1 First stake and roll | execute | `want == 4` | 4 No stake, no roll | The player gives up the game without paying or rolling. Allowed by table edge 3 at 0x006641b8. | `ret = 1` | `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:37` |
| 4 | 2 Stake and roll again | execute | `want == 2` | 2 Stake and roll again | The player pays the second stake into the pot and rolls again. Allowed by table edge 4 at 0x006641c0. | `stake_pot += stake1`<br>`ret = 1` | `cm_RequestTransferCurrencyNoKill` `ai_RollWirtshausDice` `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:22` |
| 5 | 2 Stake and roll again | execute | `want == 3` | 3 Stake, no roll | The player pays the second stake and keeps the dice as they are. Allowed by table edge 5 at 0x006641c8. | `stake_pot += stake1`<br>`ret = 1` | `cm_RequestTransferCurrencyNoKill` `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:30` |
| 6 | 2 Stake and roll again | execute | `want == 4` | 4 No stake, no roll | The player gives up the game without paying or rolling. Allowed by table edge 6 at 0x006641d0. | `ret = 1` | `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:37` |
| 7 | 3 Stake, no roll | execute | `want == 3` | 3 Stake, no roll | The player pays the second stake and keeps the dice as they are. Allowed by table edge 7 at 0x006641d8. | `stake_pot += stake1`<br>`ret = 1` | `cm_RequestTransferCurrencyNoKill` `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:30` |
| 8 | 3 Stake, no roll | execute | `want == 4` | 4 No stake, no roll | The player gives up the game without paying or rolling. Allowed by table edge 8 at 0x006641e0. | `ret = 1` | `gm_AdvanceDiceStage` | `gm_ExecuteDiceStage.c:37` |
| 9 | 0 Not started | execute |  | 0 Not started | The requested move is not allowed from this stage, so nothing happens and the caller is told no. | `ret = 0` |  | `gm_ExecuteDiceStage.c:10` |
| 10 | 1 First stake and roll | execute |  | 1 First stake and roll | The requested move is not allowed from this stage, so nothing happens and the caller is told no. | `ret = 0` |  | `gm_ExecuteDiceStage.c:10` |
| 11 | 2 Stake and roll again | execute |  | 2 Stake and roll again | The requested move is not allowed from this stage, so nothing happens and the caller is told no. | `ret = 0` |  | `gm_ExecuteDiceStage.c:10` |
| 12 | 3 Stake, no roll | execute |  | 3 Stake, no roll | The requested move is not allowed from this stage, so nothing happens and the caller is told no. | `ret = 0` |  | `gm_ExecuteDiceStage.c:10` |
| 13 | 4 No stake, no roll | execute |  | 4 No stake, no roll | The requested move is not allowed from this stage, so nothing happens and the caller is told no. | `ret = 0` |  | `gm_ExecuteDiceStage.c:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `execute` | gm_ExecuteDiceStage(game, player, stage) | A player of the dice game makes a move. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `want` | input | int | 1 | 0..5 | Third argument, the move the player or the AI asks for. |
| `stake0` | input | int | 10 | 0..1000 | Game field +0, the opening stake. |
| `stake1` | input | int | 10 | 0..1000 | Game field +4, the stake of each later move. |
| `stake_pot` | internal | int | 0 |  | Game field +0x54 (p[0x15]), the money staked so far. |
| `ret` | output | int | 0 |  | 1 when the move was carried out, 0 when it was refused. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ExecuteDiceStage` | C source | RELOC | GOLDTL `0x00492d60` | [`gm_ExecuteDiceStage.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ExecuteDiceStage.c) |
| `gm_AdvanceDiceStage` | C source | RELOC | GOLDTL `0x00492990` | [`gm_AdvanceDiceStage.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceDiceStage.c) |
| `gm_IsDiceStageValid` | C source | RELOC | GOLDTL `0x00492950` | [`gm_IsDiceStageValid.c`](../../../../src/Develop/DieGildeAddOn/game/gm_IsDiceStageValid.c) |
| `gm_ValidDiceStages` | native disassembly | UNKNOWN | GOLDTL `0x006641a0` | [`gm_IsDiceStageValid.c`](../../../../src/Develop/DieGildeAddOn/game/gm_IsDiceStageValid.c) |

## Notes

- The edge table was read from GoldTL 0x006641a0 as nine pairs of dwords: (0,1) (1,2) (1,3) (1,4) (2,2) (2,3) (2,4) (3,3) (3,4). gm_ValidDiceStages is declared 4 bytes into it.
- When the player's kind byte +2 is 6 the stake is transferred with cm_RequestTransferCurrencyNoKill(-1, player id, 0, stake).
- Stage 3 means standing and stage 4 giving up, as gm_UpdateDiceGameState (GoldTL 0x00493000, EXACT) uses them: a side at stage 4 loses to the other side, a side whose dice sum exceeds 17 loses, and when both sides are at stage 3 the higher sum wins, a tie going to the second player (gm_UpdateDiceGameState.c:47-68). The dialog texts confirm this (game's text data, keys _WS_*): the game is called '17' (0x1876), and d2_ShowWirtshausDialog offers stage 2, 3 and 4 with buttons 0x1880 'Raise by %T and throw again', 0x1881 'My dice are good - raise by %T' and 0x1882 'I quit...' (d2_ShowWirtshausDialog.c:223-242). The stake choice offers 0x187a 'Play for little money', 0x187b 'Risk something' and 0x187c 'Bet the house'; d2_ShowWirtshausRoundResult shows 0x1887 (the player wins the pot) or 0x1888 (the player loses).
- gm_AdvanceDiceStage and gm_ExecuteDiceStage return 0 when the entity is neither of the two players.

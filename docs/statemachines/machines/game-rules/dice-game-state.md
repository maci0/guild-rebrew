# Tavern dice game state

Generated from [`data/game-rules/dice-game-state.json`](../../data/game-rules/dice-game-state.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Tavern games](map-game-rules-games.md)

Decides whose turn it is and who wins the Wirtshaus (tavern) dice game. Each call of gm_UpdateDiceGameState looks at both sides (dice thrown, status) and moves game field +8 to the next turn or to a result.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dice-game-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 14 | `game + 8` |

Reviewed: a second reader compared every transition with the code.

![Tavern dice game state](../../svg/game-rules/dice-game-state.svg)

```mermaid
stateDiagram-v2
    state "1 Opening throw" as s0
    state "2 Evaluate opening throws" as s1
    state "3 Left side to act" as s2
    state "4 Right side to act" as s3
    state "5 Left side wins" as s4
    state "6 Right side wins" as s5
    [*] --> s0
    s0 --> s1: update
    s1 --> s4: update [l_triple ＞ r_triple]
    s1 --> s5: update [r_triple ＞ 0]
    s1 --> s5: update [l_status == 4]
    s1 --> s4: update [r_status == 4]
    s1 --> s2: update
    s2 --> s5: update [left ＞ 17 || l_status == 4]
    s2 --> s5: update [l_status == 3 && r_status == 3 && left ≤ right]
    s2 --> s4: update [l_status == 3 && r_status == 3]
    s2 --> s3: update
    s3 --> s4: update [right ＞ 17 || r_status == 4]
    s3 --> s5: update [l_status == 3 && r_status == 3 && left ≤ right]
    s3 --> s4: update [l_status == 3 && r_status == 3]
    s3 --> s2: update
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 1 Opening throw | `1` | initial | Start of a game. The next call moves on to the evaluation of the opening throws. |  |
| 2 Evaluate opening throws | `2` | normal | Both sides have thrown three dice. A triple can decide the game at once. |  |
| 3 Left side to act | `3` | normal | The left side may throw another die, stand or give up. The child machine holds the stages of one side. | [Dice game player stage](dice-game-player-stage.md) |
| 4 Right side to act | `4` | normal | The right side may throw another die, stand or give up. The child machine holds the stages of one side. | [Dice game player stage](dice-game-player-stage.md) |
| 5 Left side wins | `5` | final | Result state. The function leaves it unchanged. Read as a win of the left side because a higher left triple and a right total above 17 lead here. |  |
| 6 Right side wins | `6` | final | Result state. The function leaves it unchanged. Read as a win of the right side because a right triple and a left total above 17 lead here. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 Opening throw | update |  | 2 Evaluate opening throws | The opening throws are done and get evaluated on the next call. |  |  | `gm_UpdateDiceGameState.c:18` |
| 1 | 2 Evaluate opening throws | update | `l_triple > r_triple` | 5 Left side wins | The left side threw the higher triple and wins outright. |  |  | `gm_UpdateDiceGameState.c:28` |
| 2 | 2 Evaluate opening throws | update | `r_triple > 0` | 6 Right side wins | The right side threw a triple at least as high and wins outright. |  |  | `gm_UpdateDiceGameState.c:32` |
| 3 | 2 Evaluate opening throws | update | `l_status == 4` | 6 Right side wins | The left side is out (status 4), so the right side wins. |  |  | `gm_UpdateDiceGameState.c:36` |
| 4 | 2 Evaluate opening throws | update | `r_status == 4` | 5 Left side wins | The right side is out (status 4), so the left side wins. |  |  | `gm_UpdateDiceGameState.c:40` |
| 5 | 2 Evaluate opening throws | update |  | 3 Left side to act | No triple: play continues with the left side. |  |  | `gm_UpdateDiceGameState.c:40` |
| 6 | 3 Left side to act | update | `left > 17 \|\| l_status == 4` | 6 Right side wins | The left side went above 17 or is out and loses. |  |  | `gm_UpdateDiceGameState.c:50` |
| 7 | 3 Left side to act | update | `l_status == 3 && r_status == 3 && left <= right` | 6 Right side wins | Both sides stand: the right total is at least the left total, so the right side wins ties. |  |  | `gm_UpdateDiceGameState.c:54` |
| 8 | 3 Left side to act | update | `l_status == 3 && r_status == 3` | 5 Left side wins | Both sides stand and the left total is higher. |  |  | `gm_UpdateDiceGameState.c:54` |
| 9 | 3 Left side to act | update |  | 4 Right side to act | The turn passes to the right side. |  |  | `gm_UpdateDiceGameState.c:57` |
| 10 | 4 Right side to act | update | `right > 17 \|\| r_status == 4` | 5 Left side wins | The right side went above 17 or is out and loses. |  |  | `gm_UpdateDiceGameState.c:61` |
| 11 | 4 Right side to act | update | `l_status == 3 && r_status == 3 && left <= right` | 6 Right side wins | Both sides stand: the right side wins with an equal or higher total. |  |  | `gm_UpdateDiceGameState.c:65` |
| 12 | 4 Right side to act | update | `l_status == 3 && r_status == 3` | 5 Left side wins | Both sides stand and the left total is higher. |  |  | `gm_UpdateDiceGameState.c:65` |
| 13 | 4 Right side to act | update |  | 3 Left side to act | The turn passes back to the left side. |  |  | `gm_UpdateDiceGameState.c:68` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | gm_UpdateDiceGameState(game) | The dice dialog calls it after each throw or decision. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `l_triple` | input | int | 0 | 0..18 | Sum of the three left dice if all three are equal, else 0. |
| `r_triple` | input | int | 0 | 0..18 | Sum of the three right dice if all three are equal, else 0. |
| `left` | input | int | 9 | 0..40 | Sum of the dice the left side has thrown (count at +0x10, values from +0x18). |
| `right` | input | int | 9 | 0..40 | Sum of the dice the right side has thrown (count at +0x34, values from +0x3c). |
| `l_status` | input | int | 0 | 0 = not started, 1 = first stake, 2 = raised, 3 = stands, 4 = gave up | Stage of the left side at +0x28, stepped by dice-game-player-stage. This function tests 3 and 4. |
| `r_status` | input | int | 0 | 0 = not started, 1 = first stake, 2 = raised, 3 = stands, 4 = gave up | Stage of the right side at +0x4c, stepped by dice-game-player-stage. This function tests 3 and 4. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateDiceGameState` | C source | EXACT | GOLDTL `0x00493000` | [`gm_UpdateDiceGameState.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateDiceGameState.c) |

## Sub-machines

- [Dice game player stage](dice-game-player-stage.md): Stage of one of the two players in the Wirtshaus (tavern) dice game. gm_ExecuteDiceStage accepts a requested stage only if the pair (current, requested) is one of nine edges in a constant table, then pays the stake, rolls and stores the new stage.

## Notes

- Which side is the player is not visible in this function; left and right follow the field order (+0x10 block, then +0x34 block).
- The status fields are the player stages written by gm_ExecuteDiceStage (see dice-game-player-stage). The names stands and gave up follow from how stages 3 and 4 end the game; no string confirms them.
- Other writers of game + 8, such as gm_AdvanceDiceStage and gm_ExecuteDiceStage, are covered by dice-game-player-stage or lie outside this file set.

# AI move in the Wirtshaus dice game (ai_EvalBlackjackAction)

Generated from [`data/ai/ai-blackjack-action.json`](../../data/ai/ai-blackjack-action.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

Chooses the next stage for an NPC opponent (entity kind 0x0a) in the Wirtshaus (tavern) dice game, where the dice sum should come close to 17. Its current stage selects the rule: before the start it opens, after a roll it rolls again while far from 17 and otherwise gambles or stands, and once standing it stays in. The give-up answer of the standing stage cannot occur in play (see notes).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-blackjack-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![AI move in the Wirtshaus dice game (ai_EvalBlackjackAction)](../../svg/ai/ai-blackjack-action.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not asked" as s0
    state "No decision" as s1
    state "Open the game" as s2
    state "Raise and roll" as s3
    state "Stand" as s4
    state "Give up" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: eval [!is_npc || seat == 0 || mode ＞ 3]
    any_state --> s2: eval [mode == 0]
    any_state --> s3: eval [(mode == 1 || mode == 2) && 17 - total ≥ 6]
    any_state --> s4: eval [(mode == 1 || mode == 2) && total == 17]
    any_state --> s3: eval [(mode == 1 || mode == 2) && lucky]
    any_state --> s4: eval [mode == 1 || mode == 2]
    any_state --> s4: eval [mode3_stand]
    any_state --> s5: eval
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not asked |  | initial | The NPC has not been asked in this round. |  |
| No decision |  | normal | The player is not an NPC of this game or has already given up. |  |
| Open the game |  | normal | The NPC pays the opening stake and rolls three dice. |  |
| Raise and roll |  | normal | The NPC pays the second stake and rolls one more die. |  |
| Stand |  | normal | The NPC pays the second stake but keeps its dice as they are. |  |
| Give up |  | normal | The NPC pays nothing more and loses the game to the other side. Unreachable in play: the standing test only gets here when (sum + seat) / 17 - 3.5 * opposing dice exceeds 6 - c, which needs c above 5, and c is always 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | eval | `!is_npc \|\| seat == 0 \|\| mode > 3` | No decision | Only tavern NPCs (kind 0x0a) seated in this game are played by this routine. | `ret = 0`<br>returns `0` |  | `0x00492e5c` |
| 1 | any state | eval | `mode == 0` | Open the game | The game has not started for this seat: the NPC opens. | `ret = 1`<br>returns `1` |  | `0x00492ee9` |
| 2 | any state | eval | `(mode == 1 \|\| mode == 2) && 17 - total >= 6` | Raise and roll | After a roll: with 11 or less one more die cannot push the sum above 17. | `ret = 2`<br>returns `2` |  | `0x00492f05` |
| 3 | any state | eval | `(mode == 1 \|\| mode == 2) && total == 17` | Stand | After a roll: exactly 17, the best sum. | `ret = 3`<br>returns `3` |  | `0x00492f15` |
| 4 | any state | eval | `(mode == 1 \|\| mode == 2) && lucky` | Raise and roll | After a roll: close to 17, the NPC gambles. The chance is (17 - total) / 6 * (1 + 0.25 * (1 - 0.2 * c)) with c the seat word at +0x14 or +0x38; c is always 0 in the tavern dialog, so the chance is 1.25 * (17 - total) / 6. | `ret = 2`<br>returns `2` | `gm_RandomFloat01` | `0x00492f5d` |
| 5 | any state | eval | `mode == 1 \|\| mode == 2` | Stand | After a roll: the NPC does not gamble and stands. | `ret = 3`<br>returns `3` | `gm_RandomFloat01` | `0x00492fce` |
| 6 | any state | eval | `mode3_stand` | Stand | Already standing: (sum + seat) / 17 reaches 1, or 6 - c is at least (sum + seat) / 17 - 3.5 * opposing dice (c = 0 in the tavern dialog), so the NPC stays in. | `ret = 3`<br>returns `3` |  | `0x00492f8e` |
| 7 | any state | eval |  | Give up | Already standing and (sum + seat) / 17 - 3.5 * opposing dice is above 6 - c. The first test already returned 3 for (sum + seat) / 17 >= 1, so the left side is below 1 here and this branch would need c above 5; with c always 0 the NPC never gives up. | `ret = 4`<br>returns `4` |  | `0x00492fda` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `eval` | ai_EvalBlackjackAction(state, player) | The game asks the NPC for its move. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_npc` | input | bool | 1 |  | The player's kind byte is 0x0a. |
| `seat` | input | int | 1 | 0..2 | Which seat the player holds: 1 first, 2 second, 0 not in this game. |
| `mode` | input | int | 1 | 0 = 0 not started, 1 = 1 opened, 2 = 2 raised, 3 = 3 standing, 4 = 4 gave up | Current dice stage of the seat (+0x28 or +0x4c of the game state), the value gm_AdvanceDiceStage writes. |
| `total` | input | int | 12 | 0..30 | Sum of the player's dice. |
| `lucky` | input | bool | 0 |  | After a roll: the random draw fell below the threshold. |
| `mode3_stand` | input | bool | 1 |  | Standing: the float comparison chose answer 3. |
| `ret` | output | int | 0 | 0 = 0 no decision, 1 = 1 open, 2 = 2 raise and roll, 3 = 3 stand, 4 = 4 give up | Stage the NPC asks for, passed on to gm_ExecuteDiceStage. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_EvalBlackjackAction` | native disassembly | NEAR_MATCHING | GOLDTL `0x00492e50` | [`ai_EvalBlackjackAction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_EvalBlackjackAction.c) |

## Notes

- NEAR_MATCHING in all editions (GOLD 0x00493880, GOLDTL 0x00492e50, GOLDDETL 0x00481d00). Confirmed natively: kind test 0x0a, the two seat tests (+0x0c, +0x30), the field offsets per seat, the jump table at 0x00492ff0 (stage 0, stages 1 and 2 shared, stage 3) and the constants returned.
- Float formulas checked in GOLDTL: stages 1 and 2 build ((1.0 - c * 0.2) * 0.25 + 1.0) * ((17 - total) * 0.16666667) from the constants at 0x6628a0 (1.0), 0x6629d0 (0.2), 0x6628bc (0.25) and 0x664304 (1/6) (0x00492f1f..0x00492f47), and the test ah,5 / jp at 0x00492f56 returns 3 when the random draw is at least that value, 2 when it is below. Stage 3 compares (sum + seat) * 0x664300 (1/17) with 1.0 (C0 test at 0x00492f83, 3 when not below) and then (sum + seat) / 17 - opposing dice * 0x6642fc (3.5) against 6 - c (test ah,0x41 / jp at 0x00492fc5, 4 when greater, else 3). Seat is 0 for the first and 1 for the second seat. All senses agree with the C body.
- The reconstruction calls this blackjack, cards and strategy. It is the dice game: the callers d2_ShowWirtshausDialog.c:360 and 466 pass the answer to gm_ExecuteDiceStage as the next stage, and the 'strategy mode' is the stage field of the seat. See dice-game-player-stage and dice-game-state.
- The seat words at +0x14 and +0x38 (read masked to a byte) have no writer in the client. The game record is a local of d2_ShowWirtshausDialog, cleared from +4 to +0x57 at its start (d2_ShowWirtshausDialog.c:122, rep stosd of 0x15 dwords at GOLDTL 0x005a146e). The dialog native code stores only to other fields of it, and none of gm_ExecuteDiceStage, gm_AdvanceDiceStage, ai_RollWirtshausDice (GOLDTL 0x004929e0, native checked), gm_UpdateDiceGameState or d2_ShowWirtshausDiceStep writes +0x14 or +0x38. So c is 0 in every game: the gamble factor is 1.25 and the stage 3 bound is 6. What the original authors meant the field to count is not visible.
- A negative difference (total above 17) also reaches the gamble branch after a roll.
- Stage 3 always answers 3 in play: the second comparison (0x00492fc1, 4 only when (sum + seat) / 17 - 3.5 * opposing dice > 6 - c) is reached only with (sum + seat) / 17 below 1, so with c = 0 its left side never exceeds 6.

# AI dice roll in the Wirtshaus dice game

Generated from [`data/ai/ai-wirtshaus-dice.json`](../../data/ai/ai-wirtshaus-dice.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

ai_RollWirtshausDice produces the dice of a computer player in the tavern dice game. The opening call rolls three dice from a table chosen by the player's skill 2 (five tiers) and may improve them by a bonus of 1 to 3 points. Each later call adds one die and nudges it up or down by one, depending on the sum so far and the player's skill 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-wirtshaus-dice)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 7 | `dice count byte of the seat (game +0x10 / +0x34)` |

Reviewed: a second reader compared every transition with the code.

![AI dice roll in the Wirtshaus dice game](../../svg/ai/ai-wirtshaus-dice.svg)

```mermaid
stateDiagram-v2
    state "No dice yet" as s0
    state "Three dice on the table" as s1
    state "Extra dice taken" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: roll [initial && (triple || bonus == 0)]
    any_state --> s1: roll [initial && style == 0]
    any_state --> s1: roll [initial && style == 1]
    any_state --> s1: roll [initial]
    any_state --> s2: roll [sum_band ＜ 0]
    any_state --> s2: roll [sum_band ＞ 0]
    any_state --> s2: roll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No dice yet |  | initial | The player has not rolled in this game. |  |
| Three dice on the table |  | normal | The opening roll is done. The player may ask for more dice. |  |
| Extra dice taken |  | normal | The player holds more than three dice. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | roll | `initial && (triple \|\| bonus == 0)` | Three dice on the table | A triple cannot be improved, and without bonus nothing is changed. | `dice = 3`<br>`adjust = 0` | `gm_GetEntitySkill` `gm_RandomMod` `gm_RandomFloat01` | `0x00492b93` |
| 1 | any state | roll | `initial && style == 0` | Three dice on the table | Style 0: the bonus is spread, one point per die from the left, each die capped at 6. | `dice = 3`<br>`adjust = bonus` | `gm_GetEntitySkill` `gm_RandomFloat01` | `0x00492ba7` |
| 2 | any state | roll | `initial && style == 1` | Three dice on the table | Style 1: the whole bonus goes on the lowest die, capped at 6. | `dice = 3`<br>`adjust = bonus` | `gm_GetEntitySkill` `gm_RandomFloat01` | `0x00492bcf` |
| 3 | any state | roll | `initial` | Three dice on the table | Style 2: the whole bonus goes on a random die, capped at 6. | `dice = 3`<br>`adjust = bonus` | `gm_GetEntitySkill` `gm_RandomMod` `gm_RandomFloat01` | `0x00492c15` |
| 4 | any state | roll | `sum_band < 0` | Extra dice taken | The sum is already high: the extra die is pushed one lower (minimum 1). | `dice++`<br>`adjust = -1` | `gm_GetEntitySkill` `gm_RandomFloat01` | `0x00492c80` |
| 5 | any state | roll | `sum_band > 0` | Extra dice taken | The sum is low: the extra die is pushed one higher (maximum 6). | `dice++`<br>`adjust = 1` | `gm_GetEntitySkill` `gm_RandomFloat01` | `0x00492cbe` |
| 6 | any state | roll |  | Extra dice taken | In between the nudge is random: one down, none, or one up. | `dice++`<br>`adjust = rnd3 - 1` | `gm_GetEntitySkill` `gm_RandomMod` `gm_RandomFloat01` | `0x00492cc9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `roll` | ai_RollWirtshausDice(game, player, initial) | gm_ExecuteDiceStage asks the AI player to roll. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `initial` | input | bool | 1 |  | Third argument: 1 for the opening roll. |
| `bonus` | input | int | 0 | 0..3 | Bonus points drawn for the opening roll (0..3). Skill above 0.8888 gives 2 or rarely 3, above 0.5555 gives 1 or rarely 2, otherwise 0 or sometimes 1. |
| `triple` | input | bool | 0 |  | The three opening dice are equal. |
| `style` | input | int | 0 | 0 = 0 spread over dice, 1 = 1 raise lowest die, 2 = 2 raise a random die | gm_RandomMod(3) drawn at the start of the opening roll. |
| `sum_band` | input | int | 0 | -1..1 | Later rolls: -1 when the sum is above the skill dependent upper bound (12, 13 or 14), 1 when below the lower bound (6, 5 or 4), 0 in between. |
| `rnd3` | input | int | 1 | 0..2 | gm_RandomMod(3) for the in between case. |
| `dice` | internal | int | 0 | 0..8 | Number of dice the player holds (byte +0x10 or +0x34 of the game). |
| `adjust` | output | int | 0 |  | Offset applied to the extra die, or bonus points applied to the opening roll. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RollWirtshausDice` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004929e0` | [`ai_RollWirtshausDice.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c) |

## Notes

- SIZE_MISMATCH in all editions (GOLD 0x00493410, GOLDTL 0x004929e0, GOLDDETL 0x00481890). The GOLDTL disassembly confirms the two seat tests, the skill tier cap at 4, the three table lookups of the opening roll, the triple test, the three bonus styles and the sum bounds 12/6, 13/5, 14/4.
- Skill thresholds and odds checked in GOLDTL: skill 2 is compared with the floats 0x6642f8 (0.8888), 0x6642f4 (0.5555) and 0x6642f0 (0.3333) and skill 0 with the doubles 0x664180 (0.66) and 0x6642e8 (0.44); each test (and eax,0x4100 / jne at 0x00492a78, 0x00492aa2, 0x00492acc, 0x00492c79, 0x00492c9b) takes the branch when skill is strictly greater. The bonus draws are gm_RandomMod(0x10) == 0 for 3 or 2 (0x00492a7f) and 2 or 1 (0x00492aa9), and gm_RandomMod(4) or gm_RandomMod(8) == 0 for 1 (0x00492ad3, 0x00492ad7). The skill tier is (int)(skill 2 * 100.0) / 20 capped at 4 (0x00492a1b..0x00492a45). All agree with the C body.
- Each die is the first face whose cumulative bound in the row for the skill tier is at least the random draw (test ah,0x41 / jnp at 0x00492b13). The table at GOLDTL 0x006641e8 holds, per tier, the chances of faces 1 to 6: tier 0 0.200 0.179 0.166 0.167 0.189 0.100; tier 1 0.190 0.166 0.166 0.168 0.177 0.133; tier 2 0.168 0.166 0.166 0.168 0.177 0.156; tier 3 0.146 0.165 0.178 0.155 0.178 0.178; tier 4 0.123 0.176 0.167 0.155 0.189 0.189. Higher skill moves weight from face 1 to face 6. Raw rows: 0.2/0.3787/0.5444/0.711/0.8999/1.0, 0.19/0.3565/0.5222/0.6898/0.8666/1.0, 0.1678/0.3343/0.5/0.6676/0.8444/1.0, 0.1456/0.311/0.4888/0.6442/0.8222/1.0, 0.1234/0.2998/0.4666/0.622/0.8111/1.0.
- Which sum the dice game rewards (high or target value) is defined by game-rules/dice-game-state; the nudges aim at the middle range.
- If the player is neither seat of the game the function writes through the player pointer itself (ai_RollWirtshausDice.c:35).

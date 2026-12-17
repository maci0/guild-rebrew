# Computer players overview

Generated from [`data/ai/ai-overview.json`](../../data/ai/ai-overview.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md)

How computer controlled characters and workshop masters decide what to do: turn scheduling, drives, the choice of a method, production and trade planning, law proposals and the moves in the tavern games.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 11 | 20 |  |

![Computer players overview](../../svg/ai/ai-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Character not being processed" as s0
    state "AI Meister trade pass" as s1
    state "AI card swap in the tavern card game" as s2
    state "AI decision∶ choose and run one method" as s3
    state "AI dice roll in the Wirtshaus dice game" as s4
    state "AI entity drive selection" as s5
    state "AI entity turn scheduler" as s6
    state "AI move in the Wirtshaus dice game" as s7
    state "AI proposal for the tax rate laws 9 and 10" as s8
    state "Meister production planning pass" as s9
    state "Upkeep pass of a service master" as s10
    [*] --> s0
    s0 --> s1: to-ai-meister-trade
    s1 --> s0: done
    s0 --> s2: to-ai-card-game-turn
    s2 --> s0: done
    s0 --> s3: to-ai-decision-cycle
    s3 --> s0: done
    s0 --> s4: to-ai-wirtshaus-dice
    s4 --> s0: done
    s0 --> s5: to-ai-entity-drives
    s5 --> s0: done
    s0 --> s6: to-ai-entity-turn-scheduler
    s6 --> s0: done
    s0 --> s7: to-ai-blackjack-action
    s7 --> s0: done
    s0 --> s8: to-ai-law-rate-proposal
    s8 --> s0: done
    s0 --> s9: to-ai-master-production
    s9 --> s0: done
    s0 --> s10: to-ai-meister-upkeep
    s10 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Character not being processed |  | initial | No computer controlled character is taking its turn. |  |
| AI Meister trade pass |  | normal | Trade logic of the AI Meister (workshop master) of one building. ai_MeisterTrade stages surplus goods for sale, runs a pricing pass once per odd game hour, then walks the building's trade carts: it empties each cart, loads goods to sell, lists up to three purchases and sends a kind 0x0b trade message. | [AI Meister trade pass](ai-meister-trade.md) |
| AI card swap in the tavern card game |  | normal | ai_PlayCardGameTurn plays the swap step for both seats of the tavern card game (step 6 of card-game-round). | [AI card swap in the tavern card game](ai-card-game-turn.md) |
| AI decision: choose and run one method |  | normal | How a computer controlled character picks its next deed. It lists the people it can act on, lets every registered method (Methode, one of 72 AI actions) score itself against the character's drives, stores the winner with its two order records, and runs it. | [AI decision: choose and run one method](ai-decision-cycle.md) |
| AI dice roll in the Wirtshaus dice game |  | normal | ai_RollWirtshausDice produces the dice of a computer player in the tavern dice game. The opening call rolls three dice from a table chosen by the player's skill 2 (five tiers) and may improve them by a bonus of 1 to 3 points. | [AI dice roll in the Wirtshaus dice game](ai-wirtshaus-dice.md) |
| AI entity drive selection |  | normal | Each entity has 13 drives (desires) with a score that grows by its increment and decays by its damping every tick, limited to 0..1000. | [AI entity drive selection](ai-entity-drives.md) |
| AI entity turn scheduler |  | normal | Spreads the computer players' decision turns over game time. Each game tick it converts the elapsed game minutes into a number of entity slots to visit (12.8 per minute, so all 768 slots in one hour) and continues round robin from the saved cursor. | [AI entity turn scheduler](ai-entity-turn-scheduler.md) |
| AI move in the Wirtshaus dice game |  | normal | Chooses the next stage for an NPC opponent (entity kind 0x0a) in the Wirtshaus (tavern) dice game, where the dice sum should come close to 17. | [AI move in the Wirtshaus dice game (ai_EvalBlackjackAction)](ai-blackjack-action.md) |
| AI proposal for the tax rate laws 9 and 10 |  | normal | ai_EvaluateLaw0x09 and ai_EvaluateLaw0x0a let an AI office holder decide whether a tax rate should be changed. | [AI proposal for the tax rate laws 9 and 10](ai-law-rate-proposal.md) |
| Meister production planning pass |  | normal | One production planning pass of an AI Meister (workshop master), run from ai_EvaluateMeister. | [Meister production planning pass](ai-master-production.md) |
| Upkeep pass of a service master |  | normal | The fixed order of housekeeping a workshop master (Meister) of the guard house, thieves' den or robber camp runs each time ai_EvaluateMeister visits its building: stock taking, supply planning, trade, staff, upgrades, upkeep purchases, worker training, and finally the duty specific to the trade. | [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Character not being processed | to-ai-meister-trade |  | AI Meister trade pass | The workshop master gets his turn to buy and sell goods. |  |  |  |
| 1 | AI Meister trade pass | done |  | Character not being processed | AI Meister trade pass has finished its step and control returns to the caller. |  |  |  |
| 2 | Character not being processed | to-ai-card-game-turn |  | AI card swap in the tavern card game | A computer opponent has to swap cards at the tavern table. |  |  |  |
| 3 | AI card swap in the tavern card game | done |  | Character not being processed | AI card swap in the tavern card game has finished its step and control returns to the caller. |  |  |  |
| 4 | Character not being processed | to-ai-decision-cycle |  | AI decision: choose and run one method | The turn scheduler reaches a computer controlled character. |  |  |  |
| 5 | AI decision: choose and run one method | done |  | Character not being processed | AI decision: choose and run one method has finished its step and control returns to the caller. |  |  |  |
| 6 | Character not being processed | to-ai-wirtshaus-dice |  | AI dice roll in the Wirtshaus dice game | A computer opponent has to roll in the tavern dice game. |  |  |  |
| 7 | AI dice roll in the Wirtshaus dice game | done |  | Character not being processed | AI dice roll in the Wirtshaus dice game has finished its step and control returns to the caller. |  |  |  |
| 8 | Character not being processed | to-ai-entity-drives |  | AI entity drive selection | The drives of a character grow or fade, or the strongest one is asked for. |  |  |  |
| 9 | AI entity drive selection | done |  | Character not being processed | AI entity drive selection has finished its step and control returns to the caller. |  |  |  |
| 10 | Character not being processed | to-ai-entity-turn-scheduler |  | AI entity turn scheduler | Game time has passed and the next characters are due. |  |  |  |
| 11 | AI entity turn scheduler | done |  | Character not being processed | AI entity turn scheduler has finished its step and control returns to the caller. |  |  |  |
| 12 | Character not being processed | to-ai-blackjack-action |  | AI move in the Wirtshaus dice game | A computer opponent has to draw or stop in the tavern game to 17. |  |  |  |
| 13 | AI move in the Wirtshaus dice game | done |  | Character not being processed | AI move in the Wirtshaus dice game has finished its step and control returns to the caller. |  |  |  |
| 14 | Character not being processed | to-ai-law-rate-proposal |  | AI proposal for the tax rate laws 9 and 10 | A computer controlled office holder checks a law with a number in it. |  |  |  |
| 15 | AI proposal for the tax rate laws 9 and 10 | done |  | Character not being processed | AI proposal for the tax rate laws 9 and 10 has finished its step and control returns to the caller. |  |  |  |
| 16 | Character not being processed | to-ai-master-production |  | Meister production planning pass | The workshop master plans what the workshop produces next. |  |  |  |
| 17 | Meister production planning pass | done |  | Character not being processed | Meister production planning pass has finished its step and control returns to the caller. |  |  |  |
| 18 | Character not being processed | to-ai-meister-upkeep |  | Upkeep pass of a service master | The master of a guard house, thieves den or robber camp looks after the building. |  |  |  |
| 19 | Upkeep pass of a service master | done |  | Character not being processed | Upkeep pass of a service master has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ai-meister-trade` | AI Meister trade pass | The workshop master gets his turn to buy and sell goods: AI Meister trade pass. |
| `to-ai-card-game-turn` | AI card swap in the tavern card game | A computer opponent has to swap cards at the tavern table: AI card swap in the tavern card game. |
| `to-ai-decision-cycle` | AI decision: choose and run one method | The turn scheduler reaches a computer controlled character: AI decision: choose and run one method. |
| `to-ai-wirtshaus-dice` | AI dice roll in the Wirtshaus dice game | A computer opponent has to roll in the tavern dice game: AI dice roll in the Wirtshaus dice game. |
| `to-ai-entity-drives` | AI entity drive selection | The drives of a character grow or fade, or the strongest one is asked for: AI entity drive selection. |
| `to-ai-entity-turn-scheduler` | AI entity turn scheduler | Game time has passed and the next characters are due: AI entity turn scheduler. |
| `to-ai-blackjack-action` | AI move in the Wirtshaus dice game | A computer opponent has to draw or stop in the tavern game to 17: AI move in the Wirtshaus dice game (ai_EvalBlackjackAction). |
| `to-ai-law-rate-proposal` | AI proposal for the tax rate laws 9 and 10 | A computer controlled office holder checks a law with a number in it: AI proposal for the tax rate laws 9 and 10. |
| `to-ai-master-production` | Meister production planning pass | The workshop master plans what the workshop produces next: Meister production planning pass. |
| `to-ai-meister-upkeep` | Upkeep pass of a service master | The master of a guard house, thieves den or robber camp looks after the building: Upkeep pass of a service master (Wache, Diebe, Raeuber). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTrade` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00489a70` | [`ai_MeisterTrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c) |
| `ai_PlayCardGameTurn` | C source | RELOC | GOLDTL `0x004a7900` | [`ai_PlayCardGameTurn.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlayCardGameTurn.c) |
| `ai_UpdateEntityTurn` | C source | RELOC | GOLDTL `0x0047d810` | [`ai_UpdateEntityTurn.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateEntityTurn.c) |
| `ai_RollWirtshausDice` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004929e0` | [`ai_RollWirtshausDice.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c) |
| `ai_UpdateEntityDrives` | C source | RELOC | GOLDTL `0x0047cf60` | [`ai_UpdateEntityDrives.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateEntityDrives.c) |
| `ai_StepEntityTurns` | C source | RELOC | GOLDTL `0x0047da10` | [`ai_StepEntityTurns.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StepEntityTurns.c) |
| `ai_EvalBlackjackAction` | native disassembly | NEAR_MATCHING | GOLDTL `0x00492e50` | [`ai_EvalBlackjackAction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_EvalBlackjackAction.c) |
| `ai_EvaluateLaw0x09` | C source | RELOC | GOLDTL `0x00490c90` | [`ai_EvaluateLaw0x09.c`](../../../../src/Develop/DieGildeAddOn/game/ai_EvaluateLaw0x09.c) |
| `ai_EvaluateMeister` | C source | RELOC | GOLDTL `0x0047de50` | [`ai_EvaluateMeister.c`](../../../../src/Develop/DieGildeAddOn/game/ai_EvaluateMeister.c) |
| `ai_CalcMeisterWache` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00480330` | [`ai_CalcMeisterWache.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CalcMeisterWache.c) |

## Sub-machines

- [AI card swap in the tavern card game](ai-card-game-turn.md): ai_PlayCardGameTurn plays the swap step for both seats of the tavern card game (step 6 of card-game-round). It counts how many cards of each rank and suit a seat holds on the 6 by 4 board and, depending on the seat's strategy (0 to 3), replaces the first hand card, the second, or none.
- [AI decision: choose and run one method](ai-decision-cycle.md): How a computer controlled character picks its next deed. It lists the people it can act on, lets every registered method (Methode, one of 72 AI actions) score itself against the character's drives, stores the winner with its two order records, and runs it. This is the decision half of an entity turn; scheduling, hiring and the feud update are in ai-entity-turn-scheduler and ai-entity-turn.
- [AI dice roll in the Wirtshaus dice game](ai-wirtshaus-dice.md): ai_RollWirtshausDice produces the dice of a computer player in the tavern dice game. The opening call rolls three dice from a table chosen by the player's skill 2 (five tiers) and may improve them by a bonus of 1 to 3 points. Each later call adds one die and nudges it up or down by one, depending on the sum so far and the player's skill 0.
- [AI entity drive selection](ai-entity-drives.md): Each entity has 13 drives (desires) with a score that grows by its increment and decays by its damping every tick, limited to 0..1000. The current drive keeps the focus until another drive scores at least as high as the current one weighted by a factor that falls from 2.0 towards 0 while the focus lasts.
- [AI entity turn scheduler](ai-entity-turn-scheduler.md): Spreads the computer players' decision turns over game time. Each game tick it converts the elapsed game minutes into a number of entity slots to visit (12.8 per minute, so all 768 slots in one hour) and continues round robin from the saved cursor. It runs between hour 6 and hour 22 only.
- [AI Meister trade pass](ai-meister-trade.md): Trade logic of the AI Meister (workshop master) of one building. ai_MeisterTrade stages surplus goods for sale, runs a pricing pass once per odd game hour, then walks the building's trade carts: it empties each cart, loads goods to sell, lists up to three purchases and sends a kind 0x0b trade message. The Lager (warehouse) master uses ai_MeisterTradeFernEinkauf or ai_RebalanceCityStock instead, and ai_BuyStallGoods handles building upkeep purchases.
- [AI move in the Wirtshaus dice game (ai_EvalBlackjackAction)](ai-blackjack-action.md): Chooses the next stage for an NPC opponent (entity kind 0x0a) in the Wirtshaus (tavern) dice game, where the dice sum should come close to 17. Its current stage selects the rule: before the start it opens, after a roll it rolls again while far from 17 and otherwise gambles or stands, and once standing it stays in. The give-up answer of the standing stage cannot occur in play (see notes).
- [AI proposal for the tax rate laws 9 and 10](ai-law-rate-proposal.md): ai_EvaluateLaw0x09 and ai_EvaluateLaw0x0a let an AI office holder decide whether a tax rate should be changed. A target value is placed at 22, 44 or 66 percent of the law's allowed range depending on how developed the town's buildings are, shifted by the character's class and raised when the town treasury is short of the office salaries. A new value is proposed only when the current one is more than 3 away from the target.
- [Meister production planning pass](ai-master-production.md): One production planning pass of an AI Meister (workshop master), run from ai_EvaluateMeister. The pass rebuilds the goods plan table, chooses a product, plans its ingredients, removes marks that cannot run, counts workers and tasks, dispatches worker actions and ends with the trade pass. Graveyards use ai_PlanMasterProduction, raw material buildings use ai_RunResourceMaster; the other workshops run one of three functions with their own machines.
- [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md): The fixed order of housekeeping a workshop master (Meister) of the guard house, thieves' den or robber camp runs each time ai_EvaluateMeister visits its building: stock taking, supply planning, trade, staff, upgrades, upkeep purchases, worker training, and finally the duty specific to the trade. The order was read from the native call sequence of ai_CalcMeisterWache.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

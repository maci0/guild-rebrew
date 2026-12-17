# People and dynasties

Generated from [`data/game-rules/map-game-rules-people.json`](../../data/game-rules/map-game-rules-people.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md)

People and dynasties: the 12 machines of this part of the game and what activates them. A fact about a person changes, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-game-rules-people)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 13 | 24 |  |

![People and dynasties](../../svg/game-rules/map-game-rules-people.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "Alliance command dispatch" as s1
    state "Character entity creation" as s2
    state "Character flag +0x1b4 bit 0∶ master" as s3
    state "Character kind changes" as s4
    state "Entity defect levels" as s5
    state "Historical entry cursor" as s6
    state "Insult action" as s7
    state "Intimidation action" as s8
    state "Meisterpruefung trigger" as s9
    state "Richest person cache" as s10
    state "Special object use dispatcher" as s11
    state "Title rank advance" as s12
    [*] --> s0
    s0 --> s1: to-alliance-command-dispatch
    s1 --> s0: done
    s0 --> s2: to-character-entity-create
    s2 --> s0: done
    s0 --> s3: to-character-script-flag
    s3 --> s0: done
    s0 --> s4: to-entity-kind-lifecycle
    s4 --> s0: done
    s0 --> s5: to-entity-defect-flags
    s5 --> s0: done
    s0 --> s6: to-historical-entry-cursor
    s6 --> s0: done
    s0 --> s7: to-duel-challenge-action
    s7 --> s0: done
    s0 --> s8: to-intimidation-action
    s8 --> s0: done
    s0 --> s9: to-meisterpruefung-trigger
    s9 --> s0: done
    s0 --> s10: to-richest-person-cache
    s10 --> s0: done
    s0 --> s11: to-special-object-use
    s11 --> s0: done
    s0 --> s12: to-title-rank-advance
    s12 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| Alliance command dispatch |  | normal | gm_HandleAllianceCommand reacts to five commands about a Stammtisch (regulars' table) of up to four persons attached to a building; the repository calls the group an alliance. | [Alliance command dispatch](alliance-command-dispatch.md) |
| Character entity creation |  | normal | gm_CreateCharacterEntity (Gold) claims one of the 768 entity slots and fills a new character. Preset characters and rulers take short paths. Everyone else is built from the parents when both exist, otherwise as a founder with a new family id. | [Character entity creation](character-entity-create.md) |
| Character flag +0x1b4 bit 0: master |  | normal | Bit 0 of the character flag word at +0x1b4 (the bit he_SetEntityScriptFlag writes). | [Character flag +0x1b4 bit 0: master active, assistant idling](character-script-flag.md) |
| Character kind changes |  | normal | The kind byte at character +2 says what a person is: human player, computer dynasty, ordinary citizen, newborn. | [Character kind changes](entity-kind-lifecycle.md) |
| Entity defect levels |  | normal | Four bit fields in the dword at +0x2c of a person hold the levels of four illnesses (modes 2 to 5: Dysentery, Pneumonia, Cough, Hair Loss). gm_ApplyRandomEntityDefect picks one that is still zero, gives it a random level and takes level times the mode's health factor off health (15 for mode 2, 20 for mode 3, 10 for mode 4, 0 for mode 5, so Hair Loss costs no health). gm_GetEntitySkill reads the levels as skill penalties. | [Entity defect levels](entity-defect-flags.md) |
| Historical entry cursor |  | normal | Two cursors walk the lists of historical office holders and historical rulers. Each time amt_InitRulerEntity creates such a person the matching cursor moves on: the pending id becomes the current one and the following list entry becomes pending. | [Historical entry cursor](historical-entry-cursor.md) |
| Insult action |  | normal | gm_RunDuelChallengeAction insults a person, which may lead to a duel. AI persons send the insult (action 0x47, HE_BELEIDIGUNG) at once, human players pick an opponent and continue in d2_ShowDuelChallengeDialog. | [Insult action (Beleidigung, may lead to a duel)](duel-challenge-action.md) |
| Intimidation action |  | normal | gm_RunIntimidationAction starts an intimidation of another person. AI persons send action 0x4b, HE_FURCHT_EINFLOESSEN (instill fear), at once, human players pick a victim and continue in d2_ShowIntimidationDialog. | [Intimidation action](intimidation-action.md) |
| Meisterpruefung trigger |  | normal | In the hourly character update gm_UpdateEntityAgingAndTraining lets craftsmen outside the dynasties (kinds below 10 other than 6 and 7) rise in their trade: when the training time for the next grade is complete and no exam is running, it starts action 0x24, the Meisterpruefung (master craftsman exam), at a cost of 4 action points. | [Meisterpruefung (master exam) trigger](meisterpruefung-trigger.md) |
| Richest person cache |  | normal | gm_FindRichestEntity keeps the richest living person in a cached record pointer with the year it was computed and that person's wealth. | [Richest person cache](richest-person-cache.md) |
| Special object use dispatcher |  | normal | Runs one use of a special object (potions, gifts, tools of mischief). gm_UseSpecialObject looks the object id up in gm_SpecialObjectOffers, refuses it when the user already carries one of the entry's blocking flags, calls the entry's effect handler and, when the effect succeeds, sets the entry's flags on the user, starts the reuse timer or consumes the object, records the entry's crime and shows the result text to the player. | [Special object use dispatcher](special-object-use.md) |
| Title rank advance |  | normal | gm_AdvanceTitle checks one person's wealth against the threshold of the next Titel (title of nobility, byte +0x0d, 1 to 9). Persons of the lowest title are only invited to acquire the next one. From title 2 on the title rises by one step. | [Title rank advance](title-rank-advance.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-alliance-command-dispatch |  | Alliance command dispatch | A fact about a person changes. |  |  |  |
| 1 | Alliance command dispatch | done |  | Rules waiting | Alliance command dispatch has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-character-entity-create |  | Character entity creation | A fact about a person changes. |  |  |  |
| 3 | Character entity creation | done |  | Rules waiting | Character entity creation has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-character-script-flag |  | Character flag +0x1b4 bit 0: master | A fact about a person changes. |  |  |  |
| 5 | Character flag +0x1b4 bit 0: master | done |  | Rules waiting | Character flag +0x1b4 bit 0: master has finished its step and control returns to the caller. |  |  |  |
| 6 | Rules waiting | to-entity-kind-lifecycle |  | Character kind changes | A fact about a person changes. |  |  |  |
| 7 | Character kind changes | done |  | Rules waiting | Character kind changes has finished its step and control returns to the caller. |  |  |  |
| 8 | Rules waiting | to-entity-defect-flags |  | Entity defect levels | A fact about a person changes. |  |  |  |
| 9 | Entity defect levels | done |  | Rules waiting | Entity defect levels has finished its step and control returns to the caller. |  |  |  |
| 10 | Rules waiting | to-historical-entry-cursor |  | Historical entry cursor | A fact about a person changes. |  |  |  |
| 11 | Historical entry cursor | done |  | Rules waiting | Historical entry cursor has finished its step and control returns to the caller. |  |  |  |
| 12 | Rules waiting | to-duel-challenge-action |  | Insult action | A fact about a person changes. |  |  |  |
| 13 | Insult action | done |  | Rules waiting | Insult action has finished its step and control returns to the caller. |  |  |  |
| 14 | Rules waiting | to-intimidation-action |  | Intimidation action | A fact about a person changes. |  |  |  |
| 15 | Intimidation action | done |  | Rules waiting | Intimidation action has finished its step and control returns to the caller. |  |  |  |
| 16 | Rules waiting | to-meisterpruefung-trigger |  | Meisterpruefung trigger | A fact about a person changes. |  |  |  |
| 17 | Meisterpruefung trigger | done |  | Rules waiting | Meisterpruefung trigger has finished its step and control returns to the caller. |  |  |  |
| 18 | Rules waiting | to-richest-person-cache |  | Richest person cache | A fact about a person changes. |  |  |  |
| 19 | Richest person cache | done |  | Rules waiting | Richest person cache has finished its step and control returns to the caller. |  |  |  |
| 20 | Rules waiting | to-special-object-use |  | Special object use dispatcher | A fact about a person changes. |  |  |  |
| 21 | Special object use dispatcher | done |  | Rules waiting | Special object use dispatcher has finished its step and control returns to the caller. |  |  |  |
| 22 | Rules waiting | to-title-rank-advance |  | Title rank advance | A fact about a person changes. |  |  |  |
| 23 | Title rank advance | done |  | Rules waiting | Title rank advance has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-alliance-command-dispatch` | Alliance command dispatch | A fact about a person changes: Alliance command dispatch. |
| `to-character-entity-create` | Character entity creation | A fact about a person changes: Character entity creation. |
| `to-character-script-flag` | Character flag +0x1b4 bit 0: master | A fact about a person changes: Character flag +0x1b4 bit 0: master active, assistant idling. |
| `to-entity-kind-lifecycle` | Character kind changes | A fact about a person changes: Character kind changes. |
| `to-entity-defect-flags` | Entity defect levels | A fact about a person changes: Entity defect levels. |
| `to-historical-entry-cursor` | Historical entry cursor | A fact about a person changes: Historical entry cursor. |
| `to-duel-challenge-action` | Insult action | A fact about a person changes: Insult action (Beleidigung, may lead to a duel). |
| `to-intimidation-action` | Intimidation action | A fact about a person changes: Intimidation action. |
| `to-meisterpruefung-trigger` | Meisterpruefung trigger | A fact about a person changes: Meisterpruefung (master exam) trigger. |
| `to-richest-person-cache` | Richest person cache | A fact about a person changes: Richest person cache. |
| `to-special-object-use` | Special object use dispatcher | A fact about a person changes: Special object use dispatcher. |
| `to-title-rank-advance` | Title rank advance | A fact about a person changes: Title rank advance. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleAllianceCommand` | C source | RELOC | GOLDTL `0x00549c50` | [`gm_HandleAllianceCommand.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleAllianceCommand.c) |
| `gm_CreateCharacterEntity` | native disassembly | SIZE_MISMATCH | GOLD `0x00507690` | [`gm_CreateCharacterEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CreateCharacterEntity.c) |
| `he_SetEntityScriptFlag` | C source | RELOC | GOLDTL `0x005904a0` | [`he_SetEntityScriptFlag.c`](../../../../src/Develop/DieGildeAddOn/game/he_SetEntityScriptFlag.c) |
| `gm_UpdateActiveEntities` | native disassembly | NEAR_MATCHING | GOLDTL `0x004ff0f0` | [`gm_UpdateActiveEntities.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateActiveEntities.c) |
| `gm_ApplyRandomEntityDefect` | C source | RELOC | GOLDTL `0x00508540` | [`gm_ApplyRandomEntityDefect.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyRandomEntityDefect.c) |
| `gm_AdvanceHistoricalEntry` | C source | RELOC | GOLDTL `0x004adfe0` | [`gm_AdvanceHistoricalEntry.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceHistoricalEntry.c) |
| `gm_RunDuelChallengeAction` | C source | RELOC | GOLDTL `0x005d6030` | [`gm_RunDuelChallengeAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunDuelChallengeAction.c) |
| `gm_RunIntimidationAction` | C source | RELOC | GOLDTL `0x005d63e0` | [`gm_RunIntimidationAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunIntimidationAction.c) |
| `gm_UpdateEntityAgingAndTraining` | C source | RELOC | GOLDTL `0x00541ff0` | [`gm_UpdateEntityAgingAndTraining.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateEntityAgingAndTraining.c) |
| `gm_FindRichestEntity` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004fd400` | [`gm_FindRichestEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_FindRichestEntity.c) |
| `gm_UseSpecialObject` | C source | RELOC | GOLDTL `0x005dbf10` | [`gm_UseSpecialObject.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UseSpecialObject.c) |
| `gm_AdvanceTitle` | C source | RELOC | GOLDTL `0x004f6d60` | [`gm_AdvanceTitle.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceTitle.c) |

## Sub-machines

- [Alliance command dispatch](alliance-command-dispatch.md): gm_HandleAllianceCommand reacts to five commands about a Stammtisch (regulars' table) of up to four persons attached to a building; the repository calls the group an alliance. It tells the human players involved and, for 'exec', moves money to the building owner and raises favor among all members.
- [Character entity creation](character-entity-create.md): gm_CreateCharacterEntity (Gold) claims one of the 768 entity slots and fills a new character. Preset characters and rulers take short paths. Everyone else is built from the parents when both exist, otherwise as a founder with a new family id.
- [Character flag +0x1b4 bit 0: master active, assistant idling](character-script-flag.md): Bit 0 of the character flag word at +0x1b4 (the bit he_SetEntityScriptFlag writes). On a building master (kind 1 or 2 with +0x164 set) it is the Meisterbrief option 'allowed to meddle in the business': the master runs the building and the player's own building dialogs answer 'X is taking care of that!'. On an assistant (role 0x1b or 0x1c, the Friedhof Gehilfe) it means the assistant is idling: the scene plays 'faulenzen', work counts for little and the player can thrash him back to work.
- [Character kind changes](entity-kind-lifecycle.md): The kind byte at character +2 says what a person is: human player, computer dynasty, ordinary citizen, newborn. This machine collects the kind changes made by the yearly update, by inheritance, by succession after the death of a player character and by the loss of a player dynasty.
- [Entity defect levels](entity-defect-flags.md): Four bit fields in the dword at +0x2c of a person hold the levels of four illnesses (modes 2 to 5: Dysentery, Pneumonia, Cough, Hair Loss). gm_ApplyRandomEntityDefect picks one that is still zero, gives it a random level and takes level times the mode's health factor off health (15 for mode 2, 20 for mode 3, 10 for mode 4, 0 for mode 5, so Hair Loss costs no health). gm_GetEntitySkill reads the levels as skill penalties. A cure clears one field, and the aging update halves every level.
- [Historical entry cursor](historical-entry-cursor.md): Two cursors walk the lists of historical office holders and historical rulers. Each time amt_InitRulerEntity creates such a person the matching cursor moves on: the pending id becomes the current one and the following list entry becomes pending.
- [Insult action (Beleidigung, may lead to a duel)](duel-challenge-action.md): gm_RunDuelChallengeAction insults a person, which may lead to a duel. AI persons send the insult (action 0x47, HE_BELEIDIGUNG) at once, human players pick an opponent and continue in d2_ShowDuelChallengeDialog.
- [Intimidation action](intimidation-action.md): gm_RunIntimidationAction starts an intimidation of another person. AI persons send action 0x4b, HE_FURCHT_EINFLOESSEN (instill fear), at once, human players pick a victim and continue in d2_ShowIntimidationDialog.
- [Meisterpruefung (master exam) trigger](meisterpruefung-trigger.md): In the hourly character update gm_UpdateEntityAgingAndTraining lets craftsmen outside the dynasties (kinds below 10 other than 6 and 7) rise in their trade: when the training time for the next grade is complete and no exam is running, it starts action 0x24, the Meisterpruefung (master craftsman exam), at a cost of 4 action points.
- [Richest person cache](richest-person-cache.md): gm_FindRichestEntity keeps the richest living person in a cached record pointer with the year it was computed and that person's wealth. It rescans all 768 entity slots only when the year has advanced or the cached person is gone, so the turn start, the sermon collection and the chain statistics all see the same person within one year.
- [Special object use dispatcher](special-object-use.md): Runs one use of a special object (potions, gifts, tools of mischief). gm_UseSpecialObject looks the object id up in gm_SpecialObjectOffers, refuses it when the user already carries one of the entry's blocking flags, calls the entry's effect handler and, when the effect succeeds, sets the entry's flags on the user, starts the reuse timer or consumes the object, records the entry's crime and shows the result text to the player.
- [Title rank advance](title-rank-advance.md): gm_AdvanceTitle checks one person's wealth against the threshold of the next Titel (title of nobility, byte +0x0d, 1 to 9). Persons of the lowest title are only invited to acquire the next one. From title 2 on the title rises by one step.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

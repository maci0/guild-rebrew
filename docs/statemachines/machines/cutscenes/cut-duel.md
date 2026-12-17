# Duel (Duell)

Generated from [`data/cutscenes/cut-duel.json`](../../data/cutscenes/cut-duel.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Two people settle a quarrel with pistols. Each may cheat by turning early. Then up to three rounds follow in which both choose to shoot, taunt or dodge. The loser also loses his office.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-duel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 13 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Duel (Duell)](../../svg/cutscenes/cut-duel.svg)

```mermaid
stateDiagram-v2
    state "Before the duel" as s0
    state "Both there?" as s1
    state "Computed result" as s2
    state "Meeting at dawn" as s3
    state "Turn around early?" as s4
    state "Walking the paces" as s5
    state "Choose an action" as s6
    state "Actions play out" as s7
    state "Still standing?" as s8
    state "Result" as s9
    state "Consequences" as s10
    state "Leaving the field" as s11
    state "Over" as s12
    [*] --> s0
    s0 --> s1: start
    s1 --> s12: [both_exist == 0]
    s1 --> s2: [skip]
    s1 --> s3
    s3 --> s4: step
    s4 --> s5: chosen
    s5 --> s6: step
    s8 --> s9: [knockout]
    s8 --> s9: [round ≥ 3]
    s8 --> s6
    s6 --> s7: chosen
    s7 --> s8: step
    s9 --> s10: step
    s10 --> s11: [loser != 0 && loser_office && is_host]
    s10 --> s11
    s11 --> s12: step
    s2 --> [*]
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Before the duel |  | initial | The challenge is accepted and the date is set. |  |
| Both there? |  | choice | The duel needs both people. |  |
| Computed result |  | final | Nobody watches, so skill decides. | [Duel nobody watches](cut-duel-office-loss.md) |
| Meeting at dawn |  | normal | The seconds explain the rules and both stand back to back. The light depends on the season. |  |
| Turn around early? |  | normal | Each may secretly decide to cheat. | [Turn round of a cutscene](cut-combat-turn-round.md) |
| Walking the paces |  | normal | Both walk to their places. A cheater stops early, turns and shoots, and the seconds protest. |  |
| Choose an action |  | normal | Both decide between shooting, taunting and dodging. |  |
| Actions play out |  | normal | Taunts and dodges come before shots when the second duellist chose one of them. | [Action of one duellist](cut-duel-move.md) |
| Still standing? |  | choice | The seconds look at both men. |  |
| Result |  | normal | The result is announced. Wounds of honest duellists are treated, cheaters get no help. |  |
| Consequences |  | choice | The loser may lose more than the duel. |  |
| Leaving the field |  | normal | The scene ends. |  |
| Over |  | final | The duel is history. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Before the duel | start |  | Both there? | Both duellists are called. |  | `gm_LookupEntityRecordById` | `0x004e07ba` |
| 1 | Both there? | automatic | `both_exist == 0` | Over | One of them is gone, so there is no duel. |  |  | `0x004e07bc` |
| 2 | Both there? | automatic | `skip` | Computed result | The result is worked out without pictures. |  | `cut_HandleDuellOfficeLoss` | `0x004e07d4` |
| 3 | Both there? | automatic |  | Meeting at dawn | The scene opens. |  | `cut_StartSceneCutscene` `ch_SpawnEntityCharacter` | `0x004e07fa` |
| 4 | Meeting at dawn | step |  | Turn around early? | Back to back, each thinks about honour. |  | `cut_RunTurnRound` | `0x004e0afb` |
| 5 | Turn around early? | chosen |  | Walking the paces | Both start walking. | `round = 0` | `ch_QueueWalkToDummy` `ch_CreateQueuedAction` | `0x004e0b12` |
| 6 | Walking the paces | step |  | Choose an action | The paces are done. The finished flag is cleared here, so the first round is always asked for, even after a cheater's early shot. |  | `cut_RunTurnRound` | `0x004e0d04` |
| 7 | Still standing? | automatic | `knockout` | Result | One man is down. | `loser = first_healthier ? 2 : 1` | `gm_GetEntityHealthRatio` | `0x004e0e62` |
| 8 | Still standing? | automatic | `round >= 3` | Result | Three rounds are over and both still stand. The duel ends without a loser. |  |  | `0x004e0ecc` |
| 9 | Still standing? | automatic |  | Choose an action | Both still stand and the next round begins. |  | `cut_RunTurnRound` | `0x004e0d20` |
| 10 | Choose an action | chosen |  | Actions play out | Both have chosen. | `round++` | `cut_PlayDuelIntroMove` | `0x004e0d4e` |
| 11 | Actions play out | step |  | Still standing? | The smoke clears. If both managed only to taunt or dodge, the doctor comments on it. |  |  | `0x004e0dc4` |
| 12 | Result | step |  | Consequences | The duel doctor treats the wounds of a fighter who did not cheat and refuses to treat a cheater. |  | `gm_ApplyEntityHealthDelta` | `0x004e10f1` |
| 13 | Consequences | automatic | `loser != 0 && loser_office && is_host` | Leaving the field | The loser has to give up his office and all players read about it. | `office_lost = 1` | `amt_SendOfficeCommand` `he_PostEntityMessage` | `0x004e1192` |
| 14 | Consequences | automatic |  | Leaving the field | There is nothing more to lose. |  |  | `0x004e123b` |
| 15 | Leaving the field | step |  | Over | The quarrel is settled. On the hosting machine only (0x004e1269), the relation between both improves by 15 points each way. |  | `cm_RequestCopyEntityData` `cut_FadeToBlack` `cut_CleanupCutscene` | `0x004e127f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Duel begins | The planned time has come. |
| `step` | Continue | The current part of the scene has played. |
| `chosen` | Both have decided | Both duellists have made their choice. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `both_exist` | input | bool | 1 |  | Both duellists are on record. |
| `skip` | input | bool | 0 |  | The duel is only computed. |
| `cheat_a` | input | bool | 0 |  | The first duellist (accuser side, event +0x34) turns early and shoots. |
| `cheat_b` | input | bool | 0 |  | The second duellist turns early and shoots. |
| `knockout` | input | bool | 0 |  | One duellist can no longer stand. |
| `first_healthier` | input | bool | 1 |  | At the end the first duellist has the larger share of his health left. |
| `loser_office` | input | bool | 1 |  | The loser holds an office. |
| `is_host` | input | bool | 1 |  | This machine hosts the duel. |
| `round` | internal | int | 0 | 0..3 | Rounds fought. |
| `loser` | output | int | 0 | 0 = nobody, 1 = first duellist, 2 = second duellist | The duellist who lost the duel and whose office is at stake. |
| `office_lost` | output | bool | 0 |  | The loser had to give up his office. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_MainDuell` | native disassembly | NEAR_MATCHING | GOLDTL `0x004e0620` | [`cut_MainDuell.c`](../../../../src/Develop/DieGildeAddOn/game/cut_MainDuell.c) |
| `cut_SelectDuellResponse` | C source | RELOC | GOLDTL `0x004e1890` | [`cut_SelectDuellResponse.c`](../../../../src/Develop/DieGildeAddOn/game/cut_SelectDuellResponse.c) |

## Sub-machines

- [Action of one duellist](cut-duel-move.md): Plays the action one duellist chose for the round. A taunt that works spoils the aim of the opponent, a dodge that works softens the next hit.
- [Duel nobody watches](cut-duel-office-loss.md): Works out a duel without showing it (cut_MainDuell calls it in skip mode). The duellist with the higher skill 3 wins, and the loser gives up his office.
- [Duel shuffled index pool](gm-cyclic-shuffled-index.md): A table of shuffled indices with a draw cursor. The duel cutscene fills the pool with 10 shuffled values; each draw reads the entry at the cursor modulo the pool size, reduces it modulo the caller's range and advances the cursor, so the duel's random choices (moves, shots) cycle through the shuffled order.

## Findings

Native code differs from the recovered C source here.

- cut_MainDuell.c:382 finds the local player with slot * 15, native 0x004e1169 to 0x004e1172 uses slot * 135 words, the size of an entity record. In the C only player 0 can trigger the loss of office. A matched fix was tried on 2026-12-18: `* 135` compiles like native, but the function then has 3 extra bytes, because two other spots are already too long (a volatile reload at +0x868, 2 bytes; `0x10c8 + (p[9] != 0)` in ecx instead of eax at +0xb89, 1 byte). GA and flag sweeps were not tried.

## Notes

- Computer duellists cheat in one of five cases. In later rounds they shoot in about half of the cases, taunt in about a third and dodge otherwise (cut_SelectDuellResponse.c:11 to 27).
- The early shot of a cheater can already end the duel. The flag for a finished duel is cleared after the paces (0x004e0d04), so the first round is still played in that case.
- Mechanics of the health added after the duel, checked in native code (0x004e0f38 to 0x004e0f5e, factor 5.0 at 0x664e78): each hit in cut_ResolveDuelShot (RELOC) adds its damage percentage n (15 to 44, or 5 to 19 with reduced damage) to a byte counter per fighter and takes max health * n / 100 at once through gm_ApplyEntityHealthDelta. After the duel a fighter who did not cheat gets 5 * (counter & 0xff) back through gm_ApplyEntityHealthDelta and text 0x111e; a fighter who cheated gets text 0x1120 or 0x1121 and nothing. The refund is the doctor's treatment, read from the game's text data (Text_J_Duell): 0x111e "The doctor heals some of the wounds", 0x111f the doctor finds no injuries, 0x1120 the doctor refuses to treat the wounds because of cheating, 0x1121 a cheater who is not injured.

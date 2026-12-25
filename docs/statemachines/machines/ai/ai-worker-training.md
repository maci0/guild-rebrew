# Meister sends workers to training

Generated from [`data/ai/ai-worker-training.json`](../../data/ai/ai-worker-training.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md)

A workshop master decides once per round whether its idle workers should train. Two flagging routines mark them (bit 0x10 of the worker's f_1b4) when talents are weak, and ai_DispatchWorkerRecovery turns the marks of guards, thieves and robbers into training actions (Trainieren, kind 0x16), at most two at a time. Despite the 'recovery', 'food' and 'rest' names in the reconstruction, the bytes tested are talent levels that the action raises up to 252.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-worker-training)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 15 | `meister->f_1c8 & 4, worker->f_1b4 & 0x10` |

Reviewed: a second reader compared every transition with the code.

![Meister sends workers to training](../../svg/ai/ai-worker-training.svg)

```mermaid
stateDiagram-v2
    state "Not decided yet" as s0
    state "Decision made" as s1
    [*] --> s0
    s1 --> s0: round-change
    s1 --> s1: flag-fighters [checked]
    s0 --> s1: flag-fighters [weak && roll ＜ 0x20]
    s0 --> s1: flag-fighters
    s1 --> s1: flag-producers [checked]
    s0 --> s1: flag-producers [weak && roll ＜ 0x60]
    s0 --> s1: flag-producers
    s0 --> s0: dispatch [training ≥ 2]
    s0 --> s0: dispatch [marked ＞ 0]
    s0 --> s0: dispatch
    s0 --> s0: trained [training ＞ 0]
    s1 --> s1: dispatch [training ≥ 2]
    s1 --> s1: dispatch [marked ＞ 0]
    s1 --> s1: dispatch
    s1 --> s1: trained [training ＞ 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not decided yet |  | initial | The master has not yet judged its workers in this round. |  |
| Decision made |  | normal | Bit 4 of the master's f_1c8 is set. Marked workers wait to be sent. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Decision made | round-change |  | Not decided yet | The new round clears the latch; the master judges its workers again. | `checked = 0` |  | `gm_RunRoundUpdate:21` |
| 1 | Decision made | flag-fighters | `checked` | Decision made | The master already judged its workers. |  |  | `ai_FlagIdleWorkersForRecovery:6` |
| 2 | Not decided yet | flag-fighters | `weak && roll < 0x20` | Decision made | A fighter is poorly trained, but in one of four cases the master lets it pass. | `checked = 1` | `gm_RandomMod` | `ai_FlagIdleWorkersForRecovery:20` |
| 3 | Not decided yet | flag-fighters |  | Decision made | All idle fighters are chosen for training. | `checked = 1`<br>`marked = idle` |  | `ai_FlagIdleWorkersForRecovery:27` |
| 4 | Decision made | flag-producers | `checked` | Decision made | The master already judged its workers. |  |  | `ai_FlagWorkerTrainingNeeded:6` |
| 5 | Not decided yet | flag-producers | `weak && roll < 0x60` | Decision made | A worker is poorly trained, but in three of four cases the master keeps everyone working. | `checked = 1` | `gm_RandomMod` | `ai_FlagWorkerTrainingNeeded:23` |
| 6 | Not decided yet | flag-producers |  | Decision made | All free or producing workers are chosen for training. | `checked = 1`<br>`marked = idle` |  | `ai_FlagWorkerTrainingNeeded:32` |
| 7 | Not decided yet | dispatch | `training >= 2` | Not decided yet | Two workers are already training; nobody else may leave. | `talent = 0` |  | `ai_DispatchWorkerRecovery:19` |
| 8 | Not decided yet | dispatch | `marked > 0` | Not decided yet | Chosen workers who stand idle at the workshop start training the weaker of their two talents, until two are training. The place is object 0x60 in a thieves' den (category 4) or 0x145 in a guard house (category 0x13). | `talent = second_weaker ? 3 : 2`<br>`marked = max(0, marked - (2 - training))`<br>`training = 2` | `gm_QueryEntities` `cm_SendCopyEntityData` | `ai_DispatchWorkerRecovery:58` |
| 9 | Not decided yet | dispatch |  | Not decided yet | Nobody is chosen; nothing is sent. | `talent = 0` |  | `ai_DispatchWorkerRecovery:45` |
| 10 | Not decided yet | trained | `training > 0` | Not decided yet | A worker has finished training and is free for work again, which makes room for the next one. | `training--` |  | `ai_DispatchWorkerRecovery:10` |
| 11 | Decision made | dispatch | `training >= 2` | Decision made | Two workers are already training; nobody else may leave. | `talent = 0` |  | `ai_DispatchWorkerRecovery:19` |
| 12 | Decision made | dispatch | `marked > 0` | Decision made | Chosen workers who stand idle at the workshop start training the weaker of their two talents, until two are training. The place is object 0x60 in a thieves' den (category 4) or 0x145 in a guard house (category 0x13). | `talent = second_weaker ? 3 : 2`<br>`marked = max(0, marked - (2 - training))`<br>`training = 2` | `gm_QueryEntities` `cm_SendCopyEntityData` | `ai_DispatchWorkerRecovery:58` |
| 13 | Decision made | dispatch |  | Decision made | Nobody is chosen; nothing is sent. | `talent = 0` |  | `ai_DispatchWorkerRecovery:45` |
| 14 | Decision made | trained | `training > 0` | Decision made | A worker has finished training and is free for work again, which makes room for the next marked one. | `training--` |  | `ai_DispatchWorkerRecovery:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `flag-fighters` | ai_FlagIdleWorkersForRecovery(meister) | Upkeep pass of guard, thief and robber masters. |
| `flag-producers` | ai_FlagWorkerTrainingNeeded(meister) | Called from ai_PlanMasterProduction for the graveyard. |
| `dispatch` | ai_DispatchWorkerRecovery(meister) | Upkeep pass of guard, thief and robber masters, after flagging. |
| `trained` | a training action ended | A worker finished its action 0x16. |
| `round-change` | gm_RunRoundUpdate() | A new round (game year turn) begins. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `checked` | internal | bool | 0 |  | f_1c8 bit 4 of the master: the decision was already made this round. |
| `weak` | input | bool | 1 |  | A worker of the building has a tested talent byte below 168 (of 252). |
| `roll` | input | int | 64 | 0..127 | gm_RandomMod(0x80). |
| `idle` | input | int | 3 | 0..12 | Workers who may be marked: free ones, and for the production routine also those producing (4) or searching raw materials (0x8c). |
| `marked` | internal | int | 0 | 0..12 | Workers carrying bit 0x10 of f_1b4: chosen for training. |
| `training` | internal | int | 0 | 0..12 | Workers with a running training action 0x16. |
| `second_weaker` | input | bool | 0 |  | Talent byte +0x83 (Combat) is below talent byte +0x82 (Stealth), so talent 3 is trained instead of talent 2. |
| `talent` | output | int | 0 | 0 = none, 2 = 2 Stealth, byte +0x82, 3 = 3 Combat, byte +0x83 | Talent index in the last training request, 0 for none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_FlagIdleWorkersForRecovery` | C source | RELOC | GOLDTL `0x004888a0` | [`ai_FlagIdleWorkersForRecovery.c`](../../../../src/Develop/DieGildeAddOn/game/ai_FlagIdleWorkersForRecovery.c) |
| `ai_FlagWorkerTrainingNeeded` | C source | RELOC | GOLDTL `0x00488a20` | [`ai_FlagWorkerTrainingNeeded.c`](../../../../src/Develop/DieGildeAddOn/game/ai_FlagWorkerTrainingNeeded.c) |
| `ai_DispatchWorkerRecovery` | C source | RELOC | GOLDTL `0x00488c00` | [`ai_DispatchWorkerRecovery.c`](../../../../src/Develop/DieGildeAddOn/game/ai_DispatchWorkerRecovery.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |

## Notes

- That the bytes are talents follows from the handler of kind 0x16 (actions/he-run-trainieren-skill): it raises the byte at +0x80 plus the requested index, capped at 252. Talent i is byte +0x80+i with name text 0x16b7+i (gm_ObjBoostOneSkill:15-24, ShowPersonTooltip:80; Text_M00_Talente.res _TALENTE): 0 Negotiation, 1 Handicraft, 2 Stealth, 3 Combat, 4 Rhetoric. ai_FlagIdleWorkersForRecovery therefore tests Stealth and Combat, ai_FlagWorkerTrainingNeeded Handicraft, Stealth and Rhetoric.
- When no weak worker was found the code tests the talent bytes of table index 768, one past the last slot (ai_FlagIdleWorkersForRecovery:23, ai_FlagWorkerTrainingNeeded:26), and may return 0 after a random test. Both functions are RELOC matched, so the out of range read is original. The model leaves this branch out.
- ai_FlagIdleWorkersForRecovery tests +0x82 and +0x83; ai_FlagWorkerTrainingNeeded tests +0x81, +0x82 and +0x84. Workers chosen by the second routine are sent by ai_SendAction0x8f with action 0x8f, not by ai_DispatchWorkerRecovery.
- The mark is removed when the worker is next seen with a running action 0x16. The model removes it when the request is sent, and treats one marked worker as if two had been sent.
- ai_DispatchWorkerRecovery also sets bit 4 of f_1c8 on each worker it sends (ai_DispatchWorkerRecovery:76), which keeps the worker from being chosen again in the same round.
- The thief master calls ai_FlagIdleWorkersForRecovery only when its building holds object 0x60 (ai_CalcMeisterDiebe:53).

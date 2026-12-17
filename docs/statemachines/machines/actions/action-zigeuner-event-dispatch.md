# Zigeuner effect dispatch (he_DispatchZigeunerEvent)

Generated from [`data/actions/action-zigeuner-event-dispatch.json`](../../data/actions/action-zigeuner-event-dispatch.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Action 0x9d Zigeuner service](action-0x9d-zigeuner-visit.md)

Routes the effect number of a Zigeuner (gypsy) service to one of six effect functions. Called when a Zigeuner visit action delivers its service and when a charge or curse is applied directly. Every effect posts its line inside text 0x41dc "You have been cursed!" to the target, or 0x41dd "A curse falls back on you! The spirits are enraged because you cannot pay the tribute ..." when actor and target are the same (he_ChargeOrCurseZigeuner.c:40 passes the payer as both).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-zigeuner-event-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Zigeuner effect dispatch (he_DispatchZigeunerEvent)](../../svg/actions/action-zigeuner-event-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0 he_ShowZigeunerMessage" as s1
    state "1 he_ApplyZigeunerFavorPenalty" as s2
    state "2 he_ApplyZigeunerBetrothal" as s3
    state "3 he_SwapZigeunerMoods" as s4
    state "4 he_SendZigeunerMsg9e" as s5
    state "other∶ 5 he_SendZigeunerMsg9f" as s6
    [*] --> s0
    s0 --> s1: dispatch [effect == 0]
    s0 --> s2: dispatch [effect == 1]
    s0 --> s3: dispatch [effect == 2]
    s0 --> s4: dispatch [effect == 3]
    s0 --> s5: dispatch [effect == 4]
    s0 --> s6: dispatch
    s1 --> s0: done
    s2 --> s0: done
    s3 --> s0: done
    s4 --> s0: done
    s5 --> s0: done
    s6 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No Zigeuner effect is being applied. |  |
| 0 he_ShowZigeunerMessage | `0` | normal | In-game curse Curse of lingering illness (0x41c4). Effect 0, he_ShowZigeunerMessage (RELOC, GOLDTL 0x0057bf60): gm_ApplyRandomDisease on the target; only when a disease was applied, text 0x41de "You have fallen ill as a result of evil witchery - <disease>" is posted. |  |
| 1 he_ApplyZigeunerFavorPenalty | `1` | normal | In-game curse Pestilential smell (0x41c5). Effect 1, he_ApplyZigeunerFavorPenalty (RELOC, 0x0057c020): a target with an office role calls amt_AdjustOfficeHoldersFavor(target, office, -(20..35)); another non-player, non-state-5 target calls amt_AdjustOfficeHoldersFavor(target, 1..3, 20..35); for a player or state 5 target every other player and state 5 house gets cm_RequestCopyEntityData(target, house, -(20..35), 1). Text 0x41df "A putrid smell is clinging to you. As a result, your favour with all officials of your chamber sinks." |  |
| 2 he_ApplyZigeunerBetrothal | `2` | normal | In-game curse Curse of betrayal (0x41c6). Effect 2, he_ApplyZigeunerBetrothal (RELOC, 0x0057c170), named wrongly: it looks for a worker (slot type 0, workplace set, no trade) of a building owned by the target and requests a kind 0x33 action (he_StartWorkerQuitAction) for him, so the worker quits. Text 0x41e0 "<worker> from <building> quits without reason. You suspect an insidious curse...". Nothing happens when the target has no such worker. |  |
| 3 he_SwapZigeunerMoods | `3` | normal | In-game curse Curse of reversal (0x41c7). Effect 3, he_SwapZigeunerMoods (RELOC, 0x0057c2e0): swaps the target's highest and lowest of its five talents with two cm_RequestModifyEntityLevel calls. Text 0x41e1 "Suddenly you notice that your knowledge has improved by the >X< talent. But your skills in the >Y< talent seem to have gone to waste...". Nothing happens when all five are equal. |  |
| 4 he_SendZigeunerMsg9e | `4` | normal | In-game curse Misfortune (0x41c8). Effect 4, he_SendZigeunerMsg9e (RELOC, 0x0057c420): requests a kind 0x9e action (who = actor, or -1 when actor is the target; other = target), the ill fortune effect modelled in he-update-event09e. Text 0x41e2 "You are dogged by ill fortune! God have mercy on you...". |  |
| other: 5 he_SendZigeunerMsg9f | `>= 5` | normal | In-game curse Crick in the back (0x41c9). Any other effect number, he_SendZigeunerMsg9f (RELOC, 0x0057c530): requests a kind 0x9f action for the target, the back pain effect. Text 0x41e3 "You are afflicted by a crick in your back. This hinders you to supervise your employees properly for one year, which will reduce productivity by 10 per cent..."; production reads it through he_HasZigeunerAction0x9f (efficiency * 0.9). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | dispatch | `effect == 0` | 0 he_ShowZigeunerMessage | In-game curse Curse of lingering illness (0x41c4). Effect 0, he_ShowZigeunerMessage (RELOC, GOLDTL 0x0057bf60): gm_ApplyRandomDisease on the target; only when a disease was applied, text 0x41de "You have fallen ill as a result of evil witchery - <disease>" is posted. |  | `he_ShowZigeunerMessage` | `he_DispatchZigeunerEvent.c:12` |
| 1 | Idle | dispatch | `effect == 1` | 1 he_ApplyZigeunerFavorPenalty | In-game curse Pestilential smell (0x41c5). Effect 1, he_ApplyZigeunerFavorPenalty (RELOC, 0x0057c020): a target with an office role calls amt_AdjustOfficeHoldersFavor(target, office, -(20..35)); another non-player, non-state-5 target calls amt_AdjustOfficeHoldersFavor(target, 1..3, 20..35); for a player or state 5 target every other player and state 5 house gets cm_RequestCopyEntityData(target, house, -(20..35), 1). Text 0x41df "A putrid smell is clinging to you. As a result, your favour with all officials of your chamber sinks." |  | `he_ApplyZigeunerFavorPenalty` | `he_DispatchZigeunerEvent.c:15` |
| 2 | Idle | dispatch | `effect == 2` | 2 he_ApplyZigeunerBetrothal | In-game curse Curse of betrayal (0x41c6). Effect 2, he_ApplyZigeunerBetrothal (RELOC, 0x0057c170), named wrongly: it looks for a worker (slot type 0, workplace set, no trade) of a building owned by the target and requests a kind 0x33 action (he_StartWorkerQuitAction) for him, so the worker quits. Text 0x41e0 "<worker> from <building> quits without reason. You suspect an insidious curse...". Nothing happens when the target has no such worker. |  | `he_ApplyZigeunerBetrothal` | `he_DispatchZigeunerEvent.c:18` |
| 3 | Idle | dispatch | `effect == 3` | 3 he_SwapZigeunerMoods | In-game curse Curse of reversal (0x41c7). Effect 3, he_SwapZigeunerMoods (RELOC, 0x0057c2e0): swaps the target's highest and lowest of its five talents with two cm_RequestModifyEntityLevel calls. Text 0x41e1 "Suddenly you notice that your knowledge has improved by the >X< talent. But your skills in the >Y< talent seem to have gone to waste...". Nothing happens when all five are equal. |  | `he_SwapZigeunerMoods` | `he_DispatchZigeunerEvent.c:21` |
| 4 | Idle | dispatch | `effect == 4` | 4 he_SendZigeunerMsg9e | In-game curse Misfortune (0x41c8). Effect 4, he_SendZigeunerMsg9e (RELOC, 0x0057c420): requests a kind 0x9e action (who = actor, or -1 when actor is the target; other = target), the ill fortune effect modelled in he-update-event09e. Text 0x41e2 "You are dogged by ill fortune! God have mercy on you...". |  | `he_SendZigeunerMsg9e` | `he_DispatchZigeunerEvent.c:24` |
| 5 | Idle | dispatch |  | other: 5 he_SendZigeunerMsg9f | In-game curse Crick in the back (0x41c9). Any other effect number, he_SendZigeunerMsg9f (RELOC, 0x0057c530): requests a kind 0x9f action for the target, the back pain effect. Text 0x41e3 "You are afflicted by a crick in your back. This hinders you to supervise your employees properly for one year, which will reduce productivity by 10 per cent..."; production reads it through he_HasZigeunerAction0x9f (efficiency * 0.9). |  | `he_SendZigeunerMsg9f` | `he_DispatchZigeunerEvent.c:27` |
| 6 | 0 he_ShowZigeunerMessage | done |  | Idle | The effect has been applied and control returns to the caller. |  |  | `he_DispatchZigeunerEvent.c:30` |
| 7 | 1 he_ApplyZigeunerFavorPenalty | done |  | Idle | The effect has been applied and control returns to the caller. |  |  | `he_DispatchZigeunerEvent.c:30` |
| 8 | 2 he_ApplyZigeunerBetrothal | done |  | Idle | The effect has been applied and control returns to the caller. |  |  | `he_DispatchZigeunerEvent.c:30` |
| 9 | 3 he_SwapZigeunerMoods | done |  | Idle | The effect has been applied and control returns to the caller. |  |  | `he_DispatchZigeunerEvent.c:30` |
| 10 | 4 he_SendZigeunerMsg9e | done |  | Idle | The effect has been applied and control returns to the caller. |  |  | `he_DispatchZigeunerEvent.c:30` |
| 11 | other: 5 he_SendZigeunerMsg9f | done |  | Idle | The effect has been applied and control returns to the caller. |  |  | `he_DispatchZigeunerEvent.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | he_DispatchZigeunerEvent(actor, target, effect) | Called from he_RunAction0x9d.c:41 or he_ChargeOrCurseZigeuner.c:40. |
| `done` | effect function returns | The selected effect function has finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `effect` | input | int | 0 | 0..7 | Third argument: the effect number. he_RunAction0x9d passes record field +0xac, he_ChargeOrCurseZigeuner passes its level argument. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_DispatchZigeunerEvent` | C source | RELOC | GOLDTL `0x0057bed0` | [`he_DispatchZigeunerEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_DispatchZigeunerEvent.c) |
| `he_RunAction0x9d` | C source | RELOC |  | [`he_RunAction0x9d.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x9d.c) |
| `he_ChargeOrCurseZigeuner` | C source | RELOC |  | [`he_ChargeOrCurseZigeuner.c`](../../../../src/Develop/DieGildeAddOn/game/he_ChargeOrCurseZigeuner.c) |

## Notes

- The six effect functions (all RELOC) were read; the state docs describe their bodies and the English texts from AddOn/Text_Zigeuner.res. The effect numbers follow the curse menu order 0x41c4-0x41c9 (descriptions 0x41d0-0x41d5). The names he_ApplyZigeunerBetrothal and he_SwapZigeunerMoods do not match what the functions do: the first makes a worker quit, the second swaps two talents.

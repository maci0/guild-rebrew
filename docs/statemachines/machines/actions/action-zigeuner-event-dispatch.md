# Zigeuner effect dispatch (he_DispatchZigeunerEvent)

Generated from [`data/actions/action-zigeuner-event-dispatch.json`](../../data/actions/action-zigeuner-event-dispatch.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Action 0x9d Zigeuner service](action-0x9d-zigeuner-visit.md)

Routes the effect number of a Zigeuner (gypsy) service to one of six effect functions. Called when a Zigeuner visit action delivers its service and when a charge or curse is applied directly.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-zigeuner-event-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 7 | 12 |  |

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
| 0 he_ShowZigeunerMessage | `0` | normal | Effect 0: the Zigeuner (gypsy) only delivers a message to the target. Details are in he_ShowZigeunerMessage, not read here. |  |
| 1 he_ApplyZigeunerFavorPenalty | `1` | normal | Effect 1: the target loses favor. Named after the callee; amounts not read. |  |
| 2 he_ApplyZigeunerBetrothal | `2` | normal | Effect 2: a betrothal effect is applied between actor and target. Named after the callee; details not read. |  |
| 3 he_SwapZigeunerMoods | `3` | normal | Effect 3: moods of actor and target are swapped. Named after the callee; details not read. |  |
| 4 he_SendZigeunerMsg9e | `4` | normal | Effect 4: sends the message variant 9e, which belongs to event kind 0x9e. Meaning of that event not established here. |  |
| other: 5 he_SendZigeunerMsg9f | `>= 5` | normal | Any other effect number: sends the message variant 9f, which belongs to kind 0x9f, the Zigeuner cooldown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | dispatch | `effect == 0` | 0 he_ShowZigeunerMessage | Effect 0: the Zigeuner (gypsy) only delivers a message to the target. Details are in he_ShowZigeunerMessage, not read here. |  | `he_ShowZigeunerMessage` | `he_DispatchZigeunerEvent.c:12` |
| 1 | Idle | dispatch | `effect == 1` | 1 he_ApplyZigeunerFavorPenalty | Effect 1: the target loses favor. Named after the callee; amounts not read. |  | `he_ApplyZigeunerFavorPenalty` | `he_DispatchZigeunerEvent.c:15` |
| 2 | Idle | dispatch | `effect == 2` | 2 he_ApplyZigeunerBetrothal | Effect 2: a betrothal effect is applied between actor and target. Named after the callee; details not read. |  | `he_ApplyZigeunerBetrothal` | `he_DispatchZigeunerEvent.c:18` |
| 3 | Idle | dispatch | `effect == 3` | 3 he_SwapZigeunerMoods | Effect 3: moods of actor and target are swapped. Named after the callee; details not read. |  | `he_SwapZigeunerMoods` | `he_DispatchZigeunerEvent.c:21` |
| 4 | Idle | dispatch | `effect == 4` | 4 he_SendZigeunerMsg9e | Effect 4: sends the message variant 9e, which belongs to event kind 0x9e. Meaning of that event not established here. |  | `he_SendZigeunerMsg9e` | `he_DispatchZigeunerEvent.c:24` |
| 5 | Idle | dispatch |  | other: 5 he_SendZigeunerMsg9f | Any other effect number: sends the message variant 9f, which belongs to kind 0x9f, the Zigeuner cooldown. |  | `he_SendZigeunerMsg9f` | `he_DispatchZigeunerEvent.c:27` |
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

- The six effect functions were not read for this machine; their descriptions come from their names only.

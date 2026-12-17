# Event 0x53 (HE_EVT_STADTFEST, town festival): money for the dynasties

Generated from [`data/actions/action-event-053.json`](../../data/actions/action-event-053.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

One-shot town event, kind 0x53, HE_EVT_STADTFEST (town festival) in he_ActionNames. On its single call it formats text 0x10c2 with the town name and a random text 0x10c4..0x10c6, then walks all dynasty slots: each slot with state 5, 6 or 7 and health byte +8 of at least 2 that has an entity in favor range receives gm_CalcPersonWealth * 0.01 * (gm_RandomMod(4) + 2), 2 to 5 percent of its wealth. Player slots (6, 7) get messages. The record is freed in the same call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-event-053)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 3 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Event 0x53 (HE_EVT_STADTFEST, town festival): money for the dynasties](../../svg/actions/action-event-053.svg)

```mermaid
stateDiagram-v2
    state "0 Pending" as s0
    state "-2 Cancelled" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Pending | `0` | initial | The town festival is announced for a later hour. Every action_state other than -2 runs the event. |  |
| -2 Cancelled | `-2` | normal | Only -2 is tested. The next call frees the record without running the event. |  |
| Freed |  | final | The town festival has taken place or was called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Pending | tick |  | Freed | The town festival takes place: every dynasty that qualifies receives 2 to 5 percent of its wealth and the players are told. Then the record is freed. | `paid_slots = 1` | `io_FormatTextBuffer` `gm_RandomMod` `ai_FindEntityInFavorRange` `gm_ResolveEntityById` `he_PostEntityMessage` `gm_CalcPersonWealth` `cm_RequestTransferCurrencyNoKill` `he_FreeAction` | `he_RunEvent053.c:86` |
| 1 | -2 Cancelled | tick |  | Freed | The cancelled event is released without paying anyone. |  | `he_FreeAction` | `he_RunEvent053.c:50` |
| 2 | 0 Pending | cancel |  | -2 Cancelled | The town festival (kind 0x53 is HE_EVT_STADTFEST in he_ActionNames) is called off before any money moves. Other code writes -2. |  |  | `he_RunEvent053.c:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunEvent053(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `paid_slots` | output | int | 0 |  | Simulator stand-in: 1 after the loop has credited the dynasties. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEvent053` | C source | RELOC | GOLDTL `0x005505b0` | [`he_RunEvent053.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEvent053.c) |
| `he_InitEvent053` | C source | RELOC | GOLDTL `0x00550560` | [`he_InitEvent053.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitEvent053.c) |

## Notes

- GOLDTL 0x005505b0 and GOLDDETL 0x00536a10 are RELOC. There is no GOLD row in functions.tsv.
- A state of -1 is not special here: it runs the event like state 0.
- he_InitEvent053 sets +0xb0 = -1, copies the 14-byte time at +0x44 to +0x52, adds gm_RandomMod(4) + 2 to the short at +0x56 and writes action_state = 0 (he_InitEvent053.c:11).
- cm_RequestTransferCurrencyNoKill takes the receiver first. The call passes (slot entity id, -1, town, amount), so the dynasties receive the money and nobody is charged.

# Gelage (feast for the workers), kind 0x38

Generated from [`data/actions/he-run-worker-bonus.json`](../../data/actions/he-run-worker-bonus.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A house pays for a feast and its workers like it better for it. Runs action kind 0x38, HE_GELAGE (feast, drinking party) in he_ActionNames, due 4 hours after creation. On its first call it raises the favor of every worker of the Gebaeude (building) at +0x10 toward the paying house by an amount derived from the sum at +0xac, tells the player and frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-worker-bonus)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Gelage (feast for the workers), kind 0x38](../../svg/actions/he-run-worker-bonus.svg)

```mermaid
stateDiagram-v2
    state "0 Pending" as s0
    state "-1 / -2 End" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s1: cancel
    s1 --> s2: step
    s0 --> s2: step [building_found]
    s0 --> s2: step
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Pending | `0` | initial | A house has paid a feast for the workers of one of its businesses and the effect is about to be applied. |  |
| -1 / -2 End | `-1` | normal | The action was cancelled or told to end; the next handler call only cleans up. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Pending | cancel |  | -1 / -2 End | The action is cancelled from outside before it finished its work. |  |  | `he_RunWorkerBonus.c:40` |
| 1 | -1 / -2 End | step |  | Freed | A cancelled action is dropped without doing anything more. |  | `he_FreeAction` | `he_RunWorkerBonus.c:76` |
| 2 | 0 Pending | step | `building_found` | Freed | Every worker of the business likes the paying house more, the more so the more was spent, and a human player gets a confirmation. step = (+0xac / gm_ConvertUnitsToAmount(1000, active town)) * 20. cm_RequestCopyEntityData(house id, worker id, step, 0) for each of the 768 slots whose +0x16c is the Gebaeude. | `applied = 1`<br>`notified = player_house` | `gm_ConvertUnitsToAmount` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunWorkerBonus.c:45` |
| 3 | 0 Pending | step |  | Freed | The business no longer exists, so the feast has no effect. |  | `he_FreeAction` | `he_RunWorkerBonus.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 or -2 | Something outside the handler (a cancel command or a cm_SendSetHE(-1) from another step) ends the action early. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_found` | input | bool | 1 |  | The Gebaeude at +0x10 resolves. |
| `player_house` | input | bool | 1 |  | The house slot's entity_state is 6 or 7. |
| `applied` | output | bool | 0 |  | The favor changes were sent. |
| `notified` | output | bool | 0 |  | Message 0x19ab (code 0x5ec) was posted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunWorkerBonus` | C source | RELOC | GOLDTL `0x00566b80` | [`he_RunWorkerBonus.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunWorkerBonus.c) |

## Notes

- State values below -2 and above 0 return without freeing.
- Addresses: GOLD 0x0055e8a0, GOLDDE 0x0055e600, GOLDTL 0x00566b80 and GOLDDETL 0x0054cc10. Registered with he_InitAction0x38 in he_RegisterActionHandlers.c:227.

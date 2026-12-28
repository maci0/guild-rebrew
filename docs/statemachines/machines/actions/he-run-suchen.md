# Vorkommen suchen (search for deposits) job

Generated from [`data/actions/he-run-suchen.json`](../../data/actions/he-run-suchen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 8 (0x08, HE_VORKOMMEN_SUCHEN, search for deposits, in he_ActionNames). Workers of a building search for a good. he_AllocVorkommenSuchen sets the due time four hours plus up to 59 minutes after the start. When due, the found amount is credited through cm_SendSellObjekt, the owner is told and the workers are released.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-suchen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 7 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Vorkommen suchen (search for deposits) job](../../svg/actions/he-run-suchen.svg)

```mermaid
stateDiagram-v2
    state "0 Started" as s0
    state "1 Searching" as s1
    state "-1/-2 Cancel requested" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: cancel
    s2 --> s3: step
    s0 --> s1: step
    s1 --> s3: step [workers == 0]
    s1 --> s1: step [!due]
    s1 --> s2: step [!building_ok]
    s1 --> s3: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Started | `0` | initial | The search job was just created; the first call only moves it to the searching state. |  |
| 1 Searching | `1` | normal | The workers are out searching until the due time. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state. The next call releases every entity slot whose assigned action is this record with he_AssignActionSlot(0, ...), then frees the record. |  |
| Freed |  | final | The action is over: he_FreeHandlungsEinheit released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Code outside the handler requests a stop: the game cancels it (-1) or the entity's actions are cleared (-2). |  |  | `he_RunVorkommenSuchen:61` |
| 1 | -1/-2 Cancel requested | step |  | Freed | Search cancelled: the workers go back to being free and nothing is credited. |  | `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunVorkommenSuchen:78` |
| 2 | 0 Started | step |  | 1 Searching | First call after creation: the search begins. |  |  | `he_RunVorkommenSuchen:11` |
| 3 | 1 Searching | step | `workers == 0` | Freed | No workers: freed without releasing slots. |  | `he_FreeHandlungsEinheit` | `he_RunVorkommenSuchen:14` |
| 4 | 1 Searching | step | `!due` | 1 Searching | The workers are still searching; the due time has not come. |  |  | `he_RunVorkommenSuchen:17` |
| 5 | 1 Searching | step | `!building_ok` | -1/-2 Cancel requested | The workers' building no longer exists, so the search ends without goods. action_state = -1, handled on the next call. |  | `gm_ResolveEntityById` | `he_RunVorkommenSuchen:22` |
| 6 | 1 Searching | step |  | Freed | The workers come back with goods and the owner is told. Amount = (random below v + v) * workers with v = 40 * prototype field +0x36 of object f_ac. Message 0x1bb8, icon 0x5f1, sound _NACHRICHTEN_HS_08. The workers are reassigned to the building. | `credited = 1` | `gm_ResolveEntityById` `gm_RandomMod` `cm_SendSellObjekt` `io_sprintf` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunVorkommenSuchen:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunVorkommenSuchen() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `workers` | input | int | 1 | 0.. | f_14 + f_18, the workers assigned to the search. |
| `due` | input | bool | 0 |  | The due time at +0x52 is earlier than the game time. |
| `building_ok` | input | bool | 1 |  | gm_ResolveEntityById(f_b0) finds the building. |
| `credited` | output | bool | 0 |  | The found goods were credited. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunVorkommenSuchen` | C source | EXACT | GOLDTL `0x005727f0` | [`he_core.c`](../../../../src/Develop/DieGildeAddOn/messages/he_core.c) |
| `he_AllocVorkommenSuchen` | C source | EXACT | GOLDTL `0x00572780` | [`he_core.c`](../../../../src/Develop/DieGildeAddOn/messages/he_core.c) |

## Notes

- Addresses: GOLD 0x0056a410, GOLDDE 0x0056a170, GOLDTL 0x005727f0 and GOLDDETL 0x00558780, 496 bytes each.

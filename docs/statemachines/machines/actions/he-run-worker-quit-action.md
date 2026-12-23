# Worker quits action (kind 0x33, HE_PERSONAL_KUENDIGEN)

Generated from [`data/actions/he-run-worker-quit-action.json`](../../data/actions/he-run-worker-quit-action.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

One-shot action. A worker whose relation to the employer is -26 or worse leaves the workplace: the workplace link is cleared, the worker walks to a public building and the employer is told. The Start handler drops the action when the person is gone or of class 0x14.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-worker-quit-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Worker quits action (kind 0x33, HE_PERSONAL_KUENDIGEN)](../../svg/actions/he-run-worker-quit-action.svg)

```mermaid
stateDiagram-v2
    state "New record" as s0
    state "0 Pending" as s1
    state "-1 / -2 End" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: start [person_ok]
    s0 --> s3: start
    s1 --> s2: cancel
    s2 --> s3: step
    s1 --> s3: step [employed && unhappy]
    s1 --> s3: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New record |  | initial | An unhappy employee has been picked to hand in notice (Kuendigen = to quit) and the action has not been checked yet. |  |
| 0 Pending | `0` | normal | The employee is about to quit. |  |
| -1 / -2 End | `-1` | normal | The action was cancelled or told to end; the next handler call only cleans up. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | New record | start | `person_ok` | 0 Pending | The employee exists and is of a class that can quit, so the notice takes effect right away. Due time +0x52 = start time +0x44. |  |  | `he_RunWorkerQuitAction.c:33` |
| 1 | New record | start |  | Freed | The person is gone or of a class that cannot quit, so nothing happens. |  | `he_FreeAction` | `he_RunWorkerQuitAction.c:37` |
| 2 | 0 Pending | cancel |  | -1 / -2 End | The action is cancelled from outside before it finished its work. |  |  | `he_RunWorkerQuitAction.c:131` |
| 3 | -1 / -2 End | step |  | Freed | A cancelled action is dropped without doing anything more. |  | `he_FreeAction` | `he_RunWorkerQuitAction.c:134` |
| 4 | 0 Pending | step | `employed && unhappy` | Freed | The employee quits: the job is given up, the person walks off to a public building, likes the employer a little less, and the employer is told. Clears the person's action and event, writes 0 to the workplace field +0x16c, walks the person to a fallback public building (tag "Entlassen"), changes the relation by -5 and posts text 0x1bac (code 0x5f2, _NACHRICHTEN_HS_01) to the employer. | `quit = 1` | `cm_RequestChangePlayerHe` `cm_RequestCancelEntityEvent` `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `gm_FindFallbackPublicBuilding` `ch_StartMovement` `cm_RequestCopyEntityData` `gm_FindBuildingPrimarySlot` `he_MessageBoxQuickjump` `he_PostEntityMessage` `he_FreeAction` | `he_RunWorkerQuitAction.c:67` |
| 5 | 0 Pending | step |  | Freed | The employee is gone, has no job, or is not unhappy enough any more, so nobody quits. Person gone, unemployed or relation better than -26. |  | `he_FreeAction` | `he_RunWorkerQuitAction.c:65` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartWorkerQuitAction() | The game sets up a new 'worker quits' action for one employee. |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 or -2 | Something outside the handler (a cancel command or a cm_SendSetHE(-1) from another step) ends the action early. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `person_ok` | input | bool | 1 |  | Start: the person at +0xac exists and its class byte (+2) is not 0x14. |
| `employed` | input | bool | 1 |  | Run: the person exists and has a workplace at +0x16c. |
| `unhappy` | input | bool | 1 |  | gm_GetEntityRelation(employer slot, person) <= -0x1a. |
| `quit` | output | bool | 0 |  | The worker left the workplace. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunWorkerQuitAction` | C source | RELOC | GOLDTL `0x00566700` | [`he_RunWorkerQuitAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunWorkerQuitAction.c) |
| `he_StartWorkerQuitAction` | C source | RELOC | GOLDTL `0x005666b0` | [`he_RunWorkerQuitAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunWorkerQuitAction.c) |

## Notes

- Editions: GOLD 0x0055e450 and GOLDTL 0x00566700 are 531 bytes and fall back to he_PostEntityMessage when the workplace has no primary slot. GOLDDETL 0x0054c810 is 458 bytes and always calls he_MessageBoxQuickjump with the primary slot (he_RunWorkerQuitAction.c:89).

# Random journeyman (Geselle) hire action

Generated from [`data/actions/action-hire-journeyman.json`](../../data/actions/action-hire-journeyman.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 74. he_AllocRndGeselle requests a new worker for the building at +0xb0 and stores the command id at +0xbc. Each call of he_RunHireJourneymanAction reschedules itself 4 minutes ahead and, while action_state is 0, waits for that command. When it completes the new journeyman walks to the building, the house gets message 0x5ec and the record is freed. Kind 0x4a is HE_RANDOM_GESELLE (random journeyman) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-hire-journeyman)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Random journeyman (Geselle) hire action](../../svg/actions/action-hire-journeyman.svg)

```mermaid
stateDiagram-v2
    state "0 Waiting for worker" as s0
    state "-2 Aborted" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick [!target_found]
    s0 --> s0: tick [target_found && !cmd_done]
    s0 --> s2: tick [target_found && cmd_done]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Waiting for worker | `0` | initial | Reschedules +0x52 to now + 4 minutes on every call. |  |
| -2 Aborted | `-2` | normal | The hire was called off and no journeyman arrives. State -2 is set from outside this function, for example by the scheduler when the acting house is gone or dead. |  |
| Freed |  | final | The journeyman was sent to the building or the hire was dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Waiting for worker | tick | `!target_found` | Freed | Building gone: free. The function does not return here; see notes. | `aborted = 1` | `gm_ResolveEntityById` `he_FreeAction` | `he_RunHireJourneymanAction.c:31` |
| 1 | 0 Waiting for worker | tick | `target_found && !cmd_done` | 0 Waiting for worker | The new journeyman has not been created yet, so the building keeps waiting. The assign worker command at +0xbc is still pending; the next check is 4 minutes later. |  | `gm_AddTime` `cm_GetCommandStatus` | `he_RunHireJourneymanAction.c:33` |
| 2 | 0 Waiting for worker | tick | `target_found && cmd_done` | Freed | If a worker record came back it walks to the building (ch_StartMovement, tag "RndGeselle") and the message is posted. The record is freed in both cases. | `message_shown = worker_created` | `cm_GetCommandResult` `ch_StartMovement` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunHireJourneymanAction.c:65` |
| 3 | -2 Aborted | tick |  | Freed | The hire was aborted from outside; the record is freed and no journeyman message is shown. | `aborted = 1` | `he_FreeAction` | `he_RunHireJourneymanAction.c:31` |
| 4 | 0 Waiting for worker | cancel |  | -2 Aborted | The hire is called off before the journeyman exists. Code outside this function writes -2; the scheduler does so when the acting house is gone or dead. |  |  | `he_RunHireJourneymanAction.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunHireJourneymanAction(action) | One call from the action scheduler. |
| `cancel` | action_state = -2 | Code outside this function aborts the action. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_found` | input | bool | 1 |  | gm_ResolveEntityById resolves the building id at +0xb0. |
| `cmd_done` | input | bool | 0 |  | cm_GetCommandStatus(+0xbc) != 0: the assign worker request has completed. |
| `worker_created` | input | bool | 1 |  | cm_GetCommandResult(+0xbc) returns a record. |
| `message_shown` | output | bool | 0 |  | Quickjump message 0x5ec (sound _NACHRICHTEN_HS_00) was posted to the entity at +0xac. |
| `aborted` | output | bool | 0 |  | The record was freed by the -2 / missing target check. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHireJourneymanAction` | C source | RELOC | GOLDTL `0x00550150` | [`he_RunHireJourneymanAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHireJourneymanAction.c) |
| `he_AllocRndGeselle` | C source | RELOC | GOLDTL `0x005500a0` | [`he_AllocRndGeselle.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocRndGeselle.c) |

## Notes

- After the he_FreeAction at he_RunHireJourneymanAction.c:31 the function continues into the second test on the record he_FreeAction has zeroed: action_state now reads 0 and +0xbc reads 0, so the test asks cm_GetCommandStatus(0) whatever the old state (-2 included) and command were. When command slot 0 reports done, cm_GetCommandResult(0) may yield a record that is sent to building id 0, io_FormatTextBuffer gets a null target, and he_FreeAction runs a second time on the zeroed record (line 65), which decrements he_ActiveActionCount again. The machine shows one free.
- action_state -1 is not tested: with -1 the function only reschedules itself.
- he_AllocRndGeselle sets the first wake-up to now + 6 minutes and calls cm_RequestAssignWorker(building, 0, prototype role +0x22f, 0). It frees the record when the building is missing but then continues with a null building pointer (he_AllocRndGeselle.c:22).
- he_RunHireJourneymanAction.c carries only the GOLDDETL annotation; functions.tsv lists GOLD 0x005481e0, GOLDDETL 0x005365f0, GOLDTL 0x00550150, all RELOC.

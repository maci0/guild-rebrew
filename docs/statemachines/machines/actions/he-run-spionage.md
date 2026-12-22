# Spionage (spy) job

Generated from [`data/actions/he-run-spionage.json`](../../data/actions/he-run-spionage.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x18. A hired spy is spawned, walks from building to building in the town and, when the job time is over, walks to the watched house and delivers a report. Every state change is requested with cm_SendSetHE and the handler waits for that command before the next step. Kind 0x18 is HE_SPIONAGE (espionage) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-spionage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 23 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Spionage (spy) job](../../svg/actions/he-run-spionage.svg)

```mermaid
stateDiagram-v2
    state "0 Wait for spy spawn" as s0
    state "1 Pick next building" as s1
    state "2 Walk to building" as s2
    state "3 Walk to watched house" as s3
    state "4 Spawn failed" as s4
    state "-1/-2 Cancel requested" as s5
    state "Freed" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s5: cancel
    s5 --> s6: step [owns_spy && spy_ok]
    s5 --> s6: step
    s0 --> s0: step [hold || !cmd_done]
    s1 --> s1: step [hold || !cmd_done]
    s2 --> s2: step [hold || !cmd_done]
    s3 --> s3: step [hold || !cmd_done]
    s4 --> s4: step [hold || !cmd_done]
    s0 --> s1: step [spawn_ok]
    s0 --> s4: step
    s1 --> s5: step [!target_found]
    s1 --> s5: step [!spy_ok]
    s1 --> s2: step
    s2 --> s5: step [!target_ok]
    s2 --> s5: step [!spy_ok]
    s2 --> s2: step [!arrived]
    s2 --> s5: step [!watched_ok]
    s2 --> s3: step [time_up]
    s2 --> s1: step
    s3 --> s5: step [!watched_ok]
    s3 --> s3: step [spy_ok && !arrived]
    s3 --> s5: step
    s4 --> s5: step
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Wait for spy spawn | `0` | initial | The spy was ordered and paid for on paper; the game is still creating the spy character. f_d8 holds the id of the spawn command. |  |
| 1 Pick next building | `1` | normal | The spy needs a new building to visit. The scan walks the building list with a fixed stride so the spy wanders through town. |  |
| 2 Walk to building | `2` | normal | The spy is on the way to a building in town. While he walks, each check moves the due time 10 minutes on (5 at the start of the step and 5 more on the retry). |  |
| 3 Walk to watched house | `3` | normal | The observation time is over and the spy heads for the watched house to finish the job. While he walks, each check moves the due time 10 minutes on. |  |
| 4 Spawn failed | `4` | normal | The spy could not be created; the job only waits for its end. Entered with the due time set to the job end time. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. If this client owns the spy, its actions are cancelled and it is removed with cm_RequestKillSpieler. Then the record is freed. |  |
| Freed |  | final | The action is over: he_FreeAction released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Someone outside the handler asks the action to stop: the game cancels it (-1) or the entity's actions are cleared (-2). The handler also sends -1 to itself to end the job. |  |  | `he_RunSpionage.c:57` |
| 1 | -1/-2 Cancel requested | step | `owns_spy && spy_ok` | Freed | The job ends on the client that created the spy: the spy stops what it is doing and is removed from the game. | `spy_killed = 1` | `cm_SendCancelCharacterActions` `cm_RequestKillSpieler` `he_FreeAction` | `he_RunSpionage.c:62` |
| 2 | -1/-2 Cancel requested | step |  | Freed | The job ends without a spy to remove (other client, or the spy was never spawned). |  | `he_FreeAction` | `he_RunSpionage.c:65` |
| 3 | 0 Wait for spy spawn | step | `hold \|\| !cmd_done` | 0 Wait for spy spawn | The record is on hold or the last state change command has not been confirmed yet, so the job does not advance this call. |  |  | `he_RunSpionage.c:68` |
| 4 | 1 Pick next building | step | `hold \|\| !cmd_done` | 1 Pick next building | The record is on hold or the last state change command has not been confirmed yet, so the job does not advance this call. |  |  | `he_RunSpionage.c:68` |
| 5 | 2 Walk to building | step | `hold \|\| !cmd_done` | 2 Walk to building | The record is on hold or the last state change command has not been confirmed yet, so the job does not advance this call. |  |  | `he_RunSpionage.c:68` |
| 6 | 3 Walk to watched house | step | `hold \|\| !cmd_done` | 3 Walk to watched house | The record is on hold or the last state change command has not been confirmed yet, so the job does not advance this call. |  |  | `he_RunSpionage.c:68` |
| 7 | 4 Spawn failed | step | `hold \|\| !cmd_done` | 4 Spawn failed | The record is on hold or the last state change command has not been confirmed yet, so the job does not advance this call. |  |  | `he_RunSpionage.c:68` |
| 8 | 0 Wait for spy spawn | step | `spawn_ok` | 1 Pick next building | The spy exists, is paid for and starts work for the house. f_d8 becomes the spy's entity id, the fee f_e4 is charged and added to the house statistic at +0x28, and the spy is bound to this record. | `paid = 1` | `cm_GetCommandResult` `gm_GetEntityTableEntry` `cm_RequestTransferCurrencyNoKill` `he_AssignActionSlot` `cm_SendSetHE` | `he_RunSpionage.c:97` |
| 9 | 0 Wait for spy spawn | step |  | 4 Spawn failed | No spy could be created, so the job only waits for its end and no fee is charged. f_d8 = -1, due time = job end time. |  | `cm_SendSetHE` | `he_RunSpionage.c:102` |
| 10 | 1 Pick next building | step | `!target_found` | -1/-2 Cancel requested | There is no building in town the spy could visit, so the job ends. cm_SendSetHE(-1) one minute ahead. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunSpionage.c:135` |
| 11 | 1 Pick next building | step | `!spy_ok` | -1/-2 Cancel requested | The spy character no longer exists, so the job is ended a minute later. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunSpionage.c:149` |
| 12 | 1 Pick next building | step |  | 2 Walk to building | The spy walks to the building; its id is kept in f_b4. The scan cursor f_bc advances by the stride f_c0 modulo 256. |  | `io_FormatTextBuffer` `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `he_RunSpionage.c:145` |
| 13 | 2 Walk to building | step | `!target_ok` | -1/-2 Cancel requested | The building the spy was walking to no longer exists; the job is ended. |  | `cm_SendSetHE` | `he_RunSpionage.c:156` |
| 14 | 2 Walk to building | step | `!spy_ok` | -1/-2 Cancel requested | The spy disappeared on the way; the job is ended with the due time 6 minutes after the previous one (5 added at the start of the step, 1 here). |  | `gm_AddTime` `cm_SendSetHE` | `he_RunSpionage.c:162` |
| 15 | 2 Walk to building | step | `!arrived` | 2 Walk to building | Not there yet: check again 10 minutes after the previous due time, because the 5 minutes added at the start of the step are added again. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunSpionage.c:168` |
| 16 | 2 Walk to building | step | `!watched_ok` | -1/-2 Cancel requested | The watched house was destroyed or lost its owner; there is nobody to report on, so the job ends. |  | `cm_SendSetHE` | `he_RunSpionage.c:182` |
| 17 | 2 Walk to building | step | `time_up` | 3 Walk to watched house | Job time over: walk to the watched house. The due time is 5 minutes after the previous one. |  | `gm_ResolveEntityById` `gm_AddTime` `gm_IsEntityAtBuilding` `gm_CompareGameTime` `cm_SendCancelCharacterActions` `ch_StartMovement` `cm_SendSetHE` | `he_RunSpionage.c:176` |
| 18 | 2 Walk to building | step |  | 1 Pick next building | Time left: pick the next building, due 5 minutes after the previous due time. |  | `gm_ResolveEntityById` `gm_AddTime` `gm_IsEntityAtBuilding` `gm_CompareGameTime` `cm_SendSetHE` | `he_RunSpionage.c:179` |
| 19 | 3 Walk to watched house | step | `!watched_ok` | -1/-2 Cancel requested | The watched house is gone before the spy got there; the job ends without a report. |  | `cm_SendSetHE` | `he_RunSpionage.c:208` |
| 20 | 3 Walk to watched house | step | `spy_ok && !arrived` | 3 Walk to watched house | The spy is still walking to the watched house; look again 10 minutes after the previous due time (5 at the start of the step, 5 more here). |  | `gm_AddTime` `cm_SendSetHE` | `he_RunSpionage.c:192` |
| 21 | 3 Walk to watched house | step |  | -1/-2 Cancel requested | Report 0x1734 about the entity in f_c4 goes to the hiring house, then cm_SendSetHE(-1) ends the job. The message is skipped if f_c4 does not resolve. | `report = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_RunSpionage.c:208` |
| 22 | 4 Spawn failed | step |  | -1/-2 Cancel requested | No spy could be created. The record idles until the job's end time and then ends without a fee or report. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunSpionage.c:212` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunSpionage() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78. |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus reports it finished. In state 0 also the spawn command in f_d8. |
| `spawn_ok` | input | bool | 1 |  | cm_GetCommandResult(f_d8) returned the spawned spy. |
| `target_found` | input | bool | 1 |  | The scan of up to 0x100 building instances found a building of an allowed category other than the watched one. |
| `spy_ok` | input | bool | 1 |  | gm_LookupEntityRecordById(f_d8) finds the spy. |
| `target_ok` | input | bool | 1 |  | The current target building (f_b4) resolves. |
| `arrived` | input | bool | 0 |  | gm_IsEntityAtBuilding(spy, building) is nonzero. |
| `watched_ok` | input | bool | 1 |  | The watched building (f_ac) resolves and has an owner slot. |
| `time_up` | input | bool | 0 |  | The end time at +0xc8 is earlier than the game time. |
| `owns_spy` | input | bool | 1 |  | flags & 2 and f_d8 != -1: this client created the spy. |
| `paid` | output | bool | 0 |  | The fee f_e4 was charged to the hiring house. |
| `report` | output | bool | 0 |  | Message 0x1734 was posted to the hiring house. |
| `spy_killed` | output | bool | 0 |  | The spy character was removed on cancel. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSpionage` | C source | RELOC | GOLDTL `0x005624a0` | [`he_RunSpionage.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSpionage.c) |

## Notes

- Allowed target categories in state 1: bits of mask 0xa7fcc3a6 for categories 0 to 31, and category 0x20.
- In state 3 a missing spy record skips the arrival test and the report is still posted (line 188).
- The create handler he_InitSpionage is not covered by this machine. he_RunSpyKillerCheck (assassin action) can end this action by sending state -1.
- GOLD 0x0055a280 and GOLDDETL 0x00548670 are RELOC with the same size.

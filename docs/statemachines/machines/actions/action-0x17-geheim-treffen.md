# Action 0x17 (HE_GEHEIM_TREFFEN) dispatch step

Generated from [`data/actions/action-0x17-geheim-treffen.json`](../../data/actions/action-0x17-geheim-treffen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Dispatch handler of kind 0x17, named HE_GEHEIM_TREFFEN (secret meeting) in he_ActionNames. The handler itself never writes action_state. It only keeps the record alive one more minute while the state is 3 and frees it when the state is 9. All state values arrive from other code through cm_ExSetHE.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x17-geheim-treffen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x17 (HE_GEHEIM_TREFFEN) dispatch step](../../svg/actions/action-0x17-geheim-treffen.svg)

```mermaid
stateDiagram-v2
    state "0 Scheduled" as s0
    state "3 Hold" as s1
    state "9 Done" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick
    s0 --> s1: set-3
    s1 --> s1: tick
    s0 --> s2: set-9
    s1 --> s2: set-9
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Scheduled | `0` | initial | A secret meeting is arranged for a fixed time and nothing has happened yet. he_InitAction0x17 copied that time from +0xb4 into due_time. The handler does nothing in this state. |  |
| 3 Hold | `3` | normal | The meeting is kept open until other code ends it. What step 3 means for the participants is unknown. Every dispatch sets due_time = now + 1 minute. |  |
| 9 Done | `9` | normal | The secret meeting is over. The record only waits to be removed. |  |
| Freed |  | final | The secret meeting is over and gone from the action list. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Scheduled | tick |  | 0 Scheduled | No case for 0: the handler returns. |  |  | `he_RunAction0x17:3` |
| 1 | 0 Scheduled | set-3 |  | 3 Hold | The meeting moves to step 3. Which code sends this and what step 3 means for the player is unknown; the handler only keeps the record alive there. |  |  | `cm_ExSetHE:19` |
| 2 | 3 Hold | tick |  | 3 Hold | The meeting is still in step 3. The record asks to be looked at again in one minute. | `rearmed++` | `gm_AddTime` | `he_RunAction0x17:5` |
| 3 | 0 Scheduled | set-9 |  | 9 Done | The meeting is declared finished before it reached step 3. The sender is unknown. |  |  | `cm_ExSetHE:19` |
| 4 | 3 Hold | set-9 |  | 9 Done | The meeting is declared finished. The sender is unknown. |  |  | `cm_ExSetHE:19` |
| 5 | 9 Done | tick |  | Freed | The finished meeting is removed from the action list. |  | `he_FreeAction` | `he_RunAction0x17:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `set-3` | cm_ExSetHE state 3 | Another function sends cm_SendSetHE(3, record). |
| `set-9` | cm_ExSetHE state 9 | Another function sends cm_SendSetHE(9, record). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `rearmed` | output | int | 0 |  | Number of times state 3 pushed due_time one minute ahead. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x17` | C source | RELOC | GOLDTL `0x00561280` | [`he_RunAction0x17.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x17.c) |
| `he_InitAction0x17` | C source | EXACT | GOLDTL `0x00561250` | [`he_InitAction0x17.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x17.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The writers of states 3 and 9 and the creator of kind 0x17 records are not in the reconstructed source. Searched: every literal 0x17 or 23 stored as an action kind, every he_StartHandlungSearch call (none asks for 0x17), every cm_SendSetHE outside the he_ files (none sends 3 or 9) and every direct write of 9 to +0x70 (only he_RunPruegel:126, its own record). The values must arrive from a sender whose kind is computed at run time or from the server; finding it needs a native cross-reference search. The handler ignores every value except 3 and 9, including -1 and -2. he_CancelInvalidBuildingAction:41 writes -2 for any kind when the owner entity is gone, so such a kind 0x17 record is never freed by this handler.

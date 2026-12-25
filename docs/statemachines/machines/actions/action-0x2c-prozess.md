# Action 0x2c (HE_PROZESS) court trial filing

Generated from [`data/actions/action-0x2c-prozess.json`](../../data/actions/action-0x2c-prozess.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x2c, HE_PROZESS (lawsuit). The create handler picks a trial date at least 24 hours ahead and files the charge with cm_RequestUpdateStraftatState. The handler waits for that command, announces the trial date to accuser, accused, judges and witnesses, then stages a court trial cutscene (cutscene type 2) and ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x2c-prozess)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x2c (HE_PROZESS) court trial filing](../../svg/actions/action-0x2c-prozess.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "0 Charge filed" as s1
    state "1 Trial announced" as s2
    state "-1 Finished or cancelled" as s3
    state "-2 Owner invalid" as s4
    state "Freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!host]
    s0 --> s3: create [duplicate]
    s0 --> s1: create
    s1 --> s1: tick [replica || !cmd_done || charge_status == 0]
    s1 --> s2: tick [charge_status == 1]
    s1 --> s3: tick [charge_status == 2]
    s2 --> s2: tick [replica || !cmd_done]
    s2 --> s3: tick
    any_state --> s4: cancel
    s3 --> s5: tick
    s4 --> s5: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | Trial date (+0xc5) = now + 24 h, hour (+0xc9) = 10, or 24 h after the latest trial already filed at the same court. |  |
| 0 Charge filed | `0` | normal | Waiting for the Straftat (offence) update command stored in +0xd4. |  |
| 1 Trial announced | `1` | normal | The parties know the date and the lawsuit waits for that day. due_time = trial date. |  |
| -1 Finished or cancelled | `-1` | normal | The lawsuit has been handed to the court session, or it was turned down. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | The character who brought the lawsuit no longer exists, so it is void. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The filing is closed. A trial that was announced goes on in the court session action. he_FreeAction cleared this record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `!host` | 0 Charge filed | Not the creating peer: only the dates are initialised. |  |  | `he_StartCourtTrial:17` |
| 1 | Being created | create | `duplicate` | -1 Finished or cancelled | The accuser already has a trial pending at this court. | `rejected_msg = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_StartCourtTrial:31` |
| 2 | Being created | create |  | 0 Charge filed | The accuser's peer registers the charge with the server and tells all peers that the lawsuit is waiting for an answer. |  | `cm_RequestUpdateStraftatState` `cm_SendSetHE` | `he_StartCourtTrial:48` |
| 3 | 0 Charge filed | tick | `replica \|\| !cmd_done \|\| charge_status == 0` | 0 Charge filed | Either this peer is not in charge, or the server has not answered the charge yet. |  |  | `he_RunAction0x2c:19` |
| 4 | 0 Charge filed | tick | `charge_status == 1` | 1 Trial announced | The court accepts the charge and sets the trial date (due_time). Each party that is a player (entity_state 6 or 7) gets a message with the date. | `announced = 1` | `gm_LookupEntityRecordById` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_RunAction0x2c:95` |
| 5 | 0 Charge filed | tick | `charge_status == 2` | -1 Finished or cancelled | The court does not accept the charge. The accuser is told and the lawsuit is dropped. | `rejected_msg = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_RunAction0x2c:107` |
| 6 | 1 Trial announced | tick | `replica \|\| !cmd_done` | 1 Trial announced | The trial date has not come yet, or this peer is not in charge. |  |  | `he_RunAction0x2c:19` |
| 7 | 1 Trial announced | tick |  | -1 Finished or cancelled | The trial day has come. The lawsuit books the court trial cutscene (type 2, flags 0xa2) with the parties, due in 45 minutes, and schedules its own removal 2 minutes later. cm_EnqueueStagedPacket sends the 0x114 byte entry as command 0x27 (cmdt_ALLOC_CUTSCENE) and cut_AllocCutscene copies it into the cutscene table. | `session_requested = 1` | `cm_EnqueueStagedPacket` `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x2c:130` |
| 8 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x2c is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 9 | -1 Finished or cancelled | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x2c:16` |
| 10 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x2c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartCourtTrial | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a replica and does not drive the action. |
| `host` | input | bool | 1 |  | flags & 2 (+0x78): this peer created the action and files the charge. |
| `duplicate` | input | bool | 0 |  | Another kind 0x2c record of the same court (+0xc4) has the same accuser (+0xac). |
| `cmd_done` | input | bool | 1 |  | cm_GetCommandStatus(pending_command_id) != 0, or no command pending. |
| `charge_status` | input | int | 0 | 0 = pending, 1 = accepted, 2 = rejected | cm_GetCommandStatus(f_d4), the cm_RequestUpdateStraftatState command: 0 pending, 1 accepted, 2 rejected. |
| `announced` | output | bool | 0 |  | 1 after the trial date messages (texts 0x1bc0, 0x1bbf, 0x1bc1, 0x1bc2) were posted. |
| `rejected_msg` | output | bool | 0 |  | 1 after text 0x1bbe told the accuser the charge was not accepted. |
| `session_requested` | output | bool | 0 |  | 1 after the court session request packet was staged. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x2c` | C source | RELOC | GOLDTL `0x0054ac70` | [`he_RunAction0x2c.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x2c.c) |
| `he_StartCourtTrial` | C source | RELOC | GOLDTL `0x0054aa70` | [`he_StartCourtTrial.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartCourtTrial.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Court trial: create decision (kind 0x2c)](he-start-court-trial.md): Create handler of the court trial (Prozess) action. It gives the trial a date one day ahead, rejects a second accusation by the same accuser at the same court and queues the trial behind trials already scheduled there. Kind 0x2c is HE_PROZESS (trial) in he_ActionNames. Create step of the parent machine action-0x2c-prozess.

## Notes

- he_RunAction0x2c:54,101 test b->entity_state == 6 || a->entity_state == 7 (accuser and accused mixed). This is the matched code, not a transcription error.
- The staged packet at he_RunAction0x2c:111-128 is a cutscene entry: cm_EnqueueStagedPacket:5 sends it as cmdt_ALLOC_CUTSCENE (0x27) and cut_AllocCutscene:7 copies its 0x114 bytes into the cutscene table. Byte +8 = 2 is the cutscene type court trial (cut_ExecuteCutscene, see cut-prozess-trial), +0x26 = 0xa2 is the cutscene flag byte (0x80 human participants may not be struck off, cut_CutsceneReady:9; 0x20 widescreen; 0x02 run even when nobody watches), +0x30 is the participant count (5, or 6 when a torturer +0xc0 is named), +0x34 to +0x48 the participant ids from +0xac to +0xc0, +0x74 the court and +0x7c the serial of this lawsuit. The value 0xa2 is not an action kind. cut_ExecuteProzessPunishment:120 builds the same flags for a follow-up scene.
